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
 * Product master sdf header.
 *
 *%PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%  </td></tr>
 * <tr> <td> Author:   </td> <td> %PO%  </td></tr>
 * <tr> <td> Date:     </td> <td> %PRT% </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 *
 *
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> <Public/Private/Component>      </td></tr>
 * <tr> <td> TARGET:    </td> <td> <All/Freescale S12X/S12XE/...>  </td></tr>
 * </table>
 */

/******************************************************************************/

#ifndef I_DAPM_SDF_H
#define I_DAPM_SDF_H

#include "dstdbool.h"
#include "dstdint.h"

#if (F_DAS_ULS_1 == F_DAS_ON)
#  include "dapm_uls_sdf.h"
#endif

#if (F_DAS_BLIND_SPOT_DET_1 == F_DAS_ON)
#  include "dsfm_sdf.h"
#endif

#if defined(__ghs__)
#  define __FILENAME_TO_USE__ __BASE__
#else
#  define __FILENAME_TO_USE__ __FILE__
#endif

/******************************************************************************/
/*                         DAPM-Configuration                                 */
/******************************************************************************/
#  define DAPM_ObjUpdateTask1           OBJM_UpdateTask1
#  define DAPM_ObjStopWait              OBJM_StopWait
#  define DAPM_ObjFinishTask1AndReturn  OBJM_FinishTask1AndReturn

#  define XDAPM_OBJ_ERRT XDAPM_FUN_ERRT

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XDAPM_ULS_ERRT(expr, level) DAPM_UlsErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#  define XDAPM_FUN_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#  define XDAPM_VCT_ERRT(expr, level) DAPM_VctErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#  define XDAPM_BSD_ERRT(expr, level) DAPM_BsdErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XDAPM_ULS_ERRT(expr, level) do {} while(0)
#  define XDAPM_FUN_ERRT(expr, level) do {} while(0)
#  define XDAPM_VCT_ERRT(expr, level) do {} while(0)
#  define XDAPM_BSD_ERRT(expr, level) do {} while(0)
#endif

/******************************************************************************/
/*                         BULLSEYE-Configuration                                 */
/******************************************************************************/

#ifndef DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
#define DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
#endif

#ifndef DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
#define DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
#endif


/************************/
/* FIs defined by DAPM  */
/************************/

#define F_DAS_EXPLORATION_MODE_1       F_DAS_OFF
#define F_DAS_VISU_OBJECT_CLUSTER      F_DAS_MAP_VIEW_VISU_2


#  ifdef A_DAS_FUN_CYCLE_TIME_MS
#  if (A_DAS_FUN_CYCLE_TIME_MS < 20) || (A_DAS_FUN_CYCLE_TIME_MS > 80)
#    error The attribute A_DAS_FUN_CYCLE_TIME_MS must be defined in the range between 20 and 80 ms!
#  endif
#else
#  define A_DAS_FUN_CYCLE_TIME_MS 40U
#endif

#if (defined(XDAPM_DBG_ENABLE) || (A_DAS_FUN_CYCLE_TIME_MS > 40))
# define A_DAS_RX_NUM_FEATURE_FREESPACE 4
#else
# define A_DAS_RX_NUM_FEATURE_FREESPACE 2
#endif

#if (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)
#  define A_DAS_ULS_CYCLE_TIME_MS 10U
#else
#  define A_DAS_ULS_CYCLE_TIME_MS A_DAS_FUN_CYCLE_TIME_MS
#endif

#if (F_DAS_SLOT_MANAGER_2 != F_DAS_OFF)
#  if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) || (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
#    if (A_DAS_NUM_SLOTS_SIDE < 3U)
#      define A_DAS_NUM_SLOTS_SIDE 3U
#    endif
#  endif
#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
#    define A_DAS_MAX_NUM_SLOTS (((2)*A_DAS_NUM_SLOTS_SIDE)+1)
#  elif (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_OFF)
#    define A_DAS_MAX_NUM_SLOTS (2*A_DAS_NUM_SLOTS_SIDE)
#  endif
#else
#  define A_DAS_MAX_NUM_SLOTS 3
#endif

