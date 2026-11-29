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
 * \file casp_rat.h
 * \ingroup CASP
 * \brief Rating Subsystem Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_rat.h
 * Architect: Dominik Lenk
 * Owner:     Jonathan Rogg
 * User:      dlenk
 * Date:      2026-01-29 12:12:59
 *
 */

#ifndef I_CASP_RAT_H
#define I_CASP_RAT_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_gen.h"
#include "casp_lne.h"
#include "casp_me4.h"
#include "casp_obj.h"


#include "mtlifloat_types.h"
#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * Target criticality is assigned to a target based on its relative location in Host RoI regions.
 * 0 means the target located in Risk Area.
 * 1 target in Selection area
 * 2 target in Tracking area
 */
enum CASP_colt_target_regions_E
{
    /**
     * Target with ciritcality level 0.
     */
    CASP_CTR_RISK_AREA = 0,
    /**
     */
    CASP_CTR_SELECTION_AREA = 1,
    /**
     */
    CASP_CTR_TRACKING_AREA = 2,
    /**
     */
    CASP_CTR_LIMIT = 3
};

/**
 * Enum for defining the reason for Shifting in Lane
 */
enum CASP_lcs_lane_info_E
{
    /**
     * left and right lane absent
     */
    CASP_LLI_LEFT_RIGHT_ABSENT = 0,
    /**
     * left lane detected
     */
    CASP_LLI_LEFT_DETECTED = 1,
    /**
     * right lane detected
     */
    CASP_LLI_RIGHT_DETECTED = 2,
    /**
     * left and right lane detected
     */
    CASP_LLI_LEFT_RIGHT_DETECTED = 3,
    /**
     * left and right lane virtual
     */
    CASP_LLI_LEFT_RIGHT_VIRTUAL = 4
};

/**
 * Enum for defining the reason for Shifting in Lane
 */
enum CASP_shil_shift_reason_E
{
    /**
     */
    CASP_SSR_NONE = 0,
    /**
     */
    CASP_SSR_WALL = 1,
    /**
     */
    CASP_SSR_VEHICLE = 2,
    /**
     */
    CASP_SSR_OBSTACLES = 3,
    /**
     */
    CASP_SSR_DRIVER = 4,
    /**
     */
    CASP_SSR_WIDE_ROAD = 5,
    /**
     */
    CASP_SSR_CURVE = 6
};

/**
 */
enum CASP_shil_activation_status_E
{
    /**
     */
    CASP_SAS_DEACTIVATE_SHIFT = 0,
    /**
     */
    CASP_SAS_KEEP_SHIFT_STATUS = 1,
    /**
     */
    CASP_SAS_SHIFT_TO_RIGHT = 2,
    /**
     */
    CASP_SAS_SHIFT_TO_LEFT = 3
};

/**
 */
enum CASP_lcs_lane_recogn_stat_E
{
    /**
     */
    CASP_LLRS_UNRECOGNIZED = 0,
    /**
     */
    CASP_LLRS_RECOGNIZED = 1,
    /**
     */
    CASP_LLRS_CTRLLABLE_GENERIC = 2,
    /**
     */
    CASP_LLRS_CTRLLABLE_EXTENDED = 3,
    /**
     */
    CASP_LLRS_CTRLLABLE_ESTIMATED = 4,
    /**
     */
    CASP_LLRS_CTRLLABLE_ESTIM_LIM = 5,
    /**
     */
    CASP_LLRS_CTRLLABLE_VEH_FOLLOW = 6
};

/**
 */
enum CASP_lcs_activation_status_E
{
    /**
     */
    CASP_LAS_NOT_ACTIVATABLE = 0,
    /**
     */
    CASP_LAS_ACTIVATABLE_STOP_N_GO = 1,
    /**
     */
    CASP_LAS_ACTIVATABLE = 2
};

/**
 */
enum CASP_lane_change_direction_E
{
    /**
     * No lane change is performed or it is unknown whether a lane change is performed.
     */
    CASP_LCD_NO_CHANGE = 0,
    /**
     * Lane change is performed to the left.
     */
    CASP_LCD_LEFT = 1,
    /**
     * Lane change is performed to the right.
     */
    CASP_LCD_RIGHT = 2
};

/**
 * Possible lane change status of ego vehicle (staying in lane or changing to left/right).
 */
