/**
 *	@file common_adsp.h
 *	Functions shared between frt test cases.
 */

#ifndef I_COMMON_ADSP_H
#define I_COMMON_ADSP_H

#include "AdspEnum.h"
#include "TestCaseLib.h"
#include "common_adsp_signals.h"
#include "common_adsp_types.h"
#include <QRegularExpression>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>
#include <numeric>
#include <algorithm>

/********************************************************************************/
/*                                sensor configuration                          */
/********************************************************************************/
#ifndef F_DAS_ADSP_PLATFORM_1
SET_ENABLED_SENSORS(CAMERA)
#endif

/********************************************************************************/
/*                                constants */
/********************************************************************************/
constexpr f32 MACHINE_ERR = 0.00001F;
constexpr f32 VEH_WEIGHT_KG = 1800;
constexpr f32 TYRE_RADIUS = 0.3314F;

#ifdef F_DAS_ADSP_PLATFORM_1
    // Radar Constants
    #define DASTE_RADAR_FIXED_SEED 999
    #define DASTE_RADAR_BITMASK 8
    #define DASTE_RADAR_SAMPLING_DISTANCE 2000_mm
#endif

typedef enum FileWriteMode
{
    APPEND = 0,
    REWRITE
} FileWriteMode;
struct HODL_CalibrationResults
{
    f32 offset;
    f32 friction;
};
/********************************************************************************/
/*                                functions */
/********************************************************************************/
void initScenario(
    const List<Point> &road_points,
    const TLIB_Gears &gearSet,
    const Speed &vehSpeed,
    const f32 laneWidth_mm,
    const uint8_t lanesNumber)
{
    TLIB_CreateRoadLane(road_points, static_cast<Distance>(laneWidth_mm), lanesNumber);

    TLIB_SetGear(gearSet);
    TLIB_SetSpeed(vehSpeed);
}

bool checkMinAccelCriteria(f32 min_accel, f32 min_accel_criteria, QStringList &messages)
{
    bool result = (min_accel - min_accel_criteria) > MACHINE_ERR;
    if (result)
    {
        TLIB_Log() << QString(
                          "The host vehicle failed to have acceleration below MAX_ACCELERATION_CRITERIA. \n"
                          "MAX_ACCELERATION_CRITERIA: %1 m/s^2. max ego vehicle acceleration %2 m/s^2")
                          .arg(min_accel_criteria)
                          .arg(min_accel);
        messages << QString(
                        "The host vehicle failed to have acceleration below MAX_ACCELERATION_CRITERIA. \n"
                        "MAX_ACCELERATION_CRITERIA: %1 m/s^2. max ego vehicle acceleration %2 m/s^2")
                        .arg(min_accel_criteria)
                        .arg(min_accel);
    }

    return !result;
}

bool checkMinAccelFinalCriteria(f32 min_accel_final, f32 min_accel_final_criteria, QStringList &messages)
{
    bool result = (min_accel_final - min_accel_final_criteria) > MACHINE_ERR;
    if (result)
    {
        TLIB_Log() << QString(
                          "The host vehicle failed to have final acceleration below MAX_FINAL_ACCELERATION_CRITERIA. \n"
                          "MAX_FINAL_ACCELERATION_CRITERIA: %1 m/s^2. max ego vehicle final acceleration %2 m/s^2")
                          .arg(min_accel_final_criteria)
                          .arg(min_accel_final);
        messages << QString(
                        "The host vehicle failed to have final acceleration below MAX_FINAL_ACCELERATION_CRITERIA. \n"
                        "MAX_FINAL_ACCELERATION_CRITERIA: %1 m/s^2. max ego vehicle final acceleration %2 m/s^2")
                        .arg(min_accel_final_criteria)
                        .arg(min_accel_final);
    }

    return !result;
}

bool checkMaxDurActuationCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = value > limit;
    if (result)
    {
        TLIB_Log() << QString(
                          "The duration actuation failed to be lower than MAX_DUR_ACCTUATION_CRITERIA. \n"
                          "MAX_DUR_ACCTUATION_CRITERIA: %1 s. max duration actuation %2 s")
                          .arg(limit)
                          .arg(value);
        messages << QString(
                        "The duration actuation failed to be lower than MAX_DUR_ACCTUATION_CRITERIA. \n"
                        "MAX_DUR_ACCTUATION_CRITERIA: %1 s. max duration actuation %2 s")
                        .arg(limit)
                        .arg(value);
    }

    return !result;
}

bool checkMinDurActuationCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = value < limit;
    if (result)
    {
        TLIB_Log() << QString(
                          "The duration actuation failed to be above than MIN_DUR_ACCTUATION_CRITERIA. \n"
                          "MIN_DUR_ACCTUATION_CRITERIA: %1 s. min duration actuation %2 s")
                          .arg(limit)
                          .arg(value);
        messages << QString(
                        "The duration actuation failed to be above than MIN_DUR_ACCTUATION_CRITERIA. \n"
                        "MIN_DUR_ACCTUATION_CRITERIA: %1 s. min duration actuation %2 s")
                        .arg(limit)
                        .arg(value);
    }

    return !result;
}

bool checkDistanceShootingCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = true;

    if (limit < 0)
    {
        result = (value < (limit + MACHINE_ERR));
        if (result)
        {
            TLIB_Log()
                << QString(
                       "The host vehicle failed to have distance undershoot more than MIN_DIST_SHOOTING_CRITERIA. \n"
                       "Max undershoot: %1 kmph. Real undershoot %2 kmph")
                       .arg(limit)
                       .arg(value);
            messages
                << QString(
                       "The host vehicle failed to have distance undershoot more than MIN_DIST_SHOOTING_CRITERIA. \n"
                       "Max undershoot: %1 kmph. Real undershoot %2 kmph")
                       .arg(limit)
                       .arg(value);
            result = false;
        }
        else
        {
            TLIB_Log() << QString(
                "The host vehicle successed to have distance undershoot more than MIN_DIST_SHOOTING_CRITERIA.");
        }
    }
    else
    {
        result = (value > (limit + MACHINE_ERR));
        if (result)
        {
            TLIB_Log()
                << QString(
                       "The host vehicle failed to have distance overshoot less than MAX_DIST_SHOOTING_CRITERIA. \n"
                       "Max overshoot: %1 m. Real overshoot %2 m")
                       .arg(limit)
                       .arg(value);
            messages
                << QString(
                       "The host vehicle failed to have distance overshoot less than MAX_DIST_SHOOTING_CRITERIA. \n"
                       "Max overshoot: %1 m. Real overshoot %2 m")
                       .arg(limit)
                       .arg(value);
            result = false;
        }
        else
        {
            TLIB_Log() << QString(
                "The host vehicle successed to have max overshoot less than MAX_DIST_SHOOTING_CRITERIA");
        }
    }

    return !result;
}

bool checkFinalDistanceShootingCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = (value < (limit + MACHINE_ERR));
    if (result)
    {
        TLIB_Log() << QString(
                          "The host vehicle failed to be below required distance overshooting. \n"
                          "required distance overshooting: %1 m. Max overshooting value: %2 m")
                          .arg(value)
                          .arg(limit);
        messages << QString(
                        "The host vehicle failed to be below required distance overshooting. \n"
                        "required distance overshooting: %1 m. Max overshooting value: %2 m")
                        .arg(value)
                        .arg(limit);
    }

    return !result;
}

bool checkSpeedShootingCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = true;

    if (limit < 0)
    {
        result = (value < (limit + MACHINE_ERR));
        if (result)
        {
            TLIB_Log() << QString(
                              "The host vehicle failed to have velocity undershoot less than SPD_UNDERSHOOT_CRUISE. \n"
                              "Max undershoot: %1 kmph. Real undershoot %2 kmph")
                              .arg(limit)
                              .arg(value);
            messages << QString(
                            "The host vehicle failed to have velocity undershoot less than SPD_UNDERSHOOT_CRUISE. \n"
                            "Max undershoot: %1 kmph. Real undershoot %2 kmph")
                            .arg(limit)
                            .arg(value);
            result = false;
        }
        else
        {
            TLIB_Log() << QString(
                "The host vehicle successed to have velocity undershoot less than SPD_UNDERSHOOT_CRUISE.");
        }
    }
    else
    {
        result = (value > (limit + MACHINE_ERR));
        if (result)
        {
            TLIB_Log() << QString(
                              "The host vehicle failed to have velocity overshoot less than SPD_OVERSHOOT_CRUISE. \n"
                              "Max overshoot: %1 kmph. Real overshoot %2 kmph")
                              .arg(limit)
                              .arg(value);
            messages << QString(
                            "The host vehicle failed to have velocity overshoot less than SPD_OVERSHOOT_CRUISE. \n"
                            "Max overshoot: %1 kmph. Real overshoot %2 kmph")
                            .arg(limit)
                            .arg(value);
            result = false;
        }
        else
        {
            TLIB_Log() << QString("The host vehicle successed to have velocity within required ranges");
        }
    }

    return !result;
}

