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
 * \file oben_dbg.h
 * \ingroup OBEN
 * \brief Debug file for Dynamic Object Enrichment Worker
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    oben_dbg.h
 * Architect: Dominik Lenk
 * Owner:     Vladimir Gromov
 * User:      kmitkovs
 * Date:      2025-06-23 21:02:15
 *
 */

#ifndef I_OBEN_DBG_H
#define I_OBEN_DBG_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup OBEN
 * \{
 */

/**
 * Object debug information for OBEN
 */
struct OBEN_construction_area_info_S
{
    /**
     * Lane probability values
     */
    u8 lane_probs[6];
    /**
     * Path probability values
     */
    u8 path_probs[4];
    /**
     * Id of the object
     */
    u8 id;
};

/**
 * Input Debug information for OBEN
 */
struct OBEN_input_info_S
{
    /**
     * Timestamp of CASP_gen_dynamic_object_list_S in this cycle
     */
    u32 timestamp_dyn_obj_list_us;
    /**
     * Timestamp of CASP_ego_lane_change_S in this cycle
     */
    u32 timestamp_ego_lane_change_us;
    /**
     * Timestamp of CASP_ego_path_gen_S in this cycle
     */
    u32 timestamp_ego_path_us;
    /**
     * Timestamp of CASP_host_state_base_S in this cycle
     */
    u32 timestamp_host_state_us;
    /**
     * Timestamp of CASP_me4_ext_object_info_list_S in this cycle
     */
    u32 timestamp_me_info_us;
    /**
     * Timestamp of CASP_road_model_S in this cycle
     */
    u32 timestamp_road_model_us;
    /**
     * Indicates if input data is valid
     */
    bool_T all_data_valid;
};

/**
 * Object debug information for OBEN
 */
struct OBEN_object_info_S
{
    /**
     * Lane probability values
     */
    f32 lane_probs[6];
    /**
     * Lane change probability values
     */
    f32 lane_change_probs[6];
    /**
     * Path probability values
     */
    f32 path_probs[4];
    /**
     * Absolute speed of object to relative lane boundary polynomial at the object's rear center
     * 
     * Range: [-2000, 2000]
     * Unit: cm/s
     */
    si16 speed_towards_rel_lane_cmps;
    /**
     * Id of the object
     */
    u8 id;
};

/**
 * Debug structure for Dynamic Object Enrichment Worker
 */
struct OBEN_dbg_data_S
{
    /**
     * Input information
     */
    struct OBEN_input_info_S input;
    /**
     * Object debug information
     */
    struct OBEN_object_info_S object_info[40];
    /**
     * Construction area debug information
     */
    struct OBEN_construction_area_info_S ca_info[10];
    /**
     * Number of valid entries in object_info array
     */
    u32 num_object_infos;
    /**
     * Number of valid entries in construction_area_info array
     */
    u32 num_ca_infos;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_OBEN_DBG_H */