enum CASP_ego_lane_status_E
{
    /**
     * The behavior can not be predicted.
     */
    CASP_ELS_UNKNOWN = 0,
    /**
     * The object will stay in the current lane.
     */
    CASP_ELS_STATIC = 1,
    /**
     * The object is changing to left lane.
     */
    CASP_ELS_CHANGING_TO_LEFT = 2,
    /**
     * The object is changing to right lane.
     */
    CASP_ELS_CHANGING_TO_RIGHT = 3,
    /**
     * The object indicated change to left lane.
     */
    CASP_ELS_INTENDED_TO_LEFT = 4,
    /**
     * The object indicated change to right lane.
     */
    CASP_ELS_INTENDED_TO_RIGHT = 5
};

/**
 */
enum CASP_lane_change_usability_E
{
    /**
     * The adjacent lane is not usable for a lane change
     */
    CASP_LCAS_NOT_USABLE = 0,
    /**
     * The adjacent lane maybe used to continue a lane change maneuver if already started
     */
    CASP_LCAS_CAN_REMAIN_ACTIVE = 1,
    /**
     * The adjacent lane maybe used to keep lane change maneuver before lane crossing
     */
    CASP_LCAS_BEFORE_LANE_CROSS = 2,
    /**
     * The adjacent lane can be used to activate lane change maneuver
     */
    CASP_LCAS_ACTIVATABLE = 3
};

/**
 */
enum CASP_lateral_deprt_status_E
{
    /**
     */
    CASP_LDS_UNKNOWN = 0,
    /**
     */
    CASP_LDS_CENTER_LANE = 1,
    /**
     */
    CASP_LDS_LANE_EDGE = 2,
    /**
     */
    CASP_LDS_OUTSIDE_LANE = 3
};

/**
 */
enum CASP_line_crossing_direction_E
{
    /**
     */
    CASP_LCD_NO_CROSSING = 0,
    /**
     */
    CASP_LCD_CROSSING_LEFT = 1,
    /**
     */
    CASP_LCD_CROSSING_RIGHT = 2
};

/**
 */
enum CASP_clearance_side_E
{
    /**
     */
    CASP_CLR_INVALID = 0,
    /**
     */
    CASP_CLR_LEFT = 1,
    /**
     */
    CASP_CLR_RIGHT = 2,
    /**
     */
    CASP_CLR_CENTER = 3
};

/**
 * Indicate pre_deceleration strategy for navigation on pilot (NOP) feature
 */
enum CASP_pre_decel_strat_E
{
    /**
     * No pre-deceleration needed.
     */
    CASP_PDS_NONE = 0,
    /**
     * Need to execute pre-deceleration when ego is outside the relevant lane.
     */
    CASP_PDS_OUTSIDE_RELEVANT = 1,
    /**
     * Need to execute pre-deceleration when ego is inside the relevant lane. Goal speed should use ramp speed
     * limitation.
     */
    CASP_PDS_INSIDE_RELEVANT = 2,
    /**
     * Need to execute pre-deceleration when ego is inside the ramp.
     * To be clarified: If the distance to the end of the ramp is too short, ego needs to brake to standstill to avoid
     * hitting the road boundary.
     */
    CASP_PDS_INSIDE_RAMP = 3,
    /**
     * Need to execute deceleration or acceleration  when ego want to slot the empty zone between two object
     */
    CASP_PDS_SLOT = 4
};

/**
 * Indicate lane change proposal origin
 */
enum CASP_lane_change_origin_E
{
    /**
     * No proposal or unknown
     */
    CASP_LCO_UKNOWN = 0,
    /**
     * Lane change proposal from the driver
     */
    CASP_LCO_DRIVER = 1,
    /**
     * Lane change proposal from the navigation system
     */
    CASP_LCO_NAVIGATION = 2,
    /**
     * Lane change proposal from overtaking
     */
    CASP_LCO_OVERTAKING = 3
};

/**
 */
enum CASP_lane_change_type_E
{
    /**
     */
    CASP_LCTYPE_NONE = 0,
    /**
     */
    CASP_LCTYPE_OVERTAKE = 1,
    /**
     */
    CASP_LCTYPE_EXIT = 2,
    /**
     */
    CASP_LCTYPE_SPLIT = 3,
    /**
     */
    CASP_LCTYPE_INTERSPACE = 4
};

/**
 */
struct CASP_shil_status_S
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
    enum CASP_shil_cancellation_rate_E shil_cancellation_rate;
    /**
     * provides the information if shift in lane on the left or right side is needed.
     */
    enum CASP_shil_activation_status_E shil_shift_in_lane_status;
    /**
     */
    enum CASP_shil_shift_reason_E shil_shift_reason;
};

/**
 * Information about one oncoming vehicle.
 */
