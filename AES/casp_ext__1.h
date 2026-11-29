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
 * \file casp_ext.h
 * \ingroup CASP
 * \brief External Signals
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_ext.h
 * Architect: Dominik Lenk
 * Owner:     Dominik Lenk
 * User:      dlenk
 * Date:      2026-08-13 17:01:08
 *
 */

#ifndef I_CASP_EXT_H
#define I_CASP_EXT_H

#include "dstdbool.h"
#include "dstdint.h"

#include "casp_gen.h"

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
enum CASP_classification_E
{
    /**
     * classification is not available
     * Could be, due to limited visibilty, initial state to be replaced over time, or perception technology limits
     */
    CASP_C_UNKNOWN = 0,
    /**
     * TODO
     */
    CASP_C_PEDESTRIAN = 1,
    /**
     * TODO
     */
    CASP_C_MOTORBIKE = 2,
    /**
     * TODO
     */
    CASP_C_CAR = 3,
    /**
     * TODO
     */
    CASP_C_TRUCK = 4,
    /**
     * TODO
     */
    CASP_C_BICYCLE = 5,
    /**
     * not applicable, anything that is type-less or is a cluster of different types (boundary object that merges
     * several objects together)
     */
    CASP_C_NA = 6,
    /**
     */
    CASP_C_BOUNDARY = 7,
    /**
     */
    CASP_C_ANIMAL = 8,
    /**
     */
    CASP_C_RESERVED = 9,
    /**
     * TODO
     */
    CASP_C_TRAVERSABLE = 10,
    /**
     * TODO
     */
    CASP_C_UNDER_DRIVEABLE = 11,
    /**
     * Classification is a construction area object (cones, poles, etc)
     */
    CASP_C_CA_OBJECT = 12
};

/**
 */
enum CASP_shil_cancellation_rate_E
{
    /**
     */
    CASP_SCR_NONE = 0,
    /**
     */
    CASP_SCR_SLOW = 1,
    /**
     */
    CASP_SCR_FAST = 2
};

/**
 */
enum CASP_driver_seatbelt_status_E
{
    /**
     */
    CASP_DSS_NOT_AVAILABLE = 0,
    /**
     */
    CASP_DSS_DR_SEATBELT_NOT_FASTEN = 1,
    /**
     */
    CASP_DSS_DR_SEATBELT_FASTEN = 2,
    /**
     */
    CASP_DSS_DR_SEATBELT_SW_ABN = 3
};

/**
 * State of the external AEB function
 */
enum CASP_aeb_state_E
{
    /**
     * AEB function is in OFF state
     */
    CASP_AEBS_OFF = 0,
    /**
     * AEB function is in OPERATIONAL state
     */
    CASP_AEBS_OPERATIONAL = 1,
    /**
     * AEB function is in ERROR state
     */
    CASP_AEBS_ERROR = 2
};

/**
 */
enum CASP_eps_status_E
{
    /**
     */
    CASP_ES_NORMAL = 0,
    /**
     */
    CASP_ES_REQ_TO_STOP = 1,
    /**
     */
    CASP_ES_OVERRIDE = 2,
    /**
     */
    CASP_ES_EPS_FAILURE = 3
};

/**
 */
enum CASP_lever_pos_E
{
    /**
     * Lever position at 1
     */
    CASP_LP_SHIFT_IN_1 = 0,
    /**
     * Lever position at 2
     */
    CASP_LP_SHIFT_IN_2 = 1,
    /**
     * Lever position at b (engine braking - favors lower gears)
     */
    CASP_LP_SHIFT_IN_B = 2,
    /**
     * Lever position at d
     */
    CASP_LP_SHIFT_IN_D = 3,
    /**
     * Lever position at d3
     */
    CASP_LP_SHIFT_IN_D3 = 4,
    /**
     * Lever position at d4
     */
    CASP_LP_SHIFT_IN_D4 = 5,
    /**
     * Lever position at l (low)
     */
    CASP_LP_SHIFT_IN_L = 6,
    /**
     * Lever position at neutral
     */
    CASP_LP_SHIFT_IN_NEUTRAL = 7,
    /**
     * Lever position at parking
     */
    CASP_LP_SHIFT_IN_PARKING = 8,
    /**
     * Lever position at reverse
     */
    CASP_LP_SHIFT_IN_REVERSE = 9,
    /**
     * Lever position at s (sport)
     */
    CASP_LP_SHIFT_IN_S = 10,
    /**
     */
    CASP_LP_UNKNOWN = 11
};

/**
 */
enum CASP_gear_shift_request_E
{
    /**
     * no gear shift requested
     */
    CASP_GSR_NONE = 0,
    /**
     * gear shift up requested
     */
    CASP_GSR_UP = 1,
    /**
     * gear shift down requested
     */
    CASP_GSR_DOWN = 2
};

/**
 */
enum CASP_park_brake_oper_status_E
{
    /**
     */
    CASP_PBOS_RELEASEMENT_COMPLETED = 0,
    /**
     */
    CASP_PBOS_ACTIVE = 1,
    /**
     */
    CASP_PBOS_RELEASE = 2,
    /**
     */
    CASP_PBOS_ACTIVATION_COMPLETED = 3,
    /**
     */
    CASP_PBOS_IN_OPERATION = 4,
    /**
     */
    CASP_PBOS_INIT_CHECK = 5,
    /**
     */
    CASP_PBOS_UNSTABLE = 6
};

/**
 */
enum CASP_lka_mode_E
{
    /**
     */
    CASP_LKAM_NORMAL = 0,
    /**
     */
    CASP_LKAM_LATE = 1,
    /**
     */
    CASP_LKAM_WARNING_ONLY = 2,
    /**
     */
    CASP_LKAM_EARLY = 3
};

/**
 */
enum CASP_ldw_mode_E
{
    /**
     */
    CASP_LDWM_EARLY = 0,
    /**
     */
    CASP_LDWM_NORMAL = 1,
    /**
     */
    CASP_LDWM_LATE = 2
};

/**
 */
enum CASP_gear_pos_actual_E
{
    /**
     */
    CASP_GPA_NEUTRAL = 0,
    /**
     */
    CASP_GPA_1ST = 1,
    /**
     */
    CASP_GPA_2ND = 2,
    /**
     */
    CASP_GPA_3RD = 3,
    /**
     */
    CASP_GPA_4TH = 4,
    /**
     */
    CASP_GPA_5TH = 5,
    /**
     */
    CASP_GPA_6TH = 6,
    /**
     */
    CASP_GPA_7TH = 7,
    /**
     */
    CASP_GPA_8TH = 8,
    /**
     */
    CASP_GPA_9TH = 9,
    /**
     */
    CASP_GPA_REVERSE = 10,
    /**
     */
    CASP_GPA_SHIFTING = 11,
    /**
     */
    CASP_GPA_INVALID = 12,
    /**
     */
    CASP_GPA_UNKNOWN = 13
};

/**
 * ENUM for the trigger signal for the MRM manouvre
 */
enum CASP_aeb_trigger_source_E
{
    /**
     * trigger from FC detection only
     */
    CASP_ATS_FC_ONLY = 0,
    /**
     * trigger from RADAR detection only
     */
    CASP_ATS_RADAR_ONLY = 1,
    /**
     * trigger by fusion of FC and RADAR data
     */
    CASP_ATS_FUSION = 2,
    /**
     * trigger source not applicable
     */
    CASP_ATS_NA = 3
};

/**
 * ENUM for the trigger signal for the MRM manouvre
 */
enum CASP_mrm_trigger_E
{
    /**
     */
    CASP_MRMT_DISABLED = 0,
    /**
     */
    CASP_MRMT_LEVEL1 = 1,
    /**
     */
    CASP_MRMT_LEVEL2 = 2
};

/**
 */