/* The maximum number of measurements performed at one step */
/* It reflects only the measurements used for object detection functionalities. */
/* In particular the indirect measurement max steps do not include the noise ways */
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_OFF)
# define ULSC_DIR_MEAS_PER_STEP_MAX      4
# define ULSC_INDIR_MEAS_PER_STEP_MAX    6
#endif
/**********************/
/* FUNCTION VARIANTS  */
/**********************/
#if (F_DAS_WCCA_1 == F_DAS_ON)
#  define XWCCA_DEBUG
#endif

/**********************/
/* MACRO OPTIONS      */
/**********************/
/* enable the brake dev-id output (IEBM debug data) */
#if defined(XDAPM_ENABLE_BRAKE_DBG_OUTPUT)
#  define XDIDH_ENABLE_BRAKE_DBG_OUTPUT
#endif

/**********************/
/* CALLBACK DEFAULTS  */
/**********************/
#ifndef XDAPM_GetAsciiPartNumber
#  define XDAPM_GetAsciiPartNumber          CONF_FactorySparePartNumber
#endif

#ifndef XDAPM_GetAsciiSwVersion
#  define XDAPM_GetAsciiSwVersion           CONF_FactorySoftwareVersionNumber
#endif

#if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) ||  (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON) ||  \
     (F_DAS_SPOC_1 == F_DAS_ON))
#  ifndef XDAPM_GetPtrToDapmCfg
#    define XDAPM_GetPtrToDapmCfg             CONF_GetPtrToDapmCfg
#  endif
#endif
#if (F_DAS_SPOC_1 == F_DAS_ON)
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
#    ifndef XDAPM_GetPtrToOdmCfg
#      define XDAPM_GetPtrToOdmCfg              CONF_GetPtrToOdmCfg
#    endif
#  endif
#  ifndef XDAPM_GetPtrToDevIdMap
#    define XDAPM_GetPtrToDevIdMap            CONF_GetPtrToDevIdMap
#  endif
#endif

/******************************************************************************/
/*                         SUPP-Configuration                                 */
/******************************************************************************/
/* SUPP - TIMR */
#define XTIMR_TICKS_PER_2_MICROSECONDS  1
#define XTIMR_GetInputTimer             XDAPM_GetLocalTime2Us
#ifndef XTIMR_Lock
#  define XTIMR_Lock                    DAPM_TimrLock
#endif
#ifndef XTIMR_Unlock
#  define XTIMR_Unlock                  DAPM_TimrUnlock
#endif


#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
#  define XVTRJ_SAMPLING_DISTANCE_MM 1000
#  if (F_DAS_P4U_HOME_1== F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1== F_DAS_ON)
#     define XCAPP_MAX_NUM_WAYPOINTS (((A_DAS_MAX_DIST_RECORD_MM) / XVTRJ_SAMPLING_DISTANCE_MM) + 5 + A_DAS_MAX_NUM_REC_STROKES)
#     define XCAPP_SLIDING_WINDOW_SIZE (80)
#  else
#     define XCAPP_MAX_NUM_WAYPOINTS (((A_DAS_MAX_DIST_RECORD_MM) / XVTRJ_SAMPLING_DISTANCE_MM) + 5)
#     define XCAPP_SLIDING_WINDOW_SIZE (80)
#  endif
#endif

#define XVTRJ_MAX_DISTANCE_TO_REC_MM A_DAS_MAX_DIST_RECORD_MM
#define SEG_ARRAY_SIZE (8)

/* SUPP - BULLSEYE */
#ifndef XPTPN_DECISION_COVERAGE_CHECK_OFF
#define XPTPN_DECISION_COVERAGE_CHECK_OFF
#endif

#ifndef XPTPN_DECISION_COVERAGE_CHECK_ON
#define XPTPN_DECISION_COVERAGE_CHECK_ON
#endif