void initializeCASP_driver_lat_input_S(struct CASP_driver_lat_input_S *input)
{
    if (input == nullptr)
    {
        return;  // Handle null pointer case
    }

    // Initialize common part
    input->common.eps_status = CASP_ES_NORMAL;
    input->common.steer_mode_changing = false;

    // Initialize LCS part
    input->lcs.inhibits.inhibit_to_fail = false;
    input->lcs.inhibits.inhibit_to_suspend = false;
    input->lcs.inhibits.driver_overrule = false;
    input->lcs.handsoff_level = CASP_LHOL_LEVEL0;
    input->lcs.mrm_trigger = CASP_MRMT_DISABLED;
    input->lcs.shil_ext_cancellation_rate = CASP_SCR_NONE;
    input->lcs.is_active = false;
    input->lcs.is_switch_on = false;
    input->lcs.shil_inhibit = false;
    input->lcs.allow_shil_opposite_deact = false;

    // Initialize LKA part
    input->lka.inhibits.inhibit_to_fail = false;
    input->lka.inhibits.inhibit_to_suspend = false;
    input->lka.inhibits.driver_overrule = false;
    input->lka.mode = CASP_LKAM_NORMAL;
    input->lka.is_bicycle_enabled = false;
    input->lka.is_vcm_enabled = false;
    input->lka.is_lanes_enabled = false;
    input->lka.is_elk_lanes_enabled = false;
    input->lka.is_elk_veh_stat_w_offs_enabled = false;
    input->lka.is_elk_vcm_enabled = false;
    input->lka.is_active = false;
    input->lka.is_switch_on = false;
    input->lka.is_veh_oncoming_enabled = false;
    input->lka.is_bike_oncoming_enabled = false;
    input->lka.is_road_edge_enabled = false;
    input->lka.is_veh_overtake_enabled = false;
    input->lka.is_bike_overtake_enabled = false;

    // Initialize LDW part
    input->ldw.inhibits.inhibit_to_fail = false;
    input->ldw.inhibits.inhibit_to_suspend = false;
    input->ldw.inhibits.driver_overrule = false;
    input->ldw.mode = CASP_LDWM_EARLY;
    input->ldw.is_active = false;

    // Initialize ALCA part
    input->alca.inhibits.inhibit_to_fail = false;
    input->alca.inhibits.inhibit_to_suspend = false;
    input->alca.inhibits.driver_overrule = false;
    input->alca.ext_transitions.use_ext_available = false;
    input->alca.ext_transitions.available = false;
    input->alca.ext_transitions.use_ext_request_reject = false;
    input->alca.ext_transitions.request_reject = false;
    input->alca.mode = CASP_ALCAM_UNKNOWN;
    input->alca.handsoff_level = CASP_LHOL_LEVEL0;
    input->alca.lane_change_request = CASP_LCREQ_NO_REQUEST;
    input->alca.lane_change_mode = CASP_LCI_UNKNOWN;
    input->alca.is_active = false;
    input->alca.auto_overtake_inhibit_right = false;
    input->alca.auto_overtake_inhibit_left = false;
    input->alca.is_overtake_confirmed = false;
    input->alca.is_ramp_on_off_confirmed = false;
    input->alca.is_dodging_confirmed = false;

    // Initialize ESS part
    input->ess.inhibits.inhibit_to_fail = false;
    input->ess.inhibits.inhibit_to_suspend = false;
    input->ess.inhibits.driver_overrule = false;
    input->ess.inhibit_to_heading_alignment = false;
    input->ess.driver_evasive_steering_status = CASP_SIDE_UNKNOWN;
    input->ess.is_active = false;
}

bool checkFinalSpdShootingCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = (value < (limit + MACHINE_ERR));
    if (result)
    {
        TLIB_Log() << QString(
                          "The host vehicle failed to be below required speed overshooting. \n"
                          "required speed overshooting: %1 kmph. Max overshooting value: %2 kmph")
                          .arg(value)
                          .arg(limit);
        messages << QString(
                        "The host vehicle failed to be below required speed overshooting. \n"
                        "required speed overshooting: %1 kmph. Max overshooting value: %2 kmph")
                        .arg(value)
                        .arg(limit);
    }

    return !result;
}

bool checkInitActuatJerkCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = limit < 0 ? (value > (limit + MACHINE_ERR)) : (value < (limit + MACHINE_ERR));

    if (result)
    {
        TLIB_Log() << QString(
                          "System failed to satisfy INIT_ACTUATION_JERK_CC_CRITERIA if the tap increases ControlSpeed  "
                          "just one digit.\n"
                          "Required jerk: %1 m/s^3. Real jerk: %2 m/s^3.")
                          .arg(limit)
                          .arg(value);
        messages << QString(
                        "System failed to satisfy INIT_ACTUATION_JERK_CC_CRITERIA if the tap increases ControlSpeed  "
                        "just one digit.\n"
                        "Required jerk: %1 m/s^3. Real jerk: %2 m/s^3.")
                        .arg(limit)
                        .arg(value);
    }

    return !result;
}

bool checkFinalActuatJerkCriteria(f32 value, f32 limit, QStringList &messages)
{
    bool result = limit < 0 ? (value > (limit + MACHINE_ERR)) : (value < (limit + MACHINE_ERR));

    if (result)
    {
        TLIB_Log() << QString(
                          "System failed to satisfy FINAL_ACTUATION_JERK_CC_CRITERIA if the tap increases ControlSpeed "
                          " just one digit.\n"
                          "Required jerk: %1 m/s^3. Real jerk: %2 m/s^3.")
                          .arg(limit)
                          .arg(value);
        messages << QString(
                        "System failed to satisfy FINAL_ACTUATION_JERK_CC_CRITERIA if the tap increases ControlSpeed  "
                        "just one digit.\n"
                        "Required jerk: %1 m/s^3. Real jerk: %2 m/s^3.")
                        .arg(limit)
                        .arg(value);
    }

    return !result;
}

bool checkJerkLvlCheck(
    std::vector<enum CASP_jerk_level_E> &jerk_lvl_seq,
    std::vector<enum CASP_jerk_level_E> &jerk_lvl_seq_ref,
    QStringList &messages)
{
    bool result = jerk_lvl_seq.size() == jerk_lvl_seq_ref.size();

    result = result && (jerk_lvl_seq == jerk_lvl_seq_ref);

    if (!result)
    {
        TLIB_Log() << QString("System failed to to sustain expected jerk level sequence.\n");
        messages << QString("System failed to to sustain expected jerk level sequence.\n");
    }

    return result;
}

f32 get_P_MAX_ACCEL_CRUISE_MPS2(Speed host_speed)
{
    /**
     * @brief P_MAX_ACCEL_CRUISE_MPS2 LookUpTable
     * Values are based on SyGLO_2997
     */
    std::map<Speed, f32> max_accel_cruise_lut;
    max_accel_cruise_lut[0_kmph] = 2.00;
    max_accel_cruise_lut[20_kmph] = 2.00;
    max_accel_cruise_lut[40_kmph] = 1.55;
    max_accel_cruise_lut[60_kmph] = 1.10;
    max_accel_cruise_lut[80_kmph] = 0.65;
    max_accel_cruise_lut[140_kmph] = .45;
    max_accel_cruise_lut[200_kmph] = .45;

    /**
     * @brief P_MAX_ACCEL_CRUISE_MPS2 with linear interpolation
     * calculated manually based on the following LUT
     *  HOST_SPEED_KPH:          0,    20,   40,   60,   80,   140,  200
     *  P_MAX_ACCEL_CRUISE_MPS2: 2.00, 2.00, 1.55, 1.10, 0.65, 0.45, 0.45
     */
    f32 max_accel_cruise_linear_interpolation_mps2 = 1.84017 - (0.00866889 * host_speed.toKmph());

    if (0 == max_accel_cruise_lut.count(host_speed))
    {
        return max_accel_cruise_linear_interpolation_mps2;
    }
    return max_accel_cruise_lut[host_speed];
}
#if (F_AD_LONG_TARGETS == F_DAS_ON)
f32 get_T_LONG_SPD_STEADY_KPH(void)
{
    /**
     * @brief T_LONG_SPD_STEADY LookUpTable
     * Values are based on SyGLO_3405
     */
    std::map<f32, f32> long_speed_steady_lut;
    long_speed_steady_lut[0] = Speed::fromMps(0.3).toKmph();
    long_speed_steady_lut[8] = Speed::fromMps(0.3).toKmph();
    long_speed_steady_lut[30] = Speed::fromMps(0.5).toKmph();
    long_speed_steady_lut[70] = Speed::fromMps(0.8).toKmph();
    long_speed_steady_lut[120] = Speed::fromMps(1.2).toKmph();

    /**
     * @brief T_LONG_SPD_STEADY with linear interpolation
     * calculated manually based on the following LUT
     *  TRG_DIST_LONG:          0,    8,   30,   70,   120
     *  T_LONG_SPD_STEADY:    0.3,  0.3,  0.5,  0.8,   1.2
     */
    f32 long_speed_steady_linear_interpolation_kph =
        Speed::fromMps((0.00770634 * O_TRG_DIST_LONG_M) + 0.268591).toKmph();

    if (0 == long_speed_steady_lut.count(O_TRG_DIST_LONG_M))
    {
        return long_speed_steady_linear_interpolation_kph;
    }
    return long_speed_steady_lut[O_TRG_DIST_LONG_M];
}

