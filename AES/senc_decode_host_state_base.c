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

/** \file senc_decode_host_state_base.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_host_state_base_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_host_state_base.c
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

#include "senc_decode_host_state_base.h"



u32 SENC_DecodeHostStateBase(struct CASP_host_state_base_S *data, const u8 bytebuffer[], u32 maxlength)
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

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(f32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->yaw_rate_degps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(f32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->yaw_rate_offset_degps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(f32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->velocity_long_mps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(f32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->velocity_lat_mps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steer_wheel_angle_ddeg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steer_wheel_angle_offset_ddeg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steer_wheel_angle_vel_ddegps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steer_wheel_torque_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->acceleration_long_mmpss, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->acceleration_lat_mmpss, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->hands_off_time_10th_s, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->hands_off_time_internal_10th_s, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->update_count, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_driving_direction, &bytebuffer[bufferlength], csize);
    data->driving_direction = (enum CASP_dr_dir_E)data_driving_direction;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_blinker_info, &bytebuffer[bufferlength], csize);
    data->blinker_info = (enum CASP_blinker_info_E)data_blinker_info;
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->standstill, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->odometrie_valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->steer_wheel_offset_abnormal, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->yaw_rate_abnormal, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->yaw_rate_offset_abnormal, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
