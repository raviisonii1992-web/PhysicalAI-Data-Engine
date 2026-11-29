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

/** \file senc_encode_oben_dbg_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct OBEN_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_oben_dbg_data.c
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

#include "senc_encode_oben_dbg_data.h"



u32 SENC_EncodeObenDbgData(u8 bytebuffer[], u32 maxlength, const struct OBEN_dbg_data_S *data)
{
    const struct OBEN_construction_area_info_S *data_ca_info;
    u32 bufferlength;
    u32 csize;
    const struct OBEN_input_info_S *data_input;
    const struct OBEN_object_info_S *data_object_info;
    u16 i;
    u16 j;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(f32) == (4));
    assert(sizeof(si16) == (2));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (2823));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    {
        data_input = &data->input;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_dyn_obj_list_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_ego_lane_change_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_ego_path_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_host_state_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_me_info_us, csize);
        bufferlength += csize;
    
        csize = sizeof(u32);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->timestamp_road_model_us, csize);
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        (void)memcpy(&bytebuffer[bufferlength], &data_input->all_data_valid, csize);
        bufferlength += csize;
    }

    for (i = 0U; (i < 40U) && (i < 40U); i++)
    {
        data_object_info = &data->object_info[i];
    
        csize = sizeof(f32) * 6;
        (void)memcpy(&bytebuffer[bufferlength], &data_object_info->lane_probs, csize);
        bufferlength += csize;
    
        csize = sizeof(f32) * 6;
        (void)memcpy(&bytebuffer[bufferlength], &data_object_info->lane_change_probs, csize);
        bufferlength += csize;
    
        csize = sizeof(f32) * 4;
        (void)memcpy(&bytebuffer[bufferlength], &data_object_info->path_probs, csize);
        bufferlength += csize;
    
        csize = sizeof(si16);
        (void)memcpy(&bytebuffer[bufferlength], &data_object_info->speed_towards_rel_lane_cmps, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_object_info->id, csize);
        bufferlength += csize;
    }

    for (j = 0U; (j < 10U) && (j < 10U); j++)
    {
        data_ca_info = &data->ca_info[j];
    
        csize = sizeof(u8) * 6;
        (void)memcpy(&bytebuffer[bufferlength], &data_ca_info->lane_probs, csize);
        bufferlength += csize;
    
        csize = sizeof(u8) * 4;
        (void)memcpy(&bytebuffer[bufferlength], &data_ca_info->path_probs, csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        (void)memcpy(&bytebuffer[bufferlength], &data_ca_info->id, csize);
        bufferlength += csize;
    }

    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->num_object_infos, csize);
    bufferlength += csize;

    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->num_ca_infos, csize);
    bufferlength += csize;

    return bufferlength;
}
