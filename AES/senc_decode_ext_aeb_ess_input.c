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

/** \file senc_decode_ext_aeb_ess_input.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_ext_aeb_ess_input_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_ext_aeb_ess_input.c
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

#include "senc_decode_ext_aeb_ess_input.h"



u32 SENC_DecodeExtAebEssInput(struct CASP_ext_aeb_ess_input_S *data, const u8 bytebuffer[], u32 maxlength)
{
    u32 bufferlength;
    u32 csize;
    si32 data_aeb_state;
    si32 data_aeb_trigger_source;
    si32 data_decel_state;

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
    
    csize = sizeof(u32);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->timestamp_us, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->decel_request_cmps2, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->time_to_collision_ms, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_aeb_state, &bytebuffer[bufferlength], csize);
    data->aeb_state = (enum CASP_aeb_state_E)data_aeb_state;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_aeb_trigger_source, &bytebuffer[bufferlength], csize);
    data->aeb_trigger_source = (enum CASP_aeb_trigger_source_E)data_aeb_trigger_source;
    bufferlength += csize;

    csize = sizeof(si32);
    (void)memcpy(&data_decel_state, &bytebuffer[bufferlength], csize);
    data->decel_state = (enum CASP_brake_request_state_E)data_decel_state;
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->aeb_target_id, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->update_count, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_aeb_warning, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_aeb_braking, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->is_aeb_available, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->valid, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
