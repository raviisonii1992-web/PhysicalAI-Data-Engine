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
 * \file casp_pln.h
 * \ingroup CASP
 * \brief Planning Subsystem Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_pln.h
 * Architect: Dominik Lenk
 * Owner:     Fabian Nuber
 * User:      dlenk
 * Date:      2026-04-29 17:29:33
 *
 */

#ifndef I_CASP_PLN_H
#define I_CASP_PLN_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_fun.h"
#include "casp_gen.h"
#include "casp_obj.h"
#include "casp_rat.h"

#include "gl2dfloat_types.h"
#include "mtlifloat_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * Emergency steering warning for the HMI
 */
enum CASP_ess_hmi_warning_E
{
    /**
     * No Warning
     */
    CASP_EHW_WARNING_OFF = 0,
    /**
     * ess display warning
     */
    CASP_EHW_WARNING_L1 = 1
};

/**
 * Blocking reasons for ESPL evasion trajectory planning and execution
 */
enum CASP_espl_blocking_reason_E
{
    /**
     * No blocking reason active (normal planning or idle)
     */
    CASP_EBR_NONE = 0,
    /**
     * Evasion direction is unknown or invalid
     */
    CASP_EBR_EVASION_DIR_UNKNOWN = 1,
    /**
     * Target limit lane boundary is not usable
     */
    CASP_EBR_LIMIT_LANE_NOT_USABLE = 2,
    /**
     * Insufficient lateral margin to limit boundary
     */
    CASP_EBR_INSUFFICIENT_LAT_MARGIN = 3,
    /**
     * Planned trajectory exceeds lateral acceleration limits
     */
    CASP_EBR_TRAJ_LAT_ACC_LIMIT_EXCEEDED = 4,
    /**
     * Adjacent lane is oncoming
     */
    CASP_EBR_ONCOMING_ADJACENT_LANE = 5,
    /**
     * Potential collision detected in adjacent lane
     */
    CASP_EBR_ADJ_LANE_POTENTIAL_COLLISION = 6,
    /**
     * Derivative polynomial evaluation on align lane failed
     */
    CASP_EBR_ALIGN_LANE_DERIV_EVAL_FAILED = 7,
    /**
     * Align lane evaluation failed in test mode
     */
    CASP_EBR_TEST_ALIGN_LANE_END_EVAL_FAILED = 8,
    /**
     * Target distance is too close to initiate evasion
     */
    CASP_EBR_COLL_TARGET_TOO_CLOSE = 9,
    /**
     * Advanced optimization horizon margin exceeded
     */
    CASP_EBR_OPT_HORIZON_MARGIN_EXCEEDED = 10,
    /**
     * Collision point evaluation on align lane failed
     */
    CASP_EBR_ALIGN_LANE_COLL_EVAL_FAILED = 11,
    /**
     * Road edge boundary is not usable
     */
    CASP_EBR_ROAD_EDGE_NOT_USABLE = 12,
    /**
     * Lateral displacement limit calculation failed
     */
    CASP_EBR_LAT_DISP_LIMIT_EVAL_FAILED = 13,
    /**
     * Operation mode is not supported
     */
    CASP_EBR_UNSUPPORTED_OPERATION_MODE = 14,
    /**
     * Free space from camera/vision is insufficient
     */
    CASP_EBR_INSUFFICIENT_FREE_SPACE = 15,
    /**
     * Align lane derivative evaluation failed during trajectory update
     */
    CASP_EBR_UPDATE_ALIGN_DERIV_EVAL_FAILED = 16,
    /**
     * Collision target lost for longer than allowed timeout
     */
    CASP_EBR_UPDATE_COLL_TARGET_LOST_TIMEOUT = 17,
    /**
     * Limit lane margin tolerance violated during trajectory update
     */
    CASP_EBR_UPDATE_LIMIT_LANE_MARGIN_VIOLATED = 18,
    /**
     * Distance to align lane evaluation failed during trajectory update
     */
    CASP_EBR_UPDATE_ALIGN_LANE_EVAL_FAILED = 19,
    /**
     * Extension path polynomial evaluation failed
     */
    CASP_EBR_UPDATE_EXT_LANE_EVAL_FAILED = 20,
    /**
     * Test mode alignment evaluation failed during trajectory update
     */
    CASP_EBR_UPDATE_TEST_ALIGN_EVAL_FAILED = 21,
    /**
     * Evasion trajectory has reached completion
     */
    CASP_EBR_UPDATE_MANEUVER_COMPLETED = 22,
    /**
     * Lateral acceleration exceeded limits during trajectory update
     */
    CASP_EBR_UPDATE_LAT_ACC_EXCEEDED = 23,
    /**
     * Jump or discontinuity detected in align lane
     */
    CASP_EBR_UPDATE_ALIGN_LANE_JUMP_DETECTED = 24,
    /**
     * Return control not supported in current mode
     */
    CASP_EBR_RETURN_CTRL_NOT_SUPPORTED = 25
};

