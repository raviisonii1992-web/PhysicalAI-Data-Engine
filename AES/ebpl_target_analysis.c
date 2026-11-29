/******************************************************************************/
/*                                                                            */
/*   VALEO TCE Prague                                                         */
/*   Podebradska 88/55                                                        */
/*   19800 Prague - Hloubetin                                                 */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** 
 * \file ebpl_target_analysis.c
 * \ingroup ebpl
 * \brief target analysis
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/

#include "ebpl_cfg.h"
#include "ebpl_dbg.h"
#include "ebpl_tet_tit_filter.h"
#include "ebpl_target_analysis.h"

#include "mtlifloat.h"
#include "mtlisiconv.h"
#include "mtli.h"
/**
 * \addtogroup ebpl
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/* Max speed target for allowance of lower safety margin (static) */
#define SLOW_TARGRT_MAX_SPEED_MPS   (3.0f * MTLI_KPH_TO_MPS_F32)

/* Tolerance for longitudinal moving targets (15 deg) */
#define THRS_PARALLEL_TRAFFIC_RAD   0.26f
/* Tolerance for slow lonitudinal scenarios as CPLA and CBLA */
#define THRS_SLOW_LONGITUDINAL_MPS  6.9f
/* Min. FCW2 ttc threshold for longitudinal VRU scenarios (CPLA, CBNA), specified by ENCAP */
#define TTC_MIN_FCW2_VRU_LONG_MS   1700U
/* Default Min. FCW2 ttc threshold */
#define TTC_MIN_FCW2_STD_MS        1200U
/* Default min ttc value for brake command. i.e. command higher than prefil */
#define TTC_MIN_BRAKE_THRS_SEC      1.8f

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
struct ebpl_braking_thresholds_S
{
    f32 t_delay_entry;
    f32 t_delay_exit;
    f32 t_brake_to_target_speed;
};
/******************************************************************************/
/*                       Definition of global variables                       */
/******************************************************************************/
u16 ebpl_previous_primary_target_id;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
u16 ebpl_previous_primary_target_id_cv;
bool_T ebpl_primary_tgt_in_cv_fov;
#endif
/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void InitEbplTarget(const struct CAFC_collision_target_S *p_target,
                           const struct EBPL_host_data_S *host_data_in,
                           struct EBPL_target_S* const p_primary_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                           , const bool_T external_tracker_mode
#endif
                           );
static void UpdateTargetBrakeCommand(struct EBPL_target_S *p_target);
static void UpdateTargetWarnCommand(struct EBPL_target_S *p_target);
static void UpdateTargetCommand(struct EBPL_target_S *p_target,
                                const struct EBPL_host_data_S *host_data_in,
                                const u16 previous_primary_target_id,
                                const enum CAFC_fcw_sensitivity_E fcw_sensitivity);
static void UpdateAction(const struct EBPL_target_S *l_primary_target, struct EBPL_command_S *output_command);
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
/**
 * \details Used for calculation of quadratic roots of an input formula.
 * \param[in] x_sq_coeff Coefficent for x squared
 * \param[in] x_coef Coefficent for x
 * \param[in] cons Coefficent for the constant
 * \return Calculated roots
 */
static f32 CalculateQuadraticRoots(f32 x_sq_coeff, f32 x_coef, f32 cons)
{
    f32 discriminant = (x_coef * x_coef) - (4.0f * x_sq_coeff * cons);
    f32 first_root;
    f32 second_root;
    f32 sqrt_result;
    f32 result = 0.0f;
    if (MTLI_IsZeroF32(x_sq_coeff))
    {
        /* This is no quadratic equation, this is a linear one*/
        result = -cons / x_coef;
    }
    else if((MTLI_IsZeroF32(discriminant)) || ((discriminant < 0.0f) && fabsf(discriminant) < 0.0001f))
    {
        result = -x_coef / (2.0f * x_sq_coeff);
    }
    else if(discriminant > 0.0f)
    {
        MTLI_SqrtF32(&sqrt_result, discriminant);
        first_root = (-x_coef + sqrt_result) / (2.0f * x_sq_coeff);
        second_root = (-x_coef - sqrt_result) / (2.0f * x_sq_coeff);

        if (fabsf(first_root) < fabsf(second_root))
        {
            result = first_root;
        }
        else
        {
            result = second_root;
        }
    }
    else
    {
        /* no real roots */
        result = -1000.0f;
    }
    return result;
}

