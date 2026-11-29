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

/** \file senc_encode_road_model.h
 * \ingroup BDEC
 * \brief Auto Generated Header to encode struct CASP_road_model_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_encode_road_model.h
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#ifndef I_SENC_ENCODE_ROAD_MODEL_H
#define I_SENC_ENCODE_ROAD_MODEL_H

#include "pro_hash.h"
#include "casp_lne.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 SENC_EncodeRoadModel(u8 bytebuffer[], u32 maxlength, const struct CASP_road_model_S *data);

#ifdef __cplusplus
}
#endif

#endif /* I_SENC_ENCODE_ROAD_MODEL_H */
