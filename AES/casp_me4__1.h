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
 * \file casp_me4.h
 * \ingroup CASP
 * \brief MobilEye Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_me4.h
 * Architect: Dominik Lenk
 * Owner:     Sebastian Koslowski
 * User:      dlenk
 * Date:      2024-04-24 11:16:27
 *
 */

#ifndef I_CASP_ME4_H
#define I_CASP_ME4_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * ID if no ME object data is available (invalid object).
 */
#define CASP_ME_OBJ_ID_INVALID (0U)

/**
 */
enum CASP_me4_aeb_operation_mode_E
{
    /**
     */
    CASP_MAO_OFF = 0,
    /**
     */
    CASP_MAO_STANDBY = 1,
    /**
     */
    CASP_MAO_WARNING = 2,
    /**
     */
    CASP_MAO_PREFILL = 3,
    /**
     */
    CASP_MAO_PARTIAL_BRAKING = 4,
    /**
     */
    CASP_MAO_EMERCENCY_BRAKE = 5,
    /**
     */
    CASP_MAO_ERROR = 6
};

/**
 * Status of the closed in-path vehicle free space
 */
enum CASP_me4_cipv_free_space_stat_E
{
    /**
     * No Penetration of area detected
     */
    CASP_MCFSS_FREE_SPACE = 0,
    /**
     * Penetration of area detected
     */
    CASP_MCFSS_SPACE_NOT_FREE = 1,
    /**
     * No Statement possible
     */
    CASP_MCFSS_FREE_SPACE_UNKNOWN = 2
};

/**
 * State of the CIPV (closed in-path vehicle) in terms of its loss
 */
enum CASP_me4_cipv_lost_status_E
{
    /**
     * Closed in-path vehicle is not lost
     */
    CASP_MCLS_NO_LOSS = 0,
    /**
     * Closed in-path vehicle is lost outside field of view
     */
    CASP_MCLS_LOST_TARGET_FOV_OUT = 1,
    /**
     * Closed in-path vehicle is lost inside field of view
     */
    CASP_MCLS_LOST_TARGET_FOV_IN = 2
};

/**
 * Classification of an object
 */
enum CASP_me4_classification_E
{
    /**
     * Classification is unknown
     */
    CASP_MC_UNFILLED = 0,
    /**
     * Classification is car
     */
    CASP_MC_CAR = 1,
    /**
     * Classification is truck
     */
    CASP_MC_TRUCK = 2,
    /**
     * Classification is motorbike
     */
    CASP_MC_MOTORBIKE = 3,
    /**
     * Classification is bicycle
     */
    CASP_MC_BICYCLE = 4,
    /**
     * Classification is pedestrian
     */
    CASP_MC_PEDESTRIAN = 5,
    /**
     * Classification is general object
     */
    CASP_MC_GENERAL_OBJECT = 6,
    /**
     * Classification is animal
     */
    CASP_MC_ANIMAL = 7,
    /**
     * Classification is uncertain
     */
    CASP_MC_UNCERTAIN_VCL = 8,
    /**
     * Classification as TWO WHEELER. Together with items bicycle_probability and motorbike_probability a decision can
     * be done, if the TWO WHEELER is finally regarded as a bicycle or as a motorbike.
     */
    CASP_MC_TWO_WHEELER = 9
};

/**
 */
enum CASP_me4_constr_area_loc_E
{
    /**
     */
    CASP_MCAL_NOT_DETECTED = 0,
    /**
     */
    CASP_MCAL_LEFT = 1,
    /**
     */
    CASP_MCAL_RIGHT = 2,
    /**
     */
    CASP_MCAL_BOTH = 3
};

/**
 */
enum CASP_me4_highway_exit_loc_E
{
    /**
     */
    CASP_MHEL_NO_HWE = 0,
    /**
     */
    CASP_MHEL_HWE_ON_THE_RIGHT = 1,
    /**
     */
    CASP_MHEL_HWE_ON_THE_LEFT = 2
};

/**
 * On which lane the objects is assigned
 */
enum CASP_me4_lane_assignment_E
{
    /**
     * object can not be assigned
     */
    CASP_MLA_UNKNOWN = 0,
    /**
     * object is on the lane two left of the host lane
     */
    CASP_MLA_LEFT_LEFT = 1,
    /**
     * object is on the lane left of the host lane
     */
    CASP_MLA_LEFT = 2,
    /**
     * object is on the host lane
     */
    CASP_MLA_HOST = 3,
    /**
     * object is on the lane right of the host lane
     */
    CASP_MLA_RIGHT = 4,
    /**
     * object is on the lane two right of the host lane
     */
    CASP_MLA_RIGHT_RIGHT = 5
};

/**
 */
enum CASP_me4_lane_color_E
{
    /**
     */
    CASP_MLC_UNKNOWN = 0,
    /**
     */
    CASP_MLC_WHITE = 1,
    /**
     */
    CASP_MLC_YELLOW = 2,
    /**
     */
    CASP_MLC_BLUE = 3
};

/**
 */
enum CASP_me4_lane_mark_type_E
{
    /**
     */
    CASP_MLMT_UNDECIDED = 0,
    /**
     */
    CASP_MLMT_SOLID = 1,
    /**
     */
    CASP_MLMT_ROADEDGE = 2,
    /**
     */
    CASP_MLMT_DASHED = 3,
    /**
     */
    CASP_MLMT_DOUBLELANE = 4,
    /**
     */
    CASP_MLMT_BOTTSDOTS = 5,
    /**
     */
    CASP_MLMT_BARRIER = 6
};

/**
 */
