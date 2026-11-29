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

/** \file senc_encode_ext_aeb_ess_input.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_ext_aeb_ess_input_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_ext_aeb_ess_input.c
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

#include "senc_encode_ext_aeb_ess_input.h"



u32 SENC_EncodeExtAebEssInput(u8 bytebuffer[], u32 maxlength, const struct CASP_ext_aeb_ess_input_S *data)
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

    assert(maxlength >= (26));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(si16);
    (void)memcpy(&bytebuffer[bufferlength], &data->decel_request_cmps2, csize);
    bufferlength += csize;

    csize = sizeof(u16);
    (void)memcpy(&bytebuffer[bufferlength], &data->time_to_collision_ms, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_aeb_state = (si32)data->aeb_state;
    (void)memcpy(&bytebuffer[bufferlength], &data_aeb_state, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_aeb_trigger_source = (si32)data->aeb_trigger_source;
    (void)memcpy(&bytebuffer[bufferlength], &data_aeb_trigger_source, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_decel_state = (si32)data->decel_state;
    (void)memcpy(&bytebuffer[bufferlength], &data_decel_state, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->aeb_target_id, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_aeb_warning, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_aeb_braking, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->is_aeb_available, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