enum CASP_blinker_info_E
{
    /**
     */
    CASP_BI_UNAVAILABLE = 0,
    /**
     */
    CASP_BI_OFF = 1,
    /**
     */
    CASP_BI_LEFT = 2,
    /**
     */
    CASP_BI_RIGHT = 3,
    /**
     */
    CASP_BI_BOTH = 4
};

/**
 */
enum CASP_speed_unit_E
{
    /**
     * Speed Unit - km
     */
    CASP_SU_KM = 0,
    /**
     * Speed Unit - miles
     */
    CASP_SU_MILES = 1
};

/**
 * requested distance setting from the driver for longitudinal functions
 */
enum CASP_speed_limit_confirm_mode_E
{
    /**
     * speed limits handling deactivated for predictive ACC use cases
     */
    CASP_SLCM_OFF = 0,
    /**
     * mode for automatic confirmation of new speed limits.
     * Speed limit will be taken over without involvement of driver.
     */
    CASP_SLCM_AUTOMATIC = 1,
    /**
     * mode for manual confirmation of new speed limits.
     * Speed limit will only be taken over after confirmation from driver.
     */
    CASP_SLCM_MANUAL = 2
};

/**
 */
enum CASP_speed_limit_confirm_status_E
{
    /**
     */
    CASP_SLCS_UNDEFINED = 0,
    /**
     */
    CASP_SLCS_CONFIRMED = 1,
    /**
     */
    CASP_SLCS_REJECTED = 2
};

/**
 */
enum CASP_desired_speed_request_E
{
    /**
     * No speed control active
     */
    CASP_DSR_INACTIVE = 0,
    /**
     * Speed control active and plus button pressed shortly
     */
    CASP_DSR_SMALL_INCREASE = 1,
    /**
     * Speed control active and minus button pressed shortly
     */
    CASP_DSR_SMALL_DECREASE = 2,
    /**
     * Speed control active and plus button pressed long
     */
    CASP_DSR_BIG_INCREASE = 3,
    /**
     * Speed control active and minus button pressed long
     */
    CASP_DSR_BIG_DECREASE = 4,
    /**
     * Speed control active and resume button pressed
     */
    CASP_DSR_RESUME = 5,
    /**
     * Speed control active and set button pressed or no button pressed
     */
    CASP_DSR_STEADY = 6,
    /**
     * Set speed changed because of speed limit in this cycle.
     */
    CASP_DSR_SPEED_LIMIT = 7,
    /**
     * Set speed changed for another reason from outside
     */
    CASP_DSR_CUSTOM_CHANGE = 8
};

/**
 */
enum CASP_possbl_faster_lane_side_E
{
    /**
     * Faster lane side should be determined automatically by ADSP.
     */
    CASP_PFLS_AUTOMATIC = 0,
    /**
     * Faster lane side should be set to LEFT (defined by P1).
     */
    CASP_PFLS_LEFT = 1,
    /**
     * Faster lane side should be set to RIGHT (defined by P1).
     */
    CASP_PFLS_RIGHT = 2,
    /**
     * Faster lane side should be set to BOTH (defined by P1).
     */
    CASP_PFLS_BOTH = 3
};

/**
 * Enumeration describing the lateral hands off level
 */
enum CASP_lcs_hands_off_level_E
{
    /**
     * hands off level 0
     */
    CASP_LHOL_LEVEL0 = 0,
    /**
     * hands off level 1
     */
    CASP_LHOL_LEVEL1 = 1,
    /**
     * hands off level 2
     */
    CASP_LHOL_LEVEL2 = 2,
    /**
     * hands off level 3
     */
    CASP_LHOL_LEVEL3 = 3,
    /**
     * hands off level 4
     */
    CASP_LHOL_LEVEL4 = 4,
    /**
     * hands off level 5
     */
    CASP_LHOL_LEVEL5 = 5
};

/**
 */
enum CASP_lane_change_req_E
{
    /**
     * No lane change is requested
     */
    CASP_LCREQ_NO_REQUEST = 0,
    /**
     * Lane change to the left is requested
     */
    CASP_LCREQ_REQUEST_LEFT = 1,
    /**
     * Lane change to the right is requested
     */
    CASP_LCREQ_REQUEST_RIGHT = 2
};

/**
 * Intensity of the lane changes to be performed (whether more or less lane changes should be preferred).
 */
enum CASP_lc_intensity_E
{
    /**
     */
    CASP_LCI_UNKNOWN = 0,
    /**
     * ALCA should perform the least amount of lane changes
     */
    CASP_LCI_GENTLE = 1,
    /**
     * ALCA should perform a medium amount of lane changes
     */
    CASP_LCI_MEDIUM = 2,
    /**
     * ALCA should perform the most amount of lane changes
     */
    CASP_LCI_AGGRESSIVE = 3
};

/**
 */
enum CASP_alca_mode_E
{
    /**
     */
    CASP_ALCAM_UNKNOWN = 0,
    /**
     * Semi-automated lane change mode
     */
    CASP_ALCAM_SLCA = 1,
    /**
     * Proposed lane change mode
     */
    CASP_ALCAM_PLCA = 2,
    /**
     * Fully-automated lane change mode
     */
    CASP_ALCAM_FLCA = 3
};

/**
 */
enum CASP_road_type_E
{
    /**
     * Type of road unknown
     */
    CASP_ROT_UNKNOWN = 0,
    /**
     * Highway
     */
    CASP_ROT_HIGHWAY = 1,
    /**
     * Road type Innercity
     */
    CASP_ROT_INNERCITY = 2,
    /**
     * Road type inter urban
     */
    CASP_ROT_INTERURBAN = 3,
    /**
     * Road type urban expressway
     */
    CASP_ROT_URBAN_EXPRESSWAY = 4,
    /**
     * Road type rural road
     */
    CASP_ROT_RURAL_ROAD = 5
};

/**
 */
enum CASP_ego_lane_departure_stat_E
{
    /**
     * Ego Lane Departure Status - Not applicable
     */
    CASP_ELDS_NOT_APPLICABLE = 0,
    /**
     * Ego Lane Departure Status - No departure
     */
    CASP_ELDS_NO_DEPARTURE = 1,
    /**
     * Ego Lane Departure Status - departing to left
     */
    CASP_ELDS_DEPARTING_TO_LEFT = 2,
    /**
     * Ego Lane Departure Status - departing to right
     */
    CASP_ELDS_DEPARTING_TO_RIGHT = 3
};

/**
 */
enum CASP_speed_range_E
{
    /**
     * No speed classification assigned. This applies when the speed is either below the lower threshold or exceeds the
     * allowed speed range
     */
    CASP_SR_NONE = 0,
    /**
     * Low-speed mode of LCS, which results in a different system behavior
     */
    CASP_SR_LOW = 1,
    /**
     * High-speed mode of LCS, which results in a different system behavior
     */
    CASP_SR_HIGH = 2
};

/**
 */
enum CASP_target_cta_E
{
    /**
     * Target is not perpendicular to the host driving tube
     */
    CASP_TCTA_NONE = 0,
    /**
     * Target is perpendicular to the host driving tube and it is coming from the left of the host.
     */
    CASP_TCTA_LEFT = 1,
    /**
     * Target is perpendicular to the host driving tube and it is coming from the right of the host.
     */
    CASP_TCTA_RIGHT = 2
};

/**
 * Emergency braking state
 */
enum CASP_brake_request_state_E
{
    /**
     * No braking
     */
    CASP_BRS_OFF = 0,
    /**
     * Prefill the breaks
     */
    CASP_BRS_PREFILL = 1,
    /**
     * Brake for driver warning
     */
    CASP_BRS_WARN_BRAKE = 2,
    /**
     * Do partial braking
     */
    CASP_BRS_PART_BRAKE = 3,
    /**
     * Do full braking
     */
    CASP_BRS_FULL_BRAKE = 4,
    /**
     * Do driver brake support
     */
    CASP_BRS_DBS_BRAKE = 5
};

