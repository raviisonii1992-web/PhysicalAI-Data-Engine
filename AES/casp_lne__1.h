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
 * \file casp_lne.h
 * \ingroup CASP
 * \brief Lane Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_lne.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 * User:      aashraf
 * Date:      2026-09-01 13:07:20
 *
 */

#ifndef I_CASP_LNE_H
#define I_CASP_LNE_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_gen.h"
#include "casp_me4.h"

#include "mtlifloat_types.h"
#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * Array Index in Road Model Boundaries of the road boundary on left side.
 */
#define CASP_BOUNDARY_IDX_RBL (0U)

/**
 * Array Index in Road Model Boundaries of the third line on the left.
 */
#define CASP_BOUNDARY_IDX_LLL (1U)

/**
 * Array Index in Road Model Boundaries of the second line on the left.
 */
#define CASP_BOUNDARY_IDX_LL (2U)

/**
 * Array Index in Road Model Boundaries of the first line on the left.
 */
#define CASP_BOUNDARY_IDX_L (3U)

/**
 * Array Index in Road Model Boundaries of the first line on the right.
 */
#define CASP_BOUNDARY_IDX_R (4U)

/**
 * Array Index in Road Model Boundaries of the second line on the right.
 */
#define CASP_BOUNDARY_IDX_RR (5U)

/**
 * Array Index in Road Model Boundaries of the third line on the right.
 */
#define CASP_BOUNDARY_IDX_RRR (6U)

/**
 * Array Index in Road Model Boundaries of road boundary on right side.
 */
#define CASP_BOUNDARY_IDX_RBR (7U)

/**
 */
enum CASP_func_lane_usability_E
{
    /**
     */
    CASP_FLU_ALL = 0,
    /**
     */
    CASP_FLU_LONGI = 1,
    /**
     */
    CASP_FLU_LAT = 2
};

/**
 */
enum CASP_line_color_E
{
    /**
     */
    CASP_LC_UNKNOWN = 0,
    /**
     */
    CASP_LC_WHITE = 1,
    /**
     */
    CASP_LC_YELLOW = 2,
    /**
     */
    CASP_LC_BLUE = 3,
    /**
     */
    CASP_LC_RED = 4
};

/**
 */
enum CASP_line_origin_E
{
    /**
     * Line origin is not known.
     */
    CASP_LO_UNKNOWN = 0,
    /**
     * Line was output by the boundary fusion module.
     */
    CASP_LO_TRACKED = 1,
    /**
     * Line was not detected, it is created during lane splitting.
     */
    CASP_LO_SPLITTING = 2,
    /**
     * Line was output by the boundary fusion module and extended by ROMO.
     */
    CASP_LO_EXTENDED = 3,
    /**
     * Line was not output by the boundary fusion module, it is constructed by ROMO.
     */
    CASP_LO_CONSTRUCTED = 4,
    /**
     * Line is virtual based on single object
     */
    CASP_LO_SINGLEOBJVRTL = 5,
    /**
     * Line is virtual based on multiple objects
     */
    CASP_LO_MULTIOBJVRTL = 6
};

/**
 */
enum CASP_traf_info_source_E
{
    /**
     */
    CASP_TRF_SRC_MAP_DATA = 0,
    /**
     */
    CASP_TRF_SRC_FC_DATA = 1,
    /**
     */
    CASP_TRF_SRC_FUSED = 2
};

/**
 * Describes the relative position of the line regarding the host vehicle.
 */
enum CASP_boundary_position_E
{
    /**
     * Boundary is road boundary on left side.
     */
    CASP_BP_RBL = 0,
    /**
     * Boundary is the third line on the left.
     */
    CASP_BP_LLL = 1,
    /**
     * Boundary is the second line on the left.
     */
    CASP_BP_LL = 2,
    /**
     * Boundary is the first line on the left.
     */
    CASP_BP_L = 3,
    /**
     * Boundary is the first line on the right.
     */
    CASP_BP_R = 4,
    /**
     * Boundary is the second line on the right.
     */
    CASP_BP_RR = 5,
    /**
     * Boundary is the third line on the right.
     */
    CASP_BP_RRR = 6,
    /**
     * Boundary is road boundary on right side.
     */
    CASP_BP_RBR = 7,
    /**
     * Boundary position is not known or not evaluated.
     */
    CASP_BP_UNKNOWN = 8
};

