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

/**
 *
 * \file DAPM_TSK.H
 *
 * \brief is the Driving Assistance Product Master module for the DAS system.
 *
 * It serves as the top-most master module of the system and integrates all subsystems necessary for the proper
 * operation of the DAS-system, such as:
 * \li ODOT, i.e. the odometry subsystem,
 * \li ULSD, i.e. the ultra-sonic detection system,
 * \li ULFX, i.e. the ultra-sonic feature extraction subsystem,
 * \li OBJD, i.e. the object detection system,
 * \li FILA, i.e. the feature interpretation layer subsystem,
 * \li MOPL, i.e. the motion planning subsystem,
 * \li VCTL, i.e. the vehicle control layer subsystem and
 * \li VDIL, i.e. the vehicle display layer subsystem.
 *
 * Furthermore DAPM serves as the gateway of the DAS-system to the application, i.e. it provides interfaces to the
 * application to control and configure the system and to access certain calculation results of the system.
 *
 * Dataflow between the blocks:
 * \code
 *                               |------|
 *        |--------------------->|  VCT |
 *        |                      |------|
 *        |                       ^   |
 *        |                       |   |
 *        |                     6 |   | 7
 *        |                   (a) |   | (a)
 *        |                       |   v
 * 0      |                      |-----|
 * ----------------------------->| FUN |
 *        |                      |-----|
 *        |                       |   ^
 *        |                       |   |
 *        |               8(s|a*) |   | 9 (s|a*)
 *        |                       v   |
 *        |                      |-----|
 *        ---------------------->| ULS |
 *                               |-----|
 *
 * s - synchronous execution order, synchronicity is checked by dapm_tsk.
 * a - asynchronous execution order.
 *
 * (*) if (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)
 * \endcode
 */

/* %PCMS_HEADER_SUBSTITUTION_START%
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
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public                          </td></tr>
 * <tr> <td> TARGET:    </td> <td> <Freescale/ST MPC56xx>          </td></tr>
 * </table>
 */

#ifndef I_DAPM_TSK_H
#define I_DAPM_TSK_H

#include "tmp_pdf.h"    /* Project definitions       */

#ifndef I_DAPM_SDF_H
#  error dapm_sdf.h must be included in tmp_pdf.h (which is always included before a modu.h file)
#endif

#if (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)
#  include "ulfc_das.h"
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
#  include "ulfc.h"
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#endif

#include "dapm_typ.h"
#include "dapm_cfg.h"
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#include "odoc.h"
#endif

#if((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_ON) || (F_DPL_DAS_ULS == F_DAS_ON)))
# include "dapm_uls_typ.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif
/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
/* specifies an execution of ULSD. */
#define DAPM_EXEC_DAPM_ULS (0x01u)
/* specifies an execution of MAP/FUN/ADSP/CAFS. */
#define DAPM_EXEC_DAPM_FUN (0x02u)
/* specifies an execution of VCTL. */
#define DAPM_EXEC_DAPM_VCT (0x04u)
/* specifies an execution of BSD/DSFE. */
#define DAPM_EXEC_DAPM_BSD (0x08u)

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/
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
 * Initializes the DAS execution manager.
 */
