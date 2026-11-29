/**
 *	@file common_adsp_functions.h
 *	Functions shared between frt test cases.
 */

#ifndef I_COMMON_ADSP_FUNCTIONS_H
#define I_COMMON_ADSP_FUNCTIONS_H

#include "DasteCommon.h"
#include "TestCaseLib.h"
#include "TestCaseLibCommon.h"
#include "casp_ctl.h"
#include "casp_drv.h"
#include "casp_ego.h"
#include "casp_ema.h"
#include "casp_ext.h"
#include "casp_fun.h"
#include "casp_gen.h"
#include "casp_lne.h"
#include "casp_mat.h"
#include "casp_me4.h"
#include "casp_obj.h"
#include "casp_pln.h"
#include "casp_rat.h"
#include "casp_trf.h"
#include "frt_MTLI.h"
#include <map>
#include <math.h>
#include "adsp_signals.h"
#ifdef FUSA_SIL_TEST
#include "frt_fusa.h"
#endif
#ifdef CFG_TYPE_LH
#include "alfu.h"
#endif
#ifdef F_DAS_ADSP_PLATFORM_1
#include "adsp_handler_requests.pb.h"
#include "adsp_hmi_handler_requests.pb.h"
#include "convs_serl_ads_casp_ema_2_proto.h"
#include "convs_serl_ads_casp_ext_2_proto.h"
#include "convs_serl_ads_casp_fun_2_proto.h"
#include "convs_serl_ads_casp_lne_2_proto.h"
#include "convs_serl_ads_casp_trf_2_proto.h"
#include <google/protobuf/struct.pb.h>
#include "front_camera.pb.h"
#endif

/** @name HMI input functions
 *  ADSP_ActivateX provide an interface for requesting activation of the specified driver assistant.
 *      Activation takes about 3 steps.
 *  ADSP_ChangeX enable adjusting targets of the activated systems.
 *  ADSP_DeactivateX request stopping the specified system.
 *
 * Note that some systems share the goal values, so, if you activate more than one, the last sent
 * goals will be used.
 */

/**
 * Requested distance setting from the driver for longitudinal functions.
 */
#ifdef FUSA_SIL_TEST
Q_DECLARE_METATYPE(FRT_FUSA_input_S)
#endif
Q_DECLARE_METATYPE(void *)
Q_DECLARE_METATYPE(QList<void *>)

#ifdef FUSA_SIL_TEST
#define ADSP_BEGIN_UPDATE_FUSA_INPUT                       \
    void update_fusa_input(FRT_FUSA_input_S *p_fusa_input) \
    {
#define ADSP_END_UPDATE_FUSA_INPUT }

#define ADSP_SET_NEW_FUSA_INPUT ADSP_SetUpdateFusaInputFunction(&update_fusa_input);
#endif

#define LOT_INPUT_DATA_SIZE static_cast<u16>(sizeof(struct CASP_lot_fusa_input_data_S))
#define LAT_INPUT_DATA_SIZE static_cast<u16>(sizeof(struct CASP_lat_fusa_input_data_S))

enum ADSP_GoalDistanceRange
{
    DIST_SHORT,
    DIST_MEDIUM,
    DIST_LONG,
    DIST_XLONG
};

enum ADSP_SwitchState
{
    SWITCH_OFF = 0,
    SWITCH_ON = 1
};

/**
 * @brief Set the seat belt status
 *
 * @param status: value of seatbelt status CASP_driver_seatbelt_status_E
 */
void setSeatBeltStatus(CASP_driver_seatbelt_status_E status)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::seatBeltStatus seatBeltStatus;
    seatBeltStatus.set_driver_seatbelt_status(static_cast<serl_ads_proto::CASP_driver_seatbelt_status_E>(status));
    EitpItem item(seatBeltStatus);
    TLIB_CustomCommand<daste::adsp_hmi_handler::seatBeltStatus>("SetSeatBeltStatus", &item);

#else
    QVariantList list;
    list << static_cast<int>(status);
    TLIB_CustomCommand<void>(QString("SetSeatBeltStatus"), list);

#endif
}

/**
 * @brief Set FUSA speed, this interface is to force the input speed to FUSA for testing purpose,
 *        and shall not be used in any other cases
 *
 * @param speed: speed to be passed
 */
void setFusaSpeed(int speed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_fusa_speed_cmps(speed);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("setFusaSpeed", &item);

#else
    QVariantList list;
    list << speed;
    TLIB_CustomCommand<void>(QString("setFusaSpeed"), list);

#endif
}

/**
 * @brief Set FUSA speed, this interface is to force the input speed to FUSA for testing purpose,
 *        and shall not be used in any other cases
 *
 * @param speed: speed to be passed
 */
void setFusaAcceleration(int accel)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_fusa_acceleration_cmps2(accel);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("setFusaAcceleration", &item);

#else
    QVariantList list;
    list << accel;
    TLIB_CustomCommand<void>(QString("setFusaAcceleration"), list);

#endif
}

#ifndef F_DAS_ADSP_PLATFORM_1
/**
 * @brief Get the seat belt status
 *
 * @return CASP_driver_seatbelt_status_E: enum value of seat belt status
 */
CASP_driver_seatbelt_status_E getSeatBeltStatus()
{
    auto res = DasteCommon::instance().getPortEitpCtrl().request("GetSeatBeltStatus");
    if (res.empty() || !res.front().getData().canConvert<int>())
    {
        TLIB_Error("Could not get driver seatbelt status.");
        return CASP_DSS_NOT_AVAILABLE;
    }
    CASP_driver_seatbelt_status_E value = static_cast<CASP_driver_seatbelt_status_E>(res.front().getData().toInt());
    return value;
}
#endif

#ifdef CFG_TYPE_LH
ALFU_dbg_data_S ADSP_GetAlfuDbgData()
{
    struct ALFU_dbg_data_S alfu_dbg{};
    ALFU_GetDebugData(&alfu_dbg);
    return alfu_dbg;
}

void ADSP_SetFunctionFailure(bool enable)
{
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_set_function_failure(enable);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);
}

void ADSP_SetFunctionOverrule(CASP_lat_overrule_func_E value)
{
    QVariantMap args;
    args["HMISetFunctionOverrule"] = static_cast<int>(value);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}
#endif /*CFG_TYPE_LH*/

void ADSP_SetLcsSwitchState(enum ADSP_SwitchState value)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_set_lcs_switch_on(SWITCH_ON == value);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMISetLcsSwitchOn"] = bool(SWITCH_ON == value);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

void ADSP_SetEssSwitchState(enum ADSP_SwitchState value)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMISetEssSwitchOn"] = bool(SWITCH_ON == value);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

void ADSP_SetLkaSwitchState(enum ADSP_SwitchState value)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_set_lka_switch_on(SWITCH_ON == value);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMISetLkaSwitchOn"] = bool(SWITCH_ON == value);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

void ADSP_OverrideLatActForTrt(bool override)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_override_lat_act_for_trt(override);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["OverrideLatActForTrt"] = override;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Press the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressAccDistButton();
 *      @endcode
 */
void ADSP_SetBrakePedalPressed(bool isPressed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_brake_pedal_pressed(isPressed);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetBrakePedalPressed", &item);

#else
    QVariantList argList;
    argList << isPressed;
    TLIB_CustomCommand<void>("SetBrakePedalPressed", argList);

#endif
}
void ADSP_SetBrakePedalPos(u16 percentage)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    if (percentage > 1000)
    {
        TLIB_Fail("Incorrect throttle percentage has been requested");
    }
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_brake_pedal_pos(percentage);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetBrakePedalPos", &item);

#else
    if (percentage > 1000)
    {
        TLIB_Fail("Incorrect throttle percentage has been requested");
    }
    QVariantList list;
    list << percentage;
    TLIB_CustomCommand<void>("SetBrakePedalPos", list);

#endif
}
void ADSP_SetDriverACCMainActivationFlag(bool enable)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_main_active_flag(enable);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["AccMainActivFlag"] = enable;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}
void ADSP_SetFunctionHandOff(si16 value)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_steer_torque_mnm(value);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetFunctionHandOff", &item);

#else
    QVariantList argList1;
    argList1 << value;
    TLIB_CustomCommand<void>("SetFunctionHandOff", argList1);