static f32 GetTtcThresholdDelay(f32 target_tti_s, f32 dtc_m, f32 t_jerk_s, f32 accel_host_mps2, f32 dist_safety_margin_m, f32 acc_brake_mps2, f32 vel_host_mps, f32 jerk_mps3)
{
    /* Calcualte the tth threshold for delayed arrival according to the quadratic equation given in UpdateBrakeTtcThresh
     * For this we get the following coefficients:
     *    x_sq_coeff = 0.5 ( a_brake - a_host)
     *    x_coeff =  (a_host - a_brake) * (t_e - t_j) - 0.5 * j * t_j^2
     *    const_coeff = 1/6 * j * t_j^3 + 0.5 * a_host * t_j^2 + 0.5 * a_brake * (t_e - t_j)^2 + (t_e - t_j) * (0.5 * j * t_j^2 + a_host * t_j) + (v_0 * t_e) - DTI + d_safety_margin*/
    f32 delta_t;
    if (t_jerk_s > target_tti_s)
    {
        t_jerk_s = target_tti_s;
        delta_t = 0.0f;
    }
    f32 t_jerk_sq = t_jerk_s * t_jerk_s;
    f32 t_jerk_3 = t_jerk_sq * t_jerk_s;
    delta_t = (target_tti_s - t_jerk_s);
    f32 delta_acc_mps2 = (acc_brake_mps2 - accel_host_mps2);
    f32 jerk_term_3 = ((1.0f/6.0f) * jerk_mps3 * t_jerk_3);
    f32 jerk_term_sq = 0.5f * jerk_mps3 * t_jerk_sq;

    f32 eq_const = jerk_term_3 + (0.5f* accel_host_mps2 * t_jerk_sq) + dist_safety_margin_m + (0.5f * acc_brake_mps2 * (delta_t * delta_t)) + delta_t * (jerk_term_sq + (accel_host_mps2 * t_jerk_s)) + (vel_host_mps * target_tti_s) - dtc_m;
    f32 eq_x_coeff = -(delta_acc_mps2 * delta_t) - (0.5f * jerk_mps3 * t_jerk_sq);
    f32 eq_x_sq_coeff = 0.5f * delta_acc_mps2;

    f32 t_brake_delayed_arrival_s = CalculateQuadraticRoots(eq_x_sq_coeff, eq_x_coeff, eq_const);
    //t_brake_delayed_arrival_s = t_brake_delayed_arrival_s < 0.4f? MTLI_F32_MAX : t_brake_delayed_arrival_s;

    if (t_brake_delayed_arrival_s < -999.99f)
    {
        /* If no time could be calculated, this might be because we would not need to brake long enough to reach the full braking force.
         * Therefore, try the calcuation again, only applying the jerk, but no full brake afterwards.
         *
         * The host movement is split into two parts:
         *    1) The host keeps driving with it's current velocity and acceleration till time t1:
         *          d1 = 0.5* a_host * t1^2 + v_host * t1
         *
         *    2) The host brakes with the given jerk till we reach the end time t_e:
         *          d2 = 1/6 * j * (t_e - t1)^3 + 0.5 * a_host * (t_e -t1)^2 + v_host_t1 * (t_e -t1)
         *          with v_host_t1 = (a_host * t1 + v_host) this is the velocity the host has at the end of the first part of the movement.
         *
         *    We get:
         *    DTI - d_safety_margin = d1 + d2
         *
         *    We need to solve this for t1 the time we want to start braking. For this we get the following coefficients.
         *    x_cub_coeff = -1/6 * j
         *    x_sq_coeff = 0.5 * j * t_e
         *    x_coeff = -0.5 * j * t_e^2
         *    const_coeff = 1/6 * j * t_e^3 + 0.5 * a_host * t_e^2 + (v_0 * t_e) - DTI + d_safety_margin
         */
        struct MTLI_cubic_polynomial_f32_S polynomial;
        struct MTLI_real_roots_f32_S roots;
        f32 tti_sq = target_tti_s * target_tti_s;
        f32 tti_cub = target_tti_s * tti_sq;

        polynomial.a = -(1.0f/6.0f) * jerk_mps3;
        polynomial.b = (0.5f * jerk_mps3 * target_tti_s);
        polynomial.c = -(0.5f * jerk_mps3 * tti_sq);
        polynomial.d = dist_safety_margin_m - dtc_m + ((1.0f/6.0f) * jerk_mps3 * tti_cub) + (0.5f * accel_host_mps2 * tti_sq) + (vel_host_mps * target_tti_s);

        MTLI_CubicRealRootsF32(&polynomial, &roots);

        if (roots.num_roots == 1)
        {
            t_brake_delayed_arrival_s = roots.roots[0];
        }
        else if (roots.num_roots == 2)
        {
            t_brake_delayed_arrival_s = MTLI_MinF32(roots.roots[0], roots.roots[1]);
        }
        else if (roots.num_roots == 3)
        {
            if (roots.roots[1] < roots.roots[2])
            {
                t_brake_delayed_arrival_s = MTLI_MinF32(roots.roots[0], roots.roots[1]);
            }
            else
            {
                t_brake_delayed_arrival_s = MTLI_MinF32(roots.roots[0], roots.roots[2]);
            }
        }
        else
        {
            /* Nothing to be done, takeing only the Jerk part does not help to get a TTC threshold */
        }
    }

    return t_brake_delayed_arrival_s;
}


/**
 * \details Used for calculation of TTC threshold for partial or full braking states.
 * \param[in] p_target Pointer to the target
 * \param[in] brake_decel_cmps2 Full brake deceleration
 * \param[in] vel_host_mps Host velocity
 * \param[in] dist_safety_margin_m Safety Margin
 * \param[in] direction_sign Dircetion sign for forward or backward
 * \param[in] ttc_delay_ms TTC increment added regarding the sensitivity level
 * \return TRUE if we need to match the target speed, FALSE if we need to delay till the target has left the DT.
 */
