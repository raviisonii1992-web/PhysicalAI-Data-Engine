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
 * \file eful_trans_eval.c
 * \ingroup EFUL
 * \brief EFUL - Emergency Function Logic
 *
 * Source:    eful_trans_eval.c
 * Architect: Dominik Lenk
 * Owner: Safa Kaya
 */


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"
#include "dstring.h"
#include "tmp_pdf.h"
/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "eful_trans_eval.h"
#include "eful_types.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "casp_rat.h"
#include "casp_fun.h"
#include "casp_gen.h"
#include "errt.h"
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
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/**
 * \brief The preprocessing static data - struct definition
 */
struct eful_trans_data_S
{
    /**
     * variant configuration
     */
    const struct CASP_variant_cfg_S *p_variant_cfg;
    /**
     * worker configuration
     */
    const struct EFUL_cfg_S *p_cfg;
#ifdef XEFUL_DBG_ENABLE
    /**
     * worker debug data
     */
    struct EFUL_dbg_data_S *p_debug;
#endif
    /**
     * indicates that initialization is complete
     */
    bool_T initialized;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
/**
 * \brief The preprocessing static data - variable definition
 */
static struct eful_trans_data_S g_eful_trans_data = {0};

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
static bool_T GetFailFlag(const struct EFUL_input_S *p_input,
                          enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason);

static bool_T GetSuspend(const struct EFUL_input_S *p_input);

static bool_T GetInhibit(const struct EFUL_input_S *p_input,
                         const struct EFUL_preprocessing_S *p_preproc,
                         enum CASP_ess_state_info_E ess_state,
                         enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason);

static bool_T GetReadyToAssist(const struct EFUL_input_S *p_input,
                               const struct EFUL_preprocessing_S *p_preproc,
                               const struct EFUL_state_transitions_S *p_transition);

static bool_T SetCancelReason(bool_T condition,
                              enum CASP_lat_func_cancel_reason_E cancel_reason,
                              enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason);

static u8 GetCancelReasonPrio(enum CASP_lat_func_cancel_reason_E cancel_reason);

static bool_T GetSuspendToAvailable(const struct EFUL_input_S *p_input,
                                    const struct EFUL_preprocessing_S *p_preproc);

static bool_T GetAvailableToSuspend(const struct EFUL_input_S *p_input,
                                    const struct EFUL_preprocessing_S *p_preproc,
                                    enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason);

static bool_T GetAvailableToReadyToAssist(const struct EFUL_input_S *p_input,
                                          const struct EFUL_preprocessing_S *p_preproc);

INLINE static bool_T isTrue(u8 val);
INLINE static bool_T isFalse(u8 val);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

/**
 * \brief Check whether the vehicle status is fail
 *
 * \param[in] p_input: Input of the worker
 * \return fail_flag
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 907}
 *
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetFailFlag(const struct EFUL_input_S *p_input,
                          enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason)
{
    const bool_T fail_flag = SetCancelReason(p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_fail,
                                             CASP_LFCR_FAIL, p_current_cancel_reason);

    return fail_flag;
}

/**
 * \brief Transistion from disabled State to Suspend State
 *
 * \param[in] p_input: Input of the worker
 * \return suspend
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 906}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 988}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1741}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetSuspend(const struct EFUL_input_S *p_input)
{
    bool_T suspend;


    /* Check if ESS is switched on or enabled by default */
    const bool_T ess_switch_on =    p_input->hmi_input->lat_input.ess.is_active
                                 || isTrue(g_eful_trans_data.p_variant_cfg->func_cfg.lateral.ess_cfg.is_default_on);

    const bool_T ess_enable =     ess_switch_on
                              && isTrue(g_eful_trans_data.p_variant_cfg->func_cfg.lateral.is_ess_available)
                              && ((isTrue(g_eful_trans_data.p_cfg->is_ess_enabled))
                               || (isTrue(g_eful_trans_data.p_cfg->is_aes_enabled)));

