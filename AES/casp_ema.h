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
 * \file casp_ema.h
 * \ingroup CASP
 * \brief External digital map definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_ema.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 * User:      aharbi
 * Date:      2026-03-18 15:03:39
 *
 */

#ifndef I_CASP_EMA_H
#define I_CASP_EMA_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_gen.h"
#include "casp_lne.h"

#include "gl2dfloat_types.h"
#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
enum CASP_map_horizon_country_E
{
    /**
     */
    CASP_MHC_UNKNOWN = 0,
    /**
     */
    CASP_MHC_ANDORRA = 20,
    /**
     */
    CASP_MHC_AUSTRALIA = 36,
    /**
     */
    CASP_MHC_AUSTRIA = 40,
    /**
     */
    CASP_MHC_BAHRAIN = 48,
    /**
     */
    CASP_MHC_BELGIUM = 56,
    /**
     */
    CASP_MHC_BRAZIL = 76,
    /**
     */
    CASP_MHC_CANADA = 124,
    /**
     * Note: This country is not available with ADASIS v2 protocol.
     */
    CASP_MHC_CHINA = 156,
    /**
     */
    CASP_MHC_TAIWAN = 158,
    /**
     */
    CASP_MHC_CZECH_REPUBLIC = 203,
    /**
     */
    CASP_MHC_DENMARK = 208,
    /**
     */
    CASP_MHC_FRANCE = 250,
    /**
     */
    CASP_MHC_FINLAND = 246,
    /**
     */
    CASP_MHC_GERMANY = 276,
    /**
     */
    CASP_MHC_VATICAN_CITY = 336,
    /**
     */
    CASP_MHC_IRELAND = 372,
    /**
     */
    CASP_MHC_ITALY = 380,
    /**
     * Note: This country is not available with ADASIS v2 protocol.
     */
    CASP_MHC_JAPAN = 392,
    /**
     */
    CASP_MHC_KUWAIT = 414,
    /**
     */
    CASP_MHC_LIECHTENSTEIN = 438,
    /**
     */
    CASP_MHC_LUXEMBOURG = 442,
    /**
     */
    CASP_MHC_MONACO = 492,
    /**
     */
    CASP_MHC_NETHERLANDS = 528,
    /**
     */
    CASP_MHC_NORWAY = 578,
    /**
     */
    CASP_MHC_OMAN = 512,
    /**
     */
    CASP_MHC_PORTUGAL = 620,
    /**
     */
    CASP_MHC_SAN_MARINO = 674,
    /**
     */
    CASP_MHC_SAUDI_ARABIA = 682,
    /**
     */
    CASP_MHC_SINGAPORE = 702,
    /**
     */
    CASP_MHC_SLOVAK_REPUBLIC = 703,
    /**
     */
    CASP_MHC_SOUTH_AFRICA = 710,
    /**
     */
    CASP_MHC_SPAIN = 724,
    /**
     */
    CASP_MHC_SWEDEN = 752,
    /**
     */
    CASP_MHC_SWITZERLAND = 756,
    /**
     */
    CASP_MHC_UNITED_ARAB_EMIRATES = 784,
    /**
     */
    CASP_MHC_UK = 826,
    /**
     */
    CASP_MHC_US = 840
};

/**
 * This enum provides sign types based on the 
 * Convention on Road Signs and Signals, Vienna, 1968
 */