enum CASP_me4_co_lane_mark_type_E
{
    /**
     */
    CASP_MOLMT_UNDECIDED = 0,
    /**
     */
    CASP_MOLMT_SOLID = 1,
    /**
     */
    CASP_MOLMT_DASHED = 2,
    /**
     */
    CASP_MOLMT_DLM = 3,
    /**
     */
    CASP_MOLMT_BOTTS = 4,
    /**
     */
    CASP_MOLMT_DECELERATION = 5,
    /**
     */
    CASP_MOLMT_HOV_LANE = 6
};

/**
 */
enum CASP_me4_co_driving_side_E
{
    /**
     */
    CASP_MCDS_UNKNOWN = 0,
    /**
     */
    CASP_MCDS_LEFT = 1,
    /**
     */
    CASP_MCDS_RIGHT = 2
};

/**
 */
enum CASP_me4_co_failsafe_code_E
{
    /**
     */
    CASP_MFSC_NOT_READY = 0,
    /**
     */
    CASP_MFSC_NONE = 1,
    /**
     */
    CASP_MFSC_25 = 2,
    /**
     */
    CASP_MFSC_50 = 3,
    /**
     */
    CASP_MFSC_75 = 4,
    /**
     */
    CASP_MFSC_99 = 5
};

/**
 */
enum CASP_me4_co_la_mark_side_E
{
    /**
     */
    CASP_MLMS_UNKNOWN = 0,
    /**
     */
    CASP_MLMS_LEFT_LEFT = 1,
    /**
     */
    CASP_MLMS_LEFT_RIGHT = 2,
    /**
     */
    CASP_MLMS_RIGHT_LEFT = 3,
    /**
     */
    CASP_MLMS_RIGHT_RIGHT = 4,
    /**
     */
    CASP_MLMS_RIGHT_NEXT_NEXT = 5,
    /**
     */
    CASP_MLMS_LEFT_NEXT_NEXT = 6
};

/**
 */
enum CASP_me4_co_lane_availability_state_E
{
    /**
     */
    CASP_MLAS_NOT_AVAILABLE = 0,
    /**
     */
    CASP_MLAS_PREDICTED = 1,
    /**
     */
    CASP_MLAS_DETECTED = 2
};

/**
 */
enum CASP_me4_co_lh_mark_side_E
{
    /**
     */
    CASP_MLHS_UNKNOWN = 0,
    /**
     */
    CASP_MLHS_LEFT = 1,
    /**
     */
    CASP_MLHS_RIGHT = 2
};

/**
 */
enum CASP_me4_lane_quality_E
{
    /**
     */
    CASP_MLQ_LOW1 = 0,
    /**
     */
    CASP_MLQ_LOW2 = 1,
    /**
     */
    CASP_MLQ_MEDIUM = 2,
    /**
     */
    CASP_MLQ_HIGH = 3
};

/**
 */
enum CASP_me4_line_measure_conf_E
{
    /**
     */
    CASP_MLMC_0_9PCNT = 0,
    /**
     */
    CASP_MLMC_10_19PCNT = 1,
    /**
     */
    CASP_MLMC_20_29PCNT = 2,
    /**
     */
    CASP_MLMC_30_39PCNT = 3,
    /**
     */
    CASP_MLMC_40_49PCNT = 4,
    /**
     */
    CASP_MLMC_50_54PCNT = 5,
    /**
     */
    CASP_MLMC_55_59PCNT = 6,
    /**
     */
    CASP_MLMC_60_64PCNT = 7,
    /**
     */
    CASP_MLMC_65_69PCNT = 8,
    /**
     */
    CASP_MLMC_70_74PCNT = 9,
    /**
     */
    CASP_MLMC_75_79PCNT = 10,
    /**
     */
    CASP_MLMC_80_84PCNT = 11,
    /**
     */
    CASP_MLMC_85_89PCNT = 12,
    /**
     */
    CASP_MLMC_90_94PCNT = 13,
    /**
     */
    CASP_MLMC_95_99PCNT = 14,
    /**
     */
    CASP_MLMC_100PCNT = 15
};

/**
 * Status of the object
 */
enum CASP_me4_motion_status_E
{
    /**
     * Status not defined
     */
    CASP_MMS_INVALID = 0,
    /**
     * The target motion status is unknown
     */
    CASP_MMS_UNKNOWN = 1,
    /**
     * The target is moving
     */
    CASP_MMS_MOVING = 2,
    /**
     * The target was never seen moving and is now stopped
     */
    CASP_MMS_STATIONARY = 3,
    /**
     * The target was moving and stopped
     */
    CASP_MMS_STOPPED = 4,
    /**
     * The target is moving very slowly
     */
    CASP_MMS_MOVING_SLOWLY = 5
};

/**
 */
enum CASP_me4_co_region_code_E
{
    /**
     */
    CASP_MCRC_WORLD = 0,
    /**
     */
    CASP_MCRC_EUROPE = 1,
    /**
     */
    CASP_MCRC_GULF = 2,
    /**
     */
    CASP_MCRC_USA = 3,
    /**
     */
    CASP_MCRC_CANADA = 4,
    /**
     */
    CASP_MCRC_JAPAN = 5,
    /**
     */
    CASP_MCRC_CHINA = 6,
    /**
     */
    CASP_MCRC_SOUTH_AFRICA = 7,
    /**
     */
    CASP_MCRC_KOREA = 8,
    /**
     */
    CASP_MCRC_AUSTRALIA_NZ = 9,
    /**
     */
    CASP_MCRC_UK = 10,
    /**
     */
    CASP_MCRC_INDIA = 11,
    /**
     */
    CASP_MCRC_ISRAEL = 12,
    /**
     */
    CASP_MCRC_LATIN = 13,
    /**
     */
    CASP_MCRC_IRELAND = 14,
    /**
     */
    CASP_MCRC_ASEAN = 15
};

