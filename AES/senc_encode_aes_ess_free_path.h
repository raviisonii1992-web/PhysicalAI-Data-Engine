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

/** \file senc_encode_aes_ess_free_path.h
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_aes_ess_free_path_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_aes_ess_free_path.h
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#ifndef I_SENC_ENCODE_AES_ESS_FREE_PATH_H
#define I_SENC_ENCODE_AES_ESS_FREE_PATH_H

#include "pro_hash.h"
#include "casp_ext.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 SENC_EncodeAesEssFreePath(u8 bytebuffer[], u32 maxlength, const struct CASP_aes_ess_free_path_S *data);

#ifdef __cplusplus
}
#endif

#endif /* I_SENC_ENCODE_AES_ESS_FREE_PATH_H */
