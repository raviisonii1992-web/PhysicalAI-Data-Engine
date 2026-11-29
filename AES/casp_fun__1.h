/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file casp_fun.h
 * \ingroup CASP
 * \brief Function Logic Subsystem Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_fun.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 * User:      dlenk
 * Date:      2026-01-29 12:13:02
 *
 */

#ifndef I_CASP_FUN_H
#define I_CASP_FUN_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_gen.h"
#include "casp_mat.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
enum CASP_ess_state_info_E
{
    /**
     * ESS function is in state DISABLED
     */
    CASP_ESI_DISABLED = 0,
    /**
     * ESS function is in state SUSPEND
     */
    CASP_ESI_SUSPEND = 1,
    /**
     * ESS function is in state READY_TO_ASSIST
     */
    CASP_ESI_READY_TO_ASSIST = 2,
    /**
     * ESS function is in state FAILURE
     */
    CASP_ESI_FAIL = 3,
    /**
     */
    CASP_ESI_EVASION_ASSIST = 4,
    /**
     * ESS function is in state WAIT
     */
    CASP_ESI_WAIT = 5,
    /**
     * ESS function is in state Return to path
     */
    CASP_ESI_RETURN_TO_PATH = 6,
    /**
     * ESS function is in state Heading Alignment
     */
    CASP_ESI_HEADING_ALIGNMENT = 7,
    /**
     * ODD is statisfied but AEB is not triggered
     */
    CASP_ESI_AVAILABLE = 8
};

/**
 */
enum CASP_lkas_mode_E
{
    /**
     * LKAS Mode - Conv
     */
    CASP_LM_CONV = 0,
    /**
     * LKAS Mode - Conv
     */
    CASP_LM_LKAS = 1
};

/**
 */
enum CASP_rdm_mode_of_operation_E
{
    /**
     * RDM Mode of Operation - PCMSS
     */
    CASP_RMOO_PCMSS = 0,
    /**
     * RDM Mode of Operation - Oncoming Precontrol
     */
    CASP_RMOO_ONCOMING_PRECONTROL = 1,
    /**
     * RDM Mode of Operation - Oncoming Steering Assist
     */
    CASP_RMOO_ONCOMING_STR_ASSIST = 2,
    /**
     * RDM Mode of Operation - Road Edge Precontrol
     */
    CASP_RMOO_ROAD_EDGE_PRECONTROL = 4,
    /**
     * RDM Mode of Operation - Road Edge Steering Assist
     */
    CASP_RMOO_ROAD_EDGE_STR_ASSIST = 5,
    /**
     * RDM Mode of Operation - Lane Departure Precontrol
     */
    CASP_RMOO_LANE_DEP_PRECONT = 6,
    /**
     * RDM Mode of Operation - Lane Departure Steering Assist
     */
    CASP_RMOO_LANE_DEP_STR_ASSIST = 7
};

/**
 * Note: This is based on RDMF_mode_of_operation_E.
 * Needs to be clarified how this could be combined with CASP_rdm_mode_of_operation_E.
 */
enum CASP_lka_mode_of_operation_E
{
    /**
     */
    CASP_LMOO_LANE_MARKER = 0,
    /**
     */
    CASP_LMOO_ROAD_EDGE = 1,
    /**
     */
    CASP_LMOO_ONCOMING_VEHICLE = 2,
    /**
     */
    CASP_LMOO_OVERTAKING_VEHICLE = 3,
    /**
     */
    CASP_LMOO_VRU = 4,
    /**
     */
    CASP_LMOO_ESHIL = 5,
    /**
     */
    CASP_LMOO_NONE = 6
};

/**
 */
enum CASP_lka_termination_mode_E
{
    /**
     * Termination mode - lka
     */
    CASP_LKTM_LKA = 0,
    /**
     * Termination mode - normal
     */
    CASP_LKTM_NORMAL = 1,
    /**
     * Termination mode - immediate
     */
    CASP_LKTM_IMMEDIATE = 2
};

/**
 */
enum CASP_arbitration_state_E
{
    /**
     * Arbitration State - LCS LKA suspend
     */
    CASP_AS_LCS_LKA_SUSPEND = 0,
    /**
     * Arbitration State - LCS run
     */
    CASP_AS_LCS_RUN = 1,
    /**
     * Arbitration State - wait LCS off
     */
    CASP_AS_WAIT_LCS_OFF = 2,
    /**
     * Arbitration State - LCS low control
     */
    CASP_AS_LCS_LOW_CONTROL = 3,
    /**
     * Arbitration State - LCS LKA run off
     */
    CASP_AS_LCS_LKA_RUN_OFF = 4,
    /**
     * Arbitration State - LCS LKA run on
     */
    CASP_AS_LCS_LKA_RUN_ON = 5,
    /**
     * Arbitration State - eps forced transition
     */
    CASP_AS_EPS_FORCED_TRANSITION = 6,
    /**
     * Arbitration State - LKA run
     */
    CASP_AS_LKA_RUN = 7,
    /**
     * Arbitration State - wait LKA off
     */
    CASP_AS_WAIT_LKA_OFF = 8
};

/**
 */
enum CASP_lat_control_mode_E
{
    /**
     * lateral control mode - None
     */
    CASP_LCM_NONE = 0,
    /**
     * lateral control mode - LCS for high speed
     */
    CASP_LCM_LCS_HIGH = 1,
    /**
     * lateral control mode - LCS LDW
     */
    CASP_LCM_LCS_LDW = 2,
    /**
     * lateral control mode - LCS for low speed
     */
    CASP_LCM_LCS_LOW = 3,
    /**
     * lateral control mode - LKA pre-control
     */
    CASP_LCM_LKA_PRE_CONTROL = 4,
    /**
     * lateral control mode - LKA haptic info 1
     */
    CASP_LCM_LKA_HAPTIC_INFO_1 = 5,
    /**
     * lateral control mode - LKA haptic info 2
     */
    CASP_LCM_LKA_HAPTIC_INFO_2 = 6,
    /**
     * lateral control mode - LKA haptic info 3
     */
    CASP_LCM_LKA_HAPTIC_INFO_3 = 7,
    /**
     * lateral control mode - LKA steer assist
     */
    CASP_LCM_LKA_STEER_ASSIST = 8,
    /**
     * lateral control mode - LCS vehicle following
     */
    CASP_LCM_LCS_VF = 9,
    /**
     * lateral control mode - emergency steering
     */
    CASP_LCM_EMERGENCY_STEER = 10,
    /**
     * lateral control mode - SLCA nominal lane change when all conditions are TRUE -> LAAP performs the planning to
     * make lane change which is then sent to ESAB
     */
    CASP_LCM_SLCA_NOMINAL = 11,
    /**
     * If there is an abort condition that requires SLCA to deactivate, ALFU informs LAAP first. LAAP then decides on
     * the abort trajectory and sends in the necessary information to ESAB
     */
    CASP_LCM_SLCA_ABORT = 12,
    /**
     */
    CASP_LCM_LKA_ESHIL = 13
};

