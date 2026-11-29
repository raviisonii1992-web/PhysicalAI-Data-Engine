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

/** \file senc_decode_esab_dbg_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct ESAB_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_esab_dbg_data.c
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

#include "senc_decode_esab_dbg_data.h"



u32 SENC_DecodeEsabDbgData(struct ESAB_dbg_data_S *data, const u8 bytebuffer[], u32 maxlength)
{
    u32 bufferlength;
    u32 csize;

    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->dummy, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