#ifndef XVEGL_DECISION_COVERAGE_CHECK_OFF
#define XVEGL_DECISION_COVERAGE_CHECK_OFF
#endif
#ifndef XVEGL_DECISION_COVERAGE_CHECK_ON
#define XVEGL_DECISION_COVERAGE_CHECK_ON
#endif


#define XBITM_ASSERT XDAPM_ASSERT
#define XERRT_ASSERT XDAPM_ASSERT
#define XVTRJ_ASSERT XDAPM_ASSERT
#define XVMCL_ASSERT XDAPM_ASSERT
#define XVEGL_ASSERT XDAPM_ASSERT
#define XTIMR_ASSERT XDAPM_ASSERT
#define XRUTM_ASSERT XDAPM_ASSERT
#define XMTRX_ASSERT XDAPM_ASSERT
#define XPTPN_ASSERT XDAPM_ASSERT
#define XMTLI_ASSERT XDAPM_ASSERT
#define XGSTM_ASSERT XDAPM_ASSERT
#define XGMAP_ASSERT XDAPM_ASSERT
#define XGL2D_ASSERT XDAPM_ASSERT
#define XSTRS_ASSERT XDAPM_ASSERT
#define XFILT_ASSERT XDAPM_ASSERT
#define XEITP_ASSERT XDAPM_ASSERT
#define XDIDH_ASSERT XDAPM_ASSERT
#define XODOM_ASSERT XDAPM_ASSERT
#define XVCTC_ASSERT XDAPM_ASSERT
#define XFILM_ASSERT XDAPM_ASSERT
#define XTANC_ASSERT XDAPM_ASSERT

/* deactivate old error traces; to be removed */
#define _ERRT(expr, level) ((void)0)
/** \todo to be removed; temporary mapping until all subsystems use ERRT02 */
#define ERRT_CRITICAL 100

#if (F_DAS_ERRT_1 == F_DAS_ON)
# ifdef __cplusplus
   extern "C"{
# endif
   #define XERRT_MAX_FILENAME_LENGTH  A_DAS_ERRT_MAX_FILENAME_LENGTH
#else
   #define XERRT_MAX_FILENAME_LENGTH  8
#endif

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  include "errt.h"
extern void DAPM_UlsErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8* p_filename, const u16 line);
extern void DAPM_FunErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8* p_filename, const u16 line);
extern void DAPM_VctErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8* p_filename, const u16 line);
extern void DAPM_BsdErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8* p_filename, const u16 line);
# ifdef __cplusplus
   }
# endif
#endif

#ifndef A_DAS_NUM_TRAINED_TRAJ
#  define A_DAS_NUM_TRAINED_TRAJ 1
#endif

/* SUPP - RUTM */
#ifndef XRUTM_CaptureTimeCnt
#  define XRUTM_CaptureTimeCnt XDAPM_GetLocalTime2Us
#endif

/* SUPP - GMAP */
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  define XGMAP_MAX_MAP_ELMS_OF_ANY_OBJ_TYPE XOBJC_MAX_NUM_STA_POINTS
#else
#  define XGMAP_MAX_MAP_ELMS_OF_ANY_OBJ_TYPE 1
#endif

/* SUPP - Eigen */
#define EIGEN_MPL2_ONLY F_DAS_ON

