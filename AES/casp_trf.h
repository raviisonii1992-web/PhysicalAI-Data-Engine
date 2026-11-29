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
 * \file casp_trf.h
 * \ingroup CASP
 * \brief Traffic Rules Definition
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_trf.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 * User:      dlenk
 * Date:      2025-07-17 15:31:15
 *
 */

#ifndef I_CASP_TRF_H
#define I_CASP_TRF_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ema.h"
#include "casp_ext.h"
#include "casp_gen.h"
#include "casp_lne.h"

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * To be defined based on merging between ME and Map Traffic Sign Classes
 */
enum CASP_traf_sign_type_E
{
    /**
     */
    CASP_TRF_TST_NONE = 0,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_STRAIGHT = 1,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_STRAIGHT_RIGHT = 2,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_STRAIGHT_LEFT = 3,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_RIGHT = 4,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_LEFT = 5,
    /**
     */
    CASP_TRF_TST_ROAD_ARROW_ONCOMING = 6,
    /**
     */
    CASP_TRF_TST_END_OF_NUM_RESTRICTION = 7,
    /**
     */
    CASP_TRF_TST_BUS_STOP = 8,
    /**
     */
    CASP_TRF_TST_CAR_LIMIT = 9,
    /**
     */
    CASP_TRF_TST_CAR_MOTORCYCLE_LIMIT = 10,
    /**
     */
    CASP_TRF_TST_MINIMUM_SIGN = 11,
    /**
     */
    CASP_TRF_TST_MOTORCYCLE_LIMIT = 12,
    /**
     */
    CASP_TRF_TST_LEFT_OR_STRAIGHT_ARROW = 13,
    /**
     */
    CASP_TRF_TST_POST_EXIT = 14,
    /**
     */
    CASP_TRF_TST_DIRECTIONAL_SIGN = 15,
    /**
     */
    CASP_TRF_TST_RIGHT_OR_STRAIGHT_ARROW = 16,
    /**
     */
    CASP_TRF_TST_NO_TURN_ON_RED = 17,
    /**
     */
    CASP_TRF_TST_ONCOMING_PRIORITY = 18,
    /**
     */
    CASP_TRF_TST_NO_U_TURN = 19,
    /**
     */
    CASP_TRF_TST_BACK_OF_SIGN = 20,
    /**
     */
    CASP_TRF_TST_END_OF_CHILDREN = 21,
    /**
     */
    CASP_TRF_TST_PEDESTRIAN_CROSSING = 22,
    /**
     */
    CASP_TRF_TST_AT_BUMP = 23,
    /**
     */
    CASP_TRF_TST_DIVIDED_HIGHWAY = 24,
    /**
     */
    CASP_TRF_TST_DOUBLE_REVERSE_CURVE = 25,
    /**
     */
    CASP_TRF_TST_FIRE_STATION = 26,
    /**
     */
    CASP_TRF_TST_LOW_CLEARANCE = 27,
    /**
     */
    CASP_TRF_TST_NO_OUTLET = 28,
    /**
     */
    CASP_TRF_TST_PEDESTRIAN_LANE = 29,
    /**
     */
    CASP_TRF_TST_PEDESTRIAN_LIMIT = 30,
    /**
     */
    CASP_TRF_TST_PEDESTRIAN_LIMIT_DIAGONAL = 31,
    /**
     */
    CASP_TRF_TST_SHARED_LANE = 32,
    /**
     */
    CASP_TRF_TST_SHARED_SEPARATE_LANE = 33,
    /**
     */
    CASP_TRF_TST_END_GENERAL = 34,
    /**
     */
    CASP_TRF_TST_ELECTRONIC_END_GENERAL = 35,
    /**
     */
    CASP_TRF_TST_END_OF_DIVERSION = 36,
    /**
     */
    CASP_TRF_TST_HIGHWAY_ANNOUNCEMENT_1 = 37,
    /**
     */
    CASP_TRF_TST_HIGHWAY_ANNOUNCEMENT_2 = 38,
    /**
     */
    CASP_TRF_TST_HIGHWAY_ANNOUNCEMENT_3 = 39,
    /**
     */
    CASP_TRF_TST_UNKNOWN_CIRCULAR_SIGN = 40,
    /**
     */
    CASP_TRF_TST_NO_PARKING_END = 41,
    /**
     */
    CASP_TRF_TST_NO_PARLING_BEGIN = 42,
    /**
     */
    CASP_TRF_TST_NO_PARKING_CONTINUOUS = 43,
    /**
     */
    CASP_TRF_TST_NO_STOPPING_END = 44,
    /**
     */
    CASP_TRF_TST_NO_STOPPING_BEGIN = 45,
    /**
     */
    CASP_TRF_TST_NO_STOPPING_CONTINUOUS = 46,
    /**
     */
    CASP_TRF_TST_END_NO_PARKING_ZONE = 47,
    /**
     */
    CASP_TRF_TST_AUSFAHRT = 48,
    /**
     */
    CASP_TRF_TST_END_OF_SPEED_LIMIT_2_DIGITS = 49,
    /**
     */
    CASP_TRF_TST_END_OF_SPEED_LIMIT_3_DIGITS = 50,
    /**
     */
    CASP_TRF_TST_LED_END_OF_SPEED_LIMIT_2_DIGITS = 51,
    /**
     */
    CASP_TRF_TST_LED_END_OF_SPEED_LIMIT_3_DIGITS = 52,
    /**
     */
    CASP_TRF_TST_OBSTRUCTION_FISHBONE_LEFT = 53,
    /**
     */
    CASP_TRF_TST_OBSTRUCTION_FISHBONE_RIGHT = 54,
    /**
     */
    CASP_TRF_TST_OBSTRUCTION_THIN = 55,
    /**
     */
    CASP_TRF_TST_REVERSE_CURVE_LEFT = 56,
    /**
     */
    CASP_TRF_TST_REVERSE_CURVE_RIGHT = 57,
    /**
     */
    CASP_TRF_TST_TURN_LEFT = 58,
    /**
     */
    CASP_TRF_TST_TURN_RIGHT = 59,
    /**
     */
    CASP_TRF_TST_POLE = 60,
    /**
     */
    CASP_TRF_TST_SHORT_POLE = 61,
    /**
     */
    CASP_TRF_TST_REFLECTOR = 62,
    /**
     */
    CASP_TRF_TST_HORSEBACK_RIDERS = 63,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_BEWARE_OF_SNOW = 64,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_BICYCLE_CROSSING = 65,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_BUSES = 66,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_CHILDREN = 67,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_CONGESTION_HAZARD = 68,
    /**
     */
    CASP_TRF_TST_CURVE_LEFT = 69,
    /**
     */
    CASP_TRF_TST_WARNING_CURVE_RIGHT = 70,
    /**
     */
    CASP_TRF_TST_WARNING_DOMESTIC_ANIMALS_CROSSING = 71,
    /**
     */
    CASP_TRF_TST_WARNING_DOUBLE_CURVE_LEFT = 72,
    /**
     */
    CASP_TRF_TST_WARNING_DOUBLE_CURVE_RIGHT = 73,
    /**
     */
    CASP_TRF_TST_WARNING_DRAW_BRIDGE = 74,
    /**
     */
    CASP_TRF_TST_WARNING_FALLING_ROCKS = 75,
    /**
     */
    CASP_TRF_TST_WARNING_GENERAL_DANGER = 76,
    /**
     */
    CASP_TRF_TST_WARNING_GUARDED_RAILWAY_CROSSING = 77,
    /**
     */
    CASP_TRF_TST_WARNING_LOOSE_GRAVEL = 78,
    /**
     */
    CASP_TRF_TST_WARNING_LOW_FLYING_AIRCRAFT = 79,
    /**
     */
    CASP_TRF_TST_WARNING_PEDESTRIANS = 80,
    /**
     */
    CASP_TRF_TST_WARNING_INTERSECTION = 81,
    /**
     */
    CASP_TRF_TST_WARNING_LEFT_MERGE = 82,
    /**
     */
    CASP_TRF_TST_WARNING_PEDESTRIANS_CROSSING = 83,
    /**
     */
    CASP_TRF_TST_WARNING_PRIORITY = 84,
    /**
     */
    CASP_TRF_TST_WARNING_RIGHT_MERGE = 85,
    /**
     */
    CASP_TRF_TST_WARNING_CONSTRUCTION_AREA_AHEAD = 86,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_NARROWS = 87,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_NARROWS_LEFT = 88,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_NARROWS_RIGHT = 89,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_WORK = 90,
    /**
     */
    CASP_TRF_TST_WARNING_ROUGH_ROAD = 91,
    /**
     */
    CASP_TRF_TST_WARNING_ROUNDABOUT = 92,
    /**
     */
    CASP_TRF_TST_WARNING_SLIPPERY_WHEN_WET = 93,
    /**
     */
    CASP_TRF_TST_WARNING_STEEP_DOWNGRADE = 94,
    /**
     */
    CASP_TRF_TST_WARNING_STEEP_UPGRADE = 95,
    /**
     */
    CASP_TRF_TST_WARNING_STRONG_CROSS_WIND = 96,
    /**
     */
    CASP_TRF_TST_WARNING_TRAFFIC_SIGNALS = 97,
    /**
     */
    CASP_TRF_TST_WARNING_TWO_WAY_TRAFFIC = 98,
    /**
     */
    CASP_TRF_TST_WARNING_UNGUARDED_RAILWAY_CROSSING = 99,
    /**
     */
    CASP_TRF_TST_WARNING_WILD_ANIMAL_CROSSING = 100,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_YIELD = 101,
    /**
     */
    CASP_TRF_TST_PRIORITY_ROAD = 102,
    /**
     */
    CASP_TRF_TST_END_OF_PRIORITY_ROAD = 103,
    /**
     */
    CASP_TRF_TST_MOTORWAY_BEGIN = 104,
    /**
     */
    CASP_TRF_TST_REGULAR_END_OF_MOTORWAY = 105,
    /**
     */
    CASP_TRF_TST_EXPRESSWAY_BEGIN = 106,
    /**
     */
    CASP_TRF_TST_EXPRESSWAY_END = 107,
    /**
     */
    CASP_TRF_TST_PLAYGROUND_RESIDENTIAL_AREA_BEGIN = 108,
    /**
     */
    CASP_TRF_TST_END_OF_PLAYGROUND_RESIDENTIAL_AREA = 109,
    /**
     */
    CASP_TRF_TST_CITY_ENTRANCE = 110,
    /**
     */
    CASP_TRF_TST_COMBINED_CITY_EXIT = 111,
    /**
     */
    CASP_TRF_TST_TUNNEL = 112,
    /**
     */
    CASP_TRF_TST_WARNING_ADDITIONAL_LEFT = 113,
    /**
     */
    CASP_TRF_TST_WARNING_ADDITIONAL_RIGHT = 114,
    /**
     */
    CASP_TRF_TST_WARNING_LEFT_LANE_ENDS = 115,
    /**
     */
    CASP_TRF_TST_WARNING_RIGHT_LANE_ENDS = 116,
    /**
     */
    CASP_TRF_TST_WARNING_EXIT_RIGHT = 117,
    /**
     */
    CASP_TRF_TST_TRIANGULAR_CITY_ENTRANCE_CHINA = 118,
    /**
     */
    CASP_TRF_TST_CAMERA = 119,
    /**
     */
    CASP_TRF_TST_WARNING_LANE_MERGE_LEFT = 120,
    /**
     */
    CASP_TRF_TST_WARNING_LANE_MERGE_RIGHT = 121,
    /**
     */
    CASP_TRF_TST_PRIORITY_ONCOMING = 122,
    /**
     */
    CASP_TRF_TST_WARNING_LANE_SPLIT_RIGHT = 123,
    /**
     */
    CASP_TRF_TST_WARNING_WINDING_LEFT = 124,
    /**
     */
    CASP_TRF_TST_WARNING_WINDING_RIGHT = 125,
    /**
     */
    CASP_TRF_TST_WARNING_SIDE_ROAD_LEFT = 126,
    /**
     */
    CASP_TRF_TST_WARNING_USA_SIDE_ROAD_RIGHT = 127,
    /**
     */
    CASP_TRF_TST_WARNING_THRU_TRAFFIC_MERGE_TXT = 128,
    /**
     */
    CASP_TRF_TST_WARNING_STOP_AHEAD = 129,
    /**
     */
    CASP_TRF_TST_WARNING_LOOSE_SHOULDER = 130,
    /**
     */
    CASP_TRF_TST_NO_ENTRANCE = 131,
    /**
     */
    CASP_TRF_TST_NO_PASSING_START = 132,
    /**
     */
    CASP_TRF_TST_END_OF_NO_PASSING = 133,
    /**
     */
    CASP_TRF_TST_NO_PASSING_TRUCK_START = 134,
    /**
     */
    CASP_TRF_TST_END_OF_NO_PASSING_TRUCK = 135,
    /**
     */
    CASP_TRF_TST_ROAD_WORK_WITH_DISTANCE_INFORMATION = 136,
    /**
     */
    CASP_TRF_TST_END_ROAD_WORKS_TXT = 137,
    /**
     */
    CASP_TRF_TST_END_CONSTRUCTION = 138,
    /**
     */
    CASP_TRF_TST_NO_STOPPING = 139,
    /**
     */
    CASP_TRF_TST_NO_PARKING = 140,
    /**
     */
    CASP_TRF_TST_STOP_SIGN_ALERT = 141,
    /**
     */
    CASP_TRF_TST_STOP_SIGN = 142,
    /**
     */
    CASP_TRF_TST_TRUCK_LIMIT = 143,
    /**
     */
    CASP_TRF_TST_WARNING_CROSS_ROADS = 144,
    /**
     */
    CASP_TRF_TST_WARNING_SIDE_ROAD = 145,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_WORK_AHEAD_TEXT = 146,
    /**
     */
    CASP_TRF_TST_WARNING_ROAD_CONSTRUCTION_AHEAD_TEXT = 147,
    /**
     */
    CASP_TRF_TST_WARNING_BRIDGE_ICE = 148,
    /**
     */
    CASP_TRF_TST_WARNING_BUMP = 149,
    /**
     */
    CASP_TRF_TST_END_SCHOOL_ZONE = 150,
    /**
     */
    CASP_TRF_TST_CITY_ENTRANCE_BLACK_BACKGROUND = 151,
    /**
     */
    CASP_TRF_TST_LED_NO_PASSING = 152,
    /**
     */
    CASP_TRF_TST_LED_NO_PASSING_END = 153,
    /**
     */
    CASP_TRF_TST_BUILT_UP_AREA = 154,
    /**
     */
    CASP_TRF_TST_END_OF_BUILT_UP_AREA = 155,
    /**
     */
    CASP_TRF_TST_ROUNDABOUT = 156,
    /**
     */
    CASP_TRF_TST_LED_NO_PASSING_TRUCK = 157,
    /**
     */
    CASP_TRF_TST_LED_NO_PASSING_TRUCK_END = 158,
    /**
     */
    CASP_TRF_TST_BRIDGE = 159,
    /**
     */
    CASP_TRF_TST_WARNING_RIVER_BANK = 160,
    /**
     */
    CASP_TRF_TST_END_OF_CITY = 161,
    /**
     */
    CASP_TRF_TST_GREEN_TRAFFIC_LIGHT = 162,
    /**
     */
    CASP_TRF_TST_GREEN_TRAFFIC_LIGHT_ARROW_LEFT = 163,
    /**
     */
    CASP_TRF_TST_GREEN_TRAFFIC_LIGHT_ARROW_RIGHT = 164,
    /**
     */
    CASP_TRF_TST_ORANGE_TRAFFIC_LIGHT = 165,
    /**
     */
    CASP_TRF_TST_RED_AND_ORANGE_TRAFFIC_LIGHT = 167,
    /**
     */
    CASP_TRF_TST_RED_TRAFFIC_LIGHT = 168,
    /**
     */
    CASP_TRF_TST_RED_TRAFFIC_LIGHT_ARROW_LEFT = 169,
    /**
     */
    CASP_TRF_TST_RED_TRAFFIC_LIGHT_ARROW_RIGHT = 170,
    /**
     */
    CASP_TRF_TST_TRAFFIC_LIGHT_STRUCTURE = 171,
    /**
     */
    CASP_TRF_TST_ONSTRUCTION_BLACK_AND_WHITE = 172,
    /**
     */
    CASP_TRF_TST_ARROW_STRAIGHT = 173,
    /**
     */
    CASP_TRF_TST_ARROW_RIGHT = 174,
    /**
     */
    CASP_TRF_TST_ARROW_LEFT = 175,
    /**
     */
    CASP_TRF_TST_ARROW_RIGHT_AHEAD = 176,
    /**
     */
    CASP_TRF_TST_ARROW_LEFT_AHEAD = 177,
    /**
     */
    CASP_TRF_TST_ARROW_NO_LEFT = 178,
    /**
     */
    CASP_TRF_TST_ARROW_NO_RIGHT = 179,
    /**
     */
    CASP_TRF_TST_ARROW_KEEP_LEFT = 180,
    /**
     */
    CASP_TRF_TST_ARROW_KEEP_RIGHT = 181,
    /**
     */
    CASP_TRF_TST_ARROW_EITHER_SIDE = 182,
    /**
     */
    CASP_TRF_TST_ROAD_CLOSED = 183,
    /**
     */
    CASP_TRF_TST_CONE = 184,
    /**
     */
    CASP_TRF_TST_BARREL = 185,
    /**
     */
    CASP_TRF_TST_OBSTRUCTION_LEFT = 186,
    /**
     */
    CASP_TRF_TST_OBSTRUCTION_RIGHT = 187
};