/**
 */
enum CASP_me4_co_road_type_E
{
    /**
     */
    CASP_MCRT_UNKNOWN = 0,
    /**
     */
    CASP_MCRT_HIGHWAY = 1,
    /**
     */
    CASP_MCRT_INNERCITY = 2,
    /**
     */
    CASP_MCRT_INTERURBAN = 3
};

/**
 */
enum CASP_me4_road_type_E
{
    /**
     */
    CASP_MRT_UNKNOWN = 0,
    /**
     */
    CASP_MRT_HIGHWAY = 1,
    /**
     */
    CASP_MRT_INNERCITY = 2
};

/**
 */
enum CASP_me4_motion_cat_E
{
    /**
     */
    CASP_MMC_UNFILLED = 0,
    /**
     * Undecided, or too far to be sure
     */
    CASP_MMC_UNDEFINED = 1,
    /**
     * Target detected as passing in/out candidate with a very small or unknown relative motion
     */
    CASP_MMC_PASSING = 2,
    /**
     * Next lane target overtaking host
     */
    CASP_MMC_PASSING_IN = 3,
    /**
     * Next lane target overtaken by host
     */
    CASP_MMC_PASSING_OUT = 4,
    /**
     * Target cutting in at a close range
     */
    CASP_MMC_CLOSE_CUT_IN = 5,
    /**
     * Far range target entering the host lane
     */
    CASP_MMC_MOVING_IN = 6,
    /**
     * Target leaving the host lane
     */
    CASP_MMC_MOVING_OUT = 7,
    /**
     * Target in movement orthogonally to the host
     */
    CASP_MMC_CROSSING = 8,
    /**
     * Oncoming target operating left turn across the host path
     */
    CASP_MMC_LTAP = 9,
    /**
     * Oncoming target operating right turn across the host path
     */
    CASP_MMC_RTAP = 10,
    /**
     * Target moving and direction unknown (would rarely, if ever, be used)
     */
    CASP_MMC_MOVING = 11,
    /**
     * Target moving in host's direction and none of the above
     */
    CASP_MMC_PRECEEDING = 12,
    /**
     * Target moving  opposed to host's direction and none of the above
     */
    CASP_MMC_ONCOMING = 13
};

/**
 * Measurement status. Old vs New marks if this is the first frame in which the object is reported. Predicted vs
 * Measured marks if the report is raw or has been predicted forward in time using the measured dynamics and ego
 * motion.
 */
struct CASP_me4_measuring_status_S
{
    /**
     * TRUE: object is new, FALSE: object is old
     */
    bool_T is_new;
    /**
     * TRUE: object is measured, FALSE: object is predicted
     */
    bool_T is_measured;
    /**
     * TRUE: object is valid, FALSE: object is invalid
     */
    bool_T is_valid;
};

/**
 */
struct CASP_me4_extended_object_info_S
{
    /**
     */
    struct CASP_me4_measuring_status_S measuring_status;
    /**
     * Distance between the ego lane boundary and the corner of the fc obs that is farthest into the lane, or closest
     * to it
     *  it is negative if the corner is inside the lane, positive if outside the lane, SI16_MIN if obs is fully inside
     * the lane.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: Centriumeters
     */
    si16 obj_dist_to_ego_lane_cm;
    /**
     * ID of FC object.
     * Range is 1-255, while 0 indicates an invalid/unfilled object.
     * 
     * Range: [0U, 255U]
     * Unit: ID
     */
    u8 object_id;
    /**
     * Angle Value predicted using previously determined width when left edge of vhilce is outside of the image
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T left_angle_predicted;
    /**
     * Angle Value predicted using previously determined width when right edge of vhilce is outside of the image
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T right_angle_predicted;
    /**
     * Indication for blinking left light.
     */
    bool_T turn_indicator_left;
    /**
     * Indication for blinking right light.
     */
    bool_T turn_indicator_right;
    /**
     * Indication for brake lights
     */
    bool_T brake_light_flag;
    /**
     * Motion category. Relevant for VD only.
     */
    enum CASP_me4_motion_cat_E motion_category;
    /**
     * Which lane a vehicle belongs to
     */
    enum CASP_me4_lane_assignment_E lane_assignment;
};

/**
 */
struct CASP_me4_ext_object_info_list_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_me4_extended_object_info_S object_infos[CASP_MAX_ME4_EXT_OBJ_LIST_INFOS];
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
     * Range: [0, 12]
     * Unit: Elements
     */
    u16 element_count;
    /**
     * Denotes the ID of the object
     * 
     * Unit: ID
     */
    u8 id_cipv;
    /**
     * 
     * Range: [0, 80]
     * Unit: Elements
     */
    u8 number_of_video_obje;
    /**
     * 
     * Range: [0, 20]
     * Unit: Elements
     */
    u8 number_of_video_vehicles;
    /**
     * synchronizes between the messages in the same frame
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 sync_frame_index;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Indicates whether the object cut the host's (right or left) lane. In case there are no lanes, indicates whether
     * the objects is at most 1 meters away from the host.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T has_cut_lane;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * Detects all big enough obj which enter the CIPV Free Space area, which begins at the ego veh and ends at the
     * CIPV veh, and can be assumed at a max dist of 15m. The width of the CIPV Free Space is a configurable. Only
     * active at EGO speed <15km/h.
     */
    enum CASP_me4_cipv_free_space_stat_E cipv_free_space;
    /**
     * State of the CIPV in terms of its loss
     */
    enum CASP_me4_cipv_lost_status_E cipv_lost;
};

