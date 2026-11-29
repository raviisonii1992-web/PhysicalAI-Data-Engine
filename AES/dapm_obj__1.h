/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */

/** \file DAPM_OBJ.H
 *
 * \brief integrates the OBJD subsystem into DAPM.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Thorsten Seifert, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public                          </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

#ifndef I_DAPM_OBJ_H
#define I_DAPM_OBJ_H

#include "dapm_svc.h"
#include "dapm_typ.h"
#include "dapm_cfg.h"

#include "objc.h"
#if (F_DAS_MAP_RADAR_CAN_FD_INPUT_1 == F_DAS_ON)
#  include "objc_rad.h"
#endif

#if (F_DAS_MAP_ME_FCAM_SPI_RAW_1 == F_DAS_ON)
#  include "objc_me4_inp.h"
#endif

#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
#  include "ulfc.h"
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  include "zpyc.h"
#endif

#include "odoc.h"

#if ((F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_BOX_3_5 == F_DAS_ON) || (F_DAS_MAP_SVC_LINES_3_5 == F_DAS_ON))
#  include "objc_cam_inp_cv3_5.h"
#endif

#if (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON)
#  include "objc_cam_inp_nform_cv3_5.h"
#endif
#if (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
#  include "objc_cam_inp.h"
#endif
#if (F_DAS_MAP_NFORM_STATIC_INPUT_1 == F_DAS_ON) || (F_DAS_MAP_CV3_DYN_INPUT_1 == F_DAS_ON) || \
    (F_DAS_MAP_CV3_PSMD_INP_1 == F_DAS_ON) || (F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON)
# include "objc_cam_inp_cv3.h"
#endif
#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
#include "objc_lsr.h"
#endif
#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
#include "objc_vloc.h"
# if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
#  include "objc_slm.h"
#  include "objc_vslm.h"
# endif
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
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/
/**
 * defines the input data structure necessary to run an update cycle of the dapm_vct mini-DAPM. Must be filled
 * by the application or by the main-DAPM.
 */

struct DAPM_obj_input_S
{
#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    const struct ULFC_feature_freespace_S *feature_freespace[A_DAS_RX_NUM_FEATURE_FREESPACE];
# if ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON))
    /* This is the hearbeat message to say that the ULS system is alive */
    const struct DAPM_uls_output_obj_S *uls_out_obj;
# endif
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_input_S *odot_in;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_ext_input_S *odot_ext_in;
#endif
    struct DAPM_svc_update_S update_info;
    struct DAPM_lsms_out_obj_in_S lsms_out_obj_in;
    const struct GNSS_data_S *gps_data; /**< current position in global positioning system coordinates */
};

struct DAPM_obj_state_data_S
{
    struct DAPM_state_data_S state_obj;                             /**< DAPM subsystem state */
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
void DAPM_ObjInit(void);
void DAPM_ObjUpdate(const struct DAPM_obj_input_S *dapm_obj_input);

bool_T DAPM_ObjSetCfg(const struct DAPM_dapm_cfg_S *dapm_cfg,
                      const struct DAPM_odom_cfg_S *odom_cfg,
                      const struct DAPM_objm_cfg_S *objm_cfg);
const struct DAPM_obj_state_data_S *DAPM_ObjGetStateData(void);
void DAPM_ObjGetOdomState(enum CAPP_state_E* state, enum CAPP_error_code_E* error);

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
bool_T DAPM_ObjIsInExtOdomMode(void);
#endif

/**
 * \anchor Odometry
 * \name Odometry Output
 * @{
 */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
const struct ODOC_output_S *DAPM_ObjGetOdomOutput(void);
# if (F_DAS_ODOMETRY_1 == F_DAS_ON)
const struct ODOC_input_S* DAPM_ObjGetOdomIntInput(void);
const struct ODOC_input_S* DAPM_ObjGetOriginalOdomIntInput(void);
# endif
# if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
const struct ODOC_ext_input_S* DAPM_ObjGetOdomExtInput(void);
# endif
const struct ODOC_common_input_S *DAPM_ObjGetOdomCommonInput(void);
void DAPM_GetGlobalVehiclePosition(struct CAPP_position32_S *p_pos);
bool_T DAPM_IsVehicleStandstill(void);
u16 DAPM_GetSpeed100thKmh(void);
bool_T DAPM_IsOdometrieCorrect(void);

#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && (F_DAS_SWOF_1 == F_DAS_ON))
bool_T DAPM_GetNvmSwofData(u8* byte_array, u32* byte_array_length);
bool_T DAPM_SetNvmSwofData(const u8* byte_array, const u32 byte_array_length);
#endif

#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && (F_DAS_WCCA_1 == F_DAS_ON))
bool_T DAPM_GetNvmWccaData(u8* byte_array, u32* byte_array_length);
bool_T DAPM_SetNvmWccaData(const u8* byte_array, const u32 byte_array_length);
#endif

#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
bool_T DAPM_SetNvmOopsData(const u8* const nvm_data, const u8 num_data_size);
bool_T DAPM_GetNvmOopsData(u8* const nvm_data, const u8 num_data_size);
#ifndef XOOPS_DBG_ENABLE
bool_T DAPM_GetNvmOopsDataInternal(u8* const nvm_data, const u8 num_data_size);
#endif
#endif
#endif

/**
 * \anchor DAPM_SetFusSensorSources
 * \name Map Interface
 * @{
 */
void DAPM_SetFusSensorSources(u8 sta_sens_src_bm, u8 dyn_sens_src_bm, u8 dyn_ext_sens_src_bm);
/**
 * \anchor DapmMapData
 * \name Map Interface
 * @{
 */
void DAPM_ClearMap(void);
/**
 * \anchor DAPM_GetLastUlsInputsTimestamp2us
 * \name Map Interface
 * @{
 */
u32 DAPM_GetLastUlsInputsTimestamp2us(void);

/**
 * \anchor DapmFunRequiredCameraData
 * \name Required interfaces to provide camera data
 * @{
 */
#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
/**
 * callback to receive the slam input data from the camera for VSLAM (part of home trajectory following functionality).
 * \param [out] p_vmac_vslam_inp a pointer to be filled with the input data for the VSLAM algorithm.
 */
void XDAPM_RxVslamInput(struct OBJC_slm_vslam_input_S *p_vmac_vslam_inp);
extern void XDAPM_TxVslamOutput(const struct OBJC_slm_vslam_output_S *vslam_out);
#endif


#if (F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
void DAPM_SetWheelCircumferenceMm(u16 circumference);
#endif

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
/**
 * Cyclic update function (that handles mainly TREX and TOOR).
 */
void DAPM_ObjUpdateTask1(void);

/**
 * Interface to exit OBJM_UpdateTask1 (stop waiting for OBJM_UpdateTask0).
 * To be called if OBJM_UpdateTask0 was not called but OBJM_UpdateTask1 was.
 */
void DAPM_ObjStopWait();
/**
 * Interface to check if Task1 is complete.
 */
void DAPM_ObjFinishTask1AndReturn();
#endif /* (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON) */

/** @} */

/** @} */


#ifdef __cplusplus
}
#endif

#endif  /* #ifndef I_DAPM_OBJ_H */