/**
 */
enum CASP_planning_strategy_E
{
    /**
     */
    CASP_PS_NONE = 0,
    /**
     */
    CASP_PS_SET_SPEED = 1,
    /**
     */
    CASP_PS_VEH_PLAN = 2,
    /**
     */
    CASP_PS_SPEED_LIM = 3,
    /**
     */
    CASP_PS_CURVE = 4,
    /**
     */
    CASP_PS_PRE_BOOST = 5,
    /**
     */
    CASP_PS_STOPPING = 6,
    /**
     * Deceleration requested by a lateral function (e.g. ELK or MRM)
     */
    CASP_PS_LAT_DECEL_REQ = 7,
    /**
     * Controller should keep or smoothly reach the provided goal_speed
     */
    CASP_PS_SPEED_CONTROL = 8,
    /**
     * Planning strategy to approach an intersection event (T-junction, give way, stop)
     */
    CASP_PS_INTERSECTION = 9,
    /**
     * Planning strategy to approach a roundabout event
     */
    CASP_PS_ROUNDABOUT = 10,
    /**
     * Planning strategy to approach a highway exit event
     */
    CASP_PS_HIGHWAY_EXIT = 11,
    /**
     * Planning strategy to approach a toll booth
     */
    CASP_PS_TOLL_BOOTH = 12,
    /**
     * Deceleration requested by an external request to reach a certain goal speed
     */
    CASP_PS_EXT_DECEL_REQ = 13,
    /**
     * Planning strategy to achieve a defined speed in a certain distance (usually for route planning / NOP).
     */
    CASP_PS_SPEED_IN_DIST = 14,
    /**
     * Planning strategy for lane change (route planning / NOP).
     */
    CASP_PS_LANE_CHANGE = 15,
    /**
     * Provides the number of elements in this enum.
     * Not to be used as a value, only for array sizes / iterating.
     */
    CASP_PS_NUM_ELEMENTS = 16
};

/**
 */
enum CASP_acc_hway_dist_set_disp_E
{
    /**
     * ACC headway distance setting display - xlong
     */
    CASP_AHDSD_XLONG = 0,
    /**
     * ACC headway distance setting display - short
     */
    CASP_AHDSD_SHORT = 1,
    /**
     * ACC headway distance setting display - middle
     */
    CASP_AHDSD_MIDDLE = 2,
    /**
     * ACC headway distance setting display - long
     */
    CASP_AHDSD_LONG = 3
};

/**
 */
enum CASP_route_plan_case_E
{
    /**
     */
    CASP_RPC_OFF = 0,
    /**
     */
    CASP_RPC_ON = 1,
    /**
     * Lane change using interspaces
     */
    CASP_RPC_LC_INTERSPACE = 2,
    /**
     * Plan mode for speed limit at a certain distance
     */
    CASP_RPC_CTRL_LIMIT = 3,
    /**
     * Plan mode for speed request at a certain distance
     */
    CASP_RPC_CTRL_REQ = 4,
    /**
     */
    CASP_RPC_CTRL_LIM_HW_EXIT = 5
};

/**
 * The internal planning state of route planner (ROPL).
 */
enum CASP_ropl_state_E
{
    /**
     */
    CASP_ROPL_STATE_UNAVAILABLE = 0,
    /**
     */
    CASP_ROPL_STATE_AVAILABLE = 1,
    /**
     */
    CASP_ROPL_STATE_ALC_REQUEST = 2,
    /**
     */
    CASP_ROPL_STATE_ALC_IND_ACTIVE = 3,
    /**
     */
    CASP_ROPL_STATE_ALC_START = 4,
    /**
     */
    CASP_ROPL_STATE_ALC_CROSSOVER = 5,
    /**
     */
    CASP_ROPL_STATE_ALC_ABORT = 6
};

/**
 * Takeover request reason from route planning.
 * 
 * Classification types:
 * L3: driver has to take over
 * L2: planned route is not manageable, driver can overtake to avoid new planning
 * L1: high challenging situation maybe driver support later required
 */
