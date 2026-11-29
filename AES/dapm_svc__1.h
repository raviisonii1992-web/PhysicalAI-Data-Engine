/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */

/** \file DAPM_SVC.H
 *
 * Service functions of DAPM.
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


#ifndef I_DAPM_SVC_H
#define I_DAPM_SVC_H
#include "dapm_cfg.h"
#include "dapm_typ.h"
#include "dapm_zpy.h"

#include "capp.h"
#include "gl2d_types.h"

#if ((F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || \
     (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON) || (F_DAS_DDP_1 == F_DAS_ON))
#  include "ulfc.h"
#  if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
#    include "usfm.h"
#  endif
#endif

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
#  include "odom.h"
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
#  include "odom_ext.h"
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#include "odoc.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif
/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
/* defines the STRS table size */
#ifndef XDAPM_STRS_TABLE_SIZE
#  define DAPM_TABLE_SIZE_STRS 16
#else
#  define DAPM_TABLE_SIZE_STRS XDAPM_STRS_TABLE_SIZE
#endif

#if (F_DAS_ERRT_1 == F_DAS_ON)
#define DAPM_LOC_ERRT_ENTRIES 3
#endif

#if ((F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) ||\
     (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
#  define DAPM_SEND_ZPY_DATA
#endif

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/

/**
 * defines a structure carrying update information to be used in the input data for a distributed mini-DAPM.
 */
struct DAPM_svc_update_S
{
    bool_T goto_updating; /**< go to subsystem-update */
    bool_T goto_standby; /**< bring mini-DAPM to standby */
    bool_T goto_shutdown; /**< shutdown mini-DAPM */
};

/**
 * defines a type for an ultra-sonic sensor installation.
 */
#if (F_DAS_ULS_1 == F_DAS_ON)
struct DAPM_svc_us_sensor_S
{
    struct GL2D_frame_S pose;   /**< the position and the angle of the sensor in vehicle coordinates. */
    u8 height_cm;               /**< the installation height in cm. */
    u8 type;                    /**< the type of the sensor. */
#if (F_DAS_DDP_1 == F_DAS_ON)
    enum ULFC_sens_mount_type_E mount_type;
#endif
    enum CAPP_spatial_alloc_E spatial_alloc;
};
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */

#if (F_DAS_ERRT_1 == F_DAS_ON)
struct DAPM_svc_errt_data_S
{
    struct ERRT_error_ctrl_S errt_instance;
    struct ERRT_error_S errt_buffer[DAPM_LOC_ERRT_ENTRIES];
#  ifdef DAPM_SEND_ZPY_DATA
    struct ERRT_error_ctrl_S errt_instance_zpy;
    struct ERRT_error_S errt_buffer_zpy[ERRT_ZPY_MAX_NUM_ERRTS];
#  endif
};
#endif
/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/
#if (F_DAS_ULS_1 == F_DAS_ON)
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_0_4)
#    define DAPM_NUM_SENSORS_FRONT 0
#    define DAPM_NUM_SENSORS_REAR 4
#  elif (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_4_4)
#    define DAPM_NUM_SENSORS_FRONT 4
#    define DAPM_NUM_SENSORS_REAR 4
#  elif (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6)
#    define DAPM_NUM_SENSORS_FRONT 6
#    define DAPM_NUM_SENSORS_REAR 6
#  elif (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
#    define DAPM_NUM_SENSORS_FRONT 6
#    define DAPM_NUM_SENSORS_REAR 6
#    define DAPM_NUM_SENSORS_LEFT 6
#    define DAPM_NUM_SENSORS_RIGHT 6
#  elif (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_8_8)
#    define DAPM_NUM_SENSORS_FRONT 8
#    define DAPM_NUM_SENSORS_REAR 8
#  else
#    error A_DAS_ULS_SENS_CFG needs to be defined to either F_DAS_ULS_SENS_CFG_4_4, F_DAS_ULS_SENS_CFG_6_6, \
           F_DAS_ULS_SENS_CFG_6_6_6_6, F_DAS_ULS_SENS_CFG_8_8, F_DAS_ULS_SENS_CFG_0_4
#  endif
#endif

#define DAPM_MAX_SUPP_SENSORS_PER_SIDE 8

#if ((F_DAS_ULS_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
#  define DAPM_MAX_DOOR_SENSORS_PER_SIDE 6
#endif

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/**
 * \name Vehicle dependent configuration interface support
 * @{
 */
