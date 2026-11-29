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

/** \file senc_decode_collision_target.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_collision_target_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_collision_target.c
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

#include "senc_decode_collision_target.h"



u32 SENC_DecodeCollisionTarget(struct CASP_collision_target_S *data, const u8 bytebuffer[], u32 maxlength)
{
    struct CASP_pos_with_covar_matrix_S *data_box_pos_with_covar_matrix;
    struct CASP_covar_matrix_S *data_box_pos_wit_cov_mat_covar;
    u32 bufferlength;
    u32 csize;
    struct CASP_box_S *data_box;
    si32 data_box_reference_point_type;
    si32 data_classification;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(si8) == (1));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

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
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_box_pos_wit_cov_mat_covar->xy_covar, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u32);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_box_pos_wit_cov_mat_covar->x_variance, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            
                csize = sizeof(u32);
                assert((bufferlength + csize) <= maxlength);
                (void)memcpy(&data_box_pos_wit_cov_mat_covar->y_variance, &bytebuffer[bufferlength], csize);
                bufferlength += csize;
            }
        
            csize = sizeof(si16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_box_pos_with_covar_matrix->x_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(si16);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_box_pos_with_covar_matrix->y_cm, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(si16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->orientation_mrad, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->length_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->length_uncer, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->orientation_uncer, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->width_cm, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(u16);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_box->width_uncer, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    
        csize = sizeof(si32);
        (void)memcpy(&data_box_reference_point_type, &bytebuffer[bufferlength], csize);
        data_box->reference_point_type = (enum CASP_reference_point_type_E)data_box_reference_point_type;
        bufferlength += csize;
    }

    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->time_to_collision_ms, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->object_age_ms, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->distance_to_collision_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->overlap_left_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->overlap_right_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->acceleration_cmps2, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->long_speed_cmps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lat_speed_cmps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->abs_speed_cmps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->track_id, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->classification_prob_pcnt, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->impact_location_pcnt, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_surpressed, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_stopped, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_collision_target_lost, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_seen_by_front_camera, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_countertraffic_or_overtakin, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_classification, &bytebuffer[bufferlength], csize);
    data->classification = (enum CASP_classification_E)data_classification;
    bufferlength += csize;

    return bufferlength;
}
