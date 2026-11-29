/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file eful.c
 * \ingroup EFUL
 * \brief Emergency Function Logic (EFUL) worker.
 *
 * Architect: Dominik Lenk
 * Owner: Safa Kaya
 *
 */


 /******************************************************************************/
 /*                Inclusion of necessary DSTD headers                         */
 /******************************************************************************/
#include "dstdint.h"
#include "dstring.h"
#include "dstdbool.h"
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "eful.h"
#include "eful_preproc.h"
#include "eful_trans_eval.h"
#ifdef XEFUL_DBG_ENABLE
#    include "eful_dbg.h"
#endif /* XEFUL_DBG_ENABLE */
#include "eful_types.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "casp_gen.h"
#include "casp_drv.h"
#include "casp_fun.h"
#include "mtlisiconv.h"
#include "mtli.h"


/**
 * \addtogroup EFUL
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 912}
 *
 */
struct internal_eful_data_S
{
    /**
     * worker configuration
     */
    struct EFUL_cfg_S config;
    /**
     * variant configuration pointer
     */
    const struct CASP_variant_cfg_S *p_variant_config;
#ifdef XEFUL_DBG_ENABLE
    /**
     * worker debug data
     */
    struct EFUL_dbg_data_S debug;
#endif
    /**
     * Data of the previous cycle
     */
    struct EFUL_feedback_data_S feedback_data;
    /**
     * Data from EFUL preprocessing
     */
    struct EFUL_preprocessing_S preprocessing_data;
    /**
     * Data for state transition
     */
    struct EFUL_state_transitions_S transition_data;
    /**
     * status of worker
     */
    enum CASP_status_code_E status;
    /**
     * error code of worker
     */
    enum CASP_error_code_E error;
    /**
     * ESS cancel reason
     */
    enum CASP_lat_func_cancel_reason_E ess_cancel_reason;
    /**
     * current state from worker ESS
     */
    enum CASP_ess_state_info_E ess_current_state;
    /**
     * counter for output of worker
     */
    u8 update_count;
    /**
     * flag indicating if variant configuration is set or not
     */
    bool_T var_config_is_set;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;
    /**
     * Start up completed flag
     */
    bool_T is_startup_complete;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct internal_eful_data_S g_eful;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static void GetDefaultConfig(struct EFUL_cfg_S *p_config);
static bool_T IsConfigValid(const struct EFUL_cfg_S *p_config);
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
static void SetOutputInvalid(const struct EFUL_output_S *p_output);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
static void Process(const struct EFUL_input_S *p_input, const struct EFUL_output_S *p_output);
static void CalculateOutput(const struct EFUL_input_S *p_input,
                            const struct EFUL_output_S *p_output);
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
static void UpdateStateMachine(const struct EFUL_state_transitions_S *p_transition);
static void SetEssOutput(const struct EFUL_preprocessing_S *p_preproc,
                         const struct EFUL_output_S *p_output);
static void GetDefaultFeedbackInternal(void);
static void UpdateFeedbackInternal(struct EFUL_feedback_data_S *p_feedback,
                               const struct EFUL_preprocessing_S *p_preproc);
INLINE static bool_T isTrue(u8 val);
#ifdef XEFUL_DBG_ENABLE
static void SetDebugData(const struct EFUL_input_S *p_input,
                         const struct EFUL_preprocessing_S *p_preproc,
                         const struct EFUL_state_transitions_S *p_transition);
#endif
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultConfig(struct EFUL_cfg_S *p_config)
{
    struct EFUL_cfg_S temp_cfg = EFUL_CFG_S_DEF;
    *p_config = temp_cfg;
}

/**
 * \brief Test if a given configuration is valid.
 *
 * For each parameter a range check is executed.
 *
 * \param[in] p_config: Pointer to component configuration structure.
 * \return TRUE if configuration is valid, FALSE otherwise.
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 221}
 *
 * \verification
 * \vunit
 * \vrevw
 */
static bool_T IsConfigValid(const struct EFUL_cfg_S *p_config)
{
    bool_T cfg_valid = TRUE;

    if (   (isTrue(p_config->test_ignore_coll_trgt) &&
            (   !isTrue(p_config->is_test_mode) ||
                !isTrue(p_config->is_sim_aeb_ess_enable_cond) ||
                !isTrue(p_config->is_sim_aeb_warning_or_braking)))
        || (isTrue(p_config->is_aes_head_on_enabled) && !isTrue(p_config->is_aes_enabled))
        || (isTrue(p_config->is_ess_head_on_enabled) && !isTrue(p_config->is_ess_enabled))
        || (p_config->headon_cfg.head_on_veh_lat_vel_in_mps > 
            p_config->headon_cfg.head_on_veh_lat_vel_out_mps))
    {
        cfg_valid = FALSE;
    }

    return cfg_valid;
}

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 240}
 *
 */