/**
 * To be defined based on merging between ME and Map Speed Limit Classes
 */
enum CASP_traf_speed_limit_type_E
{
    /**
     */
    CASP_TRF_SLT_NONE = 0,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_10 = 1,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_20 = 2,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_30 = 3,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_40 = 4,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_50 = 5,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_60 = 6,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_70 = 7,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_80 = 8,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_90 = 9,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_100 = 10,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_110 = 11,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_120 = 12,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_130 = 13,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_140 = 14,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_10 = 15,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_20 = 16,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_30 = 17,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_40 = 18,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_50 = 19,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_60 = 20,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_70 = 21,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_80 = 22,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_90 = 23,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_100 = 24,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_110 = 25,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_120 = 26,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_130 = 27,
    /**
     */
    CASP_TRF_SLT_ELECTRONIC_SPEED_LIMIT_140 = 28,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_5 = 29,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_15 = 30,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_25 = 31,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_35 = 32,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_45 = 33,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_55 = 34,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_65 = 35,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_75 = 36,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_85 = 37,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_95 = 38,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_105 = 39,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_115 = 40,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_125 = 41,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_135 = 42,
    /**
     */
    CASP_TRF_SLT_SPEED_LIMIT_145 = 43,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_5 = 44,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_15 = 45,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_25 = 46,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_35 = 47,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_45 = 48,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_55 = 49,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_65 = 50,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_75 = 51,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_85 = 52,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_95 = 53,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_105 = 54,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_115 = 55,
    /**
     */
    CASP_TRF_SLT_LED_SPEED_LIMIT_125 = 56,
    /**
     */
    CASP_TRF_SLT_UNLIMITED = 57
};

