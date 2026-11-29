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


/** \file DAPM_V_L.H
 *
 * Internal interfaces of the module DAPM_VCT. Only to be used by the integration layer inside DAS.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> %PO% </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Private                         </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

#ifndef I_DAPM_V_L_H
#define I_DAPM_V_L_H

#include "dapm_svc.h"
#include "dapm_typ.h"
#include "dapm_cfg.h"

#if (F_DAS_FUN_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#endif

#include "vctc_lat.h"
#include "vctc_lot.h"
#include "odoc.h"

#ifdef __cplusplus
extern "C"
{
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
/**
 * defines the input data structure necessary to run an update cycle of the dapm_vct mini-DAPM. Must be filled
 * by the application or by the main-DAPM.
 */
struct DAPM_vct_input_S
{
    const struct DAPM_veh_input_S *veh_in;
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    const struct VCTC_lat_lot_ctrl_input_S *fun_in;
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_input_S *odot_in;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_ext_input_S *odot_ext_in;
#endif
    struct DAPM_svc_update_S update_info;
};
/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/**
 * \name Runnables for system integration
 *  @{
 */
void DAPM_VctInit(void);
void DAPM_VctUpdate(const struct DAPM_vct_input_S *dapm_vct_input);
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
bool_T DAPM_VctSetCfg(const struct DAPM_vctm_cfg_S *vctl_cfg, const struct DAPM_odom_cfg_S *odot_cfg,
                      const struct DAPM_iebm_cfg_S *iebm_cfg,
                      const struct DAPM_dapm_cfg_S *dapm_cfg);
#endif
/** @} */
/**
 * \name VCTL / DAPM_VCT output object access
 * @{
 */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
void DAPM_VctGetOutputObjPtrs(const struct DAPM_vct_output_obj_S **dapm_vct_obj);
#endif
const struct DAPM_state_data_S *DAPM_VctGetStateData(void);
/** @} */

bool_T DAPM_VctIsSafetyFaultDetected(void);

#if ((F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON))
void DAPM_VctCollectZipyData(
#  if ((F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON))
        enum DAPM_zipy_mode_E zipy_mode
#  else
        void
#  endif
    );
#endif


#ifdef __cplusplus
}
#endif
#endif  /* I_DAPM_V_L_H */
