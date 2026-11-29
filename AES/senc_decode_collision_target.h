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

/** \file senc_decode_collision_target.h
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct CASP_collision_target_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_collision_target.h
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#ifndef I_SENC_DECODE_COLLISION_TARGET_H
#define I_SENC_DECODE_COLLISION_TARGET_H

#include "pro_hash.h"
#include "casp_rat.h"
#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 SENC_DecodeCollisionTarget(struct CASP_collision_target_S *data, const u8 bytebuffer[], u32 maxlength);

#ifdef __cplusplus
}
#endif

/* This block will be enabled as soon it is included by a cpp that is part of a target depending of Qt Core */
#ifdef QT_CORE_LIB
extern "C++" {
#include <qmetatype.h>

Q_DECLARE_METATYPE(CASP_collision_target_S)

} /* extern "C++" */
#endif /* QT_CORE_LIB */


#endif /* I_SENC_DECODE_COLLISION_TARGET_H */
