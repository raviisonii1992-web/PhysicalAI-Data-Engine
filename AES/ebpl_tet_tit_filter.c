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

/** \file ebpl_tet_tit_filter.c
 * \ingroup ebpl
 * \brief TET TIT filter
 *
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dstdint.h"
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "ebpl_cfg.h"
#include "ebpl_tet_tit_filter.h"

#include "mtli.h"
#include "mtlisiconv.h"
/**
 * \addtogroup ebpl
 * \{
 */
/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
#if PERSISTENCE_BRAKING_COMMAND_FILTER
struct tet_tit_hash_table_S
{
  u32 brake_tit_values[NUM_OF_BRAKES];
  u32 warn_tit_values[NUM_OF_WARNS];
  u16 brake_tet_values[NUM_OF_BRAKES];
  u16 warn_tet_values[NUM_OF_WARNS];
  enum EBPL_brake_command_type_E brake_keys[NUM_OF_BRAKES];
  enum EBPL_warn_command_type_E warn_keys[NUM_OF_WARNS];
};
#endif

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
#if PERSISTENCE_BRAKING_COMMAND_FILTER
/** \brief a hash table that includes the values for tet and tit per braking and warning type */
static struct tet_tit_hash_table_S g_tet_tit_hash_table;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
static struct tet_tit_hash_table_S g_tet_tit_hash_table_cv;
#endif
#endif

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if PERSISTENCE_BRAKING_COMMAND_FILTER
static void UpdateWarnTetTitTable(const struct EBPL_target_S *target_in, struct tet_tit_hash_table_S* const p_tet_tit_hash_table, u16 dt_ms);
static void UpdateBrakeTetTitTable(const struct EBPL_target_S *target_in, struct tet_tit_hash_table_S* const p_tet_tit_hash_table, u16 dt_ms);
static void ApplyWarnTetTitFilter(struct tet_tit_hash_table_S* const p_tet_tit_hash_table, struct EBPL_command_S *command);
static void ApplyBrakeTetTitFilter(struct tet_tit_hash_table_S* const p_tet_tit_hash_table, struct EBPL_command_S *command, enum EBPL_brake_command_type_E previous_brake_command);
/* increments the tet value with the icrement if the value is below the upper bound */
static void IncrementTetValue(u16 *p_value, u16 increment, u16 upper_bound);
#endif

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
#if PERSISTENCE_BRAKING_COMMAND_FILTER
static void UpdateWarnTetTitTable(const struct EBPL_target_S *target_in, struct tet_tit_hash_table_S* const p_tet_tit_hash_table, u16 dt_ms)
{
    u16 primary_warn_time_threshold_ms = target_in->primary_warn_ttc_thrs_ms;
    u16 secondary_warn_time_threshold_ms = target_in->secondary_warn_ttc_thrs_ms;
    u16 target_ttc_ms = MTLI_ConvFloorF32ToU16(target_in->time_to_collision_s * MTLI_SEC_TO_MSEC_F32);
    /* if ttc is in no warning command region */
    if(target_ttc_ms > primary_warn_time_threshold_ms)
    {
        /*reset tet values*/
        p_tet_tit_hash_table->warn_tet_values[EBPL_PRIMARY_WARN_CMD] = 0u;
        p_tet_tit_hash_table->warn_tet_values[EBPL_SECONDARY_WARN_CMD] = 0u;
        /*reset tit values*/
        p_tet_tit_hash_table->warn_tit_values[EBPL_PRIMARY_WARN_CMD] = 0u;
        p_tet_tit_hash_table->warn_tit_values[EBPL_SECONDARY_WARN_CMD] = 0u;
    }
    /* if ttc is in primary warning region */
    else if((target_ttc_ms < primary_warn_time_threshold_ms) && (target_ttc_ms >= secondary_warn_time_threshold_ms))
    {
        /* increment tet value of primary warning and reset secondary warning tet */
        IncrementTetValue(&p_tet_tit_hash_table->warn_tet_values[EBPL_PRIMARY_WARN_CMD], dt_ms, U16_MAX);
        p_tet_tit_hash_table->warn_tet_values[EBPL_SECONDARY_WARN_CMD] = 0u;

        /* set tit value of primary warning of the difference between the target threshold and pw threshold */
        p_tet_tit_hash_table->warn_tit_values[EBPL_PRIMARY_WARN_CMD] = MTLI_AbsDiffSi32((si32) primary_warn_time_threshold_ms, (si32) target_ttc_ms);
        /* reset tit of secondary warning */
        p_tet_tit_hash_table->warn_tit_values[EBPL_SECONDARY_WARN_CMD] = 0u;
    }
    /* if ttc is in secondary warning region */
    else if(target_ttc_ms < secondary_warn_time_threshold_ms)
    {
        /* increment tet of primary and secondary warning */
        IncrementTetValue(&p_tet_tit_hash_table->warn_tet_values[EBPL_PRIMARY_WARN_CMD], dt_ms, (u16)U16_MAX);
        IncrementTetValue(&p_tet_tit_hash_table->warn_tet_values[EBPL_SECONDARY_WARN_CMD], dt_ms, U16_MAX);

        /* set tit value of primary warning of the difference between the target threshold and pw threshold */
        p_tet_tit_hash_table->warn_tit_values[EBPL_PRIMARY_WARN_CMD] = MTLI_AbsDiffSi32((si32) primary_warn_time_threshold_ms, (si32) target_ttc_ms);
        /* set tit value of secondary warning of the difference between the target threshold and sw threshold */
        p_tet_tit_hash_table->warn_tit_values[EBPL_SECONDARY_WARN_CMD] = MTLI_AbsDiffSi32((si32) secondary_warn_time_threshold_ms, (si32) target_ttc_ms);
    }
    else
    {
        /* report error */
    }
}

