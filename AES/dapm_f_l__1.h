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

/** \file DAPM_F_L.H
 * \brief Internal interfaces of the module DAPM_FUN. Only to be used by the integration layer inside DAS.
 */

#ifndef I_DAPM_F_L_H
#define I_DAPM_F_L_H

#include "dapm_svc.h"
#include "dapm_typ.h"
#include "dapm_cfg.h"

#if (F_DAS_ULS_1 == F_DAS_ON)
#  include "dapm_uls_typ.h"
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#endif

#if ((F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) || (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON))
#  include "objc_cam_inp_trailer_cv3_5.h"
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
#  include "dapm_zpy.h"
#  include "odoc.h"
#endif

#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)
#  include "objc_rad.h"
#endif

#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
#  include "gnss.h"
#endif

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
struct DAPM_fun_input_S
{
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    const struct DAPM_vct_output_obj_S *vct_in;
#endif
    const struct DAPM_veh_input_S *veh_in;
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_input_S *odot_in;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_ext_input_S *odot_ext_in;
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    const struct ODOC_output_S *odoc_output;
    const struct ODOC_common_input_S* odoc_common_input;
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

void DAPM_FunInit(void);
void DAPM_FunUpdate(const struct DAPM_fun_input_S *fun_input);

bool_T DAPM_FunSetCfg(
    const struct DAPM_dapm_cfg_S *dapm_cfg,
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    const struct DAPM_film_cfg_S *film_cfg,
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    const struct DAPM_mopm_cfg_S *mopm_cfg,
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    const struct DAPM_colm_cfg_S *colm_cfg,
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    const struct DAPM_vdim_cfg_S *vdim_cfg,
#endif
    const struct DAPM_odom_cfg_S *odom_cfg
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    ,const struct DAPM_gmpm_cfg_S *gmpm_cfg
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    ,const struct DAPM_TANM_cfg_S *tanm_cfg
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    ,const struct DAPM_pflw_cfg_S *const p_pflw_cfg
#endif
    );

const struct DAPM_lsms_out_obj_in_S *DAPM_FunGetLsmsOutObjIn(void);

void DAPM_FunGetOutputObjPtrs(
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
        const struct VCTC_lat_lot_ctrl_input_S **vct_out
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
        ,
#endif
#if   (F_DAS_ULS_1 == F_DAS_ON)
        const struct DAPM_fun_out_uls_in_S **uls_output
#endif
        );

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/** \brief get active operator from dapm_fun */
enum DAPM_active_operator_E DAPM_GetActiveOperator(void);
#endif

bool_T DAPM_FunIsSafetyFaultDetected(void);
const struct DAPM_state_data_S *DAPM_FunGetStateData(void);

/* interfaces needed for Dev-ID generation */
#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
const struct GNSS_position_S *DAPM_FunGetCurrGpsPosition(void);
bool_T DAPM_FunGetCurrGpsPositionValid(void);
#endif
bool_T DAPM_FunBsdNotImplemented(void);

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
void DAPM_FunCollectZipy1Data(void);
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
/**
 * declares the signature of a callback that needs to be implemented by the application to
 * receive the inputs from CV3.5 trailer hitch angle
 * \param[out] p_cv35_hitch_angle - a pointer to the buffer to be filled with trailer angle data.
 */
extern void XDAPM_RxCv35HitchAngleInput(struct OBJC_cam_hitchangle_S* p_cv35_hitch_angle);
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_FunCollectZipy2Data(void);
#endif

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
void DAPM_StopWait(void);
void DAPM_FunUpdateTask1(void);
#endif /*(F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)*/

#ifdef __cplusplus
}
#endif
#endif  /* I_DAPM_F_L_H */