/**
 * Enumeration describing the lateral function state.
 */
enum CASP_lcs_state_E
{
    /**
     * LCS state - standby
     */
    CASP_LCS_STANDBY = 0,
    /**
     * LCS state - suspend
     */
    CASP_LCS_SUSPEND = 1,
    /**
     * LCS state - ready
     */
    CASP_LCS_READY = 2,
    /**
     * LCS state - run
     */
    CASP_LCS_RUN = 3,
    /**
     * LCS state - failure
     */
    CASP_LCS_FAILURE = 4,
    /**
     * LCS state - service
     */
    CASP_LCS_SERVICE = 5
};

/**
 * Enumeration describing the lateral function cancel reason
 */
enum CASP_lat_func_cancel_reason_E
{
    /**
     * Lateral function cancel reason - not applicable
     */
    CASP_LFCR_NA = 0,
    /**
     * Lateral function cancel reason - ABS acting
     */
    CASP_LFCR_ABS_ACT = 1,
    /**
     * Lateral function cancel reason - ACC give up warning detected
     */
    CASP_LFCR_ACC_GIVE_UP = 2,
    /**
     * Lateral function cancel reason - ACC is not acting
     */
    CASP_LFCR_ACC_INACTIV = 3,
    /**
     * Lateral function cancel reason - adjacent lane invalid
     */
    CASP_LFCR_ADJ_LANE_INVALID = 4,
    /**
     * Lateral function cancel reason - adjacent lane object collision
     */
    CASP_LFCR_ADJ_LANE_OBJ_COLL = 5,
    /**
     * Lateral function cancel reason - AEB acting
     */
    CASP_LFCR_AEB_ACT = 6,
    /**
     * Lateral function cancel reason - AEB is not acting
     */
    CASP_LFCR_AEB_INACT = 7,
    /**
     * Lateral function cancel reason - assist time threshold exceeded
     */
    CASP_LFCR_ASST_TIME_EXCEED = 8,
    /**
     * Lateral function cancel reason - excess braking detected
     */
    CASP_LFCR_BRAKE_CANCEL = 9,
    /**
     * Lateral function cancel reason - collision target is lost
     */
    CASP_LFCR_COLL_TARGET_LOST = 10,
    /**
     * Lateral function cancel reason - collision target changed
     */
    CASP_LFCR_COLL_TRGT_CHANGE = 11,
    /**
     * Lateral function cancel reason - driving direction incorrect
     */
    CASP_LFCR_DRIVING_DIR = 12,
    /**
     * Lateral function cancel reason - EPS status abnormal
     */
    CASP_LFCR_EPS_ABN = 13,
    /**
     * Lateral function cancel reason - ESS is acting
     */
    CASP_LFCR_ESS_ACT = 14,
    /**
     * Lateral function cancel reason - by external P1 inhibit flag
     */
    CASP_LFCR_EXT_INHIBIT = 15,
    /**
     * Lateral function cancel reason - by external P1 fail flag
     */
    CASP_LFCR_FAIL = 16,
    /**
     * Lateral function cancel reason - throttle position threshold exceeded
     */
    CASP_LFCR_GAS_PEDAL_PRESSED = 17,
    /**
     * Lateral function cancel reason - handsoff time threshold exceeded
     */
    CASP_LFCR_HANDSOFF = 18,
    /**
     * Lateral function cancel reason - host not in lane
     */
    CASP_LFCR_HOST_NOT_IN_LANE = 19,
    /**
     * Lateral function cancel reason - lane marker lost
     */
    CASP_LFCR_LANE_MARKER_LOST = 20,
    /**
     * Lateral function cancel reason - host lane no longer present
     */
    CASP_LFCR_LANE_RECOGN = 21,
    /**
     * Lateral function cancel reason - adjacent lane unavailable
     */
    CASP_LFCR_LANE_UNAVA = 22,
    /**
     * Lateral function cancel reason - outside lane width thresholds
     */
    CASP_LFCR_LANE_WIDTH = 23,
    /**
     * Lateral function cancel reason - vehicle lateral position departure threshold exceeded
     */
    CASP_LFCR_LAT_DEPARTURE = 24,
    /**
     * Lateral function cancel reason - LCS is not acting
     */
    CASP_LFCR_LCS_INACTIV = 25,
    /**
     * Lateral function cancel reason - time threshold is not exeeded
     */
    CASP_LFCR_NOT_KEEPING_TIME = 26,
    /**
     * Lateral function cancel reason - inhibited by a not straight road
     */
    CASP_LFCR_NOT_STRAIGHT_ROAD = 27,
    /**
     * Lateral function cancel reason - inhibited by object collision
     */
    CASP_LFCR_OBJECT_COLL = 28,
    /**
     * Lateral function cancel reason - inhibited by changing request direction
     */
    CASP_LFCR_REQUEST_DIR_CANCEL = 29,
    /**
     * Lateral function cancel reason - SLCA is acting
     */
    CASP_LFCR_SLCA_ACT = 30,
    /**
     * Lateral function cancel reason - vehicle is standstill
     */
    CASP_LFCR_STANDSTILL = 31,
    /**
     * Lateral function cancel reason - steering angle position threshold exceeded
     */
    CASP_LFCR_STR_ANG_RANGE = 32,
    /**
     * Lateral function cancel reason - steering speed cancel threshold exceeded
     */
    CASP_LFCR_STR_SPEED_CANCEL = 33,
    /**
     * Lateral function cancel reason - steering torque cancel threshold exceeded
     */
    CASP_LFCR_STR_TRQ_CANCEL = 34,
    /**
     * Lateral function cancel reason - steering torque speed cancel threshold exceeded
     */
    CASP_LFCR_STR_TRQ_SPEED_CANCEL = 35,
    /**
     * Lateral function cancel reason - steering wheel angle offset exceeded threshold
     */
    CASP_LFCR_STR_WHL_OFF = 36,
    /**
     * Lateral function cancel reason - outside speed range thresholds
     */
    CASP_LFCR_VEH_SPD_RANGE = 37,
    /**
     * Lateral function cancel reason - inhibition by turn signal
     */
    CASP_LFCR_WINKER = 38,
    /**
     * Lateral function cancel reason - yaw rate sensor abnormal
     */
    CASP_LFCR_YAW_RATE_ABN = 39,
    /**
     * Lateral function cancel reason - yaw rate signal offset threshold exceeded
     */
    CASP_LFCR_YAW_RATE_OFF = 40,
    /**
     * Lateral function cancel reason - detected collision target classification is unsupported
     */
    CASP_LFCR_TRGT_CLASS_UNSUPP = 41,
    /**
     * Lateral function cancel reason - collision target exceeds maximum stable detection distance for head-on scenarios
     */
    CASP_LFCR_TRGT_DIST_RANGE = 42,
    /**
     * Lateral function cancel reason - relative closing speed between ego vehicle and collision target exceeds maximum allowable threshold
     */
    CASP_LFCR_REL_SPD_RANGE = 43,
    /**
     * Lateral function cancel reason - collision target orientation angle relative to ego vehicle exceeds allowable threshold
     */
    CASP_LFCR_TRGT_ANG_RANGE = 44,
    /**
     * Lateral function cancel reason - target lateral velocity exceeds maximum stable threshold for head-on collision scenario
     */
    CASP_LFCR_TRGT_LAT_VEL_RANGE = 45,
    /**
     * Lateral function cancel reason - no free clearance path available in lane or collision target lateral motion conflicts with steering clearance direction
     */
    CASP_LFCR_FREE_PATH_UNAVA = 46
};