/**
 */
enum CASP_lane_id_E
{
    /**
     */
    CASP_LI_UNKNOWN = 0,
    /**
     */
    CASP_LI_EGO = 1,
    /**
     */
    CASP_LI_LEFT = 2,
    /**
     */
    CASP_LI_RIGHT = 3,
    /**
     */
    CASP_LI_OUTSIDE_LEFT = 4,
    /**
     */
    CASP_LI_OUTSIDE_RIGHT = 5,
    /**
     */
    CASP_LI_OUT_OF_LONGI_DETECT_RNG = 6,
    /**
     */
    CASP_LI_FULLY_INSIDE_EGO = 7
};

/**
 * Advanced lane assignment which consider intermediate lane steps. Unknown will only used if the probabilities are
 * implausible.
 */
enum CASP_adv_lane_id_E
{
    /**
     */
    CASP_ALI_UNKNOWN = 0,
    /**
     */
    CASP_ALI_LEFTLEFT = 1,
    /**
     */
    CASP_ALI_LEFT_LEFTLEFT = 2,
    /**
     */
    CASP_ALI_LEFT = 3,
    /**
     */
    CASP_ALI_EGO_LEFT = 4,
    /**
     */
    CASP_ALI_EGO = 5,
    /**
     */
    CASP_ALI_EGO_RIGHT = 6,
    /**
     */
    CASP_ALI_RIGHT = 7,
    /**
     */
    CASP_ALI_RIGHT_RIGHTRIGHT = 8,
    /**
     */
    CASP_ALI_RIGHTRIGHT = 9
};

/**
 * Enum to mark a sign that is valid only for specific vehicles. This includes signs valid only for vehicles with
 * specific dimensions or loads
 */
enum CASP_vehicle_specification_E
{
    /**
     * Not vehicle specific
     */
    CASP_VS_NOT_VEHICLE_SPECIFIC = 0,
    /**
     * Applies to this vehicle but not to all vehicles
     */
    CASP_VS_APPLICABLE_TO_EGO = 1,
    /**
     * Does not apply to this vehicle but possibly to other vehicles
     */
    CASP_VS_NOT_APPLICABLE_TO_EGO = 2,
    /**
     * It's not known whether the sign applies to this vehicle
     */
    CASP_VS_UNKNOWN = 3
};

/**
 * Enum to mark a sign that is valid only on specific days or at specific times
 */
enum CASP_time_specifcation_E
{
    /**
     * Not time dependent.
     */
    CASP_TS_NOT_TIME_DEPENDANT = 0,
    /**
     * Applies now but not all the time
     */
    CASP_TS_APPLICABLE_NOW = 1,
    /**
     * Does not apply now but at other times
     */
    CASP_TS_NOT_APPLICABLE_NOW = 2,
    /**
     * It's not known whether the sign applies now
     */
    CASP_TS_UNKNOWN = 3
};

/**
 */
enum CASP_condition_specifcation_E
{
    /**
     */
    CASP_CS_ALWAYS = 0,
    /**
     */
    CASP_CS_ALL_CONDITIONS_APPLY = 1,
    /**
     */
    CASP_CS_CONDITION_APPLIES = 2,
    /**
     */
    CASP_CS_CONDITION_DOES_NOT_APPLY = 3,
    /**
     */
    CASP_CS_NO_CONDITION_APPLIES = 4,
    /**
     */
    CASP_CS_SIGN_NOT_VALID = 5,
    /**
     */
    CASP_CS_SNOW = 6,
    /**
     */
    CASP_CS_FOG = 7,
    /**
     */
    CASP_CS_RAIN = 8,
    /**
     */
    CASP_CS_BY_DAY = 9,
    /**
     */
    CASP_CS_BY_NIGHT = 10,
    /**
     */
    CASP_CS_TURN_DIRECTION = 11,
    /**
     */
    CASP_CS_INDESCRIBABLE = 12,
    /**
     */
    CASP_CS_UNKNOWN = 15
};

/**
 */
enum CASP_traf_confidence_E
{
    /**
     */
    CASP_TRF_LOW_CONF = 0,
    /**
     */
    CASP_TRF_MED_CONF = 1,
    /**
     */
    CASP_TRF_HIGH_CONF = 2
};

