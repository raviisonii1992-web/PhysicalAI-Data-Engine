/******************************************************************************/
/*                                                                            */
/*   VALEO TCE Prague                                                         */
/*   Podebradska 88/55                                                        */
/*   19800 Prague - Hloubetin                                                 */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file ebpl_state_machine.c
 * \ingroup ebpl
 * \brief state machine of ebpl
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"
#include "tmp_pdf.h"

/****************************************************************************
** Include 3rd party header files
*****************************************************************************/
#include "mtlifloat.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/

#include "ebpl_cfg.h"
#include "ebpl_state_machine.h"

/**
 * \addtogroup ebpl
 * \{
 */
/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
/** \brief the state during previous cycle */
static enum EBPL_state_E g_previous_state;
/** \brief the state during current cycle */
static enum EBPL_state_E g_current_state;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
/** \brief the state during previous cycle */
static enum EBPL_state_E g_previous_state_cv;
/** \brief the state during current cycle */
static enum EBPL_state_E g_current_state_cv;
#endif
/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
/*handle the transition for warning states*/
static void UpdateState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command,
                        enum EBPL_state_E* p_previous_state, enum EBPL_state_E* p_current_state);
/*handle warning initial state*/
static void HandleInitialState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle warning primary state*/
static void HandlePrimaryWarningState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle warning secondary state*/
static void HandleSecondaryWarningState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle warning out of bounds state*/
static void HandleOutOfBoundsState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle prefill brake state*/
static void HandlePrefillState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle partial brake state*/
static void HandlePartialBrakeState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle full brake state*/
static void HandleFullBrakeState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state);
/*handle abort brake state*/
//static void HandleAbortState(const struct CASP_host_state_base_S *host_data, const struct EBPL_command_S *command);
/*check if host vehicle is in operation range*/
static bool_T IsHostInOperationRange(const struct EBPL_host_data_S *host_data);
/*update the command according to the state*/
static void UpdateCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state);
/*update the warning command according to warning state*/
static void UpdateWarningCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state);
/*update the braking command according to the braking state*/
static void UpdateBrakeCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
/**
 * \details Update state of state machine
 *
 * \param[in]  host_data  Pointer to host data
 * \param[in] command Pointer to EBPL command
 */
static void UpdateState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_previous_state, enum EBPL_state_E* p_current_state)
{
    switch(*p_previous_state)
    {
        case STATE_INITIAL:
        {
            HandleInitialState(host_data, command, p_current_state);
            break;
        }
        case STATE_OUT_OF_BOUNDS:
        {
            HandleOutOfBoundsState(host_data, command, p_current_state);
            break;
        }      
        case STATE_PRIMARY_WARNING:
        {
            HandlePrimaryWarningState(host_data, command, p_current_state);
            break;
        }
        case STATE_SECONDARY_WARNING:
        {
            HandleSecondaryWarningState(host_data, command, p_current_state);;
            break;
        }
        case STATE_PREFILL:
        {
            HandlePrefillState(command, p_current_state);
            break;
        }
        case STATE_PARTIAL_BRAKE:
        {
            HandlePartialBrakeState(command, p_current_state);
            break;
        }
        case STATE_FULL_BRAKE:
        {
            HandleFullBrakeState(command, p_current_state);
            break;
        }
        default:
        {
            break;
        }
    }
    *p_previous_state = *p_current_state;
}

/**
 * \details Handle initial state of state machine
 *
 * \param[in]  host_data  Pointer to host data
 * \param[in] command Pointer to EBPL command
 */
static void HandleInitialState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    if(IsHostInOperationRange(host_data) == FALSE)
    {
        /*go to out of bound state*/
        *p_current_state = STATE_OUT_OF_BOUNDS;
    }
    else if(command->warning_command == EBPL_PRIMARY_WARN_CMD)
    {
        /*transition to primary warning*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else if((command->warning_command == EBPL_SECONDARY_WARN_CMD) ||
            (command->braking_command != EBPL_NO_BRAKE_CMD))
    {
        /*transition to primary warning*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else //host in operation range and no warnings required
    {
        /*stay in initial state*/
        *p_current_state = STATE_INITIAL;
    }
}

