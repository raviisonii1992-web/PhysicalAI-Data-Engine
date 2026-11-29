/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file cafm_zpy.h
 *
 * \ingroup cafm
 * \brief   CAFM configurations.
 *
 */
 
#ifndef I_CAFM_ZPY_H
#define I_CAFM_ZPY_H

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"

#include "cafc_zpy.h"
#include "serl_caf_data_ids.h"

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                       Static module configuration                          */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/
struct CAFM_zpy_data_dummy_S {
    u8 data[1U +
#    if (F_DAS_CAFS_AEB_1 == F_DAS_ON)
                            SERL_CAF_CAFC_COLLISION_TARGET_S_SIZE  +
                            SERL_CAF_CAFC_BRAKE_CONTROL_S_SIZE +
#    endif
#    if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON))
                            SERL_CAF_CAFC_ALERT_STATUS_S_SIZE +
#    endif
#if ((F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON))
                            /* RCTA & FCTA alerts cannot be active at the same time. So just send one of them*/
                            SERL_CAF_CAFC_CTA_ALERT_INFO_S_SIZE +
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
                            SERL_CAF_CAFC_CTA_ALERT_INFO_S_SIZE +
#endif /* (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */
                            0U];
};

#define CAFM_ZPY_STREAM_SIZE (sizeof(struct CAFM_zpy_data_dummy_S))

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

/******************************************************************************/
/*                        Module configuration                                */
/******************************************************************************/

/******************************************************************************/
/*                              Module output                                 */
/******************************************************************************/

/******************************************************************************/
/*                               Module status                                */
/******************************************************************************/
u32 CAFM_GetZipyData(u8* const zpy_buffer, const u32 zpy_buffer_size);

/******************************************************************************/
/*                                    Debug                                   */
/******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif  /* I_CAFM_ZPY_H */
