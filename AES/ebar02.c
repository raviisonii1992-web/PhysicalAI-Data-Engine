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
 * \file ebar02.c
 * \ingroup EBAR02
 * \brief Emergency Braking Arbitration "EBAR02"
 *
 * Owner: Ahmed OSSAMA-ELSAYED
 *        Abdelrahman YOUSSEF
 *
 */

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdint.h"
#include "dstring.h"
#include "dstdbool.h"
#include "dfloat.h"

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "ebar02.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "mtli.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"

/**
 * \addtogroup EBAR02
 * \{
 */
/******************************************************************************/
/*             Definition of local symbolic constants and Macros             */
/******************************************************************************/
/** 
 * FAEB time to reset speed reduction value (Normal Camera State) 
 */
#define FAEB_SPEED_RED_RESET_TIME_US            (2000000U)
/** 
 * FAEB time to reset speed reduction value (Degraded Camera State) 
 */
#define FAEB_SPEED_RED_DEGRAD_RESET_TIME_US     (1100000U)

/******************************************************************************/
/*             Definition of default, min and max configurations             */
/******************************************************************************/

/** 
 * Default values defined for structure EBAR02_cfg_S 
 */
#define EBAR02_CFG_DEF \
    {                                                                                        \
    695U,                                                /* min_velocity_faeb_cmps               */ \
    2223U,                                               /* max_velocity_faeb_cmps               */ \
    1806U,                                               /* max_speed_red_faeb_normal_cmps       */ \
    666U,                                                /* max_speed_red_faeb_degrad_cmps       */ \
    -500                                                 /* max_brake_force_faeb_cmps2           */ \
    }

/** 
 * Minimun values defined for structure EBAR02_cfg_S 
 */
#define EBAR02_CFG_MIN \
    {                                                                                        \
    0U,                                                  /* min_velocity_faeb_cmps               */ \
    0U,                                                  /* max_velocity_faeb_cmps               */ \
    0U,                                                  /* max_speed_red_faeb_normal_cmps       */ \
    0U,                                                  /* max_speed_red_faeb_degrad_cmps       */ \
    -32768                                               /* max_brake_force_faeb_cmps2           */ \
    } 

 /** 
  * Maximum values defined for structure EBAR02_cfg_S 
  */
#define EBAR02_CFG_MAX \
    {                                                                                        \
    65535U,                                              /* min_velocity_faeb_cmps               */ \
    65535U,                                              /* max_velocity_faeb_cmps               */ \
    65535U,                                              /* max_speed_red_faeb_normal_cmps       */ \
    65535U,                                              /* max_speed_red_faeb_degrad_cmps       */ \
    0                                                    /* max_brake_force_faeb_cmps2           */ \
    }   

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
* \brief EBAR02 physical deceleration request comparison result
*/
enum ebar02_decel_req
{
    /** 
     * VAEB physical deceleration request is exactly equal to F-AEB
     */
    VAEB_EQUAL_FAEB = 0,

    /**
     * VAEB physical deceleration request is stronger (more negative) than F-AEB 
     */
    VAEB_STRONGER_THAN_FAEB = 1,

    /**
     * VAEB physical deceleration request is weaker (closer to 0) than F-AEB
     */
    VAEB_WEAKER_THAN_FAEB = 2
};