enum CASP_traffic_signs_type_E
{
    /**
     * UN SignId (Aa,32a)
     */
    CASP_TST_DANGER = 0,
    /**
     * UN SignId (Da,2a)
     */
    CASP_TST_PASS_LEFT_SIDE = 2,
    /**
     * UN SignId (Da,2a)
     */
    CASP_TST_PASS_RIGHT_SIDE = 3,
    /**
     * UN SignId (Aa,15a)
     */
    CASP_TST_DOMESTIC_ANIMALS_CROSSING = 4,
    /**
     * UN SignId (Aa,15b)
     */
    CASP_TST_WILD_ANIMALS_CROSSING = 5,
    /**
     * UN SignId (Aa,16a)
     */
    CASP_TST_ROAD_WORKS = 6,
    /**
     * UN SignId (Ea,17a)
     */
    CASP_TST_RESIDENTIAL_AREA = 7,
    /**
     * UN SignId (Ea,17b)
     */
    CASP_TST_END_OF_RESIDENTIAL_AREA = 8,
    /**
     * UN SignId (A1,b)
     */
    CASP_TST_RIGHT_BEND = 9,
    /**
     * UN SignId (A1,a)
     */
    CASP_TST_LEFT_BEND = 10,
    /**
     * UN SignId (A1,d)
     */
    CASP_TST_DOUBLE_BEND_RIGHT_FIRST = 13,
    /**
     * UN SignId (A1,c)
     */
    CASP_TST_DOUBLE_BEND_LEFT_FIRST = 14,
    /**
     * UN SignId (Ca,13b)
     */
    CASP_TST_OVERTAKING_BY_GOODS_VEHICLES_PROHIBITED = 20,
    /**
     * UN SignId (Ca,17d)
     */
    CASP_TST_END_OF_PROHIBITION_ON_GOODS_VEHICLES_OVERTAKING = 21,
    /**
     * UN SignId (Ea,11a)
     */
    CASP_TST_TUNNEL = 24,
    /**
     * UN SignId (A6)
     */
    CASP_TST_RIVER_BANK = 29,
    /**
     * UN SignId (A6 reversed)
     */
    CASP_TST_RIVER_BANK_LEFT = 30,
    /**
     * UN SignId (Aa,17a)
     */
    CASP_TST_LIGHT_SIGNALS = 31,
    /**
     * UN SignId (Ba,1a)
     */
    CASP_TST_GIVE_WAY = 32,
    /**
     * UN SignId (Ba,2a)
     */
    CASP_TST_STOP = 33,
    /**
     * UN SignId (Ba,3a)
     */
    CASP_TST_PRIORITY_ROAD = 34,
    /**
     * UN SignId (Aa,18a)
     */
    CASP_TST_INTERSECTION = 35,
    /**
     * UN SignId (Aa,19a)
     */
    CASP_TST_INTERSECTION_WITH_MINOR_ROAD = 36,
    /**
     * UN SignId (Da,1a)
     */
    CASP_TST_DIRECTION_TO_THE_RIGHT = 38,
    /**
     * UN SignId (Da,1a) reversed
     */
    CASP_TST_DIRECTION_TO_THE_LEFT = 39,
    /**
     * UN SignId (A4,a)
     */
    CASP_TST_CARRIAGEWAY_NARROWS = 40,
    /**
     * UN SignId (A4,b reversed)
     */
    CASP_TST_CARRIAGEWAY_NARROWS_RIGHT = 41,
    /**
     * UN SignId (A4,b)
     */
    CASP_TST_CARRIAGEWAY_NARROWS_LEFT = 42,
    /**
     * UN SignId (G,12a) reversed
     */
    CASP_TST_LANE_MERGE_LEFT = 43,
    /**
     * UN SignId (G,12a)
     */
    CASP_TST_LANE_MERGE_RIGHT = 44,
    /**
     * UN SignId (Ca,13a)
     */
    CASP_TST_OVERTAKING_PROHIBITED = 46,
    /**
     * UN SignId (Ca,17c)
     */
    CASP_TST_END_OF_PROHIBITION_ON_OVERTAKING = 47,
    /**
     * UN SignId (Aa,12a)
     */
    CASP_TST_PEDESTRIAN_CROSSING = 51,
    /**
     * UN SignId (Aa,13a)
     */
    CASP_TST_CHILDREN = 52,
    /**
     * UN SignId (Aa,14a)
     */
    CASP_TST_CYCLISTS = 54,
    /**
     * UN SignId (Aa,23a)
     */
    CASP_TST_TWO_WAY_TRAFFIC = 55,
    /**
     * UN SignId (Aa,25a)
     */
    CASP_TST_LEVEL_CROSSINGS_WITH_GATES = 56,
    /**
     * UN SignId (Aa,26a)
     */
    CASP_TST_LEVEL_CROSSINGS_WITHOUT_GATES = 57,
    /**
     * UN SignId (Aa,28a)
     */
    CASP_TST_RAILWAY_CROSSING = 58,
    /**
     * UN SignId (Aa,27a)
     */
    CASP_TST_TRAMWAY = 59,
    /**
     * UN SignId (Aa,11a)
     */
    CASP_TST_FALLING_ROCKS_LEFT = 61,
    /**
     * UN SignId (Aa,11a)
     */
    CASP_TST_FALLING_ROCKS_RIGHT = 62,
    /**
     * UN SignId (A,9)
     */
    CASP_TST_SLIPPERY_ROAD = 66,
    /**
     * UN SignId (A,3)
     */
    CASP_TST_STEEP_ASCENT = 67,
    /**
     * UN SignId (A,2)
     */
    CASP_TST_STEEP_DESCENT = 68,
    /**
     * UN SignId (A,7a)
     */
    CASP_TST_UNEVEN_ROAD = 69,
    /**
     * UN SignId (A,7b)
     */
    CASP_TST_HUMP = 70,
    /**
     * UN SignId (A,7b)
     */
    CASP_TST_DIP = 71,
    /**
     * UN SignId (Aa,24a)
     */
    CASP_TST_TRAFFIC_CONGESTION = 75,
    /**
     * UN SignId (Ea,7a)
     */
    CASP_TST_BEGINNING_OF_BUILT_UP_AREA = 77,
    /**
     * UN SignId (Ca,17a)
     */
    CASP_TST_END_OF_ALL_PROHIBITIONS = 79,
    /**
     * UN SignId (Ba,6a)
     */
    CASP_TST_PRIORITY_OVER_ONCOMING_TRAFFIC = 81,
    /**
     * UN SignId (Ba,5a)
     */
    CASP_TST_PRIORITY_FOR_ONCOMING_TRAFFIC = 82,
    /**
     * UN SignId (Ea,8a)
     */
    CASP_TST_END_OF_BUILT_UP_AREA = 83,
    /**
     * UN SignId (Ca,14a)
     */
    CASP_TST_SPEED_LIMIT = 87,
    /**
     * UN SignId (Ca,17b)
     */
    CASP_TST_END_OF_SPEED_LIMIT = 88,
    /**
     * Traffic sign type for toll booth (not part of original ADASIS protocol).
     */
    CASP_TST_TOLL_BOOTH = 250,
    /**
     * ! Railroad crossing location
     */
    CASP_TST_RAILROAD_CROSSING = 251,
    /**
     * ! Zebra/Pedestrian crossing location
     */
    CASP_TST_ZEBRA_CROSSING = 252,
    /**
     * ! Speed Bump location
     */
    CASP_TST_SPEED_BUMP = 253,
    /**
     * ! Location of Actual Traffic Lights
     */
    CASP_TST_TRAFFIC_LIGHT = 254
};

