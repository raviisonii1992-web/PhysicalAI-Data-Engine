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

/** \file senc_encode_oncd_dbg_data.h
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct ONCD_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_oncd_dbg_data.h
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#ifndef I_SENC_ENCODE_ONCD_DBG_DATA_H
#define I_SENC_ENCODE_ONCD_DBG_DATA_H

#include "pro_hash.h"
#include "oncd_dbg.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 SENC_EncodeOncdDbgData(u8 bytebuffer[], u32 maxlength, const struct ONCD_dbg_data_S *data);

#ifdef __cplusplus
}
#endif

#endif /* I_SENC_ENCODE_ONCD_DBG_DATA_H */
