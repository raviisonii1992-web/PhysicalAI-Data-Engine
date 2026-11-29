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

/** \file senc_encode_host_state_base.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_host_state_base_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_host_state_base.c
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

#include "senc_encode_host_state_base.h"



u32 SENC_EncodeHostStateBase(u8 bytebuffer[], u32 maxlength, const struct CASP_host_state_base_S *data)
{
    u32 bufferlength;
    u32 csize;
    si32 data_blinker_info;
    si32 data_driving_direction;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(f32) == (4));
    assert(sizeof(si16) == (2));
    assert(sizeof(si32) == (4));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (51));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(f32);
    (void)memcpy(&bytebuffer[bufferlength], &data->yaw_rate_degps, csize);
    bufferlength += csize;

    csize = sizeof(f32);
    (void)memcpy(&bytebuffer[bufferlength], &data->yaw_rate_offset_degps, csize);
    bufferlength += csize;

    csize = sizeof(f32);
    (void)memcpy(&bytebuffer[bufferlength], &data->velocity_long_mps, csize);
    bufferlength += csize;

    csize = sizeof(f32);
    (void)memcpy(&bytebuffer[bufferlength], &data->velocity_lat_mps, csize);
    bufferlength += csize;

    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steer_wheel_angle_ddeg, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steer_wheel_angle_offset_ddeg, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steer_wheel_angle_vel_ddegps, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->steer_wheel_torque_mnm, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->acceleration_long_mmpss, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->acceleration_lat_mmpss, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->hands_off_time_10th_s, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->hands_off_time_internal_10th_s, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_driving_direction = (si32)data->driving_direction;
    (void)memcpy(&bytebuffer[bufferlength], &data_driving_direction, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_blinker_info = (si32)data->blinker_info;
    (void)memcpy(&bytebuffer[bufferlength], &data_blinker_info, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->standstill, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->odometrie_valid, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->steer_wheel_offset_abnormal, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->yaw_rate_abnormal, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->yaw_rate_offset_abnormal, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