/******************************************************************************/
/*                         OBJD-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XOBJM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XOBJM_ERRT(expr, level) do {} while(0)
#endif

#if (defined(A_DAS_MAX_NUM_STATIC_POINTS) && (A_DAS_MAX_NUM_STATIC_POINTS > 254))
#    define XGMAP_ELM_TYPE_U16
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  if ((F_DAS_SEND_ULS_ZPY_DATA_2 == F_DAS_ON) && (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON) && \
       (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))
#    define XDAPM_GetUlsZpyData DAPM_UlsCanfdGetCompressedUlsZpyData
#  endif
#  if ((F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON) && (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON) && \
       (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))
#    define XDAPM_GetVctZpyData DAPM_VctCanfdGetCompressedZpyData
#  endif
#  if ((F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON) && (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON) && \
       (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))
#    define XDAPM_GetBsdZpyData DAPM_BsdCanfdGetCompressedZpyData
#  endif
#endif

#define XOBJC_MAX_FSP_POLYGON_CYCLE 8
#define XOBJC_MAX_FSP_PER_CYCLE ULFC_MAX_FSP_PER_CYCLE
#define XOBJM_GROUPS_MAX ULFC_GROUPS_MAX
#define XOBJM_MAX_SENS_GRP0 ULFC_MAX_SENS_GRP0
#define XOBJM_MAX_SENS_GRP1 ULFC_MAX_SENS_GRP1
#define XOBJM_MAX_SENS_PER_GRP ULFC_MAX_SENS_PER_GRP

/******************************************************************************/
/*                         ADSP-Configuration                                 */
/******************************************************************************/


/******************************************************************************/
/*                         VDIL-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XVDIM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XVDIM_ERRT(expr, level) do {} while(0)
#endif


/******************************************************************************/
/*                         FILA-Configuration                                 */
/******************************************************************************/
#define XOBJM_ZpyFillFeatureData    FILM_FillFeatureZpyData

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XFILM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XFILM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         COLA-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XCOLM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XCOLM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         PFLW-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XPFLM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XPFLM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         CAFS-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XCAFM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XCAFM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         VCTL-Configuration                                 */
/******************************************************************************/

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XVCTM_ERRT(expr, level) DAPM_VctErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XVCTM_ERRT(expr, level) do {} while(0)
#endif

/******************************************************************************/
/*                         VTRM-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XVTRM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XVTRM_ERRT(expr, level) do {} while(0)
#endif
/* Workaround until VTRM removes parameter expl_max_undo_dist_mm from the code.*/
#ifndef A_DAS_MAX_EXPLORATION_DIST_MM
#  define A_DAS_MAX_EXPLORATION_DIST_MM 20000
#endif
/******************************************************************************/
/*                         LFSH-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XLFSM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XLFSM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         HMIH-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XHMIM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XHMIM_ERRT(expr, level) do {} while(0)
#endif
/******************************************************************************/
/*                         MOPL-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XMOPM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XMOPM_ERRT(expr, level) do {} while(0)
#endif


/******************************************************************************/
/*                         GMPS-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XGMPM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XGMPM_ERRT(expr, level) do {} while(0)
#endif

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
#  define XGMPM_MAX_NUM_DYN_OBJECTS XOBJC_MAX_NUM_DYN_OBJECTS
#  define XGMPM_MAX_NUM_WAYPOINTS XCAPP_SLIDING_WINDOW_SIZE
#  define XGMPM_MAX_NUM_STA_POINTS XOBJC_MAX_NUM_STA_POINTS
#endif


/******************************************************************************/
/*                         TANG-Configuration                                 */
/******************************************************************************/

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XTANM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XTANM_ERRT(expr, level) do {} while(0)
#endif

/******************************************************************************/
/*                         THIA-Configuration                                 */
/******************************************************************************/

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XTHIM_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XTHIM_ERRT(expr, level) do {} while(0)
#endif


/******************************************************************************/
/*                         DSFE-Configuration                                 */
/******************************************************************************/

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XDSFM_ERRT(expr, level) DAPM_BsdErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XDSFM_ERRT(expr, level) do {} while(0)
#endif


/******************************************************************************/
/*                         DIDH-Configuration                                 */
/******************************************************************************/
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  define XDIDH_ULS_ERRT(expr, level) DAPM_UlsErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#  define XDIDH_FUN_ERRT(expr, level) DAPM_FunErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#  define XDIDH_VCT_ERRT(expr, level) DAPM_VctErrtTrigger(expr, level, (const u8*)__FILENAME_TO_USE__, __LINE__)
#else
#  define XDIDH_ULS_ERRT(expr, level) do {} while(0)
#  define XDIDH_FUN_ERRT(expr, level) do {} while(0)
#  define XDIDH_VCT_ERRT(expr, level) do {} while(0)
#endif

