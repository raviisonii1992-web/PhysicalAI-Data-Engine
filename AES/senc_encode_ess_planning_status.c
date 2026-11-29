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

/** \file senc_encode_ess_planning_status.c
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_ess_planning_status_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_ess_planning_status.c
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

#include "senc_encode_ess_planning_status.h"



u32 SENC_EncodeEssPlanningStatus(u8 bytebuffer[], u32 maxlength, const struct CASP_ess_planning_status_S *data)
{
    u32 bufferlength;
    u32 csize;
    si32 data_blocking_reason;
    si32 data_ess_steering_request;

    assert(sizeof(bool_T) == (1));
    assert(sizeof(si32) == (4));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    assert(maxlength >= (18));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(u32);
    (void)memcpy(&bytebuffer[bufferlength], &data->timestamp_us, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_ess_steering_request = (si32)data->ess_steering_request;
    (void)memcpy(&bytebuffer[bufferlength], &data_ess_steering_request, csize);
    bufferlength += csize;

    csize = sizeof(si32);
    data_blocking_reason = (si32)data->blocking_reason;
    (void)memcpy(&bytebuffer[bufferlength], &data_blocking_reason, csize);
    bufferlength += csize;

    csize = sizeof(u8);
    (void)memcpy(&bytebuffer[bufferlength], &data->update_count, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->ess_active, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->maneuver_executed, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->return_maneuver_executed, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->heading_alignment_complete, csize);
    bufferlength += csize;

    csize = sizeof(bool_T);
    (void)memcpy(&bytebuffer[bufferlength], &data->valid, csize);
    bufferlength += csize;

    return bufferlength;
}