/**
 */
enum CASP_lkas_state_E
{
    /**
     * LKAS state - standby
     */
    CASP_LS_STANDBY = 0,
    /**
     * LKAS state - suspend
     */
    CASP_LS_SUSPEND = 1,
    /**
     * LKAS state - ready
     */
    CASP_LS_READY = 2,
    /**
     * LKAS state - run
     */
    CASP_LS_RUN = 3,
    /**
     * LKAS state - failure
     */
    CASP_LS_FAILURE = 4,
    /**
     * LKAS state - service
     */
    CASP_LS_SERVICE = 5
};

/**
 */
enum CASP_lka_state_E
{
    /**
     * Off State
     */
    CASP_LKS_OFF_STATE = 0,
    /**
     * Sub-state of safe state.
     */
    CASP_LKS_INACTIVE_STATE = 1,
    /**
     * Sub-state of control state in safe state.
     */
    CASP_LKS_PASSIVE_STATE = 2,
    /**
     * Sub-state of control state in safe state.
     */
    CASP_LKS_PRECONTROL_STATE = 3,
    /**
     * Sub-state of control state in safe state.
     */
    CASP_LKS_HAPTIC_INFO_STATE = 4,
    /**
     * Sub-state of control state in safe state.
     */
    CASP_LKS_STEER_ASSIST_STATE = 5,
    /**
     * Fail state
     */
    CASP_LKS_FAIL_STATE = 6
};

/**
 */
enum CASP_ldw_state_E
{
    /**
     */
    CASP_LDWS_OFF = 0,
    /**
     */
    CASP_LDWS_SUSPEND = 1,
    /**
     */
    CASP_LDWS_ACTIVE = 2,
    /**
     */
    CASP_LDWS_FAIL = 3
};

/**
 */
enum CASP_starting_info_status_E
{
    /**
     * Starting Information Status - Normal
     */
    CASP_SIS_NORMAL = 0,
    /**
     * Starting Information Status - Early
     */
    CASP_SIS_EARLY = 1,
    /**
     * Starting Information Status - Off
     */
    CASP_SIS_OFF = 2
};

/**
 */
enum CASP_dmc_shift_change_request_E
{
    /**
     */
    CASP_DSCR_NO_REQUEST = 0,
    /**
     */
    CASP_DSCR_REQUEST_SHIFTUP = 1,
    /**
     */
    CASP_DSCR_REQUEST_SHIFTDOWN = 2,
    /**
     */
    CASP_DSCR_RESERVED = 3
};

/**
 */
enum CASP_acc_warning_indication_E
{
    /**
     * ACC Warning Indication - no display
     */
    CASP_AWI_NO_DISPLAY = 0,
    /**
     * ACC Warning Indication - brake is lit
     */
    CASP_AWI_BRAKE_IS_LIT = 1,
    /**
     * ACC Warning Indication - reserved 2
     */
    CASP_AWI_RESERVED2 = 2,
    /**
     * ACC Warning Indication - reserved 3
     */
    CASP_AWI_RESERVED3 = 3
};

/**
 */
enum CASP_acc_hdup_warn_requ_stat_E
{
    /**
     * ACC headup warn required status - off
     */
    CASP_AHWRS_OFF = 0,
    /**
     * ACC headup warn required status - flag2
     */
    CASP_AHWRS_FLAG2 = 1,
    /**
     * ACC headup warn required status - flag1
     */
    CASP_AHWRS_FLAG1 = 2,
    /**
     * ACC headup warn required status - flag0
     */
    CASP_AHWRS_FLAG0 = 3
};

/**
 */
enum CASP_acc_leading_car_display_E
{
    /**
     * ACC Leading Car Display - No Display
     */
    CASP_ALCD_NO_DISPLAY = 0,
    /**
     * ACC Leading Car Display - No Leading Car Control Active is lit
     */
    CASP_ALCD_NO_LEAD_CAR_IS_LIT = 1,
    /**
     * ACC Leading Car Display - Leading Car Control Active is lit
     */
    CASP_ALCD_LEAD_CAR_IS_LIT = 2,
    /**
     * ACC Leading Car Display - Off is lit
     */
    CASP_ALCD_OFF_IS_LIT = 3
};

/**
 */
enum CASP_iacc_driver_confirmation_E
{
    /**
     * IACC request the driver to confirm settings
     */
    CASP_IADC_CONFIRMATION = 0,
    /**
     * IACC requests the driver to update ste speed
     */
    CASP_IADC_SET_SPEED_REQ = 1,
    /**
     * IACC requests the driver to update set speed offset
     */
    CASP_IADC_SET_SPEED_OFFSET_REQ = 2
};

/**
 */
enum CASP_acc_startstop_inhibition_E
{
    /**
     * ACC startstop inhibition - permit idle stop
     */
    CASP_ASSI_PERMIT_IDLE_STOP = 0,
    /**
     * ACC startstop inhibition - idle stop release request
     */
    CASP_ASSI_IDLE_STOP_REL_REQUEST = 1
};

/**
 */