/**
 */
enum CASP_boundary_type_E
{
    /**
     */
    CASP_BT_NONE = 0,
    /**
     */
    CASP_BT_UNDECIDED = 1,
    /**
     */
    CASP_BT_SOLID = 2,
    /**
     */
    CASP_BT_ROAD_EDGE = 3,
    /**
     */
    CASP_BT_DASHED = 4,
    /**
     */
    CASP_BT_DOUBLED = 5,
    /**
     */
    CASP_BT_BOTDOTS = 6,
    /**
     */
    CASP_BT_BARRIER = 7,
    /**
     */
    CASP_BT_LEFT_SOLID_RIGHT_DASHED = 8,
    /**
     */
    CASP_BT_LEFT_DASHED_RIGHT_SOLID = 9,
    /**
     */
    CASP_BT_DASHED_BLOCKS = 10,
    /**
     */
    CASP_BT_SHADED_AREA_MARKING = 11
};

/**
 */
enum CASP_highway_exit_direct_E
{
    /**
     * direction is unknown
     */
    CASP_HED_UNKNOWN = 0,
    /**
     * exit to the left
     */
    CASP_HED_LEFT = 1,
    /**
     * exit to the right
     */
    CASP_HED_RIGHT = 2,
    /**
     * exit goes straight
     */
    CASP_HED_STRAIGHT = 3
};

/**
 */
enum CASP_intersection_type_E
{
    /**
     * crossing type is unknown
     */
    CASP_IT_UNKNOWN = 0,
    /**
     * crossing where the ego has to give way
     */
    CASP_IT_CROSSING_GIVE_WAY = 1,
    /**
     * crossing where the ego has right of way
     */
    CASP_IT_CROSSING_RIGHT_OF_WAY = 2,
    /**
     * crossing where ego has to stop
     */
    CASP_IT_CROSSING_STOP = 3,
    /**
     * a roundabout is ahead
     */
    CASP_IT_ROUNDABOUT = 4,
    /**
     * a pedestrian crossing is ahead
     */
    CASP_IT_PEDESTRIAN_CROSSING = 5,
    /**
     */
    CASP_IT_CROSSING_T_JUNCTION = 6,
    /**
     */
    CASP_IT_CROSSING_X_JUNCTION = 7,
    /**
     */
    CASP_IT_TOLL_BOOTH = 8
};

/**
 */
enum CASP_highway_exit_location_E
{
    /**
     */
    CASP_HEL_UNKNOWN = 0,
    /**
     */
    CASP_HEL_NO_EXIT = 1,
    /**
     */
    CASP_HEL_EXIT_RIGHT = 2,
    /**
     */
    CASP_HEL_EXIT_LEFT = 3,
    /**
     */
    CASP_HEL_EXIST_ON_BOTH_SIDES = 4
};

/**
 */
enum CASP_lane_quality_E
{
    /**
     */
    CASP_LQ_NOT_AVAILABLE = 0,
    /**
     */
    CASP_LQ_LOW_QUALITY = 1,
    /**
     */
    CASP_LQ_PREDICTION = 2,
    /**
     */
    CASP_LQ_DETECTED = 3,
    /**
     */
    CASP_LQ_VIRTUAL = 4
};

/**
 */
enum CASP_faster_lane_side_E
{
    /**
     * Faster lane (overtake lane) is not available.
     */
    CASP_FLS_UNDEFINED = 0,
    /**
     * Faster lane (overtake lane) is on the left.
     */
    CASP_FLS_LEFT = 1,
    /**
     * Faster lane (overtake lane) is on the right.
     */
    CASP_FLS_RIGHT = 2,
    /**
     * In case both sides can be used to overtake.
     */
    CASP_FLS_BOTH = 3
};

/**
 */
enum CASP_map_hor_road_type_E
{
    /**
     */
    CASP_MHRT_UNKNOWN = 0,
    /**
     */
    CASP_MHRT_INTERSTATE_HIGHWAY = 1,
    /**
     */
    CASP_MHRT_STATE_HIGHWAY = 2,
    /**
     */
    CASP_MHRT_INTERCITY_ROAD = 3,
    /**
     */
    CASP_MHRT_URBAN_ROAD = 4,
    /**
     */
    CASP_MHRT_CITY_ROAD = 5,
    /**
     */
    CASP_MHRT_RURAL_ROAD = 6
};