f32 get_T_LONG_DIST_STEADY_M(void)
{
    /**
     * @brief T_LONG_DIST_STEADY LookUpTable
     * Values are based on SyGLO_3406
     */
    std::map<f32, f32> long_distance_steady_lut;
    long_distance_steady_lut[0] = 0.8;
    long_distance_steady_lut[8] = 0.8;
    long_distance_steady_lut[30] = 2.5;
    long_distance_steady_lut[70] = 7.0;
    long_distance_steady_lut[120] = 12.0;

    /**
     * @brief T_LONG_DIST_STEADY with linear interpolation
     * calculated manually based on the following LUT
     *  TRG_DIST_LONG:           0,    8,   30,   70,   120
     *  T_LONG_DIST_STEADY:    0.8,  0.8,  2.5,  7.0,  12.0
     */
    f32 long_distance_steady_linear_interpolation_m = (0.0970934 * O_TRG_DIST_LONG_M) + 0.192541;

    if (0 == long_distance_steady_lut.count(O_TRG_DIST_LONG_M))
    {
        return long_distance_steady_linear_interpolation_m;
    }
    return long_distance_steady_lut[O_TRG_DIST_LONG_M];
}
#endif /* (F_AD_LONG_TARGETS == F_DAS_ON) */

f32 get_P_MAX_TARGET_ACCEL_STOPNG_MPS2(Speed target_speed)
{
    /**
     * @brief P_MAX_TARGET_ACCEL_STOPNG_MPS2 LookUpTable
     * Values are based on SyGLO_3432
     */
    std::map<Speed, f32> max_target_accel_stopng_lut;
    max_target_accel_stopng_lut[0.0_mps] = 0.7;
    max_target_accel_stopng_lut[2.0_mps] = -0.1;
    max_target_accel_stopng_lut[5.55_mps] = -1.0;
    max_target_accel_stopng_lut[10.0_mps] = -1.5;

    /**
     * @brief P_MAX_TARGET_ACCEL_STOPNG_MPS2 with linear interpolation
     * calculated manually based on the following LUT
     *  O_TARGET_SPEED_KPH:               0.0,  2.0,  5.55, 10.0
     *  P_MAX_TARGET_ACCEL_STOPNG_MPS2:   0.7, -0.1,  -1.0, -1.5
     */
    f32 max_target_accel_stopng_linear_interpolation_mps2 = 0.467276 - (0.214764 * target_speed.toMps());

    if (0 == max_target_accel_stopng_lut.count(target_speed))
    {
        return max_target_accel_stopng_linear_interpolation_mps2;
    }
    return max_target_accel_stopng_lut[target_speed];
}

f32 interPolateValue(f32 xi, f32 yi, f32 xf, f32 yf, f32 xt)
{
    return ((yf - yi) * (xt - xi) / (xf - xi)) + yi;
}

/**
 * @brief Linearly interpolates a value given a lookup table
 *
 * @tparam K : type of table keys
 * @tparam V : type of table values
 * @param table : lookup table to interpolate from
 * @param value  : input value to interpolate
 * @return V : output interpolated value
 */
template <typename K, typename V>
V interPolateWithLookUpTable(const std::map<K, V> &table, const V &value)
{
    if (value <= table.begin()->first)
    {
        return table.begin()->second;
    }
    else if (value >= table.rbegin()->first)
    {
        return table.rbegin()->second;
    }
    else
    {
        if (table.count(value) == 0)
        {  // if not present in the table
            auto higherbound_it = table.upper_bound(value);
            auto lowerbound_it = std::prev(higherbound_it, 1);
            return static_cast<V>(interPolateValue(
                lowerbound_it->first, lowerbound_it->second, higherbound_it->first, higherbound_it->second, value));
        }
        else
        {
            return table.at(value);
        }
    }
}

/**
 * @brief Get the Long Const Accel Profile Using Newton's Linear Absolute Equations Of Motion
 *
 * @param startPt_mm : starting point in millimeters from TLIB
 * @param startXVelo_mps : starting speed in m/s
 * @param endXVelo_mps  : ending speed in m/s
 * @param accelX_mps2  : acceleration/deceleration in m/s^2
 * @param nbrNodes  : number of nodes in the acceleration profile
 * @return List<PathMotionNode>
 */
List<PathMotionNode> getLongConstAccelProfile(
    Point startPt_mm, f32 startXVelo_mps, f32 endXVelo_mps, f32 accelX_mps2, u32 nbrNodes)
{
    List<PathMotionNode> accelProfile;
    f32 accelDuration_s = (endXVelo_mps - startXVelo_mps) / accelX_mps2;
    accelProfile << PathMotionNode(startPt_mm, Speed(startXVelo_mps * MTLI_MPS_TO_KPH_F32));
    f32 startX_m{startPt_mm.x() / 1000.0f}, dt_s{accelDuration_s / nbrNodes}, nodeXPos_m{0},
        nodeXVelo_mps{startXVelo_mps}, t_s{dt_s};
    for (uint i = 1; i <= nbrNodes; i++)
    {
        t_s = dt_s * i;                                                                 // absolute time from decel
        nodeXVelo_mps = qMax(0.0f, startXVelo_mps + accelX_mps2 * t_s);                 // v = u + at
        nodeXPos_m = startX_m + startXVelo_mps * t_s + 0.5f * accelX_mps2 * t_s * t_s;  // s = s_0 + vt + 0.5*a*t^2
        accelProfile << PathMotionNode(
            Point(nodeXPos_m * 1000.0f, startPt_mm.y()), Speed(nodeXVelo_mps * MTLI_MPS_TO_KPH_F32));
    }
    accelProfile << PathMotionNode(Point(1e+3 * 1000.0f, startPt_mm.y()), Speed(endXVelo_mps * MTLI_MPS_TO_KPH_F32));
    return accelProfile;
}

/**
 * @brief Creates a curved path points
 * @param start previous starting points of the curve
 * @param radius curve radius
 * @param angle curve angle
 * @param turn_left flag to indicate the curve turn side
 */
List<Point> getCurvePoints(List<Point> start, qreal radius, qreal angle, bool turn_left = false)
{
    List<Point> result;
    QLineF last;
    QPointF center(start.last());
    last.setP1(QPointF(start.takeLast()));
    last.setP2(QPointF(start.takeLast()));
    QLineF norm = last.normalVector();
    norm.setLength(radius);
    norm.translate(center);
    qreal deltaPhi = (6000.0f / radius);
    qreal angleRad = (angle * M_PI / 180.0f);
    int iSteps = qCeil(angleRad / deltaPhi);
    for (int i = 1; i <= iSteps; i++)
    {
        qreal phi = qBound(qreal(0.0), deltaPhi * i, angleRad);
        if (turn_left == false)
        {
            result.append(Point(last.p1().x() + radius * qSin(phi), last.p1().y() - radius * (1.0 - qCos(phi))));
        }
        else
        {
            result.append(Point(last.p1().x() + radius * qSin(phi), last.p1().y() + radius * (1.0 - qCos(phi))));
        }
    }
    return result;
}

