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


/** \file zipy.h
 *
 * Kalman odometry online learner.
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Anto Michael, DSF </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> XXXX                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All>                           </td></tr>
 * </table>
 */

#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "zipy_rad.h"
#include "dapm_tsk.h"

#include "serl_dstd.h"

#include "objm.h"
#include "objm_loc.h"
#include "serl_obj_objc_zpy.h"

#include "spoc.h"

#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
#include "cafc.h"
#endif /* (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

static struct zpy_rad_S
{
    struct SPOC_metadata_S spoc_metadata;
    u8 seq_counter;
    u8 is_initialized;
}zpy_rad;

#define ZPY_RAD_SPOC_CHUNK_SIZE 50

u16 ZIPY_RadGetCanFdData(u8* const zpy_buffer, const u16 zpy_buffer_size)
{
    u16 current_serl_pos = 0;

    if (zpy_rad.is_initialized != 1)
    {
        memset(&zpy_rad, 0, sizeof(zpy_rad));

        SPOC_Init(&zpy_rad.spoc_metadata, ZPY_RAD_SPOC_CHUNK_SIZE);
        zpy_rad.is_initialized = 1;
    }

    const struct DAPM_config_S* ptr_das_cfg;
    bool_T is_config_valid = XDAPM_GetPtrToDapmCfg(&ptr_das_cfg);

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    const struct DADI_full_cfg_S* ptr_adsp_cfg;
    is_config_valid = is_config_valid && XDAPM_GetPtrToAdspCfg(&ptr_adsp_cfg);
#endif

    if (is_config_valid && (OBJM_GetState() != CAPP_STATE_ERROR))
    {
        zpy_rad.seq_counter++;

        struct SPOC_data_S spoc_data;
        SPOC_GetNextData(&zpy_rad.spoc_metadata, &spoc_data, ptr_das_cfg
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                         , ptr_adsp_cfg
#endif
                        );

        memcpy(&zpy_buffer[current_serl_pos], &spoc_data.data[0], ZPY_RAD_SPOC_CHUNK_SIZE);
        current_serl_pos += ZPY_RAD_SPOC_CHUNK_SIZE;

#if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON) || (F_DAS_MAP_EXTD_TARGET_TRACKER_1 == F_DAS_ON))
        struct OBJC_zpy_rad_objects_S zpy_rad_objects;
        OBJM_LocFillZpyRadData(&zpy_rad_objects);
        current_serl_pos += SERL_OBJ_EncodeStruct_OBJC_zpy_rad_objects_S(&zpy_buffer[current_serl_pos], zpy_buffer_size - current_serl_pos, &zpy_rad_objects);
#endif /* ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON) || (F_DAS_MAP_EXTD_TARGET_TRACKER_1 == F_DAS_ON)) */
        
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
        struct CAFC_alert_status_S alert_status;

        CAFC_GetAlertStatus(&alert_status);
        current_serl_pos += SERL_CAF_EncodeStruct_CAFC_alert_status_S(
                &zpy_buffer[current_serl_pos],
                zpy_buffer_size - current_serl_pos, &alert_status);
#endif /* (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

        /* Repackage data */
        const u8 mask0 = (zpy_rad.seq_counter & 0x1U) ? 0x80U : 0x00U;
        const u8 mask1 = (zpy_rad.seq_counter & 0x2U) ? 0x80U : 0x00U;
        const u8 num_packages = ((current_serl_pos - 1) / 62) + 1;

        for (si16 package_id = num_packages - 1; package_id >= 0; package_id--)
        {
            const u8 size_to_copy = (package_id == num_packages - 1) ? current_serl_pos - (package_id * 62) : 62;
            const u16 package_start_pos = package_id*64;

            for (si32 i = (size_to_copy - 1); i >= 0; i--)
            {
                zpy_buffer[package_start_pos+2+i] = zpy_buffer[package_id*62+i];
            }

            zpy_buffer[package_start_pos]     = (package_id + 1) | mask0;
            zpy_buffer[package_start_pos + 1] = num_packages | mask1;
        }
    }

    return current_serl_pos;
}