/**
 */
struct CASP_me4_co_adj_lane_mark_S
{
    /**
     * Positive to the left.  Note this is C0 Coefficient Values are relative to the center of vehicle, according to
     * the leftWheel & rightWheel calibration parmeters.  Lane_Position at camera point
     * 
     * Range: [-30.0F, 30.0F]
     * Unit: m
     */
    f32 c0_lane_pos_m;
    /**
     * positive to the left.  Lane Heading can be calculated from it
     * 
     * Range: [-2.0F, 2.0F]
     * Unit: rad
     */
    f32 c1_heading_angle_rad;
    /**
     * 15m minimal radius, positive if curved to right Lane_Curvature  can be calculated from it
     * 
     * Range: [-0.125F, 0.125F]
     * Unit: m^-1
     */
    f32 c2_lane_curvature_invm;
    /**
     * Sign according to curvature Lane_Curvature_Rate can be calculated from it
     * 
     * Range: [-0.004F, 0.004F]
     * Unit: m^-2
     */
    f32 c3_lane_curvature_driv_invm2;
    /**
     * View Range ends at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 lane_view_range_end_cm;
    /**
     * Lane View Range starts at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 lane_view_range_start_cm;
    /**
     * Confidence in the lane mark
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 lane_confidence;
    /**
     * Lane mark width, accuracy is of 5 cm
     * 
     * Range: [0, 80]
     * Unit: Centimeters
     */
    u8 lane_mark_width_cm;
    /**
     * Color of lane mark
     */
    enum CASP_me4_lane_color_E lane_mark_color;
    /**
     * Availability state of the lane mark
     */
    enum CASP_me4_co_lane_availability_state_E lane_mark_availablity_state;
    /**
     * Type of lane marking
     */
    enum CASP_me4_co_lane_mark_type_E lane_mark_type;
    /**
     * Side fo the lane adjacent mark
     */
    enum CASP_me4_co_la_mark_side_E lane_side;
};

/**
 */
struct CASP_me4_co_host_lane_mark_S
{
    /**
     * Positive to the left.  Note this is C0 Coefficient Values are relative to the center of vehicle, according to
     * the leftWheel & rightWheel calibration parmeters.  Lane_Position at camera point
     * 
     * Range: [-30.0F, 30.0F]
     * Unit: m
     */
    f32 c0_lane_pos_m;
    /**
     * positive to the left.  Lane Heading can be calculated from it
     * 
     * Range: [-2.0F, 2.0F]
     * Unit: rad
     */
    f32 c1_heading_angle_rad;
    /**
     * 15m minimal radius, positive if curved to right Lane_Curvature  can be calculated from it
     * 
     * Range: [-0.125F, 0.125F]
     * Unit: m^-1
     */
    f32 c2_lane_curvature_invm;
    /**
     * Sign according to curvature Lane_Curvature_Rate can be calculated from it
     * 
     * Range: [-0.004F, 0.004F]
     * Unit: m^-2
     */
    f32 c3_lane_curvature_driv_invm2;
    /**
     * View Range ends at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 lane_view_range_end_cm;
    /**
     * Lane View Range starts at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 lane_view_range_start_cm;
    /**
     * Confidence in the lane mark
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 lane_confidence;
    /**
     * Lane mark width, accuracy is of 5 cm
     * 
     * Range: [0, 80]
     * Unit: Centimeters
     */
    u8 lane_mark_width_cm;
    /**
     * Did a left lane crossing occur in this frame
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T lane_crossing;
    /**
     * Color of lane mark
     */
    enum CASP_me4_lane_color_E lane_mark_color;
    /**
     * Availability state of the lane mark
     */
    enum CASP_me4_co_lane_availability_state_E lane_mark_availablity_state;
    /**
     * Type of lane marking
     */
    enum CASP_me4_co_lane_mark_type_E lane_mark_type;
    /**
     * Side fo the lane host mark
     */
    enum CASP_me4_co_lh_mark_side_E lane_side;
};

/**
 */
struct CASP_me4_co_road_edge_S
{
    /**
     * Positive to the left.  Note this is C0 Coefficient Values are relative to the center of vehicle, according to
     * the leftWheel & rightWheel calibration parmeters.  Road Edge Position at camera point
     * 
     * Range: [-30.0F, 30.0F]
     * Unit: m
     */
    f32 c0_road_edge_pos_m;
    /**
     * positive to the left.  Road edge Heading can be calculated from it
     * 
     * Range: [-2.0F, 2.0F]
     * Unit: rad
     */
    f32 c1_heading_angle_rad;
    /**
     * 15m minimal radius, positive if curved to right Road_edge_Curvature  can be calculated from it
     * 
     * Range: [-0.125F, 0.125F]
     * Unit: m^-1
     */
    f32 c2_road_edge_curvature_invm;
    /**
     * Sign according to curvature Road_Edge_Curvature_Rate can be calculated from it
     * 
     * Range: [-0.004F, 0.004F]
     * Unit: m^-2
     */
    f32 c3_road_edge_curvature_driv_invm2;
    /**
     * Road edge View Range ends at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 road_edge_view_range_end_cm;
    /**
     * Road edge View Range starts at this distance
     * 
     * Range: [-20000, 20000]
     * Unit: Centimeters
     */
    si16 road_edge_view_range_start_cm;
    /**
     * Confidence in the road edge
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 road_edge_confidence;
    /**
     * Availability state of the road edge
     */
    enum CASP_me4_co_lane_availability_state_E road_edge_availablity_state;
    /**
     * Side of the road edge
     */
    enum CASP_me4_co_lh_mark_side_E road_edge_side;
};

/**
 */