#endif
}
void ADSP_SetDriverLatInput(struct CASP_driver_lat_input_S LatData)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&LatData);
    adspHandlerRequests.mutable_driver_lat_input()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetLatInput", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["lka_inhibits.inhibit_to_fail"] = QVariant::fromValue(LatData.lka.inhibits.inhibit_to_fail);
    data["lka_inhibits.inhibit_to_suspend"] = QVariant::fromValue(LatData.lka.inhibits.inhibit_to_suspend);

    data["lcs_inhibits.inhibit_to_fail"] = QVariant::fromValue(LatData.lcs.inhibits.inhibit_to_fail);
    data["lcs_inhibits.inhibit_to_suspend"] = QVariant::fromValue(LatData.lcs.inhibits.inhibit_to_suspend);

    data["ess_inhibits.inhibit_to_fail"] = QVariant::fromValue(LatData.ess.inhibits.inhibit_to_fail);
    data["ess_inhibits.inhibit_to_suspend"] = QVariant::fromValue(LatData.ess.inhibits.inhibit_to_suspend);
    data["ess.inhibit_to_heading_alignment"] = QVariant::fromValue(LatData.ess.inhibit_to_heading_alignment);
    
    data["ess.is_active"] = QVariant::fromValue(LatData.ess.is_active);
    data["lka.is_veh_oncoming_enabled"] = QVariant::fromValue(LatData.lka.is_veh_oncoming_enabled);
    data["lka.is_bike_oncoming_enabled"] = QVariant::fromValue(LatData.lka.is_bike_oncoming_enabled);
    data["lka.is_road_edge_enabled"] = QVariant::fromValue(LatData.lka.is_road_edge_enabled);
    data["lka.is_veh_overtake_enabled"] = QVariant::fromValue(LatData.lka.is_veh_overtake_enabled);
    data["lka.is_bike_overtake_enabled"] = QVariant::fromValue(LatData.lka.is_bike_overtake_enabled);
    data["lka.is_vcm_enabled"] = QVariant::fromValue(LatData.lka.is_vcm_enabled);
    data["lka.is_elk_vcm_enabled"] = QVariant::fromValue(LatData.lka.is_elk_vcm_enabled);
    data["lka.is_lanes_enabled"] = QVariant::fromValue(LatData.lka.is_lanes_enabled);
    data["lka.is_elk_lanes_enabled"] = QVariant::fromValue(LatData.lka.is_elk_lanes_enabled);
    data["lka.is_elk_veh_stat_w_offs_enabled"] = QVariant::fromValue(LatData.lka.is_elk_veh_stat_w_offs_enabled);
    data["lka.is_bicycle_enabled"] = QVariant::fromValue(LatData.lka.is_bicycle_enabled);

    data["alca.inhibits.inhibit_to_fail"] = QVariant::fromValue(LatData.alca.inhibits.inhibit_to_fail);
    data["alca.is_active"] = QVariant::fromValue(LatData.alca.is_active);
    data["alca.lane_change_request"] = QVariant::fromValue(static_cast<int>(LatData.alca.lane_change_request));
    data["alca.mode"] = QVariant::fromValue(static_cast<int>(LatData.alca.mode));
    data["alca.ext_transitions.is_lc_finished"] = QVariant::fromValue(static_cast<int>(LatData.alca.ext_transitions.is_lc_finished ));

    data["common.eps_status"] = QVariant::fromValue(static_cast<int>(LatData.common.eps_status));
    data["ldw.is_active"] = QVariant::fromValue(LatData.ldw.is_active);

    data["lcs.shil_inhibit"] = QVariant::fromValue(LatData.lcs.shil_inhibit);
    data["lcs.allow_shil_opposite_deact"] = QVariant::fromValue(LatData.lcs.allow_shil_opposite_deact);
    data["lcs.shil_ext_cancellation_rate"]  = QVariant::fromValue(static_cast<int>(LatData.lcs.shil_ext_cancellation_rate));
    list << data;
    TLIB_CustomCommand<void>("SetLatInput", list);

#endif
}

void ADSP_SetDriverAccInput(struct CASP_driver_acc_input_S AccData)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&AccData);
    adspHandlerRequests.mutable_driver_acc_input()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetAccInput", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["inhibit_preboost"] = QVariant::fromValue(AccData.inhibit_preboost);
    data["inhibit_curve_ctrl_no_pred"] = QVariant::fromValue(AccData.inhibit_curve_ctrl_no_pred);
    data["inhibit_low_speed_curve"] = QVariant::fromValue(AccData.inhibit_low_speed_curve);
    data["inhibit_undertake_prev"] = QVariant::fromValue(AccData.inhibit_undertake_prev);
    data["override_undertake_prev"] = QVariant::fromValue(AccData.override_undertake_prev);

    list << data;
    TLIB_CustomCommand<void>("SetAccInput", list);

#endif
}
void ADSP_SetDriverPAccInput(struct CASP_driver_pacc_input_S pAccData)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&pAccData);
    adspHandlerRequests.mutable_driver_pacc_input()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetPAccInput", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["inhibit_curve_ctrl_pred"] = QVariant::fromValue(pAccData.inhibit_curve_ctrl_pred);

    list << data;
    TLIB_CustomCommand<void>("SetPAccInput", list);

#endif
}

/**
 * @brief set inhifit flags for CASP_accf_generic_input_S
 * @note should be provided all values to avoid unpredictable behaviour
 * @param inhibit_flags CASP_accf_generic_input_S inhibits flag values.
 */
void ADSP_SetAccfGenericInputInhibitFlags(struct CASP_accf_inhibit_flags_S inhibit_flags)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&inhibit_flags);
    adspHandlerRequests.mutable_accf_inhibit_flags()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetAccfGenericInputInhibitFlags", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;
    data["inhibit_suspended"] = QVariant::fromValue(inhibit_flags.inhibit_suspended);
    data["inhibit_waiting"] = QVariant::fromValue(inhibit_flags.inhibit_waiting);
    data["inhibit_failure"] = QVariant::fromValue(inhibit_flags.inhibit_failure);
    data["inhibit_off"] = QVariant::fromValue(inhibit_flags.inhibit_off);
    data["inhibit_is_lost"] = QVariant::fromValue(inhibit_flags.inhibit_is_lost);
    data["inhibit_fallback"] = QVariant::fromValue(inhibit_flags.inhibit_fallback);
    data["inhibit_short_autorest"] = QVariant::fromValue(inhibit_flags.inhibit_short_autorest);
    data["inhibit_short_autorest"] = QVariant::fromValue(inhibit_flags.inhibit_short_autorest);
    data["inhibit_ext_autorest"] = QVariant::fromValue(inhibit_flags.inhibit_ext_autorest);
    data["allow_rts_w_brake_pedal"] = QVariant::fromValue(inhibit_flags.allow_rts_w_brake_pedal);
    data["inhibit_is_lost_slope"] = QVariant::fromValue(inhibit_flags.inhibit_is_lost_slope);
    list << data;
    TLIB_CustomCommand<void>("SetAccfGenericInputInhibitFlags", list);

#endif
}

/**
 * @brief set transition flags for CASP_accf_generic_input_S
 * @note should be provided all values to avoid unpredictable behaviour
 * @param transition_flags CASP_accf_generic_input_S transition flag values.
 */
void ADSP_SetAccfGenericInputTransitionFlags(struct CASP_accf_transition_flags_S transition_flags)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&transition_flags);
    adspHandlerRequests.mutable_accf_transition_flags()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>(
        "SetAccfGenericInputTransitionFlags", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;
    data["off_to_suspended"] = QVariant::fromValue(transition_flags.off_to_suspended);
    data["suspended_to_waiting"] = QVariant::fromValue(transition_flags.suspended_to_waiting);
    data["waiting_to_suspended"] = QVariant::fromValue(transition_flags.waiting_to_suspended);
    data["to_sys_failure"] = QVariant::fromValue(transition_flags.to_sys_failure);
    data["to_off"] = QVariant::fromValue(transition_flags.to_off);
    data["ctrl_to_fallback"] = QVariant::fromValue(transition_flags.ctrl_to_fallback);
    data["override_active"] = QVariant::fromValue(transition_flags.override_active);
    data["standby_to_hold"] = QVariant::fromValue(transition_flags.standby_to_hold);
    data["standby_to_ready_to_start"] = QVariant::fromValue(transition_flags.standby_to_ready_to_start);
    data["fallback_to_standby"] = QVariant::fromValue(transition_flags.fallback_to_standby);
    data["ctrl_to_waiting"] = QVariant::fromValue(transition_flags.ctrl_to_waiting);
    data["ctrl_to_suspended"] = QVariant::fromValue(transition_flags.ctrl_to_suspended);
    data["follow_to_ready_to_start"] = QVariant::fromValue(transition_flags.follow_to_ready_to_start);
    data["hold_to_follow"] = QVariant::fromValue(transition_flags.hold_to_follow);
    data["ready_to_start_to_cruise"] = QVariant::fromValue(transition_flags.ready_to_start_to_cruise);
    data["ready_to_start_to_follow"] = QVariant::fromValue(transition_flags.ready_to_start_to_follow);
    data["standby_to_ctrl"] = QVariant::fromValue(transition_flags.standby_to_ctrl);

    list << data;
    TLIB_CustomCommand<void>("SetAccfGenericInputTransitionFlags", list);

#endif
}

/**
 * @brief Sets the target lane bias for the ACC and/or HWA.
 * @param newGoalDistance Driver defined goal distance range.
 *  Represents an abstract distance characteristic : short, medium, long, or very long range.
 *  For possible values, see @sa ADSP_GoalDistanceRange
 */