#define XDIDH_GetAsciiPartNumber          XDAPM_GetAsciiPartNumber
#define XDIDH_GetAsciiSwVersion           XDAPM_GetAsciiSwVersion

#if(F_DAS_SPOC_1 == F_DAS_ON)
#  define XDIDH_GetPtrToDapmCfg             XDAPM_GetPtrToDapmCfg
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
#    define XDIDH_GetPtrToOdmCfg              XDAPM_GetPtrToOdmCfg
#  endif
#  define XDIDH_GetPtrToDevIdMap            XDAPM_GetPtrToDevIdMap
#endif

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  define XDIDH_GetClustLine                OBJC_GetClustLine
#  define XDIDH_GetClustProp                OBJC_GetClustProp
#  define XDIDH_GetMark                     OBJC_GetMark
#  define XDIDH_GetRoadLine                 OBJC_GetRoadLine
#endif

#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
#  ifndef XOOPS_DBG_ENABLE
#    define XOBJC_OpsNvmReadOdomOffsets     DAPM_GetNvmOopsDataInternal
#  endif
#endif
/******************************************************************************/
/***                        RUTM runtime measurement                        ***/
/******************************************************************************/
#ifndef ZDAS_RUTM_ENABLE
/* If ZDAS_RUTM_ENABLE is enabled, then the integration environment takes responsibility for providing the
 * necessary RUTM enumerations. The names though must remain identical. Additional entries can be added. */

/* Job ids used for time measurement */
enum XRUTM_runtime_jobs_E
{
    XRUTM_RUNTIME_TASK_5_MS = 0, /* Required by TMPL and also serves as a dummy */
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    /* Runtime of the DAS 40 ms task (FUN + MAP). ULS is also sometimes in this block. */
    XRUTM_DAS_40MS_RUNTIME,
    /* Runtime of the DAS 20 ms task (VCT - VCTL and part of ADSP) */
    XRUTM_DAS_20MS_RUNTIME,
    /* Runtime of the DAS 10 ms task (ULS & BSD). Not valid in all integrations*/
    XRUTM_DAS_10MS_RUNTIME,

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
    /* Runtime of the DAS 40 ms task (TREX + TOOR) that runs on the second core. */
    XRUTM_DAS_40MS_CORE2_RUNTIME,
    /* Time spent idling by core2 waiting for the signal from core1 to start */
    XRUTM_DAS_CORE2_START_WAIT,
    /* Time spent idling by core1 waiting core2 to finish */
    XRUTM_DAS_CORE1_END_WAIT,
    
    XRUTM_DAPM_FUN_CORE2_START_WAIT,
    XRUTM_DAPM_FUN_CORE1_END_WAIT,

#endif

#  if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
    XRUTM_ZPY1_RUNTIME,
#  endif
#  if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    XRUTM_ZPY2_RUNTIME,
#  endif

# if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
    /** runtime of DAPM_ULS */
    XRUTM_DAPM_ULS_RUNTIME,
    /** runtime of DAPM_ULA */
    XRUTM_DAPM_ULA_RUNTIME,
    /** runtime of ULSD driver */
    XRUTM_DAPM_10MS_PRIO_1_RUNTIME,
    /** runtime of ULSD */
    XRUTM_ULSM_RUNTIME,
    /** runtime of ULFX */
    XRUTM_ULFM_RUNTIME,
    XRUTM_DIUS_DEB_RUNTIME,
    XRUTM_DIUS_CYC_RUNTIME,
    XRUTM_DIUS_UPD_RUNTIME,
    XRUTM_DIUS_PRO_RUNTIME,
    XRUTM_USFM_PRO_RUNTIME,
    XRUTM_USFM_UPD_RUNTIME,
# endif /* ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)) */

# if (F_DPL_DAS_FUN == F_DAS_ON)
    /** runtime of DAPM_OBJ */
    XRUTM_DAPM_OBJ_RUNTIME,
    /** runtime of ODOT (executed in DAPM_FUN context) + OOCA */
    XRUTM_ODOM_RUNTIME,
    /** runtime of sensor inputs */
    XRUTM_RUNTIME_SENSOR_INPUT,
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    /** runtime of OBJD Task0 */
    XRUTM_OBJM_RUNTIME,
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    XRUTM_RUNTIME_FUSP_UPDATE,
#endif
#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1  == F_DAS_ON)
    XRUTM_RUNTIME_PCLU_UPDATE,
#endif
#if (F_DAS_MAP_FREESPACE_GRID_1 == F_DAS_ON)
    XRUTM_RUNTIME_FSGM_UPDATE,
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
    XRUTM_RUNTIME_KOOL_ODOM_UPDATE,
#endif
#if (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
    XRUTM_RUNTIME_CAML_UPDATE,
#endif
#if (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON)
    XRUTM_RUNTIME_ROME_UPDATE,
#endif
#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    XRUTM_RUNTIME_OOPS_UPDATE,
#endif
#if (F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON)
    XRUTM_RUNTIME_TREX_UPDATE,
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_1 == F_DAS_ON)
    XRUTM_RUNTIME_BOFU_UPDATE,
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_2 == F_DAS_ON)
    XRUTM_RUNTIME_BOFU02_UPDATE,
