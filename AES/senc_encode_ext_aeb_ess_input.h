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

/** \file senc_encode_ext_aeb_ess_input.h
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_ext_aeb_ess_input_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_ext_aeb_ess_input.h
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#ifndef I_SENC_ENCODE_EXT_AEB_ESS_INPUT_H
#define I_SENC_ENCODE_EXT_AEB_ESS_INPUT_H

#include "pro_hash.h"
#include "casp_ext.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 SENC_EncodeExtAebEssInput(u8 bytebuffer[], u32 maxlength, const struct CASP_ext_aeb_ess_input_S *data);

#ifdef __cplusplus
}
#endif

#endif /* I_SENC_ENCODE_EXT_AEB_ESS_INPUT_H */