static void SetOutputInvalid(const struct EFUL_output_S *p_output)
{
    if (NULL != p_output->emer_func_plan_input)
    {
        p_output->emer_func_plan_input->valid = FALSE;
    }
    if (NULL != p_output->emergency_function_status)
    {
        p_output->emergency_function_status->valid = FALSE;
    }
}

/**
 * \brief State Machine from Worker ESS - 4 States: Disabled, Suspend, Ready to
 * Assist & Fail
 *
 * \param[in] p_transition: Data of state transition
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1414}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 901}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 906}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1413}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 908}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 988}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1071}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1415}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1416}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1761}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static void UpdateStateMachine(const struct EFUL_state_transitions_S *p_transition)
{
    switch (g_eful.ess_current_state)
    {
    case CASP_ESI_DISABLED:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->suspend)
        {
            g_eful.ess_current_state = CASP_ESI_SUSPEND;
        }
        else
        {
           /* Keep in the current state */
        }
        break;

    case CASP_ESI_FAIL:
        if (!p_transition->fail)
        {
            if (p_transition->suspend)
            {
                g_eful.ess_current_state = CASP_ESI_SUSPEND;
            }
            else
            {
                g_eful.ess_current_state = CASP_ESI_DISABLED;
            }
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_SUSPEND:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->suspend_to_available)
        {
            g_eful.ess_current_state = CASP_ESI_AVAILABLE;
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_AVAILABLE:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->available_to_suspend)
        {
            g_eful.ess_current_state = CASP_ESI_SUSPEND;
        }
        else if (p_transition->available_to_r2a)
        {
            g_eful.ess_current_state = CASP_ESI_READY_TO_ASSIST;
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_READY_TO_ASSIST:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->r2a_to_available)
        {
            g_eful.ess_current_state = CASP_ESI_AVAILABLE;
        }
        else if (p_transition->r2a_to_assist)
        {
            g_eful.ess_current_state = CASP_ESI_EVASION_ASSIST;
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_EVASION_ASSIST:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->assist_to_wait)
        {
            g_eful.ess_current_state = CASP_ESI_WAIT;
        }
        else if (p_transition->assist_to_r2a)
        {
            g_eful.ess_current_state = CASP_ESI_READY_TO_ASSIST;
        }
        else if (p_transition->assist_to_align)
        {
            g_eful.ess_current_state = CASP_ESI_HEADING_ALIGNMENT;
        }
        else if (p_transition->assist_to_available)
        {
            g_eful.ess_current_state = CASP_ESI_AVAILABLE;
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_WAIT:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->wait_to_suspend)
        {
            g_eful.ess_current_state = CASP_ESI_SUSPEND;
        }
        else if (p_transition->wait_to_return2path)
        {
            g_eful.ess_current_state = CASP_ESI_RETURN_TO_PATH;
        }
        else
        {
            /* Keep in the current state */
        }
        break;

    case CASP_ESI_RETURN_TO_PATH:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->return2path_to_suspend)
        {
            g_eful.ess_current_state = CASP_ESI_SUSPEND;
        }
        else
        {
            /* Keep in the current state */
        }

        break;

    case CASP_ESI_HEADING_ALIGNMENT:
        if (p_transition->fail)
        {
            g_eful.ess_current_state = CASP_ESI_FAIL;
        }
        else if (p_transition->disabled)
        {
            g_eful.ess_current_state = CASP_ESI_DISABLED;
        }
        else if (p_transition->align_to_available)
        {
            g_eful.ess_current_state = CASP_ESI_AVAILABLE;
        }
        else
        {
            /* Keep in the current state */
        }
        break;
    default:
        /* COVERAGE */
        /* we do not expect any other state yet, transit to fail */
        XEFUL_ERRT(FALSE, ERRT_ASSERT);
        g_eful.ess_current_state = CASP_ESI_FAIL;
        break;
    }
}