/**
 */
enum CASP_sign_location_E
{
    /**
     * The sign location is unknown.
     */
    CASP_SL_UNKNOWN = 0,
    /**
     * The sign is located at the right side of the road.
     */
    CASP_SL_ON_RIGHT = 1,
    /**
     * The sign is located at the left side of the road.
     */
    CASP_SL_ON_LEFT = 2,
    /**
     * The sign is located at the right side of the road
     * .
     */
    CASP_SL_ABOVE = 3,
    /**
     * The sign is on the road surface.
     */
    CASP_SL_ON_SURFACE = 4,
    /**
     * The sign is not physically located at this position but is applicable here.
     * A sign may be physically located at a position different from the position it applies to.
     */
    CASP_SL_NOT_HERE = 5,
    /**
     * The stretch of road that a sign applies to ends at this position
     */
    CASP_SL_END_OF_EXTENT = 6,
    /**
     */
    CASP_SL_NA = 7
};

/**
 * ! Number of Lanes for driving direction enumeration.
 */
enum CASP_lanes_driving_dir_E
{
    /**
     * No lanes in indicated direction.
     */
    CASP_LDD_DRIVING_0 = 0,
    /**
     * Lanes in indicated direction - 1.
     */
    CASP_LDD_DRIVING_1 = 1,
    /**
     * Lanes in indicated direction - 2.
     */
    CASP_LDD_DRIVING_2 = 2,
    /**
     * Lanes in indicated direction - 3.
     */
    CASP_LDD_DRIVING_3 = 3,
    /**
     * Lanes in indicated direction - 4.
     */
    CASP_LDD_DRIVING_4 = 4,
    /**
     * Lanes in indicated direction - 5.
     */
    CASP_LDD_DRIVING_5 = 5,
    /**
     * Lanes in indicated direction - 6 or more.
     */
    CASP_LDD_DRIVING_6_PLUS = 6,
    /**
     * ! Unknown number of lanes.
     */
    CASP_LDD_DRIVING_UNKNOWN = 7
};