struct CASP_me4_co_lanes_S
{
    /**
     * list of two host lane marks
     */
    struct CASP_me4_co_host_lane_mark_S lanes_host[CASP_ME4_CO_MAX_LANES_HOST];
    /**
     * list of 4 adjacent lane marks
     */
    struct CASP_me4_co_adj_lane_mark_S lanes_adjacent[CASP_ME4_CO_MAX_LANES_ADJACENT];
    /**
     * list of 4 roadedges
     */
    struct CASP_me4_co_road_edge_S lanes_road_edges[CASP_ME4_CO_MAX_ROADEDGES];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Estimated width of the lane
     * 
     * Range: [0, 1275]
     * Unit: Centimeters
     */
    u16 fusion_lane_width_estimation_cm;
    /**
     * What version of this protocol we are up to
     * 
     * Range: [0, 5]
     * Unit: Numeric
     */
    u8 lanes_protocol_version;
    /**
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 sync_frame_index;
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
     * Construction area is detected or not
     * 
     * Range: [false, true]
     */
    bool_T is_construction_area;
    /**
     * Highway exit detected on the left side
     * 
     * Range: [false, true]
     */
    bool_T is_hwe_left;
    /**
     * Highway exit detected on the right side
     * 
     * Range: [false, true]
     * Unit: Boolean
     */
    bool_T is_hwe_right;
};

/**
 */
struct CASP_me4_lane_mark_S
{
    /**
     * positive to the left.  Lane Heading can be calculated from it
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 c1_heading_angle;
    /**
     * 15m minimal radius, positive if curved to right Lane_Curvature  can be calculated from it
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 c2_lane_curvature;
    /**
     * Sign according to curvature Lane_Curvature_Rate can be calculated from it
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 c3_lane_curvature_driv;
    /**
     * Positive to the left.  Note this is C0 Coefficient Values are relative to the center of vehicle, according to
     * the leftWheel & rightWheel calibration parmeters.  Lane_Position at camera point
     * 
     * Range: [-2048, 2048]
     * Unit: Centimeters
     */
    si16 c0_lane_pos_cm;
    /**
     * View Range ends at this distance
     * 
     * Range: [0, 15000]
     * Unit: Centimeters
     */
    u16 lane_view_range_end_cm;
    /**
     * Lane View Range starts at this distance
     * 
     * Range: [0, 6350]
     * Unit: Centimeters
     */
    u16 lane_view_range_start_cm;
    /**
     * Time to lane crossing of the left lane mark
     * 
     * Range: [0, 2000]
     * Unit: Milliseconds
     */
    u16 tlc_ms;
    /**
     * Lane mark width, accuracy is of 5 cm
     * 
     * Range: [0, 80]
     * Unit: Centimeters
     */
    u8 lane_mark_width_cm;
    /**
     * Did a left lane crossing occur in this frame
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T lane_crossing;
    /**
     * Color of lane mark
     */
    enum CASP_me4_lane_color_E lane_mark_color;
    /**
     * Quality of lane marking
     */
    enum CASP_me4_lane_quality_E lane_mark_quality;
    /**
     * Type of lane marking
     */
    enum CASP_me4_lane_mark_type_E lane_mark_type;
};

/**
 */