static void UpdateBrakeTetTitTable(const struct EBPL_target_S *target_in, struct tet_tit_hash_table_S* const p_tet_tit_hash_table, u16 dt_ms)
{
    u16 prefill_time_threshold_ms = target_in->prefill_ttc_thrs_ms;
    u16 partial_brake_time_threshold_ms = target_in->part_brake_ttc_thrs_ms;
    u16 full_brake_time_threshold_ms = target_in->full_brake_ttc_thrs_ms;
    u16 target_ttc_ms = MTLI_ConvFloorF32ToU16(target_in->time_to_collision_s * MTLI_SEC_TO_MSEC_F32);

    /* if ttc is in full brake region */
    if(target_ttc_ms <= full_brake_time_threshold_ms)
    {
        /* increment all tet */
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD], dt_ms, U16_MAX);
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD], dt_ms, U16_MAX);
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_FULL_BRAKE_CMD], dt_ms, U16_MAX);

        /* set all tit to the differnece between the command ttc and target ttc */
        p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] = MTLI_AbsDiffSi32((si32) prefill_time_threshold_ms, (si32) target_ttc_ms);
        p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] = MTLI_AbsDiffSi32((si32) partial_brake_time_threshold_ms, (si32) target_ttc_ms);
        p_tet_tit_hash_table->brake_tit_values[EBPL_FULL_BRAKE_CMD] = MTLI_AbsDiffSi32((si32) full_brake_time_threshold_ms, (si32) target_ttc_ms);
    }
    /* if ttc is in the partial brake region */
    else if(target_ttc_ms <= partial_brake_time_threshold_ms)
    {
        /* incrment tet for prefill, warn and partial brake and reset full brake */
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD], dt_ms, U16_MAX);
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD], dt_ms, U16_MAX);
        p_tet_tit_hash_table->brake_tet_values[EBPL_FULL_BRAKE_CMD] = 0u;

        /* set tit for prefill and partial brake to the differnece between their thresholds and target ttc and reset full brake tit */
        p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] = MTLI_AbsDiffSi32((si32) prefill_time_threshold_ms, (si32) target_ttc_ms);
        p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] = MTLI_AbsDiffSi32((si32) partial_brake_time_threshold_ms, (si32) target_ttc_ms);
        p_tet_tit_hash_table->brake_tit_values[EBPL_FULL_BRAKE_CMD] = 0u;
    }
    /* if ttc is in prefill region */
    else if(target_ttc_ms <= prefill_time_threshold_ms)
    {
        /* increment prefill tet and reset all other */
        IncrementTetValue(&p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD], dt_ms, U16_MAX);
        p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD] = 0u;
        p_tet_tit_hash_table->brake_tet_values[EBPL_FULL_BRAKE_CMD] = 0u;

        /*set tit for prefill by difference between prefill threshold and target threshold and reset every other tit */
        p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] = MTLI_AbsDiffSi32((si32) prefill_time_threshold_ms, (si32) target_ttc_ms);
        p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] = 0u;
        p_tet_tit_hash_table->brake_tit_values[EBPL_FULL_BRAKE_CMD] = 0u;
    }
    /* if ttc is in no brake command region */
    else if(target_ttc_ms > prefill_time_threshold_ms)
    {
        /*reset tet for all braking actions*/
        p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD] = 0u;
        p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD] = 0u;
        p_tet_tit_hash_table->brake_tet_values[EBPL_FULL_BRAKE_CMD] = 0u;

        /* reset tit for all braking actions */
        p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] = 0u;
        p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] = 0u;
        p_tet_tit_hash_table->brake_tit_values[EBPL_FULL_BRAKE_CMD] = 0u;
    }
    else
    {
        /* report error */
    }
}

