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
 * \file ebar.c
 * \ingroup EBAR
 * \brief Emergency Braking Arbitration "EBAR"
 *
 * Owner: Sara Salama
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
#include "ebar.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "mtli.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"

/**
 * \addtogroup EBAR
 * \{
 */
/******************************************************************************/
/*             Definition of local symbolic constants and Macros             */
/******************************************************************************/
/* FAEB time to reset speed reduction value */
#define FAEB_SPEED_RED_RESET_TIME_US     (2000000U)

/******************************************************************************/
/*             Definition of default, min and max configurations             */
/******************************************************************************/

/** Default values defined for structure EBAR_cfg_S */
#define EBAR_CFG_DEF \
    {                                                                                        \
    556U,                                                /* min_velocity_faeb_cmps        */ \
    1806U,                                               /* max_velocity_faeb_cmps        */ \
    417U,                                                /* max_speed_reduction_faeb_cmps */ \
    -500                                                 /* max_brake_force_faeb_cmps2    */ \
    }

/** Minimun values defined for structure EBAR_cfg_S */
#define EBAR_CFG_MIN \
    {                                                                                        \
    0U,                                                  /* min_velocity_faeb_cmps        */ \
    0U,                                                  /* max_velocity_faeb_cmps        */ \
    0U,                                                  /* max_speed_reduction_faeb_cmps */ \
    -32768                                               /* max_brake_force_faeb_cmps2    */ \
    } 

 /** Maximum values defined for structure EBAR_cfg_S */
#define EBAR_CFG_MAX \
    {                                                                                        \
    65535U,                                              /* min_velocity_faeb_cmps        */ \
    65535U,                                              /* max_velocity_faeb_cmps        */ \
    65535U,                                              /* max_speed_reduction_faeb_cmps */ \
    0                                                    /* max_brake_force_faeb_cmps2    */ \
    }   

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/* Ebar decel req for V-AEB and F-AEB*/
enum ebar_decel_req
{
    /* VAEB decel req is equal to F-AEB*/
    VAEB_EQUAL_FAEB = 0,

    /* VAEB decel req exceeds F-AEB*/
    VAEB_EXCEED_FAEB = 1,