/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct data_S
{
    /**
     * worker configuration
     */
    struct EBAR02_cfg_S config;
    /**
     * EBAR02 debug data
     */
    struct EBAR02_dbg_data_S dbg_data;
    /**
     * Initial timestamp to reset speed reduction value.
     * unit: us
     */
    u32 faeb_init_timestamp_reseting_spd_red_us;
   /**
     * Static variable to save worker timestamp.
     * unit: us
     */
    u32 timestamp_us;
    /**
     * Initial absolute vehicle speed at the start of the F-AEB event.
     * unit: cmps
     */
    u16 faeb_init_spd_val_cmps;
    /**
     * Brake force request value for FAEB.
     * unit: cmps2
     */
    si16 faeb_brake_force_cmps2;
    /**
     * Brake hmi warning state for FAEB.
     * unit: None
     */
    enum EBAR02_brake_hmi_warning_E faeb_brake_hmi_warn_state;
    /**
     * Brake request state for FAEB.
     * unit: None
     */
    enum EBAR02_brake_request_state_E faeb_brake_request_state;
    /**
     * status of worker
     */
    enum EBAR02_status_code_E status;
    /**
     * error code of worker
     */
    enum EBAR02_error_code_E error;
    /**
     * counter for output of worker
     */
    u8 update_count;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;    
    /**
     * flag indicating if EBAR02 follows FAEB
     */
    bool_T faeb_is_set;
    /**
     * flag indicating if speed reduction value exceeding its max limit.
     * unit: NONE
     */
    bool_T is_faeb_spd_red_exceeding;      
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct data_S g_ebar02;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static void                GetDefaultConfig(struct EBAR02_cfg_S *p_config);
static bool_T              IsConfigValid(const struct EBAR02_cfg_S *p_config);
static void                InitializeOutput(struct EBAR02_output_S *p_output);
static void                InitializeDebugData(struct EBAR02_dbg_data_S *p_dbg_data);
static void                CalculateOutput(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);
static void                Process(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);
static void                ApplyFaebVehSpeedLimitation(const struct EBAR02_input_S *p_input);
static void                ApplyFaebSpeedReductionLimitation(const struct EBAR02_input_S *p_input);
static void                ApplyFaebLimitations(const struct EBAR02_input_S *p_input);
static void                ApplyFaeb(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);
static enum ebar02_decel_req CompareEbarDecelReq(const struct EBAR02_input_S *p_input);
static void                ApplyVaeb(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);
static void                ApplySensorFailsafeLogic(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);
static void                EmergencyBrakingArbitrationDecision(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultConfig(struct EBAR02_cfg_S *p_config)
{
    struct EBAR02_cfg_S temp_cfg = EBAR02_CFG_DEF;
    *p_config                  = temp_cfg;
}

/**
 * \brief Test if a given configuration is valid.
 *
 * For each parameter a range check is executed.
 *
 * \param[in] p_config: Pointer to component configuration structure.
 * \return TRUE if configuration is valid, FALSE otherwise.
 * 
 */
static bool_T IsConfigValid(const struct EBAR02_cfg_S *p_config)
{
    struct EBAR02_cfg_S min_config = EBAR02_CFG_MIN;
    struct EBAR02_cfg_S max_config = EBAR02_CFG_MAX;
    bool_T cfg_valid             = TRUE;

    /* Range check of the configuration */
    MTLI_RangeCheckSi16(&cfg_valid, p_config->max_brake_force_faeb_cmps2, min_config.max_brake_force_faeb_cmps2, max_config.max_brake_force_faeb_cmps2);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_speed_red_faeb_normal_cmps, min_config.max_speed_red_faeb_normal_cmps, max_config.max_speed_red_faeb_normal_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_speed_red_faeb_degrad_cmps, min_config.max_speed_red_faeb_degrad_cmps, max_config.max_speed_red_faeb_degrad_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_velocity_faeb_cmps, min_config.max_velocity_faeb_cmps, max_config.max_velocity_faeb_cmps);
    MTLI_RangeCheckU16(&cfg_valid, p_config->min_velocity_faeb_cmps, min_config.min_velocity_faeb_cmps, max_config.min_velocity_faeb_cmps);

    return cfg_valid;
}

/**
 * \brief Sets all available output to 0.
 *
 * The values of all outputs is set to 0 if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 */
static void InitializeOutput(struct EBAR02_output_S *p_output)
{
    if (NULL != p_output->arbitration_result)
    {
        (void)memset(p_output->arbitration_result, 0, sizeof(*p_output->arbitration_result));
    }
}

/**
 * \brief Sets all available debug data to 0.
 *
 * The values of all debug data is set to 0 if the specific debug data is not a NULL pointer.
 * \param[inout] p_dbg_data: Output of the worker
 */
static void InitializeDebugData(struct EBAR02_dbg_data_S *p_dbg_data)
{
    (void)memset(p_dbg_data, 0, sizeof(struct EBAR02_dbg_data_S));
}

/**
 * \brief Calculates the output of the worker.
 *
 * If an invalid input is detected, the error code is set to EBAR02_EC_INPUT_INVALID 
 * and the output validity flag is set to FALSE. The worker does not enter the 
 * EBAR02_SC_ERROR state, allowing it to recover in the next cycle.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void CalculateOutput(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    bool_T is_error = FALSE;

    if((FALSE == p_input->vision_aeb_input->valid) 
    || (FALSE == p_input->fusion_aeb_input->valid) 
    || (FALSE == p_input->vehicle_input->valid)
    || (FALSE == p_input->sensor_status->valid))
    {
        g_ebar02.error = EBAR02_EC_INPUT_INVALID;
        is_error = TRUE;
    }

    /* set update count for output */
    p_output->arbitration_result->update_count = g_ebar02.update_count;
    /* retrieve timestamp for the output from input */
    p_output->arbitration_result->timestamp_us = p_input->vehicle_input->timestamp_us;
    
    /* error handling */
    if (FALSE == is_error)
    {
        EmergencyBrakingArbitrationDecision(p_input, p_output);
        p_output->arbitration_result->valid = TRUE;
    }
    else
    {
        /* incase of invalid input
         * Worker will not enter error state 
         * Worker will only set valid flag of output to FALSE
         */
        p_output->arbitration_result->valid = FALSE;
    }

    /* Update internal timestamp after execution so elapsed time can be calculated next cycle */
    g_ebar02.timestamp_us = p_input->vehicle_input->timestamp_us;
}

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code EBAR02_EC_INPUT_NULL is set.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void Process(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    /* check all non feedback inputs */
    if((NULL != p_input->vision_aeb_input) 
    && (NULL != p_input->fusion_aeb_input) 
    && (NULL != p_input->vehicle_input)
    && (NULL != p_input->sensor_status))
    {
        CalculateOutput(p_input, p_output);
    }
    else
    {
        g_ebar02.error = EBAR02_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of EBAR02_Update() */
        XEBAR02_ERRT(NULL != p_input->vision_aeb_input, ERRT_HIGH);
        XEBAR02_ERRT(NULL != p_input->fusion_aeb_input, ERRT_HIGH);
        XEBAR02_ERRT(NULL != p_input->vehicle_input, ERRT_HIGH);
        XEBAR02_ERRT(NULL != p_input->sensor_status, ERRT_HIGH);
    }
}