/**
 * \brief Set Output of ESS
 *
 * \param[in]  p_preproc: Data from pre_processing
 * \param[out] p_output: Output of worker
 *
 * \verification
 * \vunit
 * \vrevw
 */
static void SetEssOutput(const struct EFUL_preprocessing_S *p_preproc,
                         const struct EFUL_output_S *p_output)
{
    /* Current EFUL State*/
    p_output->emergency_function_status->ess_state_info = g_eful.ess_current_state;

    /* Potential collision detected on the adjacent lane for ESPL */
    p_output->emergency_function_status->adj_lane_pot_coll_detected = p_preproc->pot_coll_detected_adj_lane;

    /* Driver evasion direction for ESPL */
    p_output->emergency_function_status->evasion_direction = p_preproc->driv_evas_dir_maneuver;

    /* Maneuver completed */
    p_output->emergency_function_status->is_maneuver_completed = p_preproc->maneuver_completed;

    /* Ess Cancel Reason */
    p_output->emergency_function_status->ess_cancel_reason = g_eful.ess_cancel_reason;

    /* Maximum Allowed Lateral Displacement For No Lane Scenario */
    p_output->emer_func_plan_input->max_allow_lat_disp_no_lanes_cm = p_preproc->max_allow_lat_disp_no_lanes_cm;
    /* Evasive steering mode of operation */
    p_output->emer_func_plan_input->operation_mode = p_preproc->evasive_steering_mode;
    p_output->emer_func_plan_input->is_headon_target = p_preproc->is_valid_head_on_target;
}

/**
 * \brief Initialize data structure storing data from last cycle
 */
static void GetDefaultFeedbackInternal(void)
{
    g_eful.ess_current_state = CASP_ESI_DISABLED;
}

/**
 * \brief Fill internal feedback data
 *
 * \param[out] p_feedback: feedback data
 *
 * \verification
 * \vunit
 * \vrevw
 */
static void UpdateFeedbackInternal(struct EFUL_feedback_data_S *p_feedback,
                               const struct EFUL_preprocessing_S *p_preproc)
{
    p_feedback->ess_state = g_eful.ess_current_state;
    p_feedback->evasive_steering_mode = p_preproc->evasive_steering_mode;
}

/**
 * \brief Conversion from u8 to boolean
 */
INLINE static bool_T isTrue(u8 val)
{
    return (0U != val);
}

#ifdef XEFUL_DBG_ENABLE
/**
 * \brief Set Debug Data.
 *
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \verification
 * \vunit
 * \vrevw
 */
static void SetDebugData(const struct EFUL_input_S *p_input,
                         const struct EFUL_preprocessing_S *p_preproc,
                         const struct EFUL_state_transitions_S *p_transition)
{
    g_eful.debug.ess_active = p_transition->r2a_to_assist;
    g_eful.debug.speed_range_flag = p_preproc->speed_valid;
    g_eful.debug.lane_width_flag = p_preproc->lane_width_flag;

    g_eful.debug.lateral_acceleration_valid = p_preproc->is_lat_acceleration_valid;
    g_eful.debug.driver_overrule_flag = p_preproc->driver_overule_flag;
    g_eful.debug.driver_ovrl_str = p_preproc->driver_ovrl_str_flag;
    g_eful.debug.driver_ovrl_gas_pedal = p_preproc->driver_ovrl_gas_pedal_flag;
    g_eful.debug.driver_ovrl_braking_pressed = p_preproc->driver_ovrl_braking_pressed_flag;
    g_eful.debug.maneuver_completed = p_preproc->maneuver_completed;
    g_eful.debug.inhibit_flag = p_transition->inhibit_flag;
    g_eful.debug.vehicle_sensor_fail_condition =   p_input->host_state_gen->yaw_rate_offset_abnormal
                                                || p_input->host_state_gen->yaw_rate_abnormal
                                                || p_input->host_state_gen->steer_wheel_offset_abnormal;
    g_eful.debug.driving_direction_invalid = !p_preproc->driving_direction_valid;
    g_eful.debug.ess_scenario_valid = p_preproc->ess_scenario_valid;
    g_eful.debug.pot_coll_detected_adj_lane = p_preproc->pot_coll_detected_adj_lane;
    g_eful.debug.coll_target_change = p_preproc->coll_target_change_flag;
    g_eful.debug.adjacent_lane_invalid = p_preproc->adjacent_lane_invalid;
    g_eful.debug.max_procedure_time_over = p_preproc->max_procedure_time_over;
    g_eful.debug.coll_target_lost_flag = p_preproc->coll_target_lost_flag;
    g_eful.debug.is_wait_time_exceeded= p_preproc->is_wait_time_exceeded;
    g_eful.debug.is_return_path_allowed = p_preproc->is_return_path_allowed;
    g_eful.debug.fail_flag= p_transition->fail;
    





}
#endif
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
/**
 * \brief Calculates the output of the worker.
 *
 * If an error occurs the error code is set to CASP_EC_INPUT_INVALID, CASP_EC_CRITICAL or CASP_EC_OUTPUT_INVALID and the
 * status code may change to CASP_SC_ERROR indicating a reset is required.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 244}
 *
 * \verification
 * \vunit
 * \vrevw
 */