    /* If test mode enable then we use aeb fake signal */
    const bool_T ess_test_mode =    isTrue(g_eful_trans_data.p_cfg->is_test_mode)
                                 && isTrue(g_eful_trans_data.p_cfg->is_sim_aeb_ess_enable_cond)
                                 && ((isTrue(g_eful_trans_data.p_cfg->is_ess_enabled))
                                 || (isTrue(g_eful_trans_data.p_cfg->is_aes_enabled)));

    suspend = ess_test_mode || ess_enable;

    /* TODO: Move to set */
    /* Store Debug Data */
#ifdef XEFUL_DBG_ENABLE
    g_eful_trans_data.p_debug->ess_switch_on = ess_switch_on;
    g_eful_trans_data.p_debug->ess_on = ess_enable;
#endif

    return suspend;
}

/**
 * \brief Check if deactivation conditions are valid
 *
 * \param[in] p_input: Input of the worker
 * \param[in] p_preproc: Data from pre_processing
 * \return inhibit_flag: TRUE if deactivation condition is valid, FALSE
 * otherwise
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 643}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 904}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1173}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1756}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1757}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1758}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetInhibit(const struct EFUL_input_S *p_input,
                         const struct EFUL_preprocessing_S *p_preproc,
                         enum CASP_ess_state_info_E ess_state,
                         enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason)
{
    bool_T coll_target_change, coll_target_lost, coll_target_lost_ess_not_act;
    bool_T inhibit_flag = FALSE;
    bool_T aes_free_path_flg = FALSE;

    if (isTrue(g_eful_trans_data.p_cfg->test_ignore_coll_trgt))
    {
        coll_target_lost = FALSE;
        coll_target_change = FALSE;
        coll_target_lost_ess_not_act = FALSE;
    }
    else
    {
        coll_target_lost = p_preproc->coll_target_lost_flag;
        coll_target_change = p_preproc->coll_target_change_flag;
        coll_target_lost_ess_not_act = p_input->collision_target_info->is_collision_target_lost;
    }

    const bool_T free_path_unavail = (CASP_SIDE_NONE == p_input->aes_ess_free_path->steering_allowed_in_lane);

    const bool_T aeb_braking_not_allowed = (CASP_ESM_AES_IN_LANE == p_preproc->evasive_steering_mode)
            ? isFalse(g_eful_trans_data.p_variant_cfg->func_cfg.lateral.aes_cfg.enable_while_aeb_braking)
            : isFalse(g_eful_trans_data.p_variant_cfg->func_cfg.lateral.ess_cfg.enable_while_aeb_braking);

    /* Basic inhibit conditions */
    inhibit_flag =   SetCancelReason(p_input->host_state_gen->yaw_rate_abnormal, CASP_LFCR_YAW_RATE_ABN, p_current_cancel_reason);

    inhibit_flag =   SetCancelReason(p_input->host_state_gen->yaw_rate_offset_abnormal, CASP_LFCR_YAW_RATE_OFF, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_input->host_state_gen->steer_wheel_offset_abnormal, CASP_LFCR_STR_WHL_OFF, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_suspend, CASP_LFCR_EXT_INHIBIT, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_input->host_state_gen->standstill, CASP_LFCR_STANDSTILL, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(!p_preproc->driving_direction_valid, CASP_LFCR_DRIVING_DIR, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_preproc->hands_off_flag, CASP_LFCR_HANDSOFF, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(CASP_ES_NORMAL != p_input->hmi_input->lat_input.common.eps_status, CASP_LFCR_EPS_ABN, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_preproc->max_procedure_time_over, CASP_LFCR_ASST_TIME_EXCEED, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(coll_target_change, CASP_LFCR_COLL_TRGT_CHANGE, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_preproc->pot_coll_detected_adj_lane, CASP_LFCR_ADJ_LANE_OBJ_COLL, p_current_cancel_reason)
                  || inhibit_flag;

    inhibit_flag =   SetCancelReason(p_preproc->adjacent_lane_invalid, CASP_LFCR_ADJ_LANE_INVALID, p_current_cancel_reason)
                  || inhibit_flag;

    /* Additional inhibit conditions for active steering (EVASION_ASSIST) and not active steering (READY_TO_ASSIST) */
    if (CASP_ESI_READY_TO_ASSIST == ess_state)
    {
        inhibit_flag =   SetCancelReason(p_input->aeb_ess_input->is_aeb_braking && aeb_braking_not_allowed,
                                         CASP_LFCR_AEB_ACT, p_current_cancel_reason)
                      || inhibit_flag;

        if (p_input->collision_target_info->valid)
        {
            const bool_T target_class_unsupported =    !(p_preproc->ess_scenario_valid || p_preproc->aes_scenario_valid)
                                                    && !p_preproc->is_target_class_supported;

            inhibit_flag =   SetCancelReason(target_class_unsupported, CASP_LFCR_TRGT_CLASS_UNSUPP, p_current_cancel_reason)
                          || inhibit_flag;

            if (p_preproc->is_head_on_target && !p_preproc->is_valid_head_on_target)
            {
                const bool_T dist_inhibit = SetCancelReason(!p_preproc->head_on_dist_valid,
                                                            CASP_LFCR_TRGT_DIST_RANGE, p_current_cancel_reason);
                const bool_T angle_inhibit = SetCancelReason(!p_preproc->head_on_angle_valid,
                                                             CASP_LFCR_TRGT_ANG_RANGE, p_current_cancel_reason);
                const bool_T lat_vel_inhibit = SetCancelReason(!p_preproc->head_on_lat_vel_valid,
                                                               CASP_LFCR_TRGT_LAT_VEL_RANGE, p_current_cancel_reason);

                inhibit_flag = dist_inhibit || angle_inhibit || lat_vel_inhibit || inhibit_flag;
            }
        }

        if (!p_preproc->speed_valid && !p_preproc->is_head_on_target)
        {
            const u8 classification = (u8)p_input->collision_target_info->classification;
            const bool_T rel_speed_inhibit = (   (!p_preproc->veh_rel_speed_range_flag && ((classification == (u8)CASP_C_CAR) || (classification == (u8)CASP_C_TRUCK)))
                                              || (!p_preproc->bike_rel_speed_range_flag && (classification == (u8)CASP_C_MOTORBIKE)));

            if (rel_speed_inhibit)
            {
                (void)SetCancelReason(rel_speed_inhibit, CASP_LFCR_REL_SPD_RANGE, p_current_cancel_reason);
            }
            else
            {
                (void)SetCancelReason(!p_preproc->speed_valid, CASP_LFCR_VEH_SPD_RANGE, p_current_cancel_reason);
            }
            inhibit_flag = TRUE;
        }

        if (!p_preproc->lane_width_flag)
        {
            const bool_T lanes_not_detected = (CASP_LQ_DETECTED != p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L].quality)
                                           && (CASP_LQ_DETECTED != p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R].quality);
            const bool_T no_lanes_inhibit = lanes_not_detected && isFalse(g_eful_trans_data.p_cfg->is_ess_no_lanes_allowed);

            if (no_lanes_inhibit)
            {
                (void)SetCancelReason(no_lanes_inhibit, CASP_LFCR_LANE_RECOGN, p_current_cancel_reason);
            }
            else
            {
                (void)SetCancelReason(!p_preproc->lane_width_flag, CASP_LFCR_LANE_WIDTH, p_current_cancel_reason);
            }
            inhibit_flag = TRUE;
        }

        inhibit_flag =   SetCancelReason(coll_target_lost_ess_not_act && p_preproc->collision_target_still_ahead,
                                         CASP_LFCR_COLL_TARGET_LOST, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =  SetCancelReason(coll_target_lost, CASP_LFCR_COLL_TARGET_LOST, p_current_cancel_reason)
                      || inhibit_flag;
        
        inhibit_flag =   SetCancelReason(p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_available, CASP_LFCR_EXT_INHIBIT, p_current_cancel_reason)
                || inhibit_flag;

        /* Inhibit if the scenario is not valid for the current mode (AES) */
        if (p_preproc->evasive_steering_mode == CASP_ESM_AES_IN_LANE)
        {
            inhibit_flag = !p_preproc->aes_scenario_valid || inhibit_flag;

            inhibit_flag = SetCancelReason(free_path_unavail, CASP_LFCR_FREE_PATH_UNAVA, p_current_cancel_reason) ||inhibit_flag;
        }
    }   
    else if (CASP_ESI_EVASION_ASSIST == ess_state)
    {
        inhibit_flag =   SetCancelReason(p_input->aeb_ess_input->is_aeb_braking && aeb_braking_not_allowed,
                                         CASP_LFCR_AEB_ACT, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =  SetCancelReason(coll_target_lost, CASP_LFCR_COLL_TARGET_LOST, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_str_flag, CASP_LFCR_STR_TRQ_CANCEL, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_gas_pedal_flag, CASP_LFCR_GAS_PEDAL_PRESSED, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_braking_pressed_flag, CASP_LFCR_BRAKE_CANCEL, p_current_cancel_reason)
                      || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_available, CASP_LFCR_EXT_INHIBIT, p_current_cancel_reason)
                      || inhibit_flag;

        if (p_preproc->evasive_steering_mode == CASP_ESM_AES_IN_LANE)
        {
            inhibit_flag =   SetCancelReason(p_input->hmi_input->lat_input.ess.inhibit_to_heading_alignment, CASP_LFCR_EXT_INHIBIT, p_current_cancel_reason)
                          || inhibit_flag;

            inhibit_flag = SetCancelReason(free_path_unavail, CASP_LFCR_FREE_PATH_UNAVA, p_current_cancel_reason) || inhibit_flag;
        }

        inhibit_flag =  !p_input->ess_planning_state->ess_active
                      || inhibit_flag;

        /*AES Deactivation Conditions*/
        if (p_preproc->evasive_steering_mode == CASP_ESM_AES_IN_LANE)
        {
            inhibit_flag = p_input->ess_planning_state->maneuver_executed
                         || inhibit_flag;
            if(p_input->aes_ess_free_path->steering_allowed_in_lane == CASP_SIDE_NONE)
            {
                aes_free_path_flg = TRUE;
            }
            else
            {
                aes_free_path_flg = FALSE;
            }
            inhibit_flag = aes_free_path_flg || inhibit_flag;
        }
    }
    else if (   (CASP_ESI_WAIT== ess_state)
             || (CASP_ESI_RETURN_TO_PATH == ess_state))
    {
        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_str_flag, CASP_LFCR_STR_TRQ_CANCEL, p_current_cancel_reason)
                       || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_gas_pedal_flag, CASP_LFCR_GAS_PEDAL_PRESSED, p_current_cancel_reason)
                       || inhibit_flag;

        inhibit_flag =   SetCancelReason(p_preproc->driver_ovrl_braking_pressed_flag, CASP_LFCR_BRAKE_CANCEL, p_current_cancel_reason)
                       || inhibit_flag;
    }
    else
    {
        /* Do nothing */
    }


    return inhibit_flag;
}

