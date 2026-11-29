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
 * \file casp_obj.h
 * \ingroup CASP
 * \brief Object Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_obj.h
 * Architect: Dominik Lenk
 * Owner:     Sebastian Koslowski
 * User:      rfiedler
 * Date:      2026-02-17 10:08:55
 *
 */

#ifndef I_CASP_OBJ_H
#define I_CASP_OBJ_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_lne.h"

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * ID if no object data is available (invalid object).
 */
#define CASP_DYN_OBJ_ID_INVALID (255U)

/**
 * Same definition as OBJC_cnstr_area_meas_status_E
 */
enum CASP_cnstr_area_meas_status_E
{
    /**
     */
    CASP_CNSTR_TRACK_UNKNOWN = 0,
    /**
     */
    CASP_CNSTR_TRACK_VISIBLE = 1,
    /**
     */
    CASP_CNSTR_TRACK_RESERVED = 2,
    /**
     */
    CASP_CNSTR_TRACK_OCCLUDED = 3,
    /**
     */
    CASP_CNSTR_TRACK_OUT_OF_IMAGE = 4
};

/**
 */
enum CASP_cnstr_area_obj_type_E
{
    /**
     * Same definition as OBJC_cnstr_area_obj_type_E
     */
    CASP_CNSTR_UNKNOWN = 0,
    /**
     */
    CASP_CNSTR_OBSTRUCTION_BW = 1,
    /**
     */
    CASP_CNSTR_CONE = 2,
    /**
     */
    CASP_CNSTR_BARREL = 3,
    /**
     */
    CASP_CNSTR_OBSTRUCTION_LEFT = 4,
    /**
     */
    CASP_CNSTR_OBSTRUCTION_RIGHT = 5,
    /**
     */
    CASP_CNSTR_FISHBONE_LEFT = 6,
    /**
     */
    CASP_CNSTR_FISHBONE_RIGHT = 7,
    /**
     */
    CASP_CNSTR_SHORT_POLE = 8,
    /**
     */
    CASP_CNSTR_OBSTRUCTION_UP = 9
};

/**
 */
enum CASP_me4_lat_move_direction_E
{
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MLMD_UNKNOWN = 0,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MLMD_MOVING_LEFT = 1,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MLMD_MOVING_RIGHT = 2
};

/**
 */
enum CASP_me4_measure_status_E
{
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MMS_NOT_MEASURED = 0,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MMS_MEASURED_BUT_FILTERED = 1,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MMS_FEATURE_TRACKING = 2,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MMS_CLOSELY_MERGING = 3,
    /**
     * Unit: tbd Range: tbd - tbd
     */
    CASP_MMS_MEASURED_UNFILTERED = 4
};

/**
 */
enum CASP_lane_status_E
{
    /**
     * The behavior can not be predicted.
     */
    CASP_LS_UNKNOWN = 0,
    /**
     * The object will stay in the current lane.
     */
    CASP_LS_STATIC = 1,
    /**
     * The object is changing to ego lane.
     */
    CASP_LS_CHANGING_TO_EGO = 2,
    /**
     * The object is changing to left lane.
     */
    CASP_LS_CHANGING_TO_LEFT = 3,
    /**
     * The object is changing to right lane.
     */
    CASP_LS_CHANGING_TO_RIGHT = 4,
    /**
     * The object indicated change to ego lane.
     */
    CASP_LS_INTENDED_TO_EGO = 5,
    /**
     * The object indicated change to left lane.
     */
    CASP_LS_INTENDED_TO_LEFT = 6,
    /**
     * The object indicated change to right lane.
     */
    CASP_LS_INTENDED_TO_RIGHT = 7,
    /**
     * The object is changing to outer left lane.
     */
    CASP_LS_CHANGING_TO_OUTS_LEFT = 8,
    /**
     * The object is changing to outer right lane.
     */
    CASP_LS_CHANGING_TO_OUTS_RIGHT = 9,
    /**
     * The object indicated change to outer left lane.
     */
    CASP_LS_INTENDED_TO_OUTS_LEFT = 10,
    /**
     * The object indicated change to outer right lane.
     */
    CASP_LS_INTENDED_TO_OUTS_RIGHT = 11
};

/**
 */