static void ApplyWarnTetTitFilter(struct tet_tit_hash_table_S* const p_tet_tit_hash_table,struct EBPL_command_S *command)
{
    /* check the input warning command */
    switch(command->warning_command)
    {
        case EBPL_PRIMARY_WARN_CMD:
        {
            /* check for primary warning tet and tit */
            if((p_tet_tit_hash_table->warn_tet_values[EBPL_PRIMARY_WARN_CMD] < TET_PRIMARY_WARNING_MS) ||
                    (p_tet_tit_hash_table->warn_tit_values[EBPL_PRIMARY_WARN_CMD] < TIT_PRIMARY_WARNING_MS))
            {
                /* set warning command to no warning */
                command->warning_command = EBPL_NO_WARN_CMD;
            }
            else
            {
                /* leave it as primary warning */
            }
        }
        break;

        case EBPL_SECONDARY_WARN_CMD:
        {
            /* check for secondary warning tet and tit */
            if((p_tet_tit_hash_table->warn_tet_values[EBPL_SECONDARY_WARN_CMD] < TET_SECONDARY_WARNING_MS) ||
                    (p_tet_tit_hash_table->warn_tit_values[EBPL_SECONDARY_WARN_CMD] < TIT_SECONDARY_WARNING_MS))
            {
                /* check for primary warning */
                if((p_tet_tit_hash_table->warn_tet_values[EBPL_PRIMARY_WARN_CMD] >= TET_PRIMARY_WARNING_MS) &&
                        (p_tet_tit_hash_table->warn_tit_values[EBPL_PRIMARY_WARN_CMD] >= TIT_PRIMARY_WARNING_MS))
                {
                    /* set to primary warning */
                    command->warning_command = EBPL_PRIMARY_WARN_CMD;
                }
                else /* no command satisfies tet and tit */
                {
                    /* set command to no warning */
                    command->warning_command = EBPL_NO_WARN_CMD;
                }
            }
            else
            {
                /*leave it as secondary warning*/
            }
        }
        break;

        case EBPL_NO_WARN_CMD:
        {
            /*leave command as no warning*/
        }
        break;

        default:
        {
        }
        break;
    }
}