enum CASP_ropl_takeover_reason_E
{
    /**
     */
    CASP_RTR_NONE = 0,
    /**
     * Case where lane change abort without return path.
     * Driver has to take over.
     */
    CASP_RTR_LANE_CHANGE_ABORT_L3 = 1,
    /**
     * Relevant route lane change was not possible, current lane ends immediately.
     * Driver has to take over.
     */
    CASP_RTR_REL_ROUTE_LC_ERR_L3 = 2,
    /**
     * Relevant route lane change was not possible, current lane is not ending
     */
    CASP_RTR_REL_ROUTE_LC_ERR_L2 = 3,
    /**
     * The upcoming lane change will be challenging and there is a risk of L1
     */
    CASP_RTR_REL_ROUTE_LC_ERR_L1 = 4,
    /**
     * Route planning segments are ending because mapping of next segments is unclear. Here is normally enough time for
     * overtaking ? warning should set 3sec(?) before this point
     */
    CASP_RTR_ROUTE_PLAN_ERR_L3 = 5,
    /**
     * Mismatch of map data and camera data
     */
    CASP_RTR_ROUTE_PLAN_ERR_L1 = 6,
    /**
     * The required lane changes in the next 2min(?) are challenging and there is a high risk that the system is not
     * able to handle it
     */
    CASP_RTR_ROUTE_FOLLOW_ERR_L1 = 7,
    /**
     */
    CASP_RTR_DRIVER_REQ_UNAVAILABLE_L0 = 8,
    /**
     */
    CASP_RTR_LEVEL2_FUNC_DEACT_L3 = 9
};

/**
 */
enum CASP_interspace_preference_E
{
    /**
     */
    CASP_IP_NONE = 0,
    /**
     */
    CASP_IP_AVOID_ACCEL = 1,
    /**
     */
    CASP_IP_PREF_DECEL = 2,
    /**
     */
    CASP_IP_PREF_ACCEL = 3,
    /**
     */
    CASP_IP_AVOID_DECEL = 4,
    /**
     */
    CASP_IP_FC_DRIVER_REQ = 5,
    /**
     */
    CASP_IP_DRIVER_REQ = 6
};

/**
 */
enum CASP_dshil_state_E
{
    /**
     */
    CASP_DSHS_NOT_ACTIVE = 0,
    /**
     */
    CASP_DSHS_AVAILABLE = 1,
    /**
     */
    CASP_DSHS_ACTIVE = 2,
};

/**
 * A fifth degree (quintic) polynomial representation required for lateral planning (generic polynomial factors +
 * additional lateral parameters)
 */
struct CASP_lat_plan_quintic_poly_S
{
    /**
     * Coefficients of the polynomial.
     */
    f32 coeffs[6];
    /**
     * The shift in x distance where the control references are computed
     */
    f32 x_shift;
    /**
     * The valid start distance of the polynomial
     */
    f32 x_start;
    /**
     * The valid end distance of the polynomial
     */
    f32 x_end;
};

/**
 */
struct CASP_spd_lim_ctrl_dist_info_S
{
    /**
     * The speed limit considered when calculating 'ctrl_dist_to_spd_limit_cm'.
     * Used to ensure information is correctly interpreted by Driver Model (given the information flow delay of one
     * cycle).
     * 
     * 0 can be used to indicate no information is available.
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 considered_spd_limit_cmps;
    /**
     * Provides the required control distance to reach the speed limit 'considered_spd_limit_cmps'.
     * This shall be used by driver model to decide when to provide this limit as 'set speed' to planning.
     * 
     * Range: [0U, 65535U]
     * Unit: cm
     */
    u16 ctrl_dist_to_spd_limit_cm;
};

/**
 * Feedback from Planning to Driver Model:
 * -required control distance for 'next speed limit' (pACC feature)
 */