static bool_T UpdateBrakeTtcThresh(const struct EBPL_target_S *p_target,
                                   struct ebpl_braking_thresholds_S* p_ttc_thresholds,
                                   f32 brake_decel_cmps2,
                                   f32 vel_host_mps,
                                   f32 accel_host_input_mps2,
                                   f32 dist_safety_margin_m,
                                   f32 direction_sign,
                                   u16 previous_primary_target_id,
                                   u8 brake_jerk_dmps3)
{
    bool_T result;
    /*
     * To avoid the collision, we need to fullfill certain criteria:
     *
     *    a) We delay the host's arrival at the point of entry till the target has already entered the driving tube (t_delay).
     *       At the end of the braking maneuver, we should have a distance of d_safety_margin to the target.
     *
     *       Also we need to fullfill one of the follwoing conditions:
     *
     *    b) We try to match the target speed while the target is inside the driving tube before we get closer
     *       than d_safety_margin to the target.
     *
     *    c) We delay the host's arrival at the point of exit till the target has left the driving tube (t_delay).
     *       At the end of the braking maneuver, we should have a distance of d_safety_margin to the target.
     *
     *    Criteria a) allways has to be fulfilled. To decide wether we need to fullfill b) or c) we need to check, if we can match
     *    the speed of the target before it leaves the DT or not. If the target leaves the DT before we are able to match it's speed,
     *    we need to fullfill c) else we need to match the speed (b)).
     */

    f32 jerk_mps3 = -(direction_sign * 0.1f * (f32)(brake_jerk_dmps3)); /* The car can brake with a jerk of 12 m/s^3 */
    f32 acc_brake_mps2 = - brake_decel_cmps2 * direction_sign * MTLI_CM_TO_M_F32;
    f32 accel_host_mps2 = (((p_target->id == previous_primary_target_id) && (accel_host_input_mps2 == (direction_sign * acc_brake_mps2))) || (accel_host_input_mps2 < (direction_sign * acc_brake_mps2))) ? 0.0f : accel_host_input_mps2;

    accel_host_mps2 = ((accel_host_mps2 * acc_brake_mps2) < 0.0f) ? 0.0f : accel_host_mps2;

    f32 delta_acc_mps2 = (acc_brake_mps2 - accel_host_mps2);
    /*
     * a) Delay the host's arrival at the intersection points (entry and exit) till the target passes them (t_delay) and keep
     *    a distance of d_safety_margin to the target.
     *
     *    We need to make sure the host does not reach the position of the target at the intersection point (and keeps a small safety diastance)
     *    So the final host distance is: d_final = DTI - d_safety_margin
     *
     *    The host movement to that point can be split into 3 parts:
     *    1) The host keeps driving with it's current velocity and acceleration:
     *          d1 = 0.5* a_host * t1^2 + v_host * t1
     *
     *    2) The host brakes with the given jerk for t_j till it reaches the max brake force:
     *          d2 = 1/6 * j * t_j^3 + 0.5 * a_host * t_j^2 + v_host_t1 * t_j
     *          with v_host_t1 = (a_host * t1 + v_host) this is the velocity the host has at the end of the first part of the movement.
     *          with time the host has jerk t_j: t_j = (a_brake - a_host) / j
     *
     *    3) The host has reached it's full braking force and continues to brake till the end time t_e (this is the time when the targets has left the DT, to avoid the collision)
     *          d3 = 1/2 * a_brake * (t_e - t_j - t1)^2 + v_host_tj * (t_e -t_j - t1)
     *          with v_host_t_j = (1/2 * j * t_j^2 + a_host * t_j + v_host_t1) this is the velocity the host has at the end of the second part of the movement.
     *
     *    We get:
     *    DTI - d_safety_margin = d1 + d2 + d3
     *
     *    We need to solve this for t1 the time we want to start braking. For this we get the following coefficients.
     *    x_sq_coeff = 0.5 ( a_brake - a_host)
     *    x_coeff =  (a_host - a_brake) * (t_e - t_j) - 0.5 * j * t_j^2
     *    const_coeff = 1/6 * j * t_j^3 + 0.5 * a_host * t_j^2 + 0.5 * a_brake * (t_e - t_j)^2 + (t_e - t_j) * (0.5 * j * t_j^2 + a_host * t_j) + (v_0 * t_e) - DTI + d_safety_margin
     *
     */
    f32 t_jerk_s = fabsf(delta_acc_mps2 / jerk_mps3);
    f32 t_jerk_sq = t_jerk_s * t_jerk_s;
    f32 t_jerk_3 = t_jerk_sq * t_jerk_s;
    f32 jerk_term_3 = ((1.0f/6.0f) * jerk_mps3 * t_jerk_3);
    f32 jerk_term_sq = 0.5f * jerk_mps3 * t_jerk_sq;


    p_ttc_thresholds->t_delay_entry = GetTtcThresholdDelay(p_target->pt_of_entry.target_tti_ms * MTLI_MSEC_TO_SEC_F32, p_target->pt_of_entry.distance_to_intersection_cm * MTLI_CM_TO_M_F32,
                                                           t_jerk_s, accel_host_mps2, dist_safety_margin_m, acc_brake_mps2, vel_host_mps, jerk_mps3);

    p_ttc_thresholds->t_delay_exit = GetTtcThresholdDelay(p_target->pt_of_exit.target_tti_ms * MTLI_MSEC_TO_SEC_F32, p_target->pt_of_exit.distance_to_intersection_cm * MTLI_CM_TO_M_F32,
                                                          t_jerk_s, accel_host_mps2, dist_safety_margin_m, acc_brake_mps2, vel_host_mps, jerk_mps3);

    /*
     * b) Decelerate to target speed and keep a distance of d_safety_margin to the target.
     *
     *    We need to make sure the host speed matches the target speed before the collsion point (and keep a small safety distance)
     *    We use the relative speed for the following calculation. (the is done in the reference frame of the target)
     *    So the final host distance is: d_final = DTC - d_safety_margin
     *
     *    The host movement to that point can be split into 3 part:
     *    1) the host keeps driving with it's current velocity and acceleration:
     *          d1 = 0.5* a_host * t1^2 + v_host * t1
     *
     *    2) The host brakes with the given jerk for t_j till it reaches the max brake force:
     *          d2 = 1/6 * j * t_j^3 + 0.5 * a_host * t_j^2 + v_host_t1 * t_j
     *          with v_host_t1 = (a_host * t1 + v_host) this is the velocity the host has at the end of the first part of the movement.
     *          with time the host has jerk t_j: t_j = (a_brake - a_host) / j
     *
     *    3) The host has reached it's full braking force and continues to brake till it reaches the target velocity (till the relative velocity will be 0)
     *          d3 = - (v_host_t_j^2) / (2 * a_brake)
     *          with the relative velocity of host and target at the end of d2:
     *              v_host_t_j = (1/2 * j * t_j^2 + a_host * t_j + v_host_t1)
     *
     *    We get:
     *    DTC - d_safety_margin = d1 + d2 + d3
     *
     *    We need to solve this for t1 the time we want to start braking. For this we get the following coefficients.
     *    x_sq_coeff = 0.5 * a_host * (1 - (a_host / a_brake))
     *    x_coeff = v_host + (a_host * t_j) - (a_host / a_brake) * (0.5 * j * t_j^2 + a_host * t_j + v_host)
     *    const_coeff = 1/6 * j * t_j^3 + 0.5 * a_host * t_j^2 + v_host * t_j - 1/(2 * a_brake) * (0.5 * j * t_j^2 + a_host * t_j + v_host)^2 - DTI + d_safety_margin
     *
     */

    f32 v_host_rel = vel_host_mps - p_target->projected_velocity_collision_mps;
    f32 jerk_acc_term = (jerk_term_sq + (accel_host_mps2 * t_jerk_s) + v_host_rel);

    f32 x_sq_coeff = 0.5f * accel_host_mps2 * (1.0f - (accel_host_mps2 / acc_brake_mps2));
    f32 x_coeff = v_host_rel + (accel_host_mps2 * t_jerk_s) - (accel_host_mps2 / acc_brake_mps2) * (jerk_acc_term);
    f32 const_coeff = jerk_term_3 + (0.5f * accel_host_mps2 * t_jerk_sq) + (v_host_rel * t_jerk_s) - (1.0f/(2.0f * acc_brake_mps2)) * (jerk_acc_term * jerk_acc_term)
                      - (p_target->pt_of_entry_rel.distance_to_intersection_cm * MTLI_CM_TO_M_F32) + dist_safety_margin_m;

    p_ttc_thresholds->t_brake_to_target_speed = CalculateQuadraticRoots(x_sq_coeff, x_coeff, const_coeff);

    /* Given the ttc threshold for the speed matching we calcualte the absoute position of the host at the end of this manuver and compare it to the distance to the exit point of the target.
     * For this the distance the host is travelling again needs to be split into the three part as before. But now we need to use the absolute speed to calcualte the final distance. */

    f32 vel_after_jerk = jerk_term_sq + (accel_host_mps2 * t_jerk_s) + ((accel_host_mps2 * p_ttc_thresholds->t_brake_to_target_speed) + vel_host_mps);

    f32 dist_host_speed_matched = (0.5f * accel_host_mps2 * (p_ttc_thresholds->t_brake_to_target_speed * p_ttc_thresholds->t_brake_to_target_speed)) + (vel_host_mps * p_ttc_thresholds->t_brake_to_target_speed)
                                  + jerk_term_3 + (0.5f * accel_host_mps2 * t_jerk_sq) + (((accel_host_mps2 * p_ttc_thresholds->t_brake_to_target_speed) + vel_host_mps) * t_jerk_s)
                                  + 0.5f / acc_brake_mps2 * ((p_target->projected_velocity_collision_mps * p_target->projected_velocity_collision_mps) - (vel_after_jerk * vel_after_jerk));

    /* We do not want to use speed matching if the relative velocity has a different sign than the absoulte speed. (This means, the host would need to accelerate not brake.)
     * We also do not want to match the target speed, if it has a different sign then than the host speed. (Meaning we would need to brake to a stop and than start driving in the opposite direction.) */
    if ((dist_host_speed_matched < p_target->pt_of_exit.distance_to_intersection_cm * MTLI_CM_TO_M_F32)
        && ((v_host_rel * vel_host_mps) > 0.0f) && ((vel_host_mps * p_target->projected_velocity_collision_mps) > 0.0f) && ((vel_host_mps * vel_after_jerk) > 0.0f)
        && (p_target->pt_of_entry_rel.time_to_intersection_ms < U16_MAX) && (FALSE == p_target->is_crossing)) /* If for crossing targets, we get no solution to the quadratic equation for exit delay, this means, we don't need to futher brake to avoid the collision. So don't use velocity matching. */
    {
        /* We can match the target speed, before we reach the exit point of the target. So use the speed matching instead of the delay of the exit point. */
        result = TRUE;
    }
    else
    {
        /* The target will exit the DT before we can match it's speed. It's sufficient to delay the arrival at the exit point till the target passed, we don't need to match the speed. */
        result = FALSE;
    }
    return result;
}