/**
 * @brief Generates a 3-point path for a vehicle to perform a lane-change maneuver.
 *
 * This function calculates a simple path for a "cut out" or lane change. The path
 * is defined relative to the vehicle's current position and heading. It consists of:
 * 1. The vehicle's current position.
 * 2. The target position after moving forward and laterally.
 * 3. A point very far ahead to ensure the vehicle continues straight in the new lane.
 *
 * @param targetName The unique identifier for the target vehicle.
 * @param cuttingOutDistance The forward distance (along the vehicle's heading) to travel during the maneuver.
 * @param lateralDistance The sideways distance to shift (positive for left, negative for right).
 * @param targetSpeed The speed the vehicle should maintain along this path.
 * @return A List<PathMotionNode> containing the three points of the maneuver path.
 */
List<PathMotionNode> setCutOutManeuver(
    String targetName, f32 cuttingOutDistance, f32 lateralDistance, Speed targetSpeed)
{
    const f32 ROAD_END = 1.0e6f;
    Pos currentPos = TLIB_GetVehiclePosition(targetName);
    f32 headingAngleCos = cos(currentPos.angle());
    f32 headingAngleSin = sin(currentPos.angle());
    f32 world_offset_x = cuttingOutDistance * headingAngleCos - lateralDistance * headingAngleSin;
    f32 world_offset_y = cuttingOutDistance * headingAngleSin + lateralDistance * headingAngleCos;
    Pos laneChangePos = Pos(world_offset_x + currentPos.x(), world_offset_y + currentPos.y());
    Pos straightLinePos =
        Pos(ROAD_END * headingAngleCos + laneChangePos.x(), ROAD_END * headingAngleSin + laneChangePos.y());

    List<PathMotionNode> cutOutManeuver;
    cutOutManeuver << PathMotionNode(currentPos, targetSpeed);
    cutOutManeuver << PathMotionNode(laneChangePos, targetSpeed);
    cutOutManeuver << PathMotionNode(straightLinePos, targetSpeed);

    return cutOutManeuver;
}

f32 get_P_FUSA_DecLim_LinearInterpolation_mps2(void)
{
    f32 vehicle_speed_mps = getHOST_STATE_GEN()->velocity_long_mps;
    int deceleration_limit_mps2 = ((5.5 - (0.1 * vehicle_speed_mps)) * 100);
    return (deceleration_limit_mps2 / 100.0F);
}

f32 get_P_FUSA_AccLim_LinearInterpolation_mps2(void)
{
    f32 vehicle_speed_mps = getHOST_STATE_GEN()->velocity_long_mps;
    int acceleration_limit_mps2 = ((4.66667 - (0.133333 * vehicle_speed_mps)) * 100);
    return (acceleration_limit_mps2 / 100.0F);
}

f32 get_P_FUSA_JerkLim_LinearInterpolation_mps3(void)
{
    f32 vehicle_speed_mps = getHOST_STATE_GEN()->velocity_long_mps;
    int jerk_limit_mps3 = ((5.83333 - (0.166667 * vehicle_speed_mps)) * 100);
    return (jerk_limit_mps3 / 100.0F);
}

f32 roundToDecimalPoints(f32 num, u8 dec_points)
{
    f32 factor = 1.0f;
    for (u8 i = 0; i < dec_points; ++i)
    {
        factor *= 10.0f;
    }
    return static_cast<f32>(static_cast<si32>(num * factor + 0.5f)) / factor;
}

void logToFile(const std::string &fileName, const std::string &text, const FileWriteMode &mode = APPEND)
{
    std::ios_base::openmode writeMode;
    switch (mode)
    {
    case APPEND:
        writeMode = std::ios_base::app;
        break;
    case REWRITE:
        writeMode = std::ios_base::trunc;
        break;
    default:
        writeMode = std::ios_base::trunc;
    }
    std::ofstream logFile(fileName, std::ios_base::out | writeMode);
    logFile << text << "\n";
}

f32 get_P_MIN_DIST_FOLLOW_TRG_CATCHUP_M(Speed host_speed)
{
    /**
     * @brief P_MIN_DIST_FOLLOW_TRG_CATCHUP_M LookUpTable
     * Values are based on SyGLO_3552
     */
    std::map<Speed, f32> min_dist_follow_trg_catchup_lut;
    min_dist_follow_trg_catchup_lut[0_kmph] = 5;
    min_dist_follow_trg_catchup_lut[60_kmph] = 9;
    min_dist_follow_trg_catchup_lut[180_kmph] = 20;

    /**
     * @brief P_MIN_DIST_FOLLOW_TRG_CATCHUP_M with linear interpolation
     * calculated manually based on the following LUT
     *  O_HOST_SPEED_KPH:                    0,  60,  180
     *  P_MIN_DIST_FOLLOW_TRG_CATCHUP_M:   5,   9,  20
     */
    f32 min_dist_follow_trg_catchup_linear_interpolation_m = 4.57143 + (0.0845238 * host_speed.toKmph());

    if (0 == min_dist_follow_trg_catchup_lut.count(host_speed))
    {
        return min_dist_follow_trg_catchup_linear_interpolation_m;
    }
    return min_dist_follow_trg_catchup_lut[host_speed];
}

f32 get_P_MAX_REL_SPD_CATCHUP_KPH(f32 trg_dist_long_m, f32 desired_distance_m)
{
    /**
     * @brief P_MAX_REL_SPD_CATCHUP_KPH LookUpTable
     * Values are based on SyGLO_3025
     * Which refers to loct_cfg.h 'max_rel_v_catch_up_id0_mps'
     */
    std::map<f32, Speed> max_rel_spd_catchup_lut;
    max_rel_spd_catchup_lut[0] = 2_mps;
    max_rel_spd_catchup_lut[20] = 3.5_mps;

    /**
     * @brief P_MAX_REL_SPD_CATCHUP_KPH with linear interpolation
     * calculated manually based on the following LUT
     *  O_TRG_DIST_LONG_M - O_DESIRED_DISTANCE_LONG_M: 0, 20
     *  P_MAX_REL_SPD_CATCHUP_KPH:                     2, 3.5
     */
    f32 max_rel_spd_catchup_linear_interpolation_mps = 2 + (0.075 * (trg_dist_long_m - desired_distance_m));

    if (0 == max_rel_spd_catchup_lut.count(trg_dist_long_m - desired_distance_m))
    {
        return max_rel_spd_catchup_linear_interpolation_mps;
    }
    return max_rel_spd_catchup_lut[trg_dist_long_m - desired_distance_m].toKmph();
}

f32 get_P_REL_SPD_RELEASE_TIMEGAP_NEWTRG_KPH(f32 trg_dist_long_m, Speed host_speed)
{
    /**
     * @brief P_REL_SPD_RELEASE_TIMEGAP_NEWTRG_KPH LookUpTable
     * Values are based on SyGLO_3042
     */
    std::map<f32, Speed> rel_spd_release_timegap_newtrg_lut;
    rel_spd_release_timegap_newtrg_lut[0.2] = 7_kmph;
    rel_spd_release_timegap_newtrg_lut[0.3] = 7_kmph;
    rel_spd_release_timegap_newtrg_lut[0.4] = 5_kmph;
    rel_spd_release_timegap_newtrg_lut[0.5] = 5_kmph;
    rel_spd_release_timegap_newtrg_lut[0.7] = 5_kmph;
    rel_spd_release_timegap_newtrg_lut[0.9] = 3_kmph;
    rel_spd_release_timegap_newtrg_lut[1.0] = 3_kmph;

    /**
     * @brief P_REL_SPD_RELEASE_TIMEGAP_NEWTRG_KPH with linear interpolation
     * calculated manually based on the following LUT
     *  (O_TRG_DIST_LONG_M / O_HOST_SPEED_MPS): 0.2, 0.3, 0.4, 0.5, 0.7, 0.9, 1.0
     *  P_REL_SPD_RELEASE_TIMEGAP_NEWTRG_KPH:     7,   7,   5,   5,   5,   3,   3
     */
    f32 rel_spd_release_timegap_newtrg_linear_interpolation_kph =
        7.8866 - (5.05155 * (trg_dist_long_m / host_speed.toMps()));

    if (0 == rel_spd_release_timegap_newtrg_lut.count(trg_dist_long_m / host_speed.toMps()))
    {
        return rel_spd_release_timegap_newtrg_linear_interpolation_kph;
    }
    return rel_spd_release_timegap_newtrg_lut[trg_dist_long_m / host_speed.toMps()].toKmph();
}

