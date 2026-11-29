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
 * \file oncd_dbg.h
 * \ingroup ONCD
 * \brief Ego Lane Change Worker Debug
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    oncd_dbg.h
 * Architect: Dominik Lenk
 * Owner:     Philipp Hugger
 * User:      dlenk
 * Date:      2024-02-15 15:30:13
 *
 */

#ifndef I_ONCD_DBG_H
#define I_ONCD_DBG_H

#include "dstdbool.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ONCD
 * \{
 */

/**
 * Debug Data for Oncoming Collision Determination
 */
struct ONCD_lanes_info_S
{
    /**
     * Zone of interest for lane pedestrian
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 bound_y_near_cm;
    /**
     * Lateral position of the relevant lane boundary at x-position of the object.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 y_pos_bound_cm;
    /**
     * Longitudinal position of the lane vulnerable road user.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_x_cm;
    /**
     * Lateral position of the relevant lane boundary at x-position of the lane vulnerable road user.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_pos_bound_y_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_x_min_cm;
    /**
     * Zone of interest for lane pedestrian
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 bound_y_far_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_x_max_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_width_near_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_width_far_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_offset_near_cm;
    /**
     * Zone of interest for lane vulnerable road user
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: cm
     */
    si16 vru_zone_offset_far_cm;
    /**
     * Index of the relevant object in the dynamic_object_list. The relevant object is the nearest oncoming object in
     * the relevant lane.
     * 
     * Range: [0, U16_MAX]
     */
    u16 array_ind;
    /**
     * Objects time to collision with the ego vehicle in ms.
     * 
     * Range: [SI16_MIN, SI16_MAX]
     * Unit: ms
     */
    si16 ttc_ms;
    /**
     * ID of the lane vulnerable road user.
     * 
     * Range: [0, U16_MAX]
     */
    u8 vru_id;
    /**
     * 
     * Range: [0, U8_MAX]
     */
    u8 nearest_not_relev_reason;
};

/**
 * Debug Data for Oncoming Collision Determination
 */
struct ONCD_dbg_data_S
{
    /**
     * information about the ego lane pedestrian.
     */
    struct ONCD_lanes_info_S ego_lane;
    /**
     * information about the right lane pedestrian.
     * 
     * Unit: cm
     */
    struct ONCD_lanes_info_S right_lane;
    /**
     * information about the left lane pedestrian.
     * 
     * Unit: cm
     */
    struct ONCD_lanes_info_S left_lane;
    /**
     * LANE_MARKER_CROSSING_FLAG
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T center_line_crossing_active;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ONCD_DBG_H */