enum CASP_motion_type_E
{
    /**
     * motion type could not be determined
     */
    CASP_MT_UNKNOWN = 0,
    /**
     * speed's absolute value below threshold
     */
    CASP_MT_STATIONARY = 1,
    /**
     * speed's absolute value above threshold
     */
    CASP_MT_DYNAMIC = 2,
    /**
     * speed's absolute value now below threshold, was already observed to be above
     */
    CASP_MT_DYNAMIC_NOW_STATIC = 3
};

/**
 */
enum CASP_reference_point_type_E
{
    /**
     * The reference point is located at the left corner of the front edge. The front edge is defined by the
     * orientation of the box to be the edge in the direction of movement. This defines also left and right as seen in
     * the direction of the orientation.
     */
    CASP_RPT_FRONT_LEFT_CORNER = 0,
    /**
     * The reference point is located at the right corner of the front edge. The front edge is defined by the
     * orientation of the box to be the edge in the direction of movement.. This defines also left and right as seen in
     * the direction of the orientation.
     */
    CASP_RPT_FRONT_RIGHT_CORNER = 1,
    /**
     * The reference point is located at the right corner of the rear edge. The rear edge is defined to be the opposite
     * to the front edge. As for the front edge left and right are defined with respect to the direction of the
     * orientation (direction of movement).
     */
    CASP_RPT_REAR_RIGHT_CORNER = 2,
    /**
     * The reference point is located at the left corner of the rear edge. The rear edge is defined to be the opposite
     * to the front edge. As for the front edge left and right are defined with respect to the direction of the
     * orientation (direction of movement).
     */
    CASP_RPT_REAR_LEFT_CORNER = 3,
    /**
     * The reference point is located at the center of the front edge. The front edge is defined by the orientation of
     * the box  to be the edge in the direction of movement
     */
    CASP_RPT_CENTER_OF_FRONT_EDGE = 4,
    /**
     * The reference point is located at the center of the right edge. The right edge is defined by the orientation of
     * the box to be the edge at the left side  in the direction of movement
     */
    CASP_RPT_CENTER_OF_RIGHT_EDGE = 5,
    /**
     * The reference point is located at the center of the rear edge. The rear edge is defined to be the opposite to
     * the front edge.
     */
    CASP_RPT_CENTER_OF_REAR_EDGE = 6,
    /**
     * The reference point is located at the center of the left edge. The left edge is defined by the orientation of
     * the box to be the edge at the left side  in the direction of movement.
     */
    CASP_RPT_CENTER_OF_LEFT_EDGE = 7,
    /**
     * The reference point is located at the center of the box.
     */
    CASP_RPT_BOX_CENTER = 8
};

/**
 */
struct CASP_pos_S
{
    /**
     * Distance to point in x direction.
     * 
     * Range: [-2^15, 2^15-1]
     * Unit: Centimeters
     */
    si16 x_cm;
    /**
     * Distance to point in y direction.
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters
     */
    si16 y_cm;
};

/**
 */
struct CASP_lane_assignment_S
{
    /**
     * distance to ego lane
     * 
     * Range: [0, 2^15-1]
     * Unit: Centimeters
     */
    si16 dist_to_ego_lane_cm;
    /**
     * speed towards ego lane
     * 
     * Range: [-10, 2000]
     * Unit: Centimeters per Second
     */
    si16 speed_towards_ego_lane_cmps;
    /**
     * object id
     * 
     * Range: [0, 65535]
     * Unit: ID
     */
    u16 object_id;
    /**
     * lane id
     */
    enum CASP_lane_id_E lane_id;
    /**
     */
    enum CASP_lane_status_E status;
};

/**
 */
struct CASP_lane_assignment_list_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_lane_assignment_S assignments[CASP_MAX_LANE_ASGNM_LIST_ASGNMS];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Number of actual valid elements inside the associated list. Has to be smaller or equal the size of the TODO.
     * 
     * Range: [0, 65535]
     * Unit: Elements
     */
    u16 element_count;
    /**
     * Lane Assignment List - ego lane detection range
     * 
     * Range: [0, 255]
     * Unit: Meters
     */
    u8 egolane_detect_range_m;
    /**
     * Length of the longest lane detection of at least medium quality
     * 
     * Range: [0, 255]
     * Unit: Meters
     */
    u8 medium_quality_detect_range_m;
    /**
     * Lane Assignment List - unextended detection range
     * 
     * Range: [0, 255]
     * Unit: Meters
     */
    u8 unextended_detect_range_m;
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
 * Additional information for a dynamic object.
 */