/**
 * ENUM for classification of the stub; only valid to be given for the output. Shall be set to "UNKNOWN = 4" for the
 * input.
 */
enum CASP_stub_classification_E
{
    /**
     * Stub is classified as highway entry
     */
    CASP_SC_HIGHWAYENTRY = 0,
    /**
     * Stub is classified as highway exit
     */
    CASP_SC_HIGHWAYEXIT = 1,
    /**
     * Stub is classified as intersection
     */
    CASP_SC_INTERSECTION = 2,
    /**
     * Stub is classified as roundabout
     */
    CASP_SC_ROUNDABOUT = 3,
    /**
     * Stub is classified as unknown
     */
    CASP_SC_UNKNOWN = 4
};

/**
 * ! Number of Lanes for opposite direction enumeration.
 */
enum CASP_lanes_opposite_dir_E
{
    /**
     * No lanes in opposite direction.
     */
    CASP_LDD_OPPOSITE_0 = 0,
    /**
     * Lanes in opposite direction - 1.
     */
    CASP_LDD_OPPOSITE_1 = 1,
    /**
     * Lanes in opposite direction - 2 or more.
     */
    CASP_LDD_OPPOSITE_2_PLUS = 2,
    /**
     * Unknown number of lanes.
     */
    CASP_LDD_OPPOSITE_UNKNOWN = 3
};

/**
 */
enum CASP_reconstructor_bool_E
{
    /**
     * False.
     */
    CASP_DM_false = 0,
    /**
     * True.
     */
    CASP_DM_true = 1,
    /**
     * Boolean value is unknown.
     */
    CASP_DM_unknown = 2,
    /**
     * Boolean value is invalid.
     */
    CASP_DM_invalid = 3
};

/**
 */
struct CASP_trafficsign_info_S
{
    /**
     * Describes the offset of the current traffic sign along the path starting form the vehicle position in meter.
     * 
     * Range: [0, U16_MAX]
     */
    u16 offset_m;
    /**
     * This field indicates sign specific values with respect to the sign type. 
     * This field can provide specific values for Traffic lights values, associated speed or grade in percent.
     * 
     * Range: [0, 255]
     */
    u8 value;
    /**
     * Lane number this sign is valid for. For signs above/on the road which the sign is located on.
     * 
     * 0: Not specific to any lane
     * 1-14: Lane number
     * 15: NA/Unknown
     * 
     * Range: [0, 255]
     */
    u8 lane;
    /**
     * This Enum specifies the traffic sign type of the current sign.
     * 
     * Range: [CASP_TST_DANGER, ]
     */
    enum CASP_traffic_signs_type_E traffic;
    /**
     * This field marks a sign that is valid only for specific vehicles. This includes signs valid only for vehicles
     * with specific dimensions or loads
     * 
     * Range: [CASP_VS_NOT_SPECIFIC, ]
     */
    enum CASP_vehicle_specification_E vehicle_specific;
    /**
     * This enum marks a sign that is valid only on specific days or at specific times
     * 
     * Range: [CASP_TS_NOT_SPECIFIC, ]
     */
    enum CASP_time_specifcation_E time_specific;
    /**
     * This enum describes other conditions and dependencies which this traffic sign is subject to. 
     * Time and vehicle type/load dependencies are not taken into account here.
     * 
     * Range: [CASP_CS_ALWAYS, ]
     */
    enum CASP_condition_specifcation_E condition;
    /**
     * This Enum describes the sign location relative to the road
     * 
     * Range: [CASP_SL_UNKNOWN, ]
     */
    enum CASP_sign_location_E location;
};