static void CalculateOutput(const struct EFUL_input_S *p_input,
                            const struct EFUL_output_S *p_output)
{
    enum CASP_error_code_E error;
    bool_T is_error = FALSE;
    if ((!p_input->host_state_gen->valid)
        || (!p_input->road_model->valid)
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        || (!p_input->hmi_input->valid)
        || (!p_input->veh_input_signals->valid)
        || (!p_input->aeb_ess_input->valid)
        || (!p_input->ess_planning_state->valid)
        || (!p_input->collision_target_info->valid)
        || (!p_input->ess_activation_data->valid)
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
        || (!p_input->common_lat_act_data->valid)
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
        || (!p_input->adj_lane_obj_info->valid)
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */
#if (F_AD_ONCD_INFO == F_DAS_ON)
        || (!p_input->oncoming_vehicle_info->valid)
#endif /* (F_AD_ONCD_INFO == F_DAS_ON) */
        )

    {
        is_error = TRUE;
        g_eful.error = CASP_EC_INPUT_INVALID;
    }

    if (!is_error)
    {
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

        EFUL_PreProcUpdate(p_input, &g_eful.feedback_data, &g_eful.preprocessing_data);

        EFUL_TransEvalUpdate(p_input, &g_eful.feedback_data, &g_eful.preprocessing_data, &g_eful.transition_data, &g_eful.ess_cancel_reason);

        UpdateStateMachine(&g_eful.transition_data);

        SetEssOutput(&g_eful.preprocessing_data, p_output);
#ifdef XEFUL_DBG_ENABLE
        SetDebugData(p_input, &g_eful.preprocessing_data, &g_eful.transition_data);
#endif
        UpdateFeedbackInternal(&g_eful.feedback_data, &g_eful.preprocessing_data);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
    }

    /* set update count and timestamp for output */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    p_output->emer_func_plan_input->update_count = g_eful.update_count;
    p_output->emer_func_plan_input->timestamp_us = p_input->host_state_gen->timestamp_us;

    p_output->emergency_function_status->update_count = g_eful.update_count;
    p_output->emergency_function_status->timestamp_us = p_input->host_state_gen->timestamp_us;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

    /* error handling */
    if (!is_error)
    {
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        p_output->emer_func_plan_input->valid = TRUE;
        p_output->emergency_function_status->valid = TRUE;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

    }
    else
    {
        /* set status to error to trigger reset from middleware */
        /* intermediate solution until global solution for degraded mode */
        error = g_eful.error;
        EFUL_Reset();
        /* TODO: intermediate solution */
        g_eful.is_startup_complete = TRUE;
        g_eful.error = error;
    }
}

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code CASP_EC_INPUT_NULL is set.
 * Then feedback signals where checked for non null pointer and validity. If not passing, the feedback input will be
 * replaced by default values.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 243}
 *
 * \verification
 * \vunit
 * \vrevw
 */