struct CASP_me4_lanes_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_me4_lane_mark_S lane_mark_left;
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_me4_lane_mark_S lane_mark_nl;
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_me4_lane_mark_S lane_mark_nr;
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_me4_lane_mark_S lane_mark_right;
    /**
     * Note this is C2 Coefficient, FusionHPP_Curvature  can be calculated from it, 15m minimal radius, positive if
     * curved to left
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 fusion_hpp_c2;
    /**
     * Note this is C3 Coefficient, FusionHPP_Curvature_Rate can be calculated from it, Sign according to curvature
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 fusion_hpp_c3;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * FusionHPP_Position at camera point, Positive to the left. Note this is C0 Coefficient.
     * 
     * Range: [-2000, 2000]
     * Unit: Centimeters
     */
    si16 fusion_hpp_c0_cm;
    /**
     * Note this is C1 Coefficient, FusionHPP Heading can be calculated from it. Values are positive to the left
     * 
     * Range: [-1000, 1000]
     * Unit: Numeric
     */
    si16 fusion_hpp_c1;
    /**
     * positive values indicate there's snow on the road
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    si16 snow_prediction_pcnt;
    /**
     * Estimated width of the lane
     * 
     * Range: [0, 1275]
     * Unit: Centimeters
     */
    u16 fusion_lane_width_estimation_cm;
    /**
     * This is the confidence of the fused model.
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 fusion_hpp_conf_pcnt;
    /**
     * Position of ego vehicle in lanes. 0=unknown position 1= most left lane. (actually 7m away, not zero from camera
     * pos) All lanes (including oncoming) are taken into account.
     * 
     * Range: [0, 9]
     * Unit: Elements
     */
    u8 lane_assignment_host_index_0m;
    /**
     * Position of ego vehicle in lanes. 0=unknown position 1= most left lane. All lanes (including oncoming) are taken
     * into account.  (actually 40m away, not 35 from camera pos)
     * 
     * Range: [0, 9]
     * Unit: Elements
     */
    u8 lane_assignment_host_index_35m;
    /**
     * What version of this protocol we are up to
     * 
     * Range: [0, 5]
     * Unit: Numeric
     */
    u8 lanes_protocol_version;
    /**
     * If and where we have a Lane Departure Warning activated
     * 
     * Range: [0, 3]
     * Unit: Abstract
     */
    u8 ldw;
    /**
     * Estimated width of the lane mark and its surroundings ( e.g.Triple lane mark)
     * 
     * Range: [0, 127]
     * Unit: Centimeters
     */
    u8 left_decel_lane_bound_width_cm;
    /**
     * 1-9 lanes (actually 7m away, not zero from camera pos)
     * 
     * Range: [1, 9]
     * Unit: Elements
     */
    u8 num_of_lanes_0m;
    /**
     * 1-9 lanes (actually 40m away, not 35 from camera pos)
     * 
     * Range: [1, 9]
     * Unit: Elements
     */
    u8 num_of_lanes_35m;
    /**
     * Reports if we used a predication for the lane left/right reporting. In case of a predication, the LDW will be
     * inactive
     * 
     * Range: [0, 4]
     * Unit: Abstract
     */
    u8 prediction;
    /**
     * Probability that left lane existance is correct
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 prob_of_left_lane_pcnt;
    /**
     * Probability that right lane existance is correct
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 prob_of_right_lane_pcnt;
    /**
     * Estimated width of the lane mark and its surroundings ( e.g.Triple lane mark)
     * 
     * Range: [0, 127]
     * Unit: Centimeters
     */
    u8 right_decel_lane_bound_width_cm;
    /**
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 sync_frame_index;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * If the lane model is valid or not
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T lane_model_valid;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_accel;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_brake;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_generic;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_left;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_right;
    /**
     * LDW - warning suppression reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_inhibit_reasons_steer;
    /**
     * LDW Not ready to assist reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_nrta_reasons_left;
    /**
     * LDW Not ready to assist reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_nrta_reasons_narrow;
    /**
     * LDW Not ready to assist reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_nrta_reasons_right;
    /**
     * LDW Not ready to assist reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_nrta_reasons_single;
    /**
     * LDW Not ready to assist reasons
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_nrta_reasons_speed;
    /**
     * Lane departure warning - ready to assist
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T ldw_rta;
    /**
     * Confidence of detection of left highway exit
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T left_hwe_conf;
    /**
     * Confidence of detection of right highway exit
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T right_hwe_conf;
    /**
     * True when the road is covered with snow
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T snow_decision;
    /**
     * Did the system detect snow on the road?
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T snow_on_road;
    /**
     * Indicates wheter we detected deceleration area (Triple lane mark)
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T tlm_decel_area;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * Construction area is detected when we have ambigious lane markings on one or both sides
     */
    enum CASP_me4_constr_area_loc_E construction_area;
    /**
     * Highway exit can only be detected on one side at a time
     */
    enum CASP_me4_highway_exit_loc_E hwe;
    /**
     * For Japan only
     */
    enum CASP_me4_highway_exit_loc_E japan_hwe;
    /**
     * Confidence of left line measurements
     */
    enum CASP_me4_line_measure_conf_E left_line_measure_conf;
    /**
     * Confidence of next-left line measurements
     */
    enum CASP_me4_line_measure_conf_E next_left_line_measure_conf;
    /**
     * Confidence of next-right line measurements
     */
    enum CASP_me4_line_measure_conf_E next_rigth_line_measure_conf;
    /**
     * Confidence of right line measurements
     */
    enum CASP_me4_line_measure_conf_E right_line_measure_conf;
    /**
     * What road type we are currently on
     */
    enum CASP_me4_road_type_E road_type;
};

/**
 */