struct CASP_planning_to_dmod_S
{
    /**
     * Control distance for upcoming speed limit information.
     * 
     * This feedback is required to determine when the speed limit confirmation request shall be shown to the driver.
     */
    struct CASP_spd_lim_ctrl_dist_info_S ctrl_dist_info_speed_limit;
    /**
     * Control distance for next speed limit.
     * 
     * This feedback is required to determine when this speed limit shall be assigned as set_speed to planning.
     */
    struct CASP_spd_lim_ctrl_dist_info_S ctrl_dist_next_speed_limit;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Set speed request by TRAC; If zero the set speed shall not be changed; if not zero the set speed shall be
     * changed to the given value
     * 
     * Note: used for highway exit set speed update at the end of the deceleration planned by TRAC
     */
    u16 set_speed_request_cmps;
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
 * lower/upper acceleration limits for various functions
 */
struct CASP_accel_lim_profile_S
{
    /**
     * lower acceleration limit
     * 
     * Unit: m/s^2
     */
    f32 min_accel_profile_mpss;
    /**
     * upper acceleration limit
     * 
     * Unit: m/s^2
     */
    f32 max_accel_profile_mpss;
    /**
     * lower acceleration limit in CC mode
     * 
     * Unit: m/s^2
     */
    f32 min_accel_profile_cc_mpss;
    /**
     * upper acceleration limit in CC mode
     * 
     * Unit: m/s^2
     */
    f32 max_accel_profile_cc_mpss;
    /**
     * lower acceleration limit in standstill
     * 
     * Unit: m/s^2
     */
    f32 min_accel_prof_standstil_mpss;
};

/**
 */
struct CASP_desired_distances_S
{
    /**
     * desired distance (on ego speed)
     * 
     * Range: [0, 25500]
     * Unit: cm
     */
    si16 desired_dist_cm;
    /**
     * desired distance calculated with "short" timegap
     * 
     * Range: [0, 25500]
     * Unit: cm
     */
    si16 desired_dist_short_cm;
    /**
     * desired distance on target speed
     * 
     * Range: [0, 25500]
     * Unit: cm
     */
    si16 desired_dist_on_target_speed_cm;
    /**
     * desired distance on target speed short
     * 
     * Range: [0, 25500]
     * Unit: cm
     */
    si16 desrd_dst_on_target_spd_short_cm;
    /**
     * unfiltered desired distance (on ego speed)
     * 
     * Range: [0, 25500]
     * Unit: cm
     */
    si16 desired_dist_on_ego_spd_raw_cm;
    /**
     * desired distance in standstill (previous name: minimal_distance)
     * 
     * Range: [0, 2000]
     * Unit: cm
     */
    si16 desired_dist_standstill_cm;
};

/**
 * interface between planning and motion control for longitudinal functions.
 */
struct CASP_long_planning_S
{
    /**
     * currently valid acceleration limits
     */
    struct CASP_accel_lim_profile_S accel_lim_profile;
    /**
     * Desired distances for primary target
     */
    struct CASP_desired_distances_S des_dist_primary_trgt;
    /**
     * Desired distances for left lane change target
     */
    struct CASP_desired_distances_S des_dist_left_lane_change_trgt;
    /**
     * Desired distances for right lane change target
     */
    struct CASP_desired_distances_S des_dist_right_lane_change_trgt;
    /**
     * Desired distances for undertake target
     */
    struct CASP_desired_distances_S des_dist_undertake_trgt;
    /**
     * Desired distances for the pedestrian target
     */
    struct CASP_desired_distances_S des_dist_pedestrian_trgt;
    /**
     * Desired distances for the construction area object target
     */
    struct CASP_desired_distances_S des_dist_construction_area_trgt;
    /**
     * desired acceleration from trapezoid planning
     * 
     * Unit: m/s^2
     */
    f32 acceleration_request_trpz_mps2;
    /**
     * Meter speed of the host vehicle is supposed to drive (set speed)
     * 
     * Unit: cm/s
     */
    f32 goal_speed_cmps;
    /**
     * Predicted curve speed based on the maximum allowed lateral acceleration.
     * 
     * Unit: cm/s
     */
    f32 predicted_curve_speed_cmps;
    /**
     * The target value of the trapezoid, internally called a_lim
     * 
     * Unit: m/s^2
     */
    f32 final_goal_accel_mps2;
    /**
     * Maximum lateral acceleration determined by look up tables in the planning module
     * 
     * Unit: m/s^2
     */
    f32 max_lat_accel_mps2;
    /**
     * Predicted roundabout speed based on the maximum allowed lateral acceleration for roundabout*
     * 
     * Unit: cm/s
     */
    f32 roundabout_goal_speed_cmps;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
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
     * the desired timegap based on the current selected timegap by the driver(SHORT, MIDDLE ...) at high speed
     * 
     * Range: [0, 255]
     * Unit: s
     * Scaling: 0.1
     */
    u8 des_timegap_high_speed_10th_s;
    /**
     * Index of the curve segment which is currently actively used for the planning. 255 if no curve segments are
     * actively used in curve planning. 
     * Note: the curve segment currently active shall match the computed predicted_curve_speed_cmps signal. This will
     * be needed by P1 to look up in the curve segment array and identify the most relevant curve segment which caused
     * the deceleration (i.e. to output the curve direction, left or right)
     */
    u8 predictive_curve_active_idx;
    /**
     * Inhibition of curve control based on yaw rate (without prediction) near the end of a predicted curve.
     * TRUE means this type of curve control shall not be performed.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T reaching_end_of_curve;
    /**
     * Information if undertake prevention is currently active.
     * To be used by LOCT to decide on the correct target to be used.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_undertake_prevention_active;
    /**
     * Flag to indicate that the primary target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_primary_target_considered;
    /**
     * Flag to indicate that the undertake target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_undertake_target_considered;
    /**
     * Flag to indicate that the left lane change target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_left_lc_target_considered;
    /**
     * Flag to indicate that the right lane change target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_right_lc_target_considered;
    /**
     * Flag to indicate whether the current acceleration request is based on an undertake target.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_accel_req_from_undertake;
    /**
     * Flag to indicate whether the current acceleration request is based on a lane change target.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_accel_req_from_lc_trgt;
    /**
     * Flag to indicate whether the current acceleration request is based on a pedestrian.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_accel_req_from_pedestrian;
    /**
     * flag to indicate that the pedestrian target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_pedestrian_target_considered;
    /**
     * Flag to indicate that the ACC will not be able to brake in time with the current requested deceleration value
     * and a collision may occur
     * 
     * Note: A stronger deceleration is not requested to maintain the comfort constraints of the ACC function.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_braking_not_sufficient;
    /**
     * flag to indicate that the construction area target is considered by TRAC.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_construction_area_target_considered;
    /**
     * Flag indicating if TRAC considers the host to be inside a roundabout.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T host_driving_in_roundabout;
    /**
     * Flag indicating if TRAC maintaining the speed in the roundabout according to the goal speed value for the
     * roundabout
     *
     * Range: [FALSE, TRUE]
     */
    bool_T is_maintaining_speed_roundabout;
    /**
     * Valid flag of the struct. Data can only be used if it is TRUE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
    /**
     * maneuver for which the planning outputs are calculated
     */
    enum CASP_planning_strategy_E planning_strategy;
    /**
     */
    enum CASP_acc_hway_dist_set_disp_E selected_timegap;
};

/**
 * Information if ESS will request steering
 */
struct CASP_ess_planning_status_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Planning output if ESS requests steering
     */
    enum CASP_ess_hmi_warning_E ess_steering_request;
    /**
     * Blocking reason of ESS planning
     */
    enum CASP_espl_blocking_reason_E blocking_reason;
    /**
     * \Description: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 255]
     * Unit: Count
     */
    u8 update_count;
    /**
     * \Description: Flag to indicate if the path shall be used (i.e. ESS evasive maneuver active).
     * \Required: Optional
     * \Mapping: P1 function/hmi state machine
     * \Comments: Could be used by P1 to display there is an active ESS maneuver ongoing or in P1 function state
     * machine (if exists) if it desired to create a sub-state from "Ready to Assist" state in P2 where ESS is actively
     * steering.
     * 
     * Range: [false, true]
     */
    bool_T ess_active;
    /**
     * \Description: To indicate whether the host vehicle's trajectory has converged with the planned trajectory
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [false, true]
     */
    bool_T maneuver_executed;
    /**
     * 
     * Range: [false, true]
     */
    bool_T return_maneuver_executed;
    /**
     * \Description: Flag to indicate whether the heading alignment maneuver is complete and the host vehicle heading is
     * aligned with the lane
     *
     * Range: [false, true]
     */
    bool_T heading_alignment_complete;
    /**
     * \Description: Valid has to be True. Data validity is currently not checked.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Output path of the planning.
 */
struct CASP_planned_path_S
{
    /**
     * Polynomial that holds the planned path (y(x))
     */
    struct MTLI_cubic_polynomial_f32_S polynomial;
    /**
     * The primary (arbitrated) reference polynomial sent my lateral planning to the ESAB module. This reference is the
     * arbitrated output between LCS, LKA and SLCA. It will be further arbitrated in ESAB depending on ESS status.
     */
    struct CASP_lat_plan_quintic_poly_S arbitrated_reference_poly;
    /**
     * Secondary trajectory that may be added as a possible trajectory after completion of a lane change maneuver.
     */
    struct CASP_lat_plan_quintic_poly_S secondary_reference_poly;
    /**
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Valid flag of the struct. Data can only be used if it is TRUE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_change_trajectory_S
{
    /**
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 * Output path of the planning.
 */
struct CASP_emergency_steering_profile_S
{
    /**
     * \Description: The path to be followed (if ess_active is TRUE).
     * \Required: Optional
     * \Mapping: Debug interface
     */
    struct CASP_planned_path_S ess_path;
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * \Description: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * \Description: Flag to indicate if the path shall be used (i.e. ESS evasive maneuver active).
     * \Required: Optional
     * \Mapping: P1 function/hmi state machine
     * \Comments: Could be used by P1 to display there is an active ESS maneuver ongoing or in P1 function state
     * machine (if exists) if it desired to create a sub-state from "Ready to Assist" state in P2 where ESS is actively
     * steering.
     * 
     * Range: [false, true]
     */
    bool_T ess_active;
    /**
     * \Description: Flag to deactivate controlling on position
     * 
     * Range: [false, true]
     */
    bool_T deactivate_pos_ctrl;
    /**
     * \Description: Valid flag of the struct. Data can only be used if it is TRUE.
     * \Required: Optional
     * \Mapping: Debug interface
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_lateral_planning_S
{
    /**
     * The primary (arbitrated) reference polynomial sent my lateral planning to the ESAB module. This reference is the
     * arbitrated output between LCS, LKA and SLCA. It will be further arbitrated in ESAB depending on ESS status.
     */
    struct CASP_lat_plan_quintic_poly_S arbitrated_reference_poly;
    /**
     * Secondary trajectory that may be added as a possible trajectory after completion of a lane change maneuver.
     */
    struct CASP_lat_plan_quintic_poly_S secondary_reference_poly;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [0, ]
     * Unit: cm
     */
    u16 lane_width_cm;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * The boolean that states whether the controller reference signals must be held constant in order to provide a
     * smooth controller behavior.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T hold_reference;
    /**
     * This is a FLAG to inform ESAB of a specific SLCA abort condition where the Host Vehicle should stay parallel to
     * the lane without moving towards the lane centre.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T deactivate_pos_ctrl;
    /**
     * This flag is to inform ESAB of any specific ESHIL abort condition.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T deactivate_eshil_ctrl;
    /**
     * A new path is set in this cycle.
     * Signals controller preparation that a discontinuity is inside the path planning
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_new_path_set;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
    /**
     */
    enum CASP_shil_cancellation_rate_E shil_cancellation_rate;
    /**
     */
    enum CASP_shil_activation_status_E shil_shift_in_lane_status;
    /**
     */
    enum CASP_shil_shift_reason_E shil_shift_reason;
};

/**
 * Feedback to function logic about the lane change planning status (e.g. ability to return in lane, after reaching the
 * point of no-return, return in lane maneuver is not allowed, completion of lane change)
 */
struct CASP_lane_change_plan_status_S
{
    /**
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * provides the distance of a potential pure lane change for the different lc_traj_plan_modes
     * 
     * Range: [0U, 500U]
     * Unit: m
     */
    u16 lc_distance_m[3];
    /**
     * 
     * Range: [0U, 65535U]
     * Unit: ms
     */
    u16 time_to_pt_no_return_ms;
    /**
     * Predicted time to reach and cross the target lane marking based on planned trajectory
     * 
     * Range: [0U, 65535U]
     * Unit: ms
     */
    u16 pred_time_to_cross_lane_ms;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * 
     * Range: [false, true]
     */
    bool_T is_pt_no_return_reached;
    /**
     * The validity of the lane change trajectory
     * 
     * Range: [false, true]
     */
    bool_T is_lane_chng_trajectory_valid;
    /**
     * Whether the lane change maneuver is complete.
     * 
     * Range: [false, true]
     */
    bool_T is_maneuver_complete;
    /**
     * Whether the planner has completed correcting the heading of the vehicle after a lane change maneuver.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_heading_correction_complete;
    /**
     * Valid flag of the struct. Data can only be used if it is TRUE.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_lka_traject_plan_status_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     */
    u8 update_count;
    /**
     * The validity of LKA trajectory
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_lka_trajectory_valid;
    /**
     * The status of the LKA manoeuvre
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_manoeuvre_complete;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

struct CASP_lcs_traject_plan_status_S
{
    /**
     * Represents the point in time when the associated information item was created.
     *
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Current operational state of Driver Shift In Lane (DSHIL).
     */
    enum CASP_dshil_state_E dshil_state;
    /**
     * Dynamically computed lateral shift distance
     *
     * Range: [-200, 200]
     * Unit: cm
     */
    si16 dshil_reference_distance_cm;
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
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 */
struct CASP_slca_hmi_output_S
{
    /**
     * The final point of the lane change planning trajectory in the vehicle coordinates
     */
    struct GL2D_point_f32_S lane_change_final_point;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     */
    u8 update_count;
    /**
     * This signal represents whether the lane change planning is feasible or not
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lane_change_final_point_valid;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_crossing_target_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_pos_with_covar_matrix_S pos;
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_vel_with_covar_matrix_S vel;
    /**
     * Information about the driving tube entry point.
     */
    struct CASP_dt_intersection_pt_info_S pt_of_dt_entry;
    /**
     * Information about the driving tube exit point.
     */
    struct CASP_dt_intersection_pt_info_S pt_of_dt_exit;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0,  2^32-1]
     */
    u32 timestamp_us;
    /**
     * length of the target
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 length_cm;
    /**
     * width of the target
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 width_cm;
    /**
     * denotes the age of an object in ms
     * 
     * Range: [0, 65535]
     */
    u16 age_ms;
    /**
     * The target velocity at the entry point of the relative velocity time interval projected onto the host driving
     * tube orientation at that point.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm/s
     */
    si16 projected_target_velocity_cmps;
    /**
     * existence probability of the target
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 existence_prob_pcnt;
    /**
     * ID of the object :- Range [0 - 254]. Invalid id -> 255
     * 
     * Range: [0, 255]
     */
    u8 track_id;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Flag indicates whether the crossing target has potential collision with the host vehicle or not.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T has_collision;
    /**
     */
    bool_T valid;
    /**
     * The object classification/type (e.g. car, truck, ...)
     */
    enum CASP_classification_E classification;
    /**
     * Side from which the crossing target is crossing (Left or Right)
     */
    enum CASP_side_E crossing_target_side;
};

/**
 */
struct CASP_lc_planned_min_times_S
{
    /**
     * Time gap (distance in time) to the front target during the planned lane change maneuver at the evaluation point.
     * This time considers only the distance and ego speed, no relative speed (only static distance to the target).
     * 
     * Range: [0U, 255U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 planned_timegap_front_10th_s;
    /**
     * Time gap (distance in time) to the rear target during the planned lane change maneuver at the evaluation point.
     * This time considers only the distance and ego speed, no relative speed (only static distance to the target).
     * 
     * Range: [0U, 255U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 planned_timegap_rear_10th_s;
    /**
     * Time to collision to the front target during the planned lane change maneuver at the evaluation point.
     * This time considers the current target distance and relative speed.
     * 
     * Range: [0U, 255U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 planned_ttc_front_10th_s;
    /**
     * Time to collision to the rear target during the planned lane change maneuver at the evaluation point.
     * This time considers the current target distance and relative speed.
     * 
     * Range: [0U, 255U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 planned_ttc_rear_10th_s;
    /**
     * Time to reach the evaluation point of the lane change
     * 
     * Range: [0U, 255U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 time_to_lc_eval_point_10th_s;
};

/**
 */
struct CASP_long_plan_status_S
{
    /**
     * Minimum planned time distances to front/rear target during the lane change.
     */
    struct CASP_lc_planned_min_times_S lc_planned_min_times;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Predicted driving distance during the planned lane change maneuver until the evaluation point is reached, if
     * U16_MAX, no interspace chosen
     * 
     * Unit: m
     */
    u16 lc_pred_end_distance_m;
    /**
     * time until the position to trigger a lane change will be reached
     * 
     * Range: [0, 250]
     * Unit: s
     * Scaling: 0.1
     */
    u8 time_lc_pos_starts_10th_s;
    /**
     * time until no lane change can be triggered anymore because the position will be out of the valid range
     * 
     * Range: [0, 250]
     * Unit: s
     * Scaling: 0.1
     */
    u8 time_lc_pos_ends_10th_s;
    /**
     * predicted time when TRAC will decelarate to the current front object
     * 
     * Range: [0, 250]
     * Unit: s
     * Scaling: 0.1
     */
    u8 t_until_decel_on_primary_10th_s;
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
struct CASP_lc_time_thresholds_S
{
    /**
     * Minimal time gap (distance in time) to the front target for which a lane change is allowed to be triggered.
     * This time considers only the distance and ego speed, no relative speed (only static distance to the target).
     * 
     * Range: [0U, 50U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 min_timegap_thr_front_10th_s;
    /**
     * Minimal time gap (distance in time) to the rear target for which a lane change is allowed to be triggered.
     * This time considers only the distance and ego speed, no relative speed (only static distance to the target).
     * 
     * Range: [0U, 50U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 min_timegap_thr_rear_10th_s;
    /**
     * Minimal time to collision to the front target for which a lane change is allowed to be triggered.
     * This time considers the current target distance and relative speed.
     * 
     * Range: [0U, 100U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 min_ttc_thr_front_10th_s;
    /**
     * Minimal time to collision to the rear target for which a lane change is allowed to be triggered.
     * This time considers the current target distance and relative speed.
     * 
     * Range: [0U, 100U]
     * Unit: s
     * Scaling: 0.1
     */
    u8 min_ttc_thr_rear_10th_s;
    /**
     * Percentage by which the minimal time gap and time to collision values are multiplied in the current situation
     * (e.g. 130 means used_ttc = min_ttc * 1.3)
     * 
     * Range: [0U, 200U]
     * Unit: %
     */
    u8 used_timegap_ttc_thr_fac_pcnt;
};

/**
 * Main output of Route Planning (ROPL).
 */
struct CASP_route_plan_S
{
    /**
     * Time thresholds to be considered during the lane change.
     */
    struct CASP_lc_time_thresholds_S lc_time_thresholds;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * start distance when the  the lane change can earliest start
     * 
     * Range: [0U, 5000U]
     * Unit: 0
     * Scaling: 1
     */
    u16 lc_start_distance_m;
    /**
     * maximum distance till the lane change has to be done
     * 
     * Range: [0U, 5000U]
     * Unit: 0
     * Scaling: 1
     */
    u16 lc_end_distance_m;
    /**
     * distance till when the desired speed should achieved, 0 means deactivation of distance - deceleration should
     * start directly
     * 
     * Range: [0U, 1000U]
     * Unit: 0
     * Scaling: 1
     */
    u16 dist_to_desired_speed_m;
    /**
     * Final velocity desired by the lateral function.
     * 
     * Range: [0U, 25000U]
     * Unit: km/h
     * Scaling: 0.01
     */
    u16 desired_speed_100th_kph;
    /**
     * ACC set time gap
     * 
     * Range: [0U, 500U]
     * Unit: s
     * Scaling: 0.01
     */
    u16 acc_set_timegap_100th_s;
    /**
     * plan case for navigation on pilot (NOP) maneuver, if ALFU control mode not NAVI_PLAN here always the case OFF
     * should selected
     */
    enum CASP_route_plan_case_E route_plan_case;
    /**
     * define the required direction of the next lane change
     */
    enum CASP_lane_change_direction_E lc_direction;
    /**
     * indicates the speed/acceleration/duration/distance of lane change trajectory
     */
    enum CASP_lat_lc_traj_plan_mode_E lat_lc_traj_plan_mode;
    /**
     * Request to activate the indicator in the specified direction.
     */
    enum CASP_lane_change_req_E indicator_direction_req;
    /**
     * trigger lane change with control mode switch LCS to ALCA
     */
    enum CASP_lat_control_mode_E lat_control_mode;
    /**
     * The internal planning state of route planner
     */
    enum CASP_interspace_preference_E interspace_preference;
    /**
     * The internal planning state of route planner
     */
    enum CASP_ropl_state_E ropl_state;
    /**
     * Provides the minimum time the indicator has to be on before the lane change can be started. In case the TRAC
     * provided "time_lc_pos_starts_10th_s" is smaller as this min time TRAC has consider this for the planning
     * 
     * Range: [0, 255]
     */
    u8 lc_min_indicator_time_10th_s[3];
    /**
     * define the start speed of the individual lane change (traj_mode=CASP_LCTPM_INDIV)
     * 
     * Range: [0U, 180U]
     * Unit: km/h
     */
    u8 lat_indiv_lc_start_vel_kph;
    /**
     * define the final speed of the individual lane change (traj_mode=CASP_LCTPM_INDIV)
     * 
     * Range: [0U, 180U]
     * Unit: km/h
     */
    u8 lat_indiv_lc_end_vel_kph;
    /**
     * define sharpness of the individual lane change (traj_mode=CASP_LCTPM_INDIV), 100 means same lat acc. as SHARP
     * mode, 0 means lat acc. DEFAULT mode
     * 
     * Range: [0U, 120U]
     */
    u8 lat_indiv_lc_sharp_fac_100th;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Inform TRAC that lane change is planned and speed reducing can be started later (similar preboost modus)
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_auto_lc_upcoming;
    /**
     * whether to block return path planning
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lat_block_lc_return_path;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 * Status information from route planning.
 * Intended as feedback from planning to function logic.
 */
struct CASP_route_plan_status_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Feedback signal to give ROPL the possibility to give handling back to ALFU, with different reason.
     */
    enum CASP_ropl_takeover_reason_E takeover_request;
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

#endif /* I_CASP_PLN_H */