void DAPM_Init(u32 exec_bitmask);
/**
 * Executes the DAS execution manager jobs depending on the static and dynamic configuration
 * of the DAS execution manager.
 *
 * Depending on the static configuration of the task execution manager callbacks for receiving / sending internal or
 * external data flows are invoked and need to be handled by the application.
 *
 * The synchronous execution path is formed by the execution of ULSD->MAP/FUNC. The synchronicity is verified
 * by this interface. If one of those different blocks is executed across binary borders the callbacks for the internal
 * data flows are invoked and need to be implemented by the application, otherwise if the DAS execution manager is
 * configured to run these execution from within the same binary no callbacks are invoked and need to be implemented.
 * These optional callbacks for this path are:
 * \li #XDAPM_RxDapmUlsOut and #XDAPM_TxDapmUlsOut,
 * \li #XDAPM_RxDapmFunOutDapmUlsIn and #XDAPM_TxDapmFunOutDapmUlsIn.
 *
 * VCTL is considered to always run asynchronously. Therefore if the execution manager is configured to run the VCTL block
 * the related callbacks for all outgoing and incoming data flows need to be always implemented by the application.
 * The mandatory callbacks for this path are:
 * \li XDAPM_RxDapmFunOutDapmVctIn and XDAPM_TxDapmFunOutDapmVctIn,
 * \li #XDAPM_RxDapmVctOut and #XDAPM_TxDapmVctOut.
 *
 * Additionally the #XDAPM_RxVehInput callback is always invoked and needs to be implemented by the application.
 *
 * \note The interface doesn't assure reentrant or thread-safe execution for a shared exec_bitmask, e.g. if the bitmask
 * specifies to execute dapm_uls and dapm_fun, the function is not allowed to be called in parallel or reentrant with
 * a bitmask that specifies that dapm_uls or dapm_fun have to be executed. If this is the case the task execution manager
 * would go in an error state and an ASSERT is thrown. For invocations with excluding different bitmask values the
 * function assures reentrant and thread safe execution.
 *
 * \param[in] exec_bitmask an or combination specifying what execution shall take place.
 */
void DAPM_Update(u32 exec_bitmask);

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
/**
 * Executes the DAS execution manager jobs on the second 40ms task. Only OBJD task1 at the moment.
 */
void DAPM_Cyclic40msTask1(void);
#endif

/**
 * triggers a shutdown of all static configured execution jobs of the DAS execution manager. The function is only a
 * request The shutdown for the specified execution bitmask is performed in background by #DAPM_Update. For the given
 * bitmask this function shall be called from within the same context as from where the #DAPM_Update instance for
 * this bitmask is called.
 *
 * \param[in] exec_bitmask an or combination specifying for which execution to perform the shutdown.
 */
void DAPM_Shutdown(u32 exec_bitmask);

void DAPM_ZpyInit(void);
/**
 * completes the SERL stream and sends out the stream as one package with SOC-ID=4
 *
 * call this function each 40ms (if FUN is running in the system, this function has
 * to be called after DAPM_Update(DAPM_EXEC_DAPM_FUN)
 */
u32 DAPM_ZpyCompleteCycleGetData(u8 data[], const u32 buffer_size);

/**
 * completes the SERL stream and sends out the stream as one package with SOC-ID=4
 *
 * call this function each 20ms (if VCT is running in the system, this function has
 * to be called after DAPM_Update(DAPM_EXEC_DAPM_VCT)
 */
#  if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
u32 DAPM_ZpyCompleteCycleGet20msData(u8 data[], const u32 buffer_size);
#endif
/**
 * returns the combined state according to the passed execution bit mask.
 * \param[in] exec_bitmask specifies the dapm_tsk blocks for which to combine the DAPM state. For the given
 * bitmask this function shall be called from within the same context as from where the #DAPM_Update instance for
 * this bitmask is called.
 */
enum DAPM_state_E DAPM_GetState(u32 exec_bitmask);
/**
 * returns the combined error code of all static configured execution jobs of the DAS execution
 * manager.
 */
enum CAPP_error_code_E DAPM_GetError(void);

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
/* Get DAS Functional Safety error code
*
* \return DAS Functional Safety error code
* \param[in] exec_bitmask
*/
enum CAPP_fusa_error_code_E DAPM_GetErrorFuSa(u32 exec_bitmask);
#endif

/**
 * configures all static configured execution blocks of the DAS execution manager. If configuration was accepted
 * DAPM_tsk will be in state #DAPM_STATE_STANDBY afterwards, otherwise it will go into #DAPM_STATE_ERROR.
 * For the given bitmask this function shall be called from within the same context as from where the
 * #DAPM_Update instance for this bitmask is called.
 * \param[in] das_cfg a pointer to a buffer containing the DAS configuration.
 * \param[in] dadi_cfg a pointer to a buffer containing the ADSP configuration.
 * \param[in] exec_bitmask an or combination specifying for which execution to perform the configuration.
 * \return \li \c TRUE if the passed configuration was accepted, \li \c FALSE otherwise.
 */