struct CASP_me4_object_S
{
    /**
     * Measuring status of the object (new vs old, measured vs predicted, valid vs invalid).
     */
    struct CASP_me4_measuring_status_S measuring_status;
    /**
     * The absolute lateral velocity of the detected object, where a positive value indicates that the vehicle is
     * moving to the right and a negative value indicates it is moving to the left
     * 
     * Range: [-5000, 5000]
     * Unit: Centimeters per Second
     */
    si16 abs_lat_vel_cmps;
    /**
     * the absolute longitudinal velocity of the detected object, where a positive value indicates that the vehicle is
     * preceding and a negative value indicates that it is oncoming.
     * 
     * Range: [-10000, 10000]
     * Unit: Centimeters per Second
     */
    si16 abs_long_vel_cmps;
    /**
     * Horizontal angle to the edge of the secondary side (3D objects)
     * 
     * Range: [-1571, 1571]
     * Unit: Milliradiants
     */
    si16 angle_3d_mrad;
    /**
     * The angle between the longitudinal axis and the Bottom of the front / rear of the target (the visible one). The
     * positive side is to the host's bottom
     * 
     * Range: [-1571, 1571]
     * Unit: Milliradiants
     */
    si16 angle_bottom_mrad;
    /**
     * The angle between the host longitudinal axis and the left side of the front / rear of the target (the visible
     * one). The positive side is to the host's right.
     * 
     * Range: [-1571, 1571]
     * Unit: Milliradiants
     */
    si16 angle_left_mrad;
    /**
     * The angle between the host longitudinal axis and the middle of the front / rear of the target (the visible one).
     * The positive side is to the host's right.
     * 
     * Range: [-1571, 1571]
     * Unit: Milliradiants
     */
    si16 angle_mid_mrad;
    /**
     * The angle between the host longitudinal axis and the right side of the front / rear of the target (the visible
     * one). The positive side is to the host's right.
     * 
     * Range: [-1571, 1571]
     * Unit: Milliradiants
     */
    si16 angle_right_mrad;
    /**
     * Standard deviation of angle bottom in mrad.
     * 
     * Range: [0, 1571]
     * Unit: Milliradiants
     */
    u16 angle_bottom_std_mrad;
    /**
     * Standard deviation of angle left in mrad.
     * 
     * Range: [0, 1571]
     * Unit: Milliradiants
     */
    u16 angle_left_std_mrad;
    /**
     * Standard deviation of angle mid in mrad.
     * 
     * Range: [0, 1571]
     * Unit: Milliradiants
     */
    u16 angle_mid_std_mrad;
    /**
     * Standard deviation of angle right in mrad.
     * 
     * Range: [0, 1571]
     * Unit: Milliradiants
     */
    u16 angle_right_std_mrad;
    /**
     * proportional to speed of object mid-point in pixel coordinates in left-right direction, negative for motion to
     * the right!
     * 
     * Range: [-2234, 2231]
     * Unit: Milliradiants per Second
     */
    si16 angle_rate_mean_mradps;
    /**
     * negative to the right
     * 
     * Range: [-10000, 10000]
     * Unit: Centimeters
     */
    si16 lat_dist_cm;
    /**
     * Rotation of target object around square - positive clockwise
     * 
     * Range: [-3142, 3141]
     * Unit: Milliradiants
     */
    si16 object_yaw_angle_mrad;
    /**
     * Relative Lateral Velocity negative to the right!
     * 
     * Range: [-5000, 5000]
     * Unit: Centimeters per Second
     */
    si16 rel_lat_vel_cmps;
    /**
     * relative acceleration, positive for moving away from the host
     * 
     * Range: [-2000, 2000]
     * Unit: Centimeters per Squaresecond
     */
    si16 rel_long_accel_cmps2;
    /**
     * in protocol called Objects alligned to ref_point_x
     * 
     * Range: [-200, 32767]
     * Unit: Centimeters
     */
    si16 longitud_dist_cm;
    /**
     * positive for receding, negative for closing in
     * 
     * Range: [-12000, 13000]
     * Unit: Centimeters per Second
     */
    si16 rel_long_vel_cmps;
    /**
     * 
     * Range: [0, 5000]
     * Unit: Centimeters per Second
     */
    u16 abs_lat_vel_std_cmps;
    /**
     * 
     * Range: [0, 6500]
     * Unit: Centimeters per Second
     */
    u16 abs_long_vel_std_cmps;
    /**
     * 
     * Range: [0, 2232]
     * Unit: mradps
     */
    u16 angle_rate_mean_std_mradps;
    /**
     * STD of lateral distance
     * 
     * Range: [0, 10000]
     * Unit: cm
     */
    u16 lat_dist_std_cm;
    /**
     * 
     * Range: [24, 420]
     * Unit: Centimeters
     */
    u16 length_cm;
    /**
     * 
     * Range: [0, 1000]
     * Unit: Centimeters
     */
    u16 length_std_cm;
    /**
     * A counter that indicates how many frames the object has been active for. When an object is first detected, this
     * signal shall be initialised to 0 and incremented each succesive frame.
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 object_age_ms;
    /**
     * 
     * Range: [0, 5000]
     * Unit: Centimeters per Second
     */
    u16 rel_lat_vel_std_cmps;
    /**
     * 
     * Range: [0, 730]
     * Unit: Centimeters per Squaresecond
     */
    u16 rel_long_accel_std_cmps2;
    /**
     * vx standard deviation
     * 
     * Range: [0, 13000]
     * Unit: Centimeters per Second
     */
    u16 rel_long_vel_std_cmps;
    /**
     * Object width
     * 
     * Range: [40, 295]
     * Unit: Centimeters
     */
    u16 width_cm;
    /**
     * 
     * Range: [0, 2000]
     * Unit: Centimeters
     */
    u16 width_std_cm;
    /**
     * x standard deviation
     * 
     * Range: [0, 25000]
     * Unit: Centimeters
     */
    u16 longitud_dist_std_cm;
    /**
     * 
     * Range: [0, 3140]
     * Unit: Milliradiants
     */
    u16 object_yaw_angle_std_mrad;
    /**
     * probability that the object has the class identified by object class (object_class)
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 class_prob_pcnt;
    /**
     * Used for fusion
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 existence_prob_pcnt;
    /**
     * The detected object ID. Range is 1-255, while 0 indicates that the field in unfilled.
     * 
     * Range: [1, 255]
     * Unit: ID
     */
    u8 id;
    /**
     * Probability given that an object with classification TWO_WHEELER is a bicycle.
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 bicycle_probability_pcnt;
    /**
     * Probability given that an object with classification TWO_WHEELER is a motorbike.
     * 
     * Range: [0, 100]
     * Unit: Percent
     */
    u8 motorbike_probability_pcnt;
    /**
     * Angle Value predicted using previously determined width when right edge of vhilce is outside of the image
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T right_angle_predicted;
    /**
     * Angle Value predicted using previously determined width when left edge of vhilce is outside of the image
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T left_angle_predicted;
    /**
     * Indication for brake lights
     */
    bool_T brake_light_flag;
    /**
     * Indication for blinking left light
     */
    bool_T turn_indicator_left;
    /**
     * Indication for blinking right light
     */
    bool_T turn_indicator_right;
    /**
     * Motion category. Relevant for VD only.
     */
    enum CASP_me4_motion_cat_E motion_category;
    /**
     * Which lane a vehicle belongs to
     */
    enum CASP_me4_lane_assignment_E lane_assignment;
    /**
     * Defines motion status of detected vehicle
     */
    enum CASP_me4_motion_status_E motion_status;
    /**
     * Indicates the object type. Uncertain is outputted in case the probability that a vehicle is a truck is very
     * similar to the probability that it is a car.
     */
    enum CASP_me4_classification_E object_class;
};

/**
 */