void ADSP_ChangeGoalDistanceRange(ADSP_GoalDistanceRange newGoalDistance)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIGoalDistance"] = static_cast<int>(newGoalDistance);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/**
 * @brief Sets the target speed for ACC and/or HWA.
 * @param newGoalSpeed Velocity the vehicle shall reach, kmph.
 *  Range: [0, 1100]
 */
void ADSP_ChangeGoalSpeed(Speed newGoalSpeed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    int value = static_cast<int>(newGoalSpeed());
    if (value < 0)
    {
        TLIB_Error(QString("Invalid goal speed value in ADSP_ChangeGoalSpeed: %1").arg(value));
    }
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_goal_speed(value);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    // Sending as an int as expected on the receiving side.
    int value = static_cast<int>(newGoalSpeed());
    if (value < 0)
    {
        TLIB_Error(QString("Invalid goal speed value in ADSP_ChangeGoalSpeed: %1").arg(value));
    }
    else
    {
        args["HMIGoalSpeed"] = value;
    }
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Requests activation of the Adaptive Cruise Control with the specified goals.
 *
 *      Usage:
 *      @code
 *      ADSP_ActivateACC(50_kmph, DIST_LONG);
 *      @endcode
 * @param goalSpeed Driver defined velocity the vehicle shall reach, kmph. @sa ADSP_ChangeGoalSpeed
 * @param goalDistance Driver defined goal distance range. @sa ADSP_GoalDistanceRange
 */
void ADSP_ActivateACC(Speed goalSpeed, ADSP_GoalDistanceRange goalDistance)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    ADSP_ChangeGoalSpeed(goalSpeed);

#else
    QVariantMap args;
    args["HMIActivationACC"] = true;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

    ADSP_ChangeGoalDistanceRange(goalDistance);
    ADSP_ChangeGoalSpeed(goalSpeed);

#endif
}

/** @brief Press the resume button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressResumeButton();
 *      @endcode
 */
void ADSP_PressResumeButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIPressResumeButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the Plus button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleasePlusButton();
 *      @endcode
 */
void ADSP_ReleaseResumeButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_resume_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseResumeButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Press the plus button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressPlusButton();
 *      @endcode
 */
void ADSP_PressPlusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_press_plus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIPressPlusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the Plus button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleasePlusButton();
 *      @endcode
 */
void ADSP_ReleasePlusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_plus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleasePlusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Press the minus button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressMinusButton();
 *      @endcode
 */
void ADSP_PressMinusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_press_minus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIPressMinusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the Minus button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseMinusButton();
 *      @endcode
 */
void ADSP_ReleaseMinusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_minus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseMinusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the set button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseSetButton();
 *      @endcode
 */
void ADSP_ReleaseSetButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_set_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseSetButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Press the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressAccDistButton();
 *      @endcode
 */
void ADSP_PressAccDistButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIPressAccDistButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Release the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseAccDistButton();
 *      @endcode
 */
void ADSP_ReleaseAccDistButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIReleaseAccDistButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Release the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseAccDecreaseDistButton();
 *      @endcode
 */
void ADSP_ReleaseAccDecreaseDistButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_acc_decrease_dist_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseAccDecreaseDistButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Press the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressAccIncreaseDistButton();
 *      @endcode
 */
void ADSP_PressAccIncreaseDistButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIPressAccIncreaseDistButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Release the ACC distance button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseAccIncreaseDistButton();
 *      @endcode
 */
void ADSP_ReleaseAccIncreaseDistButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_acc_increase_dist_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseAccIncreaseDistButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

#ifndef F_DAS_ADSP_PLATFORM_1
/** @brief Press the IACC enable button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressIaccEnableButton();
 *      @endcode
 */
