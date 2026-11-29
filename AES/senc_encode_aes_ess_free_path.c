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

/** \file senc_encode_aes_ess_free_path.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_aes_ess_free_path_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_aes_ess_free_path.c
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

#include "senc_encode_aes_ess_free_path.h"



u32 SENC_EncodeAesEssFreePath(u8 bytebuffer[], u32 maxlength, const struct CASP_aes_ess_free_path_S *data)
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

    assert(maxlength >= (70));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_left_at_ego_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_right_at_ego_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_left_at_col_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_right_at_col_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_next_left_at_ego_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_next_right_at_ego_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_next_left_at_col_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->trgt_lat_dst_to_next_right_at_col_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->dist_to_collision_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->required_decel_current_ttc_cmps2, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->time_to_collision_ms, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steering_offset_to_left_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steering_offset_to_right_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_left_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_right_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_next_left_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_next_right_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_next_lane_threshold_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->free_path_to_in_lane_threshold_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->aes_ttc_threshold_ms, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->ego_dist_to_left_boundary_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->ego_dist_to_right_boundary_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->lat_freespace_beyond_trgt_cm, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_target_classification = (si32)data->target_classification;
    (void)memcpy(&bytebuffer[bufferlength], &data_target_classification, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_steering_allowed_in_lane = (si32)data->steering_allowed_in_lane;
    (void)memcpy(&bytebuffer[bufferlength], &data_steering_allowed_in_lane, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_ste_all_in_adjacent_lane = (si32)data->steering_allowed_in_adjacent_lane;
    (void)memcpy(&bytebuffer[bufferlength], &data_ste_all_in_adjacent_lane, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_adj_lanes_availability = (si32)data->adjacent_lanes_availability;
    (void)memcpy(&bytebuffer[bufferlength], &data_adj_lanes_availability, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->collision_trgt_id, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_aes_alert_on, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