/**
 */
struct CASP_map_metadata_S
{
    /**
     * This value encodes the region code of the current position in the map with respect to the country code based on
     * ISO 3166-2 Release 2007-03.
     * 
     * Range: [0, 65535]
     */
    u16 region_code;
    /**
     * Content of this field is Year of release of map of current area
     * 
     * Range: [0, 65535]
     */
    u16 map_version_year;
    /**
     * Content of this field is Year quarter of release of map of current area.
     * 
     * Range: [0, 255]
     */
    u8 map_version_quarter;
    /**
     * 
     * Range: [CASP_DM_false, ]
     */
    enum CASP_speed_unit_E speed_unit;
    /**
     * This enum provides the driving side specified with respect to the current position in the map
     * 
     * Range: [CASP_DM_false, ]
     */
    enum CASP_side_E driving_side;
    /**
     */
    bool_T valid;
};

/**
 */
struct CASP_stub_info_S
{
    /**
     * This field represents the id of the path in the map.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 path_id;
    /**
     * This field provides the index of the subpath starting on it. It will be the same as the path id if the path
     * continues on this subpath
     * 
     * Range: [0, (2^32)-1]
     */
    u32 sub_path_id;
    /**
     * This field provides the offset in meter this stub with respect to the cars position on the path
     * 
     * Range: [0, U16_MAX]
     */
    u16 offset_m;
    /**
     * This field indicates the Angle of new path relative to parent path and represents an enum which is not exact.
     * 
     * Range: [-2^15, (2^15)-1]
     */
    si16 turn_angle;
    /**
     * This field provides the probability that the segment starting at this stub will be used with respect to the
     * previous segment.
     * 
     * Range: [0, 100]
     */
    u8 relative_probability;
    /**
     * Number of lanes in opposite direction: 0 denotes one-direction road, 1 for one lane only; 2 indicates 2 or more
     * lanes. Value 3 means N/A.
     * 
     * Range: [0, 10]
     */
    u8 no_of_lanes_in_driving_direction;
    /**
     * Number of lanes in driving direction: also implies driving direction. 
     * 0 denotes one-direction road driven in wrong direction
     * 1-5 are verbatim values and 6 indicate 6 or more lanes
     * Value 7 means N/A.
     * 
     * Range: [0, 10]
     */
    u8 no_of_lanes_in_opposite_direction;
    /**
     * This value describes the type of road this stub starts on. As of now these values describe the same as the enum
     * CASP_road_class.
     * 
     * Range: [0, 255]
     */
    u8 form_of_way;
    /**
     * This enum defines if the stub is part of a complex intersection
     */
    enum CASP_reconstructor_bool_E is_complex_intersection;
    /**
     * This enum describes if the right of way which applies by driving on it
     */
    enum CASP_reconstructor_bool_E is_right_of_way;
    /**
     * This flag indicates if this stub is part of a route planned for navigation on the map sending device.
     */
    enum CASP_reconstructor_bool_E is_calculated_route;
    /**
     * ENUM for classification of the stub; only valid to be given for the output. Shall be set to "UNKNOWN = 4" for
     * the input.
     */
    enum CASP_stub_classification_E classification;
};