/**
 * \brief Checks the transition conditions from Suspend to Available state.
 *
 * \param[in] p_input: Input of the worker.
 * \param[in] p_preproc: Data from pre_processing.
 * \return TRUE if transition conditions are met, FALSE otherwise.
 * 
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1742}
 */
static bool_T GetSuspendToAvailable(const struct EFUL_input_S *p_input,
                                    const struct EFUL_preprocessing_S *p_preproc)
{
    bool_T suspend_to_available;

    suspend_to_available= (CASP_AEBS_OPERATIONAL == p_input->aeb_ess_input->aeb_state)
                      &&  !p_preproc->hands_off_flag
                      &&   p_preproc->is_lat_acceleration_valid
                      &&  !p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_suspend;
   
    return suspend_to_available;       
}

/**
 * \brief Checks the transition conditions from Available to Suspend state.
 *
 * \param[in] p_input: Input of the worker.
 * \param[in] p_preproc: Data from pre_processing.
 * \param[in] p_current_cancel_reason: Pointer to current ess cancellation
 * reason. \return TRUE if transition conditions are met, FALSE otherwise.
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1743}
 */
static bool_T GetAvailableToSuspend(const struct EFUL_input_S *p_input,
                                    const struct EFUL_preprocessing_S *p_preproc,
                                    enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason)
{
    bool_T available_to_suspend;

    available_to_suspend = SetCancelReason((CASP_AEBS_OPERATIONAL != p_input->aeb_ess_input->aeb_state),
                                           CASP_LFCR_AEB_INACT,
                                           p_current_cancel_reason);

    available_to_suspend = available_to_suspend
                       || p_preproc->hands_off_flag
                       || !p_preproc->is_lat_acceleration_valid
                       || p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_suspend;

    return available_to_suspend;
}