/**
 * \details Calculates Safety Margin dependend on the driving direction & the velocity of the host vehicle.
 * \requirements
 * \req{SwDD_CAFS, 174}
 *
 * \param[in]  p_host_data_in    Pointer to host data
 * \param[in]  p_config          Pointer to EBPL config
 * \param[in]  target_speed_mps  Target velocity magnitude [m/s]
 * \return Calculated safety margin
 */
static f32 UpdateSafetyMargin(const struct EBPL_host_data_S *p_host_data_in, const struct EBPL_cfg_S *p_config, const f32 target_speed_mps)
{
    f32 safety_margin_m = 0.0;

    if (p_host_data_in->veh_driving_dir == CAPP_DD_BACKWARD)
    {
        safety_margin_m = -p_config->safety_margin_backward_cm * MTLI_CM_TO_M_F32;
    }
    else
    {
        if (fabsf(p_host_data_in->velocity_long_m_s * MTLI_M_TO_CM_F32) <= p_config->lin_safety_margin_host_speed_start_cmps)
        {
            safety_margin_m = (MTLI_AbsF32(target_speed_mps) < SLOW_TARGRT_MAX_SPEED_MPS) ? 0.5f * p_config->safety_margin_ls_cm * MTLI_CM_TO_M_F32 : p_config->safety_margin_ls_cm * MTLI_CM_TO_M_F32;
        }
        else if (fabsf(p_host_data_in->velocity_long_m_s * MTLI_M_TO_CM_F32) <= p_config->lin_safety_margin_host_speed_end_cmps)
        {
            const f32 host_speed_mps = fabsf(p_host_data_in->velocity_long_m_s);
            const f32 host_speed_start_mps = (f32)p_config->lin_safety_margin_host_speed_start_cmps * MTLI_CM_TO_M_F32;
            const f32 m_psec = (f32)(p_config->safety_margin_hs_cm - p_config->safety_margin_ls_cm) /
                               (f32)(p_config->lin_safety_margin_host_speed_end_cmps - p_config->lin_safety_margin_host_speed_start_cmps);

            safety_margin_m = ((f32)p_config->safety_margin_ls_cm * MTLI_CM_TO_M_F32) +
                              (m_psec * (host_speed_mps - host_speed_start_mps));
        }
        else
        {
            safety_margin_m = p_config->safety_margin_hs_cm * MTLI_CM_TO_M_F32;
        }
    }

    return safety_margin_m;
}

static void UpdateTargetBrakeCommand(struct EBPL_target_S *p_target)
{
    u16 target_ttc_ms = MTLI_ConvFloorF32ToU16(p_target->time_to_collision_s * MTLI_SEC_TO_MSEC_F32);

    if(target_ttc_ms <= p_target->full_brake_ttc_thrs_ms)
    {
        p_target->asscoiated_brake_command = EBPL_FULL_BRAKE_CMD;
    }
    else if(target_ttc_ms <= p_target->part_brake_ttc_thrs_ms)
    {
        p_target->asscoiated_brake_command = EBPL_PARTIAL_BRAKE_CMD;
    }
    else if(target_ttc_ms <= p_target->prefill_ttc_thrs_ms)
    {
        p_target->asscoiated_brake_command = EBPL_PREFILL_CMD;
    }
    else
    {
        p_target->asscoiated_brake_command = EBPL_NO_BRAKE_CMD;
    }
}

static void UpdateTargetWarnCommand(struct EBPL_target_S *p_target)
{
    u16 target_ttc_ms = MTLI_ConvFloorF32ToU16(p_target->time_to_collision_s * MTLI_SEC_TO_MSEC_F32);

    if(target_ttc_ms <= p_target->secondary_warn_ttc_thrs_ms)
    {
        p_target->asscoiated_warn_command = EBPL_SECONDARY_WARN_CMD;
    }
    else if(target_ttc_ms <= p_target->primary_warn_ttc_thrs_ms)
    {
        p_target->asscoiated_warn_command = EBPL_PRIMARY_WARN_CMD;
    }
    else
    {
        p_target->asscoiated_warn_command = EBPL_NO_WARN_CMD;
    }
}

static void UpdateTargetDbsCommand(struct EBPL_target_S *p_target,
                                   const struct EBPL_host_data_S *p_host_data_in,
                                   const struct EBPL_cfg_S *p_config,
                                   const f32 safety_margin_m)
{
    f32 associated_dbs_brake_request_mps2;
    if(p_host_data_in->acceleration_long_m_s2 < -p_config->dbs_min_driver_brake_decel_cmps2 * MTLI_CM_TO_M_F32)
    {
        /* derivation:
         *
         * 1) We have a distance of dtc and a time of ttc to avoid collision with a certain safety margin
         *   ->   dtc = safety_margin + (v_host - v_target) * ttc - 0.5 * a_dbs * ttc^2
         *   -> a_dbs = (dtc - safety margin (v_target - v_host) * ttc) / (-0.5 * ttc^2)
         */
        f32 a_dbs_mps2 = (p_target->distance_to_collision_m - safety_margin_m  +
                          (p_target->projected_velocity_collision_mps - p_host_data_in->velocity_long_m_s) * p_target->time_to_collision_s) /
                         (-0.5f * p_target->time_to_collision_s * p_target->time_to_collision_s);

        a_dbs_mps2 = (a_dbs_mps2 < -p_config->dbs_max_brake_decel_cmps2 * MTLI_CM_TO_M_F32) ? p_config->dbs_max_brake_decel_cmps2 * MTLI_CM_TO_M_F32 : a_dbs_mps2;
#ifdef XEBPL_DBG_ENABLE
        p_target->internal_dbs_brake_request_mps2 = a_dbs_mps2;
#endif
        p_target->associated_dbs_brake_request_mps2 = (a_dbs_mps2 < 2.0f * p_host_data_in->acceleration_long_m_s2) ? a_dbs_mps2 : 0;
    }
    else
    {
        p_target->associated_dbs_brake_request_mps2 = 0;
    }

}