/**
 * The road harshness measured by the Vehicle
 */
enum CASP_road_harshness_lvl_E
{
    /**
     * Az RMS < 0.05g
     * Ex: Freshly paved road or smooth concrete
     */
    CASP_RHL_LOW = 0,
    /**
     * Az RMS 0.05g - 0.15g
     * Ex: Aged roads with cracks, expansion joints
     */
    CASP_RHL_MODERATE = 1,
    /**
     * Az RMS 0.15g - 0.4g
     * Ex: Potholes, small Gravel patches, deep joints
     */
    CASP_RHL_HIGH = 2,
    /**
     * Az RMS > 0.4g
     * Ex: Off road, heavy construction zones
     */
    CASP_RHL_EXTREME = 3,
    /**
     */
    CASP_RHL_UNAVAILABLE = 4
};

/**
 * Availability of adjacent lanes for AES/ESS.
 */
enum CASP_aes_ess_availability_E
{
    /**
     * No availability
     */
    CASP_AEA_NO_AVAILABILITY = 0,
    /**
     * Left lane available
     */
    CASP_AEA_LEFT_AVAILABLE = 1,
    /**
     * Right lane available
     */
    CASP_AEA_RIGHT_AVAILABLE = 2,
    /**
     * Both lanes available
     */
    CASP_AEA_BOTH_AVAILABLE = 3
};

/**
 * Allowance of lane change for AES/ESS.
 */
enum CASP_aes_ess_lane_allowance_E
{
    /**
     * No lane allowed
     */
    CASP_AELA_NOT_ALLOWED = 0,
    /**
     * Left lane available
     */
    CASP_AELA_LEFT_ALLOWED = 1,
    /**
     * Right lane allowed
     */
    CASP_AELA_RIGHT_ALLOWED = 2,
    /**
     * Both adjacent lanes allowed
     */
    CASP_AELA_BOTH_ALLOWED = 3
};

/**
 * External transitions for ALCA (= SLCA or FLCA)
 */
struct CASP_alca_ext_transitions_S
{
    /**
     * Flag to indicate if external available flag shall be used instead of internal.
     */
    bool_T use_ext_available;
    /**
     * External transition available flag.
     */
    bool_T available;
    /**
     * Flag to indicate if external request_reject flag shall be used instead of internal.
     */
    bool_T use_ext_request_reject;
    /**
     * External transition request_reject flag.
     */
    bool_T request_reject;
    /**
     * Trigger from P1 to exit the lane change FINISH state.
     */
    bool_T is_lc_finished;
};

/**
 * Generic inhibit struct used by different lateral functions like LCS, LKA, SLCA, ESS.
 */
struct CASP_latfunc_inhibits_S
{
    /**
     * Generic inhibit signal for transition from any state to Fail.
     */
    bool_T inhibit_to_fail;
    /**
     * Generic inhibit signal for transition from active to Suspend.
     */
    bool_T inhibit_to_suspend;
    /**
     * Generic inhibit signal for transition from active to available.
     */
    bool_T inhibit_to_available;
    /**
     * Generic inhibit signal for transition from active to ready to assist.
     */
    bool_T inhibit_to_ready_to_assist;
    /**
     * Driver is overruling the system.
     */
    bool_T driver_overrule;
};

/**
 * External request to decelerate
 */
struct CASP_ext_decel_request_S
{
    /**
     * Desired deceleration.
     * Note: This is a deceleration value => Positive value means negative acceleration is requested!
     * 
     * Range: [0U, 300U]
     * Unit: m/s^2
     * Scaling: 0.01
     */
    u16 desired_decel_cmps2;
    /**
     * Final velocity desired
     * 
     * Range: [0U, 25000U]
     * Unit: km/h
     * Scaling: 0.01
     */
    u16 final_desired_speed_100th_kph;
    /**
     * Whether deceleration is requested.
     * TRUE: deceleration request
     * FALSE: no request
     */
    bool_T is_control_requested;
};

/**
 * Requests related to buttons pressed by the driver (acc activation, set speed/distance change).
 */
struct CASP_driver_acc_input_S
{
    /**
     * Deceleration request from external.
     * Only applied if ext_decel_request.is_control_requested=TRUE.
     * Default (no request) should be FALSE / zeros.
     */
    struct CASP_ext_decel_request_S ext_decel_request;
    /**
     * External factor to be applied to the applicable desired distance.
     * One factor for each of the possible desired distances / time gaps.
     * 
     * Factor is in percent, 50 = 0.5, 100 = 1.0, 200 = 2.0 etc.
     * 
     * Value of 0 defines unset factor, which is treated the same way as a factor of 1.0 (=100 in u8).
     * 
     * Range: [0, 200]
     * Unit: %
     */
    u8 ext_factor_desired_dist[CASP_MAX_NUM_SET_DIST];
    /**
     * Maximum allowed ACC set speed.
     * The value at each cycle is considered, so it can change dynamically but also must not be unset in any cycle!
     * 
     * Unit defined by speed_unit (see CASP_driver_hmi_input_S).
     */
    u8 max_set_speed;
    /**
     * Minimum allowed ACC set speed.
     * The value at each cycle is considered, so it can change dynamically but also must not be unset in any cycle!
     * 
     * Unit defined by speed_unit (see CASP_driver_hmi_input_S).
     */
    u8 min_set_speed;
    /**
     * Defines up to 5 driver modes. The driver mode is specified by P1 and mapped to the corresponding level of the
     * config parameters for LOCT/TRAC
     * 
     * Range: [0, 4]
     * Unit: abstract
     */
    u8 driver_mode;
    /**
     * Defines up to 5 curve modes. The curve mode is specified by P1 and mapped to the corresponding level of the
     * config parameters for LOCT/TRAC
     * 
     * Range: [0, 4]
     * Unit: abstract
     */
    u8 curve_mode;
    /**
     * The value of the external set_speed to be taken over.
     * Only valid in case of ext_set_speed_req != CASP_DSR_INACTIVE.
     * 
     * Unit defined by speed_unit (see CASP_driver_hmi_input_S).
     */
    u8 ext_set_speed_value;
    /**
     * External value for the time gap index.
     * Only relevant if at the same time ext_desired_time_gap_req is TRUE.
     * 
     * Needs to be in the range [0, variant_config.set_distances_num].
     * 
     * Range: [0, CASP_MAX_NUM_SET_DIST]
     * Unit: Index
     */
    u8 ext_desired_time_gap_idx;
    /**
     * External request to increase/decrease the set speed.
     * Set speed will be updated on change of the signal (to a non zero value)
     * 
     * Unit defined by speed_unit (see CASP_driver_hmi_input_S).
     */
    si8 set_speed_delta_req;
    /**
     * External set speed overwrite active when this item is != CASP_DSR_INACTIVE.
     * In this case the enum value will provide the reason why the set speed was changed (e.g. + button press or speed
     * limit received).
     */
    enum CASP_desired_speed_request_E ext_set_speed_req;
    /**
     * \Description: An external interface to indicate direction for overtaking is necessary in case the faster lane is
     * determined from P1 (from HMI or P1 logic)
     * In case this signal assigned to AUTOMATIC, the faster lane side has to be determined inside ADSP using
     * current_country (ROMO).
     * 
     * \Required: this signal shall be assigned considering the direction of the faster lane. Without this signal the
     * feature Overtaking Pre-Boost cannot be activated or is activated to opposite direction
     */
    enum CASP_possbl_faster_lane_side_E possible_faster_lane_side;
    /**
     * ACC activation request via SET button
     * 
     * Range: [false, true]
     */
    bool_T activation_set_req;
    /**
     * ACC activation request via RES button
     * 
     * Range: [false, true]
     */
    bool_T activation_res_req;
    /**
     * ACC cancel request.
     * 
     * Range: [false, true]
     */
    bool_T cancel_req;
    /**
     * ACC set speed increase (small) is requested.
     * Size of the increase is defined by DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_speed_incr_small_req;
    /**
     * ACC set speed decrease (small) is requested.
     * Size of the increase is defined by DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_speed_decr_small_req;
    /**
     * TRUE when the ACC functionality is enabled.
     * Enabled means it is generally available and it can be activated if all other conditions are fulfilled. 
     * It does not imply that ACC is active right now.
     * 
     * Range: [false, true]
     */
    bool_T is_enabled;
    /**
     * ACC set speed increase (big) is requested.
     * Size of the increase is defined by DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_speed_incr_big_req;
    /**
     * ACC set speed decrease (big) is requested.
     * Size of the increase is defined by DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_speed_decr_big_req;
    /**
     * Request to change to the next ACC set distance (timegap).
     * The available set distances and their associated time are defined in the DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_dist_next_req;
    /**
     * Request to change to the previous ACC set distance (timegap), i.e. decrease the set distance index.
     * The available set distances and their associated time are defined in the DIVA config.
     * 
     * Range: [false, true]
     */
    bool_T set_dist_prev_req;
    /**
     * Request to reset/erase the set speed to unset / 0.
     * 
     * Range: [false, true]
     */
    bool_T set_speed_reset_req;
    /**
     * External driver input during auto restart.
     * 
     * TRUE indicates that the auto restart acceleration limit shall be ignored.
     * FALSE means normal platform logic applies.
     * 
     * Range: [false, true]
     */
    bool_T driver_input_during_autorest;
    /**
     * External request to update the desired time gap index according to ext_desired_time_gap_idx
     */
    bool_T ext_desired_time_gap_req;
    /**
     * Inhibit low speed curve control
     */
    bool_T inhibit_low_speed_curve;
    /**
     * Inhibition of pre boost is requested.
     * TRUE means no preboost shall be performed.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T inhibit_preboost;
    /**
     * Inhibition of curve control based on yaw rate (without prediction).
     * TRUE means this type of curve control shall not be performed.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T inhibit_curve_ctrl_no_pred;
    /**
     * Proactive request from P1 to inhibit "undertake prevention" during normal ACC regulation.
     * 
     * Use this (Global Inhibit) to disable UTP tracking entirely during FOLLOW/CRUISE mode 
     * 
     * TRUE means no undertake prevention shall be performed.
     */
    bool_T inhibit_undertake_prev;
    /**
     * Reactive request from P1 to override the "undertake prevention" during active override maneuvers.
     * 
     * Use this to temporarily bypass active UTP during ACC OVERRIDE state 
     * 
     * TRUE means undertake prevention will be override.
     */
    bool_T override_undertake_prev;
};