static void Process(const struct EFUL_input_S *p_input,
                    const struct EFUL_output_S *p_output)
{
    struct EFUL_input_S loc_input;
    /* Default Values for Feedback Signals */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct CASP_ess_planning_status_S default_ess_planning_state = { 0 };
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
    u32 timestamp_us;

    /* check all non feedback inputs */
    if (   (!g_eful.is_startup_complete)
        && (   ((NULL == p_input->host_state_gen) || (!p_input->host_state_gen->valid))
            || (   ((NULL == p_input->road_model) || (!p_input->road_model->valid))
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
                && ((NULL == p_input->collision_target_info) || (!p_input->collision_target_info->valid))
                && ((NULL == p_input->ess_activation_data) || (!p_input->ess_activation_data->valid))
                && ((NULL == p_input->aes_ess_free_path) || (!p_input->aes_ess_free_path->valid))
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
                && ((NULL == p_input->common_lat_act_data) || (!p_input->common_lat_act_data->valid))
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
#if (F_AD_INT_ALCD == F_DAS_ON)
                && ((NULL == p_input->adj_lane_obj_info) || (!p_input->adj_lane_obj_info->valid))
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */
       )))
    {
        if ((NULL == p_input->host_state_gen) || (!p_input->host_state_gen->valid))
        {
            timestamp_us = 0U;
        }
        else
        {
            timestamp_us = p_input->host_state_gen->timestamp_us;
        }

        /* set error to input invalid */
        g_eful.error = CASP_EC_INPUT_INVALID;

        /* Set Output */
        (void)memset(p_output->emer_func_plan_input, 0, sizeof(*p_output->emer_func_plan_input));
        p_output->emer_func_plan_input->valid = TRUE;
        p_output->emer_func_plan_input->update_count = g_eful.update_count;
        p_output->emer_func_plan_input->timestamp_us = timestamp_us;

        (void)memset(p_output->emergency_function_status, 0, sizeof(*p_output->emergency_function_status));
        p_output->emergency_function_status->ess_state_info = CASP_ESI_DISABLED;
        p_output->emergency_function_status->valid = TRUE;
        p_output->emergency_function_status->update_count = g_eful.update_count;
        p_output->emergency_function_status->timestamp_us = timestamp_us;
    }
    else if (   (NULL != p_input->host_state_gen)
             && (NULL != p_input->road_model)
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
             && (NULL != p_input->hmi_input)
             && (NULL != p_input->veh_input_signals)
             && (NULL != p_input->aeb_ess_input)
             && (NULL != p_input->collision_target_info)
             && (NULL != p_input->ess_activation_data)
             && (NULL != p_input->aes_ess_free_path)
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
             && (NULL != p_input->common_lat_act_data)
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
             && (NULL != p_input->adj_lane_obj_info)
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */
            )
    {
        /* copy input to make it overrideable */
        loc_input = *p_input;




#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        /* check feedback signals */
        if (   (NULL == p_input->ess_planning_state)
            || (!p_input->ess_planning_state->valid))
        {
            
            default_ess_planning_state.valid = TRUE;
            loc_input.ess_planning_state = &default_ess_planning_state;
            
        }
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

        
        CalculateOutput(&loc_input, p_output);

        g_eful.is_startup_complete = TRUE;

    }
    else
    {
        g_eful.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of EFUL_Update() */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        XEFUL_ERRT(NULL != p_input->hmi_input, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->veh_input_signals, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->aeb_ess_input, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->aes_ess_free_path, ERRT_HIGH);        
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
        XEFUL_ERRT(NULL != p_input->collision_target_info, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->road_model, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_input->ess_activation_data, ERRT_HIGH);
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
        XEFUL_ERRT(NULL != p_input->common_lat_act_data, ERRT_HIGH);
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
        XEFUL_ERRT(NULL != p_input->adj_lane_obj_info, ERRT_HIGH);
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \brief Set all static data to defaults, status to error
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 228}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 234}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
void EFUL_Init(void)
{
    /* Reset that worker configurations were set. */
    g_eful.config_is_set = FALSE;
    g_eful.var_config_is_set = FALSE;

    g_eful.status = CASP_SC_ERROR;
    g_eful.error = CASP_EC_SETUP_INCOMPLETE;

    EFUL_PreProcInit();
    EFUL_TransEvalInit();
}

