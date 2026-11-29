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

/** \file DAPM_VCT.H
 *
 * Distibuted integration of VCTL into DAPM.
 */

/* %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> %PO% </td></tr>
 * <tr> <td> Date:     </td> <td> %PRT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public                          </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

#ifndef I_DAPM_VCT_H
#define I_DAPM_VCT_H


#if (F_DPL_DAS_FUN == F_DAS_OFF)
#include "odoc.h"
#endif

#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
#  include "vctc.h"
#  include "vctc_lot.h"
#  include "vctm.h"
#endif

#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
#    include "vctc_zpy.h"
#  endif
#  include "colc_zpy.h"
#  include "dapm_fun_zpy.h"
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
#define DAPM_MAX_VEL_DATA 1
/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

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
 * \anchor DapmVctVehicleControl
 * \name Vehicle Control
 * @{
 */
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
si16 DAPM_GetCmdSteeringOutputFront(void);
bool_T DAPM_GetCmdSteeringOutputRear(si16 *p_steering_output);
void DAPM_SetSteeringMode(bool_T steering_mode);
bool_T DAPM_GetSteeringMode(void);
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
enum CAPP_dr_dir_E DAPM_GetCmdTransmissionDir(void);
#endif
#if ((F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) || (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
si16 DAPM_GetCmdAcceleration(void);
#endif
#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
si16 DAPM_GetCmdSteeringTorqueFront(void);
#endif
/** @} */
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
u8 DAPM_GetVelMaxData(struct VCTC_vmax_data_S * p_vel_max);
void DAPM_SetMaxManVelo10thKph(u8 max_maneuver_velo_10th_kph);
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
u8 DAPM_GetVelTargetData(struct VCTC_vtarget_data_S * p_vel_target);
#endif
u8 DAPM_GetControlOutputToken(void);
/**
 * \anchor DapmVctManeuverControl
 * \name Maneuver Control
 * @{
 */
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
enum VCTC_lot_ctrl_action_E DAPM_GetLotCtrlAction(void);
si16 DAPM_GetDistToHint(enum CAPP_dr_dir_E *out_used_direction);
si16 DAPM_GetDistToCollision(enum CAPP_dr_dir_E *out_used_direction);
si16 DAPM_GetDistToStop(enum CAPP_dr_dir_E *out_used_direction);
bool_T DAPM_IsStandstillSteerFinished(void);
si16 DAPM_GetWheelAngControlLag(void);
si16 DAPM_GetDiffToTargetWA(void);

u8 DAPM_GetVelConstrPath(struct VCTC_vel_constr_data_S *p_vel_constr_path);
u8 DAPM_GetVelConstrDistToObjPath(struct VCTC_vel_constr_data_S *p_vel_constr_DistToObjPath);

#endif

#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
void DAPM_VctGetDapmZpyVctData(struct DAPM_zpy_vct_data_S* zpy_vct_data);
void DAPM_VctGetVctcZpyData(struct VCTC_zpy_data_S* vctc_zpy_data);
#endif

#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
bool_T DAPM_IsEmergencyBrakeRequired(void);
bool_T DAPM_IsEmergencyBrakeImminent(void);
bool_T DAPM_IsEmergencyBrakeInhibited(void);
bool_T DAPM_IsBrakePrefillRequired(void);

void DAPM_SetBrakingFormulaDeceleration(const u16 deceleration_mm_s2);
u16 DAPM_GetBrakingFormulaDeceleration(void);
#ifdef XDAPM_DBG_ENABLE
si16 DAPM_GetDTCThreshold(void);
si16 DAPM_GetCurrentAcceleration(void);
#endif

struct VCTC_recfg_braking_S DAPM_GetReconfigureBraking(void);
bool_T DAPM_SetReconfigureBraking(const struct VCTC_recfg_braking_S* const p_recfg);
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
bool_T DAPM_IsComfortBrakeRequired(void);
#endif

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
bool_T DAPM_IsSteerToTargetActive(void);
bool_T DAPM_GetTargetSteerTime(u16 *target_steer_time_100ms);
#endif

/** @} */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
/**
 * \anchor DapmVctOdometry
 * \name Odometry
 * @{
 */
#  if (F_DPL_DAS_FUN == F_DAS_OFF)
void DAPM_VctGetOdomOutput(struct ODOC_output_S *odom_instance);
#  endif

si16 DAPM_ConvSwaToWa(si16 swa);
si16 DAPM_ConvWaToSwa(si16 wa_si16f);
/** @} */
#endif

#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
/**
 * Return whether an engine cut off is needed.
 */
bool_T DAPM_IsAcceleratorPedalInhibitionRequired(void);
#endif

#  if (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
void DAPM_GetWaypointProfilerData(struct VCTC_waypoint_profile_data_S* p_waypoint_profile_data);
#  endif /* (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) */

#ifdef __cplusplus
}
#endif
#endif  /* #ifndef I_DAPM_VCT_H */