/**
 * \brief Limit FAEB vehicle speed. 
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{2121_SyERS_EBAR02, 141}
 */
static void ApplyFaebVehSpeedLimitation(const struct EBAR02_input_S *p_input)
{
    if ( ((p_input->vehicle_input->vehicle_speed_cmps < g_ebar02.config.min_velocity_faeb_cmps) 
       || (p_input->vehicle_input->vehicle_speed_cmps > g_ebar02.config.max_velocity_faeb_cmps))
      && (FALSE == g_ebar02.faeb_is_set) )
    {
        /* Speed is out of bounds and the system was not following F-AEB in the previous cycle.
         * Ignore input, force internal values to 0 / OFF. */
        g_ebar02.faeb_brake_force_cmps2    = 0;
        g_ebar02.faeb_brake_hmi_warn_state = EBAR02_BHW_WARNING_OFF;
        g_ebar02.faeb_brake_request_state  = EBAR02_BRS_OFF;
        g_ebar02.dbg_data.is_faeb_dec_valid = FALSE;
    }
    else
    {
        /* Do Nothing */
    }
}

/**
 * \brief Limit FAEB based on speed reduction.
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{2121_SyERS_EBAR02, 140}
 * \req{2121_SyERS_EBAR02, 178}
 * \req{2121_SyERS_EBAR02, 215}
 * \req{2121_SyERS_EBAR02, 216}
 */
static void ApplyFaebSpeedReductionLimitation(const struct EBAR02_input_S *p_input)
{
    /* Local vars*/
    u16 speed_red_value_cmps;
    u16 max_allowed_speed_reduction;
    u32 max_allowed_inhibition_time;

    if ((TRUE == g_ebar02.faeb_is_set)
     || (TRUE == g_ebar02.is_faeb_spd_red_exceeding))
    {
        /* Local vars*/
        f32  abs_decel_req;
        u32  diff_timestamp;
        f32  abs_diff_timestamp;
        u16  delta_speed_red_value_cmps;
        u16  total_speed_red_value_cmps;
        u32  faeb_speeed_red_timer_us;
        bool_T evaluate_limit = FALSE;

        /* Predict future speed drop for the current execution cycle (delta vel = acc * delta timestamp). */
        abs_decel_req              = (f32)MTLI_AbsSi16(g_ebar02.faeb_brake_force_cmps2);
        
        /* Calculate the elapsed time of the current cycle based on the previous cycle's timestamp. */
        diff_timestamp             = p_input->vehicle_input->timestamp_us - g_ebar02.timestamp_us;
        abs_diff_timestamp         = (f32)diff_timestamp;
        
        delta_speed_red_value_cmps = MTLI_ConvFloorF32ToU16(abs_decel_req * abs_diff_timestamp * MTLI_USEC_TO_SEC_F32);

        /* Calculate accumulated speed reduction since the start of the braking event (Past speed drop). */
        speed_red_value_cmps       = ((u16)MTLI_AbsDiffSi32((si32)g_ebar02.faeb_init_spd_val_cmps, (si32)(p_input->vehicle_input->vehicle_speed_cmps)));
        total_speed_red_value_cmps = speed_red_value_cmps + delta_speed_red_value_cmps;

        /* Determine which configuration threshold and timer to use based on current sensor status. */
        if ((EBAR02_CDS_NORMAL == p_input->sensor_status->fc_degradation_status)
         && (EBAR02_RDS_NORMAL == p_input->sensor_status->radar_blockage_status))
        {
            max_allowed_speed_reduction = g_ebar02.config.max_speed_red_faeb_normal_cmps;
            max_allowed_inhibition_time = FAEB_SPEED_RED_RESET_TIME_US;
            evaluate_limit = TRUE;
        }
        else if ((EBAR02_CDS_DEGRADED == p_input->sensor_status->fc_degradation_status)
              && (EBAR02_RDS_NORMAL == p_input->sensor_status->radar_blockage_status))
        {
            max_allowed_speed_reduction = g_ebar02.config.max_speed_red_faeb_degrad_cmps;
            max_allowed_inhibition_time = FAEB_SPEED_RED_DEGRAD_RESET_TIME_US;
            evaluate_limit = TRUE;
        }
        else
        {
            /* Other sensor combinations do not trigger speed reduction limitation. */
        }

        /* Evaluate limit only if the applicable sensor conditions are fulfilled. */
        if (TRUE == evaluate_limit)
        {
            if ((total_speed_red_value_cmps > max_allowed_speed_reduction)
             && (FALSE == g_ebar02.is_faeb_spd_red_exceeding))
            {
                g_ebar02.faeb_brake_force_cmps2                  = 0;
                g_ebar02.faeb_brake_hmi_warn_state               = EBAR02_BHW_WARNING_OFF;
                g_ebar02.faeb_brake_request_state                = EBAR02_BRS_OFF;
                g_ebar02.dbg_data.is_faeb_dec_valid              = FALSE;
                g_ebar02.is_faeb_spd_red_exceeding               = TRUE;
                g_ebar02.faeb_init_timestamp_reseting_spd_red_us = p_input->vehicle_input->timestamp_us;            
            }  
            else if (TRUE == g_ebar02.is_faeb_spd_red_exceeding)
            {
                faeb_speeed_red_timer_us = p_input->vehicle_input->timestamp_us - g_ebar02.faeb_init_timestamp_reseting_spd_red_us;
                if (faeb_speeed_red_timer_us <= max_allowed_inhibition_time)
                {
                    g_ebar02.faeb_brake_force_cmps2     = 0;
                    g_ebar02.faeb_brake_hmi_warn_state  = EBAR02_BHW_WARNING_OFF;
                    g_ebar02.faeb_brake_request_state   = EBAR02_BRS_OFF;
                    g_ebar02.dbg_data.is_faeb_dec_valid = FALSE;
                }
                else
                {
                    /* Timer expired. Reset exceeding flag and force a new initial speed snapshot on next cycle. */
                    g_ebar02.is_faeb_spd_red_exceeding = FALSE;
                    g_ebar02.faeb_is_set               = FALSE;
                }
            }
            else
            {
                /* Do Nothing*/        
            }
        }

        /*Set spd reduction dbg data to speed_red_value_cmps */
        g_ebar02.dbg_data.faeb_spd_reduction_val_cmps = speed_red_value_cmps;
    }
    else
    {
        /* Do Nothing*/
    }
}