/**
 * \brief Checks the transition conditions from Available to ReadyToAssist
 * state.
 *
 * \param[in] p_input: Input of the worker.
 * \param[in] p_preproc: Data from pre_processing.
 * \return TRUE if transition conditions are met, FALSE otherwise.
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1754}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1755}
 */
static bool_T GetAvailableToReadyToAssist(const struct EFUL_input_S *p_input,
                                           const struct EFUL_preprocessing_S *p_preproc)
{
    bool_T available_to_r2a;
    bool_T aeb_trigger;

    if (isTrue(g_eful_trans_data.p_variant_cfg->func_cfg.lateral.ess_cfg.enable_while_aeb_braking))
    {
        aeb_trigger = p_input->aeb_ess_input->is_aeb_warning
                         || p_input->aeb_ess_input->is_aeb_braking;
    }
    else
    {
        aeb_trigger = p_input->aeb_ess_input->is_aeb_warning
                       && !p_input->aeb_ess_input->is_aeb_braking;
    }

    available_to_r2a = (aeb_trigger || isTrue(g_eful_trans_data.p_cfg->is_sim_aeb_warning_or_braking))
                       && (p_preproc->ess_scenario_valid || p_preproc->aes_scenario_valid);
    return available_to_r2a;
}

/**
 * \brief Function saves the cancellation reason, if it has a higher prio than the already saved one.
 *
 * \param[in] condition: condition to be checked
 * \param[in] ess_cancel_reason.
 * \param[in, out] p_current_cancel_reason: Pointer to current ess cancellation reason
 * \return condition (this is a simple pass through)
 */