f32 get_P_MAX_DEC_FAST_NEWTRG_IN_DDIST_MPS2(f32 init_trg_dist_over_host_speed_s)
{
    /**
     * @brief P_MAX_DEC_FAST_NEWTRG_IN_DDIST_MPS2 LookUpTable
     * Values are based on SyGLO_3788
     */
    std::map<f32, f32> max_dec_fast_newtrg_in_ddist_lut;
    max_dec_fast_newtrg_in_ddist_lut[0.2] = 0.7;
    max_dec_fast_newtrg_in_ddist_lut[0.3] = 0.7;
    max_dec_fast_newtrg_in_ddist_lut[0.4] = 0.5;
    max_dec_fast_newtrg_in_ddist_lut[0.5] = 0.4;
    max_dec_fast_newtrg_in_ddist_lut[0.7] = 0.4;
    max_dec_fast_newtrg_in_ddist_lut[0.9] = 0.3;
    max_dec_fast_newtrg_in_ddist_lut[1.0] = 0.3;

    /**
     * @brief P_MAX_DEC_FAST_NEWTRG_IN_DDIST_MPS2 with linear interpolation
     * calculated manually based on the following LUT
     *  (O_TRG_DIST_LONG_M / O_HOST_SPEED_MPS): 0.2, 0.3, 0.4, 0.5, 0.7, 0.9, 1.0
     *  P_MAX_DEC_FAST_NEWTRG_IN_DDIST_MPS2:    0.7, 0.7, 0.5, 0.4, 0.4, 0.3, 0.3
     */
    f32 max_dec_fast_newtrg_in_ddist_linear_interpolation_mps2 =
        0.765979 - (0.515464 * init_trg_dist_over_host_speed_s);

    if (0 == max_dec_fast_newtrg_in_ddist_lut.count(init_trg_dist_over_host_speed_s))
    {
        return max_dec_fast_newtrg_in_ddist_linear_interpolation_mps2;
    }
    return max_dec_fast_newtrg_in_ddist_lut[init_trg_dist_over_host_speed_s];
}

void setVehicleSteering(const String name, Angle angle)
{
    static const u32 Final_Road_Point = 1000000;
    Speed speed = TLIB_GetVehicleSpeed(name);
    Pos pos = TLIB_GetVehiclePosition(name);

    f32 angle_rad = angle.toRad();
    int x_final = Final_Road_Point * cos(angle_rad);
    int y_final = Final_Road_Point * sin(angle_rad);

    List<PathMotionNode> motion_model;
    motion_model << PathMotionNode(Point(pos.x(), pos.y()), speed);
    motion_model << PathMotionNode(Point(x_final, y_final), speed);

    TLIB_SetMotionModel(name, motion_model);
}

/**
 * @brief Checks for a decreasing trend in a value every two cycles.
 * @param currentValue The current value.
 * @param previousValue The value from the previous cycle.
 * @param isDecreasing Flag indicating if the trend is decreasing. It's set to false if the trend stops.
 */
void checkTrend(f32 currentValue, f32 &previousValue, bool &isDecreasing)
{
    static int cycle_counter = 0;
    static int equal_counter = 0;
    cycle_counter++;

    if ((cycle_counter % 2 == 0) && isDecreasing)
    {
        if (currentValue > previousValue)
        {
            isDecreasing = false;
            equal_counter = 0;
        }
        else if (qFuzzyCompare(currentValue, previousValue))
        {
            equal_counter++;
            if (equal_counter >= 2)
            {
                isDecreasing = false;
            }
        }
        else
        {
            equal_counter = 0;
        }
    }
}

#if (F_AD_SLCA_FUNCTION == F_DAS_ON)
/**
 * @brief Checks if the Activation conditions for SLCA feature are valid.
 * \implements Sys_6822
 */
bool isSlcaActivable(void)
{
  return ((O_ACC_STATE == CASP_ASI_CONTROL_CRUISE ||
           O_ACC_STATE == CASP_ASI_CONTROL_FOLLOW) &&
          (O_LCS_STATE == CASP_LCS_RUN) &&
          (O_ADJ_LANE_USABILITY_LEFT == CASP_LCAS_ACTIVATABLE) &&
          (!O_STEER_WHEEL_OFFSET_ABNORMAL) && (!O_YAW_RATE_OFFSET_ABNORMAL) &&
          (!O_YAW_RATE_ABNORMAL) && (!I_ABS_CONTROL_ACTIVE) &&
          (!I_ESS_IS_AEB_BRAKING) && (!I_ESS_IS_AEB_WARNING) &&
          (O_LANE_MARKER_TYPE_L == CASP_BT_DASHED ||
           O_LANE_MARKER_TYPE_R == CASP_BT_DASHED) &&
          (O_STEER_WHEEL_ANGLE_VEL_DDEGPS < P_LCS_OVRL_STRSPD_DDEGPS) &&
          (O_STEER_WHEEL_TORQUE_MNM < P_LCS_OVRL_STRTRQ_MNM) &&
          (O_LANE_QUALITY_LL == CASP_LQ_DETECTED) &&
          (O_LANE_QUALITY_RR == CASP_LQ_DETECTED) &&
          (O_HOST_SPEED_KPH > P_SLCA_LOWERIN) &&
          (O_HOST_SPEED_KPH < P_SLCA_HIGHEROUT));
}
#endif /* (F_AD_SLCA_FUNCTION == F_DAS_ON) */

#if (F_AD_VEH_FOLLOW == F_DAS_ON)
/**
 * @brief Check if the Target conditions for VEFO feature are valid.
 */
static bool vefoTargetConditions()
{
  return (static_cast<u8>(O_HOST_SPEED_KPH) >= 1U &&
          static_cast<u8>(O_HOST_SPEED_KPH) <= P_VEH_FOLLOW_MAX_KPH &&
          O_STEER_WHEEL_TORQUE_MNM * MTLI_MM_TO_M_F32 <= P_VEH_FOLLOW_OVRLTRQ_NM &&
          O_STEER_WHEEL_ANGLE_DDEG * MTLI_DDEG_TO_DEG_F32 <= P_VEH_FOLLOW_STR_WHEEL_ANG_DEG &&
          O_TARGET_SPEED_LAT_KPH <= P_LAT_LANEENRICH_ENTRY_TARGET_VEL_KPH &&
          O_TRG_DIST_LAT_M <= P_LAT_LANEENRICH_ENTRY_TARGET_POS_M &&
          O_TRG_DIST_TO_BUMPER_M <= P_LONG_LANEENRICH_WITH_LANES_M);
}
#endif /*(F_AD_VEH_FOLLOW == F_DAS_ON)*/

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Check if the Collision Target conditions for AES feature are valid.
 */
inline bool_T isCollisionTargetValidForAES (
    CASP_classification_E classification, 
    f32 host_speed_kph, 
    f32 target_speed_kph, 
    si16 target_heading_angle_rad) 
{
    bool_T is_valid = FALSE;

    switch (classification)
    {
        case CASP_C_CAR:
        case CASP_C_TRUCK:
            if (((host_speed_kph > P_ESS_VEH_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VEH_LOWER_IN_KMPH)) &&
                ((host_speed_kph < P_ESS_VEH_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VEH_HIGHER_IN_KMPH)) &&
                ((target_speed_kph < P_ESS_VEH_REL_HIGHER_IN_KMPH) || qFuzzyCompare(target_speed_kph, P_ESS_VEH_REL_HIGHER_IN_KMPH)))
            {
                is_valid = TRUE;
            }
            break;

        case CASP_C_MOTORBIKE:
            if (((host_speed_kph > P_ESS_BIKE_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_BIKE_LOWER_IN_KMPH)) &&
                ((host_speed_kph < P_ESS_BIKE_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_BIKE_HIGHER_IN_KMPH)) &&
                ((target_speed_kph < P_ESS_BIKE_REL_HIGHER_IN_KMPH) || qFuzzyCompare(target_speed_kph, P_ESS_BIKE_REL_HIGHER_IN_KMPH)))
            {
                is_valid = TRUE;
            }
            break;

        case CASP_C_PEDESTRIAN:
            {
                const f32 heading_deg = MTLI_ConvRadTo180Deg(static_cast<f32>(target_heading_angle_rad));
                if (((host_speed_kph > P_ESS_VRU_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VRU_LOWER_IN_KMPH)) &&
                    ((host_speed_kph < P_ESS_VRU_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VRU_HIGHER_IN_KMPH)) &&
                    ((heading_deg < P_ESS_PD_ABS_REL_ANGLE_DEG) || qFuzzyCompare(heading_deg, P_ESS_PD_ABS_REL_ANGLE_DEG)))
                {
                    is_valid = TRUE;
                }
            }
            break;

        case CASP_C_BICYCLE:
            {
                const f32 heading_deg = MTLI_ConvRadTo180Deg(static_cast<f32>(target_heading_angle_rad));
                if (((host_speed_kph > P_ESS_VRU_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VRU_LOWER_IN_KMPH)) &&
                    ((host_speed_kph < P_ESS_VRU_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_VRU_HIGHER_IN_KMPH)) &&
                    ((heading_deg < P_ESS_BICYCLE_ABS_REL_ANGLE_DEG) || qFuzzyCompare(heading_deg, P_ESS_BICYCLE_ABS_REL_ANGLE_DEG)))
                {
                    is_valid = TRUE;
                }
            }
            break;

        default:
            is_valid = FALSE;
            break;
    }

    return is_valid;
}