/**
 * \brief Applies functional limitations to the Fusion AEB request, including vehicle speed limits and accumulated speed reduction caps.
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1085}
 * \req{2121_SyERS_EBAR02, 140}
 * \req{2121_SyERS_EBAR02, 141}
 * \req{2121_SyERS_EBAR02, 178}
 * \req{2121_SyERS_EBAR02, 215}
 * \req{2121_SyERS_EBAR02, 216}
 */
static void ApplyFaebLimitations(const struct EBAR02_input_S *p_input)
{

    /* Set global vars with FAEB inputs */
    g_ebar02.faeb_brake_force_cmps2    = p_input->fusion_aeb_input->decel_request_cmps2;
    g_ebar02.faeb_brake_hmi_warn_state = p_input->fusion_aeb_input->hmi_state;
    g_ebar02.faeb_brake_request_state  = p_input->fusion_aeb_input->decel_state;

    /* SyRS_TSR_1067 Set fusion_aeb_dec validity */
    g_ebar02.dbg_data.is_faeb_dec_valid = TRUE;

    /* Call FAEB limitation functions */
    ApplyFaebVehSpeedLimitation(p_input);
    ApplyFaebSpeedReductionLimitation(p_input);
}

/**
 * \brief Apply FAEB functionality based on EBAR02 decision
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 *
 */
static void ApplyFaeb(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    if (FALSE == g_ebar02.faeb_is_set)
    {
        g_ebar02.faeb_init_spd_val_cmps = p_input->vehicle_input->vehicle_speed_cmps;
    }
    else
    {
        /* Do Nothing */
    }

    p_output->arbitration_result->arbitration_status  = EBAR02_AS_FAEB;
    p_output->arbitration_result->decel_state         = p_input->fusion_aeb_input->decel_state;
    p_output->arbitration_result->decel_request_cmps2 = g_ebar02.faeb_brake_force_cmps2;
    p_output->arbitration_result->hmi_state           = p_input->fusion_aeb_input->hmi_state;
    p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
    g_ebar02.faeb_is_set = TRUE;
}

/**
 * \brief Compares the physical deceleration request values of F-AEB and V-AEB.
 *
 * \note Deceleration is represented as a negative value (e.g., -500 cm/s^2). 
 *       Therefore, a mathematically smaller value (e.g., -500 < -300) represents 
 *       a stronger braking request.
 *
 * \param[in] p_input: The worker input containing both AEB requests.
 * \return Result of the physical deceleration comparison.
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1065}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1066}
 * \req{2121_SyERS_EBAR02, 162}
 * \req{2121_SyERS_EBAR02, 163}
 * \req{2121_SyERS_EBAR02, 183}
 * \req{2121_SyERS_EBAR02, 184}
 */
static enum ebar02_decel_req CompareEbarDecelReq(const struct EBAR02_input_S *p_input)
{
    enum ebar02_decel_req decel_req;
    
    if (p_input->vision_aeb_input->decel_request_cmps2 < g_ebar02.faeb_brake_force_cmps2)
    {
        /* V-AEB is mathematically smaller (more negative), so it is the STRONGER request */
        decel_req = VAEB_STRONGER_THAN_FAEB;
    }
    else if (p_input->vision_aeb_input->decel_request_cmps2 > g_ebar02.faeb_brake_force_cmps2)
    {
        /* V-AEB is mathematically larger (closer to 0), so it is the WEAKER request */
        decel_req = VAEB_WEAKER_THAN_FAEB;
    }
    else
    {
        /* Physical deceleration requests are exactly equal */
        decel_req = VAEB_EQUAL_FAEB;
    }
    
    return decel_req;
}