static bool_T SetCancelReason(bool_T condition,
                              enum CASP_lat_func_cancel_reason_E cancel_reason,
                              enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason)
{
    if (   (GetCancelReasonPrio(cancel_reason) < GetCancelReasonPrio(*p_current_cancel_reason))
        && condition)
    {
        *p_current_cancel_reason = cancel_reason;
    }

    return condition;
}

/**
 * \brief Gets the priority of a given lateral function cancellation reason.
 * \details The priority is returned as an unsigned 8-bit integer. A lower value indicates a higher priority.
 *
 * \param[in] cancel_reason: The cancellation reason enum.
 * \return The priority of the cancellation reason.
 */
static u8 GetCancelReasonPrio(enum CASP_lat_func_cancel_reason_E cancel_reason)
{
    u8 cancel_reason_prio;

    switch (cancel_reason)
    {
    case CASP_LFCR_FAIL:
        cancel_reason_prio = 1U;
        break;
    case CASP_LFCR_AEB_INACT:
        cancel_reason_prio = 2U;
        break;
    case CASP_LFCR_AEB_ACT:
        cancel_reason_prio = 3U;
        break;
    case CASP_LFCR_EPS_ABN:
        cancel_reason_prio = 4U;
        break;
    case CASP_LFCR_YAW_RATE_ABN:
        cancel_reason_prio = 5U;
        break;
    case CASP_LFCR_YAW_RATE_OFF:
        cancel_reason_prio = 6U;
        break;
    case CASP_LFCR_STR_WHL_OFF:
        cancel_reason_prio = 7U;
        break;
    case CASP_LFCR_EXT_INHIBIT:
        cancel_reason_prio = 8U;
        break;
    case CASP_LFCR_BRAKE_CANCEL:
        cancel_reason_prio = 9U;
        break;
    case CASP_LFCR_FREE_PATH_UNAVA:
        cancel_reason_prio = 10U;
        break;
    case CASP_LFCR_ADJ_LANE_INVALID:
        cancel_reason_prio = 11U;
        break;
    case CASP_LFCR_LANE_RECOGN:
        cancel_reason_prio = 12U;
        break;
    case CASP_LFCR_LANE_WIDTH:
        cancel_reason_prio = 13U;
        break;
    case CASP_LFCR_STR_TRQ_CANCEL:
        cancel_reason_prio = 14U;
        break;
    case CASP_LFCR_COLL_TARGET_LOST:
        cancel_reason_prio = 15U;
        break;
    case CASP_LFCR_COLL_TRGT_CHANGE:
        cancel_reason_prio = 16U;
        break;
    case CASP_LFCR_ADJ_LANE_OBJ_COLL:
        cancel_reason_prio = 17U;
        break;
    case CASP_LFCR_TRGT_CLASS_UNSUPP:
        cancel_reason_prio = 18U;
        break;
    case CASP_LFCR_TRGT_DIST_RANGE:
        cancel_reason_prio = 19U;
        break;
    case CASP_LFCR_TRGT_ANG_RANGE:
        cancel_reason_prio = 20U;
        break;
    case CASP_LFCR_TRGT_LAT_VEL_RANGE:
        cancel_reason_prio = 21U;
        break;
    case CASP_LFCR_REL_SPD_RANGE:
        cancel_reason_prio = 22U;
        break;
    case CASP_LFCR_GAS_PEDAL_PRESSED:
        cancel_reason_prio = 23U;
        break;
    case CASP_LFCR_ASST_TIME_EXCEED:
        cancel_reason_prio = 24U;
        break;
    case CASP_LFCR_STANDSTILL:
        cancel_reason_prio = 25U;
        break;
    case CASP_LFCR_DRIVING_DIR:
        cancel_reason_prio = 26U;
        break;
    case CASP_LFCR_VEH_SPD_RANGE:
        cancel_reason_prio = 27U;
        break;
    case CASP_LFCR_HANDSOFF:
        cancel_reason_prio = 28U;
        break;

    case CASP_LFCR_NA:
        cancel_reason_prio = U8_MAX;
        break;
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage off
#endif
    default:
        /* COVERAGE */
        /*<< only possible if enum definition changes >>*/
        XEFUL_ERRT(FALSE, ERRT_LOW);
        cancel_reason_prio = U8_MAX;
        break;
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage on
#endif
    }
    return cancel_reason_prio;
}