/**
 * \details Handle primaray warning state of state machine
 *
 * \param[in]  host_data  Pointer to host data
 * \param[in] command Pointer to EBPL command
 */
static void HandlePrimaryWarningState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    if(IsHostInOperationRange(host_data) == FALSE)
    {
        /*go to out of bound state*/
        *p_current_state = STATE_OUT_OF_BOUNDS;
    }
    else if(command->warning_command == EBPL_PRIMARY_WARN_CMD)
    {
        /*stay in primary warning state*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else if((command->warning_command == EBPL_SECONDARY_WARN_CMD) ||
            (command->braking_command != EBPL_NO_BRAKE_CMD))
    {
        /*transition to secondary warning*/
        *p_current_state = STATE_SECONDARY_WARNING;
    }
    else //host in operation range and no warnings required
    {
        /*transition to initial state*/
        *p_current_state = STATE_INITIAL;
    }
}

/**
 * \details Handle secondary warning state of state machine
 *
 * \param[in]  host_data  Pointer to host data
 * \param[in] command Pointer to EBPL command
 */
static void HandleSecondaryWarningState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    if(IsHostInOperationRange(host_data) == FALSE)
    {
        /*go to out of bound state*/
        *p_current_state = STATE_OUT_OF_BOUNDS;
    }
    else if(command->warning_command == EBPL_PRIMARY_WARN_CMD)
    {
        /*transition to primary warning state*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else if(command->braking_command != EBPL_NO_BRAKE_CMD)
    {
        /*transition to prefill*/
        *p_current_state = STATE_PREFILL;
    }
    else if(command->warning_command == EBPL_SECONDARY_WARN_CMD)
    {
        /*stay as secondary warning*/
        *p_current_state = STATE_SECONDARY_WARNING;
    }
    else //host in operation range and no warnings required
    {
        /*transition to initial state*/
        *p_current_state = STATE_INITIAL;
    }
}

/**
 * \details Handle out of bounds state (host vehicle not in operational state) of state machine
 *
 * \param[in]  host_data  Pointer to host data
 * \param[in] command Pointer to EBPL command
 */
static void HandleOutOfBoundsState(const struct EBPL_host_data_S *host_data, const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    if(IsHostInOperationRange(host_data) == FALSE)
    {
        /*stay in out of bound state*/
        *p_current_state = STATE_OUT_OF_BOUNDS;
    }
    else if((command->warning_command != EBPL_NO_WARN_CMD) ||
            (command->braking_command != EBPL_NO_BRAKE_CMD))
    {
        /*transition to primary warning state*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else
    {
        /*transition to initial state*/
        *p_current_state = STATE_INITIAL;
    }
}

/**
 * \details Handle prefill braking state of state machine
 *
 * \param[in] command Pointer to EBPL command
 */
static void HandlePrefillState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    if(command->braking_command == EBPL_FULL_BRAKE_CMD)
    {
        /* transition to warn brakes */
        *p_current_state = STATE_PARTIAL_BRAKE;
    }
    else if(command->braking_command == EBPL_PARTIAL_BRAKE_CMD)
    {
        /*transition to warn brakes*/
        *p_current_state = STATE_PARTIAL_BRAKE;
    }
    else if(command->braking_command == EBPL_PREFILL_CMD)
    {
        /*stay in prefill state*/
        *p_current_state = STATE_PREFILL;
    }
    else if(command->warning_command == EBPL_SECONDARY_WARN_CMD)
    {
        /*transition to secondary warning*/
        *p_current_state = STATE_SECONDARY_WARNING;
    }
    else if(command->warning_command == EBPL_PRIMARY_WARN_CMD)
    {
        /*transition to primary warning*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else
    {
        /*transition to initial state*/
        *p_current_state = STATE_INITIAL;
    }
}