#if (F_DAS_ULS_1 == F_DAS_ON)
u8 DAPM_SvcGetSensorCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id);
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
u8 DAPM_SvcGetSensorDoorCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id);
#  endif
#  if (F_DAS_DDP_1 == F_DAS_ON)
u8 DAPM_SvcGetSensorDdpCfg(struct DAPM_svc_us_sensor_S *p_sensor_cfg, const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        enum DAPM_sensor_group_cfg_id_E group_id);
#  endif
bool_T DAPM_SvcIsNumSensorsAccepted(u8 num_sens_rear, u8 num_sens_front, const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#  if (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)
bool_T DAPM_SvcIsNumDoorSensorsAccepted(u8 num_sens_right, u8 num_sens_left, const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#  endif
bool_T DAPM_SvcIsSensorPoseAccepted(const struct DAPM_svc_us_sensor_S *p_sensor_cfg);
#  if ((F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
void DAPM_SvcFillUlfcSensorGrps(struct ULFC_sensors_S *p_sensor_grps, const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#  endif
#  if ((F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void DAPM_SvcFillUsfmSensorGrps(struct USFM_sensors_cfg_S *p_sensor_grps, const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#  endif
#endif /* (F_DAS_ULS_1 == F_DAS_ON) */
void DAPM_SvcFillVehicleGeometry(struct CAPP_vehicle_geometry_S *p_vehicle_cfg,
                                 const struct DAPM_dapm_cfg_S *p_dapm_cfg);
/** @} */

/**
 * \name Park mode classifier
 * @{
 */
#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
bool_T DAPM_SvcIsExplorationModeSet(enum DAPM_active_operator_E active_operator);
#endif
/** @} */

/**
 * \name State management for mini-DAPMs
 * @{
 */
void DAPM_SvcSwitchStatePre(struct DAPM_state_data_S *curr_dapm_state, const struct DAPM_svc_update_S *update_info);
void DAPM_SvcSwitchStatePost(struct DAPM_state_data_S *curr_dapm_state, enum CAPP_state_E gss_state,
                             enum CAPP_error_code_E gss_error_code, bool_T fusa_flag);
/** @} */
bool_T DAPM_SvcIsReverseGearIn(enum CAPP_gear_lever_position_E gear_lever_pos);

/**
 * \name Helper functions for odometry filling
 *  @{
 */

#if (F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void DAPM_SvcFillCommonOdomCfg(struct ODOC_vehicle_common_config_S *veh_common_cfg,
    struct ODOC_cast_common_cfg_S *cast_common_cfg, const struct DAPM_odom_cfg_S *odot_cfg,
    const struct DAPM_dapm_cfg_S *dapm_cfg);
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void DAPM_SvcFillInternalOdomCfg(struct ODOM_cfg_S *odom_cfg_res, const struct DAPM_odom_cfg_S *odot_cfg,
    const struct DAPM_dapm_cfg_S *dapm_cfg);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void DAPM_SvcFillExternalOdomCfg(struct ODOM_ext_cfg_S *odom_ext_cfg_res, const struct DAPM_odom_cfg_S *odot_cfg);
#endif

/** @} */

#if (F_DAS_ERRT_1 == F_DAS_ON)
bool_T DAPM_SvcInitializeErrt(struct DAPM_svc_errt_data_S *errt_data, enum ERRT_error_handle_level_E error_level);
#  ifdef DAPM_SEND_ZPY_DATA
void DAPM_SvcFillZpyErrtData(struct ERRT_zipy_data_S *zpy_errt_data, struct ERRT_error_ctrl_S *errt_instance_zpy);
#  endif
#endif

bool_T DAPM_SvcUpdateSafetyFlag(struct DAPM_state_data_S *state_obj,
        const struct DAPM_state_data_S *submodule_states, u8 submodule_states_size);
u8 DAPM_SvcConvertSensorSrcFilter(const struct DAPM_sensor_src_filter_S sen_src_filter);
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON)
bool_T DAPM_SvcVehInSafetyCheck(const struct DAPM_veh_input_S *veh_in,
        const struct ODOC_common_input_S *odot_common_input);
#endif

#ifdef __cplusplus
}
#endif
#endif  /* #ifndef I_DAPM_SVC_H */