/**
 * Requests related to pACC (predictive ACC) from the driver (accept/decline speed limit, ...) or the HMI (max speed
 * limit, constant offset, ...).
 */
struct CASP_driver_pacc_input_S
{
    /**
     * Confirmation mode of pACC speed limits feature
     * OFF (indicates function is disabled)
     * Manual
     * Automatic
     */
    enum CASP_speed_limit_confirm_mode_E speed_limit_confirm_mode;
    /**
     * Confirmation status of the speed limit prompted to the driver for the confirmation. P1 can fill it accordingly
     * to the confirmation strategy and button configurations. 
     * It refers to the speed limit to be handled (== CASP_acc_speed_distance_info_S.pacc_speed_limit_to_confirm)
     * Enum values:
     * UNDEFINED
     * CONFIRMED
     * REJECTED
     */
    enum CASP_speed_limit_confirm_status_E speed_limit_confirmation_status;
    /**
     * The constant offset which should be added to each speed limit before using it as iACC set speed
     * Unit defined by speed_unit (see CASP_driver_hmi_input_S)
     * 
     * Range: [-10, 10]
     */
    si8 const_speed_offset;
    /**
     * Value of the speed limit to be used in case of unlimited speed limit area (i.e. Autobahn). 
     * Unitless, the unit will be handled according to (CASP_driver_hmi_input_S.speed_unit).
     */
    u8 speed_lim_unlimited;
    /**
     * Driver modes for curve control
     */
    u8 driver_mode_curve;
    /**
     * Signal to enable/disable reaction on predictive curves.
     */
    bool_T is_pred_curve_enabled;
    /**
     * Signal to enable/disable reaction on intersections (roundabout, give way, t junction and stop) ahead
     */
    bool_T is_pred_intersection_enabled;
    /**
     * Signal to enable/disable reaction on highway exit ahead
     */
    bool_T is_pred_highway_exit_enabled;
    /**
     * Inhibition flag to cancel current reaction on upcoming road event ahead
     */
    bool_T inhibit_next_event;
    /**
     * Inhibition of curve control based on curves ahead (from map)
     * TRUE means this type of curve control shall not be performed.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T inhibit_curve_ctrl_pred;
};

/**
 */
struct CASP_driver_lat_common_input_S
{
    /**
     * Status of the EPS.
     */
    enum CASP_eps_status_E eps_status;
    /**
     * Information from the EPS that the steer mode is currently chaning.
     * Note: steer_mode_changing = FALSE, is equal to previous requested_steer_mode = CONV
     */
    bool_T steer_mode_changing;
};

/**
 */
struct CASP_driver_lcs_input_S
{
    /**
     * Lane Centering System (LCS) inhibit flags which can be set to request function inhibition based on P1
     * conditions.
     */
    struct CASP_latfunc_inhibits_S inhibits;
    /**
     * P1 LCS Hands Off Level
     */
    enum CASP_lcs_hands_off_level_E handsoff_level;
    /**
     * External trigger for minimum risk maneuver (optional).
     */
    enum CASP_mrm_trigger_E mrm_trigger;
    /**
     * Externally computed SHIL cancellation rate.
     */
    enum CASP_shil_cancellation_rate_E shil_ext_cancellation_rate;
    /**
     * LCS activation is requested.
     * To be used with external HMI state machine (input to internal main state machine), i.e. when F_AD_INTERNAL_HMI
     * is NOT defined.
     */
    bool_T is_active;
    /**
     * Request to switch on LCS.
     * To be used for internal HMI state machine (Secondary switch), i.e. when F_AD_INTERNAL_HMI is defined.
     */
    bool_T is_switch_on;
    /**
     * External FLAG in order to inhibit SHIL.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T shil_inhibit;
    /**
     * Input signal that can inhibit specific SHIL sub-feature.
     * This will allow P1 to inhibit specific sub-feature activations when two activations happen at the same time to
     * prevent SHIL deactivation.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T allow_shil_opposite_deact;
};

/**
 */
struct CASP_driver_lka_input_S
{
    /**
     * Lane Keep Assist (LKA) inhibit flags which can be set to request function inhibition based on P1 conditions.
     */
    struct CASP_latfunc_inhibits_S inhibits;
    /**
     * Required LKA mode. Managed outside of ADSP.
     */
    enum CASP_lka_mode_E mode;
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
     * Input signal to switch on/off LKA sub feature "bicycle collision mitigation".
     */
    bool_T is_bicycle_enabled;
    /**
     * Input signal to switch on/off LKA sub feature "VRU (Vulnerable road user) collision mitigation (VCM)".
     */
    bool_T is_vcm_enabled;
    /**
     * Input signal to switch on/off LKA sub feature "lanes".
     */
    bool_T is_lanes_enabled;
    /**
     * Input signal to switch on/off ELK sub feature "lanes".
     */
    bool_T is_elk_lanes_enabled;
    /**
     * Input signal to switch on/off ELK sub feature "ELK-SHIL - stationary car with overlap"
     */
    bool_T is_elk_veh_stat_w_offs_enabled;
    /**
     * Flag to enable / disable LKA ESHIL - VRU mode
     */
    bool_T is_elk_vcm_enabled;
    /**
     * LKA activation is requested.
     * To be used with external HMI state machine (input to internal main state machine), i.e. when F_AD_INTERNAL_HMI
     * is NOT defined.
     */
    bool_T is_active;
    /**
     * Request to switch on LKA.
     * To be used for internal HMI state machine (Secondary switch), i.e. when F_AD_INTERNAL_HMI is defined.
     */
    bool_T is_switch_on;
    /**
     * Input signal to switch on/off LKA sub feature "vehicle oncoming".
     */
    bool_T is_veh_oncoming_enabled;
    /**
     * Input signal to switch on/off LKA sub feature "bike oncoming".
     */
    bool_T is_bike_oncoming_enabled;
    /**
     * Input signal to switch on/off LKA sub feature "road edge".
     */
    bool_T is_road_edge_enabled;
    /**
     * External activation FLAG in order to enable/disable "vehicle overtake" feature
     * This FLAG can also be used to check other "vehicle overtake" suspend conditions including radar status etc.
     */
    bool_T is_veh_overtake_enabled;
    /**
     * External activation FLAG in order to enable/disable "bike overtake" feature
     * This FLAG can also be used to check other "bike overtake" suspend conditions including radar status etc.
     */
    bool_T is_bike_overtake_enabled;
    /**
     * Input signal that triggers LKA planner to plan the second shift in LKA path
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T enable_shift_phase2;
};

/**
 */
struct CASP_driver_ldw_input_S
{
    /**
     * Lane Departure Warning (LDW) inhibit flags which can be set to request function inhibition based on P1
     * conditions.
     */
    struct CASP_latfunc_inhibits_S inhibits;
    /**
     * Required LDW mode. Managed outside of ADSP.
     */
    enum CASP_ldw_mode_E mode;
    /**
     * LDW activation is requested.
     * To be used with external HMI state machine (input to internal main state machine), i.e. when F_AD_INTERNAL_HMI
     * is NOT defined.
     */
    bool_T is_active;
};

/**
 * Input struct for (semi-)automated lane change functionality (ALCA).
 * The same inputs are used whether semi automated lane change (SLCA) or fully automated lane change (FLCA) shall be
 * performed. Whether SLCA or FLCA is active, is defined by the FI F_AD_LANE_CHANGE_PROPOSAL (FLCA if ON).
 */
struct CASP_driver_alca_input_S
{
    /**
     * (Semi-)Automated Lane Change Assist (ALCA) inhibit flags which can be set to request function inhibition based
     * on P1 conditions.
     */
    struct CASP_latfunc_inhibits_S inhibits;
    /**
     * External transitions for ALCA (= SLCA or FLCA)
     */
    struct CASP_alca_ext_transitions_S ext_transitions;
    /**
     */
    enum CASP_alca_mode_E mode;
    /**
     * P1 ALCA Hands Off Level
     */
    enum CASP_lcs_hands_off_level_E handsoff_level;
    /**
     * External signal to request a lane change by the driver. To be used by ALFU ALCA as an input for the lane change
     * request (e.g. based on turin indicator).
     */
    enum CASP_lane_change_req_E lane_change_request;
    /**
     * Specifies whether more or less lane changes should be preferred.
     */
    enum CASP_lc_intensity_E lane_change_mode;
    /**
     * ALCA activation is requested.
     * To be used with external HMI state machine (input to internal main state machine), i.e. when F_AD_INTERNAL_HMI
     * is NOT defined.
     */
    bool_T is_active;
    /**
     * Whether automatic overtaking on the right side should be prevented.
     */
    bool_T auto_overtake_inhibit_right;
    /**
     * Whether automatic overtaking on the left side should be prevented.
     */
    bool_T auto_overtake_inhibit_left;
    /**
     * Whether there is an active confirmation to perform this type of lane change. 
     * 
     * Could be set to TRUE by P1 after a confirmation request or kept at constant TRUE to have fully automated lane
     * change or constant FALSE to never do this type of lane change.
     */
    bool_T is_overtake_confirmed;
    /**
     * Whether there is an active confirmation to perform this type of lane change (changing lane to take a ramp on or
     * off the current road). 
     * 
     * Could be set to TRUE by P1 after a confirmation request or kept at constant TRUE to have fully automated lane
     * change or constant FALSE to never do this type of lane change.
     */
    bool_T is_ramp_on_off_confirmed;
    /**
     * Whether there is an active confirmation to perform this type of lane change (changing lane because the current
     * lane is closing). 
     * 
     * Could be set to TRUE by P1 after a confirmation request or kept at constant TRUE to have fully automated lane
     * change or constant FALSE to never do this type of lane change.
     */
    bool_T is_dodging_confirmed;
};

/**
 */
struct CASP_driver_ess_input_S
{
    /**
     * Emergency Steering System (ESS) inhibit flags which can be set to request function inhibition based on P1
     * conditions.
     */
    struct CASP_latfunc_inhibits_S inhibits;
    /**
     * This signal provides information regarding the direction of driver steering evasion.
     */
    enum CASP_side_E driver_evasive_steering_status;
    /**
     * Inhibit flag to prevent the Emergency Steering System (ESS) from transitioning into the
     * Heading Alignment state.
     *
     * Range: [FALSE, TRUE]
     */
    bool_T inhibit_to_heading_alignment;
    /**
     * indicating if ESS is activated by the driver
     * 
     * Note: former name was 'is_ess_switched_on'
     * 
     * Range: [false, true]
     */
    bool_T is_active;
};

/**
 * Driver input related to lateral functions (LKA, LCS).
 */
struct CASP_driver_lat_input_S
{
    /**
     * Common part relevant for more than one lateral function.
     */
    struct CASP_driver_lat_common_input_S common;
    /**
     * Lane Centering System (LCS) specific part of the lateral input.
     */
    struct CASP_driver_lcs_input_S lcs;
    /**
     * Lane keep assist (LKA) specific part of the lateral input.
     */
    struct CASP_driver_lka_input_S lka;
    /**
     * Lane Departure Warning (LDW) specific part of the lateral input.
     */
    struct CASP_driver_ldw_input_S ldw;
    /**
     * Automated Lane Change Assist (ALCA) specific part of the lateral input.
     */
    struct CASP_driver_alca_input_S alca;
    /**
     * Emergency Steering System (ESS) specific part of the lateral input.
     */
    struct CASP_driver_ess_input_S ess;
};

/**
 */
struct CASP_driver_hmi_input_S
{
    /**
     * Requests related to buttons pressed by the driver (acc activation, set speed/distance change).
     */
    struct CASP_driver_acc_input_S acc_input;
    /**
     * Requests related to pACC (predictive ACC) from the driver (accept/decline speed limit, ...) or the HMI (max
     * speed limit, constant offset, ...).
     */
    struct CASP_driver_pacc_input_S pacc_input;
    /**
     * Input related to lateral functions (LKA, LCS).
     */
    struct CASP_driver_lat_input_S lat_input;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Speed displayed to the driver on the HMI (meter speed) with a resolution of 0.01.
     * Unit is defined by speed_unit (km/h or miles/h).
     * 
     * So value of 100 represents 1 km/h or 1 mile/h depending on speed_unit.
     * 
     * Range: [0, 40000]
     */
    u16 displayed_speed_100th;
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
     * Unit of displayed vehicle speed (km/h or mph)
     */
    enum CASP_speed_unit_E speed_unit;
};

/**
 * Input flags from external (P1) function logic related to LCS.
 */
struct CASP_ext_lcs_logic_flags_S
{
    /**
     * Represents the speed range for LCS.
     */
    enum CASP_speed_range_E vehicle_speed_range;
    /**
     * Indicates whether lane detection is sufficient for LCS
     */
    bool_T is_lane_recognized;
    /**
     * Allows LCS to restart during a shutdown process
     */
    bool_T return_to_operation;
};

/**
 * Input flags from external (P1) function logic related to LKA.
 */
struct CASP_ext_lka_logic_flags_S
{
    /**
     * Indicates the direction of departure for the LKA lane marker scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_lane_marker;
    /**
     * Indicates the direction of departure for the ELK road edge scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_road_edge;
    /**
     * Indicates the direction of departure for the ELK overtaking scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_generic;
    /**
     * Indicates the direction of departure for the E-Shil scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_eshil;
    /**
     * Indicates whether LKA can be activated
     */
    bool_T is_assist_possible;
    /**
     * Indicates that the basic conditions for an LKA lane marker scenario are met
     */
    bool_T is_lm_basic_cond_available;
    /**
     * Indicates that the speed is in range for LKA Lane Marker scenario
     */
    bool_T is_lm_speed_range;
    /**
     * Indicates that the basic conditions for an ELK road edge scenario are met
     */
    bool_T is_re_basic_cond_available;
    /**
     * Indicates that the speed is in range for ELK Road Edge scenario
     */
    bool_T is_re_speed_range;
    /**
     * Indicates that the basic conditions for an ELK oncoming scenario are met
     */
    bool_T is_onc_basic_cond_available;
    /**
     * Indicates that the speed is in range for Oncoming scenario
     */
    bool_T is_onc_speed_range;
    /**
     * Indicates that the basic conditions for an ELK overtaking scenario are met
     */
    bool_T is_ovt_basic_cond_available;
    /**
     * Indicates that the speed is in range for Overtaking scenario
     */
    bool_T is_ovt_speed_range;
    /**
     * Indicates that the basic conditions for an ELK VRU (Vulnerable Road User) scenario are met.
     */
    bool_T is_vru_basic_cond_available;
    /**
     * Indicates that the speed is in range for VRU scenario
     */
    bool_T is_vru_speed_range;
    /**
     * Indicates that the basic conditions for an E-Shil scenario are met.
     */
    bool_T is_eshil_basic_cond_available;
    /**
     * Indicates that the speed is in range for E-Shil scenario
     */
    bool_T is_eshil_speed_range;
    /**
     * Represents the inhibition of LKA by blinker
     */
    bool_T inhibit_by_blinker;
    /**
     * Indicates whether LKA should plan to center the vehicle in the lane. If True, the reference position is at the
     * center of the lane otherwise not
     */
    bool_T plan_to_center;
};

/**
 * Input flags from external (P1) function logic related to LDW.
 */
struct CASP_ext_ldw_logic_flags_S
{
    /**
     * Indicates the direction of departure for the LDW lane marker scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_lane_marker;
    /**
     * Indicates the direction of departure for the LDW road edge scenario
     */
    enum CASP_ego_lane_departure_stat_E depature_status_road_edge;
    /**
     * Indicates the direction of departure for the LDW
     */
    enum CASP_ego_lane_departure_stat_E depature_status_generic;
    /**
     * Indicates whether LDW can be activated
     */
    bool_T is_warning_possible;
    /**
     * Indicates that the basic conditions for an LDW lane marker scenario are met
     */
    bool_T is_lm_basic_cond_available;
    /**
     * Indicates that the basic conditions for an LDW road edge scenario are met
     */
    bool_T is_re_basic_cond_available;
};

/**
 * Input flags from external (P1) function logic related to lateral functions.
 */
struct CASP_ext_lat_logic_flags_S
{
    /**
     * External input flags related to lane centering (LCS).
     */
    struct CASP_ext_lcs_logic_flags_S lcs;
    /**
     * External input flags related to lane keep assist (LKA).
     */
    struct CASP_ext_lka_logic_flags_S lka;
    /**
     * External input flags related to lane departure warning (LDW).
     */
    struct CASP_ext_ldw_logic_flags_S ldw;
    /**
     * Represents the point in time when the associated information item was created.
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     */
    bool_T valid;
};

/**
 */
struct CASP_extended_veh_input_signals_S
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
     * Driver's Seat-belt Status
     */
    enum CASP_driver_seatbelt_status_E driver_seatbelt_status;
    /**
     * Blinker set by the driver
     */
    enum CASP_blinker_info_E blinker_info;
    /**
     * The road harshness measured by the vehicle
     */
    enum CASP_road_harshness_lvl_E road_harshness;
    /**
     * Act Flag of ABS (abs_activation_status)
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T abs_control_active;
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
struct CASP_brake_system_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * EPB Status
     */
    enum CASP_park_brake_oper_status_E park_brake_operation_status;
    /**
     * Brake pressed flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T brake_pedal_pressed;
    /**
     * Brake Error Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T brake_in_error;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Break pedal position. 0 is no break, 100 is full break
     * 
     * Range: [0, 100]
     * Unit: percentage
     */
    u8 brake_pedal_pos_pcnt;
};

/**
 */
struct CASP_powertrain_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * engine speed
     * 
     * Range: [0, 65535]
     * Unit: Revolutions per Minute
     */
    u32 engine_speed_rpm;
    /**
     * AccelPedal Position
     * 
     * Range: [0, 1000]
     * Unit: Decipercent
     */
    u16 throttle_pos_dpcnt;
    /**
     * engine asl display mode data 2
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T clutch_pedal_pressed;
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
     * Current gear position (in the gearbox).
     * TODO: enum used still based on XJMB, needs to be adapted.
     */
    enum CASP_gear_pos_actual_E gear_pos_current;
    /**
     * Current gear lever position
     * TODO: enum used still based on XJMB, needs to be adapted.
     */
    enum CASP_lever_pos_E gear_lever_pos;
    /**
     * ENUM to indicate if a gear shift is requested for manual transmission to avoid high engine rpm.
     */
    enum CASP_gear_shift_request_E gear_shift_request;
};

/**
 */
struct CASP_steering_sensor_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Steering angle signal
     * 
     * Range: [-7560, 7560]
     * Unit: Decidegree
     */
    si16 steer_wheel_angle_ddeg;
    /**
     * Steering Torque
     * 
     * Range: [-32768, 32767]
     * Unit: Millinewtonmeters
     */
    si16 steer_wheel_torque_mnm;
    /**
     * Steering Speed
     * 
     * Range: [-20000, 20000]
     * Unit: Decidegree per Second
     */
    si16 steer_wheel_vel_ddegps;
    /**
     * The torque applied by the EPS motor
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: mnm
     */
    si16 eps_motor_torque_mnm;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * flag if driver has hands off the steering wheel
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T driver_hands_off_whl;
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
struct CASP_speed_sensor_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Frequency of the front left wheel in (10th) revolutions per minute.
     * 
     * Negative indicate backward rotation.
     * 
     * Range: [-32768, 32767]
     * Unit: rpm
     */
    si16 front_left_wheel_vel_10th_rpm;
    /**
     * Frequency of the front right wheel in (10th) revolutions per minute.
     * 
     * Negative indicate backward rotation.
     * 
     * Range: [-32768, 32767]
     * Unit: rpm
     */
    si16 front_right_wheel_vel_10th_rpm;
    /**
     * Frequency of the rear left wheel in (10th) revolutions per minute.
     * 
     * Negative indicate backward rotation.
     * 
     * Range: [-32768, 32767]
     * Unit: rpm
     */
    si16 rear_left_wheel_vel_10th_rpm;
    /**
     * Frequency of the rear right wheel in (10th) revolutions per minute.
     * 
     * Negative indicate backward rotation.
     * 
     * Range: [-32768, 32767]
     * Unit: rpm
     */
    si16 rear_right_wheel_vel_10th_rpm;
    /**
     * vehicle speed
     * 
     * Range: [-32768, 32767]
     * Unit: Centimeters per Second
     */
    si16 vehicle_speed_cmps;
    /**
     * Left-front wheel speed pulse counter
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 front_left_wheel_pulse_count;
    /**
     * Right-front wheel speed pulse counter
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 front_right_wheel_pulse_count;
    /**
     * Left-rear wheel speed pulse counter
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 rear_left_wheel_pulse_count;
    /**
     * Right-rear wheel speed pulse counter
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 rear_right_wheel_pulse_count;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * FL wheel speed sensor Failure Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T front_left_whl_speed_sens_fail;
    /**
     * FR wheel speed sensor Failure Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T front_right_whl_speed_sens_fail;
    /**
     * RL wheel speed sensor Failure Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T rear_left_wheel_speed_sens_fail;
    /**
     * RR wheel speed sensor Failure Flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T rear_right_whl_speed_sens_fail;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Information from gyro sensor (acceleration, yaw rate)
 */
struct CASP_gyro_sensor_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Lateral acceleration of the ego vehicle
     * 
     * Range: [-2450, 2445]
     * Unit: Centimeters per Squaresecond
     */
    si16 lat_accel_cmps2;
    /**
     * Longitudinal acceleration of the ego vehicle
     * 
     * Range: [-2450, 2445]
     * Unit: Centimeters per Squaresecond
     */
    si16 longitud_accel_cmps2;
    /**
     * Yaw rate of the ego vehicle
     * 
     * Range: [-2182, 2177]
     * Unit: Milliradiants per Second
     */
    si16 yaw_rate_mradps;
    /**
     * TRUE if any error is detected on the yaw rate sensor that makes it's data unusable
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T yaw_rate_sensor_in_error;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
};

/**
 * Structure containing the air temperature from the vehicle
 */
struct CASP_temperature_sensor_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, U32_MAX]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, U8_MAX]
     */
    u8 update_count;
    /**
     * Outside temperature in deg celsius
     * 
     * Range: [SI8_MIN, SI8_MAX]
     * Unit: cel
     */
    si8 outside_temperature_deg_cels;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_veh_input_signals_S
{
    /**
     */
    struct CASP_extended_veh_input_signals_S ext_veh_input_signals;
    /**
     */
    struct CASP_brake_system_input_S brake_system_input;
    /**
     */
    struct CASP_powertrain_input_S powertrain_input;
    /**
     */
    struct CASP_steering_sensor_input_S steering_sensor_input;
    /**
     */
    struct CASP_speed_sensor_input_S speed_sensor_input;
    /**
     * Information from gyro sensor (acceleration, yaw rate)
     */
    struct CASP_gyro_sensor_input_S gyro_sensor_input;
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
};