enum CASP_acc_state_info_E
{
    /**
     * ACC State Info - System Off
     */
    CASP_ASI_SYSTEM_OFF = 0,
    /**
     * ACC State Info - Standby No Actuation
     */
    CASP_ASI_STANDBY_NO_ACTUATION = 1,
    /**
     * ACC State Info - Standby Actuating Parking Brake
     */
    CASP_ASI_STDBY_ACT_PARK_BRAKE = 2,
    /**
     * ACC State Info - Cruise Control Without Brake
     * Note: To be removed in next release
     */
    CASP_ASI_CTRL_CRUISE_WO_BRAKE = 3,
    /**
     * ACC State Info - Cruise Control
     */
    CASP_ASI_CONTROL_CRUISE = 4,
    /**
     * ACC State Info - Control Follow
     */
    CASP_ASI_CONTROL_FOLLOW = 5,
    /**
     * ACC State Info - Control Read to Start
     */
    CASP_ASI_CONTROL_READY_TO_START = 6,
    /**
     * ACC State Info - Control Hold
     */
    CASP_ASI_CONTROL_HOLD = 7,
    /**
     * ACC State Info - Wait Operation
     * Note: To be removed in next release
     */
    CASP_ASI_WAIT_OPERATION = 8,
    /**
     * ACC State Info - Fallback Follow
     */
    CASP_ASI_FALLBACK_FOLLOW = 9,
    /**
     * ACC State Info - Fallback Hold
     */
    CASP_ASI_FALLBACK_HOLD = 10,
    /**
     * ACC State Info - Suspended
     */
    CASP_ASI_SUSPENDED = 11,
    /**
     * ACC State Info - Waiting
     */
    CASP_ASI_WAITING = 12,
    /**
     * ACC State Info - Override
     */
    CASP_ASI_OVERRIDE = 13,
    /**
     * ACC State Info - Failure
     */
    CASP_ASI_FAILURE = 14
};

/**
 */
enum CASP_accf_shift_state_E
{
    /**
     */
    CASP_ASS_NO_REQUEST = 0,
    /**
     */
    CASP_ASS_REQUEST_UP = 1,
    /**
     */
    CASP_ASS_REQUEST_DOWN = 2
};

/**
 */
enum CASP_sensor_tmp_fail_id_E
{
    /**
     * No Failure
     */
    CASP_STFI_NONE = 0,
    /**
     * Bootup failure
     */
    CASP_STFI_BOOTUP = 1,
    /**
     * Temperature too high
     */
    CASP_STFI_TEMP_HIGH = 2,
    /**
     * Temperature too low
     */
    CASP_STFI_TEMP_LOW = 3,
    /**
     * Sensor blockage
     */
    CASP_STFI_BLOCKAGE = 4
};

/**
 * Enum for overrule by higher priority safety functions like ABS, VSA, AEB
 */
enum CASP_lat_overrule_func_E
{
    /**
     */
    CASP_LOF_NONE = 0,
    /**
     */
    CASP_LOF_ABS = 1,
    /**
     */
    CASP_LOF_AEB = 2,
    /**
     */
    CASP_LOF_VSA_ON = 3,
    /**
     */
    CASP_LOF_VSA_OFF = 4,
    /**
     */
    CASP_LOF_OTHER = 5
};

/**
 */
enum CASP_alca_func_state_E
{
    /**
     */
    CASP_SFS_OFF = 0,
    /**
     */
    CASP_SFS_UNAVAILABLE = 1,
    /**
     */
    CASP_SFS_AVAILABLE = 2,
    /**
     */
    CASP_SFS_REQUESTED = 3,
    /**
     */
    CASP_SFS_REJECTED = 4,
    /**
     */
    CASP_SFS_LAT_MVMNT = 5,
    /**
     */
    CASP_SFS_LAT_MANEUVER = 6,
    /**
     */
    CASP_SFS_FINISH = 7,
    /**
     */
    CASP_SFS_INTERRUPT_RETURN = 8,
    /**
     */
    CASP_SFS_INTERRUPT_TAKOVR_REQ = 9,
    /**
     */
    CASP_SFS_SERVICE = 10,
    /**
     */
    CASP_SFS_FAIL = 11,
    /**
     */
    CASP_SFS_HOLD = 12
};

/**
 */
enum CASP_lane_change_avlblty_E
{
    /**
     */
    CASP_LCA_NONE = 0,
    /**
     */
    CASP_LCA_LEFT = 1,
    /**
     */
    CASP_LCA_RIGHT = 2,
    /**
     */
    CASP_LCA_BOTH = 3
};

/**
 */
enum CASP_lat_decel_req_source_E
{
    /**
     * No deceleration requested
     */
    CASP_LDRS_NONE = 0,
    /**
     * Deceleration request by emergency lane keep function (ELK)
     */
    CASP_LDRS_ELK = 1,
    /**
     * Deceleration request by minimum risk maneuver (MRM)
     */
    CASP_LDRS_MRM = 2,
    /**
     */
    CASP_LDRS_NOP = 3
};

/**
 * Note: previously called ALFU_logic_mode_E
 */
enum CASP_lka_logic_mode_E
{
    /**
     */
    CASP_LLM_GENERAL = 0,
    /**
     */
    CASP_LLM_WARNING_ONLY = 1,
    /**
     */
    CASP_LLM_PRE_CONTROL = 2,
    /**
     */
    CASP_LLM_ELK = 3
};

/**
 * Note: previously called ALFU_control_timing_E
 */
enum CASP_lka_control_timing_E
{
    /**
     */
    CASP_LCT_NORMAL = 0,
    /**
     */
    CASP_LCT_WIDE = 1,
    /**
     */
    CASP_LCT_WARNING_ONLY = 2,
    /**
     */
    CASP_LCT_EARLY = 3,
    /**
     */
    CASP_LCT_ELK = 4
};

/**
 * Emergency/evasive steering mode (AES or ESS).
 */
enum CASP_emer_steer_mode_E
{
    /**
     */
    CASP_ESM_NONE = 0,
    /**
     */
    CASP_ESM_AES_IN_LANE = 1,
    /**
     */
    CASP_ESM_AES_NO_LANE = 2,
    /**
     */
    CASP_ESM_ESS = 3,
    /**
     */
    CASP_ESM_ESS_NO_ROAD_EDGE = 4
};

/**
 * indicates the speed/acceleration/duration/distance of lane change trajectory
 */
enum CASP_lat_lc_traj_plan_mode_E
{
    /**
     */
    CASP_LCTPM_DEFAULT = 0,
    /**
     */
    CASP_LCTPM_SHARP = 1,
    /**
     */
    CASP_LCTPM_INDIV = 2
};

/**
 */
enum CASP_nop_state_E
{
    /**
     * Route planning function switch off.
     */
    CASP_NOP_STATE_OFF = 0,
    /**
     * Route planning function enabled, but no active control.
     */
    CASP_NOP_STATE_PASSIVE = 1,
    /**
     * Active control by route planning.
     */
    CASP_NOP_STATE_ACTIVE = 2
};

/**
 */
struct CASP_accf_lim_ctrl_speed_S
{
    /**
     */
    f32 max_ctrl_speed_mps;
    /**
     */
    f32 min_ctrl_speed_mps;
};

/**
 */
