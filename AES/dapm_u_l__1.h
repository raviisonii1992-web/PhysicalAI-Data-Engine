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

/* PRQA S 292 end_of_doxygen_chars */
/* << The "at" symbol is used for doxygen documentation purpose >> */

/** \file DAPM_U_L.H
 *
 * \brief Internal interfaces of the module DAPM_ULS. Only to be used by the integration layer inside DAS.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> name, department      </td></tr>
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

#ifndef I_DAPM_U_L_H
#define I_DAPM_U_L_H

#include "dapm_uls_svc.h"
#include "dapm_uls_typ.h"
#include "dapm_uls_cfg.h"

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#  include "odoc.h"
#endif

#if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_ON)
#  include "dapm_uls_cfg.h"
#endif


#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
#  include "usvm.h"
#endif


#if (F_DAS_ULSD_USV_REPLAY_MODE_1 == F_DAS_ON)
#  include "usvc_drv.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif
/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
#    define SENSOR_ID_SL 0
#    define SENSOR_ID_SL_OL 1
#    define SENSOR_ID_OL_SL 2
#    define SENSOR_ID_OL 3
#    define SENSOR_ID_OL_IL 4
#    define SENSOR_ID_IL_OL 5
#    define SENSOR_ID_IL 6
#    define SENSOR_ID_IL_IR 7
#    define SENSOR_ID_IR_IL 8
#    define SENSOR_ID_IR 9
#    define SENSOR_ID_IR_OR 10
#    define SENSOR_ID_OR_IR 11
#    define SENSOR_ID_OR 12
#    define SENSOR_ID_OR_SR 13
#    define SENSOR_ID_SR_OR 14
#    define SENSOR_ID_SR 15
#endif

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/
/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
/**
 * defines a collection of error codes of the different modules of the ULFX-subsystem.
 */
struct DAPM_ulfx_detailed_error_code_S
{
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    enum CAPP_error_code_E usfc;    /** The error code of the ulfc module. */
    enum CAPP_error_code_E usfm;    /** The error code of the ulfm module. */
    enum CAPP_error_code_E kurc;    /** The error code of the sgwf module. */
    enum CAPP_error_code_E scte;    /** The error code of the scte module. */
#endif
};

struct DAPM_uls_state_data_S
{
    struct DAPM_state_data_S state_obj;                          /**< holds the current state of ULSD/ULFX subsystem */
#if(F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    struct DAPM_ulfx_detailed_error_code_S detailed_error_codes; /**< holds a collection of all detailed error codes
                                                                      of the ULFX-subsystem. */
    bool_T meas_available;
#endif
};

/**
 * defines the input data structure necessary to run an update cycle of the dapm_uls mini-DAPM.
 */
struct DAPM_uls_input_S
{
    const struct DAPM_fun_out_uls_in_S *fun_uls_in;
    const struct DAPM_uls_veh_input_S *veh_in;
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_input_S *odot_in;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    const struct ODOC_ext_input_S *odot_ext_in;
#endif
    struct DAPM_Uls_svc_update_S update_info;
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

/* PRQA S 3451 end_of_mapped_interfaces */
/* << These interfaces are mapped to DAPM-interfaces and are therefore declared twice. >> */

void DAPM_UlsInit(void);
void DAPM_UlsUpdate(const struct DAPM_uls_input_S *p_dapm_uls_input);


#if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_ON)
bool_T DAPM_UlsSetCfg(const struct DAPM_us_cfg_S *config_uls);
#else
bool_T DAPM_UlsSetCfg(const struct DAPM_ulsm_cfg_S *ulsd_cfg, const struct DAPM_odom_cfg_S *odot_cfg,
                      const struct DAPM_ulfm_cfg_S *ulfx_cfg,
                      const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#endif

const struct DAPM_uls_state_data_S *DAPM_UlsGetStateData(void);




/**
 * \name ULFX / DAPM_ULS output object access
 * @{
 */
#if (((F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)) && (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_OFF))
void DAPM_GetMapInput(const struct ULFC_feature_freespace_S **feature_freespace);
#endif
/** @} */

void DAPM_UlsGetOutputObjPtrs(const struct DAPM_uls_output_obj_S **uls_out);
bool_T DAPM_UlsIsSafetyFaultDetected(void);

#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON))
u32 DAPM_UlsGetDriver10msRuntime(void);
u32 DAPM_UlsGetDriver10msCalltime(void);
#endif

#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
void DAPM_UlaInit(void);
void DAPM_UlaUpdate(void);
bool_T DAPM_UlaIsSafetyFaultDetected(void);
#endif

#if ((F_DAS_SEND_ULS_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_ULS_ZPY_DATA_2 == F_DAS_ON))
void DAPM_ULSCollectZipyData(
        const struct DAPM_uls_input_S *p_dapm_uls_input
#  if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)  && (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
        , enum DAPM_uls_zipy_mode_E zipy_mode
#  endif
);
#endif


/**
 * \name External vehicle data callback, satisfying data flow 0.
 * @{
 */
/**
 *  mandatory callback to provide external vehicle input data to the ULS system.
 *
 *  \param[out] veh_in a pointer to a buffer to be filled with the vehicle input data as received by the bus.
 */
extern void XDAPM_UlsRxVehInput(struct DAPM_uls_veh_input_S *veh_in);

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
/**
  * @brief mandatory callback to provide odom input data to the system.
  * @ingroup dasw
  * @param[out] odot_in a pointer to a buffer to be filled with the odom input data as received by the bus.
  * @requirements
  * @req{, }
  * @verification
  * @vunit
  * @vintg
  * @details
  * This callback is duplicated from LSMS for internal ODOM instance of ULS that is read and used by USPM.
  */
extern void XDAPM_UlsRxOdocInput(struct ODOC_input_S *odot_in);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
/**
  * @brief mandatory callback to provide external odom input data to the system.
  * @ingroup dasw
  * @param[out] odot_in a pointer to a buffer to be filled with the external odom input data as received by the bus.
  * @requirements
  * @req{, }
  * @verification
  * @vunit
  * @vintg
  * @details
  * This callback is duplicated from LSMS for external ODOM instance of ULS that is read and used by USPM.
  */
extern void XDAPM_UlsRxOdocExtInput(struct ODOC_ext_input_S *odot_in);
#endif

/* PRQA L:end_of_mapped_interfaces */

/* PRQA L:end_of_doxygen_chars */
#ifdef __cplusplus
}
#endif
#endif  /* I_DAPM_U_L_H */