#endif
#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
    XRUTM_RUNTIME_LSPP_UPDATE,
#endif
#if (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON)
    XRUTM_RUNTIME_NTOL_UPDATE,
#endif
#if (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON)
    XRUTM_RUNTIME_FUSD_UPDATE,
#endif
#if ((F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON) && (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON))
    XRUTM_RUNTIME_TOOR_UPDATE,
#endif
#if (F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON)
    XRUTM_RUNTIME_SCAR_UPDATE,
#endif
#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    XRUTM_RUNTIME_UFSP_UPDATE,
#endif

#  endif /* (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */


#  if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    /** runtime of ADSP 40 ms task*/
    XRUTM_ADSM_40MS_RUNTIME,
    /** runtime of ADSP 20 ms task */
    XRUTM_ADSM_20MS_RUNTIME,
#  endif
#  if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    /** runtime of CAFS */
    XRUTM_CAFM_RUNTIME,
#    if (A_DAS_CAFS_RUTM_1 == F_DAS_ON)
    XRUTM_RUNTIME_COLT_UPDATE,
    XRUTM_RUNTIME_EBPL_UPDATE,
    XRUTM_RUNTIME_LCAS_UPDATE,
    XRUTM_RUNTIME_DOWS_UPDATE,
#    endif /* (A_DAS_CAFS_RUTM_1 == F_DAS_ON) */
#  endif /* (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */
#  if (F_DAS_FUN_1 == F_DAS_ON)
    /** runtime of DAPM_FUN */
    XRUTM_DAPM_FUN_RUNTIME,
#   if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    /** runtime of TANG */
    XRUTM_TANM_RUNTIME,
#   endif
    /** runtime of THIA */
#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    XRUTM_THIM_RUNTIME,
#  endif
    /** runtime of FILA */
    XRUTM_FILM_RUNTIME,
#  if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    XRUTM_RUNTIME_EFEX,
#  endif
    /** runtime of VDIL */
    XRUTM_VDIM_RUNTIME,
    /** runtime of SECT */
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    XRUTM_RUNTIME_SECT_IDX_CALC_FRONT,
    XRUTM_RUNTIME_SECT_IDX_CALC_REAR,
    /** runtime of SECT */
    XRUTM_SECT_RUNTIME,
    /** runtime of static map in SECT */
    XRUTM_SECT_STATICMAP_RUNTIME,
#  endif
    /** runtime of TCDW */
#  if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    XRUTM_TCDW_RUNTIME,
#  endif
    /** runtime of COLA */
    XRUTM_COLM_RUNTIME,
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    /** runtime of PFLW */
    XRUTM_PFLM_RUNTIME,
#endif
    /** runtime of MOPL */
    XRUTM_MOPM_RUNTIME,