/**
 * @brief Check if the Head On Collision Target conditions for AES feature are valid.
 */
inline bool_T isHeadOnCollisionTargetValidForAES(
    CASP_classification_E classification,
    f32 host_speed_kph,
    f32 dtc_cm,
    f32 target_heading_rad,
    f32 target_lat_vel_cmps)
{
    bool_T is_valid = FALSE;
    bool_T is_opposite_steering_valid = FALSE;
    const f32 HEAD_ON_ANGLE_DEG = 180.0F;
    
    #ifdef AES_SCENARIO
        if
        (
            ((I_STEERING_ALLOWED_IN_LANE == CASP_SIDE_LEFT) && ((target_lat_vel_cmps * MTLI_CM_TO_M_F32) < 0.0f))
            ||
            ((I_STEERING_ALLOWED_IN_LANE == CASP_SIDE_RIGHT) && ((target_lat_vel_cmps * MTLI_CM_TO_M_F32) > 0.0f))
        
        )
        {
            is_opposite_steering_valid = TRUE;
        }
    #endif
    
    switch (classification)
    {
    case CASP_C_CAR:
    case CASP_C_TRUCK:
    {
        // Note: Using qFuzzyCompare for safer floating-point comparisons.
        // a >= b is equivalent to (a > b) || qFuzzyCompare(a, b)
        // a <= b is equivalent to (a < b) || qFuzzyCompare(a, b)

        const bool host_speed_valid =
            ((host_speed_kph > P_ESS_AES_HEAD_ON_VEH_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VEH_LOWER_IN_KMPH)) &&
            ((host_speed_kph < P_ESS_AES_HEAD_ON_VEH_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VEH_HIGHER_IN_KMPH));

        const f32 dtc_m = dtc_cm * MTLI_CM_TO_M_F32;
        const bool dtc_valid =
            ((dtc_m > 0.0F) || MTLI_IsZeroF32(dtc_m)) &&
            ((dtc_m < P_ESS_AES_HEAD_ON_VEH_STABLE_DTC_IN_M) || qFuzzyCompare(dtc_m, P_ESS_AES_HEAD_ON_VEH_STABLE_DTC_IN_M));

        const f32 abs_heading_deg = MTLI_AbsF32(MTLI_ConvRadTo180Deg(target_heading_rad));
        const f32 min_heading_deg = HEAD_ON_ANGLE_DEG - P_ESS_AES_HEAD_ON_VEH_HEADING_ANGLE_IN_DEG;
        const bool heading_valid =
            ((abs_heading_deg > min_heading_deg) || qFuzzyCompare(abs_heading_deg, min_heading_deg)) &&
            ((abs_heading_deg < HEAD_ON_ANGLE_DEG) || qFuzzyCompare(abs_heading_deg, HEAD_ON_ANGLE_DEG));

        const f32 abs_lat_vel_mps = MTLI_AbsF32(target_lat_vel_cmps * MTLI_CM_TO_M_F32);
        const bool lat_vel_valid =
            ((abs_lat_vel_mps > 0.0F) || MTLI_IsZeroF32(abs_lat_vel_mps)) &&
            ((abs_lat_vel_mps < P_ESS_AES_HEAD_ON_VEH_LAT_VEL_IN_MPS) || qFuzzyCompare(abs_lat_vel_mps, P_ESS_AES_HEAD_ON_VEH_LAT_VEL_IN_MPS));

        if (host_speed_valid && dtc_valid && ((heading_valid && lat_vel_valid)||(is_opposite_steering_valid)))
        {
            is_valid = TRUE;
        }
    }
    break;

    case CASP_C_MOTORBIKE:
    {
        const bool host_speed_valid =
            ((host_speed_kph > P_ESS_AES_HEAD_ON_BIKE_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_BIKE_LOWER_IN_KMPH)) &&
            ((host_speed_kph < P_ESS_AES_HEAD_ON_BIKE_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_BIKE_HIGHER_IN_KMPH));

        const f32 dtc_m = dtc_cm * MTLI_CM_TO_M_F32;
        const bool dtc_valid =
            ((dtc_m > 0.0F) || MTLI_IsZeroF32(dtc_m)) &&
            ((dtc_m < P_ESS_AES_HEAD_ON_BIKE_STABLE_DTC_IN_M) || qFuzzyCompare(dtc_m, P_ESS_AES_HEAD_ON_BIKE_STABLE_DTC_IN_M));

        const f32 abs_heading_deg = MTLI_AbsF32(MTLI_ConvRadTo180Deg(target_heading_rad));
        const f32 min_heading_deg = HEAD_ON_ANGLE_DEG - P_ESS_AES_HEAD_ON_VEH_HEADING_ANGLE_IN_DEG;
        const bool heading_valid =
            ((abs_heading_deg > min_heading_deg) || qFuzzyCompare(abs_heading_deg, min_heading_deg)) &&
            ((abs_heading_deg < HEAD_ON_ANGLE_DEG) || qFuzzyCompare(abs_heading_deg, HEAD_ON_ANGLE_DEG));

        const f32 abs_lat_vel_mps = MTLI_AbsF32(target_lat_vel_cmps * MTLI_CM_TO_M_F32);
        const bool lat_vel_valid =
            ((abs_lat_vel_mps > 0.0F) || MTLI_IsZeroF32(abs_lat_vel_mps)) &&
            ((abs_lat_vel_mps < P_ESS_AES_HEAD_ON_VEH_LAT_VEL_IN_MPS) || qFuzzyCompare(abs_lat_vel_mps, P_ESS_AES_HEAD_ON_VEH_LAT_VEL_IN_MPS));

        if (host_speed_valid && dtc_valid && ((heading_valid && lat_vel_valid)||(is_opposite_steering_valid)))
        {
            is_valid = TRUE;
        }
    }
    break;

    case CASP_C_PEDESTRIAN:
    {
        const bool host_speed_valid =
            ((host_speed_kph > P_ESS_AES_HEAD_ON_VRU_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VRU_LOWER_IN_KMPH)) &&
            ((host_speed_kph < P_ESS_AES_HEAD_ON_VRU_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VRU_HIGHER_IN_KMPH));

        const f32 dtc_m = dtc_cm * MTLI_CM_TO_M_F32;
        const bool dtc_valid =
            ((dtc_m > 0.0F) || MTLI_IsZeroF32(dtc_m)) &&
            ((dtc_m < P_ESS_AES_HEAD_ON_PD_STABLE_DTC_IN_M) || qFuzzyCompare(dtc_m, P_ESS_AES_HEAD_ON_PD_STABLE_DTC_IN_M));

        const f32 abs_heading_deg = MTLI_AbsF32(MTLI_ConvRadTo180Deg(target_heading_rad));
        const f32 max_heading_deg = HEAD_ON_ANGLE_DEG - P_ESS_AES_HEADON_PD_ABS_REL_ANGLE_DEG;
        const bool heading_valid = (abs_heading_deg < max_heading_deg) || qFuzzyCompare(abs_heading_deg, max_heading_deg);

        if (host_speed_valid && dtc_valid && heading_valid)
        {
            is_valid = TRUE;
        }
    }
    break;

    case CASP_C_BICYCLE:
    {
        const bool host_speed_valid =
            ((host_speed_kph > P_ESS_AES_HEAD_ON_VRU_LOWER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VRU_LOWER_IN_KMPH)) &&
            ((host_speed_kph < P_ESS_AES_HEAD_ON_VRU_HIGHER_IN_KMPH) || qFuzzyCompare(host_speed_kph, P_ESS_AES_HEAD_ON_VRU_HIGHER_IN_KMPH));

        const f32 dtc_m = dtc_cm * MTLI_CM_TO_M_F32;
        const bool dtc_valid =
            ((dtc_m > 0.0F) || MTLI_IsZeroF32(dtc_m)) &&
            ((dtc_m < P_ESS_AES_HEAD_ON_BICYCLE_STABLE_DTC_IN_M) || qFuzzyCompare(dtc_m, P_ESS_AES_HEAD_ON_BICYCLE_STABLE_DTC_IN_M));

        const f32 abs_heading_deg = MTLI_AbsF32(MTLI_ConvRadTo180Deg(target_heading_rad));
        const f32 max_heading_deg = HEAD_ON_ANGLE_DEG - P_ESS_AES_HEADON_PD_ABS_REL_ANGLE_DEG;
        const bool heading_valid = (abs_heading_deg < max_heading_deg) || qFuzzyCompare(abs_heading_deg, max_heading_deg);

        if (host_speed_valid && dtc_valid && heading_valid)
        {
            is_valid = TRUE;
        }
    }
    break;

    default:
        is_valid = FALSE;
        break;
    }

    return is_valid;
}