void ADSP_PressIaccEnableButton(void)
{
    QVariantMap args;
    args["HMIPressIaccEnableButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Release the IACC enable button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseIaccEnableButton();
 *      @endcode
 */
void ADSP_ReleaseIaccEnableButton(void)
{
    QVariantMap args;
    args["HMIReleaseIaccEnableButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Press the IACC confirm button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressIaccConfirmButton();
 *      @endcode
 */
void ADSP_PressIaccConfirmButton(void)
{
    QVariantMap args;
    args["HMIPressIaccConfirmButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Release the IACC confirm button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseIaccConfirmButton();
 *      @endcode
 */
void ADSP_ReleaseIaccConfirmButton(void)
{
    QVariantMap args;
    args["HMIReleaseIaccConfirmButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Press the IACC reject button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressIaccRejectButton();
 *      @endcode
 */
void ADSP_PressIaccRejectButton(void)
{
    QVariantMap args;
    args["HMIPressIaccRejectButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Release the IACC reject button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseIaccRejectButton();
 *      @endcode
 */
void ADSP_ReleaseIaccRejectButton(void)
{
    QVariantMap args;
    args["HMIReleaseIaccRejectButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}
#endif
/** @brief Press the IACC offset minus button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressIaccOffsetMinusButton();
 *      @endcode
 */
void ADSP_PressIaccOffsetMinusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_press_iacc_offset_minus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIPressIaccOffsetMinusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the IACC offset minus button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseIaccOffsetMinusButton();
 *      @endcode
 */
void ADSP_ReleaseIaccOffsetMinusButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIReleaseIaccOffsetMinusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Press the IACC offset plus button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressIaccOffsetPlusButton();
 *      @endcode
 */
void ADSP_PressIaccOffsetPlusButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_press_iacc_offset_plus_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIPressIaccOffsetPlusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Release the IACC offset plus button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseIaccOffsetPlusButton();
 *      @endcode
 */
void ADSP_ReleaseIaccOffsetPlusButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIReleaseIaccOffsetPlusButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Set IACC confirmation mode.
 *
 *      Usage:
 *      @code
 *      ADSP_SetIaccConfirmMode();
 *      @endcode
 *  @param mode   IACC confirmation mode
 */
void ADSP_SetIaccConfirmMode(uint mode)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIIaccConfirmMode"] = static_cast<int>(mode);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/**
 * @brief Enum to define speed limit input type
 */
enum ADSP_speed_limit_input_type_E
{
    /**
     * Default, Camera input is filled by ME simulation
     */
    ADSP_SLIT_DEFAULT = 0,
    /**
     * Use FSA input, Camera input is filled by FSA simulation, used for adaptive Speed Limit input.
     */
    ADSP_SLIT_FSA = 1
};

/** @brief Sets the type of speed limit input. Has to be called at the beginning.
 *
 *      Usage:
 *      @code
 *      ADSP_SetSpeedLimitInputType(type);
 *      @endcode
 */
void ADSP_SetSpeedLimitInputType(enum ADSP_speed_limit_input_type_E type)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_speed_limit_input_type((type == ADSP_SLIT_FSA ? 1 : 0));
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    switch (type)
    {
    case ADSP_SLIT_FSA:
        args["HMISetSpeedLimitInputType"] = 1;
        break;
    case ADSP_SLIT_DEFAULT:
    default:
        args["HMISetSpeedLimitInputType"] = 0;
        break;
    }
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/**
 * @brief Sets the target lane bias for the LKA.
 * @param newlaneBias Desired bias of the car from the lane center, in cm.
 *  positive is to the left; negative is on the right
 *  Range: [-200, 200]
 */
void ADSP_ChangeLaneBias(Distance newLaneBias)
{
    // Sending as an int as expected on the receiving side.
    // Converting to cm (by default the distance is in mm).
    int value_cm = static_cast<int>(newLaneBias.toCm());
    if (value_cm < -200 || value_cm > 200)
    {
        TLIB_Error(QString("Invalid goal lane bias in ADSP_ChangeLaneBias: %1").arg(value_cm));
    }
    else
    {
#ifndef F_DAS_ADSP_PLATFORM_1
        QVariantMap args;
        args["HMILaneBias"] = value_cm;
        QVariantList argList;
        argList << QVariant::fromValue(args);
        TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
    }
}

/**
 * @brief Changes the Lane qualities of the road to the specified values.
 * The lane quality of the road lanes are set to HIGH by default.
 * @param laneQualityL Desired Lane quality of the left Lane.
 * @param laneQualityR Desired Lane quality of the right Lane.
 * @param laneQualityLL Desired Lane quality of the next left Lane.
 * @param laneQualityRR Desired Lane quality of the next right Lane.
 */
void ADSP_SetLaneQuality(
#ifdef F_DAS_ADSP_PLATFORM_1
    OBJC_me4_lane_quality_E laneQualityL = OBJC_MLQ_HIGH,
        OBJC_me4_lane_quality_E laneQualityR = OBJC_MLQ_HIGH,
        OBJC_me4_lane_quality_E laneQualityLL = OBJC_MLQ_HIGH,
        OBJC_me4_lane_quality_E laneQualityRR = OBJC_MLQ_HIGH
#else
    CASP_me4_lane_quality_E laneQualityL = CASP_MLQ_HIGH,
    CASP_me4_lane_quality_E laneQualityR = CASP_MLQ_HIGH,
    CASP_me4_lane_quality_E laneQualityLL = CASP_MLQ_HIGH,
    CASP_me4_lane_quality_E laneQualityRR = CASP_MLQ_HIGH
#endif
)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    google::protobuf::Struct laneQuality;

    laneQuality.mutable_fields()->operator[]("laneQualityLeft").set_number_value(static_cast<int>(laneQualityL));
    laneQuality.mutable_fields()->operator[]("laneQualityRight").set_number_value(static_cast<int>(laneQualityR));
    laneQuality.mutable_fields()->operator[]("laneQualityLeftLeft").set_number_value(static_cast<int>(laneQualityLL));
    laneQuality.mutable_fields()->operator[]("laneQualityRightRight").set_number_value(static_cast<int>(laneQualityRR));
    EitpItem item(laneQuality);
    TLIB_CustomCommand<google::protobuf::Struct>("SetLaneQuality", &item);
#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["laneQualityLeft"] = QVariant::fromValue(static_cast<int>(laneQualityL));
    data["laneQualityRight"] = QVariant::fromValue(static_cast<int>(laneQualityR));
    data["laneQualityLeftLeft"] = QVariant::fromValue(static_cast<int>(laneQualityLL));
    data["laneQualityRightRight"] = QVariant::fromValue(static_cast<int>(laneQualityRR));

    list << data;
    TLIB_CustomCommand<void>("SetLaneQuality", list);
#endif
}

/** @brief Activate the blinker up button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressBlinkerLeverUpButton();
 *      @endcode
 */
void ADSP_PressBlinkerLeverUpButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIPressBlinkerLeverUpButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Release the blinker up button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseBlinkerLeverUpButton();
 *      @endcode
 */
void ADSP_ReleaseBlinkerLeverUpButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_blinker_lever_up_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseBlinkerLeverUpButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Activate the blinker down button.
 *
 *      Usage:
 *      @code
 *      ADSP_PressBlinkerLeverDownButton();
 *      @endcode
 */
void ADSP_PressBlinkerLeverDownButton(void)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantMap args;
    args["HMIPressBlinkerLeverDownButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
#endif
}

/** @brief Release the blinker down button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseBlinkerLeverDownButton();
 *      @endcode
 */
void ADSP_ReleaseBlinkerLeverDownButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_blinker_lever_down_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseBlinkerLeverDownButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

#ifndef F_DAS_ADSP_PLATFORM_1
/**
 * @brief Requests activation of the Highway Assist with the specified goals.
 *
 *      Usage:
 *      @code
 *      ADSP_ActivateHWA(100_kmph, DIST_MEDIUM, 50_cm);
 *      @endcode
 * @param goalSpeed Driver defined velocity the vehicle shall reach, kmph. @sa ADSP_ChangeGoalSpeed
 * @param goalDistance Driver defined goal distance range. @sa ADSP_GoalDistanceRange
 * @param laneBias Desired bias of the car from the lane center, in cm. @sa ADSP_ChangeLaneBias
 */
void ADSP_ActivateHWA(Speed goalSpeed, ADSP_GoalDistanceRange goalDistance, Distance laneBias)
{
    QVariantMap args;
    args["HMIActivationHWA"] = true;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
    ADSP_ChangeGoalSpeed(goalSpeed);
    ADSP_ChangeGoalDistanceRange(goalDistance);
    ADSP_ChangeLaneBias(laneBias);
}


/** Requests deactivation of the Adaptive Cruise Control. */
void ADSP_DeactivateACC()
{
    QVariantMap args;
    args["HMIActivationACC"] = false;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** Requests deactivation of the Highway Assist. */
void ADSP_DeactivateHWA()
{
    QVariantMap args;
    args["HMIActivationHWA"] = false;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}
#endif

void ADSP_ResetHmiInputs()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_reset_inputs();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIResetInputs"] = false;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/**
 * @brief Set throttle position.
 * Range: [0, 1000]
 * Unit: Decipercent
 * @param pos set throttle position in range [0, 1000].
 * @note In case value not in range testcase will be failed with TLIB_Fail()
 */
void ADSP_SetThrottlePosPercentage(u16 percentage)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_throttle_pos_dpcnt(percentage);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetThrottlePosPercentage", &item);

#else
    if (percentage > 1000)
    {
        TLIB_Fail("Incorrect throttle percentage has been requested");
    }
    QVariantList list;
    list << percentage;
    TLIB_CustomCommand<void>("SetThrottlePosPercentage", list);

#endif
}

/**
 * @brief Set AEB functional data
 * @param data of AEB functional data
 */
void ADSP_SetExtAebEssInput(struct CASP_ext_aeb_ess_input_S aebData)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&aebData);
    adspHandlerRequests.mutable_ext_aeb_ess_input()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetExtAebEssInput", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["aebData.aeb_state"] = QVariant::fromValue(int(aebData.aeb_state));
    data["aebData.aeb_trigger_source"] = QVariant::fromValue(int(aebData.aeb_trigger_source));
    data["aebData.aeb_target_id"] = QVariant::fromValue(aebData.aeb_target_id);
    data["aebData.is_aeb_braking"] = QVariant::fromValue(int(aebData.is_aeb_braking));
    data["aebData.is_aeb_warning"] = QVariant::fromValue(int(aebData.is_aeb_warning));
    data["aebData.is_aeb_available"] = QVariant::fromValue(int(aebData.is_aeb_available));
    data["aebData.decel_request_cmps2"] = QVariant::fromValue(int(aebData.decel_request_cmps2));
    data["aebData.time_to_collision_ms"] = QVariant::fromValue(int(aebData.time_to_collision_ms));
    data["aebData.decel_state"] = QVariant::fromValue(int(aebData.decel_state));

    list << data;
    TLIB_CustomCommand<void>("SetExtAebEssInput", list);

#endif
}

void ADSP_SetAesEssFreePathInput(struct CASP_aes_ess_free_path_S aesData)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&aesData);
    adspHandlerRequests.mutable_aes_ess_free_path_input()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetAesEssFreePathInput", &item);
#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["time_to_collision_ms"] = QVariant::fromValue(aesData.time_to_collision_ms);
    data["trgt_lat_dst_to_left_at_ego_cm"] = QVariant::fromValue(aesData.trgt_lat_dst_to_left_at_ego_cm);
    data["trgt_lat_dst_to_right_at_ego_cm"] = QVariant::fromValue(aesData.trgt_lat_dst_to_right_at_ego_cm);
    data["trgt_lat_dst_to_left_at_col_cm"] = QVariant::fromValue(aesData.trgt_lat_dst_to_left_at_col_cm);
    data["trgt_lat_dst_to_right_at_col_cm"] = QVariant::fromValue(aesData.trgt_lat_dst_to_right_at_col_cm);
    data["steering_offset_to_left_cm"] = QVariant::fromValue(aesData.steering_offset_to_left_cm);
    data["steering_offset_to_right_cm"] = QVariant::fromValue(aesData.steering_offset_to_right_cm);
    data["free_path_to_left_cm"] = QVariant::fromValue(aesData.free_path_to_left_cm);
    data["free_path_to_right_cm"] = QVariant::fromValue(aesData.free_path_to_right_cm);
    data["target_classification"] = QVariant::fromValue(int(aesData.target_classification));
    data["steering_allowed_in_lane"] = QVariant::fromValue(int(aesData.steering_allowed_in_lane));

    list << data;
    TLIB_CustomCommand<void>("SetAesEssFreePathInput", list);
#endif
}

void ADSP_SetSteeringSpeed(si16 steerSpeed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_steer_speed_ddegps(steerSpeed);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetSteeringSpeed", &item);

#else
    QVariantList list;
    list << steerSpeed;
    TLIB_CustomCommand<void>("SetSteeringSpeed", list);

#endif
}

/**
 * @brief Set max set speed.
 * Range: [0, 255]
 * Unit: kmph
 * @param max_set_speed set max set speed.
 */
void ADSP_SetMaxSetSpeed(u8 max_set_speed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_max_set_speed(max_set_speed);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["SetMaxSetSpeed"] = max_set_speed;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/**
 * @brief Set min set speed.
 * Range: [0, 255]
 * Unit: kmph
 * @param min_set_speed set min set speed.
 */
void ADSP_SetMinSetSpeed(u8 min_set_speed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_min_set_speed(min_set_speed);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["SetMinSetSpeed"] = min_set_speed;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/**
 * Provides the current country we are in.
 */
void ADSP_SetCurrentCountry(CASP_map_horizon_country_E current_country)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_current_country(static_cast<serl_ads_proto::CASP_map_horizon_country_E>(current_country));
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetCurrentCountry", &item);

#else
    QVariantList list;
    list << static_cast<int>(current_country);
    TLIB_CustomCommand<void>(QString("SetCurrentCountry"), list);

#endif
}
void ADSP_SetSpeedLimitList(CASP_speed_limit_list_S speed_limits)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&speed_limits);
    adspHandlerRequests.mutable_speed_limits()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetSpeedLimitList", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;
    u8 NUM_SPEED_LIMIT = std::min(speed_limits.num_speed_limits, static_cast<u8>(CASP_TI_MAX_SPEED_LIMITS));

    data["num_speed_limits"] = QVariant::fromValue(NUM_SPEED_LIMIT);
    for (int idx = 0U; (idx < NUM_SPEED_LIMIT); idx++)
    {
        data["offset_dist_start_cm_" + QString::number(idx)] = speed_limits.speed_limit_list[idx].offset_dist_start_cm;
        data["y_dist_cm_" + QString::number(idx)] = speed_limits.speed_limit_list[idx].y_dist_cm;
        data["id_" + QString::number(idx)] = speed_limits.speed_limit_list[idx].id;
        data["speed_limit_" + QString::number(idx)] = speed_limits.speed_limit_list[idx].speed_limit;
        data["speed_unit_" + QString::number(idx)] = static_cast<u8>(speed_limits.speed_limit_list[idx].speed_unit);
        data["speed_limit_existence_conf_" + QString::number(idx)] =
            static_cast<u8>(speed_limits.speed_limit_list[idx].speed_limit_existence_conf);
        data["sign_source_" + QString::number(idx)] = static_cast<u8>(speed_limits.speed_limit_list[idx].sign_source);
        data["vehicle_specific_" + QString::number(idx)] =
            static_cast<u8>(speed_limits.speed_limit_list[idx].vehicle_specific);
        data["time_specific_" + QString::number(idx)] =
            static_cast<u8>(speed_limits.speed_limit_list[idx].time_specific);
        data["condition_" + QString::number(idx)] = static_cast<u8>(speed_limits.speed_limit_list[idx].condition);
    }

    list << data;
    TLIB_CustomCommand<void>("SetSpeedLimitList", list);

#endif
}

/**
 * Provides the curve data through map horizon.
 */
void ADSP_SetMapHorizonInfo(struct CASP_map_horizon_info_S mapdata, u8 number_of_curves)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&mapdata);
    adspHandlerRequests.mutable_map_horizon_info()->mutable_map_info()->CopyFrom(*protoData);
    adspHandlerRequests.mutable_map_horizon_info()->set_number_of_curves(number_of_curves);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetMapHorizonInfo", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    // Curve data
    data["curvature"] = QVariant::fromValue(mapdata.curves_ahead[0].curvature);
    data["curve_start_m"] = QVariant::fromValue(mapdata.curves_ahead[0].curve_start_m);
    data["curve_end_m"] = QVariant::fromValue(mapdata.curves_ahead[0].curve_end_m);
    data["curvature_1"] = QVariant::fromValue(mapdata.curves_ahead[1].curvature);
    data["curve_start_m_1"] = QVariant::fromValue(mapdata.curves_ahead[1].curve_start_m);
    data["curve_end_m_1"] = QVariant::fromValue(mapdata.curves_ahead[1].curve_end_m);
    data["curvature_2"] = QVariant::fromValue(mapdata.curves_ahead[2].curvature);
    data["curve_start_m_2"] = QVariant::fromValue(mapdata.curves_ahead[2].curve_start_m);
    data["curve_end_m_2"] = QVariant::fromValue(mapdata.curves_ahead[2].curve_end_m);
    data["number_of_curves"] = QVariant::fromValue(number_of_curves);

    data["lanes_segments_count"] = QVariant::fromValue(mapdata.lanes_segments_count);
    data["lanes_segments[0]_num_lanes"] = QVariant::fromValue(mapdata.lanes_segments[0].num_lanes);
    data["lanes_segments[0]_dist_to_end_m"] = QVariant::fromValue(mapdata.lanes_segments[0].dist_to_end_m);
    data["road_class"] = QVariant::fromValue(static_cast<int>(mapdata.road_class));
    data["road_type"] = QVariant::fromValue(static_cast<int>(mapdata.road_type));
    data["gps_position_valid"] = QVariant::fromValue(mapdata.gps_position.valid);

    u8 STUBS_COUNT = std::min(mapdata.stubs_count, static_cast<u8>(CASP_DIGMAP_MAX_STUBS_INFO));
    data["stubs_count"] = QVariant::fromValue(STUBS_COUNT);
    for (int idx = 0U; (idx < STUBS_COUNT); idx++)
    {
        data["offset_m_" + QString::number(idx)] = mapdata.stubs[idx].offset_m;
        data["turn_angle_" + QString::number(idx)] = mapdata.stubs[idx].turn_angle;
        data["classification_" + QString::number(idx)] = static_cast<int>(mapdata.stubs[idx].classification);
        data["no_of_lanes_in_driving_direction" + QString::number(idx)] =
            mapdata.stubs[idx].no_of_lanes_in_driving_direction;
        data["form_of_way" + QString::number(idx)] = mapdata.stubs[idx].form_of_way;
        data["relative_probability" + QString::number(idx)] = mapdata.stubs[idx].relative_probability;
        data["is_calculated_route" + QString::number(idx)] = static_cast<int>(mapdata.stubs[idx].is_calculated_route);
        data["sub_path_id" + QString::number(idx)] = static_cast<int>(mapdata.stubs[idx].sub_path_id);
    }

    u8 SPEED_LIM_COUNT = std::min(mapdata.speed_limits_count, static_cast<u8>(CASP_DIGMAP_NUM_OF_SPEED_LIMIT_SIGNS));
    data["speed_limits_count"] = QVariant::fromValue(SPEED_LIM_COUNT);
    for (int idx = 0U; (idx < SPEED_LIM_COUNT); idx++)
    {
        data["speed_limit_" + QString::number(idx)] = mapdata.speed_limit_data[idx].speed_limit;
        data["speed_limit_start_" + QString::number(idx)] = mapdata.speed_limit_data[idx].speed_limit_start;
    }

    u8 TRAFFIC_SIGNS_COUNT = std::min(mapdata.traffic_signs_count, static_cast<u8>(CASP_DIGMAP_NUM_OF_STORED_SIGNS));
    data["traffic_signs_count"] = QVariant::fromValue(TRAFFIC_SIGNS_COUNT);
    for (int idx = 0U; (idx < TRAFFIC_SIGNS_COUNT); idx++)
    {
        data["traffic_signs_type_" + QString::number(idx)] = static_cast<int>(mapdata.traffic_signs_data[idx].traffic);
        data["offset_m_" + QString::number(idx)] = mapdata.traffic_signs_data[idx].offset_m;
    }

    u8 ROAD_SEGMENTS_COUNT = std::min(mapdata.road_segments_count, static_cast<u8>(CASP_DIGMAP_MAX_ROAD_SEGMENT_INFO));
    data["road_segments_count"] = QVariant::fromValue(ROAD_SEGMENTS_COUNT);
    for (int idx = 0U; (idx < ROAD_SEGMENTS_COUNT); idx++)
    {
        data["road_segment_start_m_" + QString::number(idx)] = mapdata.road_segments[idx].start_m;
        data["road_segment_end_m_" + QString::number(idx)] = mapdata.road_segments[idx].end_m;
        data["road_segment_form_of_way_" + QString::number(idx)] = static_cast<int>(mapdata.road_segments[idx].form_of_way);
        data["road_segment_is_calculated_route_" + QString::number(idx)] = static_cast<int>(mapdata.road_segments[idx].is_calculated_route);
        data["road_segment_is_tunnel_" + QString::number(idx)] = static_cast<int>(mapdata.road_segments[idx].is_tunnel);
        data["road_segment_is_bridge_" + QString::number(idx)] = static_cast<int>(mapdata.road_segments[idx].is_bridge);
        data["road_segment_road_type_" + QString::number(idx)] = static_cast<int>(mapdata.road_segments[idx].road_type);
        data["road_segment_relative_probability_" + QString::number(idx)] = mapdata.road_segments[idx].relative_probability;
        data["road_segment_no_of_lanes_" + QString::number(idx)] = mapdata.road_segments[idx].no_of_lanes_in_driving_direction;
        data["road_segment_no_of_lanes_opposite_" + QString::number(idx)] = mapdata.road_segments[idx].no_of_lanes_in_opposite_direction;
    }

    list << data;
    TLIB_CustomCommand<void>("SetMapHorizonInfo", list);

#endif
}

/**
 *  Set fused speed limit info
 */
void ADSP_SetFusedSpeedLimitInfo(struct CASP_fused_speed_limit_info_S fusedSpeedLimit)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    auto protoData = serl_ads_proto::convertToProto(&fusedSpeedLimit);
    adspHandlerRequests.mutable_fused_speed_limit_info()->CopyFrom(*protoData);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetFusedSpeedLimitInfo", &item);

#else
    QVariantList list;
    QHash<QString, QVariant> data;

    data["main_speed_limit"] = QVariant::fromValue(fusedSpeedLimit.main_speed_limit);
    data["conditional_info"] = QVariant::fromValue(static_cast<int>(fusedSpeedLimit.conditional_info));
    data["speed_unit"] = QVariant::fromValue(static_cast<int>(fusedSpeedLimit.speed_unit));
    data["speed_limit_source"] = QVariant::fromValue(static_cast<int>(fusedSpeedLimit.speed_limit_source));
    data["status"] = QVariant::fromValue(static_cast<int>(fusedSpeedLimit.status));
    data["failure_reason"] = QVariant::fromValue(static_cast<int>(fusedSpeedLimit.failure_reason));
    data["speed_limit_confidence"] = QVariant::fromValue(fusedSpeedLimit.speed_limit_confidence);
    data["min_speed_limit_vision"] = QVariant::fromValue(fusedSpeedLimit.min_speed_limit_vision);
    data["advisory_speed_limit_vision"] = QVariant::fromValue(fusedSpeedLimit.advisory_speed_limit_vision);
    data["is_new_speed_limit_vision"] = QVariant::fromValue(fusedSpeedLimit.is_new_speed_limit_vision);
    data["is_advisory_speed_limit_vision"] = QVariant::fromValue(fusedSpeedLimit.is_advisory_speed_limit_vision);

    list << data;
    TLIB_CustomCommand<void>("SetFusedSpeedLimitInfo", list);

#endif
}

#ifndef F_DAS_ADSP_PLATFORM_1
/**
 * @brief Set map horizon information ...
 *
 * ....
 */
void ADSP_SetMapHorizonInfo2()
{
    QVariantList argList;
    TLIB_CustomCommand<void>("SetMapHorizonInfo2", argList);
}

/**
 * @brief Set map horizon information ...
 *
 * ....
 */
void ADSP_SetMapHorizonInfo3(u8 mode, si16 dist_to_seg1_m, si16 len_seg1_m, si16 vel_limit0_kph, si16 vel_limit1_kph)
{
    QVariantList list;
    QHash<QString, QVariant> data;

    data["mode"] = QVariant::fromValue(mode);
    data["dist_to_seg1_m"] = QVariant::fromValue(dist_to_seg1_m);
    data["len_seg1_m"] = QVariant::fromValue(len_seg1_m);
    data["vel_limit0_kph"] = QVariant::fromValue(vel_limit0_kph);
    data["vel_limit1_kph"] = QVariant::fromValue(vel_limit1_kph);

    list << data;
    TLIB_CustomCommand<void>("SetMapHorizonInfo3", list);
}
#endif

/**
 * @brief Set external set speed value.
 * Range: [0, 255]
 * Unit: kmph
 * @param ext_set_speed set external set speed.
 */
void ADSP_SetExtSetSpeed(u8 ext_set_speed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_ext_set_speed(ext_set_speed);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["SetExtSetSpeed"] = ext_set_speed;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/**
 * @brief Set external set speed request.
 * Range: [0, 255]
 * @param ext_set_speed_req set external set speed.
 */
void ADSP_SetExtSetSpeedReq(u8 ext_set_speed_req)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_desired_speed_request(
        static_cast<serl_ads_proto::CASP_desired_speed_request_E>(ext_set_speed_req));
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["SetExtSetSpeedReq"] = ext_set_speed_req;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/**
 * @brief Set speed delta request.
 * Range: [0, 255]
 * @param set_speed_delta_req
 */
void ADSP_SetSpeedDeltaReq(u8 set_speed_delta_req)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_speed_delta_req(set_speed_delta_req);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["SetSpeedDeltaReq"] = set_speed_delta_req;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/** @brief Release the acc cancel button.
 *
 *      Usage:
 *      @code
 *      ADSP_ReleaseCancelButton();
 *      @endcode
 */
void ADSP_ReleaseAccCancelButton(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_release_cancel_button();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["HMIReleaseCancelButton"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}
void ADSP_SetAbsActivationStatus(bool_T status)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_abs_activation_status(status);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetAbsActivationStatus", &item);

#else
    QVariantList list;
    list << static_cast<int>(status);
    TLIB_CustomCommand<void>(QString("SetAbsActivationStatus"), list);

#endif
}
void setGearShiftRequest(enum CASP_gear_shift_request_E gear_shift_request)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_gear_shift_request(
        static_cast<serl_ads_proto::CASP_gear_shift_request_E>(gear_shift_request));
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetGearShiftRequest", &item);

#else
    QVariantList list;
    list << static_cast<int>(gear_shift_request);
    TLIB_CustomCommand<void>(QString("SetGearShiftRequest"), list);

#endif
}
void setClutchPedalPressed(bool_T clutch_pedal_pressed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_clutch_pedal_request(clutch_pedal_pressed);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetClutchPedalPressed", &item);

#else
    QVariantList list;
    list << clutch_pedal_pressed;
    TLIB_CustomCommand<void>(QString("SetClutchPedalPressed"), list);

#endif
}
void ADSP_SetSteerWheelAngle(si16 steerWheelAngle)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_steer_wheel_angle(steerWheelAngle);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetSteerWheelAngle", &item);

#else
    QVariantList list;
    list << steerWheelAngle;
    TLIB_CustomCommand<void>(QString("SetSteerWheelAngle"), list);

#endif
}
/*TODO: To be removed and replaced by ADSP_SetSteerWheelAngle*/
void ADSP_SetSteeringSensorInput(struct CASP_steering_sensor_input_S steerData)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantList list;
    QHash<QString, QVariant> data;

    data["steer_wheel_angle_ddeg"] = QVariant::fromValue(steerData.steer_wheel_angle_ddeg);

    list << data;
    TLIB_CustomCommand<void>("SetSteeringSensorInput", list);
#endif
}

void ADSP_SetYawRate(si16 yawRate)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_yaw_rate(yawRate);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetYawRate", &item);

#else
    QVariantList list;
    list << yawRate;
    TLIB_CustomCommand<void>(QString("SetYawRate"), list);

#endif
}
/*TODO: To be removed and replaced by ADSP_SetYawRate*/
void ADSP_SetGyroSensorInput(struct CASP_gyro_sensor_input_S gyroData)
{
#ifndef F_DAS_ADSP_PLATFORM_1
    QVariantList list;
    QHash<QString, QVariant> data;

    data["yaw_rate_mradps"] = QVariant::fromValue(gyroData.yaw_rate_mradps);

    list << data;
    TLIB_CustomCommand<void>("SetGyroSensorInput", list);
#endif
}