/**
 */
enum CASP_adj_lane_type_E
{
    /**
     * Unrecognized
     */
    CASP_ALT_UNKNOWN = 0,
    /**
     * Overtaking or Passing Lane
     */
    CASP_ALT_FAST_LANE = 1,
    /**
     * Not a Fast Lane, but still usable
     */
    CASP_ALT_TRAVEL_LANE = 2,
    /**
     * Highway Exit
     */
    CASP_ALT_HIGHWAY_EXIT = 3,
    /**
     * Emergency Lane
     */
    CASP_ALT_EMERGENCY_LANE = 4,
    /**
     * Oncoming Lane
     */
    CASP_ALT_ONCOMING_LANE = 5
};

/**
 */
enum CASP_lane_type_E
{
    /**
     */
    CASP_LT_VIRTUAL_SHOULDER = 0,
    /**
     */
    CASP_LT_NORMAL = 1,
    /**
     */
    CASP_LT_EXIT = 2,
    /**
     */
    CASP_LT_ENTRY = 3,
    /**
     */
    CASP_LT_AUXILIARY = 4,
    /**
     */
    CASP_LT_EMERGENCY = 5,
    /**
     */
    CASP_LT_RESTRICTED_NOT_USABLE = 6,
    /**
     */
    CASP_LT_RESTRICTED_USABLE = 7,
    /**
     * High-occupancy vehicle lane (car pool lane)
     */
    CASP_LT_HOV = 8,
    /**
     */
    CASP_LT_EXPRESS = 9,
    /**
     */
    CASP_LT_REVERSIBLE = 10,
    /**
     */
    CASP_LT_SLOW = 11,
    /**
     */
    CASP_LT_DRIVABLE_SHOULDER = 12,
    /**
     */
    CASP_LT_TURN_OR_SUICIDE = 13,
    /**
     */
    CASP_LT_RESERVED = 14,
    /**
     */
    CASP_LT_UNKOWN = 15
};

/**
 * Type of the host lane.
 */
enum CASP_host_lane_type_E
{
    /**
     * Unknown host lane type
     */
    CASP_HLT_UNKNOWN = 0,
    /**
     * Highway Entry
     */
    CASP_HLT_HIGHWAY_ENTRY = 1,
    /**
     * Highway Exit
     */
    CASP_HLT_HIGHWAY_EXIT = 2,
    /**
     * Emergency Lane
     */
    CASP_HLT_EMERGENCY_LANE = 3
};

/**
 */
enum CASP_lane_index_accuracy_E
{
    /**
     * Unknown accuracy
     */
    CASP_LIA_UNKNOWN = 0,
    /**
     * Exact position defined
     */
    CASP_LIA_EXACT = 1,
    /**
     * Position not 100% clear, position could also be on the left lane
     */
    CASP_LIA_UNSURE_L1 = 2,
    /**
     * Position not 100% clear, position could also be on the right lane
     */
    CASP_LIA_UNSURE_R1 = 3,
    /**
     * Position not 100% clear, position could also be on the left or right lane
     */
    CASP_LIA_UNSURE_LR1 = 4
};

/**
 */