/**
 * @brief Checks for the Dectivation conditions for AES feature.
 */
inline bool_T AesDeactivationConditions() 
{
    bool_T condition = FALSE;

    if (O_HOST_STANDSTILL
        || O_MANEUVER_EXECUTED
        || O_IS_COLLISION_TARGET_LOST
        || (MTLI_AbsF32(O_STEER_WHEEL_TORQUE_MNM * MTLI_MM_TO_M_F32) >= P_ESS_OVRL_STRTRQ_NM)
        || ((I_THROTTLE_POS_DPCNT / 10) >= P_ESS_OVRL_THROTTLE_POS_PCNT)
        || (O_DRIVING_DIRECTION != CASP_DD_FORWARD)
        || O_YAW_RATE_OFFSET_ABNORMAL
        || O_STEER_WHEEL_OFFSET_ABNORMAL
        || I_ESS_INHIBIT_TO_FAIL
        || I_ESS_INHIBIT_TO_SUSPEND
        || (O_HANDS_OFF_TIME_S * MTLI_SEC_TO_MSEC_F32 >= P_ESS_HANDSOFF_MAX_THRS_MS)
        || ((I_BRAKE_PEDAL_POS_DPCNT / 10) >= P_ESS_OVRL_BRAKE_PEDAL_POS_PCNT)
        || (I_EPS_STATUS != CASP_ES_NORMAL)
        #ifdef AES_SCENARIO
            || (I_STEERING_ALLOWED_IN_LANE == CASP_SIDE_NONE)
        #endif
       )
    {
        condition = TRUE;
    }

    return condition;
}

/**
 * @brief Calculate the threshold position in cm based on vehicle dimensions and AES heading alignment DTC:
 *        const u16 threshold_pos_cm = g_eful_preproc.p_variant_cfg->veh_dimensions.dist_cam_to_rear_axis_cm
 *                                   + g_eful_preproc.p_variant_cfg->veh_dimensions.dist_cam_to_front_bumper_cm
 *                                   - g_eful_preproc.p_cfg->aes_heading_align_dtc_cm;
 *
 * @param dist_cam_to_rear_axis_cm Distance from camera to rear axis in cm.
 * @param dist_cam_to_front_bumper_cm Distance from camera to front bumper in cm.
 * @param aes_heading_align_dtc_cm Heading alignment distance-to-collision threshold in cm.
 * @return Calculated threshold position in cm (u16).
 */
inline u16 ThresholdPosCm(void)
{
    const u32 sum_cm = static_cast<u32>(P_VAR_CFG_DIST_CAM_TO_REAR_AXIS_CM) +
                       static_cast<u32>(P_VAR_CFG_DIST_CAM_TO_FRONT_BUMPER_CM);
    const u32 dtc_cm = static_cast<u32>(P_AES_HEADING_ALIGN_DTC_CM);
    u16 threshold_pos_cm_val = 0U;

    if (sum_cm >= dtc_cm)
    {
        threshold_pos_cm_val = static_cast<u16>(sum_cm - dtc_cm);
    }

    return threshold_pos_cm_val;
}

/**
 * @brief Calculate the target edge position in cm based on the collision target's position and length:
 *        const si32 target_edge_pos_cm = (si32)p_input->collision_target_info->box.pos_with_covar_matrix.x_cm 
 *                                      + (si32)p_input->collision_target_info->box.length_cm;
 *
 * @return Calculated target edge position in cm (si32).
 */
inline si32 TargetEdgePosCm(void)
{
    const si32 pos_x_cm = static_cast<si32>(getCOLLISION_TARGET_INFO()->box.pos_with_covar_matrix.x_cm);
    const si32 length_cm = static_cast<si32>(getCOLLISION_TARGET_INFO()->box.length_cm);
    const si32 target_edge_pos_cm_val = (pos_x_cm - length_cm/2);

    return target_edge_pos_cm_val;
}

/**
 * @brief Calculate the lateral distance from host bumper to target in cm:
 *        const u16 lat_dist_bumper_to_target_cm = (abs_lat_pos_cm > half_combined_width_cm)
 *                                                     ? (abs_lat_pos_cm - half_combined_width_cm)
 *                                                     : 0U;
 *        given:
 *        const u16 abs_lat_pos_cm = (u16)MTLI_AbsSi16(p_input->collision_target_info->box.pos_with_covar_matrix.y_cm);
 *
 * @return Calculated lateral distance from bumper to target in cm (u16).
 */
inline u16 LatDistBumperToTargetCm(void)
{
    const u32 target_width_cm = static_cast<u32>(getCOLLISION_TARGET_INFO()->box.width_cm);
    const u32 vehicle_width_cm = static_cast<u32>(P_VAR_CFG_HOST_WIDTH_CM);
    const u16 half_combined_width_cm= static_cast<u16>((target_width_cm + vehicle_width_cm) / 2U);
    const u16 abs_lat_pos_cm = static_cast<u16>(MTLI_AbsSi16(getCOLLISION_TARGET_INFO()->box.pos_with_covar_matrix.y_cm));
    const u16 lat_dist_bumper_to_target_cm = (abs_lat_pos_cm > half_combined_width_cm)
                                                 ? static_cast<u16>(abs_lat_pos_cm - half_combined_width_cm)
                                                 : 0U;

    return lat_dist_bumper_to_target_cm;
}
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
/**
 * @brief Calculate the estimated offset and friction torque from high and low applied torques.
 *
 * This function solves the system of equations:
 *   T_high = offset + friction
 *   T_low  = offset - friction
 *
 * @param t_high The high/positive torque value applied.
 * @param t_low  The low/negative torque value applied.
 * @return HODL_CalibrationResults containing the calculated offset and friction.
 */
inline HODL_CalibrationResults CalculateHODLCalibration(f32 t_high, f32 t_low)
{
    HODL_CalibrationResults results;
    results.offset = (t_high + t_low) / 2.0f;
    results.friction = (t_high - t_low) / 2.0f;
    return results;
}

class WindowAverageCalculator {
private:
    std::vector<f32> m_buffer;      // Circular buffer to store samples
    u32 m_capacity;                 // User-defined window size (number of samples)
    u32 m_head;                     // Current index to write the next sample
    u32 m_count;                    // Current number of valid samples in the buffer
    f32 m_timeStep;                 // Time step between samples (e.g., DASTE_EXECUTION_TIME_S)

public:
    /**
     * @brief Constructor for the Window Average/Derivative Calculator.
     * @param numSamples The number of samples (N) the tester wants to use in the window.
     * @param timeStep The simulation step time in seconds (defaults to 0.04s for DASTE).
     */
    explicit WindowAverageCalculator(u32 numSamples, f32 timeStep = 0.04f)
        : m_capacity(numSamples), m_head(0U), m_count(0U), m_timeStep(timeStep) 
    {
        if (m_capacity < 1U) {
            m_capacity = 1U;
        }
        m_buffer.resize(m_capacity, 0.0f);
    }

    /**
     * @brief Adds a new sample to the circular buffer.
     * @param sample The latest value.
     */
    void update(f32 sample) {
        m_buffer[m_head] = sample;
        m_head = (m_head + 1U) % m_capacity;
        if (m_count < m_capacity) {
            m_count++;
        }
    }

    /**
     * @brief Resets the buffer and internal counters to support clean test case re-runs.
     */
    void reset() {
        m_head = 0U;
        m_count = 0U;
        std::fill(m_buffer.begin(), m_buffer.end(), 0.0f);
    }

    /**
     * @brief Calculates the mathematical average of all samples in the buffer.
     * @return The average of the samples.
     */
    f32 calculateAverage() const {
        if (m_count == 0U) {
            return 0.0f;
        }
        f32 sum = std::accumulate(m_buffer.begin(), m_buffer.begin() + m_count, 0.0f);
        return sum / static_cast<f32>(m_count);
    }