#   if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    XRUTM_GMPM_RUNTIME,
    XRUTM_RUNTIME_GMPM_UPDATE,
    XRUTM_RUNTIME_GMMF_RES,
    XRUTM_RUNTIME_GMMF_CONV,
    XRUTM_RUNTIME_GMMF_CONV_DRV_TUBE,
    XRUTM_RUNTIME_GMMF_CONV_ACCESS,
    XRUTM_RUNTIME_GMMF_CREATE_MAP,
    XRUTM_RUNTIME_GMMF_FEATURE_FILTER,
    XRUTM_RUNTIME_P2P,
    XRUTM_RUNTIME_AVOID,
    XRUTM_RUNTIME_SPLICE,
    XRUTM_RUNTIME_OPTIMIZE,
    XRUTM_RUNTIME_CAPO,
    XRUTM_RUNTIME_ASTAR_SEARCH,
    XRUTM_RUNTIME_RS_SEARCH,
    XRUTM_RUNTIME_SEC_PLANNING,
    XRUTM_RUNTIME_OUTPUT_DETERMINATION,
#   endif
#   if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    XRUTM_VTRM_RUNTIME,
#   endif
    /** runtime of HMIH */
#   if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    XRUTM_HMIH_RUNTIME,
#   if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    XRUTM_MPVH_RUNTIME,
    XRUTM_MPVH_SLOTS_RUNTIME,
    XRUTM_MPVH_OBJECTS_RUNTIME,
    XRUTM_MPVH_LINES_RUNTIME,
#endif
#   if (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON)
    XRUTM_VOCL_RUNTIME,
    XRUTM_VOCL_CURBS_RUNTIME,
    XRUTM_VOCL_UNDEF_RUNTIME,
    XRUTM_VOCL_WS_RUNTIME,
#   endif
#   if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    XRUTM_PSVH_RUNTIME,
#   endif
#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    XRUTM_WPVH_RUNTIME,
#   endif
#   endif /* (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON) */

    /** runtime of LFSH */
#   if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    XRUTM_LFSH_RUNTIME,
#   endif
    /** runtime of DIDH_FUN */
    XRUTM_DIDH_FUN_RUNTIME,
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
    /** runtime of ASCP */
    XRUTM_RUNTIME_ASCP_UPDATE,
#endif
#  endif /* (F_DAS_FUN_1 == F_DAS_ON) */
# endif /* (F_DPL_DAS_FUN == F_DAS_ON) */

# if (F_DPL_DAS_VCT == F_DAS_ON)
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    /** runtime of DAPM_VCT */
    XRUTM_DAPM_VCT_RUNTIME,
    /** runtime of VCTL */
    XRUTM_VCTM_RUNTIME,
    /** runtime of DIDH_VCT */
    XRUTM_DIDH_VCT_RUNTIME,
#  endif /* (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */
# endif /* (F_DPL_DAS_VCT == F_DAS_ON) */

# if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON))
     /** runtime of DAPM_DSF */
    XRUTM_DAPM_BSD_RUNTIME,
    /** runtime of DSFE03 */
    XRUTM_DSFM_RUNTIME,
#  ifdef XDSFM_DBG_MEAS_RUNTIME
    XRUTM_BSDE_UPDATE,
    XRUTM_BSDE_DFLT_UPDATE,
    XRUTM_BSDE_DIAG_UPDATE,
    XRUTM_BSDE_PCKT_UPDATE,
    XRUTM_BSDE_FUZZ_UPDATE,
#  endif
#  ifdef XBSDE_DBG_MEAS_RUNTIME
    XRUTM_BSDE_FRND_UPDATE,
    XRUTM_BSDE_STAG_UPDATE,
#  endif
# endif /* ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)) */
#endif /* (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON) */
    XRUTM_RUNTIME_SIZE /**< Used for indication of the size of the measurement array */
};
#endif /* ZDAS_RUTM_ENABLE */

#endif /* I_DAPM_SDF_H */
