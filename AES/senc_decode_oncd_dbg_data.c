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

/** \file senc_decode_oncd_dbg_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct ONCD_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_oncd_dbg_data.c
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

#include "senc_decode_oncd_dbg_data.h"



u32 SENC_DecodeOncdDbgData(struct ONCD_dbg_data_S *data, const u8 bytebuffer[], u32 maxlength)
{
    struct ONCD_lanes_info_S *data_ego_lane;
    struct ONCD_lanes_info_S *data_left_lane;
    struct ONCD_lanes_info_S *data_right_lane;
    u32 bufferlength;
    u32 csize;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si16) == (2));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    {
        data_ego_lane = &data->ego_lane;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->bound_y_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->y_pos_bound_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_x_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_pos_bound_y_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_x_min_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->bound_y_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_x_max_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_width_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_width_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_offset_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_zone_offset_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->array_ind, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->ttc_ms, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->vru_id, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_lane->nearest_not_relev_reason, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    {
        data_right_lane = &data->right_lane;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->bound_y_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->y_pos_bound_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_x_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_pos_bound_y_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_x_min_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->bound_y_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_x_max_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_width_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_width_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_offset_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_zone_offset_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->array_ind, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->ttc_ms, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->vru_id, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_right_lane->nearest_not_relev_reason, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    {
        data_left_lane = &data->left_lane;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->bound_y_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->y_pos_bound_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_x_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_pos_bound_y_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_x_min_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->bound_y_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_x_max_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_width_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_width_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_offset_near_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_zone_offset_far_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->array_ind, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->ttc_ms, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->vru_id, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_left_lane->nearest_not_relev_reason, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->center_line_crossing_active, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