    /**
     * @brief Calculates the derivative (rate of change) over the configured window:
     *        Derivative = (Latest Sample - Oldest Sample) / Delta Time
     *        This can be used to calculate Jerk from Acceleration, or Acceleration from Speed.
     * @return Current calculated derivative.
     */
    f32 calculateDerivative() const {
        if (m_count < 2U) {
            return 0.0f; // Need at least 2 samples to compute a derivative
        }

        u32 newest_idx = (m_head + m_capacity - 1U) % m_capacity;
        f32 newest_val = m_buffer[newest_idx];

        u32 oldest_idx = (m_count == m_capacity) ? m_head : 0U;
        f32 oldest_val = m_buffer[oldest_idx];

        f32 delta_time = static_cast<f32>(m_count - 1U) * m_timeStep;

        if (delta_time <= 0.0f) {
            return 0.0f;
        }

        return (newest_val - oldest_val) / delta_time;
    }

    // Getters
    u32 getSampleCount() const { return m_count; }
    u32 getCapacity() const { return m_capacity; }
    bool isFull() const { return m_count == m_capacity; }
};

/**
 * @brief Computes the minimum physical time boundary TTC_steer required to achieve the lateral displacement
 *        necessary to clear the collision target, according to Sys_17515.
 *
 * Formula:
 *   TTC_steer = sqrt((2 * y_req_m) / a_y_limit) + t_silent + a_y_limit / (2 * J_y_limit)
 *
 * Where:
 *   y_req_m = (overlap_cm + Safety_Margin_cm) / 100
 *   overlap_cm = overlap_left_cm (if steering_is_allowed == LEFT)
 *                                 = overlap_right_cm (if steering_is_allowed == RIGHT)
 *   Safety_Margin_cm is selected according to target classification:
 *     - CAR / TRUCK / VEHICLE : P_AES_Safety_Distance_VEH_CM (default: 50 cm)
 *     - MOTORBIKE             : P_AES_Safety_Distance_BIKE_CM (default: 50 cm)
 *     - PEDESTRIAN / CYCLIST  : P_AES_Safety_Distance_VRU_CM (default: 50 cm)
 *
 * @param steering_is_allowed Direction of allowed evasion (CASP_side_E: CASP_SIDE_LEFT or CASP_SIDE_RIGHT)
 * @param overlap_left_cm Overlap to the left of the collision target in cm
 * @param overlap_right_cm Overlap to the right of the collision target in cm
 * @param target_classification Classification of collision threat (CASP_classification_E)
 * @param a_y_limit Maximum allowed lateral acceleration in m/s^2 (P_AES_TTC_STEER_MAX_LAT_ACC_MPS2, default: 3.5 m/s^2)
 * @param J_y_limit Maximum lateral jerk in m/s^3 (P_AES_MAX_JERK_MPS3, default: 5.0 m/s^3)
 * @param t_silent Configured driver opportunity buffer time in seconds (P_AES_DRIVER_OPPORTUNITY_BUFFER_S, default: 0.5 s)
 * @param safety_dist_veh_cm Safety margin for vehicle targets in cm (default: 50.0 cm)
 * @param safety_dist_bike_cm Safety margin for motorbike targets in cm (default: 50.0 cm)
 * @param safety_dist_vru_cm Safety margin for VRU targets in cm (default: 50.0 cm)
 * @return f32 Calculated TTC_steer in milliseconds.
 */
inline f32 calculateTTCSteer(
    enum CASP_side_E steering_is_allowed,
    f32 overlap_left_cm,
    f32 overlap_right_cm,
    enum CASP_classification_E target_classification,
    f32 a_y_limit,
    f32 J_y_limit,
    f32 t_silent_s,
    f32 safety_dist_veh_cm,
    f32 safety_dist_bike_cm,
    f32 safety_dist_vru_cm)
{
    f32 overlap_cm = 0.0f;
    f32 safety_margin_cm = 0;
    f32 t_acc_s = 0.0f;

    if (CASP_SIDE_LEFT == steering_is_allowed)
    {
        overlap_cm = overlap_left_cm;
    }
    else if (CASP_SIDE_RIGHT == steering_is_allowed)
    {
        overlap_cm = overlap_right_cm;
    }

    switch (target_classification)
    {
        case CASP_C_MOTORBIKE:
            safety_margin_cm = safety_dist_bike_cm;
            break;
        case CASP_C_PEDESTRIAN:
        case CASP_C_BICYCLE:
            safety_margin_cm = safety_dist_vru_cm;
            break;
        case CASP_C_CAR:
        case CASP_C_TRUCK:
        default:
            safety_margin_cm = safety_dist_veh_cm;
            break;
    }

    const f32 y_req_m = (overlap_cm + safety_margin_cm) / 100.0f;

    if (a_y_limit < 0.0f)
    {
        a_y_limit = F32_EPS;
    }

    MTLI_SqrtF32(&t_acc_s, (2.0F * y_req_m) / a_y_limit);
    f32 t_jerk_s = a_y_limit / (2.0F * J_y_limit);
    f32 ttc_steer_s = t_acc_s + t_jerk_s + t_silent_s;
    f32 ttc_steer_ms = ttc_steer_s * MTLI_SEC_TO_MSEC_F32;

    return ttc_steer_ms;
}

/**
 * @brief Computes the dynamic distance offset threshold (P_MIN_DIST_OFFSET_DEACT_STOP)
 *        used to deactivate/exit ACC Stopping Mode using piecewise linear interpolation
 *        with boundary clipping.
 *
 * @details
 * In ACC Stopping Mode, a deactivation condition (distance expansion / drive-off monitor)
 * triggers when the bumper distance to the target expands beyond the minimum recorded
 * distance by more than this dynamic offset:
 *   current_dist > (min_distance_recorded + dyn_min_dist_offset_deact_stop_m)
 *
 * The function evaluates host vehicle speed against a 3-point calibration table:
 *   - host_speed_kph <= v0      : Clamped to d0
 *   - v0 < host_speed_kph <= v1 : Linear interpolation between (v0, d0) and (v1, d1)
 *   - v1 < host_speed_kph < v2  : Linear interpolation between (v1, d1) and (v2, d2)
 *   - host_speed_kph >= v2      : Clamped to d2
 *
 * Default Calibration Points (SyGLO_4060 / SyGLO_5027):
 *   - Speed breakpoints (P_STOP_DEACT_ON_DIST_VEL_KPH): [ 5.0 kph, 15.0 kph, 30.0 kph ]
 *   - Distance offsets   (P_STOP_DEACT_ON_DIST_M):      [ 5.0 m,   10.0 m,   50.0 m   ]
 *
 * Requirements Traceability:
 *   - Sys_17065: gen_param_min_dist_offset_deact_stop
 *   - SyGLO_4060 / SyGLO_5027: P_MIN_DIST_OFFSET_DEACT_STOP
 *
 * @param host_speed_kph Current host vehicle speed in km/h.
 * @param v0 Velocity breakpoint 0 in km/h (e.g., P_STOP_DEACT_ON_DIST_VEL_KPH[0]).
 * @param d0 Distance offset at v0 in meters (e.g., P_STOP_DEACT_ON_DIST_M[0]).
 * @param v1 Velocity breakpoint 1 in km/h (e.g., P_STOP_DEACT_ON_DIST_VEL_KPH[1]).
 * @param d1 Distance offset at v1 in meters (e.g., P_STOP_DEACT_ON_DIST_M[1]).
 * @param v2 Velocity breakpoint 2 in km/h (e.g., P_STOP_DEACT_ON_DIST_VEL_KPH[2]).
 * @param d2 Distance offset at v2 in meters (e.g., P_STOP_DEACT_ON_DIST_M[2]).
 *
 * @return f32 Interpolated and clamped distance offset in meters.
 */
inline f32 get_P_MIN_DIST_OFFSET_DEACT_STOP_M(
    f32 host_speed_kph,
    f32 v0, f32 d0,
    f32 v1, f32 d1,
    f32 v2, f32 d2)
{
    if (host_speed_kph <= v0)
    {
        return d0;
    }
    else if (host_speed_kph >= v2)
    {
        return d2;
    }
    else if (host_speed_kph <= v1)
    {
        return d0 + (d1 - d0) * (host_speed_kph - v0) / (v1 - v0);
    }
    else
    {
        return d1 + (d2 - d1) * (host_speed_kph - v1) / (v2 - v1);
    }
}

#endif /*I_COMMON_ADSP_H*/