struct CASP_oncoming_vehicle_info_S
{
    /**
     * oncoming vehicle absolute speed
     * 
     * Range: [-10, 2000]
     * Unit: Centimeters per Second
     */
    si16 oncoming_vehicle_abs_speed_cmps;
    /**
     * y position for oncoming vehicle
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 y_pos_for_oncoming_vehicle_cm;
    /**
     * oncoming vehicle ttc
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 oncoming_vehicle_ttc_ms;
    /**
     * Object ID from Dynamic Object (Enrichment) List of oncoming vehicle.
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     */
    u8 id_oncoming_veh;
    /**
     * Classification of detected vehicle
     * Note: Only enum values related to vehicles will be set here
     */
    enum CASP_classification_E vehicle_classification;
    /**
     * oncoming vehicle in adjacent lane exists
     * only in case of TRUE, the information in this struct belongs to an actual vehicle
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T oncoming_veh_in_adjacent_lane;
    /**
     * oncoming vehicle will collide
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T oncoming_vehicle_will_colide;
};

/**
 * Information about oncoming vehicles in adjacent lanes (left and right).
 */
struct CASP_oncoming_vehicles_info_S
{
    /**
     * Potential oncoming vehicle on the left lane.
     * Sub element 'oncoming_veh_in_adjacent_lane' indicates whether such a vehicle exists.
     */
    struct CASP_oncoming_vehicle_info_S oncoming_left_lane;
    /**
     * Potential oncoming vehicle on the left lane.
     * Sub element 'oncoming_veh_in_adjacent_lane' indicates whether such a vehicle exists.
     */
    struct CASP_oncoming_vehicle_info_S oncoming_right_lane;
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
 */
struct CASP_encroachment_info_S
{
    /**
     */
    si16 host_overlap_perc;
    /**
     */
    si16 host_lane_clearance_cm;
    /**
     */
    enum CASP_clearance_side_E clearance_classification;
};

/**
 * Information about vulnerable road users (VRUs) that are in a collision path.
 */
struct CASP_vru_collision_info_S
{
    /**
     * absolute velocity of the pedestrian
     * 
     * Range: [-10, 2000]
     * Unit: Centimeters per Second
     */
    si16 abs_vel_cmps;
    /**
     * y position in lane of the pedestrian
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 y_pos_in_lane_cm;
    /**
     * ttc pedestrian in ego lane
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 ttc_in_lane_ms;
    /**
     * Object ID from Dynamic Object (Enrichment) List of Pedestrian in ego lane.
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     */
    u8 id_in_lane;
    /**
     * Classification of this VRU (pedestrian or bicycle)
     */
    enum CASP_classification_E object_classification;
    /**
     */
    enum CASP_motion_type_E speed_status;
    /**
     * pedestrian in ego lane
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_in_lane;
};

/**
 * Information about possible static objects with small overlap in Host lane. These kind of objects are called
 * encroaching objects.
 */
struct CASP_eshil_target_info_S
{
    /**
     * Represents encroachment info for ESHIL Target like Host Overlap, Ego Lane Clearance
     */
    struct CASP_encroachment_info_S encroachment_info;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: ms
     */
    u32 timestamp_us;
    /**
     * vehicle absolute speed with a resolution of 0.1m/s (10cm/s)
     * 
     * Range: [-100, 600]
     * Unit: mps
     */
    si16 vehicle_abs_speed_10th_mps;
    /**
     * y position with a resolution of 0.01m (1cm)
     * 
     * Range: [-10000, 10000]
     * Unit: Meters
     */
    si16 y_pos_100th_m;
    /**
     * vehicle ttc with a resolution of 0.01s (10ms)
     * 
     * Range: [0, 65535]
     * Unit: Seconds
     */
    u16 vehicle_ttc_100th_s;
    /**
     * Object ID from Dynamic Object (Enrichment) List of the vehicle.
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0, 255]
     */
    u8 id_veh;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True if ESHIL target found, false otherwise.
     */
    bool_T valid;
    /**
     * classification of detected vehicle
     * Note: Only enum values related to vehicles will be set here
     */
    enum CASP_classification_E vehicle_classification;
};

/**
 * Information about possible collisions with vulnerable road users (VRUs) in ego and adjacent lanes.
 */
struct CASP_vru_lane_info_S
{
    /**
     * Information about possible collisions with a pedestrian in ego lane.
     */
    struct CASP_vru_collision_info_S ego_lane;
    /**
     * Information about possible collisions with a pedestrian in left adjacent lane.
     */
    struct CASP_vru_collision_info_S adj_lane_left;
    /**
     * Information about possible collisions with a pedestrian in right adjacent lane.
     */
    struct CASP_vru_collision_info_S adj_lane_right;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: ms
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
     */
    bool_T valid;
};

/**
 */
struct CASP_ca_selected_target_S
{
    /**
     * Extended information for this object.
     * Note: Elements 'object_id' and 'lane_assignment' are now only available inside this element.
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_ca_obj_enrichment_S extended_info;
    /**
     * Distance ot the target to the front bumper
     * 
     * Range: [-(2^31), (2^31)-1]
     * Unit: cm
     */
    si32 distance_to_bumper_cm;
    /**
     * denotes the age of an object in ms
     * 
     * Range: [0, 65535]
     */
    u16 object_age_ms;
    /**
     * Target has been lost.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_lost;
    /**
     * Target has been lost flag, using logic without considering target age computation.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_lost_wo_target_age;
    /**
     * Whether this target is selected (for ACC).
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_selected;
};

/**
 */
struct CASP_gen_selected_target_S
{
    /**
     * Extended information for this object.
     * Note: Elements 'object_id' and 'lane_assignment' are now only available inside this element.
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_dyn_obj_enrichment_S extended_info;
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_accel_with_covar_matrix_S accel;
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
     * Distance ot the target to the front bumper
     * 
     * Range: [-(2^31), (2^31)-1]
     * Unit: cm
     */
    si32 distance_to_bumper_cm;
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
    u16 object_age_ms;
    /**
     * Target has been lost.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_lost;
    /**
     * Target has been lost flag, using logic without considering target age computation.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_lost_wo_target_age;
    /**
     * target is braking flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T target_is_braking;
    /**
     * Whether this target is selected (for ACC).
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_selected;
    /**
     * Information whether the target is predicted to be cutting out of the ego lane.
     * Can be used by the controller to provide different reaction.
     */
    bool_T intended_cutout;
    /**
     * Whether this target is cutting in.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_cutin;
    /**
     * Whether this is a possible target on the faster lane.
     */
    bool_T is_faster_lane_target;
    /**
     */
    enum CASP_motion_type_E motion_type;
    /**
     * The object classification/type (e.g. car, truck, ...)
     */
    enum CASP_classification_E classification;
    /**
     * Target blinker information
     */
    enum CASP_blinker_info_E blinker_direction;
    /**
     * The host and target is undergoing on a simultaneous lane change.
     */
    enum CASP_lane_change_direction_E simult_lane_change;
};

/**
 */
struct CASP_long_targets_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_gen_selected_target_S primary_target;
    /**
     * Possible reference target on the left lane.
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_gen_selected_target_S left_lane_change_target;
    /**
     * Possible reference target on the right lane.
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_gen_selected_target_S right_lane_change_target;
    /**
     * Possible reference target used for undertake prevention.
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_gen_selected_target_S undertake_target;
    /**
     * target containing information about the closest pedestrian to the vehicle
     */
    struct CASP_gen_selected_target_S pedestrian_target;
    /**
     * Construction Area target information
     */
    struct CASP_ca_selected_target_S construction_area_target;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Current applicable lock on distance (distance where we can start selecting ACC targets) provided by target
     * selection.
     * 
     * Range: [0U, U16_MAX]
     * Unit: Centimeters
     */
    u16 lock_on_dist_cm;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Indicates whether an object was detected in the ego lane.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T obj_detected_in_ego_lane;
    /**
     * Indicates whether a slower object is ahead which might become relevant as a target, but has not been selected
     * yet (e.g. out of lock on range or behind an existing target).
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T unselected_slower_obj_ahead;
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
struct CASP_ego_lane_change_S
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
     * Ego lane change information based on turn signal.
     */
    enum CASP_ego_lane_status_E status;
    /**
     * Indicates lane change direction independent of the turn signal.
     */
    enum CASP_lane_change_direction_E lane_change_direction;
};

/**
 * ACC lookahead data (e.g. curve ahead).
 */
struct CASP_acc_lookahead_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: m
     */
    si16 curve_radius_ahead_m;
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
 * object with potential collision course to host vehicle
 */
struct CASP_collision_target_S
{
    /**
     * defines the position and areal extent of an object
     */
    struct CASP_box_S box;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * The time remaining for the ego vehicle to have a collision with the target if the vehicle maintained the same
     * velocity and acceleration values.
     * 
     * Range: [0, (2^16)-1]
     */
    u16 time_to_collision_ms;
    /**
     * object age in ms
     * 
     * Range: [0, 65535]
     */
    u16 object_age_ms;
    /**
     * The distance from the ego vehicle to the collision point with the target.
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: cm
     */
    si16 distance_to_collision_cm;
    /**
     * overlap of the target with the ego lane, left side of target at the expected point of collision
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: cm
     */
    si16 overlap_left_cm;
    /**
     * overlap of the target with the ego lane, right side of target at the expected point of collision
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: cm
     */
    si16 overlap_right_cm;
    /**
     * Acceleration of the object
     * 
     * Range: [-(2^15), (2^15)-1]
     */
    si16 acceleration_cmps2;
    /**
     * Longitudinal speed of the object
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     */
    si16 long_speed_cmps;
    /**
     * Lateral speed of the object
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     */
    si16 lat_speed_cmps;
    /**
     * Absolute speed of the object (lateral and longitudinal movement combined)
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     * Scaling: 1
     */
    si16 abs_speed_cmps;
    /**
     * ID of the object.
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     */
    u8 track_id;
    /**
     * Object classification probability
     * 
     * Range: [0, 100]
     */
    u8 classification_prob_pcnt;
    /**
     * Impact location of the target object with respect to the ego vehicle as defined by NCAP2026.
     * Can take negative values.
     * 
     * Range: [-125, 125]
     */
    si8 impact_location_pcnt;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     */
    bool_T valid;
    /**
     * Is object surpressed
     * 
     * Range: [false, true]
     */
    bool_T is_surpressed;
    /**
     * Has object stopped
     * 
     * Range: [false, true]
     */
    bool_T is_stopped;
    /**
     * Flag to indicate if the collision target is lost or not in the field of view any more
     * 
     * Range: [false, true]
     */
    bool_T is_collision_target_lost;
    /**
     * Has object been associated with FC observation
     * 
     * Range: [false, true]
     */
    bool_T is_seen_by_front_camera;
    /**
     * Is objects countertraffic (oncoming) or overtaking: TRUE means the object can be oncoming or overtaking based on
     * the following conditions (all mus be fullfilled): 
     * - not stopped
     * - having and orientation of 0deg or 180deg +/- 15deg
     * - closest edge (rear/front) is closer than 15m
     * - closest side edge (left/right) closer than 4.5m
     * 
     * Range: [false, true]
     */
    bool_T is_countertraffic_or_overtakin;
    /**
     * Classification of the braking target, classification of the original OBJC object OBSTACLE and VEHICLE have to be
     * mapped to UNKOWN and CAR, respectively.
     */
    enum CASP_classification_E classification;
};

/**
 * List of objects with potential collision course to host vehicle
 */
struct CASP_braking_target_list_S
{
    /**
     * list of relevant objects with potential collision
     * 
     * Unit: Milliradiants
     */
    struct CASP_collision_target_S targets[CASP_NUM_MAX_BRAKING_TARGETS];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Number of valid elements
     * 
     * Range: [0, 65535]
     */
    u16 element_count;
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
 */
struct CASP_vehicle_following_info_S
{
    /**
     */
    struct MTLI_cubic_polynomial_f32_S path_polynomial;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * number of concurrent objects
     * 
     * Range: [0, 255]
     */
    u8 concurrent_objects_count;
    /**
     * confidence in percentage
     * 
     * Range: [0, 100]
     */
    u8 conf_pcnt;
    /**
     * detection end
     * 
     * Range: [0, 255]
     */
    u8 detect_end_m;
    /**
     * detection start
     * 
     * Range: [-128, 127]
     */
    si8 detect_start_m;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Valid flag for the path polynomial
     * 
     * Range: [false, true]
     */
    bool_T path_polynomial_valid;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 */
struct CASP_elmo_ref_polynomials_S
{
    /**
     */
    struct MTLI_cubic_polynomial_f32_S lcs_reference_polynomial;
    /**
     */
    struct MTLI_cubic_polynomial_f32_S elk_reference_polynomial;
    /**
     * Left adjacent reference polynomial for SLCA planning
     */
    struct MTLI_cubic_polynomial_f32_S left_adj_reference_polynomial;
    /**
     * Right adjacent reference polynomial for SLCA planning
     */
    struct MTLI_cubic_polynomial_f32_S right_adj_reference_polynomial;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Defines the length up to which the Host Lane's LCS reference polynomial is usable. 
     * The usable length depends on the detection and detection lengths of the lane markers which are provided by the
     * Sensor (Front Camera)
     * 
     * Range: [0, 255]
     */
    u8 lcs_reference_validity_range_m;
    /**
     * Defines the length up to which the Host Lane's ELK/LKA reference polynomial is usable. 
     * The usable length depends on the detection and detection lengths of the lane markers and road edges which are
     * provided by the Sensor (Front Camera)
     * 
     * Range: [0, 255]
     */
    u8 elk_reference_validity_range_m;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Indicates whether the lcs_reference_polynomial is valid.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T lcs_reference_valid;
    /**
     * Indicates whether the elk_reference_polynomial is valid.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T elk_reference_valid;
    /**
     * Indicates whether the left_adj_reference_polynomial is valid.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T left_adj_reference_valid;
    /**
     * Indicates whether the right_adj_reference_polynomial is valid.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T right_adj_reference_valid;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_common_lateral_act_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     */
    si16 curve_radius_m;
    /**
     * The filtered lane width from the virtual lane module. Since this is a filtered value, the lane width need not
     * necessarily depict the correct lateral distance between the Host Lane's left and right delineations
     * 
     * Range: [0, 32767]
     */
    u16 stable_lane_width_cm;
    /**
     * The actual lane width measured between the left and right delineations of the Host Lane
     * 
     * Range: [0, 32767]
     */
    u16 actual_lane_width_cm;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     */
    enum CASP_lateral_deprt_status_E lane_departure_status;
    /**
     */
    enum CASP_lcs_lane_info_E lcs_lane_info;
    /**
     */
    enum CASP_line_crossing_direction_E ego_line_crossing_status;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_lcs_activation_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     */
    enum CASP_lcs_activation_status_E activation_status;
    /**
     */
    enum CASP_lcs_lane_recogn_stat_E lane_recognition_status;
    /**
     * Heading angle of the host with respect to the LCS reference polynomial evaluated at the host front bumper.
     *
     * Range: [-31420, 31410]
     * Unit: mrad
     * Scaling: 0.1
     */
    si16 heading_angle_10th_mrad;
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
struct CASP_elk_activation_data_S
{
    /**
     * Curvature of the left line which is relevant for ELK functionality
     * 
     * Range: [-0.5, 0.5]
     * Unit: 1/m
     */
    f32 left_line_curvature;
    /**
     * Curvature of the right line which is relevant for ELK functionality
     * 
     * Range: [-0.5, 0.5]
     * Unit: 1/m
     */
    f32 right_line_curvature;
    /**
     * curvature change of left line at host front bumper pos
     * 
     * Range: [-0.009, 0.009]
     * Unit: 1/m^2
     */
    f32 left_line_curvature_rate;
    /**
     * curvature change of right line at host front bumper pos
     * 
     * Range: [-0.009, 0.009]
     * Unit: 1/m^2
     */
    f32 right_line_curvature_rate;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: ms
     */
    u32 timestamp_us;
    /**
     * yaw angle of left line at host front bumper pos
     *
     * Range: [-2^15, (2^15)-1]
     * Unit: mrad
     * Scaling: 0.1
     */
    si16 left_line_yaw_angle_10th_mrad;
    /**
     * yaw angle of right line at host front bumper pos
     *
     * Range: [-2^15, (2^15)-1]
     * Unit: mrad
     * Scaling: 0.1
     */
    si16 right_line_yaw_angle_10th_mrad;
    /**
     * The distance from the host vehicle front bumper to the left line
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: cm
     */
    si16 dist_to_left_line_bumper_cm;
    /**
     * The distance from the host vehicle front bumper to the right line
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: cm
     */
    si16 dist_to_right_line_bumper_cm;
    /**
     * Lateral speed of the host vehicle with respect to the left boundary
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     */
    si16 lat_speed_to_left_bound_cmps;
    /**
     * Lateral speed of the host vehicle with respect to the right boundary
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     */
    si16 lat_speed_to_right_bound_cmps;
    /**
     * Time to the crossing of the road edge on the left side
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 time_to_bound_crossing_left_ms;
    /**
     * Time to the crossing of the road edge on the right side
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 time_to_bound_crossing_right_ms;
    /**
     * Time to the crossing of the lane marker on the left side
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 time_to_lane_crossing_left_ms;
    /**
     * Time to the crossing of the lane marker on the right side
     * 
     * Range: [0, 65535]
     * Unit: ms
     */
    u16 time_to_lane_crossing_right_ms;
    /**
     * Boundary type of the relevant left boundary for ELK
     */
    enum CASP_boundary_type_E boundary_type_left;
    /**
     * Boundary type of the relevant right boundary for ELK
     */
    enum CASP_boundary_type_E boundary_type_right;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True if road boundary is detected adjacent to the left lane marker
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_rb_present_next_to_left_line;
    /**
     * True if road boundary is detected adjacent to the right lane marker
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_rb_present_next_to_right_line;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_slca_activation_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     */
    u16 left_lane_curve_radius_m;
    /**
     */
    u16 right_lane_curve_radius_m;
    /**
     */
    enum CASP_adj_lane_type_E adj_lane_type_left;
    /**
     */
    enum CASP_adj_lane_type_E adj_lane_type_right;
    /**
     */
    enum CASP_lane_change_usability_E adj_lane_usability_left;
    /**
     */
    enum CASP_lane_change_usability_E adj_lane_usability_right;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when the four wheel are within the ego lane, otherwise it's false.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T all_wheels_inside_ego_lane;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_ess_activation_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * The distance from the host vehicle front bumper to the left road edge
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 dist_left_re_cm;
    /**
     * The distance from the host vehicle front bumper to the right road edge
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 dist_right_re_cm;
    /**
     * Left lane curve radius computed at bumper level
     * 
     * Range: [0U, 65535U]
     */
    u16 left_lane_curve_radius_bump_m;
    /**
     * Right lane curve radius computed at bumper level
     * 
     * Range: [0U, 65535U]
     */
    u16 right_lane_curve_radius_bump_m;
    /**
     * Left lane curve radius computed at lookahead distance
     * 
     * Range: [0U, 65535U]
     */
    u16 left_lane_curve_radius_looka_m;
    /**
     * Right lane curve radius computed at lookahead distance
     * 
     * Range: [0U, 65535U]
     */
    u16 right_lane_curve_radius_looka_m;
    /**
     * Ego lane curve radius computed at bumper level
     * 
     * Range: [0U, 65535U]
     */
    u16 ego_curve_radius_bump_m;
    /**
     * Ego lane curve radius computed at lookahead distance
     * 
     * Range: [0U, 65535U]
     */
    u16 ego_curve_radius_looka_m;
    /**
     * Left lane type e.g oncoming, Fast Lane, Emergency lane...etc
     */
    enum CASP_adj_lane_type_E adj_lane_type_left;
    /**
     * Right lane type e.g oncoming, Fast Lane, Emergency lane...etc
     */
    enum CASP_adj_lane_type_E adj_lane_type_right;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Lane boundary is dashed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_left_lane_bound_crossable;
    /**
     * Lane boundary is dashed
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_right_lane_bound_crossable;
    /**
     * Left lane can be considering as a driving lane e.g. not a bike lane
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_left_lane_drivable;
    /**
     * Right lane can be considering as a driving lane e.g. not a bike lane
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_right_lane_drivable;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_acc_ego_model_info_S
{
    /**
     */
    struct CASP_acc_lookahead_data_S acc_lookahead_data;
    /**
     * Speed limits relevant for the ego lane.
     */
    struct CASP_speed_limit_list_S speed_limit_list_ego_lane;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Location of the faster lane/overtake lane on a multilane road (left, right, both, undefined).
     * Always 'undefined' if the current road is not a multi lane road.
     */
    enum CASP_faster_lane_side_E faster_lane_side;
    /**
     * Indicates the driving side in the current country: driving on the left / driving on the right side (e.g. based
     * on GPS, Germany=right, UK=left).
     */
    enum CASP_side_E driving_side;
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
struct CASP_obstruction_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * status of obstruction detection evaluated by the system based on the object detection
     */
    enum CASP_me4_cipv_free_space_stat_E obstruction_status_system;
    /**
     * status of obstruction detection received as external input to the system from the vision sensor
     */
    enum CASP_me4_cipv_free_space_stat_E obstruction_status_vision;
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
 * Interspace profile.
 */
struct CASP_lane_interspace_profile_S
{
    /**
     * Longitudinal distance with the front object of the interspace
     * 
     * Unit: cm
     */
    si16 front_long_dist_cm;
    /**
     * Longitudinal distance with the rear object of the interspace
     * 
     * Unit: cm
     */
    si16 rear_long_dist_cm;
    /**
     * Longitudinal speed of the front object of the interspace
     * 
     * Unit: cmps
     */
    si16 front_long_speed_cmps;
    /**
     * Longitudinal speed of the rear object of the interspace.
     * 
     * Unit: cmps
     */
    si16 rear_long_speed_cmps;
    /**
     * Longitudinal acceleration of the front object of the interspace
     * 
     * Unit: cmps2
     */
    si16 front_long_acc_cmps2;
    /**
     * Longitudinal acceleration of the rear object of the interspace
     * 
     * Unit: cmps2
     */
    si16 rear_long_acc_cmps2;
    /**
     * Identifier of the interspace
     */
    u8 id;
    /**
     * Indicator of the front target of the interspace classification.
     */
    enum CASP_classification_E front_class;
    /**
     * Indicator of the rear target of the interspace classification.
     */
    enum CASP_classification_E rear_class;
    /**
     * Determine whether space is available.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_interspace_available;
};

/**
 * Used for interspace function
 */
struct CASP_lane_interspaces_S
{
    /**
     * Interspaces for the adjacent left lane.
     */
    struct CASP_lane_interspace_profile_S adj_left[CASP_NUM_MAX_LANE_INTERSPACES];
    /**
     * Interspaces for the adjacent right lane.
     */
    struct CASP_lane_interspace_profile_S adj_right[CASP_NUM_MAX_LANE_INTERSPACES];
    /**
     * Interspaces for the ego lane.
     * 
     * Note: Ego vehicle itself is not considered as interspace boundary/target, i.e. ego will be inside of one
     * interspace -> the one identified by ego_idx.
     */
    struct CASP_lane_interspace_profile_S ego[CASP_NUM_MAX_LANE_INTERSPACES];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Array index of the interspace closest to the ego vehicle on the left adjacent lane.
     * 
     * U8_MAX if not available.
     * 
     * Range: [0, 6]
     */
    u8 adj_left_next_idx;
    /**
     * Array index of the interspace closest to the ego vehicle on the right adjacent lane.
     * 
     * U8_MAX if not available.
     * 
     * Range: [0, 6]
     */
    u8 adj_right_next_idx;
    /**
     * Array index of the interspace which contains the ego vehicle.
     * 
     * U8_MAX if not available.
     * 
     * Range: [0, 6]
     */
    u8 ego_idx;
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
 * Information about one object within a lane.
 */
struct CASP_lane_object_info_S
{
    /**
     * Distance from egos rear to the front of the target (bumper to bumper).
     * 
     * Positive values indicate a target in front of the ego vehicle.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 dist_ego_rear_to_trgt_front_cm;
    /**
     * Distance from egos front to the rear of the target (bumper to bumper).
     * 
     * Positive values indicate a target in front of the ego vehicle.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 dist_ego_front_to_trgt_rear_cm;
    /**
     * Longitudinal speed of the target.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm/s
     */
    si16 long_speed_cmps;
    /**
     * Longitudinal acceleration of the target.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm/s^2
     */
    si16 long_acc_cmps2;
    /**
     * Target classification.
     */
    enum CASP_classification_E classification;
    /**
     * Information about the blinker / turn indicator status of the object.
     */
    enum CASP_blinker_info_E blinker_direction;
    /**
     * ID from dynamic object list.
     * CASP_DYN_OBJ_ID_INVALID marks an invalid/non available object.
     * 
     * Range: [0U, 255U]
     */
    u8 id;
    /**
     */
    bool_T is_brake_light_on;
};

/**
 * Lane objects information (distance, speed, ...) for the two adjacent lanes and the ego lane.
 */
struct CASP_lane_objects_info_S
{
    /**
     * Information about targets on the adjacent left lane.
     * Sorted by increasing x position.
     */
    struct CASP_lane_object_info_S adj_left[CASP_NUM_MAX_LANE_OBJ];
    /**
     * Information about targets on the adjacent right lane.
     * Sorted by increasing x position.
     */
    struct CASP_lane_object_info_S adj_right[CASP_NUM_MAX_LANE_OBJ];
    /**
     * sorted(increasing X position) object list of 2nd left adjacent lane
     */
    struct CASP_lane_object_info_S adj_2nd_left[CASP_NUM_MAX_ADJ_2ND_LANE_OBJ];
    /**
     * sorted(increasing X position) object list of 2nd right adjacent lane
     */
    struct CASP_lane_object_info_S adj_2nd_right[CASP_NUM_MAX_ADJ_2ND_LANE_OBJ];
    /**
     * Information about targets on the ego lane.
     * Sorted by increasing x position.
     */
    struct CASP_lane_object_info_S ego[CASP_NUM_MAX_LANE_OBJ];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Number of elements filled in adj_left array.
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 num_adj_left;
    /**
     * Number of elements filled in adj_right array.
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 num_adj_right;
    /**
     * Number of elements filled in ego array.
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 num_ego;
    /**
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 adj_left_first_front_obj_idx;
    /**
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 adj_right_first_front_obj_idx;
    /**
     * 
     * Range: [0U, CASP_NUM_MAX_LANE_OBJ]
     * Unit: Abstract
     */
    u8 ego_first_front_obj_idx;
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


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_RAT_H */