/**
 * \brief Apply VAEB functionality based on EBAR02 decision
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void ApplyVaeb(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    p_output->arbitration_result->arbitration_status  = EBAR02_AS_VAEB;
    p_output->arbitration_result->decel_state         = p_input->vision_aeb_input->decel_state;
    p_output->arbitration_result->decel_request_cmps2 = p_input->vision_aeb_input->decel_request_cmps2;
    p_output->arbitration_result->hmi_state           = p_input->vision_aeb_input->hmi_state;
    p_output->arbitration_result->target_id           = p_input->vision_aeb_input->target_id;
    g_ebar02.faeb_is_set = FALSE;
}

/**
 * \brief Applies arbitration logic based on sensor degradation and blockage status.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{2121_SyERS_EBAR02, 146}
 * \req{2121_SyERS_EBAR02, 147}
 * \req{2121_SyERS_EBAR02, 148}
 * \req{2121_SyERS_EBAR02, 149}
 * \req{2121_SyERS_EBAR02, 150}
 * \req{2121_SyERS_EBAR02, 151}
 * \req{2121_SyERS_EBAR02, 152}
 * \req{2121_SyERS_EBAR02, 153}
 * \req{2121_SyERS_EBAR02, 154}
 * \req{2121_SyERS_EBAR02, 156}
 * \req{2121_SyERS_EBAR02, 157}
 * \req{2121_SyERS_EBAR02, 158}
 * \req{2121_SyERS_EBAR02, 159}
 * \req{2121_SyERS_EBAR02, 160}
 * \req{2121_SyERS_EBAR02, 170}
 * \req{2121_SyERS_EBAR02, 171}
 * \req{2121_SyERS_EBAR02, 172}
 * \req{2121_SyERS_EBAR02, 173}
 * \req{2121_SyERS_EBAR02, 174}
 * \req{2121_SyERS_EBAR02, 175}
 */
static void ApplySensorFailsafeLogic(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    enum EBAR02_camera_degradation_status_E camera_status = p_input->sensor_status->fc_degradation_status;
    enum EBAR02_radar_blockage_status_E radar_status = p_input->sensor_status->radar_blockage_status;

    if (EBAR02_RDS_BLOCKED == radar_status)
    {
        /* --- Case A: Radar is BLOCKED --- */
        if (EBAR02_CDS_NORMAL != camera_status)
        {
            /* Case A.1: Both sensors are compromised. Suppress all AEB actions. */
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
            p_output->arbitration_result->hmi_state           = EBAR02_BHW_WARNING_OFF;
            p_output->arbitration_result->arbitration_status  = EBAR02_AS_NONE;
            p_output->arbitration_result->target_id           = U32_MAX;
            g_ebar02.faeb_is_set                              = FALSE;
        }
        else
        {
            /* Case A.2: Radar is BLOCKED, Camera is NORMAL. V-AEB arbitration only. */
            if (EBAR02_BRS_OFF == p_input->vision_aeb_input->decel_state)
            {
                if (EBAR02_BHW_WARNING_OFF == p_input->vision_aeb_input->hmi_state)
                {
                    p_output->arbitration_result->decel_request_cmps2 = 0;
                    p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
                    p_output->arbitration_result->hmi_state           = EBAR02_BHW_WARNING_OFF;
                    p_output->arbitration_result->arbitration_status  = EBAR02_AS_NONE;
                    p_output->arbitration_result->target_id           = U32_MAX;
                }
                else
                {
                    p_output->arbitration_result->decel_request_cmps2 = 0;
                    p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
                    p_output->arbitration_result->hmi_state           = p_input->vision_aeb_input->hmi_state;
                    p_output->arbitration_result->target_id           = p_input->vision_aeb_input->target_id;
                    p_output->arbitration_result->arbitration_status  = EBAR02_AS_VAEB;
                }
                g_ebar02.faeb_is_set = FALSE;
            }
            else
            {
                ApplyVaeb(p_input, p_output);
            }
        }
    }
    else
    {
        /* --- Case B: Radar is NORMAL --- 
         * Note: Because we only enter this function if !(Camera == NORMAL && Radar == NORMAL),
         * and here Radar == NORMAL, the Camera MUST be degraded or blocked. */
        if (EBAR02_CDS_DEGRADED == camera_status)
        {
            /* Case B.1: Camera is DEGRADED, Radar is NORMAL. F-AEB only with capping. */
            if (EBAR02_BRS_PREFILL == g_ebar02.faeb_brake_request_state)
            {
                p_output->arbitration_result->decel_request_cmps2 = 0;
                p_output->arbitration_result->decel_state         = EBAR02_BRS_PREFILL;
                p_output->arbitration_result->hmi_state           = g_ebar02.faeb_brake_hmi_warn_state;
                p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
                p_output->arbitration_result->arbitration_status  = EBAR02_AS_FAEB;
                g_ebar02.faeb_is_set                              = FALSE;
            }
            else if ( (EBAR02_BRS_OFF == g_ebar02.faeb_brake_request_state)
                   && (EBAR02_BHW_WARNING_OFF == g_ebar02.faeb_brake_hmi_warn_state) )
            {
                p_output->arbitration_result->decel_request_cmps2 = 0;
                p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
                p_output->arbitration_result->target_id           = U32_MAX;
                p_output->arbitration_result->hmi_state           = EBAR02_BHW_WARNING_OFF;
                p_output->arbitration_result->arbitration_status  = EBAR02_AS_NONE;
                g_ebar02.faeb_is_set                              = FALSE;
            }
            else if ( (EBAR02_BRS_OFF == g_ebar02.faeb_brake_request_state)
                   && ( (EBAR02_BHW_WARNING_DISPLAY == g_ebar02.faeb_brake_hmi_warn_state)
                     || (EBAR02_BHW_WARNING_AUDIO == g_ebar02.faeb_brake_hmi_warn_state) ) )
            {
                p_output->arbitration_result->decel_request_cmps2 = 0;
                p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
                p_output->arbitration_result->hmi_state           = g_ebar02.faeb_brake_hmi_warn_state;
                p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
                p_output->arbitration_result->arbitration_status  = EBAR02_AS_FAEB;
                g_ebar02.faeb_is_set                              = FALSE;
            }
            else if ( (EBAR02_BRS_PART_BRAKE == g_ebar02.faeb_brake_request_state)
                   || (EBAR02_BRS_FULL_BRAKE == g_ebar02.faeb_brake_request_state)
                   || (EBAR02_BRS_DBS_BRAKE == g_ebar02.faeb_brake_request_state) )
            {
                if (g_ebar02.faeb_brake_force_cmps2 < g_ebar02.config.max_brake_force_faeb_cmps2)
                {
                    g_ebar02.faeb_brake_force_cmps2 = g_ebar02.config.max_brake_force_faeb_cmps2;
                }
                ApplyFaeb(p_input, p_output);
            }
            else 
            {   
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
                /* Unreachable fallback for unused request states. */
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
            }
        }
        else
        {
            /* Case B.2: Camera is BLOCKED/FAULTED, Radar is NORMAL. F-AEB alerts only.
             * (This implicitly and perfectly matches PARTIALLY_BLOCKED, FULLY_BLOCKED,
             * WIND_SHIELD_FAILSAFE, OUT_OF_FOCUS_FAILSAFE, and OUT_OF_CALIBRATION_FAILSAFE). */
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
            p_output->arbitration_result->hmi_state           = g_ebar02.faeb_brake_hmi_warn_state;
            p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
            
            if (EBAR02_BHW_WARNING_OFF != g_ebar02.faeb_brake_hmi_warn_state)
            {
                p_output->arbitration_result->arbitration_status = EBAR02_AS_FAEB;
            }
            else
            {
                p_output->arbitration_result->arbitration_status = EBAR02_AS_NONE;
            }
            g_ebar02.faeb_is_set = FALSE;
        }
    }
}