/**
 */
enum CASP_traf_highway_stub_type_E
{
    /**
     */
    CASP_TRF_ST_UNKNOWN = 0,
    /**
     */
    CASP_TRF_ST_HIGHWAY_EXIT = 1,
    /**
     */
    CASP_TRF_ST_HIGHWAY_ENTRY = 2
};

/**
 * Describes the relative position of the line regarding the host vehicle.
 * The platform constant CASP_TI_MAX_NR_LANES needs to be defined to the number of element of this enum (currently
 * CASP_BAI_NUM_ELEM=5).
 */
enum CASP_boundary_array_index_E
{
    /**
     * Boundary is the second lane on the left and array index [0].
     */
    CASP_BAI_LL = 0,
    /**
     * Boundary is the first lane on the left and array index [1].
     */
    CASP_BAI_L = 1,
    /**
     */
    CASP_BAI_EGO = 2,
    /**
     * Boundary is the first lane on the right and array index [3].
     */
    CASP_BAI_R = 3,
    /**
     * Boundary is the second lane on the right and array index [4]
     */
    CASP_BAI_RR = 4,
    /**
     * Element count (to be used as array size).
     */
    CASP_BAI_NUM_ELEM = 5
};

/**
 */
enum CASP_conditional_info_speed_limit_E
{
    /**
     */
    CASP_CISL_NO_CONDITIONAL_SL = 0,
    /**
     */
    CASP_CISL_TIME = 1,
    /**
     */
    CASP_CISL_SNOW = 2,
    /**
     */
    CASP_CISL_TRAILER = 3,
    /**
     */
    CASP_CISL_EGO_IN_EXIT_LEFT = 4,
    /**
     */
    CASP_CISL_EGO_IN_EXIT_RIGHT = 5,
    /**
     */
    CASP_CISL_CONSTRUCTION_AREA = 6,
    /**
     */
    CASP_CISL_RAIN = 7,
    /**
     */
    CASP_CISL_DISTANCE_FOR = 8,
    /**
     */
    CASP_CISL_LANE_SPECIFIC = 9,
    /**
     */
    CASP_CISL_WARNING_ZONE = 10,
    /**
     */
    CASP_CISL_FOG = 11,
    /**
     */
    CASP_CISL_ZONE = 12,
    /**
     */
    CASP_CISL_ZONE_END = 13,
    /**
     */
    CASP_CISL_BUMP = 14,
    /**
     */
    CASP_CISL_END = 15,
    /**
     */
    CASP_CISL_WEIGHT = 16,
    /**
     */
    CASP_CISL_NOISE_PROTECTION = 17,
    /**
     */
    CASP_CISL_CURVE = 18
};