/**
 * \details Handle partial braking state of state machine
 *
 * \param[in] command Pointer to EBPL command
 */
static void HandlePartialBrakeState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    /* Partial brake can only be left for a lesser brake state if not braking anymore would avoid a collision with the target.
     * Going to full brake is always allowed.*/
    if(command->braking_command == EBPL_FULL_BRAKE_CMD)
    {
        /*transition to full brakes*/
        *p_current_state = STATE_FULL_BRAKE;
    }
    else if(command->braking_command == EBPL_PARTIAL_BRAKE_CMD)
    {
        /*stay in partial brakes*/
        *p_current_state = STATE_PARTIAL_BRAKE;
    }
    else if((command->braking_command == EBPL_PREFILL_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to prefill brakes*/
        *p_current_state = STATE_PREFILL;
    }
    else if((command->warning_command == EBPL_SECONDARY_WARN_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to secondary warning*/
        *p_current_state = STATE_SECONDARY_WARNING;
    }
    else if((command->warning_command == EBPL_PRIMARY_WARN_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to primary warning*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else if (command->target_has_collision_if_no_brake == FALSE)
    {
        /*transition to initial brake state*/
        *p_current_state = STATE_INITIAL;
    }
    else
    {
        /* nothing to do */
    }
}

/**
 * \details Handle full braking state of state machine
 *
 * \param[in] command Pointer to EBPL command
 */
static void HandleFullBrakeState(const struct EBPL_command_S *command, enum EBPL_state_E* p_current_state)
{
    /* Full brake can only be left if not braking anymore would avoid a collision with the target. */
    if(command->braking_command == EBPL_FULL_BRAKE_CMD)
    {
        /*stay in full brakes*/
        *p_current_state = STATE_FULL_BRAKE;
    }
    else if((command->braking_command == EBPL_PARTIAL_BRAKE_CMD)
          && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to partial brakes*/
        *p_current_state = STATE_PARTIAL_BRAKE;
    }
    else if((command->braking_command == EBPL_PREFILL_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to prefill brakes*/
        *p_current_state = STATE_PREFILL;
    }
    else if((command->warning_command == EBPL_SECONDARY_WARN_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to secondary warning*/
        *p_current_state = STATE_SECONDARY_WARNING;
    }
    else if((command->warning_command == EBPL_PRIMARY_WARN_CMD)
             && (command->target_has_collision_if_no_brake == FALSE))
    {
        /*transition to primary warning*/
        *p_current_state = STATE_PRIMARY_WARNING;
    }
    else if (command->target_has_collision_if_no_brake == FALSE)
    {
        /*transition to initial brake state*/
        *p_current_state = STATE_INITIAL;
    }
    else
    {
        /* nothing to do */
    }
}

/**
 * \details Checks if host is in operational state
 *
 * \param[in]  host_data  Pointer to host data
 * \return Bool if host is in range
 */
static bool_T IsHostInOperationRange(const struct EBPL_host_data_S *host_data)
{
    bool_T in_range = FALSE;
    struct EBPL_cfg_S g_config;
    EBPL_GetConfig(&g_config);

    if(((host_data->veh_driving_dir == CAPP_DD_FORWARD) || (host_data->veh_driving_dir == CAPP_DD_BACKWARD)) &&
       (MTLI_AbsF32(host_data->velocity_long_m_s) >= ((f32) g_config.min_abs_host_vel_cmps/100.0f)) &&
       (MTLI_AbsF32(host_data->velocity_long_m_s) <= ((f32) g_config.max_abs_host_vel_cmps/100.0f)) &&
       (host_data->acceleration_long_m_s2 > EBPL_INTERNAL_AEB_FCW_HOST_ACCEL_THRS_MPS2))
    {
        in_range = TRUE;
    }
    else
    {
        /* keep false */
    }
    return in_range;
}
/**
 * \details Updates warning and braking commands
 *
 * \param[out]  command_out  Output command
 */
static void UpdateCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state)
{
    /*update warning command*/
    UpdateWarningCommand(command_out, p_current_state);
    /*update braking command*/
    UpdateBrakeCommand(command_out, p_current_state);
}

/**
 * \details Updates warning command
 *
 * \param[out]  command_out  Output command
 */
static void UpdateWarningCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state)
{
    switch(*p_current_state)
    {
        case STATE_INITIAL:
        {
            command_out->warning_command = EBPL_NO_WARN_CMD;
        }
        break;

        case STATE_OUT_OF_BOUNDS:
        {
            command_out->warning_command = EBPL_NO_WARN_CMD;
        }
        break;

        case STATE_ABORTING:
        {
            command_out->warning_command = EBPL_NO_WARN_CMD;
        }
        break;

        case STATE_PRIMARY_WARNING:
        {
            command_out->warning_command = EBPL_PRIMARY_WARN_CMD;
        }
        break;

        default:
        {
            command_out->warning_command = EBPL_SECONDARY_WARN_CMD;
        }
        break;
    }
}

/**
 * \details Updates brake command
 *
 * \param[out]  command_out  Output command
 */
static void UpdateBrakeCommand(struct EBPL_command_S *command_out, enum EBPL_state_E* p_current_state)
{
    switch(*p_current_state)
    {
        case STATE_INITIAL:
        {
            command_out->braking_command = EBPL_NO_BRAKE_CMD;
        }
        break;

        case STATE_OUT_OF_BOUNDS:
        {
            command_out->braking_command = EBPL_NO_BRAKE_CMD;
        }
        break;

        case STATE_ABORTING:
        {
            command_out->braking_command = EBPL_NO_BRAKE_CMD;
        }
        break;

        case STATE_PREFILL:
        {
            command_out->braking_command = EBPL_PREFILL_CMD;
        }
        break;

        case STATE_PARTIAL_BRAKE:
        {
            command_out->braking_command = EBPL_PARTIAL_BRAKE_CMD;
        }
        break;

        case STATE_FULL_BRAKE:
        {
            command_out->braking_command = EBPL_FULL_BRAKE_CMD;
        }
        break;

        default:
        {
            command_out->braking_command = EBPL_NO_BRAKE_CMD;
        }
        break;
    }
}

/******************************************************************************/
/*                     Definition of interface functions                      */
/******************************************************************************/
/**
 * \details Updates state machine
 *
 * \requirements
 * \req{SwDD_CAFS, 178}
 *
 * \param[in]  host_data_in  Host data
 * \param[out]  output_command  Output command
 * \param[in]  external_tracker_mode  Flag indicating whether the function is called to process external tracker data
 */
void EBPL_UpdateStateMachine(const struct EBPL_host_data_S *host_data_in,
                             struct EBPL_command_S *output_command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                             , const bool_T external_tracker_mode
#endif
                             )
{
    enum EBPL_state_E* p_previous_state;
    enum EBPL_state_E* p_current_state;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if(TRUE == external_tracker_mode)
    {
        p_previous_state = &g_previous_state_cv;
        p_current_state = &g_current_state_cv;
    }
    else
#endif
    {
        p_previous_state = &g_previous_state;
        p_current_state = &g_current_state;
    }

    UpdateState(host_data_in, output_command, p_previous_state, p_current_state);
    UpdateCommand(output_command, p_current_state);
}

/**
 * \details Initialize state machine
 *
 * \requirements
 * \req{SwDD_CAFS, 178}
 */
void EBPL_InitStateMachine(void)
{
    g_previous_state = STATE_INITIAL;
    g_current_state = STATE_INITIAL;
}
/**
 * \}
 */