struct CASP_dyn_obj_enrichment_S
{
    /**
     * The rear center point of this object (required by functions like ACC).
     */
    struct CASP_pos_S rear_center_point;
    /**
     * The time remaining for the ego vehicle to have a collision with the object if the vehicle maintained the same
     * velocity.
     * F32_MAX in case of no determined collision.
     * 
     * Unit: s
     */
    f32 time_to_collision_s;
    /**
     * The Object angle to the ego path calculated at a given X(Object long. position)
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: Decidegree
     */
    si16 angle_orientation_ego_path_ddeg;
    /**
     * The Object angle difference calculated from the speed vector angle and ego path at target position
     * 
     * Range: [-(2^15), (2^15)-1]
     * Unit: Decidegree
     */
    si16 angle_speedvector_ego_path_ddeg;
    /**
     * Distance between object and left line of ego_lane
     * 
     * Range: [-2^15 , (2^15)-1]
     * Unit: cm
     */
    si16 dist_to_ego_lane_left_line_cm;
    /**
     * Distance between object and right line of ego_lane
     * 
     * Range: [-2^15 , (2^15)-1]
     * Unit: cm
     */
    si16 dist_to_ego_lane_right_line_cm;
    /**
     * 
     * Range: [-2^15 , (2^15)-1]
     * Unit: cm
     */
    si16 distance_to_ego_lane_cm;
    /**
     * 
     * Range: [-2^15 , (2^15)-1]
     * Unit: cm
     */
    si16 distance_to_ego_path_cm;
    /**
     * Absolute speed of the object (lateral and longitudinal movement combined).
     * Derived from x and y component of the dyn_object velocity.
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     * Scaling: 1
     */
    si16 abs_speed_cmps;
    /**
     * Relative speed of the object (lateral and longitudinal movement combined).
     * Derived from x and y component of the dyn_object velocity.
     * 
     * Range: [-8000, 8000]
     * Unit: cm/s
     * Scaling: 1
     */
    si16 rel_speed_cmps;
    /**
     * Id of the referring object
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     */
    u8 id;
    /**
     * Assignment based on lanes.
     * 
     * Range: [CASP_LI_UNKNOWN, ]
     */
    enum CASP_lane_id_E lane_assignment;
    /**
     * Assignment based on ego path.
     * 
     * Range: [CASP_LI_UNKNOWN, ]
     */
    enum CASP_lane_id_E ego_path_assignment;
    /**
     * Advanced lane assignment which consider intermediate lane steps.
     */
    enum CASP_adv_lane_id_E adv_lane_assignment;
    /**
     * Lane change status of the object
     * 
     * Range: [CASP_LS_UNKNOWN, ]
     */
    enum CASP_lane_status_E status;
    /**
     * Information about the blinker / turn indicator status of the object.
     */
    enum CASP_blinker_info_E blinker_direction;
    /**
     */
    bool_T is_oncoming;
    /**
     * Flag to indicates whether the object is considered oncoming for the lateral functions or not
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_oncoming_lateral;
    /**
     * Whether this object is inside the region of interest (according to OBEN_cfg_S).
     */
    bool_T is_inside_roi;
    /**
     * Whether this object was assigned to the lane based on the ME lane assignment.
     */
    bool_T is_me_lane_assigned;
    /**
     */
    bool_T is_brake_light_on;
};

/**
 */