/**
 * \brief Conversion from u8 to boolean
 */




INLINE static bool_T isTrue(u8 val)
{
    return (0U != val);
}

/**
 * \brief Conversion from u8 to boolean
 */
INLINE static bool_T isFalse(u8 val)
{
    return (0U == val);
}
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

/**
 * \brief This function performs the complete reset of the sub module. All stored data is erased.
 */
void EFUL_TransEvalInit(void)
{
    (void)memset(&g_eful_trans_data, 0, sizeof(g_eful_trans_data));

    g_eful_trans_data.initialized = FALSE;
}

/**
 * \brief Resets all initial states
 *
 * \param[in] p_variant_cfg: Pointer to variant configuration
 * \param[in] p_cfg: Pointer to module configuration
 */
void EFUL_TransEvalReset(const struct CASP_variant_cfg_S *p_variant_cfg,
                         const struct EFUL_cfg_S *p_cfg
#ifdef XEFUL_DBG_ENABLE
                           , struct EFUL_dbg_data_S *p_dbg_data
#endif
                           )
{
    (void)memset(&g_eful_trans_data, 0, sizeof(g_eful_trans_data));

    if ((NULL != p_cfg) && (NULL != p_variant_cfg) )
    {
        g_eful_trans_data.initialized = TRUE;

        g_eful_trans_data.p_cfg = p_cfg;
        g_eful_trans_data.p_variant_cfg = p_variant_cfg;

#ifdef XEFUL_DBG_ENABLE
        g_eful_trans_data.p_debug = p_dbg_data;
#endif

        /* TODO: set initial values here */
    }
    else
    {
        XEFUL_ERRT(NULL != p_cfg, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_variant_cfg, ERRT_HIGH);
        g_eful_trans_data.initialized = FALSE;
    }
}

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief Performs an update for preprocessing data
 * \param[in] p_input: Pointer to alfu worker input
 * \param[out] p_prerpocessing: Pointer to the elkas preprocessing data
 * \return FALSE if evaluation could be done, TRUE otherwise
 *
 * requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1759}
 */