struct CASP_segment_info_S
{
    /**
     * Start distance of the upcoming segment.
     *
     * Range: [0, U16_MAX]
     * Unit: m
     */
    u16 start_m;
    /**
     * End distance of the upcoming segment.
     *
     * Range: [0, U16_MAX]
     * Unit: m
     */
    u16 end_m;
    /**
     * Form of way of the upcoming segment.
     */
    enum CASP_road_classification_E form_of_way;
    /**
     * Flag indicating if the upcoming segment is part of the calculated route.
     */
    enum CASP_reconstructor_bool_E is_calculated_route;
    /**
     * Flag indicating if the upcoming segment is a tunnel.
     */
    enum CASP_reconstructor_bool_E is_tunnel;
    /**
     * Flag indicating if the upcoming segment is a bridge.
     */
    enum CASP_reconstructor_bool_E is_bridge;
    /**
     * Type of road of the upcoming segment.
     */
    enum CASP_map_hor_road_type_E road_type;
    /**
     * Relative probability that the upcoming segment will be used.
     * 
     * Range: [0, 100]
     */
    u8 relative_probability;
    /**
     * Number of lanes in driving direction of the upcoming segment.
     * 
     * Range: [0, 10]
     */
    u8 no_of_lanes_in_driving_direction;
    /**
     * Number of lanes in opposite direction of the upcoming segment.
     * 
     * Range: [0, 10]
     */
    u8 no_of_lanes_in_opposite_direction;
};

/**
 */
struct CASP_map_gps_position_S
{
    /**
     */
    f32 longitude;
    /**
     */
    f32 latitude;
    /**
     */
    bool_T valid;
};

/**
 */
struct CASP_road_curvature_info_S
{
    /**
     * Road Curvature Waypoints value
     */
    f32 curvature_waypoints_value[CASP_DIGMAP_MAX_CURVATURE_WAYPOINTS];
    /**
     * Road Curvature Waypoints associated relative offset
     */
    f32 curvature_waypoints_dist[CASP_DIGMAP_MAX_CURVATURE_WAYPOINTS];
    /**
     * number of filled road curvature waypoints
     * 
     * Range: [0, 65535]
     */
    u16 num_waypoints;
};

/**
 */
struct CASP_num_driving_lanes_S
{
    /**
     * Distance in which the number of lanes will be valid (i.e. at this distance the number of lanes will change to
     * the value of 'driving_lane_numbers').
     * 
     * Unit: meter
     */
    u16 offset_m;
    /**
     */
    enum CASP_lanes_driving_dir_E driving_lane_numbers;
};

/**
 */
struct CASP_road_waypoints_S
{
    /**
     * This field provides the x and y position of a Waypoint in the vehicle frame mapped from gps coordinates.
     */
    struct GL2D_point_f32_S waypoints_m[CASP_DIGMAP_MAX_ROAD_WAYPOINTS];
    /**
     * Number of filled waypoints.
     * Value 0 is used if there are no valid waypoints.
     */
    u16 num_waypoints;
};

/**
 */
struct CASP_map_horizon_lane_S
{
    /**
     * predecessor lane index in previous lane segment array element
     * 
     * valid values: 0-13, 255 used for unavailable predecessor
     */
    u8 first_pred;
    /**
     * predecessor lane index in previous lane segment array element
     * 
     * valid values: 0-13, 255 used for unavailable predecessor
     */
    u8 last_pred;
    /**
     * predecessor lane index in previous lane segment array element
     * 
     * valid values: 0-13, 255 used for unavailable predecessor
     */
    u8 prio_pred;
    /**
     * Information about arrow on the lane (bitmask according to ADSASISv2)
     */
    u8 arrow_marking;
    /**
     */
    enum CASP_lane_type_E lane_type;
    /**
     * boundary of the lane towars inner side of road (driving right: left side)
     */
    enum CASP_boundary_type_E inner_boundary_type;
    /**
     * Whether this lane has to yield.
     */
    bool_T yield_indicator;
};

/**
 */
struct CASP_map_horizon_lane_seg_S
{
    /**
     * Lanes within this segment
     */
    struct CASP_map_horizon_lane_S lanes[CASP_DIGMAP_MAX_LANES];
    /**
     */
    u16 dist_to_start_m;
    /**
     */
    u16 dist_to_end_m;
    /**
     * boundary at the outside of the road (driving right: most right)
     */
    enum CASP_boundary_type_E outer_boundary_type;
    /**
     * Actual number of lanes filled in the lanes array
     */
    u8 num_lanes;
};