bool_T DAPM_SetDasCfg(const struct DAPM_config_S *das_cfg,
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                      const struct DADI_full_cfg_S *dadi_cfg,
#endif
                      u32 exec_bitmask);

#if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_ON)
void XDAPM_GetInputFromApp(struct DAPM_us_cfg_S *st_config_uls);
#endif
/**
 * interface to indicate a safety fault
 * \param[in] exec_bitmask an or combination specifying for which execution to perform the configuration.
 * \return \li \c True = Safety fault is detected / Safety is compromised, \li \c False = No safety fault /
 * Safety is ok
 */
bool_T DAPM_IsSafetyFaultDetected(u32 exec_bitmask);

/**
 * The application needs to provide a system timer value with 2 us resolution.
 *
 * \return Current System timestamp in 2us resolution.
 */
extern u32 XDAPM_GetSystemTime2Us(void);
/**
 * The application needs to provide a timer value with 2 us resolution.
 * The timer basis used for this timestamp shall be synchronous with the timer basis used to timestamp the external
 * information (e.g. odometry data).
 * The timer value shall not change while capturing it.
 *
 * \return Current timestamp in 2us resolution.
 */
XDAPM_TIME_READ_FUNC_SPECIFIER u32 XDAPM_GetLocalTime2Us(void);
/**
 * The application needs to provide a helper function to convert the timestamp from the local clock to the sync clock.
 * This shall be used for sensor data that must be captured with a local clock, but must be provided for usage later
 * based on a synchronized clock (e.g. ULS measurements).
 *
 * \return Current timestamp in 2us resolution.
 */
extern u32 XDAPM_ConvLocalToSystemTime2Us(u32 loc_time);
/**
 * \name External vehicle data callback, satisfying data flow 0.
 * @{
 */
/**
 *  mandatory callback to provide external vehicle input data to the system.
 *
 *  \param[out] veh_in a pointer to a buffer to be filled with the vehicle input data as received by the bus.
 */
extern void XDAPM_RxVehInput(struct DAPM_veh_input_S *veh_in);

#if (F_DAS_ULS_1 == F_DAS_ON)
extern void DASW_UlsRxVehInput(struct DAPM_uls_veh_input_S *uls_veh_in);
#endif

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
/**
 *  mandatory callback to provide external vehicle input data to the system.
 *
 *  \param[out] veh_in a pointer to a buffer to be filled with the vehicle input data as received by the bus.
 */
extern void XDAPM_RxOdocInput(struct ODOC_input_S *odot_in);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
/**
 *  mandatory callback to provide external vehicle input data to the system.
 *
 *  \param[out] veh_in a pointer to a buffer to be filled with the vehicle input data as received by the bus.
 */
extern void XDAPM_RxOdocExtInput(struct ODOC_ext_input_S *odot_in);
#endif
/**@} */

/**
 * \name Internal map/func result data flow callbacks, satisfying data flows 6 and 8.
 * @{
 */
#if (F_DPL_DAS_FUN == F_DAS_ON)
#  if ((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)))
/**
 * optional callback to provide the map/func results (as computed by the map/func owning dapm_tsk instance)
 * related to the dapm_uls block by the system to the application. Satisfies data flow 8.
 * \param[in] dapm_fun_out_uls_in a pointer to a buffer holding the map/func results as computed by the map/func
 *                      owning dapm_tsk instance.
 */
extern void XDAPM_TxDapmFunOutDapmUlsIn(const struct DAPM_fun_out_uls_in_S *dapm_fun_out_uls_in);
#  endif
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * mandatory callback to provide the map/func results (as computed by the map/func owning dapm_tsk instance)
 * related to the dapm_vct block by the system to the application. Satisfies data flow 6.
 * \param[in] dapm_fun_out_vct_in a pointer to a buffer holding the map/func results as computed by the map/func
 *                      owning dapm_tsk instance.
 */
extern void XDAPM_TxDapmFunOutDapmVctIn(const struct VCTC_lat_lot_ctrl_input_S *dapm_fun_out_vct_in);
#  endif
#endif
#if ((F_DPL_DAS_ULS == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)))
/**
 * optional callback to provide the map/func results (as computed by the map/func owning dapm_tsk instance)
 * related to the dapm_uls block by the application to the system. Satisfies data flow 8.
 * \param[out] dapm_fun_out_uls_in a pointer to a buffer to be filled with the map/func results as computed by the
 *                  map/func owning dapm_tsk instance.
 */