struct CASP_me4_aeb_warning_S
{
    /**
     * Represents the point in time when the associated information item was created. Unit: Microseconds Range: 0 -
     * 2^32-1
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * True when structure data is correct, False if data is incorrect. Unit: Abstract Range: 0 - 1
     * 
     * Range: [false, true]
     */
    bool_T valid;
    /**
     * MobilEye AEB Operation Mode
     */
    enum CASP_me4_aeb_operation_mode_E mobileye_aeb_operation;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item. Unit: Elements Range:
     * 0 - 255
     * 
     * Range: [0, 255]
     */
    u8 update_count;
};

/**
 */
struct CASP_me4_object_list_S
{
    /**
     */
    struct CASP_me4_object_S objects[CASP_MAX_ME4_OBJ_LIST_OBJS];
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
     * Range: [0, 12]
     * Unit: Elements
     */
    u16 element_count;
    /**
     * Denotes the ID of the object
     * 
     * Range: [0, 255]
     * Unit: ID
     */
    u8 id_cipv;
    /**
     * Number of objects detected
     * 
     * Range: [0, 80]
     * Unit: Elements
     */
    u8 number_of_video_obje;
    /**
     * Number of Peds = Objects - Vehicles
     * 
     * Range: [0, 20]
     * Unit: Elements
     */
    u8 number_of_video_vehicles;
    /**
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 sync_frame_index;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Indicates whether the object cut the host's (right or left) lane. In case there are no lanes, indicates whether
     * the objects is at most 1 meters away from the host.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T has_cut_lane;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * Provides information about the free space ahead (aka allow_acc).
     * This signal is intended to suppress acceleration in stop and go ACC scenarios when we suspect something is in
     * our way.
     */
    enum CASP_me4_cipv_free_space_stat_E cipv_free_space;
    /**
     * State of the CIPV in terms of its loss
     */
    enum CASP_me4_cipv_lost_status_E cipv_lost;
};

/**
 */
struct CASP_me4_traffic_sign_S
{
    /**
     * Position in x-direction for the traffic sign relative to the camera position
     */
    f32 pos_x;
    /**
     * Position in y-direction for the traffic sign relative to the camera position
     */
    f32 pos_y;
    /**
     * Sign type of traffic sign
     * 
     * Range: [0, 65535]
     */
    u16 sign_type;
    /**
     * Supplementary Sign type of traffic sign
     * 
     * Range: [0, 255]
     */
    u8 sign_type_sub;
};

/**
 */
struct CASP_me4_traffic_sign_list_S
{
    /**
     * Traffic Signs by Mobileye
     */
    struct CASP_me4_traffic_sign_S signs[CASP_ME4_MAX_NUM_TRAFFIC_SIGNS];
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
     * Range: [0, 255]
     * Unit: Elements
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
    /**
     * Traffic sign recognition is set enabled on camera
     * 
     * Range: [false, true]
     */
    bool_T tsr_enable;
};

/**
 * Failsafe signals of ME4 input feature Failsafes.
 * Currently this is a subset of the available signals like required for 'ACC function availability' feature
 * (failsafes).
 */
struct CASP_me4_common_info_S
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
     * Road type given by Mobileye
     */
    enum CASP_me4_co_road_type_E road_type;
    /**
     * Region code as given by Mobileye
     */
    enum CASP_me4_co_region_code_E region_code;
    /**
     * to indicate the side in the car where the driver and the steering wheel is located.
     */
    enum CASP_me4_co_driving_side_E driving_side;
    /**
     * is highspeed road or not
     * 
     * Range: [false, true]
     */
    bool_T is_highspeed_road;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Failsafe signals of ME4 input feature Failsafes.
 * Currently this is a subset of the available signals like required for 'ACC function availability' feature
 * (failsafes).
 */
struct CASP_me4_failsafe_S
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
     * Issued when visibility on the image is lowered such that detection of objects inside the Danger Zone (in-path
     * and next lanes up-to some level) can't be fully performed.
     */
    enum CASP_me4_co_failsafe_code_E fs_blurred_image;
    /**
     * Sun glare which disrupts the image. The sun appears over the FOE
     */
    enum CASP_me4_co_failsafe_code_E fs_low_sun;
    /**
     * Detects scenarios with  rain
     */
    enum CASP_me4_co_failsafe_code_E fs_rain;
    /**
     * Detection of fog
     */
    enum CASP_me4_co_failsafe_code_E fs_fog;
    /**
     * A strong glare due to micro scratches on the windshield
     */
    enum CASP_me4_co_failsafe_code_E fs_sun_ray;
    /**
     * We can not detect the lower edges of vehicles due to water spray aka splashes
     */
    enum CASP_me4_co_failsafe_code_E fs_splashes;
    /**
     */
    enum CASP_me4_co_failsafe_code_E fs_partial_blockage;
    /**
     */
    enum CASP_me4_co_failsafe_code_E fs_full_blockage;
    /**
     */
    enum CASP_me4_co_failsafe_code_E fs_frozen_windshield;
    /**
     */
    enum CASP_me4_co_failsafe_code_E fs_out_of_focus;
    /**
     */
    enum CASP_me4_co_failsafe_code_E fs_out_of_calib;
    /**
     * Bool if fs out of calib TSR is set
     * 
     * Range: [false, true]
     */
    bool_T fs_tsr_out_of_calib;
    /**
     * Bool if fs out of calib TSR AEB is set
     * 
     * Range: [false, true]
     */
    bool_T fs_tsr_out_of_calib_aeb;
    /**
     * Bool if fs out of calib TSR YAW is set
     * 
     * Range: [false, true]
     */
    bool_T fs_tsr_out_of_calib_yaw;
    /**
     * Bool if fs out of calib TSR Horizon is set
     * 
     * Range: [false, true]
     */
    bool_T fs_tsr_out_of_calib_horizon;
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

#endif /* I_CASP_ME4_H */