/**
 * \brief Accept variant config pointer
 *
 * \param[in] p_config: pointer to variant config
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 230}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
bool_T EFUL_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_eful.p_variant_config = p_config;
        g_eful.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XEFUL_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}

/**
 * \brief Get EFUL worker config pointer
 *
 * \param[in] p_config: pointer to worker config
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 170}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 220}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
void EFUL_GetConfig(struct EFUL_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (g_eful.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_eful.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XEFUL_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * \brief Set EFUL worker config via pointer
 *
 * \param[in] p_config: pointer to worker config
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 220}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
bool_T EFUL_SetConfig(const struct EFUL_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        /* Check if all config parameters are in the specified range. */
        if (IsConfigValid(p_config))
        {
            g_eful.config = *p_config;
            g_eful.config_is_set = TRUE;
            config_valid = TRUE;
        }
    }
    else
    {
        XEFUL_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

/**
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 232}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 235}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 237}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
void EFUL_Reset(void)
{
    if (   g_eful.var_config_is_set
        && g_eful.config_is_set)
    {
        g_eful.update_count = 0U;

        g_eful.ess_current_state = CASP_ESI_DISABLED;

        g_eful.ess_cancel_reason = CASP_LFCR_NA;

        (void)memset(&g_eful.feedback_data, 0, sizeof(g_eful.feedback_data));

#ifdef XEFUL_DBG_ENABLE
        (void)memset(&g_eful.debug, 0, sizeof(g_eful.debug));
#endif
        g_eful.is_startup_complete = FALSE;

        GetDefaultFeedbackInternal();
        EFUL_PreProcReset(g_eful.p_variant_config, &g_eful.config);
        EFUL_TransEvalReset(g_eful.p_variant_config, &g_eful.config
#ifdef XEFUL_DBG_ENABLE
                                   , &g_eful.debug
#endif
                                   );

        g_eful.status = CASP_SC_STANDBY;
        g_eful.error = CASP_EC_NONE;
    }
    else
    {
        g_eful.status = CASP_SC_ERROR;
        g_eful.error = CASP_EC_CONFIG_INVALID;
    }
}

/**
 * \brief Cyclic update function
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 240}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 242}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 243}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 244}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 245}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
void EFUL_Update(const struct EFUL_input_S input,
                 struct EFUL_output_S output)
{
    /* For further EFUL outputs, remove FI Macro and add FI Marco within the function */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    /* invalidate all output */
    SetOutputInvalid(&output);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

    if (CASP_SC_STANDBY == g_eful.status)
    {
        if (     TRUE
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
             && (NULL != output.emer_func_plan_input)
             && (NULL != output.emergency_function_status)
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
                )
        {
            g_eful.status = CASP_SC_UPDATING;
            Process(&input, &output);
            ++g_eful.update_count;

            if (CASP_SC_ERROR != g_eful.status)
            {
                g_eful.status = CASP_SC_STANDBY;
            }
        }
        else
        {
            g_eful.error = CASP_EC_OUTPUT_NULL;
            g_eful.status = CASP_SC_ERROR;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            XEFUL_ERRT(NULL != output.emer_func_plan_input, ERRT_HIGH);
            XEFUL_ERRT(NULL != output.emergency_function_status, ERRT_HIGH);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
        }
    }
    else if (CASP_SC_ERROR != g_eful.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_eful.error = CASP_EC_NOT_IN_STANDBY;
        g_eful.status = CASP_SC_ERROR;
    }
    else
    {
        /* keep old error code */
    }
}

/**
 * \brief Get EFUL status
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 237}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
enum CASP_status_code_E EFUL_GetState(void)
{
    return g_eful.status;
}

/**
 * \brief Get EFUL error
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 83}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 238}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
enum CASP_error_code_E EFUL_GetError(void)
{
    enum CASP_error_code_E ret_val = g_eful.error;

    if (CASP_SC_ERROR != g_eful.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_eful.error = CASP_EC_NONE;
    }

    return ret_val;
}

#ifdef XEFUL_DBG_ENABLE
void EFUL_GetDebugData(struct EFUL_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_eful.debug;
    }
    else
    {
        XEFUL_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif

/**
 * end of doxygen command ingroup
 * \}
 */