extern void XDAPM_RxDapmFunOutDapmUlsIn(struct DAPM_fun_out_uls_in_S *dapm_fun_out_uls_in);
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * mandatory callback to provide the map/func results (as computed by the map/func owning dapm_tsk instance)
 * related to the dapm_vct block by the application to the system. Satisfies data flow 6.
 * \param[out] dapm_fun_out_vct_in a pointer to a buffer to be filled with the map/func results as computed by the
 *                  map/func owning dapm_tsk instance.
 */
extern void XDAPM_RxDapmFunOutDapmVctIn(struct VCTC_lat_lot_ctrl_input_S *dapm_fun_out_vct_in);
#endif
/**@} */

/**
 * \name Internal dapm_vct result data flow callbacks, satisfying data flow 7.
 * @{
 */
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * mandatory callback to provide the dapm_vct results (as computed by the dapm_vct owning dapm_tsk instance)
 * by the application to the system.
 * \param[out] dapm_vct_out a pointer to a buffer to be filled with the dapm_vct results as computed by the
 *                  dapm_vct owning dapm_tsk instance.
 */
extern void XDAPM_RxDapmVctOut(struct DAPM_vct_output_obj_S *dapm_vct_out);
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * mandatory callback to provide the dapm_vct results (as computed by the dapm_vct owning dapm_tsk instance)
 * by the system to the application.
 * \param[in] dapm_vct_out a pointer to a buffer holding the dapm_vct results as computed by the dapm_vct
 *                      owning dapm_tsk instance.
 */
extern void XDAPM_TxDapmVctOut(const struct DAPM_vct_output_obj_S *dapm_vct_out);
#endif
/**@} */

/**
 * \name Internal dapm_uls result data flow callbacks, satisfying data flow 9.
 * @{
 */
#if ((F_DPL_DAS_FUN == F_DAS_ON) && ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)) && \
    (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
/**
 * optional callback to provide the dapm_uls results (as computed by the dapm_uls owning dapm_tsk instance)
 * by the system to the application.
 * \param[out] feature_freespace a pointer to a buffer to a buffer to be filled with the ULFC feature freespace
 *                      results as computed by the dapm_uls owning dapm_tsk instance.
 */
extern void XDAPM_RxDapmUlsOut(struct ULFC_feature_freespace_S *feature_freespace[A_DAS_RX_NUM_FEATURE_FREESPACE],
                               struct DAPM_uls_output_obj_S *uls_out);
#endif
#if ((F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)) && ((F_DPL_DAS_ULS == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_OFF) ||\
    (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)))
/**
 * optional callback to provide the dapm_uls results (as computed by the dapm_uls owning dapm_tsk instance)
 * by the application to the system.
 * \param[in] feature_freespace a pointer to a buffer holding the dapm_uls feature/freespace results as
 *      computed by the dapm_uls owning dapm_tsk instance.
 */
extern void XDAPM_TxDapmUlsOut(const struct ULFC_feature_freespace_S *feature_freespace,
                               const struct DAPM_uls_output_obj_S *uls_out);
#endif

#ifdef XDAPM_DBG_ENABLE
/**
 * optional callback to provide feature freespace directly from trace.
 * \param[in] use_feature_freespace if true, use data from from trace
 * \param[in] index number of structure to fill
 * \param[in] feature_freespace a pointer to a buffer holding the feature/freespace data
 */
#  if ((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_ON) || (F_DPL_DAS_ULS == F_DAS_ON)))
void DAPM_SetMapInputFromTrace(bool_T use_feature_freespace, u32 index,
                               const struct ULFC_feature_freespace_S *feature_freespace);
#endif
#endif

/**@} */
#ifdef __cplusplus
}
#endif
#endif  /* #ifndef I_DAPM_TSK_H */

/******************************************************************************
 *
 * END  Source:         dapm_tsk.c
 *
 ******************************************************************************/