/** @brief Activate the Prediction Higway Exit Plan.
 *
 *      Usage:
 *      @code
 *      ADSP_PredHigwayExitEnabled(true);
 *      @endcode
 */
void ADSP_PredHigwayExitEnabled(bool enable)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_is_pred_highway_exit_enabled(enable);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccIsPredHigwayExitEnabled"] = enable;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Activate the Prediction Curve.
 *
 *      Usage:
 *      @code
 *      ADSP_PredCurveEnabled(true);
 *      @endcode
 */
void ADSP_PredCurveEnabled(bool enable)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_is_pred_curve_enabled(enable);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccIsPredCurveEnabled"] = enable;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Activate the Prediction Intersection.
 *
 *      Usage:
 *      @code
 *      ADSP_PredIntersectionEnabled(true);
 *      @endcode
 */
void ADSP_PredIntersectionEnabled(bool enable)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_is_pred_intersection_enabled(enable);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccIsPredIntersectionEnabled"] = enable;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Confirm.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccConfirm();
 *      @endcode
 */
void ADSP_pAccConfirm()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_acc_confirm();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccConfirm"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Reject.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccReject();
 *      @endcode
 */
void ADSP_pAccReject()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_acc_reject();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccReject"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Inhibit Next Event.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccInhibitNextEvent(true);
 *      @endcode
 */