/**
 * \brief Core arbitration logic determining the final AEB output by evaluating Fusion AEB (F-AEB) and Vision AEB (V-AEB) requests against each other and
 *        sensor states.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1055}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1084}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1085}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1086}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1087}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1082}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1071}
 * \req{2121_SyERS_EBAR02, 162}
 * \req{2121_SyERS_EBAR02, 163}
 * \req{2121_SyERS_EBAR02, 165}
 * \req{2121_SyERS_EBAR02, 166}
 * \req{2121_SyERS_EBAR02, 183}
 * \req{2121_SyERS_EBAR02, 184}
 * \req{2121_SyERS_EBAR02, 189}
 * \req{2121_SyERS_EBAR02, 190}
 * \req{2121_SyERS_EBAR02, 192}
 * \req{2121_SyERS_EBAR02, 198}
 * \req{2121_SyERS_EBAR02, 199}
 * \req{2121_SyERS_EBAR02, 200}
 * \req{2121_SyERS_EBAR02, 202}
 * \req{2121_SyERS_EBAR02, 203}
 * \req{2121_SyERS_EBAR02, 205}
 * \req{2121_SyERS_EBAR02, 206}
 * \req{2121_SyERS_EBAR02, 211}
 */
static void EmergencyBrakingArbitrationDecision(const struct EBAR02_input_S *p_input, const struct EBAR02_output_S *p_output)
{
    enum ebar02_decel_req decel_req;

    /* 1. Base setup: apply F-AEB limits as a baseline before failsafe or arbitration */
    ApplyFaebLimitations(p_input);

    /* 2. Req 144: Evaluate Normal Arbitration if sensors are healthy */
    if ( (EBAR02_CDS_NORMAL == p_input->sensor_status->fc_degradation_status)
      && (EBAR02_RDS_NORMAL == p_input->sensor_status->radar_blockage_status) )
    {
        /* 3a. Handle explicitly tied edge cases based on Deceleration State mismatches. */
        if ((0 == g_ebar02.faeb_brake_force_cmps2) 
         && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
         && (EBAR02_BRS_OFF == g_ebar02.faeb_brake_request_state) 
         && (EBAR02_BRS_OFF == p_input->vision_aeb_input->decel_state) 
         && (EBAR02_BHW_WARNING_OFF == g_ebar02.faeb_brake_hmi_warn_state) 
         && (EBAR02_BHW_WARNING_OFF == p_input->vision_aeb_input->hmi_state))
        {
            /* Both requests are exactly 0 mps2 with NO_BRAKING and NO_ALERT. Arbitration resolves to NONE. */
            p_output->arbitration_result->arbitration_status  = EBAR02_AS_NONE;
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR02_BRS_OFF;
            p_output->arbitration_result->hmi_state           = EBAR02_BHW_WARNING_OFF;
            p_output->arbitration_result->target_id           = U32_MAX; /* Clear target ID */
            g_ebar02.faeb_is_set                              = FALSE;
        }
        else if ((0 == g_ebar02.faeb_brake_force_cmps2) 
            && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
            && (EBAR02_BRS_OFF == g_ebar02.faeb_brake_request_state) 
            && (EBAR02_BRS_OFF == p_input->vision_aeb_input->decel_state) 
            && (EBAR02_BHW_WARNING_OFF != g_ebar02.faeb_brake_hmi_warn_state) 
            && (EBAR02_BHW_WARNING_OFF == p_input->vision_aeb_input->hmi_state))
        {
            /* Both functions request 0 cm/s2 braking, but F-AEB (Radar) has an active warning
            * while V-AEB (outside CV FoV) has no warning. Allow F-AEB warning to pass through.
            * This contradicts the (weaker-win) rule, however this is intended in case of object outside
            * CV FoV */
            ApplyFaeb(p_input, p_output);
        }
        else if ((0 == g_ebar02.faeb_brake_force_cmps2) 
              && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
              && (EBAR02_BRS_PREFILL == g_ebar02.faeb_brake_request_state) 
              && (EBAR02_BRS_OFF == p_input->vision_aeb_input->decel_state))
        {
            /* F-AEB requests PREFILL, V-AEB requests NO_BRAKING. V-AEB (weaker request) wins the arbitration. */
            ApplyVaeb(p_input, p_output);
        }
        else if ((0 == g_ebar02.faeb_brake_force_cmps2) 
              && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
              && (EBAR02_BRS_OFF == g_ebar02.faeb_brake_request_state) 
              && (EBAR02_BRS_PREFILL == p_input->vision_aeb_input->decel_state))
        {
            /* F-AEB requests NO_BRAKING, V-AEB requests PREFILL. F-AEB (weaker request) wins the arbitration. */
            ApplyFaeb(p_input, p_output);
        }
        else if ((0 == g_ebar02.faeb_brake_force_cmps2) 
              && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
              && (EBAR02_BRS_PREFILL == g_ebar02.faeb_brake_request_state) 
              && (EBAR02_BRS_PREFILL == p_input->vision_aeb_input->decel_state)
              && (p_input->vision_aeb_input->hmi_state < g_ebar02.faeb_brake_hmi_warn_state))
        {
            /* Both sources request PREFILL, but the V-AEB Alert is less severe. V-AEB wins the arbitration. */
            ApplyVaeb(p_input, p_output);
        }
        else if ((0 == g_ebar02.faeb_brake_force_cmps2) 
              && (0 == p_input->vision_aeb_input->decel_request_cmps2) 
              && (EBAR02_BRS_PREFILL == g_ebar02.faeb_brake_request_state) 
              && (EBAR02_BRS_PREFILL == p_input->vision_aeb_input->decel_state)
              && (g_ebar02.faeb_brake_hmi_warn_state < p_input->vision_aeb_input->hmi_state))
        {
            /* Both sources request PREFILL, but the F-AEB Alert is less severe. F-AEB wins the arbitration. */
            ApplyFaeb(p_input, p_output);
        }
        else
        {
            /* 3b. Compare Deceleration Values */
            decel_req = CompareEbarDecelReq(p_input);

            if (VAEB_STRONGER_THAN_FAEB == decel_req)
            {
                /* V-AEB physical deceleration is stronger (more negative), so F-AEB (the weaker request) wins. */
                ApplyFaeb(p_input, p_output);
            }
            else if (VAEB_WEAKER_THAN_FAEB == decel_req)
            {
                /* V-AEB physical deceleration is weaker (closer to 0), so V-AEB wins. */
                ApplyVaeb(p_input, p_output);
            }
            else
            {
                /* VAEB_EQUAL_TO_FAEB: Deceleration values are exactly equal. 
                 * Compare Alert Levels (Less severe wins) */
                if (p_input->vision_aeb_input->hmi_state < g_ebar02.faeb_brake_hmi_warn_state)
                {
                    /* V-AEB alert is less severe (weaker urgency). */
                    ApplyVaeb(p_input, p_output);
                }
                else if (g_ebar02.faeb_brake_hmi_warn_state < p_input->vision_aeb_input->hmi_state)
                {
                    /* F-AEB alert is less severe (weaker urgency). */
                    ApplyFaeb(p_input, p_output);
                }
                else
                {
                    /* Alert Levels are also equal. Compare Target TTC (Greater TTC wins) */
                    if (p_input->vision_aeb_input->time_to_collision_ms > p_input->fusion_aeb_input->time_to_collision_ms)
                    {
                        /* V-AEB Target TTC is greater (weaker urgency). */
                        ApplyVaeb(p_input, p_output);
                    }
                    else if (p_input->fusion_aeb_input->time_to_collision_ms > p_input->vision_aeb_input->time_to_collision_ms)
                    {
                        /* F-AEB Target TTC is greater (weaker urgency). */
                        ApplyFaeb(p_input, p_output);
                    }
                    else
                    {
                        /* All physical and temporal arbitration criteria are perfectly tied. V-AEB acts as the deterministic tie-breaker. */
                        ApplyVaeb(p_input, p_output);
                    }
                }
            }
        }
    }
    else
    {
        /* 3. Failsafe Logic (One or both sensors compromised) */
        ApplySensorFailsafeLogic(p_input, p_output);
    }

    /* Update internal F-AEB debug data at the end of the cycle to capture all modifications (e.g., degraded deceleration capping). */
    g_ebar02.dbg_data.internal_faeb_decel_request_cmps2 = g_ebar02.faeb_brake_force_cmps2;
    g_ebar02.dbg_data.internal_faeb_hmi_state           = g_ebar02.faeb_brake_hmi_warn_state;
    g_ebar02.dbg_data.internal_faeb_brake_request_state = g_ebar02.faeb_brake_request_state;
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

void EBAR02_Init(void)
{
    /* Reset the worker configurations if were set. */
    g_ebar02.config_is_set = FALSE;

    /* Reset the worker status and error */
    g_ebar02.status = EBAR02_SC_ERROR;
    g_ebar02.error  = EBAR02_EC_SETUP_INCOMPLETE;
    
    /* Reset the worker timestamp */
    g_ebar02.timestamp_us = 0U;

    /* Initialize worker internal data related to FAEB */
    g_ebar02.faeb_init_spd_val_cmps                  = 0U;
    g_ebar02.faeb_is_set                             = FALSE;
    g_ebar02.faeb_brake_force_cmps2                  = 0;
    g_ebar02.faeb_brake_hmi_warn_state               = EBAR02_BHW_WARNING_OFF;
    g_ebar02.faeb_brake_request_state                = EBAR02_BRS_OFF;
    g_ebar02.faeb_init_timestamp_reseting_spd_red_us = 0U;
    g_ebar02.is_faeb_spd_red_exceeding               = FALSE;    
}

void EBAR02_GetConfig(struct EBAR02_cfg_S *p_config)
{
    if (NULL != p_config)
    {
        if (TRUE == g_ebar02.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_ebar02.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XEBAR02_ERRT(FALSE, ERRT_HIGH);
    }
}

bool_T EBAR02_SetConfig(const struct EBAR02_cfg_S *p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        /* Check if all config parameters are in the specified range. */
        if (TRUE == IsConfigValid(p_config))
        {
            g_ebar02.config        = *p_config;
            g_ebar02.config_is_set = TRUE;
            config_valid         = TRUE;
        }
    }
    else
    {
        XEBAR02_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

void EBAR02_Reset(void)
{
    if (TRUE == g_ebar02.config_is_set)
    {
        g_ebar02.update_count = 0U;

        g_ebar02.status = EBAR02_SC_STANDBY;
        g_ebar02.error  = EBAR02_EC_NONE;
    }
    else
    {
        g_ebar02.status = EBAR02_SC_ERROR;
        g_ebar02.error  = EBAR02_EC_CONFIG_INVALID;
    }
}

void EBAR02_Update(const struct EBAR02_input_S input, struct EBAR02_output_S output)
{
    /* Set values of all output to 0 */
    InitializeOutput(&output);

    /* Set values of all debug data to 0 */
    InitializeDebugData(&g_ebar02.dbg_data);

    if (EBAR02_SC_STANDBY == g_ebar02.status)
    {
        /* check all outputs */
        if (NULL != output.arbitration_result)
        {
            g_ebar02.status = EBAR02_SC_UPDATING;
            Process(&input, &output);
            ++g_ebar02.update_count;
            g_ebar02.status = EBAR02_SC_STANDBY;
        }
        else
        {
            g_ebar02.error  = EBAR02_EC_OUTPUT_NULL;
            g_ebar02.status = EBAR02_SC_ERROR;
            XEBAR02_ERRT(NULL != output.arbitration_result, ERRT_HIGH);
        }
    }
    else
    {
        /* keep old error code */
    }
}

enum EBAR02_status_code_E EBAR02_GetState(void)
{
    return g_ebar02.status;
}

enum EBAR02_error_code_E EBAR02_GetError(void)
{
    enum EBAR02_error_code_E ret_val = g_ebar02.error;

    if (EBAR02_SC_ERROR != g_ebar02.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_ebar02.error = EBAR02_EC_NONE;
    }

    return ret_val;
}


void EBAR02_GetDebugData(struct EBAR02_dbg_data_S *p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        p_dbg_data->faeb_spd_reduction_val_cmps       = g_ebar02.dbg_data.faeb_spd_reduction_val_cmps;
        p_dbg_data->internal_faeb_decel_request_cmps2 = g_ebar02.dbg_data.internal_faeb_decel_request_cmps2;
        p_dbg_data->internal_faeb_hmi_state           = g_ebar02.dbg_data.internal_faeb_hmi_state;
        p_dbg_data->internal_faeb_brake_request_state = g_ebar02.dbg_data.internal_faeb_brake_request_state;
        p_dbg_data->is_faeb_dec_valid                 = g_ebar02.dbg_data.is_faeb_dec_valid;
    }
    else
    {
        XEBAR02_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * end of doxygen command ingroup
 * \}
 */