/**
 * ADAS SD map data compensated by ego motion.
 */
struct CASP_map_horizon_info_S
{
    /**
     * List of Traffic signs on the path in the map.
     */
    struct CASP_trafficsign_info_S traffic_signs_data[CASP_DIGMAP_NUM_OF_STORED_SIGNS];
    /**
     * List of Traffic speed limits on paths in the map.
     */
    struct CASP_speed_limit_info_S speed_limit_data[CASP_DIGMAP_NUM_OF_SPEED_LIMIT_SIGNS];
    /**
     * List of Traffic stubs on paths in the map. Where a stub is the attributes defining the start of a new path.
     */
    struct CASP_stub_info_S stubs[CASP_DIGMAP_MAX_STUBS_INFO];
    /**
     * Array containing top-level road segment information for paths in the map.
     * Defines general path segmentation, distinct from detailed lane-level
     * connectivity (lanes_segments).
     */
    struct CASP_segment_info_S road_segments[CASP_DIGMAP_MAX_ROAD_SEGMENT_INFO];
    /**
     * Current gps position on the path.
     */
    struct CASP_map_gps_position_S gps_position;
    /**
     * Road curvature along the path.
     */
    struct CASP_curve_S curves_ahead[CASP_NUM_MAX_CURVES];
    /**
     * Average curvature radius if there is a roundabout ahead in MPP
     */
    struct CASP_curve_S curve_roundabout;
    /**
     * Information about the general region the current map and the map age.
     */
    struct CASP_map_metadata_S map_metadata;
    /**
     * The current gps path mapped into the vehicle as x,y position.
     * This is not a path on a lane but describes the complete driveway.
     */
    struct CASP_road_waypoints_S road_waypoints;
    /**
     * Array containing lane segment information, including lane connectivity and
     * lane boundaries.
     * Note: These lane segments do not necessarily align directly with map/road
     * segments (e.g., due to grouping).
     */
    struct CASP_map_horizon_lane_seg_S lanes_segments[CASP_DIGMAP_MAX_LANE_SEGMENTS];
    /**
     * Represents the point in time when the associated information item was created or last updated.
     * The last update might have affected only parts of the struct.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Timestamp of the position information. To be used for ego motion compensation in MADE.
     */
    u32 timestamp_position_us;
    /**
     * Traveled distance between two consecutive timestamps , will equal to zero incase of new path or invalid position
     */
    si16 distance_traveled_cm;
    /**
     * Number of lanes in the opposite direction of the path on segments of the path. This information is only
     * available from the current position (in contrast to lanes in driving direction which is a list).
     */
    enum CASP_lanes_opposite_dir_E opposite_lanes;
    /**
     * Number of Traffic signs ahead
     * 
     * Range: [0, 3]
     */
    u8 traffic_signs_count;
    /**
     * Number of speed limits ahead
     * 
     * Range: [0, 4]
     */
    u8 speed_limits_count;
    /**
     * Number of stubs along the path
     *
     * Range: [0, CASP_DIGMAP_MAX_STUBS_INFO]
     */
    u8 stubs_count;
    /**
     * Number of valid road segments ahead (road_segments).
     *
     * Range: [0, CASP_DIGMAP_MAX_ROAD_SEGMENT_INFO]
     */
    u8 road_segments_count;
    /**
     * Number of valid lane segments ahead (lanes_segments).
     * 
     * Range: [0U, CASP_DIGMAP_MAX_LANE_SEGMENTS]
     */
    u8 lanes_segments_count;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     */
    u8 update_count;
    /**
     * Classification of the road which is currently present.
     */
    enum CASP_road_classification_E road_class;
    /**
     * Type of road (highway, urban, ...)
     */
    enum CASP_map_hor_road_type_E road_type;
    /**
     * Provides the current country we are in.
     */
    enum CASP_map_horizon_country_E current_country;
    /**
     * Flag indicating that the map has been reset in the last update.
     */
    bool_T reset_flag;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_EMA_H */