void ADSP_pAccInhibitNextEvent()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_acc_inhibit_next_event();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccInhibitNextEvent"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Inhibit Curve Control Ped.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccInhibitCurveCtrlPed();
 *      @endcode
 */
void ADSP_pAccInhibitCurveCtrlPed()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.mutable_acc_inhibit_curve_ctrl_ped();
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccInhibitCurveCtrlPed"];
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Offset.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccOffset(10);
 *      @endcode
 */
void ADSP_pAccOffset(si8 offset)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_offset(offset);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccOffset"] = offset;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Confirm Mode.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccConfirmMode(CASP_SLCM_MANUAL);
 *      @endcode
 */
void ADSP_pAccConfirmMode(CASP_speed_limit_confirm_mode_E mode)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_speed_limit_confirm_mode(static_cast<serl_ads_proto::CASP_speed_limit_confirm_mode_E>(mode));
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccConfirmMode"] = static_cast<int>(mode);
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief Set Speed Limit Unlimited.
 *
 *      Usage:
 *      @code
 *      ADSP_SetSpeedLimUnlimited(180);
 *      @endcode
 */
void ADSP_SetSpeedLimUnlimited(u8 speed)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_speed_limit_unlimited(speed);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["SetSpeedlimUnlimited"] = speed;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/** @brief pAcc Driver Mode Curve.
 *
 *      Usage:
 *      @code
 *      ADSP_pAccDriverModeCurve(1);
 *      @endcode
 */