    /* VAEB decel req subceeds F-AEB*/
    VAEB_SUBCEED_FAEB = 2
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
    struct EBAR_cfg_S config;
    /**
     * EBAR debug data
     */
    struct EBAR_dbg_data_S dbg_data;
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
     * Initial speed reduction value.
     * unit: cmps
     */
    u16 faeb_init_spd_val_cmps;
    /**
     * Brake force request value for FAEB.
     * unit: mps2
     */
    si16 faeb_brake_force_cmps2;
    /**
     * Brake hmi warning state for FAEB.
     * unit: None
     */
    enum EBAR_brake_hmi_warning_E faeb_brake_hmi_warn_state;
    /**
     * Brake request state for FAEB.
     * unit: None
     */
    enum EBAR_brake_request_state_E faeb_brake_request_state;
    /**
     * status of worker
     */
    enum EBAR_status_code_E status;
    /**
     * error code of worker
     */
    enum EBAR_error_code_E error;
    /**
     * counter for output of worker
     */
    u8 update_count;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;    
    /**
     * flag indicating if EBAR follows FAEB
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
static struct data_S g_ebar;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static void                GetDefaultConfig(struct EBAR_cfg_S *p_config);
static bool_T              IsConfigValid(const struct EBAR_cfg_S *p_config);
static void                InitializeOutput(struct EBAR_output_S *p_output);
static void                InitializeDebugData(struct EBAR_dbg_data_S *p_dbg_data);
static void                CalculateOutput(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);
static void                Process(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);
static void                ApplyFaebDecelerationLimitation(const struct EBAR_input_S *p_input);
static void                ApplyFaebVehSpeedLimitation(const struct EBAR_input_S *p_input);
static void                ApplyFaebSpeedReductionLimitation(const struct EBAR_input_S *p_input);
static void                ApplyFaebLimitations(const struct EBAR_input_S *p_input);
static void                ApplyFaeb(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);
static enum ebar_decel_req CompareEbarDecelReq(const struct EBAR_input_S *p_input);
static void                ApplyAebForNonAsilDecelStates(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output, enum ebar_decel_req decel_req);
static void                ApplyVaeb(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);
static bool_T              ApplyCameraFailsafeLogic(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);
static void                EmergencyBrakingArbitrationDecision(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 */
static void GetDefaultConfig(struct EBAR_cfg_S *p_config)
{
    struct EBAR_cfg_S temp_cfg = EBAR_CFG_DEF;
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
static bool_T IsConfigValid(const struct EBAR_cfg_S *p_config)
{
    struct EBAR_cfg_S min_config = EBAR_CFG_MIN;
    struct EBAR_cfg_S max_config = EBAR_CFG_MAX;
    bool_T cfg_valid             = TRUE;

    /* Range check of the configuration */
    MTLI_RangeCheckSi16(&cfg_valid, p_config->max_brake_force_faeb_cmps2, min_config.max_brake_force_faeb_cmps2, max_config.max_brake_force_faeb_cmps2);
    MTLI_RangeCheckU16(&cfg_valid, p_config->max_speed_reduction_faeb_cmps, min_config.max_speed_reduction_faeb_cmps, max_config.max_speed_reduction_faeb_cmps);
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
static void InitializeOutput(struct EBAR_output_S *p_output)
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
static void InitializeDebugData(struct EBAR_dbg_data_S *p_dbg_data)
{
    (void)memset(p_dbg_data, 0, sizeof(struct EBAR_dbg_data_S));
}

/**
 * \brief Calculates the output of the worker.
 *
 * If an error occurs the error code is set to EBAR_EC_INPUT_INVALID, EBAR_EC_CRITICAL or EBAR_EC_OUTPUT_INVALID and the
 * status code may change to EBAR_SC_ERROR indicating a reset is required.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void CalculateOutput(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
{
    bool_T is_error = FALSE;

    if((FALSE == p_input->vision_aeb_input->valid) 
    || (FALSE == p_input->fusion_aeb_input->valid) 
    || (FALSE == p_input->vehicle_input->valid)
    || (FALSE == p_input->sensor_status->valid))
    {
        g_ebar.error = EBAR_EC_INPUT_INVALID;
    }

    if (FALSE == p_input->vision_aeb_input->valid)
    {
        is_error = TRUE;
    }

    /* set update count for output */
    p_output->arbitration_result->update_count = g_ebar.update_count;
    /* retrieve timestamp for the output from input */
    p_output->arbitration_result->timestamp_us = p_input->vehicle_input->timestamp_us;
    g_ebar.timestamp_us                        = p_input->vehicle_input->timestamp_us;
    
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
}

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code EBAR_EC_INPUT_NULL is set.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void Process(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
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
        g_ebar.error = EBAR_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of EBAR_Update() */
        XEBAR_ERRT(NULL != p_input->vision_aeb_input, ERRT_HIGH);
        XEBAR_ERRT(NULL != p_input->fusion_aeb_input, ERRT_HIGH);
        XEBAR_ERRT(NULL != p_input->vehicle_input, ERRT_HIGH);
        XEBAR_ERRT(NULL != p_input->sensor_status, ERRT_HIGH);
    }
}

/**
 * \brief Limit FAEB deceleration request, where deceleration request should not be stronger than -5m/s2
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1085}
 * \req{2121_SyERS_EBAR, 81}
 *
 */
static void ApplyFaebDecelerationLimitation(const struct EBAR_input_S *p_input)
{
    if (p_input->fusion_aeb_input->decel_request_cmps2 < g_ebar.config.max_brake_force_faeb_cmps2)
    {
        g_ebar.faeb_brake_force_cmps2 = g_ebar.config.max_brake_force_faeb_cmps2;
    }
    else
    {
        /* Do Nothing*/
    }
}

/**
 * \brief Limit FAEB vehicle speed. 
 * Vehicle Speed should not exceed the value of 65 kph, and should not fall below 20 kph when there is no FAEB requested.
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{2121_SyERS_EBAR, 82}
 *
 */
static void ApplyFaebVehSpeedLimitation(const struct EBAR_input_S *p_input)
{
    if((p_input->vehicle_input->vehicle_speed_cmps > g_ebar.config.max_velocity_faeb_cmps)
    ||((p_input->vehicle_input->vehicle_speed_cmps < g_ebar.config.min_velocity_faeb_cmps) 
    && (FALSE == g_ebar.faeb_is_set)))
    {
        /* Set worker internal data related to FAEB */
        g_ebar.faeb_brake_force_cmps2    = 0;
        g_ebar.faeb_brake_hmi_warn_state = EBAR_BHW_WARNING_OFF;
        g_ebar.faeb_brake_request_state  = EBAR_BRS_OFF;
        /* Set worker dbg data related to FAEB */
        g_ebar.dbg_data.is_faeb_dec_valid = FALSE;
    }
    else
    {
        /* Do Nothing*/
    }
}

/**
 * \brief Limit FAEB based on speed reduction.
 * Speed reduction should not be more than 15 km/h.
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{2121_SyERS_EBAR, 83}
 *
 */
static void ApplyFaebSpeedReductionLimitation(const struct EBAR_input_S *p_input)
{
    /* Local vars*/
    u16 speed_red_value_cmps;

    if((TRUE == g_ebar.faeb_is_set)
    || (TRUE == g_ebar.is_faeb_spd_red_exceeding))
    {
        /* Local vars*/
        si16 decel_req = g_ebar.faeb_brake_force_cmps2;
        u16  delta_speed_red_value_cmps;
        u16  total_speed_red_value_cmps;
        f32  abs_decel_req;
        u32  diff_timestamp;
        f32  abs_diff_timestamp;
        f32  delta_speed_red_value_fl;
        u32  faeb_speeed_red_timer_us;

        /* calculate delta velocity, acc = delta vel * delta timestamp */
        abs_decel_req             = (f32)MTLI_AbsSi16(decel_req);
        diff_timestamp             = p_input->vehicle_input->timestamp_us - g_ebar.timestamp_us;
        abs_diff_timestamp         = (f32)(diff_timestamp);
        delta_speed_red_value_fl   = abs_decel_req * abs_diff_timestamp * MTLI_USEC_TO_SEC_F32;
        delta_speed_red_value_cmps = MTLI_ConvFloorF32ToU16(delta_speed_red_value_fl);

        /* calculate speed reduction value = init_spd_val_cmps - curr_spd_val_cmps */
        speed_red_value_cmps       = ((u16)MTLI_AbsDiffSi32((si32)g_ebar.faeb_init_spd_val_cmps, (si32)(p_input->vehicle_input->vehicle_speed_cmps)));
        total_speed_red_value_cmps = speed_red_value_cmps + delta_speed_red_value_cmps;

        if((total_speed_red_value_cmps > g_ebar.config.max_speed_reduction_faeb_cmps)
        && (FALSE == g_ebar.is_faeb_spd_red_exceeding))
        {
            g_ebar.faeb_brake_force_cmps2                  = 0;
            g_ebar.faeb_brake_hmi_warn_state               = EBAR_BHW_WARNING_OFF;
            g_ebar.faeb_brake_request_state                = EBAR_BRS_OFF;
            g_ebar.dbg_data.is_faeb_dec_valid              = FALSE;
            g_ebar.is_faeb_spd_red_exceeding               = TRUE;
            g_ebar.faeb_init_timestamp_reseting_spd_red_us = p_input->vehicle_input->timestamp_us;            
        }  
        else if(TRUE == g_ebar.is_faeb_spd_red_exceeding)
        {
            faeb_speeed_red_timer_us = p_input->vehicle_input->timestamp_us - g_ebar.faeb_init_timestamp_reseting_spd_red_us;
            if (faeb_speeed_red_timer_us <= FAEB_SPEED_RED_RESET_TIME_US)
            {
                g_ebar.faeb_brake_force_cmps2     = 0;
                g_ebar.faeb_brake_hmi_warn_state  = EBAR_BHW_WARNING_OFF;
                g_ebar.faeb_brake_request_state   = EBAR_BRS_OFF;
                g_ebar.dbg_data.is_faeb_dec_valid = FALSE;
            }
            else
            {
                g_ebar.is_faeb_spd_red_exceeding = FALSE;
            }
        }
        else
        {
            /* Do Nothing*/        
        }

        /*Set spd reduction dbg data to speed_red_value_cmps */
        g_ebar.dbg_data.faeb_spd_reduction_val_cmps = speed_red_value_cmps;
    }
    else
    {
        /* Do Nothing*/
    }
}

/**
 * \brief Call fns related to velocity threshold, speed reduction and brake force values to limit FAEB
 *
 * \param[in] p_input: The worker input
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1067}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1085}
 * \req{2121_SyERS_EBAR, 81}
 * \req{2121_SyERS_EBAR, 82}
 * \req{2121_SyERS_EBAR, 83}
 *
 */
static void ApplyFaebLimitations(const struct EBAR_input_S *p_input)
{

    /* Set global vars with FAEB inputs */
    g_ebar.faeb_brake_force_cmps2    = p_input->fusion_aeb_input->decel_request_cmps2;
    g_ebar.faeb_brake_hmi_warn_state = p_input->fusion_aeb_input->hmi_state;
    g_ebar.faeb_brake_request_state  = p_input->fusion_aeb_input->decel_state;

    /* SyRS_TSR_1067 Set fusion_aeb_dec validity */
    g_ebar.dbg_data.is_faeb_dec_valid = TRUE;

    /* Call FAEB limitation functions */
    ApplyFaebDecelerationLimitation(p_input);
    ApplyFaebVehSpeedLimitation(p_input);
    ApplyFaebSpeedReductionLimitation(p_input);

    g_ebar.dbg_data.internal_faeb_decel_request_cmps2 = g_ebar.faeb_brake_force_cmps2;
    g_ebar.dbg_data.internal_faeb_hmi_state           = g_ebar.faeb_brake_hmi_warn_state;
    g_ebar.dbg_data.internal_faeb_brake_request_state = g_ebar.faeb_brake_request_state;
}

/**
 * \brief Applying FAEB functionality based on Ebar decision
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1063}
 *
 */
static void ApplyFaeb(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
{
    if (FALSE == g_ebar.faeb_is_set)
    {
        g_ebar.faeb_init_spd_val_cmps = p_input->vehicle_input->vehicle_speed_cmps;
    }
    else
    {
        /* Do Nothing */
    }

    p_output->arbitration_result->arbitration_status  = EBAR_AS_FAEB;
    p_output->arbitration_result->decel_state         = p_input->fusion_aeb_input->decel_state;
    p_output->arbitration_result->decel_request_cmps2 = g_ebar.faeb_brake_force_cmps2;
    p_output->arbitration_result->hmi_state           = p_input->fusion_aeb_input->hmi_state;
    p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
    g_ebar.faeb_is_set = TRUE;
}

/**
 * \brief Compare between Decel request value for FAEB and VAEB, If Decel req for VAEB exceeds FAEB, then we will follow FAEB
 *
 * \param[in] p_input: The worker input
 *
 * * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1065}
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_1066}
 *
 */
static enum ebar_decel_req CompareEbarDecelReq(const struct EBAR_input_S *p_input)
{
    enum ebar_decel_req decel_req;
    if (p_input->vision_aeb_input->decel_request_cmps2 < g_ebar.faeb_brake_force_cmps2)
    {
        decel_req = VAEB_EXCEED_FAEB;
    }
    else if (p_input->vision_aeb_input->decel_request_cmps2 > g_ebar.faeb_brake_force_cmps2)
    {
        decel_req = VAEB_SUBCEED_FAEB;
    }
    else
    {
        decel_req = VAEB_EQUAL_FAEB;
    }
    return decel_req;
}

/**
 * \brief Applying VAEB functionality based on Ebar decision
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 */
static void ApplyVaeb(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
{
    p_output->arbitration_result->arbitration_status  = EBAR_AS_VAEB;
    p_output->arbitration_result->decel_state         = p_input->vision_aeb_input->decel_state;
    p_output->arbitration_result->decel_request_cmps2 = p_input->vision_aeb_input->decel_request_cmps2;
    p_output->arbitration_result->hmi_state           = p_input->vision_aeb_input->hmi_state;
    p_output->arbitration_result->target_id           = p_input->vision_aeb_input->target_id;
    g_ebar.faeb_is_set = FALSE;
}

/**
 * \brief Apply VAEB or FAEB based on Non-ASIL decel states(Pre-fill, warn brake)
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{2121_SyERS_EBAR, 85}
 * \req{2121_SyERS_EBAR, 88}
 * \req{2121_SyERS_EBAR, 89}
 * \req{2121_SyERS_EBAR, 90}
 * \req{2121_SyERS_EBAR, 94}
 * \req{2121_SyERS_EBAR, 92}
 * \req{2121_SyERS_EBAR, 93}
 * \req{2121_SyERS_EBAR, 95}
 * \req{2121_SyERS_EBAR, 96}
 *
 */
static void ApplyAebForNonAsilDecelStates(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output, enum ebar_decel_req decel_req)
{
    if (g_ebar.faeb_brake_request_state < p_input->vision_aeb_input->decel_state)
    {
        ApplyVaeb(p_input, p_output);
    }
    else if (g_ebar.faeb_brake_request_state > p_input->vision_aeb_input->decel_state)
    {
        ApplyFaeb(p_input, p_output);
    }
    else
    {
        if (VAEB_EXCEED_FAEB == decel_req)
        {
            ApplyVaeb(p_input, p_output);
        }
        else if (VAEB_SUBCEED_FAEB == decel_req)
        {
            ApplyFaeb(p_input, p_output);
        }
        else
        {
            if (g_ebar.faeb_brake_hmi_warn_state > p_input->vision_aeb_input->hmi_state)
            {
                ApplyFaeb(p_input, p_output);
            }
            else if (g_ebar.faeb_brake_hmi_warn_state < p_input->vision_aeb_input->hmi_state)
            {
                ApplyVaeb(p_input, p_output);
            }
            else
            {
                if (p_input->fusion_aeb_input->time_to_collision_ms < p_input->vision_aeb_input->time_to_collision_ms)
                {
                    ApplyFaeb(p_input, p_output);
                }
                else
                {
                    ApplyVaeb(p_input, p_output);
                }
            }
        }
    }
}

/**
 * \brief Applies arbitration logic based on camera degradation and radar status.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 * \return TRUE if failsafe logic was applied, FALSE if Camera is healthy.
 *
 * \requirements
 * \req{AEB_TechnicalSafetyConcept_DAS, SyRS_TSR_xxx} // To be updated 
 * \req{2121_SyERS_EBAR, 108}
 * \req{2121_SyERS_EBAR, 109}
 * \req{2121_SyERS_EBAR, 110}
 * \req{2121_SyERS_EBAR, 112}
 * \req{2121_SyERS_EBAR, 121}
 * \req{2121_SyERS_EBAR, 122}
 * \req{2121_SyERS_EBAR, 125}
 * \req{2121_SyERS_EBAR, 126}
 * \req{2121_SyERS_EBAR, 127}
 * \req{2121_SyERS_EBAR, 131}
 * \req{2121_SyERS_EBAR, 132}
 * \req{2121_SyERS_EBAR, 133}
 * \req{2121_SyERS_EBAR, 134}
 * \req{2121_SyERS_EBAR, 135}
 */
static bool_T ApplyCameraFailsafeLogic(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
{
    bool_T failsafe_applied = FALSE;
    enum EBAR_camera_degradation_status_E camera_status = p_input->sensor_status->fc_degradation_status;
    enum EBAR_radar_blockage_status_E radar_status = p_input->sensor_status->radar_blockage_status;

    if (((EBAR_CDS_FULLY_BLOCKED == camera_status)
      || (EBAR_CDS_PARTIALLY_BLOCKED == camera_status))
    &&  (EBAR_RDS_NORMAL == radar_status))
    {
        /* Camera is blocked. Force braking to OFF and forward only the F-AEB warning if present. */
        p_output->arbitration_result->decel_request_cmps2 = 0;
        p_output->arbitration_result->decel_state         = EBAR_BRS_OFF;
        p_output->arbitration_result->hmi_state           = g_ebar.faeb_brake_hmi_warn_state;
        p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
        
        if (EBAR_BHW_WARNING_OFF != g_ebar.faeb_brake_hmi_warn_state)
        {
            p_output->arbitration_result->arbitration_status = EBAR_AS_FAEB;
        }
        else
        {
            p_output->arbitration_result->arbitration_status = EBAR_AS_NONE;
        }
        g_ebar.faeb_is_set = FALSE;
        failsafe_applied = TRUE;
    }
    else if ((EBAR_CDS_NORMAL != camera_status) 
        &&   (EBAR_RDS_BLOCKED == radar_status))
    {
        /* Both sensors are compromised. Suppress all AEB actions. */
        p_output->arbitration_result->decel_request_cmps2 = 0;
        p_output->arbitration_result->decel_state         = EBAR_BRS_OFF;
        p_output->arbitration_result->hmi_state           = EBAR_BHW_WARNING_OFF;
        p_output->arbitration_result->arbitration_status  = EBAR_AS_NONE;
        p_output->arbitration_result->target_id           = U32_MAX;
        g_ebar.faeb_is_set = FALSE;
        failsafe_applied = TRUE;
    }
    else if ((EBAR_CDS_NORMAL == camera_status) 
        &&   (EBAR_RDS_BLOCKED == radar_status))
    {
        /* Camera is NORMAL and Radar is BLOCKED */

        ApplyVaeb(p_input, p_output);

       
        if (EBAR_BRS_OFF == p_input->vision_aeb_input->decel_state)
        {
            /* Force output physical deceleration request to exactly 0 cmps2 */
            p_output->arbitration_result->decel_request_cmps2 = 0;

      
            if (EBAR_BHW_WARNING_OFF == p_input->vision_aeb_input->hmi_state)
            {
                /* Force output Arbitration State to NONE */
                p_output->arbitration_result->arbitration_status = EBAR_AS_NONE;
                p_output->arbitration_result->target_id = U32_MAX;
            }
        }
        failsafe_applied = TRUE;
    }
    /* Can't reach 100% branch coverage, as it's already covered in above conditions */
    else if ((EBAR_CDS_DEGRADED == camera_status) 
        &&   (EBAR_RDS_NORMAL == radar_status))
    {
        /* Camera is degraded. Ignore V-AEB and forward internally processed F-AEB commands. */
        
        if ((EBAR_BRS_FULL_BRAKE == g_ebar.faeb_brake_request_state) 
        ||  (EBAR_BRS_PART_BRAKE == g_ebar.faeb_brake_request_state)
        ||  (EBAR_BRS_DBS_BRAKE == g_ebar.faeb_brake_request_state))
        {
            ApplyFaeb(p_input, p_output);
        }
        else if ((EBAR_BRS_OFF == g_ebar.faeb_brake_request_state)
        &&       ((EBAR_BHW_WARNING_AUDIO == g_ebar.faeb_brake_hmi_warn_state) 
            ||    (EBAR_BHW_WARNING_DISPLAY == g_ebar.faeb_brake_hmi_warn_state)))
        {
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR_BRS_OFF;
            p_output->arbitration_result->hmi_state           = p_input->fusion_aeb_input->hmi_state;
            p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
            p_output->arbitration_result->arbitration_status  = EBAR_AS_FAEB;
            
            g_ebar.faeb_is_set = FALSE;
        }
        else if (EBAR_BRS_PREFILL == g_ebar.faeb_brake_request_state)
        {
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR_BRS_PREFILL;
            p_output->arbitration_result->hmi_state           = p_input->fusion_aeb_input->hmi_state;
            p_output->arbitration_result->target_id           = p_input->fusion_aeb_input->target_id;
            p_output->arbitration_result->arbitration_status  = EBAR_AS_FAEB;
            
            g_ebar.faeb_is_set = FALSE;
        }
        else if ((EBAR_BRS_OFF == g_ebar.faeb_brake_request_state)
        &&       (EBAR_BHW_WARNING_OFF == g_ebar.faeb_brake_hmi_warn_state))
        {
            p_output->arbitration_result->decel_request_cmps2 = 0;
            p_output->arbitration_result->decel_state         = EBAR_BRS_OFF;
            p_output->arbitration_result->hmi_state           = EBAR_BHW_WARNING_OFF;
            p_output->arbitration_result->target_id           = U32_MAX;
            p_output->arbitration_result->arbitration_status  = EBAR_AS_NONE;
            
            g_ebar.faeb_is_set = FALSE;
        }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
        else 
        {   
            /* COVERAGE */
            /*<< Unreachable defensive fallback. It is not expected to get here >>*/
        }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
        failsafe_applied = TRUE; /* Logic is handled completely, skip normal arbitration */
    }
    else
    {
        /* Camera is healthy. Return FALSE to proceed with normal arbitration. */
        failsafe_applied = FALSE;
    }

    return failsafe_applied;
}

/**
 * \brief Emergency brake decision based on the fusion and vision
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
 * \req{2121_SyERS_EBAR, 84}
 * \req{2121_SyERS_EBAR, 86}
 * \req{2121_SyERS_EBAR, 87}
 * \req{2121_SyERS_EBAR, 123}
 */
static void EmergencyBrakingArbitrationDecision(const struct EBAR_input_S *p_input, const struct EBAR_output_S *p_output)
{
    enum ebar_decel_req decel_req;
    bool_T is_failsafe_applied;

    /* 1. Base setup: apply F-AEB limits as a baseline before failsafe or arbitration */
    ApplyFaebLimitations(p_input);

    /* 2. Check Failsafe Logic */
    is_failsafe_applied = ApplyCameraFailsafeLogic(p_input, p_output);
    
    if (TRUE == is_failsafe_applied)
    {
        /* Failsafe condition hit due to compromised sensor. exit arbitration. */
    }
    else
    {
        /* 3. Normal Arbitration (Camera is HEALTHY or bypassed failsafe) */
        decel_req = CompareEbarDecelReq(p_input);

        if((0 > g_ebar.faeb_brake_force_cmps2) && (0 == p_input->vision_aeb_input->decel_request_cmps2))
        {
            ApplyFaeb(p_input, p_output);
        }

        else if((0 == g_ebar.faeb_brake_force_cmps2) && (0 > p_input->vision_aeb_input->decel_request_cmps2))
        {
            ApplyVaeb(p_input, p_output);
        }

        /* Can't reach 100% condition coverage, as it's already covered in above conditions */
        else if((0 > g_ebar.faeb_brake_force_cmps2) && (0 > p_input->vision_aeb_input->decel_request_cmps2))
        {
            if(p_input->vision_aeb_input->decel_state == EBAR_BRS_FULL_BRAKE)
            {
                ApplyVaeb(p_input, p_output);
            }
            else
            {
                if (p_input->vision_aeb_input->decel_state == EBAR_BRS_PART_BRAKE)
                {
                    if((p_input->fusion_aeb_input->decel_state == EBAR_BRS_FULL_BRAKE) 
                    && (VAEB_SUBCEED_FAEB == decel_req))
                    {
                        ApplyFaeb(p_input, p_output);
                    }
                    else if (p_input->fusion_aeb_input->decel_state == EBAR_BRS_PART_BRAKE)
                    {
                        if (VAEB_EXCEED_FAEB == decel_req)
                        {
                            ApplyVaeb(p_input, p_output);
                        }
                        else if (VAEB_SUBCEED_FAEB == decel_req)
                        {
                            ApplyFaeb(p_input, p_output);
                        }
                        else
                        {
                            ApplyAebForNonAsilDecelStates(p_input, p_output, decel_req);
                        }
                    }
                    else
                    {
                        ApplyVaeb(p_input, p_output);
                    }
                }
                else
                {
                    ApplyAebForNonAsilDecelStates(p_input, p_output, decel_req);
                }
            }
        }

        else
        {
            if((EBAR_BRS_OFF         == g_ebar.faeb_brake_request_state)
            && (EBAR_BRS_OFF         == p_input->vision_aeb_input->decel_state)
            && (EBAR_BHW_WARNING_OFF == g_ebar.faeb_brake_hmi_warn_state)
            && (EBAR_BHW_WARNING_OFF == p_input->vision_aeb_input->hmi_state))
            {
                p_output->arbitration_result->arbitration_status = EBAR_AS_NONE;
                g_ebar.faeb_is_set                               = FALSE;
            }
            else
            {
                ApplyAebForNonAsilDecelStates(p_input, p_output, decel_req);
            }
        }
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

void EBAR_Init(void)
{
    /* Reset the worker configurations if were set. */
    g_ebar.config_is_set = FALSE;

    /* Reset the worker status and error */
    g_ebar.status = EBAR_SC_ERROR;
    g_ebar.error  = EBAR_EC_SETUP_INCOMPLETE;
    
    /* Reset the worker timestamp */
    g_ebar.timestamp_us = 0U;

    /* Initialize worker internal data related to FAEB */
    g_ebar.faeb_init_spd_val_cmps                  = 0U;
    g_ebar.faeb_is_set                             = FALSE;
    g_ebar.faeb_brake_force_cmps2                  = 0;
    g_ebar.faeb_brake_hmi_warn_state               = EBAR_BHW_WARNING_OFF;
    g_ebar.faeb_brake_request_state                = EBAR_BRS_OFF;
    g_ebar.faeb_init_timestamp_reseting_spd_red_us = 0U;
    g_ebar.is_faeb_spd_red_exceeding               = FALSE;    
}

void EBAR_GetConfig(struct EBAR_cfg_S *p_config)
{
    if (NULL != p_config)
    {
        if (TRUE == g_ebar.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_ebar.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XEBAR_ERRT(FALSE, ERRT_HIGH);
    }
}

bool_T EBAR_SetConfig(const struct EBAR_cfg_S *p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        /* Check if all config parameters are in the specified range. */
        if (TRUE == IsConfigValid(p_config))
        {
            g_ebar.config        = *p_config;
            g_ebar.config_is_set = TRUE;
            config_valid         = TRUE;
        }
    }
    else
    {
        XEBAR_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

void EBAR_Reset(void)
{
    if (TRUE == g_ebar.config_is_set)
    {
        g_ebar.update_count = 0U;

        g_ebar.status = EBAR_SC_STANDBY;
        g_ebar.error  = EBAR_EC_NONE;
    }
    else
    {
        g_ebar.status = EBAR_SC_ERROR;
        g_ebar.error  = EBAR_EC_CONFIG_INVALID;
    }
}

void EBAR_Update(const struct EBAR_input_S input, struct EBAR_output_S output)
{
    /* Set values of all output to 0 */
    InitializeOutput(&output);

    /* Set values of all debug data to 0 */
    InitializeDebugData(&g_ebar.dbg_data);

    if (EBAR_SC_STANDBY == g_ebar.status)
    {
        /* check all outputs */
        if (NULL != output.arbitration_result)
        {
            g_ebar.status = EBAR_SC_UPDATING;
            Process(&input, &output);
            ++g_ebar.update_count;
            g_ebar.status = EBAR_SC_STANDBY;
        }
        else
        {
            g_ebar.error  = EBAR_EC_OUTPUT_NULL;
            g_ebar.status = EBAR_SC_ERROR;
            XEBAR_ERRT(NULL != output.arbitration_result, ERRT_HIGH);
        }
    }
    else
    {
        /* keep old error code */
    }
}

enum EBAR_status_code_E EBAR_GetState(void)
{
    return g_ebar.status;
}

enum EBAR_error_code_E EBAR_GetError(void)
{
    enum EBAR_error_code_E ret_val = g_ebar.error;

    if (EBAR_SC_ERROR != g_ebar.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_ebar.error = EBAR_EC_NONE;
    }

    return ret_val;
}


void EBAR_GetDebugData(struct EBAR_dbg_data_S *p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        p_dbg_data->faeb_spd_reduction_val_cmps       = g_ebar.dbg_data.faeb_spd_reduction_val_cmps;
        p_dbg_data->internal_faeb_decel_request_cmps2 = g_ebar.dbg_data.internal_faeb_decel_request_cmps2;
        p_dbg_data->internal_faeb_hmi_state           = g_ebar.dbg_data.internal_faeb_hmi_state;
        p_dbg_data->internal_faeb_brake_request_state = g_ebar.dbg_data.internal_faeb_brake_request_state;
        p_dbg_data->is_faeb_dec_valid                 = g_ebar.dbg_data.is_faeb_dec_valid;
    }
    else
    {
        XEBAR_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * end of doxygen command ingroup
 * \}
 */