/**
 */
enum CASP_fsa_speed_limit_source_E
{
    /**
     */
    CASP_FSLS_UNKNOWN = 0,
    /**
     */
    CASP_FSLS_VISION = 1,
    /**
     */
    CASP_FSLS_MAP = 2,
    /**
     */
    CASP_FSLS_MAP_CONTEXT = 3
};

/**
 */
enum CASP_fsa_status_E
{
    /**
     */
    CASP_FS_INITIALIZING = 0,
    /**
     */
    CASP_FS_ACTIVE_FUSION = 1,
    /**
     */
    CASP_FS_ACTIVE_MAP_ONLY = 2,
    /**
     */
    CASP_FS_ACTIVE_WAITING = 3,
    /**
     */
    CASP_FS_FAILURE = 4,
    /**
     */
    CASP_FS_DEACTIVE = 5,
    /**
     */
    CASP_FS_RESERVED = 6,
    /**
     */
    CASP_FS_ACTIVE_INIT = 7
};

/**
 */
enum CASP_fsa_failure_reason_E
{
    /**
     */
    CASP_FFR_NO_FAILURE = 0,
    /**
     */
    CASP_FFR_VISION_IMPAIRED = 1,
    /**
     * Camera HW permanent failure
     */
    CASP_FFR_CAM_HW_PERM_FAILURE = 2,
    /**
     * Front camera temporary failure
     */
    CASP_FFR_CAM_TEMP_FAILURE = 3,
    /**
     */
    CASP_FFR_RESERVED = 4
};