void ADSP_pAccDriverModeCurve(u8 mode)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_driver_mode_curve(mode);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    args["pAccDriverModeCurve"] = mode;
    QVariantList argList;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);

#endif
}

/**
 * @brief Set Update Fusa Input Function, this interface is to pass pointer of implemented
 *        function to update fusa input, and shall not be used in any other cases
 *        the function must be implemented by the caller of this function.
 *
 * @param p_UpdateFusaInputFunction: pointer to the implemented function to update fusa input.
 */
#ifdef FUSA_SIL_TEST
void ADSP_SetUpdateFusaInputFunction(FRT_FUSA_updateFusaInputFunction_T p_UpdateFusaInputFunction)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_fusa_input_update_callback(reinterpret_cast<uint64_t>(p_UpdateFusaInputFunction));
    auto item = std::make_shared<EitpItem>(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetUpdateFusaInputFunction", item.get());
#else
    QVariantList list;
    void *l_p_to_func = reinterpret_cast<void *>(p_UpdateFusaInputFunction);
    list << QVariant::fromValue(l_p_to_func);    
    TLIB_CustomCommand<void>(QString("SetUpdateFusaInputFunction"), list);
#endif
}

/**
 * @brief Clear Update Fusa Input Function, this interface is to clear pointer of implemented
 *        function to update fusa input, and allows Fusa to use it is actual input from the workers.
 */
void ADSP_ClearUpdateFusaInputFunction(void)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_fusa_input_update_callback(0);
    auto item = std::make_shared<EitpItem>(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetUpdateFusaInputFunction", item.get());
#else
    void *p_init = NULL;
    QVariantList list;
    list << QVariant::fromValue(p_init);
    TLIB_CustomCommand<void>(QString("SetUpdateFusaInputFunction"), list);
#endif
}

static u8 TFUSA_CalculateInputCrc(struct CASP_lot_fusa_input_S *p_lot_fusa_input)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    u8 crc_value = 0U;
    u32 struct_size = sizeof(struct CASP_lot_fusa_input_data_S);
    u8 inputbuffer[LOT_INPUT_DATA_SIZE];

    (void)memcpy(&inputbuffer[0], &p_lot_fusa_input->asil_data, struct_size);

    crc_value =
        static_cast<u8>(MTLI_AbsSi32(static_cast<si32>(FMTLI_CalculateCrc8(&inputbuffer[0], LOT_INPUT_DATA_SIZE))));

    return crc_value;

#else
    u8 crc_value = 0U;
    u32 struct_size = sizeof(struct CASP_lot_fusa_input_data_S);
    u8 inputbuffer[LOT_INPUT_DATA_SIZE];

    (void)memcpy(&inputbuffer[0], &p_lot_fusa_input->asil_data, struct_size);

    crc_value =
        static_cast<u8>(MTLI_AbsSi32(static_cast<si32>(FMTLI_CalculateCrc8(&inputbuffer[0], LOT_INPUT_DATA_SIZE))));

    return crc_value;

#endif
}
static u8 TFUSA_CalculateLatInputCrc(const struct CASP_lat_fusa_input_S *p_lat_fusa_input)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    u8 crc_value = 0U;
    u32 struct_size = sizeof(struct CASP_lat_fusa_input_data_S);
    u8 inputbuffer[LAT_INPUT_DATA_SIZE];

    (void)memcpy(&inputbuffer[0], &p_lat_fusa_input->asil_data, struct_size);

    crc_value =
        static_cast<u8>(MTLI_AbsSi32(static_cast<si32>(FMTLI_CalculateCrc8(&inputbuffer[0], LAT_INPUT_DATA_SIZE))));

    return crc_value;

#else
    u8 crc_value = 0U;
    u32 struct_size = sizeof(struct CASP_lat_fusa_input_data_S);
    u8 inputbuffer[LAT_INPUT_DATA_SIZE];

    (void)memcpy(&inputbuffer[0], &p_lat_fusa_input->asil_data, struct_size);

    crc_value =
        static_cast<u8>(MTLI_AbsSi32(static_cast<si32>(FMTLI_CalculateCrc8(&inputbuffer[0], LAT_INPUT_DATA_SIZE))));

    return crc_value;

#endif
}

bool ADSP_hasFusaModifiedInput(void)
{
    return FRT_FUSA_HasFusaModifiedInput();
}
#endif /*FUSA_SIL_TEST*/

#ifndef F_DAS_ADSP_PLATFORM_1
/**
 * @brief Set the Shift-in-Lane (Shil) left side object hold flag.
 *
 * @param value True to hold Shil if a left side object is present,
 *              False to not hold Shil.
 */
void ADSP_SetShilSideObjectLeftHold(bool value)
{
    QVariantList argList1;
    argList1 << value;
    TLIB_CustomCommand<void>("SetShilSideObjectLeftHold", argList1);
}

/**
 * @brief Set the Shift-in-Lane (Shil) right side object hold flag.
 *
 * @param value True to hold Shil if a right side object is present,
 *              False to not hold Shil.
 */
void ADSP_SetShilSideObjectRightHold(bool value)
{
    QVariantList argList1;
    argList1 << value;
    TLIB_CustomCommand<void>("SetShilSideObjectRightHold", argList1);

}

/**
 * @brief Set the Shift-in-Lane (Shil) left rear object hold flag.
 *
 * @param value True to hold Shil if a left rear object is present,
 *              False to not hold Shil.
 */
void ADSP_SetShilRearObjectLeftHold(bool value)
{
    QVariantList argList1;
    argList1 << value;
    TLIB_CustomCommand<void>("SetShilRearObjectLeftHold", argList1);
}

/**
 * @brief Set the Shift-in-Lane (Shil) right rear object hold flag.
 *
 * @param value True to hold Shil if a right rear object is present,
 *              False to not hold Shil.
 */
void ADSP_SetShilRearObjectRightHold(bool value)
{
    QVariantList argList1;
    argList1 << value;
    TLIB_CustomCommand<void>("SetShilRearObjectRightHold", argList1);
}

/**
 * @brief Resets the DadiPlugin.
 *
 * This function sends a custom command "ResetDadiPlugin" to DadiFeeder,
 * which is assumed to handle the actual reset operation of the DadiPlugin.
 */
void ADSP_ResetDadiPlugin(void)
{
    QVariantList argList;
    argList << QVariant::fromValue(true);
    TLIB_CustomCommand<void>("ResetDadiPlugin", argList);
}

/**
 * @brief Resets the Middleware.
 *
 * This function sends a custom command "ResetMiddleWare" to DadiFeeder,
 * which is assumed to handle the actual reset operation of the Middleware.
 */
void ADSP_ResetMiddleWare(void)
{
    QVariantList argList;
    argList << QVariant::fromValue(true);
    TLIB_CustomCommand<void>("ResetMiddleWare", argList);
}

/** @brief Toggle IACC enable.
 *
 *      Usage:
 *      @code
 *      ADSP_IaccEnableToggle();
 *      @endcode
 */