struct CASP_accf_inhibit_processed_S
{
    /**
     */
    u8 prioritized_transitions_vector[61];
    /**
     */
    u8 inhibit_num;
    /**
     */
    bool_T sys_off_inhib;
    /**
     */
    bool_T sb_noact_inhib;
    /**
     */
    bool_T sb_park_inhib;
    /**
     */
    bool_T fb_hold_inhib;
    /**
     */
    bool_T fb_follow_inhib;
    /**
     */
    bool_T immediate_brake_release;
    /**
     */
    bool_T immediate_drive_release;
    /**
     */
    bool_T system_off_by_system;
    /**
     */
    bool_T standby_by_system;
    /**
     */
    bool_T standby_by_driver;
    /**
     */
    bool_T system_off_by_driver;
    /**
     */
    bool_T temporary_failure;
    /**
     */
    bool_T cancel_timer_set;
};

/**
 */
struct CASP_accf_inhibit_events_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T speed_out_of_range;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T speed_too_high;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T speed_too_low;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T accel_out_of_range;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T low_distance_to_target;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T target_vehicle_lost;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T vsa_off;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T vsa_active_short_time;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T vsa_active_long_time;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T abs_active_short_time;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T abs_active_long_time;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T wheel_spin_detected;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T rear_wheels_locked;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T driven_dist_too_short;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ignition_init_not_ready;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_initializing_system;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_neutral;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_L;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_parking;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_reverse;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_not_in_drive;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T MT_transmission_in_N;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_gear_1_or_mt_r;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_1;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_2;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_B;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T transmission_in_S;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T decel_by_paddle_shift;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T shift_up_req_long;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T shift_down_req_long;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T clutch_pressed;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T clutch_pressed_long;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_brake_relay;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_wheel_speed_sens;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T change_to_asl_isa;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhib_no_memory_speed;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cancel_pressed;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_brake_pressed;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T system_off_by_driver;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T epb_operated_by_driver;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T seatbelt_not_fastened;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_sonar_cmtc;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_steep_hill;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_steep_hill_up;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_steep_hill_down;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T engine_rpm_too_high;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T engine_rpm_too_low;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T out_of_driving_mode;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_aeb;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T hold_time_long;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_parking_sonar_brake;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T brakepad_hightemp_standby;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T brakepad_hightemp_fallback;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_drive_not_ready;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_brakepad_temp_calc;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_after_switch_press;
};

/**
 */
struct CASP_accf_fail_state_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_w1;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_wo1;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_w2;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_wo2;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_w3;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_wo3;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_w4;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_tw3;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_two3;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T DTC_failure_tw4;
    /**
     * The weather-related inhibit is triggered by ACC function.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_camera_status;
    /**
     * The weather-related inhibit is triggered by MobilEye.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_by_cam_status_me;
};

/**
 */
struct CASP_accf_inhibit_signals_S
{
    /**
     */
    struct CASP_accf_lim_ctrl_speed_S lim_ctrl_speed;
    /**
     */
    struct CASP_accf_inhibit_events_S inhibit_events;
    /**
     */
    struct CASP_accf_inhibit_processed_S inhibit_processed;
    /**
     */
    struct CASP_accf_fail_state_S fail_state;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_acc_cancellation_reason_S
{
    /**
     * ACC Cancellation Reason - reason 1
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_1;
    /**
     * ACC Cancellation Reason - reason 10
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_10;
    /**
     * ACC Cancellation Reason - reason 2
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_2;
    /**
     * ACC Cancellation Reason - reason 3
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_3;
    /**
     * ACC Cancellation Reason -  reason 4
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_4;
    /**
     * ACC Cancellation Reason - reason 5
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_5;
    /**
     * ACC Cancellation Reason - reason 6
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_6;
    /**
     * ACC Cancellation Reason - reason 7
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_7;
    /**
     * ACC Cancellation Reason - reason 8
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_8;
    /**
     * ACC Cancellation Reason - reason 9
     * 
     * Range: [0, 255]
     * Unit: Abstract
     */
    u8 acc_cancellation_reason_9;
};

/**
 */
struct CASP_severe_lat_control_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * severe lateral control active
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T severe_lat_control_active;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 */
struct CASP_lat_status_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * cap angle
     * 
     * Range: [-31420, 31410]
     * Unit: 10th mrad
     */
    si16 cap_angle_10th_mrad;
    /**
     * curve radius lookahead
     * 
     * Unit: m
     */
    si16 curve_radius_lah_m;
    /**
     * radius if the curve (negative = right curve, positive = left curve)
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: Meters
     */
    si16 curve_radius_m;
    /**
     * distance to reference
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 dist_to_reference_cm;
    /**
     * cap angle at look ahead point
     * 
     * Range: [-31420, 31410]
     * Unit: 10th mrad
     */
    si16 look_ahead_cap_angle_10th_mrad;
    /**
     * lateral distance at look ahead point
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 look_ahead_y_dist_cm;
    /**
     * lateral distance to lane center
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 y_dist_to_lane_center_cm;
    /**
     * Lane width
     * 
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 lane_width_cm;
    /**
     * control instruction factor
     * 
     * Range: [0, 255]
     * Unit: None
     */
    u8 control_instruction_factor;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * curve detected flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T curve_detected;
    /**
     * EPS forced transition flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T eps_forced_transition;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     */
    enum CASP_lat_control_mode_E control_mode;
    /**
     */
    enum CASP_ego_lane_departure_stat_E ego_lane_departure_status;
};

/**
 */
struct CASP_lat_arbitration_status_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     */
    enum CASP_lat_control_mode_E lat_control_mode;
};

/**
 * DEPRECATED: CASP_gen_selected_target_S should be used instead.
 */