/**
 */
struct CASP_highway_stub_S
{
    /**
     * Angle of stub relative to original path (parent path) continuation
     */
    f32 headingChangeAngle;
    /**
     * Position of stub away from ego vehicle
     * 
     * Range: [0, 65535]
     */
    u16 offsetPos;
    /**
     * Number of lanes in the highway exit or entry
     * 
     * Range: [0, 255]
     */
    u8 branchedLanesInStub;
    /**
     * Stub Classification
     */
    enum CASP_traf_highway_stub_type_E stubType;
};

/**
 */
struct CASP_highway_branch_list_S
{
    /**
     * List of existing existing branches
     */
    struct CASP_highway_stub_S highwayBranchesList[CASP_TI_MAX_HIGHWAY_STUBS];
    /**
     * number of available branches
     * 
     * Range: [0, 255]
     */
    u8 numBranches;
};

/**
 */
struct CASP_traffic_sign_S
{
    /**
     * 
     * Range: [0, 65535]
     */
    u16 offsetPos_X;
    /**
     * Need for Y position depends on what we get from ME, in addition to Rating requirements
     * 
     * Range: [0, 65535]
     */
    u16 offsetPos_Y;
    /**
     * classification of sign type
     */
    enum CASP_traf_sign_type_E signType;
    /**
     * Confidence of traffic sign based on fusion
     */
    enum CASP_traf_confidence_E trafficSignExistenceConf;
    /**
     * Source of traffic sign classification
     */
    enum CASP_traf_info_source_E signSource;
};

