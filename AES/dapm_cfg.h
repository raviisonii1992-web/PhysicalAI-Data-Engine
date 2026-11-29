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

/** \file
 *
 * Contains data types needed for the configuration.
 */

/*%PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%  </td></tr>
 * <tr> <td> Author:   </td> <td> %PO%  </td></tr>
 * <tr> <td> Date:     </td> <td> %PRT% </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%

 *
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM configuration definition   </td></tr>
 * <tr> <td> SCOPE:     </td> <td> <Public/Private/Component>      </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All/Freescale S12X/S12XE/...>  </td></tr>
 * </table>
 */

/******************************************************************************/
#ifndef I_DAPM_CFG_H
#define I_DAPM_CFG_H
/******************************************************************************/
#ifdef __cplusplus
extern "C"
{
#endif

#include "dstdint.h"

enum DAPM_sect_point_cfg_id_E
{
    DAPM_SECT_0_P0_CFG_ID_FRONT = 0,
    DAPM_SECT_0_P1_CFG_ID_FRONT,
    DAPM_SECT_1_P1_CFG_ID_FRONT,
    DAPM_SECT_2_P1_CFG_ID_FRONT,
    DAPM_SECT_3_P1_CFG_ID_FRONT,
    DAPM_SECT_0_P0_CFG_ID_REAR,
    DAPM_SECT_0_P1_CFG_ID_REAR,
    DAPM_SECT_1_P1_CFG_ID_REAR,
    DAPM_SECT_2_P1_CFG_ID_REAR,
    DAPM_SECT_3_P1_CFG_ID_REAR,
    DAPM_SECT_0_P1_CFG_ID_SIDE,
    DAPM_SECT_1_P1_CFG_ID_SIDE,
    DAPM_SECT_2_P1_CFG_ID_SIDE,
    DAPM_SECT_3_P1_CFG_ID_SIDE,
    DAPM_SECT_4_P1_CFG_ID_SIDE,
    DAPM_SECT_5_P1_CFG_ID_SIDE,
    DAPM_SECT_6_P1_CFG_ID_SIDE,
    DAPM_SECT_NUM_POINT_CFG_IDS
};

enum DAPM_sector_attr_cfg_id_E
{
    DAPM_SECT_0_ATTR_CFG_ID_FRONT = 0,
    DAPM_SECT_1_ATTR_CFG_ID_FRONT,
    DAPM_SECT_2_ATTR_CFG_ID_FRONT,
    DAPM_SECT_3_ATTR_CFG_ID_FRONT,
    DAPM_SECT_0_ATTR_CFG_ID_REAR,
    DAPM_SECT_1_ATTR_CFG_ID_REAR,
    DAPM_SECT_2_ATTR_CFG_ID_REAR,
    DAPM_SECT_3_ATTR_CFG_ID_REAR,
    DAPM_SECT_0_ATTR_CFG_ID_SIDE,
    DAPM_SECT_1_ATTR_CFG_ID_SIDE,
    DAPM_SECT_2_ATTR_CFG_ID_SIDE,
    DAPM_SECT_3_ATTR_CFG_ID_SIDE,
    DAPM_SECT_4_ATTR_CFG_ID_SIDE,
    DAPM_SECT_5_ATTR_CFG_ID_SIDE,
    DAPM_SECT_6_ATTR_CFG_ID_SIDE,
    DAPM_SECT_7_ATTR_CFG_ID_SIDE,
    DAPM_SECT_NUM_ATTR_CFG_IDS
};

#if (F_DAS_ULS_1 == F_DAS_ON)
enum DAPM_sensor_group_cfg_id_E
{
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
    DAPM_SENSOR_GROUP_CFG_FRONT_ID = 0,
    DAPM_SENSOR_GROUP_CFG_REAR_ID,
    DAPM_SENSOR_GROUP_CFG_LEFT_ID,
    DAPM_SENSOR_GROUP_CFG_RIGHT_ID
#  else
    DAPM_SENSOR_GROUP_CFG_FRONT_ID = 0,
    DAPM_SENSOR_GROUP_CFG_REAR_ID
#  endif
};
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */

enum DAPM_sensor_cfg_E
{
    DAPM_SENSOR_CFG_CR = 0,
    DAPM_SENSOR_CFG_SR = 1,
    DAPM_SENSOR_CFG_OR = 2,
    DAPM_SENSOR_CFG_IR = 3
};

enum DAPM_thas_mod_cfg_id_E
{
    DAPM_THAS_MOD_CFG_IEBM_ID = 0,
    DAPM_THAS_MOD_CFG_HAPT_ID,
    DAPM_THAS_MOD_CFG_COBR_ID
};

#include "DAPM_config_S.h"
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
#  include "DADI_full_cfg_S.h"
#endif

extern bool_T DAPM_SetDasCfg(const struct DAPM_config_S *das_cfg,
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
const struct DADI_full_cfg_S *dadi_cfg,
#endif
u32 exec_bitmask);

extern bool_T XDAPM_GetPtrToDapmCfg(const struct DAPM_config_S **ptr);
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
extern bool_T XDAPM_GetPtrToAdspCfg(const struct DADI_full_cfg_S **ptr);
#endif
#ifdef __cplusplus
}
#endif
/******************************************************************************/
#endif /* #ifndef I_DAPM_CFG_H */
/******************************************************************************/