void ADSP_IaccEnableToggle(void)
{
    QVariantMap args;
    QVariantList argList;
    args["iAccEnableToggle"];
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Confirm Speed Limit.
 *
 *      Usage:
 *      @code
 *      ADSP_IaccSpeedLimitConfirm();
 *      @endcode
 */
void ADSP_IaccSpeedLimitConfirm(void)
{
    QVariantMap args;
    QVariantList argList;
    args["iAccConfirm"];
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Reject Speed Limit.
 *
 *      Usage:
 *      @code
 *      ADSP_IaccSpeedLimitReject();
 *      @endcode
 */
void ADSP_IaccSpeedLimitReject(void)
{
    QVariantMap args;
    QVariantList argList;
    args["iAccReject"];
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/** @brief Set offset for speed limit.
 *
 *      Usage:
 *      @code
 *      ADSP_IaccSpeedLimitOffset();
 *      @endcode
 */
void ADSP_IaccSpeedLimitOffset(si8 offset)
{
    QVariantMap args;
    QVariantList argList;
    args["iAccOffset"] = offset;
    argList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argList);
}

/**
 * @brief Set adjacent lane object information.
 *
 * This function sets information about objects in adjacent lanes (left, right, and ego) for the system under test.
 * It simulates the data coming from the object detection and tracking system, providing information about the presence,
 * distance, time-to-collision (TTC), and classification of objects in each lane.
 *
 * @param adjlaneData A structure containing the adjacent lane object information.
 */
void ADSP_SetAdjLaneObjectInfo(struct CASP_adj_lane_object_info_S adjlaneData)
{
    QVariantList list;
    QHash<QString, QVariant> data;

    // Left Lane
    data["left_is_side_object_present"] =
        QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.is_side_object_present);
    data["left_is_rear_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.is_rear_obj_present);
    data["left_is_front_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.is_front_obj_present);
    data["left_rear_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.rear_obj_dtc_cm);
    data["left_rear_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.rear_obj_ttc_ms);
    data["left_front_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.front_obj_dtc_cm);
    data["left_front_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_left_lane.front_obj_ttc_ms);
    data["left_rear_obj_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_left_lane.rear_obj_classification));
    data["left_front_obj_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_left_lane.front_obj_classification));
    // Right Lane
    data["right_is_side_object_present"] =
        QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.is_side_object_present);
    data["right_is_rear_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.is_rear_obj_present);
    data["right_is_front_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.is_front_obj_present);
    data["right_rear_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.rear_obj_dtc_cm);
    data["right_rear_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.rear_obj_ttc_ms);
    data["right_front_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.front_obj_dtc_cm);
    data["right_front_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_right_lane.front_obj_ttc_ms);
    data["right_rear_obj_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_right_lane.rear_obj_classification));
    data["right_front_obj_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_right_lane.front_obj_classification));
    // Ego Lane
    data["ego_rear_is_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_rear_ego_lane.is_obj_present);
    data["ego_rear_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_rear_ego_lane.obj_dtc_cm);
    data["ego_rear_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_rear_ego_lane.obj_ttc_ms);
    data["ego_rear_object_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_rear_ego_lane.object_classification));
    data["ego_front_is_obj_present"] = QVariant::fromValue(adjlaneData.obj_coll_info_front_ego_lane.is_obj_present);
    data["ego_front_obj_dtc_cm"] = QVariant::fromValue(adjlaneData.obj_coll_info_front_ego_lane.obj_dtc_cm);
    data["ego_front_obj_ttc_ms"] = QVariant::fromValue(adjlaneData.obj_coll_info_front_ego_lane.obj_ttc_ms);
    data["ego_front_object_classification"] =
        QVariant::fromValue(static_cast<int>(adjlaneData.obj_coll_info_front_ego_lane.object_classification));

    list << data;
    TLIB_CustomCommand<void>("SetAdjLaneObjectInfo", list);
}
#endif
/**
 * @brief Get the simulated FSA speed limit.
 *
 * This function retrieves the simulated speed limit value from a data source associated with FSA.
 * @return The simulated FSA speed limit as an integer. Returns -1 if the speed limit cannot be retrieved.
 */
int TLIB_GetFsaSpeedLimit()
{
#ifdef F_DAS_ADSP_PLATFORM_1
    auto currentSpeedLimit = DasteCommon::instance().getPortEitpCtrl().request("SimulatedFSASpeedLimit");
    if (!currentSpeedLimit.empty())
    {
        const auto* data = dynamic_cast<const daste::sim::SimulatedFSASpeedLimit*>(currentSpeedLimit[0].getProtoData());
        if (data->speed_size() > 1)
        {
            return static_cast<int>(data->speed(0));
        }
    }
    return -1;
#else
    auto data = DasteCommon::instance().getPortEitpCtrl().request("SimulatedFSASpeedLimit");
    if (!data.isEmpty())
    {
        VariantTree tree = data.first().getData().value<VariantTree>();
        QList<qreal> speedLimit = {};
        if (tree.contain("Speeds"))
        {
            speedLimit = tree["Speeds"].nodeValue().value<QList<qreal>>();
        }
        if (!speedLimit.isEmpty())
        {
            return static_cast<int>(speedLimit.first());
        }
    }
    return -1;
#endif
}

/**
 * @brief Set driver_mode_curve value.
 * Range: [0, 255]
 * Unit: kmph
 * @param driver_mode_curve set driver_mode_curve.
 */
void ADSP_SetDriverModeCurve(u8 driver_mode_curve)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_hmi_handler::hmiInputRequest hmiInputRequest;
    hmiInputRequest.set_acc_driver_mode_curve(driver_mode_curve);
    EitpItem item(hmiInputRequest);
    TLIB_CustomCommand<daste::adsp_hmi_handler::hmiInputRequest>("HMIInputRequest", &item);

#else
    QVariantMap args;
    QVariantList argsList;
    args["pAccDriverModeCurve"] = driver_mode_curve;
    argsList << QVariant::fromValue(args);
    TLIB_CustomCommand<void>(QString("HMIInputRequest"), argsList);

#endif
}

/**
 * @brief Set the validity of vehicle input signals.
 *
 * This function sets the validity of vehicle input signals for the system under test.
 * It allows you to simulate scenarios where the vehicle input signals are either valid or invalid,
 * which can be useful for testing how the system handles sensor failures or unreliable data.
 *
 * @param valid True to set the vehicle input signals as valid, False to set them as invalid.
 */
void ADSP_SetVehicleInputSignalsValidity(bool valid)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_vehicle_input_signals_validity(valid);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetVehicleInputSignalsValidity", &item);

#else
    QVariantList argList;
    argList << valid;
    TLIB_CustomCommand<void>("SetVehicleInputSignalsValidity", argList);

#endif
}

/**
 * @brief Set the validity of the Lot Torque input signal.
 *
 * This function sets the validity of the Lot Torque input signal, likely related to Lane Departure Warning (LDW)
 * or Lane Keeping Assist (LKA) systems. It allows you to override the default validity setting and simulate
 * scenarios where the Lot Torque input is either valid or invalid.
 *
 * @param override If True, overrides the default validity setting and uses the 'valid' argument to set the validity.
 *                 If False, the default validity setting will be used.
 * @param valid Indicates whether the Lot Torque input should be considered valid (True) or invalid (False).
 *              This argument is only used if 'override' is True.
 */
void ADSP_SetLotTorqueInputValidity(bool override, bool valid)
{
#ifdef F_DAS_ADSP_PLATFORM_1
    daste::adsp_handler_requests::adspHandlerRequests adspHandlerRequests;
    adspHandlerRequests.set_lot_torque_input_override(override);
    adspHandlerRequests.set_lot_torque_input_valid(valid);
    EitpItem item(adspHandlerRequests);
    TLIB_CustomCommand<daste::adsp_handler_requests::adspHandlerRequests>("SetLotTorqueInputValidity", &item);

#else
    QVariantList argList;
    argList << override << valid;
    TLIB_CustomCommand<void>("SetLotTorqueInputValidity", argList);

#endif
}

#ifndef F_DAS_ADSP_PLATFORM_1
void ADSP_SetRightLaneHighwayExit(bool flag)
{
    QVariantList argList;
    argList << flag;
    TLIB_CustomCommand<void>("SetRightLaneHighwayExit", argList);
}

void ADSP_SetLeftLaneHighwayExit(bool flag)
{
    QVariantList argList;
    argList << flag;
    TLIB_CustomCommand<void>("SetLeftLaneHighwayExit", argList);
}
#endif

/** Requests deactivation of the Adaptive Cruise Control, Lane Keep Assistant
 * and the Highway Assist. */
void ADSP_DeactivateAll()
{
#ifndef F_DAS_ADSP_PLATFORM_1
    ADSP_DeactivateACC();
    ADSP_DeactivateHWA();
#endif /*F_DAS_ADSP_PLATFORM_1*/
    ADSP_ResetHmiInputs();
    ADSP_SetFunctionHandOff(850);
#ifdef CFG_TYPE_LH
    ADSP_SetFunctionFailure(false);
    ADSP_SetFunctionOverrule(CASP_LOF_NONE);
    ADSP_SetSensorServiceMode(false);
    ADSP_SetPercepSensorTmpFail(false);
    ADSP_SetPercepSensorTmpFailId(CASP_STFI_NONE);
#endif /*CFG_TYPE_LH*/
}

/**
 * @brief Calculate the moving average of a data vector.
 * @param data Vector containing data samples.
 * @param windowSize Number of most recent samples to average (default: 5).
 * @return Moving average of the elements, or 0.0f if vector is empty.
 */
inline f32 calculateMovingAverage(const std::vector<f32>& data, int windowSize = 5)
{
    if (data.empty())
    {
        return 0.0f;
    }

    int count = std::min(static_cast<int>(data.size()), windowSize);
    f32 sum = 0.0f;
    for (int i = 0; i < count; ++i)
    {
        sum += data[data.size() - 1 - i];
    }
    return sum / count;
}

/**
 * @brief Checks if any target in the dynamic object enrichment list is oncoming lateral in the ego lane.
 * @return true if an oncoming lateral target is in the ego lane, false otherwise.
 */
inline bool isAnyTargetOncomingLateralEgo()
{
    const auto* const p_list = getDYN_OBJ_ENRICHMENT_LIST();
    if (p_list != nullptr)
    {
        for (u8 i = 0U; i < p_list->num_object_enrichment; ++i)
        {
            if (p_list->object_enrichment[i].is_oncoming_lateral &&
                (p_list->object_enrichment[i].lane_assignment == CASP_LI_EGO))
            {
                return true;
            }
        }
    }
    return false;
}



#endif /*I_COMMON_ADSP_FUNCTIONS_H*/