/**
 * information from external AEB function
 */
struct CASP_ext_aeb_ess_input_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * The currently estimated deceleration necessary for AEB (after arbitration).
     * This value is expected to be computed even if AEB is not braking yet (e.g. in WARN state).
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm/s^2
     */
    si16 decel_request_cmps2;
    /**
     * final time_to_collision after arbitration
     * 
     * Range: [0U, U16_MAX]
     * Unit: ms
     */
    u16 time_to_collision_ms;
    /**
     * ENUM to indicate the function state of the external AEB function
     */
    enum CASP_aeb_state_E aeb_state;
    /**
     * Defines the trigger source for AEB
     */
    enum CASP_aeb_trigger_source_E aeb_trigger_source;
    /**
     * The final brake state (after arbitration).
     */
    enum CASP_brake_request_state_E decel_state;
    /**
     * The target Id of the AEB object: For ME based AEB, it would be the CIPV id.
     * 
     * Range: [0, 255]
     */
    u8 aeb_target_id;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * indicating if an external AEB function is warning
     * 
     * Range: [false, true]
     */
    bool_T is_aeb_warning;
    /**
     * indicating if an external AEB function is braking
     * 
     * Range: [false, true]
     */
    bool_T is_aeb_braking;
    /**
     * indicating if an external AEB function is available
     * 
     * Range: [false, true]
     */
    bool_T is_aeb_available;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Adjacent lane information relevant for the shift in lane (SHIL) functionality.
 */