static void UpdateCommandForOneTtcThreshold(struct EBPL_target_S *p_target,
                                            f32 time_to_collision_s,
                                            f32 full_brake_ttc_thrs_s,
                                            f32 part_brake_ttc_thrs_s,
                                            u16 ttc_incr_fcw1_ms,
                                            u16 ttc_incr_fcw2_ms,
                                            u16 ttc_decr_prefill_fcw2_ms,
                                            u16 ttc_incr_proc_delay_ms,
                                            const bool_T pot_collision_from_side)
{
    u16 secondary_warn_max = TTC_MIN_FCW2_STD_MS;
    if (full_brake_ttc_thrs_s == -1000.0f)
    {
        p_target->full_brake_ttc_thrs_ms = 0;
    }
    else
    {
        p_target->full_brake_ttc_thrs_ms = (((time_to_collision_s - full_brake_ttc_thrs_s) < 0.0f) && (pot_collision_from_side == TRUE)) ? 0
                                           : MTLI_AddSatU16(MTLI_ConvFloorF32ToU16((time_to_collision_s - full_brake_ttc_thrs_s) * MTLI_SEC_TO_MSEC_F32), ttc_incr_proc_delay_ms);
    }

    if (part_brake_ttc_thrs_s == -1000.0f)
    {
        p_target->part_brake_ttc_thrs_ms = 0;
    }
    else
    {
        p_target->part_brake_ttc_thrs_ms = (((time_to_collision_s - part_brake_ttc_thrs_s) < 0.0f) && (pot_collision_from_side == TRUE)) ? 0
                                           : MTLI_AddSatU16(MTLI_ConvFloorF32ToU16((time_to_collision_s - part_brake_ttc_thrs_s) * MTLI_SEC_TO_MSEC_F32), ttc_incr_proc_delay_ms);
    }
    /* If part_brake_ttc_thrs_ms <= full_brake_ttc_thrs_ms, partial braking is physically unfeasible prior
     * to full brake intervention. Reset to 0 to prevent misleading residual values (e.g. pure processing delay). */
    if (p_target->part_brake_ttc_thrs_ms <= p_target->full_brake_ttc_thrs_ms)
    {
        p_target->part_brake_ttc_thrs_ms = 0;
    }

    p_target->time_to_collision_s = time_to_collision_s;

    if ((p_target->full_brake_ttc_thrs_ms == 0) && (p_target->part_brake_ttc_thrs_ms == 0))
    {
        p_target->secondary_warn_ttc_thrs_ms = 0;
        p_target->prefill_ttc_thrs_ms = 0;
        p_target->primary_warn_ttc_thrs_ms = 0;
#ifdef XEBPL_DBG_ENABLE
        p_target->fcw1_ttc_incr_ms = 0;
        p_target->fcw2_ttc_incr_ms = 0;
        p_target->ttc_proc_delay_incr_ms = 0;
#endif
    }
    else
    {
        if ((p_target->speed_mps < THRS_SLOW_LONGITUDINAL_MPS) &&
            ((fabsf(p_target->theta_rad) < THRS_PARALLEL_TRAFFIC_RAD) || (fabsf(p_target->theta_rad) > MTLI_PI_F32 - THRS_PARALLEL_TRAFFIC_RAD)))
        {
            secondary_warn_max = TTC_MIN_FCW2_VRU_LONG_MS;
        }

        p_target->secondary_warn_ttc_thrs_ms = MTLI_MaxU16(p_target->full_brake_ttc_thrs_ms + ttc_incr_fcw2_ms, secondary_warn_max);

        p_target->prefill_ttc_thrs_ms = p_target->secondary_warn_ttc_thrs_ms - ttc_decr_prefill_fcw2_ms;
        p_target->primary_warn_ttc_thrs_ms = MTLI_MaxU16(p_target->full_brake_ttc_thrs_ms + ttc_incr_fcw1_ms, p_target->secondary_warn_ttc_thrs_ms);
#ifdef XEBPL_DBG_ENABLE
        p_target->fcw1_ttc_incr_ms = ttc_incr_fcw1_ms;
        p_target->fcw2_ttc_incr_ms = ttc_incr_fcw2_ms;
        p_target->ttc_proc_delay_incr_ms = ttc_incr_proc_delay_ms;
        //p_target->decel_full_brake_cmps2 = full_brake_decel_cmps2;
#endif
    }

    /* update warn, brake and dbs command */
    UpdateTargetBrakeCommand(p_target);
    UpdateTargetWarnCommand(p_target);
}

/**
 * \details Calculates and updates TTC thresholds for all braking and warning states.
 *
 * \requirements
 * \req{SwDD_CAFS, 174}
 * \param[in, out]  p_target  Pointer to input target
 * \param[in]  p_host_data_in  Pointer to host data
 * \param[in] p_config Pointer to EBPL config
 * \param[in] safety_margin_m Safety margin
 * \param[in] fcw_sensitivity Sensitivity level for forward collision warning (FCW) set by the driver
 */