static void ApplyBrakeTetTitFilter(struct tet_tit_hash_table_S* const p_tet_tit_hash_table, struct EBPL_command_S *command, enum EBPL_brake_command_type_E previous_brake_command)
{
    /* If we were already braking in the last cycle, we keep braking, even if TTC is only below TTC_threshold, not below (TTC_threshold - TIT_ref)
     * https://docs.google.com/presentation/d/1nGWLFwbFfCauXPDz_AF07LTbeDd3AFjDMKHxejqhIfU/edit#slide=id.ga76ef8b580_0_0 */
    if ((previous_brake_command == command->braking_command) && (p_tet_tit_hash_table->brake_tit_values[previous_brake_command] < TIT_BRAKE_MIN_MS))
    {
        p_tet_tit_hash_table->brake_tit_values[previous_brake_command] = TIT_BRAKE_MIN_MS;
    }
    /*check the input brake command*/
    switch(command->braking_command)
    {
        case EBPL_PREFILL_CMD:
        {
            /* check tet and tit for prefill */
            if((p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD] < TET_PREFILL_MS) ||
                    (p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] < TIT_PREFILL_MS))
            {
                /* set brake cmd to no cmd */
                command->braking_command = EBPL_NO_BRAKE_CMD;
            }
            else
            {
                /* allow prefill command */
            }
        }
        break;

        case EBPL_PARTIAL_BRAKE_CMD:
        {
            /* check for partial brake tet and tit */
            if((p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD] < TET_PARTIAL_BRAKE_MS) ||
                    (p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] < TIT_PARTIAL_BRAKE_MS))
            {
                /* check tet and tit for prefill */
                if((p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD] < TET_PREFILL_MS) ||
                        (p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] < TIT_PREFILL_MS))
                {
                    /* set brake cmd to no cmd */
                    command->braking_command = EBPL_NO_BRAKE_CMD;
                }
                else
                {
                    /* set command to prefill */
                    command->braking_command = EBPL_PREFILL_CMD;
                }
            }
            else
            {
                /* allow partial brakes */
            }
        }
        break;

        case EBPL_FULL_BRAKE_CMD:
        {
            /* check for full brake tet and tit */
            if((p_tet_tit_hash_table->brake_tet_values[EBPL_FULL_BRAKE_CMD] < TET_FULL_BRAKE_MS) ||
                    (p_tet_tit_hash_table->brake_tit_values[EBPL_FULL_BRAKE_CMD] < TIT_FULL_BRAKE_MS))
            {
                /* check for partial brake tet and tit */
                if((p_tet_tit_hash_table->brake_tet_values[EBPL_PARTIAL_BRAKE_CMD] < TET_PARTIAL_BRAKE_MS) ||
                        (p_tet_tit_hash_table->brake_tit_values[EBPL_PARTIAL_BRAKE_CMD] < TIT_PARTIAL_BRAKE_MS))
                {
                    /* check tet and tit for prefill */
                    if((p_tet_tit_hash_table->brake_tet_values[EBPL_PREFILL_CMD] < TET_PREFILL_MS) ||
                            (p_tet_tit_hash_table->brake_tit_values[EBPL_PREFILL_CMD] < TIT_PREFILL_MS))
                    {
                        /* set brake cmd to no cmd */
                        command->braking_command = EBPL_NO_BRAKE_CMD;
                    }
                    else
                    {
                        /* set command to prefill */
                        command->braking_command = EBPL_PREFILL_CMD;
                    }
                }
                else
                {
                    /* set partial brakes */
                    command->braking_command = EBPL_PARTIAL_BRAKE_CMD;
                }
            }
            else
            {
                /* allow full brakes */
            }
        }
        break;

        case EBPL_NO_BRAKE_CMD:
        {
            /* allow no cmd */
        }
        break;

        default:
        {
        }
        break;
    }
}

static void IncrementTetValue(u16 *p_value, u16 increment, u16 upper_bound)
{
    if(*p_value <= (u16) (upper_bound - increment))
    {
        *p_value += increment;
    }
    else
    {
        /* do nothing */
    }
}
#endif /* PERSISTENCE_BRAKING_COMMAND_FILTER */

/******************************************************************************/
/*                     Definition of interface functions                      */
/******************************************************************************/
/**
 * \details Time Exposed TTC (TET): The TET measures the amount of time for which the TTC is below a given target value.
 * Time Integrated TTC (TIT): It aggregates the difference between the TTC and a target value in the time interval.
 * EBPL uses TET and TIT as additional metrics besides TTC to check which braking and warning command is needed.
 * Calls functions to update the TET TIT table for warning and braking.
 * Calls functions to apply TET, TIT filters for braking and warning.
 *
 * \requirements
 * \req{SwDD_CAFS, 176}
 *
 * \param[out] output_command Pointer to the output command
 * \param[in]  target_in  Pointer to target
 * \param[in]  host_data_in  Pointer to the host data
 * \param[in]  external_tracker_mode  Flag indicating whether the function is called to process external tracker data
 */
