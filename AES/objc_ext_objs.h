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

/** \file objc_ext_objs.h
 *
 * Sensor position and vehicle motion interpolation module.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * Source:    %PM%
 * Revision:  %PR%
 * Status:    %PS%
 * Author:    jgranitz, SWD
 * Last Edit: %PO%
 * Date:      %PRT%
 * %PCMS_HEADER_SUBSTITUTION_END%
 */

#ifndef I_OBJC_EXT_OBJS_H
#define I_OBJC_EXT_OBJS_H

#include "dstdint.h"
#include "dfloat.h"
#include "capp.h"
#include "gl2dfloat.h"

#include "objc.h"

#ifdef __cplusplus
extern "C"{
#endif

void OBJC_PredictAndEmcPedestrian(struct OBJC_dynamic_object_S* const p_obj,
                                  const struct GL2D_trafo_f32_S* const p_trafo,
                                  const f32 delta_time_sec);

void OBJC_PredictAndEmcPedestrians(struct OBJC_pedestrians_S* const p_pedestrians,
                                   const struct CAPP_position32_S* const p_input_veh_pos,
                                   const u32 timestamp_2us);

void OBJC_PredictAndEmcExtObject(struct OBJC_ext_dyn_object_S* const p_obj,
                                 const struct GL2D_trafo_f32_S* const p_trafo,
                                 const f32 delta_time_sec);

void OBJC_PredictAndEmcExtObjects(struct OBJC_ext_dyn_objects_S* const p_ext_dyn_objects,
                                  const struct CAPP_position32_S* const p_input_veh_pos,
                                  const u32 timestamp_2us);

#ifdef __cplusplus
}
#endif

#endif /* I_OBJC_EXT_OBJS_H */
