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

/** \file senc_decode_espl_dbg_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct ESPL_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_espl_dbg_data.c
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

#include "senc_decode_espl_dbg_data.h"



u32 SENC_DecodeEsplDbgData(struct ESPL_dbg_data_S *data, const u8 bytebuffer[], u32 maxlength)
{
    struct GL2D_frame_f32_S *data_ego_motion_est;
    struct GL2D_point_f32_S *data_ego_motion_est_p;
    u32 bufferlength;
    u32 csize;

    assert(sizeof(f32) == (4));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    {
        data_ego_motion_est = &data->ego_motion_est;
    
        {
            data_ego_motion_est_p = &data_ego_motion_est->p;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_ego_motion_est_p->x, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        
            csize = sizeof(f32);
            assert((bufferlength + csize) <= maxlength);
            (void)memcpy(&data_ego_motion_est_p->y, &bytebuffer[bufferlength], csize);
            bufferlength += csize;
        }
    
        csize = sizeof(f32);
        assert((bufferlength + csize) <= maxlength);
        (void)memcpy(&data_ego_motion_est->angle_rad, &bytebuffer[bufferlength], csize);
        bufferlength += csize;
    }

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->act_blocking_id, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->max_lat_acc_10th_mps2, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->opt_init_lat_acc_10th_mps2, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->opt_nb_steps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