struct CASP_longitud_target_S
{
    /**
     * distance on bumper level
     */
    struct CASP_dist_with_std_dev_S dist_on_bumper_level;
    /**
     * acceleration
     * 
     * Range: [-2000, 2000]
     * Unit: cm/s^2
     */
    si16 accel_cmps2;
    /**
     * distance to ego lane
     * 
     * Range: [-500, 3000]
     * Unit: cm
     */
    si16 dist_to_ego_lane_cm;
    /**
     * relative speed
     * 
     * Range: [-20000, 20000]
     * Unit: cm/s
     */
    si16 rel_speed_cmps;
    /**
     * speed towards lane
     * 
     * Range: [-10, 2000]
     * Unit: cm/s
     */
    si16 speed_towards_lane_cmps;
    /**
     * absolute speed
     * 
     * Range: [0, 20000]
     * Unit: cm/s
     */
    u16 abs_speed_cmps;
    /**
     * ID
     * 
     * Range: [0, 2^16-1]
     * Unit: ID
     */
    u16 id;
    /**
     * speed deviation
     * 
     * Range: [0, (2^16)-1]
     * Unit: Inherited
     */
    u16 speed_std_dev;
    /**
     * is cutting in flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_cutting_in;
    /**
     * is cutting out flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_cutting_out;
    /**
     * is selected flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_selected;
};

/**
 * Renamed and cleaned up version of former 'CASP_acc_hmi_S'.
 */
struct CASP_acc_state_hmi_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * ACC/LSF activate Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T acc_control_active;
    /**
     * acc driver brake request
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T acc_driver_brake_request;
    /**
     * acc start with accelerator or res
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T acc_start_with_accel_or_res;
    /**
     * ACC System Check Information Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T acc_system_error_active;
    /**
     * Whether the weather-related failsafe is triggered.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T fs_acc_off_weather;
    /**
     * Whether the weather-related failsafe logic that is based on ME flags only is triggered.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T fs_acc_off_weather_me_only;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * ACC/LSF Sub-information Request
     */
    enum CASP_acc_leading_car_display_E acc_leading_car_display;
    /**
     * 11-31 : Reserve
     */
    enum CASP_acc_state_info_E acc_state_info;
};

/**
 */
struct CASP_acc_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * acc start with accelerator or res
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T acc_start_with_accel_or_res;
    /**
     * driver acceleration pressed (based on ACCF config)
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T driver_accel_pressed;
    /**
     * keep brake activated flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T keep_brake_activated;
    /**
     * Limited acceleration is requested because 'extended auto restart' is active.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T limit_accel_ext_autorest;
    /**
     * Information whether the ACC target is lost (determined by ACCF based target selection + state information).
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_lost;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     */
    enum CASP_acc_state_info_E acc_state_info;
    /**
     * acc warning
     */
    enum CASP_acc_warning_indication_E acc_warning;
};

/**
 */
struct CASP_rdm_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * keep current ego lane
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T keep_current_ego_lane;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 */
struct CASP_func_state_S
{
    /**
     * true, if the driver requested to activate the function.
     * 
     * Range: [false, true]
     */
    bool_T is_requested;
    /**
     * true, if the car in general has that functionality
     * 
     * Range: [false, true]
     */
    bool_T is_available;
    /**
     * TRUE, when the function is active. i.e. the function is_activatable and is_requested; FALSE when function is
     * deactivated
     * 
     * Range: [false, true]
     */
    bool_T is_active;
    /**
     * true, if all conditions are met for the function to be activated, but the driver is not requesting it.
     * 
     * Range: [false, true]
     */
    bool_T is_activatable;
};

/**
 */
struct CASP_emer_func_plan_input_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * The safety margin between the host vehicle and the lane boundary to be considered in the planned path
     * 
     * Range: [-200, 200]
     */
    si16 lane_safety_margin_cm;
    /**
     * The maximum allowable lateral displacement by ESS trajectory in absence of a lane marker in the ego lane in the
     * driver's steering direction
     * 
     * Range: [0, 400]
     * Unit: Centimeters
     */
    u16 max_allow_lat_disp_no_lanes_cm;
    /**
     * \Description: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Instruction to plan the evasive path in the specified direction
     */
    enum CASP_side_E planning_direction;
    /**
     * Evasive steering mode (ESS or AES).
     */
    enum CASP_emer_steer_mode_E operation_mode;
    /**
     * True when ESS/AES collision target is a valid HeadOn target. False otherwise
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_headon_target;
    /**
     * \Description: True when structure data is correct, False if data is incorrect.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 */
struct CASP_emer_func_status_hmi_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * \Description: ENUM for ESS function state
     * \Required: Optional
     * \Mapping: P1 function logic state machine/hmi state machine
     */
    enum CASP_ess_state_info_E ess_state_info;
    /**
     * \Description: ENUM to determine the evasion direction (by driver or system initiated)
     * \Required: Optional
     * \Mapping: P1 function logic state machine/hmi state machine
     */
    enum CASP_side_E evasion_direction;
    /**
     * Provides the reason of cancellation in case the function was canceled.
     */
    enum CASP_lat_func_cancel_reason_E ess_cancel_reason;
    /**
     * \Description: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * \Description: BOOL to indicate if the evasive maneuver is completed
     * \Required: Optional
     * \Mapping: P1 state machine
     */
    bool_T is_maneuver_completed;
    /**
     * \Description: The flag to indicate whether there is a potential collision risk in the adjacent lane of the host
     * vehicles direction of departure
     * 
     * Range: [false, true]
     */
    bool_T adj_lane_pot_coll_detected;
    /**
     * \Description: True when structure data is correct, False if data is incorrect.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 */
