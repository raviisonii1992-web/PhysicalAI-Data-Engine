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

/** \file senc_encode_ess_activation_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_ess_activation_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_ess_activation_data.c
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

#include "senc_encode_ess_activation_data.h"



u32 SENC_EncodeEssActivationData(u8 bytebuffer[], u32 maxlength, const struct CASP_ess_activation_data_S *data)
{
    u32 bufferlength;
    u32 csize;
    si32 data_adj_lane_type_left;
    si32 data_adj_lane_type_right;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (34));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->dist_left_re_cm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->dist_right_re_cm, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->left_lane_curve_radius_bump_m, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->right_lane_curve_radius_bump_m, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->left_lane_curve_radius_looka_m, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->right_lane_curve_radius_looka_m, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->ego_curve_radius_bump_m, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->ego_curve_radius_looka_m, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_adj_lane_type_left = (si32)data->adj_lane_type_left;
    (void)memcpy(&bytebuffer[bufferlength], &data_adj_lane_type_left, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_adj_lane_type_right = (si32)data->adj_lane_type_right;
    (void)memcpy(&bytebuffer[bufferlength], &data_adj_lane_type_right, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_left_lane_bound_crossable, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_right_lane_bound_crossable, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_left_lane_drivable, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_right_lane_drivable, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