void EBPL_ApplyTetTitFilter(struct EBPL_command_S *output_command,
                            const struct EBPL_target_S *target_in,
                            const struct EBPL_host_data_S *host_data_in
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                            , const bool_T external_tracker_mode
#endif
                            )
{
#if PERSISTENCE_BRAKING_COMMAND_FILTER
    struct tet_tit_hash_table_S *p_tet_tit_hash_table = &g_tet_tit_hash_table;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if(TRUE == external_tracker_mode)
    {
        p_tet_tit_hash_table = &g_tet_tit_hash_table_cv;
    }
#endif

    static enum EBPL_brake_command_type_E previous_brake_command = EBPL_NO_BRAKE_CMD;
    static u32 previous_time_stamp_us = 0u;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    static enum EBPL_brake_command_type_E previous_brake_command_cv = EBPL_NO_BRAKE_CMD;
    static u32 previous_time_stamp_cv_us = 0u;
#endif

    u32 current_time_stamp_us = host_data_in->timestamp_us;
    u16 dt_ms = 0;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    dt_ms = (TRUE == external_tracker_mode) ?
                (u16) MTLI_AbsDiffSi64Inl((si64)current_time_stamp_us, (si64) previous_time_stamp_cv_us)/1000u :
                (u16) MTLI_AbsDiffSi64Inl((si64)current_time_stamp_us, (si64) previous_time_stamp_us)/1000u ;
#else
    dt_ms = (u16) MTLI_AbsDiffSi64Inl((si64)current_time_stamp_us, (si64) previous_time_stamp_us)/1000u;
#endif

    UpdateWarnTetTitTable(target_in, p_tet_tit_hash_table, dt_ms);
    UpdateBrakeTetTitTable(target_in, p_tet_tit_hash_table, dt_ms);

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if (TRUE == external_tracker_mode)
    {
         previous_time_stamp_cv_us = current_time_stamp_us;
    }
    else
    {
        previous_time_stamp_us = current_time_stamp_us;
    }
#else
    previous_time_stamp_us = current_time_stamp_us;
#endif

    ApplyWarnTetTitFilter(p_tet_tit_hash_table, output_command);

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    if(TRUE == external_tracker_mode)
    {
        ApplyBrakeTetTitFilter(p_tet_tit_hash_table, output_command, previous_brake_command_cv);
        previous_brake_command_cv = output_command->braking_command;
    }
    else
    {
        ApplyBrakeTetTitFilter(p_tet_tit_hash_table, output_command, previous_brake_command);
        previous_brake_command = output_command->braking_command;
    }
#else
    ApplyBrakeTetTitFilter(p_tet_tit_hash_table, output_command, previous_brake_command);
    previous_brake_command = output_command->braking_command;
#endif

#endif
}
/**
 * \details Initialize TET TIT table.
 *
 * \requirements
 * \req{SwDD_CAFS, 176}
 */
void EBPL_InitTetTit(void)
{
#if PERSISTENCE_BRAKING_COMMAND_FILTER
    g_tet_tit_hash_table.brake_keys[EBPL_PREFILL_CMD] = EBPL_PREFILL_CMD;
    g_tet_tit_hash_table.brake_keys[EBPL_PARTIAL_BRAKE_CMD] = EBPL_PARTIAL_BRAKE_CMD;
    g_tet_tit_hash_table.brake_keys[EBPL_FULL_BRAKE_CMD] = EBPL_FULL_BRAKE_CMD;

    g_tet_tit_hash_table.warn_keys[EBPL_PRIMARY_WARN_CMD] = EBPL_PRIMARY_WARN_CMD;
    g_tet_tit_hash_table.warn_keys[EBPL_SECONDARY_WARN_CMD] = EBPL_SECONDARY_WARN_CMD;

    memset(g_tet_tit_hash_table.brake_tet_values, 0 , sizeof(g_tet_tit_hash_table.brake_tet_values));
    memset(g_tet_tit_hash_table.brake_tit_values, 0 , sizeof(g_tet_tit_hash_table.brake_tit_values));

    memset(g_tet_tit_hash_table.warn_tet_values, 0 , sizeof(g_tet_tit_hash_table.warn_tet_values));
    memset(g_tet_tit_hash_table.warn_tit_values, 0 , sizeof(g_tet_tit_hash_table.warn_tit_values));

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    g_tet_tit_hash_table_cv.brake_keys[EBPL_PREFILL_CMD] = EBPL_PREFILL_CMD;
    g_tet_tit_hash_table_cv.brake_keys[EBPL_PARTIAL_BRAKE_CMD] = EBPL_PARTIAL_BRAKE_CMD;
    g_tet_tit_hash_table_cv.brake_keys[EBPL_FULL_BRAKE_CMD] = EBPL_FULL_BRAKE_CMD;

    g_tet_tit_hash_table_cv.warn_keys[EBPL_PRIMARY_WARN_CMD] = EBPL_PRIMARY_WARN_CMD;
    g_tet_tit_hash_table_cv.warn_keys[EBPL_SECONDARY_WARN_CMD] = EBPL_SECONDARY_WARN_CMD;

    memset(g_tet_tit_hash_table_cv.brake_tet_values, 0 , sizeof(g_tet_tit_hash_table_cv.brake_tet_values));
    memset(g_tet_tit_hash_table_cv.brake_tit_values, 0 , sizeof(g_tet_tit_hash_table_cv.brake_tit_values));

    memset(g_tet_tit_hash_table_cv.warn_tet_values, 0 , sizeof(g_tet_tit_hash_table_cv.warn_tet_values));
    memset(g_tet_tit_hash_table_cv.warn_tit_values, 0 , sizeof(g_tet_tit_hash_table_cv.warn_tit_values));
#endif

#endif
}
/**
 * \}
 */