enum CASP_road_classification_E
{
    /**
     * Unknown.
     */
    CASP_RC_UNKNOWN = 0,
    /**
     * Freeway or Controlled Access road that is not a slip road/ramp.
     * ("Controlled Access" means that the road looks like a freeway (grade separated crossings, physical center
     * divider, motor vehicle only), not necessarily that the road is legally defined as a freeway. Note that different
     * map makers may use a different wording for this signal.)
     */
    CASP_RC_CONTROLLED_ACCESS = 1,
    /**
     * Multiple Carriageway or Multiply Digitized Road.
     */
    CASP_RC_MULTIPLY_DIGITIZED = 2,
    /**
     * Single Carriageway (default).
     */
    CASP_RC_SINGLE_CARRIAGEWAY = 3,
    /**
     * Roundabout.
     */
    CASP_RC_ROUNDABOUT = 4,
    /**
     * Traffic Square/Special Traffic Figure.
     */
    CASP_RC_STF = 5,
    /**
     * This value is Reserved in the adasis protocol and not defined .
     */
    CASP_RC_RESERVED_6 = 6,
    /**
     * This value is Reserved in the adasis protocol and not defined .
     */
    CASP_RC_RESERVED_7 = 7,
    /**
     * Parallel Road (as special type of a slip road/ramp).
     */
    CASP_RC_PARALLEL_ROAD = 8,
    /**
     * Slip Road/Ramp on a Freeway or Controlled Access road.
     */
    CASP_RC_RAMP_CONTROLLED_ACCESS = 9,
    /**
     * Slip Road/Ramp (not on a Freeway or Controlled Access road).
     */
    CASP_RC_RAMP_NO_CONTROLLED_ACCESS = 10,
    /**
     * Service Road or Frontage Road.
     */
    CASP_RC_FRONTAGE_ROAD = 11,
    /**
     * Service Access and segment to a Service of facility types of Open Parking Area, Parking Garage, and Park & Ride.
     */
    CASP_RC_SERVICE_ACCESS_PARKING = 12,
    /**
     * Service Access and segment to a Service without an associated parking facility type.
     */
    CASP_RC_SERVICE_ACCESS = 13,
    /**
     * Pedestrians only.
     */
    CASP_RC_PEDESTRIANS = 14,
    /**
     * Form of way not available
     */
    CASP_RC_NA = 15
};

/**
 */
enum CASP_road_seg_lane_type_E
{
    /**
     * Standard lane type
     */
    CASP_RSLT_NORMAL = 0,
    /**
     * New lane opening up (without traffic from another road)
     */
    CASP_RSLT_NEW = 1,
    /**
     * Merge lane type (lane can have traffic from another road)
     */
    CASP_RSLT_MERGE = 2,
    /**
     * Unmarked merge lane type (two lanes merging into one without lane markers)
     */
    CASP_RSLT_UMERGE = 3,
    /**
     * Lane was split into two (or more) lanes
     */
    CASP_RSLT_SPLIT = 4,
    /**
     */
    CASP_RSLT_ENTRY = 5
};

/**
 */
