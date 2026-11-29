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

/** \file senc_encode_collision_target.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_collision_target_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_collision_target.c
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

#include "senc_encode_collision_target.h"



u32 SENC_EncodeCollisionTarget(u8 bytebuffer[], u32 maxlength, const struct CASP_collision_target_S *data)
{
    const struct CASP_pos_with_covar_matrix_S *data_box_pos_with_covar_matrix;
    const struct CASP_covar_matrix_S *data_box_pos_wit_cov_mat_covar;
    u32 bufferlength;
    u32 csize;
    const struct CASP_box_S *data_box;
    si32 data_box_reference_point_type;
    si32 data_classification;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(si8) == (1));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (67));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    {
        data_box = &data->box;
    
        {
            data_box_pos_with_covar_matrix = &data_box->pos_with_covar_matrix;
        
            {
                data_box_pos_wit_cov_mat_covar = &data_box_pos_with_covar_matrix->covar;
            
                csize = sizeof(si32);
                (void)memcpy(&bytebuffer[bufferlength], &data_box_pos_wit_cov_mat_covar->xy_covar, csize);
                bufferlength += csize;
            
                csize = sizeof(u32);
                (void)memcpy(&bytebuffer[bufferlength], &data_box_pos_wit_cov_mat_covar->x_variance, csize);
                bufferlength += csize;
            
                csize = sizeof(u32);
                (void)memcpy(&bytebuffer[bufferlength], &data_box_pos_wit_cov_mat_covar->y_variance, csize);
                bufferlength += csize;
            }
        
            csize = sizeof(si16);
            (void)memcpy(&bytebuffer[bufferlength], &data_box_pos_with_covar_matrix->x_cm, csize);
            bufferlength += csize;
        
            csize = sizeof(si16);
            (void)memcpy(&bytebuffer[bufferlength], &data_box_pos_with_covar_matrix->y_cm, csize);
            bufferlength += csize;
        }
    
        csize = sizeof(si16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->orientation_mrad, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->length_cm, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->length_uncer, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->orientation_uncer, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->width_cm, csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        (void)memcpy(&bytebuffer[bufferlength], &data_box->width_uncer, csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        data_box_reference_point_type = (si32)data_box->reference_point_type;
        (void)memcpy(&bytebuffer[bufferlength], &data_box_reference_point_type, csize);
        bufferlength += csize;
    }

    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->time_to_collision_ms, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->object_age_ms, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->distance_to_collision_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->overlap_left_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->overlap_right_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->acceleration_cmps2, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->long_speed_cmps, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->lat_speed_cmps, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->abs_speed_cmps, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->track_id, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->classification_prob_pcnt, csize);
    bufferlength += csize;

    csize = sizeof(si8);
    (void)memcpy(&bytebuffer[bufferlength], &data->impact_location_pcnt, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_surpressed, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_stopped, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_collision_target_lost, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_seen_by_front_camera, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_countertraffic_or_overtakin, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_classification = (si32)data->classification;
    (void)memcpy(&bytebuffer[bufferlength], &data_classification, csize);
    bufferlength += csize;

    return bufferlength;
}