static void UpdateThresholdsAndCommands(struct EBPL_target_S *p_target,
                                        const struct EBPL_host_data_S *p_host_data_in,
                                        const struct EBPL_cfg_S *p_config,
                                        const f32 safety_margin_m,
                                        const u16 previous_primary_target_id,
                                        const enum CAFC_fcw_sensitivity_E fcw_sensitivity)
{
    struct ebpl_braking_thresholds_S ttc_full_thresholds;
    struct ebpl_braking_thresholds_S ttc_partial_thresholds;
    struct EBPL_target_S target_copy;
    const f32 direction_sign = (p_host_data_in->veh_driving_dir == CAPP_DD_BACKWARD) ? -1 : 1;
    u16 ttc_incr_fcw1_ms = 0;
    u16 ttc_incr_fcw2_ms = 0;
    u16 ttc_incr_proc_delay_ms;
    u16 full_brake_decel_cmps2;
    bool_T use_speed_matching;

    if (CAPP_DD_BACKWARD == p_host_data_in->veh_driving_dir)
    {
        ttc_incr_proc_delay_ms = p_config->ttc_incr_proc_delay_bwd_ms;
        full_brake_decel_cmps2 = p_config->full_brake_decel_bwd_cmps2;
    }
    else
    {
        ttc_incr_proc_delay_ms = p_config->ttc_incr_proc_delay_fwd_ms;
        full_brake_decel_cmps2 = p_config->full_brake_decel_fwd_cmps2;
    }

    switch (fcw_sensitivity)
    {
    case CAFC_FCW_SENSITIVITY_HIGH:
        ttc_incr_fcw1_ms = p_config->ttc_incr_fcw1_early_ms;
        ttc_incr_fcw2_ms = p_config->ttc_incr_fcw2_early_ms;
        break;
    case CAFC_FCW_SENSITIVITY_MID:
        ttc_incr_fcw1_ms = p_config->ttc_incr_fcw1_std_ms;
        ttc_incr_fcw2_ms = p_config->ttc_incr_fcw2_std_ms;
        break;
    case CAFC_FCW_SENSITIVITY_LOW:
        ttc_incr_fcw1_ms = p_config->ttc_incr_fcw1_late_ms;
        ttc_incr_fcw2_ms = p_config->ttc_incr_fcw2_late_ms;
        break;
    default:
        ttc_incr_fcw1_ms = p_config->ttc_incr_fcw1_late_ms;
        ttc_incr_fcw2_ms = p_config->ttc_incr_fcw2_late_ms;
        break;
    }

    use_speed_matching = UpdateBrakeTtcThresh(p_target,
                                              &ttc_full_thresholds,
                                              (f32)full_brake_decel_cmps2,
                                              p_host_data_in->velocity_long_m_s,
                                              p_host_data_in->acceleration_long_m_s2,
                                              safety_margin_m,
                                              direction_sign,
                                              previous_primary_target_id,
                                              p_config->brake_jerk_dmps3);

    UpdateBrakeTtcThresh(p_target,
                         &ttc_partial_thresholds,
                         (f32)p_config->partial_brake_decel_cmps2,
                         p_host_data_in->velocity_long_m_s,
                         p_host_data_in->acceleration_long_m_s2,
                         safety_margin_m,
                         direction_sign,
                         previous_primary_target_id,
                         p_config->brake_jerk_dmps3);

    f32 target_tte_s = p_target->pt_of_entry.target_tti_ms * MTLI_MSEC_TO_SEC_F32;
    f32 predicted_host_bumper_m = (p_host_data_in->velocity_long_m_s * target_tte_s) +
                                0.5f * p_host_data_in->acceleration_long_m_s2 * target_tte_s * target_tte_s;
    bool_T pot_collision_from_side = (predicted_host_bumper_m > ((p_target->pt_of_entry.distance_to_intersection_cm) * MTLI_CM_TO_M_F32));

    UpdateCommandForOneTtcThreshold(p_target,
                                    p_target->pt_of_entry.time_to_intersection_ms * MTLI_MSEC_TO_SEC_F32,
                                    ttc_full_thresholds.t_delay_entry,
                                    ttc_partial_thresholds.t_delay_entry,
                                    ttc_incr_fcw1_ms,ttc_incr_fcw2_ms,
                                    p_config->ttc_decr_prefill_fcw2_ms,
                                    ttc_incr_proc_delay_ms,
                                    pot_collision_from_side);
    p_target->distance_to_collision_m = p_target->pt_of_entry.distance_to_intersection_cm * MTLI_CM_TO_M_F32;

    p_target->method = EBPL_DELAY_START;


    memcpy(&target_copy, p_target, sizeof(struct EBPL_target_S));

    if ((use_speed_matching == TRUE) || (target_copy.pt_of_exit.target_tti_ms == 0))
    {
        UpdateCommandForOneTtcThreshold(&target_copy,
                                        target_copy.pt_of_entry_rel.time_to_intersection_ms * MTLI_MSEC_TO_SEC_F32,
                                        ttc_full_thresholds.t_brake_to_target_speed,
                                        ttc_partial_thresholds.t_brake_to_target_speed,
                                        ttc_incr_fcw1_ms,ttc_incr_fcw2_ms,
                                        p_config->ttc_decr_prefill_fcw2_ms,
                                        ttc_incr_proc_delay_ms,
                                        pot_collision_from_side);

        target_copy.distance_to_collision_m = target_copy.pt_of_entry_rel.distance_to_intersection_cm * MTLI_CM_TO_M_F32;

        target_copy.method = EBPL_MATCH_VELOCITY;

    }
    else
    {
        UpdateCommandForOneTtcThreshold(&target_copy,
                                        target_copy.pt_of_exit.time_to_intersection_ms * MTLI_MSEC_TO_SEC_F32,
                                        ttc_full_thresholds.t_delay_exit,
                                        ttc_partial_thresholds.t_delay_exit,
                                        ttc_incr_fcw1_ms,ttc_incr_fcw2_ms,
                                        p_config->ttc_decr_prefill_fcw2_ms,
                                        ttc_incr_proc_delay_ms,
                                        pot_collision_from_side);

        target_copy.distance_to_collision_m = target_copy.pt_of_exit.distance_to_intersection_cm * MTLI_CM_TO_M_F32;

        target_copy.method = EBPL_DELAY_EXIT;

    }

#ifdef XEBPL_DBG_ENABLE
    p_target->fcw1_ttc_incr_ms = ttc_incr_fcw1_ms;
    p_target->fcw2_ttc_incr_ms = ttc_incr_fcw2_ms;
    p_target->ttc_proc_delay_incr_ms = ttc_incr_proc_delay_ms;
    //p_target->decel_full_brake_cmps2 = full_brake_decel_cmps2;
#endif

    if (p_target->pt_of_entry.target_tti_ms == 0)
    {
        /* The target is already in the DT, no reason to try to avoid collision at entry. */
        memcpy(p_target, &target_copy, sizeof(struct EBPL_target_S));
    }
    else if ((target_copy.asscoiated_brake_command != EBPL_NO_BRAKE_CMD) && (target_copy.asscoiated_brake_command > p_target->asscoiated_brake_command))
    {
        memcpy(p_target, &target_copy, sizeof(struct EBPL_target_S));
    }
    else if ((p_target->asscoiated_brake_command == EBPL_NO_BRAKE_CMD) && (target_copy.asscoiated_warn_command != EBPL_NO_WARN_CMD) && (target_copy.asscoiated_warn_command > p_target->asscoiated_warn_command))
    {
        memcpy(p_target, &target_copy, sizeof(struct EBPL_target_S));
    }

    if (p_config->enable_dbs == TRUE)
    {
        UpdateTargetDbsCommand(p_target, p_host_data_in, p_config, safety_margin_m);
    }
}

static void InitPrimaryTarget(struct EBPL_target_S* const p_primary_target)
{
    (void)memset(p_primary_target, 0, sizeof (struct EBPL_target_S));
    p_primary_target->asscoiated_brake_command = EBPL_NO_BRAKE_CMD;
    p_primary_target->asscoiated_warn_command = EBPL_NO_WARN_CMD;
    p_primary_target->id = U32_MAX;
    p_primary_target->has_collision_if_no_brake = FALSE;
    p_primary_target->associated_dbs_brake_request_mps2 = 0.0f;
    p_primary_target->time_to_collision_s = F32_MAX;
}

/**
 * \details Initializes the primary target based on the information provided by the received target from COLT
 *
 * \param[in]  p_target  Pointer to input target provided by COLT
 * \param[in]  host_data_in  Pointer to the host data
 * \param[in]  external_tracker_mode  Flag indicating whether the function is called to process external tracker data
 * \param[out] p_primary_target Pointer to the initialized ebpl primary target
 *
 * \requirements
 * \req{SwDD_CAFS, 174}
 */
