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

/** \file senc_decode_ext_collision_targets.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_ext_collision_targets_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_ext_collision_targets.c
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

#include "senc_decode_ext_collision_targets.h"



u32 SENC_DecodeExtCollisionTargets(struct CASP_ext_collision_targets_S *data, const u8 bytebuffer[], u32 maxlength)
{
    struct CASP_dt_intersection_pt_info_S *data_object_pt_of_entry;
    struct CASP_dt_intersection_pt_info_S *data_object_pt_of_exit;
    u32 bufferlength;
    u32 csize;
    struct CASP_ext_collision_target_S *data_object;
    si32 data_object_target_cta_info;
    u16 i;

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
    
    for (i = 0U; (i < 40U) && (i < 40U); i++)
    {
        data_object = &data->objects[i];
    
        {
            data_object_pt_of_entry = &data_object->pt_of_entry;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_entry->time_to_intersection_ms, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_entry->distance_to_intersection_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_entry->target_tti_ms, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        {
            data_object_pt_of_exit = &data_object->pt_of_exit;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_exit->time_to_intersection_ms, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_exit->distance_to_intersection_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(u16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_object_pt_of_exit->target_tti_ms, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_object->projected_target_velocity_cmps, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u8);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_object->track_id, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_object_target_cta_info, &bytebuffer[bufferlength], csize);
        data_object->target_cta_info = (enum CASP_target_cta_E)data_object_target_cta_info;
        bufferlength += csize;
    
        csize = sizeof(bool_T);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_object->has_collision, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->num_objects, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->max_num_objects, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->update_count, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