struct CASP_speed_limit_info_S
{
    /**
     * Start position of the speed limit (end position will be defined by next start in the list it is used in).
     * 
     * Range: [0, (2^32)-1]
     */
    u32 speed_limit_start;
    /**
     * This value represents the speedlimit value
     * 
     * Range: [0, 255U]
     */
    u8 speed_limit;
    /**
     * This field marks a SL that is valid only for specific vehicles. This includes signs valid only for vehicles with
     * specific dimensions or loads
     */
    enum CASP_vehicle_specification_E vehicle_specific;
    /**
     * This enum marks a SL that is valid only on specific days or at specific times
     */
    enum CASP_time_specifcation_E time_specific;
    /**
     * This enum describes other conditions and dependencies which this SL is subject to time and vehicle type/load
     * dependencies are not taken into account here.
     */
    enum CASP_condition_specifcation_E condition;
    /**
     * This value indicates the validity of the speedlimit
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 */
struct CASP_speed_limit_S
{
    /**
     * start distance for speed limit (end will be defined by start of next speed limit in the list).
     * 
     * Note: previously called 'offset_pos_start_cm'. No change in behavior, only the name was changed to make it clear
     * that this is a longitudinal distance, not a "position".
     * 
     * Range: [0, 1000000]
     * Unit: cm
     */
    u32 offset_dist_start_cm;
    /**
     * Lateral distance of the speed limit.
     * 
     * Negative values represent speed limits on the right side.
     * 
     * Note: previously called 'y_pos_cm'. No change in behavior, only the name was changed to make it clear that this
     * is a lateral distance, not a "position".
     * 
     * Range: [-32768, 32767]
     * Unit: Centimeters
     */
    si16 y_dist_cm;
    /**
     * Unique ID of the speed limit
     */
    u8 id;
    /**
     * The speed limit. The following values have specific meaning:
     * 255 : Unavailable
     * 254: Unlimited Speed
     * 253: Unknown
     * This value is unitless. Unit is defined by the element 'speed_unit' (km/h or miles/h).
     * 
     * Range: [0, 255]
     */
    u8 speed_limit;
    /**
     * Unit of 'speed_limit'.
     */
    enum CASP_speed_unit_E speed_unit;
    /**
     * Confidence of speed limit based on fusion
     */
    enum CASP_traf_confidence_E speed_limit_existence_conf;
    /**
     * Source of speed limit classification
     */
    enum CASP_traf_info_source_E sign_source;
    /**
     * This field marks a SL that is valid only for specific vehicles. This includes signs valid only for vehicles with
     * specific dimensions or loads
     */
    enum CASP_vehicle_specification_E vehicle_specific;
    /**
     * This enum marks a SL that is valid only on specific days or at specific times
     */
    enum CASP_time_specifcation_E time_specific;
    /**
     * This enum describes other conditions and dependencies which this SL is subject to time and vehicle type/load
     * dependencies are not taken into account here.
     */
    enum CASP_condition_specifcation_E condition;
};

/**
 */
struct CASP_curve_S
{
    /**
     * Curvature of the curve in 1/m
     * 
     * Range: [-1.F, 1.F]
     */
    f32 curvature;
    /**
     * Distance to the start of the curve
     * 
     * Value 0 for curve end shall be used to identify no curve segment exists
     * 
     * Range: [0, 3000]
     * Unit: Meter
     */
    u16 curve_start_m;
    /**
     * Distance to the end of the curve
     * 
     * Value 0 as curve end shall be used to identify no curve segment exists
     * 
     * Range: [0, 4000]
     * Unit: Meter
     */
    u16 curve_end_m;
};

/**
 */
struct CASP_highway_exit_S
{
    /**
     * Distance to the start of the curve
     * 
     * Unit: Complex
     */
    struct CASP_curve_S curve;
    /**
     * Speed limit perceived from the highway exit ramp
     */
    struct CASP_speed_limit_S speed_limit_data;
    /**
     * Distance to the start of a highway exit
     * 
     * Range: [0, 5000]
     * Unit: Meter
     */
    u16 exit_start_m;
    /**
     * Direction of the highway exit: left-right
     */
    enum CASP_highway_exit_direct_E exit_direction;
    /**
     * TRUE if the highway exit is part of the calculated route
     */
    bool_T is_calculated_route;
};

/**
 * Speed limit to be used for far field map information.
 */
struct CASP_iacc_speed_limit_S
{
    /**
     * Distance of the speed limit in meter
     * 
     * Range: [0, 3000]
     */
    u16 speed_limit_distance_m;
    /**
     * Speed limit value. Maxiumum value corresponds to no speed limit.
     * 
     * Range: [0, 65535]
     * Unit: cmps
     */
    u16 speed_limit_cmps;
};

/**
 */
struct CASP_intersection_S
{
    /**
     * Average curvature radius if there is a roundabout ahead in MPP
     */
    struct CASP_curve_S roundabout_curve;
    /**
     * Distance to the start of an intersection
     * 
     * Range: [0, 5000]
     * Unit: Meter
     */
    u16 intersection_start_m;
    /**
     * ENUM for the type of intersection ahead
     */
    enum CASP_intersection_type_E intersection_ahead_type;
};

/**
 */
struct CASP_boundary_S
{
    /**
     * coefficients of 3rd degree polynomial, with p(x) = a*x^3 + b*x^2 + c*x + d.
     */
    struct MTLI_cubic_polynomial_f32_S polynomial;
    /**
     * the detected as well as extrapolated Unit: Meters Range: 0 - tbd
     * 
     * Range: [0, 255]
     */
    u8 detect_end_m;
    /**
     * Unit: Meters Range: 0 - tbd
     * 
     * Range: [0, 255]
     */
    u8 detect_start_m;
    /**
     * TODO Unit: Percent Range: 0 - 100
     * 
     * Range: [0, 255]
     */
    u8 existence_prob_pcnt;
    /**
     * Range: [0, tbd] Unit: Meters
     * 
     * Range: [0, 255]
     */
    u8 unextended_detect_end_m;
    /**
     * 
     * Range: [0, 255]
     */
    u8 line_width_cm;
    /**
     */
    enum CASP_line_color_E color;
    /**
     * Define for which function the lane boundary would be used for.
     */
    enum CASP_func_lane_usability_E func_lane_usability;
    /**
     */
    enum CASP_line_origin_E origin;
    /**
     */
    enum CASP_boundary_position_E position;
    /**
     * TODO
     */
    enum CASP_lane_quality_E quality;
    /**
     * TODO
     */
    enum CASP_boundary_type_E type;
};

/**
 */
struct CASP_gen_lane_boundaries_S
{
    /**
     * Detected road lines and boundaries (unsorted)
     * Array filled from beginning, count parameter indicates number of filled elements (all valid elements get for
     * CASP_boundary_type_E type != CASP_BT_NONE
     */
    struct CASP_boundary_S boundaries[CASP_EMOD_MAX_NUM_LINES];
    /**
     * Represents the point in time when the associated information item was created. Unit: Microseconds Range: 0 -
     * 2^32
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Number of elements filled in array
     * 
     * Range: [0, 65535]
     * Unit: Elements
     */
    u16 count;
    /**
     * Type of road, the driver is driving on, e.g. highway, city, ...
     */
    enum CASP_road_type_E road_type;
    /**
     * Construction area detected on the street right, left or both
     */
    enum CASP_me4_constr_area_loc_E construction_area;
    /**
     * Location of the highway exit with respect to the highway (exit on the right side of the highway, on the left
     * side or if there is a split)
     */
    enum CASP_highway_exit_location_E highway_exit_location;
    /**
     * Detection range considering medium quality lanes (relevant for function availability).
     * 
     * Range: [0, 255]
     * Unit: Meter
     */
    u8 unext_det_range_med_quality_m;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect. Unit: Abstract Range: 0 - 1
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 */
struct CASP_speed_limit_list_S
{
    /**
     * Array of speed limits. Index 0 should be current active speed limit, index 1 the one after and so on.
     */
    struct CASP_speed_limit_S speed_limit_list[CASP_TI_MAX_SPEED_LIMITS];
    /**
     * number of available speed limits
     * 
     * Range: [0, 255]
     */
    u8 num_speed_limits;
    /**
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_road_event_list_S
{
    /**
     * List of curves ahead
     */
    struct CASP_curve_S curves_ahead[CASP_NUM_MAX_CURVES];
    /**
     * Information about the next highway exit
     */
    struct CASP_highway_exit_S highway_exit_ahead;
    /**
     * Information about the next intersection
     */
    struct CASP_intersection_S intersection_ahead;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Number of curves ahead
     * 
     * Range: [0, 3]
     */
    u8 curve_count;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Flag indicating that the map has been reset in the last update.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T reset_flag;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Provides logical information about a road segment, split into several lanes
 */
struct CASP_road_segment_S
{
    /**
     * distance to the end of the road segment
     */
    u16 dist_to_end_m;
    /**
     * lane type
     */
    enum CASP_road_seg_lane_type_E lane_type[CASP_NUM_LANES_PER_ROAD_SEG];
    /**
     * lane ID mark the transition from one segment to the next segment
     */
    u8 lane_id[CASP_NUM_LANES_PER_ROAD_SEG];
    /**
     * lane navigation information, FALSE - not on the path, TRUE on the path
     */
    bool_T lane_navi[CASP_NUM_LANES_PER_ROAD_SEG];
    /**
     * number of lanes of the road segment
     */
    u8 lane_num;
};

/**
 * Provides logical information about several road segments
 */
struct CASP_road_segments_info_S
{
    /**
     */
    struct CASP_road_segment_S segments[CASP_NUM_ROAD_SEG];
    /**
     * contain length of ego lane. If end not given set to U16_MAX
     * 
     * Unit: m
     */
    u16 ego_lane_len_m;
    /**
     * define how long the route can be determined successfully(to signal for driver has to overtake), if larger as
     * known set to U16_MAX
     * 
     * Unit: m
     */
    u16 route_horizon_end_m;
    /**
     * distances from the last given segment till the point the navigation route splits
     * 
     * Unit: m
     */
    u16 last_seg_lane_navi_dist_m;
    /**
     * number of road segments
     */
    u8 road_seg_num;
    /**
     * index in which lane the ego vehicle is located
     */
    u8 ego_lane_idx;
    /**
     * define index of lane from the last given segment which is used as goal reference for navigation route split
     * point, idx = 255, deactivates this information
     */
    u8 last_seg_lane_navi_idx;
    /**
     * number of required lane changes to archieve the goal lane in the point navigation route split
     */
    si8 last_seg_lane_navi_req_lc;
    /**
     */
    enum CASP_lane_index_accuracy_E ego_lane_idx_accuracy;
};

/**
 */
struct CASP_tracked_boundary_S
{
    /**
     * coefficients of 3rd degree polynomial, with p(x) = a*x^3 + b*x^2 + c*x + d.
     */
    struct MTLI_cubic_polynomial_f32_S polynomial;
    /**
     * Start distance of the tracked polynomial (further away from the vehicle) relative to the rear axle. Typically a
     * negative value.
     * 
     * Range: [-250, 5]
     */
    si16 start_m;
    /**
     * End position of the tracked polynomial (closer to the vehicle) relative to the rear axle. Typically 0 or
     * slightly positive value.
     * 
     * Range: [-100, 5]
     */
    si16 end_m;
};

/**
 */
struct CASP_road_model_S
{
    /**
     */
    struct CASP_road_event_list_S road_event_list;
    /**
     * Road lines and boundaries referring to ego vehicle.
     * Array index indicate the position of the boundary referring defined macros, valid element indicated on
     * CASP_boundary_type_E type != CASP_BT_NONE.
     */
    struct CASP_boundary_S boundaries[CASP_EMEN_MAX_NUM_BOUNDARIES];
    /**
     * Tracked boundaries behind the ego (tracked based on percepted boundaries from the front).
     * Available for Left-Left, Left, Right and Right-Right boundaries.
     */
    struct CASP_tracked_boundary_S tracked_boundaries[4];
    /**
     * List of assigned speed limits per lane.
     * This is an array of speed limit lists -> each array element will give the speed limit for a certain lane.
     * The array indices are defined by values of CASP_boundary_array_index_E (from left-left to right-right).
     */
    struct CASP_speed_limit_list_S speed_limits_per_lane[CASP_TI_MAX_NUM_LANES];
    /**
     * Logical information about lanes on the road segments on the ego path.
     */
    struct CASP_road_segments_info_S road_segments;
    /**
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Stable (=strongly filtered) width of the ego lane.
     * 
     * Range: [0U, 500U]
     */
    u16 stable_ego_lane_width_cm;
    /**
     * Provides the immediate, cycle-by-cycle distance between the left and right lane boundaries.
     * 
     * Range: [0, 1000]
     */
    u16 current_ego_lane_width_cm;
    /**
     * ego lane detection range
     * 
     * Range: [0, 255]
     */
    u8 egolane_detect_range_m;
    /**
     * unextended detection range
     * 
     * Range: [0, 255]
     */
    u8 unextended_detect_range_m;
    /**
     * detection range considering medium quality lanes (relevant for function availability)
     * 
     * Range: [0, 255]
     */
    u8 unext_det_range_med_quality_m;
    /**
     * Generic update counter. To be increased by 1 each cycle.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Number of lanes on the ego left side. If zero, ego is on the left most lane.
     */
    u8 num_lanes_on_left_side;
    /**
     * Number of lanes on the ego right side. If zero, ego is on the right most lane.
     */
    u8 num_lanes_on_right_side;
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
     * Type of adjacent lane on the left of the ego lane.
     */
    enum CASP_adj_lane_type_E adj_lane_type_left;
    /**
     * Type of adjacent lane on the right of the ego lane.
     */
    enum CASP_adj_lane_type_E adj_lane_type_right;
    /**
     * Type of the host lane.
     */
    enum CASP_host_lane_type_E host_lane_type;
    /**
     * Type of the road.
     */
    enum CASP_road_type_E road_type;
    /**
     * Classification of the road which is currently present (from map)
     */
    enum CASP_road_classification_E road_class;
    /**
     * Flag indicates whether the vehicle is currently on a ramp for a highway entry or not, to be used by the pACC
     * feature
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_on_highway_entry_ramp;
    /**
     * TRUE if ego is on the current slowest lane according to the driving side
     * N.B. Flag to be consumed by TRAC for the Highway exit and intersection (X Junction) UCs.
     * 
     * Range: [false, true]
     */
    bool_T is_ego_on_slow_lane;
    /**
     * TRUE if the current ramp is a highway entry ramp
     * 
     * Range: [false, true]
     */
    bool_T is_highway_entry;
    /**
     * TRUE if the stable lane width has expired due to long distance or duration without reliable boundaries.
     */
    bool_T is_stable_ego_lane_width_expired;
    /**
     * 
     * Range: [false, true]
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_LNE_H */