static void InitEbplTarget(const struct CAFC_collision_target_S *p_target,
                           const struct EBPL_host_data_S *host_data_in,
                           struct EBPL_target_S* const p_primary_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                           , const bool_T external_tracker_mode
#endif
                           )
{
    (void)memset(p_primary_target, 0, sizeof (struct EBPL_target_S));

    /* Initialize these values for static targets from brad. */
    f32 yaw_rate_rad_s = 0.0f;
    f32 theta_rad = 0.0f;
    f32 speed_m_s = 0.0f;
    f32 acceleration_mps2 = 0.0f;
    f32 length_m = 0.0f;
    bool_T is_valid = FALSE;

    if (p_target->object_data.id < CAFC_PEDESTRIAN_ID_OFFSET)
    {
        struct OBJC_ext_dyn_object_S input_track;
        if (p_target->object_data.id >= OBJC_MAX_NUM_EXTENDED_OBJECTS)
        {
            is_valid = FALSE;
        }
        else
        {
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            is_valid = (TRUE == external_tracker_mode) ?
                           OBJC_GetExtendedDynamicCvObj(&input_track, p_target->object_data.id) :
                           OBJC_GetExtendedDynamicObj(&input_track,  p_target->object_data.id);
#else
            is_valid = OBJC_GetExtendedDynamicObj(&input_track,  p_target->object_data.id);
#endif
        }
        if (is_valid)
        {
            yaw_rate_rad_s = input_track.yaw_rate_rad_s;
            theta_rad = MTLI_ConvDegToRad(input_track.theta_deg);
            speed_m_s = input_track.speed_mm_s * MTLI_MM_TO_M_F32;
            acceleration_mps2 = input_track.acceleration;
            length_m = input_track.length_mm * MTLI_MM_TO_M_F32;
        }
    }
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    else
    {
        struct OBJC_dynamic_object_S input_pd;
        const OBJC_elm_T fusd_elm_idx = p_target->object_data.id - CAFC_PEDESTRIAN_ID_OFFSET;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
        is_valid = (TRUE == external_tracker_mode) ?
                        OBJC_GetDynamicCvObject(&input_pd, fusd_elm_idx) :
                        OBJC_GetDynamicObject(&input_pd, fusd_elm_idx);
#else       
        is_valid = OBJC_GetDynamicObject(&input_pd, fusd_elm_idx);
#endif
        if (is_valid)
        {
            theta_rad = MTLI_ConvU16ToRad(input_pd.orientation_u16f);
            speed_m_s = sqrtf((input_pd.abs_velocity_mm_s.x * input_pd.abs_velocity_mm_s.x) + (input_pd.abs_velocity_mm_s.y * input_pd.abs_velocity_mm_s.y)) * MTLI_MM_TO_M_F32;
            acceleration_mps2 = sqrtf((input_pd.abs_acc_mm_s_2.x * input_pd.abs_acc_mm_s_2.x) + (input_pd.abs_acc_mm_s_2.y * input_pd.abs_acc_mm_s_2.y)) * MTLI_MM_TO_M_F32;
        }
    }
#endif

    /* host angle at collision point */
    f32 yaw_host_collision_rad = host_data_in->yaw_rate_rad_s *  p_target->time_to_collision_ms * MTLI_MSEC_TO_SEC_F32;

    /* relative target angle at collision point */
    f32 yaw_target_collision_rad = MTLI_GetRadInRange(yaw_host_collision_rad - (theta_rad +
                                   yaw_rate_rad_s * p_target->time_to_collision_ms * MTLI_MSEC_TO_SEC_F32));

    p_primary_target->speed_mps = speed_m_s;
    p_primary_target->theta_rad = theta_rad;
    p_primary_target->abs_velocity_x_mps = speed_m_s * MTLI_CosF32Rad(theta_rad);
    /* target speed in host x-direction at collision point */
    p_primary_target->projected_velocity_collision_mps = p_target->projected_target_velocity_cmps * MTLI_CM_TO_M_F32;
    p_primary_target->abs_acceleration_x_collision_mps2 = acceleration_mps2 * MTLI_CosF32Rad(yaw_target_collision_rad);

    p_primary_target->id = p_target->object_data.id;

    p_primary_target->time_to_collision_s = p_target->time_to_collision_ms * MTLI_MSEC_TO_SEC_F32;
    u16 time_to_collision_no_brake_ms = p_target->time_to_collision_no_brake_ms;
    p_primary_target->time_to_collision_no_brake_s = time_to_collision_no_brake_ms * MTLI_MSEC_TO_SEC_F32;
    p_primary_target->has_collision_if_no_brake = time_to_collision_no_brake_ms != U16_MAX;
    p_primary_target->distance_to_collision_m = p_target->distance_to_collision_cm * MTLI_CM_TO_M_F32;
    p_primary_target->pt_of_entry = p_target->pt_of_entry;
    p_primary_target->pt_of_entry_rel = p_target->pt_of_entry_rel;
    p_primary_target->pt_of_exit = p_target->pt_of_exit;
    p_primary_target->is_crossing = (p_target->target_cta_info != CAFC_CTA_NONE);
    p_primary_target->valid = p_target->is_valid;
#ifdef XEBPL_DBG_ENABLE
    p_primary_target->classification = p_target->object_data.classification;
#endif
}

/**
 * \details Updates the target command with calculated saftey margin and updated thresholds.
 *
 * \param[in]  p_target  Pointer to input target provided by COLT
 * \param[in]  host_data_in  Pointer to the host data
 * \param[out] p_primary_target Pointer to the initialized ebpl primary target
 *
 * \requirements
 * \req{SwDD_CAFS, 174}
 */
static void UpdateTargetCommand(struct EBPL_target_S *p_target,
                                const struct EBPL_host_data_S *p_host_data_in,
                                const u16 previous_primary_target_id,
                                const enum CAFC_fcw_sensitivity_E fcw_sensitivity)
{
    struct EBPL_cfg_S g_config;
    EBPL_GetConfig(&g_config);

    /* calculate the required safety margin based on host and target motion */
    const f32 safety_margin_m = UpdateSafetyMargin(p_host_data_in, &g_config, p_target->speed_mps);

    /* calculate TTC based on kinematic model */
    UpdateThresholdsAndCommands(p_target, p_host_data_in, &g_config, safety_margin_m, previous_primary_target_id, fcw_sensitivity);

#ifdef XEBPL_DBG_ENABLE
    p_target->safety_margin_m = safety_margin_m;
#endif
}