/**
 */
struct CASP_traffic_sign_list_S
{
    /**
     */
    struct CASP_traffic_sign_S trafficSignList[CASP_TI_MAX_TRAFFIC_SIGNS];
    /**
     * number of available traffic signs
     * 
     * Range: [0, 255]
     */
    u8 numTrafficSigns;
};

/**
 */
struct CASP_traffic_signs_on_path_S
{
    /**
     * traffic signs on the ego path
     * x position will give the longitudinal distance, y position is unused (always 0)!
     */
    struct CASP_traffic_sign_S traffic_signs[CASP_TI_MAX_TRAFFIC_SIGNS];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * number of available traffic signs on the ego path
     * 
     * Range: [0, 255]
     */
    u8 num_traffic_signs;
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
struct CASP_traffic_rules_S
{
    /**
     */
    struct CASP_traffic_sign_list_S traffic_signs;
    /**
     */
    struct CASP_speed_limit_list_S speed_limits;
    /**
     * Represents the point in time when the associated information item was created. Unit: Microseconds Range: 0 -
     * 2^32-1
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Provides the current country (if available from the map).
     */
    enum CASP_map_horizon_country_E current_country;
    /**
     * Current driving side (left-/right-hand traffic).
     */
    enum CASP_side_E driving_side;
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
 * The functional logic for this CASP is not implemented yet, as Data should be bypassed from EHor module
 */
struct CASP_waypoint_curvature_info_S
{
    /**
     * Road Curvature Waypoints value
     */
    f32 curvature_waypoints_value[CASP_TI_MAX_CURVATURE_WAYPOINTS];
    /**
     * Road Curvature Waypoints associated relative offset
     */
    f32 curvature_waypoints_dist[CASP_TI_MAX_CURVATURE_WAYPOINTS];
    /**
     * number of filled road curvature waypoints
     */
    u16 num_waypoints;
    /**
     */
    enum CASP_reconstructor_bool_E is_valid;
};

/**
 */
struct CASP_fused_speed_limit_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     */
    u32 timestamp_us;
    /**
     * If conditional circumstances are affecting the value of the main speed limit. The reason is provided by this
     * signal
     */
    enum CASP_conditional_info_speed_limit_E conditional_info;
    /**
     * Output Speed Limit Unit based on EGO vehicle location and country.
     */
    enum CASP_speed_unit_E speed_unit;
    /**
     * Source used for setting main_speed_limit, Vision or Map.
     */
    enum CASP_fsa_speed_limit_source_E speed_limit_source;
    /**
     * Status indicating operating mode of the function.
     */
    enum CASP_fsa_status_E status;
    /**
     * Failure reason of the function.
     */
    enum CASP_fsa_failure_reason_E failure_reason;
    /**
     * Main speed limit value calculated by the fusion. Unitless, speed unit can be taken from CASP_speed_unit_E
     */
    u8 main_speed_limit;
    /**
     * Confidence pValue of the speed limit computed by fusion (range 0-100)
     * 
     * Range: [0U, 100U]
     */
    u8 speed_limit_confidence;
    /**
     * Signal providing the last detected minimum SL by Vision
     */
    u8 min_speed_limit_vision;
    /**
     * Signal providing the last detected advisory SL by Vision
     */
    u8 advisory_speed_limit_vision;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     */
    u8 update_count;
    /**
     * Flag indicating the last detected minimum SL by Vision for one cycle
     */
    bool_T is_new_speed_limit_vision;
    /**
     * Flag indicating the last detected advisory SL by Vision for one cycle
     */
    bool_T is_advisory_speed_limit_vision;
    /**
     * True when structure data is correct, False if data is incorrect.
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_TRF_H */