struct CASP_shil_adj_lane_obj_info_S
{
    /**
     * Hold Shift in lane if object is still in left BSD zone (FC object was reason of shift in lane before)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_rear_object_left_hold;
    /**
     * Hold Shift in lane if object is still in right BSD zone (FC object was reason of shift in lane before)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_rear_object_right_hold;
    /**
     * Hold Shift in lane if left stagnating object is still beside host (FC object was reason of shift in lane before)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_side_object_left_hold;
    /**
     * Hold Shift in lane if right stagnating object is still beside host (FC object was reason of shift in lane
     * before)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_side_object_right_hold;
};

/**
 * Information relevant to detect collisions (DTC,TTC) in the ego lane for example for rear object.
 */
struct CASP_ego_lane_obj_coll_info_S
{
    /**
     * Time to collision of detected object.
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 obj_ttc_ms;
    /**
     * Absolute speed of the detected object on the ego lane (front/rear)
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: cm/s
     */
    si16 obj_abs_speed_cmps;
    /**
     * Distance to collision of detected object.
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: cm
     */
    si16 obj_dtc_cm;
    /**
     * ID of the object (from dynamic object list).
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     */
    u8 obj_id;
    /**
     * Classification of detected object.
     */
    enum CASP_classification_E object_classification;
    /**
     * Presence of the object.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_obj_present;
};

/**
 * Information relevant to detect collisions (DTC,TTC, object existence) for example in an adjacent lane.
 */
struct CASP_obj_collision_info_S
{
    /**
     * The rear critical distance defined by regulation UN R79
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 rear_critical_distance_cm;
    /**
     * Time to collision of detected in front.
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 front_obj_ttc_ms;
    /**
     * Time to collision of detected at the rear.
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 rear_obj_ttc_ms;
    /**
     * Distance to collision of detected object in front.
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: cm
     */
    si16 front_obj_dtc_cm;
    /**
     * Distance to collision of detected object at the rear.
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: cm
     */
    si16 rear_obj_dtc_cm;
    /**
     * ID of the front object (from dynamic object list).
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     */
    u8 front_obj_id;
    /**
     * ID of the rear object (from dynamic object list).
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     */
    u8 rear_obj_id;
    /**
     * ID of the side object (from dynamic object list).
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     */
    u8 side_obj_id;
    /**
     * Classification of detected front object.
     */
    enum CASP_classification_E front_obj_classification;
    /**
     * Classification of detected rear object.
     */
    enum CASP_classification_E rear_obj_classification;
    /**
     * Classification of detected side object.
     */
    enum CASP_classification_E side_obj_classification;
    /**
     * Presence of front object.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_front_obj_present;
    /**
     * Presence of rear object.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_rear_obj_present;
    /**
     * Presence of an object on the side next to the ego vehicle.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_side_object_present;
};

/**
 * Adjacant lane object information (collision objects, BSD info, ...)
 */
struct CASP_adj_lane_object_info_S
{
    /**
     */
    struct CASP_shil_adj_lane_obj_info_S shil_adjacent_lane_info;
    /**
     */
    struct CASP_obj_collision_info_S obj_coll_info_left_lane;
    /**
     */
    struct CASP_obj_collision_info_S obj_coll_info_right_lane;
    /**
     * Front collision object in ego lane.
     */
    struct CASP_ego_lane_obj_coll_info_S obj_coll_info_front_ego_lane;
    /**
     * Rear collision object in ego lane.
     */
    struct CASP_ego_lane_obj_coll_info_S obj_coll_info_rear_ego_lane;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Minimum between left lane speed limit and front closest target speed of this lane
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 allowed_spd_left_lane_cmps;
    /**
     * Minimum between right lane speed limit and front closest target speed of this lane
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 allowed_spd_right_lane_cmps;
    /**
     * Minimum between ego lane speed limit and front closest target speed of this lane
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 allowed_spd_ego_lane_cmps;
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
};

/**
 * Driving Tube intersection point information.
 */
struct CASP_dt_intersection_pt_info_S
{
    /**
     * The corrected time to intersection point for the ego vehicle.
     * 
     * Unit: ms
     */
    u16 time_to_intersection_ms;
    /**
     * The distance from the ego vehicle to the intersection point of the target with the DT.
     * 
     * Unit: cm
     */
    u16 distance_to_intersection_cm;
    /**
     * The time the target needs to reach this intersection.
     * 
     * Unit: ms
     */
    u16 target_tti_ms;
};

/**
 * Collision target information based on CAFS/COLT.
 */
struct CASP_ext_collision_target_S
{
    /**
     * Information about the point where this object would enter the driving tube.
     */
    struct CASP_dt_intersection_pt_info_S pt_of_entry;
    /**
     * Information about the point where this object would exit the driving tube.
     */
    struct CASP_dt_intersection_pt_info_S pt_of_exit;
    /**
     * The target velocity at the entry point of the relative velocity time interval projected onto the host driving
     * tube orientation at that point.
     * 
     * Range: [-32768, 32767]
     * Unit: cm/s
     */
    si16 projected_target_velocity_cmps;
    /**
     * ID of the object in the dyn_object ID space.
     * 
     * ID from 0 to 99 indicates that it is a extended target
     * ID from 100 to 200 indicates that it is a pedestrian
     */
    u8 track_id;
    /**
     * Indicator of target location for cross traffic alert (CTA).
     */
    enum CASP_target_cta_E target_cta_info;
    /**
     */
    bool_T has_collision;
};

/**
 * Collision target list based on CAFS/COLT.
 */
struct CASP_ext_collision_targets_S
{
    /**
     * Array of objects with collision information.
     * 
     * Note: Provides information for all known objects, even if they have no collision or crossing path.
     * Attributes inside the object can be used to tell if the object is crossing and/or colliding.
     */
    struct CASP_ext_collision_target_S objects[CASP_EMOD_MAX_NUM_OBJECTS];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Number of actual valid elements inside the 'objects' array. Has to be smaller or equal the size of
     * max_num_objects.
     * 
     * Range: [0, CASP_EMOD_MAX_NUM_OBJECTS]
     */
    u8 num_objects;
    /**
     * Maximum number of valid objects that could be stored inside the 'objects' array.
     * Has to be smaller or equal the size of the array.
     * 
     * Range: [0, CASP_EMOD_MAX_NUM_OBJECTS]
     */
    u8 max_num_objects;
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
 * Provides information about available free path to steer to during an AES maneuver to avoid collision with a target
 * in front.
 */
struct CASP_aes_ess_free_path_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Lateral distance from left edge of target to left lane at current ego (TTC=x) location, Negative value means
     * that the target edge is outside of the lane mark type.
     * 
     * Range: [-1000, 1000]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_left_at_ego_cm;
    /**
     * Lateral distance from right edge of target to right lane at current ego (TTC=x) location, Negative value means
     * that the target edge is outside of the lane mark type.
     * 
     * Range: [-1000, 1000]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_right_at_ego_cm;
    /**
     * Lateral distance from left edge of target to left lane at collision point (TTC=0) location,, Negative value
     * means that the target edge is outside of the lane mark type.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_left_at_col_cm;
    /**
     * Lateral distance from left edge of target to left lane at collision point (TTC=0) location ,Negative value means
     * that the target edge is outside of the lane mark type.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_right_at_col_cm;
    /**
     * Lateral distance from the target's left edge to the left adjacent lane at the collision point (TTC=X). If an
     * object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to
     * the lane mark, used for ESS.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_next_left_at_ego_cm;
    /**
     * Lateral distance from the target's right edge to the right adjacent lane at the collision point (TTC=X). If an
     * object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to
     * the lane mark.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_next_right_at_ego_cm;
    /**
     * Lateral distance from the targets left edge to the left adjacent lane at the collision point (TTC=0). If an
     * object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to
     * the lane mark, used for ESS.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_next_left_at_col_cm;
    /**
     * Lateral distance from the target's right edge to the right adjacent lane at the collision point (TTC=0). If an
     * object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to
     * the lane mark.
     * 
     * Range: [-500, 500]
     * Unit: cm
     */
    si16 trgt_lat_dst_to_next_right_at_col_cm;
    /**
     * Headway distance to the target in centimeters.
     * 
     * Range: [-100, 20000]
     * Unit: cm
     */
    si16 dist_to_collision_cm;
    /**
     * The required deceleration represents the longitudinal deceleration that the ego vehicle must apply, at the
     * current time, in order to avoid a collision with the identified critical object.
     * 
     * Range: [-1280, 1280]
     * Unit: cm/s^2
     */
    si16 required_decel_current_ttc_cmps2;
    /**
     * The time remaining for the ego vehicle to have a collision with the target if the vehicle maintained the same
     * velocity and acceleration values.
     * 
     * Range: [0U, 10000U]
     * Unit: ms
     */
    u16 time_to_collision_ms;
    /**
     * The required lateral offset for steering to the left for avoidance.
     * 
     * Range: [0U, 1000U]
     * Unit: cm
     */
    u16 steering_offset_to_left_cm;
    /**
     * The required lateral offset for steering to the right for avoidance.
     * 
     * Range: [0U, 1000U]
     * Unit: cm
     */
    u16 steering_offset_to_right_cm;
    /**
     * Free path after the collision point in lane to the left (longitudinal extension after the collision point).
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_left_cm;
    /**
     * Free path after the collision point in lane to the left (longitudinal extension after the collision point).
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_right_cm;
    /**
     * Free path after the collision point in next lane to the left.
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_next_left_cm;
    /**
     * Free path after the collision point in next lane to the right.
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_next_right_cm;
    /**
     * Free path after the collision point in next lane threshold.
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_next_lane_threshold_cm;
    /**
     * Free path after the collision point in lane threshold.
     * 
     * Range: [0U, 20000U]
     * Unit: cm
     */
    u16 free_path_to_in_lane_threshold_cm;
    /**
     * TTC used threshold.
     * 
     * Range: [0U, 10000U]
     * Unit: ms
     */
    u16 aes_ttc_threshold_ms;
    /**
     * This is the distance measured from the left edge of the ego vehicle to the lane boundary.
     * 
     * Range: [0U, 2000U]
     * Unit: cm
     */
    u16 ego_dist_to_left_boundary_cm;
    /**
     * This is the distance measured from the right edge of the ego vehicle to the lane boundary.
     * 
     * Range: [0U, 2000U]
     * Unit: cm
     */
    u16 ego_dist_to_right_boundary_cm;
    /**
     * This is the lateral distance at the end of the free path, calculated after the collision point, used to
     * determine whether sufficient space remains to continue the maneuver beyond the target.
     * 
     * Range: [0U, 2000U]
     * Unit: cm
     */
    u16 lat_freespace_beyond_trgt_cm;
    /**
     * Type of the target
     */
    enum CASP_classification_E target_classification;
    /**
     * The side where steering is allowed/possible (LEFT/RIGHT) if there is enough space within the next lane (left and
     * right) to allow steering and enough freespace (TTC beyond object) for steering
     * NONE if no steering is allowed/possible.
     */
    enum CASP_side_E steering_allowed_in_lane;
    /**
     * There is enough space within the next lane (left, right, both) to allow steering and enough freespace (TTC
     * beyond object) for steering.
     */
    enum CASP_aes_ess_lane_allowance_E steering_allowed_in_adjacent_lane;
    /**
     * Lane mark availability.
     */
    enum CASP_aes_ess_availability_E adjacent_lanes_availability;
    /**
     * ID of object (Vehicle, VRU.. etc.) for which the activation was issued.
     * 
     * Range: [0U, 255U]
     */
    u8 collision_trgt_id;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, 255U]
     */
    u8 update_count;
    /**
     * AES level alert indication (might be part of AEB alert).
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_aes_alert_on;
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

#endif /* I_CASP_EXT_H */
