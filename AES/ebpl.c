/******************************************************************************/
/*                                                                            */
/*   VALEO VIAS Egypt                                                         */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file ebpl.c
 * \ingroup ebpl
 * \brief Function logic for autonomous emergency breaking master module.
 *
 * %PCMS_HEADER_SUBSTITUTION_START:%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM:%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR:%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS:%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Frantisek Laluha, SF   </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT:%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END:%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> EBPL </td></tr>
 * <tr> <td> TARGET:    </td> <td> All  </td></tr>
 * </table>
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#ifdef XEBPL_DBG_ENABLE
#include "ebpl_dbg.h"
#endif

#include "ebpl_cfg.h"
#include "ebpl_types.h"
#include "ebpl_target_analysis.h"
#include "ebpl_state_machine.h"
#include "ebpl_tet_tit_filter.h"
#include "ebpl.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/

#include "mtlifloat.h"
#include "mtlisiconv.h"
/**
 * \addtogroup ebpl
 * \{
 */
/*****************************************************************************
** Definition of local types (typedef, enum, struct)
******************************************************************************/
/**
 * \brief COLT configuration of the module itself and the vehicle attributes
 */
struct EBPL_cfg_data_S
{
    /** \brief EBPl modul configuration */
    struct EBPL_cfg_S mod_cfg;
    /** \brief EBPl vehicle configuration */
    struct EBPL_veh_cfg_S veh_cfg;
    /** \brief Module configuration succesfully set */
    bool_T mod_cfg_set;
    /** \brief Vehicle configuration succesfully set */
    bool_T veh_cfg_set;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
static struct EBPL_cfg_data_S g_ebpl_cfg;

/** \brief Number of calls of EBPL_Update */
static u8 g_module_update_count;

/** \brief error code of module */
static enum CAPP_error_code_E g_ebpl_error_code;
/** \brief status code of module */
static enum CAPP_state_E g_ebpl_status_code;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static void InitInternalData(void);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
bool_T CommandCorrectionByCv(const struct EBPL_command_S* p_command, const struct EBPL_command_S* p_command_cv)
{
    if (TRUE == EBPL_PrmaryTgtInCvFoV())
    {
        return ((p_command_cv->braking_command < p_command->braking_command)|| (p_command_cv->warning_command < p_command->warning_command));
    }
    else
    {
        return FALSE;
    }
}
#endif /* (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON) */
/**
 * \details Prepares the output of EBPL. That means the warning and braking state and the decelaration values are set.
 *
 * \param[out] output Output structure containing the brake control command
 * \param[in] command Command structure containing the target id and brake and warn commands
 * \param[in] timestamp_2us Timestamp
 * \param[in] veh_driving_dir Driving direction of host vehicle.
 */
static void PrepareOutput(const struct EBPL_output_S* output,
                          const struct EBPL_command_S command,
                          const u32 timestamp_2us,
                          const enum CAPP_dr_dir_E veh_driving_dir)
{
    struct EBPL_cfg_S g_config;
    EBPL_GetConfig(&g_config);

    output->brake_control->update_count = g_module_update_count;
    output->brake_control->timestamp_2us = timestamp_2us;
    output->brake_control->valid = TRUE;

    /*
     * Set warning state
     * Note: haptic warning not yet supported by EBPL
     */
    switch (command.warning_command)
    {
    case EBPL_SECONDARY_WARN_CMD:
        output->brake_control->hmi_state = CAFC_BHW_WARNING_AUDIO;
        break;
    case EBPL_PRIMARY_WARN_CMD:
        output->brake_control->hmi_state = CAFC_BHW_WARNING_DISPLAY;
        break;
    case EBPL_NO_WARN_CMD:
        output->brake_control->hmi_state = CAFC_BHW_WARNING_OFF;
        break;
    default:
        output->brake_control->hmi_state = CAFC_BHW_WARNING_OFF;
        break;
    }

    /* Set braking state and deceleration value */
    switch (command.braking_command)
    {
    case EBPL_FULL_BRAKE_CMD:
        output->brake_control->decel_request_cmps2 =  (CAPP_DD_BACKWARD == veh_driving_dir) ? -g_config.full_brake_decel_bwd_cmps2 : -g_config.full_brake_decel_fwd_cmps2;
        output->brake_control->decel_state = CAFC_BRS_FULL_BRAKE;
        break;
    case EBPL_PARTIAL_BRAKE_CMD:
        output->brake_control->decel_request_cmps2 = -(si16)g_config.partial_brake_decel_cmps2;
        output->brake_control->decel_state = CAFC_BRS_PART_BRAKE;
        break;
    case EBPL_PREFILL_CMD:
        output->brake_control->decel_request_cmps2 = 0;
        output->brake_control->decel_state = CAFC_BRS_PREFILL;
        break;
    case EBPL_NO_BRAKE_CMD:
        output->brake_control->decel_request_cmps2 = 0;
        output->brake_control->decel_state = CAFC_BRS_OFF;
        break;
    default:
        output->brake_control->decel_request_cmps2 = 0;
        output->brake_control->decel_state = CAFC_BRS_OFF;
        break;
    }

    /* Check dbs state and correct brake control if needed. */
    if (command.dbs_brake_cmps2 != 0)
    {
        output->brake_control->decel_request_cmps2 = command.dbs_brake_cmps2;
        output->brake_control->decel_state = CAFC_BRS_DBS_BRAKE;
    }

    g_module_update_count++;
}
/**
 * \details Initializes all internal data as the EBPL state machine and the Tet/tit filter.
 */
static void InitInternalData(void)
{
    EBPL_InitStateMachine();
    EBPL_InitTetTit();

    g_module_update_count = 0u;
}

/******************************************************************************/
/*                     Definition of interface functions                      */
/******************************************************************************/

/**
 * Initialize the master module and all its sub modules.
 */
void EBPL_Init(void)
{
    InitInternalData();

    if (TRUE == g_ebpl_cfg.mod_cfg_set)
    {
        g_ebpl_status_code = CAPP_STATE_STANDBY;
        g_ebpl_error_code = CAPP_ERR_NONE;
    }
    else
    {
        g_ebpl_status_code = CAPP_STATE_ERROR;
        g_ebpl_error_code = CAPP_ERR_CFG_FAILED;
    }
}

void EBPL_Reset(void)
{
    (void)memset(&g_ebpl_cfg, 0, sizeof(struct EBPL_cfg_data_S));

    InitInternalData();

    g_ebpl_status_code = CAPP_STATE_ERROR;
    g_ebpl_error_code = CAPP_ERR_CFG_INCOMPLETE;
}

void EBPL_SetConfig(const struct EBPL_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        /* Set external configuration */
        g_ebpl_cfg.mod_cfg = *p_config;

        /* Set external configuration flag */
        g_ebpl_cfg.mod_cfg_set = TRUE;

        /* Set module state */
        g_ebpl_status_code = CAPP_STATE_ERROR;
        g_ebpl_error_code = CAPP_ERR_CFG_INCOMPLETE;
    }
    else
    {
        /* Clear external configuration */
        (void)memset(&g_ebpl_cfg.mod_cfg, 0, sizeof(struct EBPL_cfg_S));

        /* Clear external configuration flag */
        g_ebpl_cfg.mod_cfg_set = FALSE;

        /* Set module state */
        g_ebpl_status_code = CAPP_STATE_ERROR;
        g_ebpl_error_code = CAPP_ERR_CFG_FAILED;

        /* Null pointer */
        XCOLT_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * \details Sets the vehicle configuration parameters of ebpl.
 * It is required to set this config type at first.
 * It is required to set a valid variant config before the first call of EBPL_Update().
 * It is required to call EBPL_Reset() after setting the worker configurations
 * (see comments at EBPL_Reset()).
 * \param[out] p_vehicle_cfg Vehicle configuration parameter
 */
void EBPL_SetVehicleCfg(
    const struct CAPP_vehicle_geometry_S* const p_vehicle_cfg)
{
    if (NULL != p_vehicle_cfg)
    {
        /* Copy settings to module */
        g_ebpl_cfg.veh_cfg.host_width_cm = (u16)p_vehicle_cfg->width_mm / 10;
        /* Vehicle configuration is now set */
        g_ebpl_cfg.veh_cfg_set = TRUE;
    }
    else
    {
        g_ebpl_status_code = CAPP_STATE_ERROR;
        g_ebpl_error_code = CAPP_ERR_CFG_FAILED;

        /* Input pointer is invalid (NULL pointer) -> Integration error */
        XCOLT_ERRT(FALSE, ERRT_HIGH);
    }
}

void EBPL_ResetModuConfig(void)
{
    (void)memset(&g_ebpl_cfg.mod_cfg, 0, sizeof(struct EBPL_cfg_S));
    g_ebpl_cfg.mod_cfg_set = FALSE;
}

/**
 * Cyclic update function of the module.
 * The user shall call this function every time that new results are expected
 * (according to the input data).
 * \param[in] p_input   Pointer to the input data for the component. No copy of pointed data is done so
                        pointer has to be valid all the time function is executed as module works directly
                        with provided data. No change of input data is done.
 * \param[out] p_output   Pointer to the output data of the component
 */
void EBPL_Update(const struct EBPL_input_S* const p_input, struct EBPL_output_S* p_output)
{
    struct EBPL_command_S command;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    struct EBPL_command_S command_cv;
#endif

#ifdef XEBPL_DBG_ENABLE
    static struct EBPL_command_daste_S daste_command;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    static struct EBPL_command_daste_S daste_command_cv;
#endif
#endif

    if ((CAPP_STATE_STANDBY == g_ebpl_status_code) ||
        (CAPP_STATE_UPDATING == g_ebpl_status_code))
    {
        /* Valid inputs */
        if ((NULL != p_input) &&
            (NULL != p_input->collision_targets))
        {
            struct EBPL_host_data_S host_data;

            /* Fill host data */
            const f32 velocity_m_s = p_input->veh_speed_100thkmh / 360.0f;

            host_data.timestamp_us = p_input->timestamp_2us * 2u;
            host_data.veh_driving_dir = p_input->veh_driving_dir;
            host_data.yaw_rate_rad_s = (p_input->yaw_rate_u16f_s * MTLI_PI_F32) / MTLI_180DEG_U32INF32;

            if (CAPP_DD_BACKWARD == p_input->veh_driving_dir)
            {
                host_data.velocity_long_m_s = -velocity_m_s * cosf(host_data.yaw_rate_rad_s);
            }
            else
            {
                host_data.velocity_long_m_s = velocity_m_s * cosf(host_data.yaw_rate_rad_s);
            }

            host_data.acceleration_long_m_s2 = p_input->long_acc_mm_per_s2 * MTLI_MM_TO_M_F32;
            host_data.host_width_m = 2.0f;


            g_ebpl_status_code = CAPP_STATE_UPDATING;
            g_ebpl_error_code = CAPP_ERR_NONE;

            u8 brake_target_idx = EBPL_UpdateTargetAnalysis(p_input->collision_targets, &host_data, &command, p_input->fcw_sensitivity
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                      , FALSE
#endif
                                      );
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            u8 brake_target_idx_cv = EBPL_UpdateTargetAnalysis(p_input->collision_targets_cv, &host_data, &command_cv, p_input->fcw_sensitivity, TRUE);
#endif

#ifdef XEBPL_DBG_ENABLE
            EBPL_DbgSetFcwSensitivity(p_input->fcw_sensitivity);
            daste_command.brake_commands[0] = command.braking_command;
            daste_command.warn_commands[0] = command.warning_command;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            daste_command_cv.brake_commands[0] = command_cv.braking_command;
            daste_command_cv.warn_commands[0] = command_cv.warning_command;
#endif

#endif

            EBPL_UpdateStateMachine(&host_data, &command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                    , FALSE
#endif
                                    );
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            EBPL_UpdateStateMachine(&host_data, &command_cv, TRUE);
#endif

#ifdef XEBPL_DBG_ENABLE
            daste_command.brake_commands[1] = command.braking_command;
            daste_command.warn_commands[1] = command.warning_command;
            EBPL_DbgSetCommand(&daste_command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                               , FALSE
#endif
                               );
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            daste_command_cv.brake_commands[1] = command_cv.braking_command;
            daste_command_cv.warn_commands[1] = command_cv.warning_command;
            EBPL_DbgSetCommand(&daste_command_cv, TRUE);
#endif
            EBPL_DbgSetHostAcceleration(p_input->long_acc_mm_per_s2);
#endif

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
            if(TRUE == CommandCorrectionByCv(&command, &command_cv))
            {
                PrepareOutput(p_output, command_cv, p_input->timestamp_2us, host_data.veh_driving_dir);
                p_output->brake_target_idx = brake_target_idx;
            }
            else
            {
                if ((host_data.veh_driving_dir != CAPP_DD_BACKWARD) && (FALSE == EBPL_PrmaryTgtInCvFoV())
                    && (command.braking_command > g_ebpl_cfg.mod_cfg.max_brake_radar_only_obj))
                {
                    command.braking_command = g_ebpl_cfg.mod_cfg.max_brake_radar_only_obj;
                }

                PrepareOutput(p_output, command, p_input->timestamp_2us, host_data.veh_driving_dir);
                p_output->brake_target_idx = brake_target_idx;
            }
            p_output->brake_target_idx_cv = brake_target_idx_cv;
#else
            PrepareOutput(p_output, command, p_input->timestamp_2us, host_data.veh_driving_dir);
            p_output->brake_target_idx = brake_target_idx;
#endif
        }
        else
        {
            g_ebpl_error_code = CAPP_ERR_CRITICAL;
        }
    }
    else
    {
        g_ebpl_error_code = CAPP_ERR_CRITICAL;
    }
}

/**
 * \details Returns current module config. If no configuration parameters are set
 * the default configuration parameters are returned.
 * \param[out] p_config   EBPL config structure
 */
void EBPL_GetConfig(struct EBPL_cfg_S *p_config)
{
    if (NULL != p_config)
    {
        if (TRUE == g_ebpl_cfg.mod_cfg_set)
        {
            *p_config = g_ebpl_cfg.mod_cfg;
        }
        else
        {
            struct EBPL_cfg_S default_module_cfg;

            default_module_cfg.min_abs_host_vel_cmps = MIN_ABS_HOST_VEL_CMPS;
            default_module_cfg.max_abs_host_vel_cmps = MAX_ABS_HOST_VEL_CMPS;

            default_module_cfg.full_brake_decel_fwd_cmps2 = COLT_HIGH_BRAKING_DECEL_FWD_CMPS2;
            default_module_cfg.full_brake_decel_bwd_cmps2 = COLT_HIGH_BRAKING_DECEL_BWD_CMPS2;
            default_module_cfg.partial_brake_decel_cmps2 = EBPL_MED_BRAKING_DECEL_CMPS2;
            default_module_cfg.dbs_max_brake_decel_cmps2 = EBPL_DBS_MAX_BRAKING_DECEL_CMPS2;
            default_module_cfg.dbs_min_driver_brake_decel_cmps2 = EBPL_DBS_MIN_DRIVER_BRAKING_DECEL_CMPS2;

            default_module_cfg.ttc_incr_proc_delay_fwd_ms = INCR_TTC_PROCESSING_DELAY_FWD_MS;
            default_module_cfg.ttc_incr_proc_delay_bwd_ms = INCR_TTC_PROCESSING_DELAY_BWD_MS;
            default_module_cfg.ttc_decr_prefill_fcw2_ms = DECR_TTC_PREFILL_FCW2_MS;

            default_module_cfg.ttc_incr_fcw1_late_ms = TTC_INCR_FCW1_LATE_MS;
            default_module_cfg.ttc_incr_fcw1_std_ms = TTC_INCR_FCW1_STD_MS;
            default_module_cfg.ttc_incr_fcw1_early_ms = TTC_INCR_FCW1_EARLY_MS;
            default_module_cfg.ttc_incr_fcw2_late_ms = TTC_INCR_FCW2_LATE_MS;
            default_module_cfg.ttc_incr_fcw2_std_ms = TTC_INCR_FCW2_STD_MS;
            default_module_cfg.ttc_incr_fcw2_early_ms = TTC_INCR_FCW2_EARLY_MS;

            default_module_cfg.safety_margin_backward_cm = EBPL_DIST_SAFETY_MARGIN_BACKWARD_CM;
            default_module_cfg.safety_margin_hs_cm = EBPL_DIST_SAFETY_MARGIN_HS_CM;
            default_module_cfg.safety_margin_ls_cm = EBPL_DIST_SAFETY_MARGIN_LS_CM;

            default_module_cfg.lin_safety_margin_host_speed_start_cmps = (u16)(EBPL_SPEED_LIN_SAFETY_MARGIN_START_CMPS);
            default_module_cfg.lin_safety_margin_host_speed_end_cmps = (u16)(EBPL_SPEED_LIN_SAFETY_MARGIN_END_CMPS);

            default_module_cfg.brake_jerk_dmps3 = EBPL_MAX_BRAKE_JERK_APPLIED_DMPS3;
            default_module_cfg.max_brake_radar_only_obj = EBPL_PARTIAL_BRAKE_CMD;

            default_module_cfg.enable_dbs = FALSE;

            /* Return default module configuration */
            *p_config = default_module_cfg;
        }
    }
    else
    {
        XEBPL_ERRT(FALSE, ERRT_ASSERT);
    }
}


/**
 * Get the current state of the module.
 * \return The current module state.
 */
enum CAPP_state_E EBPL_GetState(void)
{
    return g_ebpl_status_code;
}

/**
 * Get the current error code of the module.
 * \return The current error code.
 */
enum CAPP_error_code_E EBPL_GetError(void)
{
    /* save current error code */
    enum CAPP_error_code_E current_error = g_ebpl_error_code;
    /* return error code */
    return current_error;
}

/**
 * \}
 */
