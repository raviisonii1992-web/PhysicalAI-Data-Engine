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

/** \file senc_decode_aes_ess_free_path.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_aes_ess_free_path_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_aes_ess_free_path.c
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#include "dassert.h"
#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"

#include "tmp_pdf.h"

#include "senc_decode_aes_ess_free_path.h"



u32 SENC_DecodeAesEssFreePath(struct CASP_aes_ess_free_path_S *data, const u8 bytebuffer[], u32 maxlength)
{
    u32 bufferlength;
    u32 csize;
    si32 data_adj_lanes_availability;
    si32 data_ste_all_in_adjacent_lane;
    si32 data_steering_allowed_in_lane;
    si32 data_target_classification;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_left_at_ego_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_right_at_ego_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_left_at_col_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_right_at_col_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_next_left_at_ego_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_next_right_at_ego_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_next_left_at_col_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->trgt_lat_dst_to_next_right_at_col_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->dist_to_collision_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->required_decel_current_ttc_cmps2, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->time_to_collision_ms, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steering_offset_to_left_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steering_offset_to_right_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_left_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_right_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_next_left_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_next_right_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_next_lane_threshold_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->free_path_to_in_lane_threshold_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->aes_ttc_threshold_ms, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->ego_dist_to_left_boundary_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->ego_dist_to_right_boundary_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lat_freespace_beyond_trgt_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_target_classification, &bytebuffer[bufferlength], csize);
    data->target_classification = (enum CASP_classification_E)data_target_classification;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_steering_allowed_in_lane, &bytebuffer[bufferlength], csize);
    data->steering_allowed_in_lane = (enum CASP_side_E)data_steering_allowed_in_lane;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_ste_all_in_adjacent_lane, &bytebuffer[bufferlength], csize);
    data->steering_allowed_in_adjacent_lane = (enum CASP_aes_ess_lane_allowance_E)data_ste_all_in_adjacent_lane;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_adj_lanes_availability, &bytebuffer[bufferlength], csize);
    data->adjacent_lanes_availability = (enum CASP_aes_ess_availability_E)data_adj_lanes_availability;
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->collision_trgt_id, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->update_count, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_aes_alert_on, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
