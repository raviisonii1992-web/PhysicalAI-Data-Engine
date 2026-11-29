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

/** dapm_obj_zpy.h
 *
 * Short description for file.
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> dapm_obj_zpy.h         </td></tr>
 * <tr> <td> Revision: </td> <td> 1.0                  </td></tr>
 * <tr> <td> Status:   </td> <td> UNDER_REVIEW         </td></tr>
 * <tr> <td> Author:   </td> <td> Anto Michael, CDV-DSF-Environment Model </td></tr>
 * <tr> <td> Date:     </td> <td> 28 Jun 2022             </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> XXXX                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> <Public/Private/Component>      </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All/Freescale S12X/S12XE/...>  </td></tr>
 * </table>
 */

#ifndef I_DAPM_OBJ_ZPY_H
#define I_DAPM_OBJ_ZPY_H

#include "dstdint.h"
#include "dstdbool.h"

#include "serl_odo_data_ids.h"

#include "objm_zpy.h"

#if (F_DAS_VALEO_DGPS_1 == F_DAS_ON)
# include "serl_obj_data_ids.h"
#endif

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
struct DAPM_obj_zpy_buffer_S
{
    u8 data[0U +
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
            SERL_ODO_ODOC_INPUT_S_SIZE +
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
            SERL_ODO_ODOC_EXT_INPUT_S_SIZE +
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            SERL_ODO_ODOC_OUTPUT_S_SIZE +
#endif
#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# if (F_DAS_SWOF_1 == F_DAS_ON)
            SERL_ODO_OOCC_SWOF_NVM_DATA_S_SIZE +
# endif
# if (F_DAS_WCCA_1 == F_DAS_ON)
            SERL_ODO_OOCC_WCCA_NVM_DATA_S_SIZE +
# endif
#endif
            OBJM_ZPY_STREAM_SIZE +
#if (F_DAS_VALEO_DGPS_1 == F_DAS_ON)
            SERL_OBJ_DGPS_ICH_BUFFER_S_SIZE +
#endif
            0U];
};

#define DAPM_OBJ_ZPY_STREAM_SIZE (sizeof(struct DAPM_obj_zpy_buffer_S))

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

u32 DAPM_ObjGetZpyData(u8* const zpy_buffer, const u32 zpy_buffer_size);
void DAPM_ObjRecordZpySensorInput(const bool_T record);

#ifdef XOBJM_DBG_ENABLE
void DAPM_ObjZpyRecordData(const bool_T record);
#endif /* XOBJM_DBG_ENABLE */

#ifdef __cplusplus
}
#endif

#endif  /* I_DAPM_OBJ_ZPY_H */