struct CASP_function_status_hmi_S
{
    /**
     * Whether high way assist is currently active.
     */
    struct CASP_func_state_S hwa_state;
    /**
     */
    struct CASP_func_state_S lkas_state;
    /**
     */
    struct CASP_func_state_S acc_state;
    /**
     */
    struct CASP_func_state_S aeb_state;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_lka_drv_op_flags_S
{
    /**
     * signal indicate driver does not switch on the winker in direction of departure
     * 0: winker on conditions not passed 
     * 1: winker on conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_winker_on;
    /**
     * signal to indicate driver switched off the winker in direction of departure for a certain time
     * 0: winker off conditions not passed 
     * 1: winker off conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_winker_off;
    /**
     * signal to indicate driver did not press the brake pedal for a certain time
     * 0: brake pedal conditions not passed 
     * 1: brake pedal conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_brake_pedal;
    /**
     * signal to indicate driver presses acceleration pedal just up to a certain percentage 
     * 0: acceleration pedal conditions not passed 
     * 1: acceleration pedal conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_accel_pedal_1;
    /**
     * signal to indicate driver has hands off the steering wheel for a certain time
     * 0: low control not detected 
     * 1: low control detected
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_handsoff;
    /**
     * signal to indicate driver does not have quick steering or strong torque on steering wheel
     * - Checking steering speed and steering torque with param set lka_str_vel_th_1_b_degps,  lka_str_trq_th_1_a_Nm
     * 0: steering velocity torque conditions not passed 
     * 1: steering velocity torque conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_str_vel_trq_1;
    /**
     * signal to indicate driver does not have quick steering or strong torque on steering wheel
     * - Checking torque speed and steering torque with param set lka_trq_vel_th_1_b_Nmps,  lka_trq_th_1_a_Nm
     * 0: steering velocity torque conditions not passed 
     * 1: steering velocity torque conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_trq_vel_trq_1;
    /**
     * signal to indicate driver does not have quick steering or strong torque on steering wheel
     * - Checking torque speed and steering torque with param set lka_trq_vel_th_2_b_Nmps, lka_trq_th_2_a_Nm
     * 0: steering velocity torque conditions not passed 
     * 1: steering velocity torque conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_trq_vel_trq_2;
    /**
     * signal to indicate driver does not have quick steering or strong torque on steering wheel
     * - Checking torque speed and steering torque with param set lka_trq_vel_th_5_b_Nmps, lka_trq_th_5_a_Nm
     * 0: steering velocity torque conditions not passed 
     * 1: steering velocity torque conditions passed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cond_passed_trq_vel_trq_3;
};

/**
 */
struct CASP_lka_state_info_S
{
    /**
     * Computed signals to show driver interaction (steering, braking, ...).
     */
    struct CASP_lka_drv_op_flags_S driver_operation_flags;
    /**
     * shows the type of target for LKA function ( i.e lane marking , oncoming , .... )
     */
    enum CASP_lka_mode_of_operation_E mode_of_operation;
    /**
     */
    enum CASP_ego_lane_departure_stat_E departure_status;
    /**
     * Internally computed max assist time computed by ALFU based on the severity of departure
     * 
     * Range: [0U, 255U]
     * Unit: Seconds
     * Scaling: 0.1
     */
    u8 assist_time_10th_s;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cyclist_flag;
    /**
     * To indicate to hmi to show warniNG to user that LKA ESHIL will act soon on collision target
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T eshil_warning_request_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pedestrian_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T run_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T str_assist_operation_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T str_assist_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T str_info_req_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T haptic_info_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pre_control_flag;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T oncoming_flag;
    /**
     * Flag is true if LKA is evaluated to be ready (used for HMI update)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lka_ready_flag;
    /**
     * Flag is true if lane marker on the side of departure is lost , flag is used to inhibit the activation
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lane_marker_lost_flag;
    /**
     * Flag to indicate if lateral planning is to happen to the center of the host lane or not (otherwise to another
     * point closer to the road edge)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T plan_to_centre;
};

/**
 */
struct CASP_lcs_transition_flags_S
{
    /**
     * Flag to show whether the result of the SUSPEND conditions have been evaluated with TRUE or FALSE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T to_suspend;
    /**
     * Flag to show whether the result of the RUN conditions have been evaluated with TRUE or FALSE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T to_run;
    /**
     * Flag to show whether the result of the OPERATION conditions have been evaluated with TRUE or FALSE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T to_operation;
    /**
     * Flag to show whether the result of the "operation finish" conditions have been evaluated with TRUE or FALSE.
     * This is an additional condition: if to_operation is not fulfilled anymore LCS will go to suspend, but only if
     * operation_finish_cond is fulfilled
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T operation_finish_cond;
    /**
     * Flag to show whether the result of the "return to operation" conditions have been evaluated with TRUE or FALSE.
     * This is a condition if going back to operation after suspend is possible.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T return_to_operation_cond;
};

/**
 */
struct CASP_lcs_state_info_S
{
    /**
     */
    struct CASP_lcs_transition_flags_S transition_flags;
    /**
     * request to inhibit operation by lateral arbitration
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_operation_by_lat_arb;
};

/**
 */
struct CASP_lat_func_common_S
{
    /**
     */
    enum CASP_ego_lane_departure_stat_E ego_lane_departure_status;
    /**
     * Shows the lateral controller mode as a result of the different arbitration of the lateral comfort functions.
     * Control mode for lateral comfort functions (LCS, LKA, SLCA), does not include emergency steering. Emergency
     * steering can only be set after ESAB (CASP_lat_status_S)
     */
    enum CASP_lat_control_mode_E control_mode_comfort;
    /**
     * shows the lateral controller mode as a result of the different arbitration of the lateral functions that is sent
     * to
     */
    enum CASP_arbitration_state_E arbitration_mode;
    /**
     * LKAS Mode Request
     */
    enum CASP_lkas_mode_E latfunc_requested_mode;
    /**
     * State of the navigation on pilot function (NOP).
     * 
     * If ACTIVE, LAAP will consider the control mode from ROPL, else from ALFU.
     */
    enum CASP_nop_state_E nop_state;
    /**
     * 
     * Range: [0, 255]
     */
    u8 control_instruction_factor;
};

/**
 */
struct CASP_lat_func_lcs_S
{
    /**
     * Information from the internal LCS state machine.
     */
    struct CASP_lcs_state_info_S info;
    /**
     * lateral function state (LCS state)
     */
    enum CASP_lcs_state_E state;
    /**
     */
    enum CASP_lcs_hands_off_level_E hands_off_level;
    /**
     * Cancel reason for lane centering (LCS).
     */
    enum CASP_lat_func_cancel_reason_E cancel_reason;
    /**
     */
    enum CASP_mrm_trigger_E mrm_trigger;
    /**
     * LSC output.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T eps_forced_transition;
    /**
     * bool if driver overruled LCS function
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T driver_overruled;
    /**
     * Activation State of LCS (Lane Centering System) HMI State machine.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lat_func_hmi_activate;
};

/**
 */
struct CASP_lat_func_lka_S
{
    /**
     * Information from the internal LKA state machine.
     */
    struct CASP_lka_state_info_S info;
    /**
     * output of LKA main state machine
     */
    enum CASP_lka_state_E state;
    /**
     * Cancel reason for lane keep assist (LKA).
     */
    enum CASP_lat_func_cancel_reason_E cancel_reason;
    /**
     * The current customization mode of the LKA function
     */
    enum CASP_lka_mode_E custom_mode;
    /**
     */
    enum CASP_lka_termination_mode_E termination_mode;
    /**
     * Number of lka activations before driver overrule
     * 
     * Range: [0U, 255U]
     */
    u8 number_of_activations;
    /**
     * The lateral shift for Phase 1 of the two step planner
     * 
     * Range: [0, 255]
     */
    u8 reference_offset_cm;
    /**
     * The lateral shift for Phase 2 of the two step planner
     * 
     * Range: [0, 255]
     */
    u8 phase2_offset_shift_cm;
    /**
     * Output signal that triggers LKA planner to plan the second shift in LKA path
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T enable_shift_phase2;
};

/**
 */
struct CASP_lat_func_ldw_S
{
    /**
     * State of LDW.
     */
    enum CASP_ldw_state_E state;
    /**
     * The current customization mode of the LDW function
     */
    enum CASP_ldw_mode_E custom_mode;
    /**
     * Cancel reason of LDW
     */
    enum CASP_lat_func_cancel_reason_E cancel_reason;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T steer_wheel_vibration_req;
    /**
     * signal to indicate LDW start conditions have been fulfilled
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ldw_start_flag;
    /**
     * signal to indicate LDW start conditions for road edge scenario have been fulfilled
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ldw_start_re_flag;
};

/**
 * Output struct for (semi-)automated lane change functionality (ALCA).
 * The same outputs are used whether semi automated lane change (SLCA) or fully automated lane change (FLCA) shall be
 * performed. Whether SLCA or FLCA is active, is defined by the FI F_AD_LANE_CHANGE_PROPOSAL (FLCA if ON).
 * 
 * UPDATE: F_AD_LANE_CHANGE_PROPOSAL has been replaced by F_AD_ROUTE_PLANNING.
 * To be checked if this output handling can remain like it was, just with the new FI or if it needs to be adapted.
 */
struct CASP_lat_func_alca_S
{
    /**
     */
    enum CASP_alca_func_state_E func_state;
    /**
     * This signal defines the usability of the adjacent lane in terms of the quality of the detected adjacent lane
     * delineations
     */
    enum CASP_lane_change_avlblty_E adj_lane_usability;
    /**
     * This signal defines the usability of the adjacent lane in terms of the quality of the detected adjacent lane
     * delineations and also the presence of any objects on the adjacent lane.
     */
    enum CASP_lane_change_avlblty_E lane_avail_for_lane_change;
    /**
     * Cancel reason for semiautomatic lane change assist (SLCA).
     */
    enum CASP_lat_func_cancel_reason_E cancel_reason;
    /**
     * indicates the speed/acceleration/duration/distance of lane change trajectory
     */
    enum CASP_lat_lc_traj_plan_mode_E lc_traj_plan_mode;
};

/**
 */
struct CASP_lat_func_S
{
    /**
     * Common outputs of lateral functions, not specific to only one function.
     */
    struct CASP_lat_func_common_S common;
    /**
     * Outputs specific to the Lane Centering System (LCS).
     */
    struct CASP_lat_func_lcs_S lcs;
    /**
     * Outputs specific to the Lane Keep Assist (LKA).
     */
    struct CASP_lat_func_lka_S lka;
    /**
     * Outputs specific to the Lane Departure Warning (LDW).
     */
    struct CASP_lat_func_ldw_S ldw;
    /**
     * Outputs specific to the Automated Lane Change Assist (ALCA).
     */
    struct CASP_lat_func_alca_S alca;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 * Generic ACC inhibit flags.
 */
struct CASP_accf_inhibit_flags_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_suspended;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_waiting;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_failure;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_off;
    /**
     * Inhibit to fallback state, e.g. from FOLLOW to FALLBACK_FOLLOW if TRUE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_fallback;
    /**
     * inhibit/prevent "short autorestart"
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_short_autorest;
    /**
     * inhibit/prevent "extended autorestart"
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_ext_autorest;
    /**
     * inhibit/prevent the "is lost" logic
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_is_lost;
    /**
     * inhibit/prevent the "is lost slope" logic
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_is_lost_slope;
    /**
     * Whether transition from STANDBY to READY_TO_START is allowed with brake pedal pressed in standstill (independent
     * of target in front).
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T allow_rts_w_brake_pedal;
};

/**
 */
struct CASP_accf_transition_flags_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T standby_to_ctrl;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T standby_to_hold;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T standby_to_ready_to_start;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T fallback_to_standby;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ctrl_to_fallback;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ctrl_to_waiting;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ctrl_to_suspended;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cruise_to_hold;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T follow_to_ready_to_start;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T follow_to_hold;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T suspended_to_waiting;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T off_to_suspended;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T waiting_to_suspended;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T hold_to_follow;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ready_to_start_to_cruise;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T ready_to_start_to_follow;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T to_sys_failure;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T to_off;
    /**
     * TRUE indicates override by the driver is active.
     * Depending on the value it implies transitions like in_regulation -> in_override, in_stop-> in_override or
     * in_override-> in_regulation (depending on current state).
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T override_active;
};

/**
 */
struct CASP_accf_mode_flags_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cc_only;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T hold_state;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T system_active;
};

/**
 */
struct CASP_accf_start_logic_flags_S
{
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T start_request;
    /**
     * External request to reset the autorestart timer
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T reset_autorestart_timer;
};

/**
 */
struct CASP_accf_state_composite_S
{
    /**
     */
    enum CASP_acc_state_info_E acc_state;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T cc_only;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_active;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_control_active;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_control_hold;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_cruise;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_fallback;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_follow;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_on;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_standby;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T acc_override;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T target_started;
};

/**
 * inputs required by ACCF from the project specific external function input logic
 */
struct CASP_accf_generic_input_S
{
    /**
     * Inhibit flags. Used to define inhibits based on external (P1) conditions.
     * 
     * These are used in normal ACCF state machine operation.
     * Everything to FALSE means no inhibit is required from external.
     */
    struct CASP_accf_inhibit_flags_S inhibit_flags;
    /**
     * State transition flags.
     * Only used when external component (e.g. PFIL) control the ACCF state transitions (macro
     * XACCF_NEW_ITFS_FILLED_BY_P1 set)
     */
    struct CASP_accf_transition_flags_S transition_flags;
    /**
     * Start logic flags.
     * Only used when external component (e.g. PFIL) control the ACCF state transitions (macro
     * XACCF_NEW_ITFS_FILLED_BY_P1 set)
     */
    struct CASP_accf_start_logic_flags_S start_logic_flags;
    /**
     * Mode flags.
     * Only used when external component (e.g. PFIL) control the ACCF state transitions (macro
     * XACCF_NEW_ITFS_FILLED_BY_P1 set)
     */
    struct CASP_accf_mode_flags_S mode_flags;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 * outputs from ACCF to the external project specific function logic / HMI
 */
struct CASP_accf_generic_outputs_S
{
    /**
     */
    struct CASP_accf_state_composite_S acc_state_composite;
    /**
     */
    struct CASP_accf_inhibit_signals_S inhibit_signals;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * TRUE when "short autorestart" is being performed.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_short_autorest_active;
    /**
     * TRUE when "short autorestart" is being performed.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_ext_autorest_active;
    /**
     * Hysteresis of the distance to stop.
     * TRUE means distance is below the threshold, FALSE otherwise.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_stop_distance_ok;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_lat_decel_request_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Desired deceleration by the lateral function
     * Note: This is a deceleration value => Positive value means negative acceleration is requested!
     * 
     * Range: [0U, 300U]
     * Unit: m/s^2
     * Scaling: 0.01
     */
    u16 desired_decel_cmps2;
    /**
     * Final velocity desired by the lateral function.
     * 
     * Range: [0U, 25000U]
     * Unit: km/h
     * Scaling: 0.01
     */
    u16 final_desired_speed_100th_kph;
    /**
     * The lateral function requesting the deceleration
     * NONE -> no deceleration requested
     * all other values request deceleration
     */
    enum CASP_lat_decel_req_source_E control_request;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_FUN_H */