struct CASP_dyn_obj_enrichment_list_S
{
    /**
     * array with additional information for generic objects
     * 
     * use 'max_num_object_enrichment' to get the maximum size of this array
     */
    struct CASP_dyn_obj_enrichment_S object_enrichment[CASP_EMOD_MAX_NUM_OBJECTS];
    /**
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * MobilEye provided Closed Vehicle in Path.
     * ID is in internal object ID space (i.e. same IDs as used inside the object_enrichment[] array).
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID.
     * 
     * Range: [0U, 255U]
     */
    u8 cipv_id;
    /**
     * Number of actual valid elements inside the 'object_enrichment' array. Has to be smaller or equal the size of
     * array.
     * 
     * Range: [0U, CASP_EMOD_MAX_NUM_OBJECTS]
     */
    u8 num_object_enrichment;
    /**
     * Maximum number of valid objects that could be stored inside the 'object_enrichment' array.
     * Has to be smaller or equal the size of the array.
     * 
     * Note: The actual SW should fill it with the same value as the array size.
     * It is required in case the data is received without knowledge about the array size (e.g. within a SERL stream).
     * 
     * Range: [0U, CASP_EMOD_MAX_NUM_OBJECTS]
     */
    u8 max_num_object_enrichment;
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
struct CASP_covar_matrix_S
{
    /**
     * covariance is a measure of how much two dimensions interact. 
     * Dimensions whose covariance sigma is zero are called uncorrelated.
     * 
     * Range: [-2^31, (2^31)-1]
     * Unit: Numeric
     */
    si32 xy_covar;
    /**
     * variance is a measure of the precision of an given information
     * 
     * Range: [0, (2^32)-1]
     * Unit: Numeric
     */
    u32 x_variance;
    /**
     * variance is a measure of the precision of an given information
     * 
     * Range: [0, (2^32)-1]
     * Unit: Numeric
     */
    u32 y_variance;
};

/**
 */
struct CASP_accel_with_covar_matrix_S
{
    /**
     * is a 2 x 2 matrix giving the variance on each dimension individually and the correlation between the two
     * dimensions. The actual values could be determined by statistics of probability density function (PDF).
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_covar_matrix_S covar;
    /**
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters per Squaresecond
     */
    si16 x_cmps2;
    /**
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Centimeters per Squaresecond
     */
    si16 y_cmps2;
};

/**
 */
struct CASP_pos_with_covar_matrix_S
{
    /**
     * is a 2 x 2 matrix giving the variance on each dimension individually and the correlation between the two
     * dimensions. The actual values could be determined by statistics of probability density function (PDF).
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_covar_matrix_S covar;
    /**
     * Distance to point in x direction.
     * 
     * Range: [-2^15, 2^15-1]
     * Unit: Centimeters
     */
    si16 x_cm;
    /**
     * Distance to point in y direction.
     * 
     * Range: [-2^15, 2^15-1]
     * Unit: Centimeters
     */
    si16 y_cm;
};

/**
 */
struct CASP_vel_with_covar_matrix_S
{
    /**
     * is a 2 x 2 matrix giving the variance on each dimension individually and the correlation between the two
     * dimensions. The actual values could be determined by statistics of probability density function (PDF).
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_covar_matrix_S covar;
    /**
     * absolute speed (over ground) of movement of an object in x direction of the host vehicle's coordinate system
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 abs_x_cmps;
    /**
     * absolute speed (over ground) of movement of an object in y direction of the host vehicle's coordinate system
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 abs_y_cmps;
    /**
     * relative speed of movement of an object to the host vehicle in x direction of the host vehicle's coordinate
     * system
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 rel_x_cmps;
    /**
     * relative speed of movement of an object to the host vehicle in y direction of the host vehicle's coordinate
     * system
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 rel_y_cmps;
};

/**
 */
struct CASP_box_S
{
    /**
     * 2d position vector in vehicle coordinate system with 2x2 covariance matrix
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_pos_with_covar_matrix_S pos_with_covar_matrix;
    /**
     * heading of an object. 0 is defined to be in driving direction of the host vehicle. Positive values defined
     * headings in ccw direction
     * 
     * Range: [-3142, 3141]
     * Unit: Milliradiants
     */
    si16 orientation_mrad;
    /**
     * defines the length of the edge of an object parallel to its heading
     * 
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 length_cm;
    /**
     * gives a measure for the quality of the given length. One dimensional in the coordinate system of the item. The
     * uncertainty is given for example as 1-sigma value covering 68.3% of the measurements (+/- 1-sigma uncertainty
     * interval). The units are defined by the corresponding item.
     * 
     * Range: [0, 65535]
     * Unit: Inherited
     */
    u16 length_uncer;
    /**
     * gives a measure for the quality of the given orientation. One dimensional in the coordinate system of the item.
     * The uncertainty is given for example as 1-sigma value covering 68.3% of the measurements (+/- 1-sigma
     * uncertainty interval). The units are defined by the corresponding item.
     * 
     * Range: [0, 65535]
     * Unit: Inherited
     */
    u16 orientation_uncer;
    /**
     * defines the length of the edge of an object normal to its heading
     * 
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 width_cm;
    /**
     * gives a measure for the quality of the given width. One dimensional in the coordinate system of the item. The
     * uncertainty is given for example as 1-sigma value covering 68.3% of the measurements (+/- 1-sigma uncertainty
     * interval). The units are defined by the corresponding item.
     * 
     * Range: [0, 65535]
     * Unit: Inherited
     */
    u16 width_uncer;
    /**
     * defines one of possible nine positions of the reference point related to a box geometry
     */
    enum CASP_reference_point_type_E reference_point_type;
};

/**
 */
struct CASP_track_S
{
    /**
     * TODO
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 object_age_ms;
    /**
     * TODO
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 prediction_age_ms;
    /**
     * ID of the object.
     * Invalid ID defined by CASP_DYN_OBJ_ID_INVALID
     * 
     * Range: [0U, 255U]
     * Unit: Abstract
     */
    u8 id;
    /**
     * TODO
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 existence_prob_pcnt;
    /**
     * The object has been detected on x sensors of different type. Thereby, e.g. a Long Range Radar is on different
     * sensor type compared on corner radars.
     * 
     * Range: [0, 255]
     */
    u8 num_detected_sensor_type;
    /**
     * Probability that this object does not exist any more, according to the sensor "Front Camera"
     * 
     * Range: [0U, 100U]
     * Unit: Percent
     */
    u8 dead_prob_fca_pcnt;
    /**
     * Probability that this object does not exist any more, according to the sensor "Radar"
     * 
     * Range: [0U, 100U]
     * Unit: Percent
     */
    u8 dead_prob_rad_pcnt;
};

/**
 */
struct CASP_classification_info_S
{
    /**
     * defines the elapsed time between the most current update and the initial classification of an object's type
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 classification_age_ms;
    /**
     * The classification confidence is a measure for the quality of the type classification of an object 
     * 0: no classification possible 
     * 100: full confidence on classification correctness
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 conf_pcnt;
    /**
     * defines the type or kind of an item, which could be classified as different vehicle subtypes or other road
     * users. An object, which cannot be classified by any of the given definitions, belongs to class "unknown". If no
     * further classification is possible, "unknown" shall be always given as minimum.
     * 
     * Range: [CASP_C_UNKNOWN, ]
     */
    enum CASP_classification_E classification;
};

/**
 */
struct CASP_ca_obj_enrichment_S
{
    /**
     * The position of ca object
     */
    struct CASP_pos_S ca_pos;
    /**
     * The time remaining for the ego vehicle to have a collision with the object if the vehicle maintained the same
     * velocity. F32_MAX in case of no determined collision.
     * 
     * Unit: Seconds
     */
    f32 time_to_collision_s;
    /**
     * Distance between object and left line of ego_lane
     * 
     * Unit: cm
     */
    si16 dist_to_ego_lane_left_line_cm;
    /**
     * Distance between object and right line of ego_lane
     * 
     * Unit: cm
     */
    si16 dist_to_ego_lane_right_line_cm;
    /**
     * 
     * Range: [-32768, 32767]
     * Unit: cm
     */
    si16 distance_to_ego_path_cm;
    /**
     * Height of the target
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 height_cm;
    /**
     * Width of the target
     * 
     * Unit: cm
     */
    u16 width_cm;
    /**
     * Id of the referring object
     * 
     * Range: [0, 255U]
     */
    u8 id;
    /**
     * Construction area object type
     */
    enum CASP_cnstr_area_obj_type_E ca_obj_type;
    /**
     * Assignment based on ego path.
     */
    enum CASP_lane_id_E ego_path_assignment;
    /**
     * Assignment based on lanes
     */
    enum CASP_lane_id_E lane_assignment;
    /**
     * Whether this object is inside the region of interest (according to OBEN_cfg_S)
     */
    bool_T is_inside_roi;
};

/**
 */
struct CASP_field_of_view_S
{
    /**
     * 
     * Unit: Centimeters
     */
    struct CASP_pos_S pos_cm;
    /**
     * 
     * Range: [-3142, 3141]
     * Unit: Milliradiants
     */
    si16 end_angle_mrad;
    /**
     * 
     * Range: [-3142, 3141]
     * Unit: Milliradiants
     */
    si16 start_angle_mrad;
    /**
     * 
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 detect_range_end_cm;
    /**
     * 
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 detect_range_start_cm;
};

/**
 * Enriched data of the objects referring construction area object list.
 */
struct CASP_ca_obj_enrichment_list_S
{
    /**
     * Enriched information of the construction area object
     */
    struct CASP_ca_obj_enrichment_S ca_obj_enrichment[CASP_EMEN_MAX_NUM_CAS];
    /**
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Number of recognized construction area objects
     * 
     * Range: [0U, 10U]
     */
    u8 ca_obj_count;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, 255U]
     * Unit: Element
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
struct CASP_dynamic_object_S
{
    /**
     * 2d acceleration vector in vehicle coordinate system with 2x2 covariance matrix
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_accel_with_covar_matrix_S accel_with_covar_matrix;
    /**
     * defines the position and areal extent of an object
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_box_S box;
    /**
     * defines the classification type of an item including quality measures
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_classification_info_S classification_info;
    /**
     * defines a set of standard attributes of an tracked object
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_track_S track;
    /**
     * 2d velocity vector in vehicle coordinate system with 2x2 covariance matrix
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_vel_with_covar_matrix_S vel_with_covar_matrix;
    /**
     * 
     * Range: [0, 65535]
     * Unit: Elements
     */
    u16 extended_data_index[CASP_MAX_DYN_OBJ_EXT_DAT_IDXS];
    /**
     * defines the current movement and its overall ability to move or to be static. A static object is characterized
     * by an absolute velocity below a defined threshold. A dynamic object can not change its motion type to
     * stationary.
     */
    enum CASP_motion_type_E motion_type;
};

/**
 * Generic description of object list
 */
struct CASP_gen_dynamic_object_list_S
{
    /**
     * array of sensor independent dynamic objects
     * 
     * use 'max_num_objects' to get the maximum size of this array
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_dynamic_object_S objects[CASP_EMOD_MAX_NUM_OBJECTS];
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_field_of_view_S field_of_view;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Number of actual valid elements inside the 'objects' array. Has to be smaller or equal the size of
     * max_num_objects.
     * 
     * Range: [0, CASP_EMOD_MAX_NUM_OBJECTS]
     * Unit: Elements
     */
    u8 num_objects;
    /**
     * Maximum number of valid objects that could be stored inside the 'objects' array.
     * Has to be smaller or equal the size of the array.
     * 
     * Note: The actual SW should fill it with the same value as the array size.
     * It is required in case the data is received without knowledge about the array size (e.g. within a SERL stream).
     * 
     * Range: [0, CASP_EMOD_MAX_NUM_OBJECTS]
     * Unit: Elements
     */
    u8 max_num_objects;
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
 * Provides information about object detection range.
 * This is required to assess function availability (ACC).
 */
struct CASP_object_detection_range_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Distance to the farthest detected object.
     * 
     * Range: [0, ]
     * Unit: Centimeters
     */
    si16 farthest_object_detect_cm;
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
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Same definition as OBJC_cnstr_area_object_S
 */
struct CASP_cnstr_area_object_S
{
    /**
     */
    si16 x_cm;
    /**
     */
    si16 y_cm;
    /**
     */
    u16 x_std_dev_cm;
    /**
     */
    u16 y_std_dev_cm;
    /**
     */
    si16 rel_height_cm;
    /**
     */
    u16 rel_height_std_dev_cm;
    /**
     */
    u16 width_cm;
    /**
     */
    u16 width_std_dev_cm;
    /**
     */
    u16 height_cm;
    /**
     */
    u16 height_std_dev_cm;
    /**
     * Value range: 0 to 255 counter - unique id
     * 
     * Range: [1, 255]
     */
    u8 id;
    /**
     * The number of frames in which the CA object was recognized
     */
    u8 cam_frame_age;
    /**
     */
    enum CASP_cnstr_area_obj_type_E type;
    /**
     */
    u8 exist_prob_percent;
    /**
     */
    enum CASP_cnstr_area_meas_status_E meas_status;
    /**
     */
    u8 class_onfidence;
};

/**
 * Defined based on OBJC_fcam_cnstr_area_S but with the necessary CASP elements (timestamp, update_count, valid).
 */
struct CASP_fcam_cnstr_area_S
{
    /**
     */
    struct CASP_cnstr_area_object_S objects[CASP_CNSTR_AREA_ELEMENTS_MAX];
    /**
     * Represents the point in time when the associated information item was created.  Range: [0, 2^32-1] Unit:
     * Microseconds
     */
    u32 timestamp_us;
    /**
     */
    u8 num_objects;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.  Range: [0, 255] Unit:
     * Elements
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.  Range: [false, true] Unit: Abstract
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_OBJ_H */