static void UpdateAction(const struct EBPL_target_S *l_primary_target, struct EBPL_command_S *output_command)
{
    output_command->associated_target_id = l_primary_target->id;
    output_command->braking_command = l_primary_target->asscoiated_brake_command;
    output_command->target_has_collision_if_no_brake = l_primary_target->has_collision_if_no_brake;
    output_command->warning_command = l_primary_target->asscoiated_warn_command;
    output_command->dbs_brake_cmps2 = (si16)(l_primary_target->associated_dbs_brake_request_mps2 * MTLI_M_TO_CM_F32);
}

/******************************************************************************/
/*                     Definition of interface functions                      */
/******************************************************************************/
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
bool_T EBPL_PrmaryTgtInCvFoV(void)
{
    return ebpl_primary_tgt_in_cv_fov;
}
#endif
/**
 * \details Updates the target analysis. Initialises EBPL target based on the received COLT target.
 * Calls functions to calculate Safety Margin and TTC thresholds for all warning and braking states.
 * Calls function to apply Tet/tit filter.
 *
 * \requirements
 * \req{SwDD_CAFS, 174}
 * \req{SwDD_CAFS, 176}
 *
 * \param[in]  target  Pointer to target
 * \param[in]  host_data_in  Pointer to the host data
 * \param[in]  fcw_sensitivity  Sensitivity level set by the driver
 * \param[in]  external_tracker_mode  Flag indicating whether the function is called to process external tracker data
 * \param[out] output_command Pointer to the output command
 * \param[out] result is the braking target index in the input target list
 */
u8 EBPL_UpdateTargetAnalysis(const struct CAFC_collision_target_list_S *target_list,
                               const struct EBPL_host_data_S *host_data_in,
                               struct EBPL_command_S *output_command,
                               const enum CAFC_fcw_sensitivity_E fcw_sensitivity
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                               , const bool_T external_tracker_mode
#endif
                               )
{
    static struct EBPL_target_S primary_target;
    InitPrimaryTarget(&primary_target);
    bool_T primary_target_found = FALSE;
    u8 result = U8_MAX;
    u16* p_previous_primary_target_id = &ebpl_previous_primary_target_id;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    ebpl_primary_tgt_in_cv_fov = (external_tracker_mode == TRUE)? ebpl_primary_tgt_in_cv_fov : FALSE;
    if(TRUE == external_tracker_mode)
    {
        p_previous_primary_target_id = &ebpl_previous_primary_target_id_cv;
    }
#endif

    for (u8 idx = 0; idx < target_list->num_targets; idx++)
    {
        const struct CAFC_collision_target_S* p_target_in = &target_list->coll_target_list[idx];
        if ((p_target_in->is_filtered == FALSE) && (MTLI_IsZeroF32(host_data_in->velocity_long_m_s) == FALSE) && ((p_target_in->has_collision == TRUE)
                                                    || ((p_target_in->object_data.id == *p_previous_primary_target_id)
                                                     && (p_target_in->time_to_collision_no_brake_ms < U16_MAX) && ((host_data_in->acceleration_long_m_s2 * host_data_in->velocity_long_m_s) < 0.0f))))
        {
            static struct EBPL_target_S target;
            InitEbplTarget(p_target_in, host_data_in, &target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                           , external_tracker_mode
#endif
                           );

            if (target.valid == TRUE)
            {
                /* apply the target handler to update primary target command */
                UpdateTargetCommand(&target, host_data_in, *p_previous_primary_target_id, fcw_sensitivity);
            }
            else
            {
                target.asscoiated_warn_command = EBPL_NO_WARN_CMD;
                target.asscoiated_brake_command = EBPL_NO_BRAKE_CMD;
            }

            if ((target.time_to_collision_s > TTC_MIN_BRAKE_THRS_SEC) && ((target.asscoiated_brake_command == EBPL_PARTIAL_BRAKE_CMD)
                                                        ||(target.asscoiated_brake_command == EBPL_FULL_BRAKE_CMD)))
            {
                target.asscoiated_brake_command = EBPL_PREFILL_CMD;
            }

            if ((target.method == EBPL_DELAY_EXIT) && (MTLI_IsZeroF32(target.distance_to_collision_m)) && (p_target_in->time_to_collision_ms > (TTC_MIN_BRAKE_THRS_SEC * 1000))
                && ((target.asscoiated_brake_command == EBPL_PARTIAL_BRAKE_CMD) ||(target.asscoiated_brake_command == EBPL_FULL_BRAKE_CMD)))
            {
                target.asscoiated_brake_command = EBPL_PREFILL_CMD;
            }
            if ((target.asscoiated_brake_command != EBPL_NO_BRAKE_CMD) || (target.asscoiated_warn_command != EBPL_NO_WARN_CMD))
            {
                primary_target_found = TRUE;
            }

            if (((target.asscoiated_brake_command != EBPL_NO_BRAKE_CMD) && (target.asscoiated_brake_command > primary_target.asscoiated_brake_command)) ||
                ((primary_target.asscoiated_brake_command == EBPL_NO_BRAKE_CMD) && (target.asscoiated_warn_command != EBPL_NO_WARN_CMD) && (target.asscoiated_warn_command > primary_target.asscoiated_warn_command)) ||
                (target.time_to_collision_s < primary_target.time_to_collision_s))
            {
                memcpy(&primary_target, &target, sizeof(struct EBPL_target_S));
                result = idx;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                ebpl_primary_tgt_in_cv_fov = (external_tracker_mode == TRUE) ? ebpl_primary_tgt_in_cv_fov : p_target_in->in_cv_fov;
#endif
            }
        }
    }

    if (primary_target_found == TRUE)
    {
        *p_previous_primary_target_id = primary_target.id;
#ifdef XEBPL_DBG_ENABLE
        if (primary_target.classification == OBJC_DYN_OBJ_PEDESTRIAN)
        {
            EBPL_DbgSetCollisionTargetType(CAFC_COLLISION_TARGET_PEDESTRIAN
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                           , external_tracker_mode
#endif
                                           );
        }
        else
        {
            EBPL_DbgSetCollisionTargetType(CAFC_COLLISION_TARGET_EXTENDED
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                           , external_tracker_mode
#endif
                                           );
        }
#endif
    }
    else
    {
        if (*p_previous_primary_target_id != primary_target.id)
        {
            /* Only put has collision if no brake to false if we have a new target.
             * This way we will keep braking with the same ID even if we do not get a brake command now*/
            primary_target.has_collision_if_no_brake = FALSE;
        }
        *p_previous_primary_target_id = U16_MAX;
    }

    /* update Action based on primary target */
    UpdateAction(&primary_target, output_command);

    /* apply tet/tit filter */
    EBPL_ApplyTetTitFilter(output_command, &primary_target, host_data_in
 #if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                           , external_tracker_mode
#endif
                           );

    /* Push required daste debug data */
#ifdef XEBPL_DBG_ENABLE
    EBPL_DbgSetPrimaryTarget(&primary_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                             , external_tracker_mode
#endif
                             );
#endif

    return result;
}
/**
 * \}
 */