void EFUL_TransEvalUpdate(const struct EFUL_input_S *p_input,
                          const struct EFUL_feedback_data_S *p_feedback,
                          const struct EFUL_preprocessing_S *p_preproc,
                          struct EFUL_state_transitions_S *p_transition,
                          enum CASP_lat_func_cancel_reason_E *p_current_cancel_reason)
{
    if ((NULL != p_input) && (NULL != p_feedback) && (NULL != p_preproc) && (NULL != p_transition) && (NULL != p_current_cancel_reason))
    {
        if (TRUE == g_eful_trans_data.initialized)
        {
            *p_current_cancel_reason = CASP_LFCR_NA;
            p_transition->fail = GetFailFlag(p_input, p_current_cancel_reason);
            p_transition->suspend = GetSuspend(p_input);
            p_transition->inhibit_flag = GetInhibit(p_input, p_preproc, p_feedback->ess_state, p_current_cancel_reason);
            p_transition->suspend_to_available = GetSuspendToAvailable(p_input, p_preproc);
            p_transition->available_to_suspend = GetAvailableToSuspend(p_input, p_preproc, p_current_cancel_reason);
            p_transition->available_to_r2a = GetAvailableToReadyToAssist(p_input, p_preproc);
            p_transition->r2a_to_assist = p_input->ess_planning_state->ess_active;

            p_transition->assist_to_wait =    p_preproc->maneuver_completed
                                           && isTrue(g_eful_trans_data.p_cfg->is_return_to_path_allowed);
            p_transition->assist_to_available =    p_preproc->maneuver_completed
                                                || p_transition->inhibit_flag;                                  
            p_transition->assist_to_r2a =      p_input->hmi_input->lat_input.ess.inhibits.inhibit_to_ready_to_assist;
            p_transition->wait_to_suspend =    p_preproc->is_wait_time_exceeded
                                            || p_transition->inhibit_flag;
            p_transition->wait_to_return2path =    p_preproc->is_return_path_allowed
                                                && !p_transition->inhibit_flag;
            p_transition->return2path_to_suspend =    p_input->ess_planning_state->return_maneuver_executed
                                                   || p_input->aeb_ess_input->is_aeb_braking
                                                   || p_input->aeb_ess_input->is_aeb_warning
                                                   || p_transition->inhibit_flag;
            p_transition->assist_to_align =    (CASP_ESM_AES_IN_LANE == p_preproc->evasive_steering_mode)
                                            && p_preproc->is_ego_passed_collision_target
                                            && p_transition->inhibit_flag;
            p_transition->align_to_available =    p_input->ess_planning_state->heading_alignment_complete
                                               || p_preproc->is_heading_align_time_exceeded;
            p_transition->r2a_to_available =   !p_preproc->is_lat_acceleration_valid
                                ||  p_transition->inhibit_flag
                                || (p_preproc->is_head_on_target && !p_preproc->is_valid_head_on_target);
            p_transition->disabled =    !p_input->hmi_input->lat_input.ess.is_active;

                    /* TODO: add proper error checks in preprocessing */
        }
    }
    else
    {
        XEFUL_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
/**
 * \}
 */