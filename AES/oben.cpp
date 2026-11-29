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
 * \file oben.cpp
 * \ingroup OBEN
 * \brief OBEN public interface implementation
 *
 * Architect: Dominik Lenk
 * Owner: Jibin Thomas Mathew
 *
 */


 /******************************************************************************/
 /*                Inclusion of necessary DSTD headers                         */
 /******************************************************************************/
#include "dstdbool.h"

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "oben.h"
#include "oben_common.h"
#include "oben_object_enricher.h"
#ifdef XOBEN_DBG_ENABLE
#    include "oben_dbg.h"
#endif /* XOBEN_DBG_ENABLE */

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "casp_gen.h"
#include "casp_rat.h"
#include "casp_obj.h"
#include "mtli.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"
#include "errt.h"


/**
 * \addtogroup OBEN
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
 */
namespace
{
struct oben_data_S
{
    /**
     * full worker configuration
     */
    OBEN::full_cfg_S full_cfg;
#if (defined (XOBEN_DBG_ENABLE))
    /**
     * debug data
     */
    OBEN_dbg_data_S dbg_data;
#endif /* (defined (XOBEN_DBG_ENABLE)) */
#ifdef XOBEN_ENABLE_RUNTIME
    struct OBEN_runtime_info_S runtime;
#endif
    /**
     * last timestamp
     */
    u32 last_timestamp_us;
    /**
     * maximum time difference permitted between two given timestamps
     * This value is set to a constant value in oben_init().
     */
    u32 max_time_difference_us;
    /**
     * status of worker
     */
    enum CASP_status_code_E status;
    /**
     * error code of worker
     */
    enum CASP_error_code_E error;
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
     * flag indicating if last timestamp is valid
     */
    bool_T last_timestamp_valid;
    /**
     * flag indicating that startup is complete
     */
    bool_T is_startup_complete;
};
}

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
/**
 * \brief Internal data of the worker.
 */
static oben_data_S g_oben_data;


static OBEN::ObjectEnricher g_oben_object_enricher(g_oben_data.full_cfg);

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/
#if (defined (XOBEN_DBG_ENABLE))
OBEN_dbg_data_S* const OBEN::OBEN_dbg_data = &g_oben_data.dbg_data;
#endif /* (defined (XOBEN_DBG_ENABLE)) */

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

/**
 * \brief GetDefaultConfig returns the default configuration
 * \param[out] p_config: the default configuration
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 465}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void GetDefaultConfig(struct OBEN_cfg_S *p_config);

/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 511}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void SetOutputInvalid(const struct OBEN_output_S *p_output);
/**
 * \brief Checks if the input data is valid.
 *
 * \param[in]  input
 * \return data_is_valid
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 534}
 *
 * \verification
 * \vrevw
 * \vunit
 */

static bool_T CheckInputs(const OBEN_input_S *const input);

static bool_T CheckInputsTiming(const OBEN_input_S *const input);

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

/**
 * \brief Checks if the External AEB input data is not NULL and valid.
 * \param[in]  input
 * \return data_is_valid
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 534}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T CheckInputExtAeb(const OBEN_input_S *const input);
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/


/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

static void GetDefaultConfig(struct OBEN_cfg_S *p_config)
{
    const struct OBEN_cfg_S temp_cfg = OBEN_CFG_S_DEF;
    *p_config = temp_cfg;
}

static void SetOutputInvalid(const struct OBEN_output_S *p_output)
{
    if (NULL != p_output->dyn_obj_enrichment_list)
    {
        p_output->dyn_obj_enrichment_list->valid = FALSE;
    }
    if (NULL != p_output->obj_detection_range)
    {
        p_output->obj_detection_range->valid = FALSE;
    }
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    if (NULL != p_output->collision_target_info)
    {
        p_output->collision_target_info->valid = FALSE;
    }
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    if (NULL != p_output->ca_obj_enrichment_list)
    {
        p_output->ca_obj_enrichment_list->valid = FALSE;
    }
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
}

/**
 * \brief Set the default values for p_aeb_ess_input.
 *
 * \param[out] p_aeb_ess_input: the p_aeb_ess_input data
 *
 * \requirements
 * * \req{30180_SWReqSpec_ADSP_Rating, 500}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
static void GetDefaultfeedback(struct CASP_ext_aeb_ess_input_S *p_aeb_ess_input)
{
    (void)memset(p_aeb_ess_input, 0, sizeof(*p_aeb_ess_input));
    p_aeb_ess_input->aeb_state = CASP_AEBS_OFF;
    p_aeb_ess_input->aeb_target_id = 0U;
    p_aeb_ess_input->aeb_trigger_source = CASP_ATS_NA;
    p_aeb_ess_input->is_aeb_available = FALSE;
    p_aeb_ess_input->is_aeb_braking = FALSE;
    p_aeb_ess_input->is_aeb_warning = FALSE;
    p_aeb_ess_input->valid = TRUE;
}
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/

static bool_T CheckInputs(const OBEN_input_S *const input)
{
    bool_T data_is_valid = TRUE;

    /* if ALL input structs are valid */
    data_is_valid = input->dynamic_object_list->valid;
    data_is_valid = data_is_valid && (input->ego_lane_change->valid);
    data_is_valid = data_is_valid && (input->ego_path_gen->valid);
    data_is_valid = data_is_valid && (input->me4_ext_object_info_list->valid);
    data_is_valid = data_is_valid && (input->road_model->valid);
    data_is_valid = data_is_valid && (input->host_state_gen->valid);

    /* valid flag for construction area object is not checked together with other validity checks.
     * This is to decouple the constructiona area objects functionality from normal functions of OBEN */
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    if (!input->construction_area_objects->valid)
    {
        g_oben_object_enricher.ca_init();
    }
    else { /* Coverage */ }
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

#if (defined (XOBEN_DBG_ENABLE))
    g_oben_data.dbg_data.input.all_data_valid = data_is_valid;

    g_oben_data.dbg_data.input.timestamp_dyn_obj_list_us = input->dynamic_object_list->timestamp_us;
    g_oben_data.dbg_data.input.timestamp_ego_lane_change_us = input->ego_lane_change->timestamp_us;
    g_oben_data.dbg_data.input.timestamp_ego_path_us = input->ego_path_gen->timestamp_us;
    g_oben_data.dbg_data.input.timestamp_host_state_us = input->host_state_gen->timestamp_us;
    g_oben_data.dbg_data.input.timestamp_me_info_us = input->me4_ext_object_info_list->timestamp_us;
    g_oben_data.dbg_data.input.timestamp_road_model_us = input->road_model->timestamp_us;

#endif /* (defined (XOBEN_DBG_ENABLE)) */

    return data_is_valid;
}

/**
 * \brief Checks if the timestamps for the inputs are not too far apart
 * 
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 536}
 * 
 * \param[in] input OBEN input struct
 * \return TRUE if the inputs timing is correct, FALSE otherwise
*/
static bool_T CheckInputsTiming(const OBEN_input_S *const input)
{
    const u32 t1 = input->dynamic_object_list->timestamp_us;
    const u32 t2 = input->ego_lane_change->timestamp_us;
    const u32 t3 = input->ego_path_gen->timestamp_us;
    const u32 t4 = input->me4_ext_object_info_list->timestamp_us;
    const u32 t5 = input->road_model->timestamp_us;
    const u32 t6 = input->host_state_gen->timestamp_us;

    const u32 timestamp_diff_1_us = MTLI_MinDeltaU32(t1, t2);
    const u32 timestamp_diff_2_us = MTLI_MinDeltaU32(t1, t3);
    const u32 timestamp_diff_3_us = MTLI_MinDeltaU32(t1, t4);
    const u32 timestamp_diff_4_us = MTLI_MinDeltaU32(t1, t5);
    const u32 timestamp_diff_5_us = MTLI_MinDeltaU32(t1, t6);

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    const u32 t7 = input->construction_area_objects->timestamp_us;
    const u32 timestamp_diff_6_us = MTLI_MinDeltaU32(t1, t7);
    const bool_T ca_timing_is_valid = timestamp_diff_6_us <= g_oben_data.max_time_difference_us;
    if (FALSE == ca_timing_is_valid)
    {
        g_oben_object_enricher.ca_init();
    }
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

    bool_T timing_is_valid;

    timing_is_valid = timestamp_diff_1_us <= g_oben_data.max_time_difference_us;
    timing_is_valid = timing_is_valid && (timestamp_diff_2_us <= g_oben_data.max_time_difference_us);
    timing_is_valid = timing_is_valid && (timestamp_diff_3_us <= g_oben_data.max_time_difference_us);
    timing_is_valid = timing_is_valid && (timestamp_diff_4_us <= g_oben_data.max_time_difference_us);
    timing_is_valid = timing_is_valid && (timestamp_diff_5_us <= g_oben_data.max_time_difference_us);

    /* Timing validity check is not done here for Construction_area_objects.
     * This is to decouple the construction area objects functionality from normal use cases of OBEN */

    return timing_is_valid;
}

/**
* \brief Checks if the External AEB input data is not NULL and valid.
*
* \param[in]  input
* \return data_is_valid
*/
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
static bool_T CheckInputExtAeb(const OBEN_input_S *const input)
{
    return input->aeb_ess_input->valid;
}

static bool_T CheckInputTimingExtAeb(const OBEN_input_S *const input)
{   
    /* timestamps for inputs must not be too far apart*/
    const u32 t1 = input->dynamic_object_list->timestamp_us;
    const u32 t2 = input->aeb_ess_input->timestamp_us;
    const u32 timestamp_diff_1_us = MTLI_MinDeltaU32(t1, t2);
    return timestamp_diff_1_us <= g_oben_data.max_time_difference_us;
}
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/

/**
* \brief Clear the memory of the module output structure.
*
* \param[out] output
*/
static void PrepareOutput(const OBEN_output_S *const output)
{
    /* clear output */
    *output->dyn_obj_enrichment_list = CASP_dyn_obj_enrichment_list_S();
    output->dyn_obj_enrichment_list->cipv_id = U8_MAX;
    *output->obj_detection_range = CASP_object_detection_range_S();
    output->obj_detection_range->update_count = g_oben_data.update_count;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    *output->collision_target_info = CASP_collision_target_S();
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    *output->ca_obj_enrichment_list = CASP_ca_obj_enrichment_list_S();
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
#if (defined (XOBEN_DBG_ENABLE))
    g_oben_data.dbg_data = OBEN_dbg_data_S();
#endif /* (defined (XOBEN_DBG_ENABLE)) */
}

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
 * \req{30180_SWReqSpec_ADSP_Rating, 500}
 * \req{30180_SWReqSpec_ADSP_Rating, 501}
 * \req{30180_SWReqSpec_ADSP_Rating, 502}
 * \req{30180_SWReqSpec_ADSP_Rating, 504}
 * \req{30180_SWReqSpec_ADSP_Rating, 505}
 * \req{30180_SWReqSpec_ADSP_Rating, 517}
 * \req{30180_SWReqSpec_ADSP_Rating, 292}
 * \req{30180_SWReqSpec_ADSP_Rating, 293}
 * \req{30180_SWReqSpec_ADSP_Rating, 294}
 * \req{30180_SWReqSpec_ADSP_Rating, 296}
 * \req{30180_SWReqSpec_ADSP_Rating, 280}
 * \req{30180_SWReqSpec_ADSP_Rating, 281}
 * \req{30180_SWReqSpec_ADSP_Rating, 632}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void CalculateOutput(const struct OBEN_input_S *p_input,
                            struct OBEN_output_S *p_output)
{
    /* check if input data is valid */
    const bool_T input_valid = CheckInputs(p_input);        
    const bool_T timing_valid = CheckInputsTiming(p_input);
    if (FALSE == timing_valid)
    {
        g_oben_data.error = CASP_EC_INPUT_INVALID;
    }

    /* prepare output lane assignment list */
    PrepareOutput(p_output);

    if (input_valid)
    {
        const f32 radius_of_curvature_m = (p_input->host_state_gen->velocity_long_mps / (MTLI_AbsF32(p_input->host_state_gen->yaw_rate_degps * (MTLI_PI_F32/180.0F)) + MTLI_F32_EPSILON));
        g_oben_object_enricher.updateCurrPathROC(radius_of_curvature_m);
        g_oben_object_enricher.CalcEgoInCurveStatus(radius_of_curvature_m, g_oben_object_enricher.getPrevEgoInCurveStatus() , p_input->host_state_gen->yaw_rate_degps, p_input->host_state_gen->velocity_long_mps);
#ifdef XOBEN_ENABLE_RUNTIME
        ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_ENRICH_OBJECTS);
#endif
        g_oben_object_enricher.EnrichObjects(*p_input, *p_output);
#ifdef XOBEN_ENABLE_RUNTIME
        ZADSP_StopMeasurement(XRUTM_RUNTIME_OBEN_ENRICH_OBJECTS);
#endif
        p_output->dyn_obj_enrichment_list->timestamp_us = p_input->dynamic_object_list->timestamp_us;
        p_output->dyn_obj_enrichment_list->valid = TRUE;

        p_output->obj_detection_range->timestamp_us = p_input->dynamic_object_list->timestamp_us;
        p_output->obj_detection_range->valid = TRUE;

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
        p_output->ca_obj_enrichment_list->timestamp_us = p_input->construction_area_objects->timestamp_us;
        p_output->ca_obj_enrichment_list->valid = TRUE;
        p_output->ca_obj_enrichment_list->update_count = p_input->construction_area_objects->update_count;
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        const bool_T is_ext_aeb_valid = CheckInputExtAeb(p_input);
        const bool_T is_ext_aeb_timing_valid = CheckInputTimingExtAeb(p_input);
        if (FALSE == is_ext_aeb_timing_valid)
        {
            g_oben_data.error = CASP_EC_INPUT_INVALID;
        }
        if (is_ext_aeb_valid)
        {
#ifdef XOBEN_ENABLE_RUNTIME
            ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_COLLISION_TARGET_ENRICHMENT);
#endif
            g_oben_object_enricher.CollisionTargetEnrichment(*p_input, *p_output);
#ifdef XOBEN_ENABLE_RUNTIME
            ZADSP_StopMeasurement(XRUTM_RUNTIME_OBEN_COLLISION_TARGET_ENRICHMENT);
#endif
            p_output->collision_target_info->timestamp_us = p_input->aeb_ess_input->timestamp_us;
            p_output->collision_target_info->valid = TRUE;
        } 
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
       g_oben_object_enricher.updatePrevEgoInCurveStatus();
       g_oben_object_enricher.updatePrevPathROC(radius_of_curvature_m);
       g_oben_object_enricher.updatePrevYawRateDegps(p_input->host_state_gen->yaw_rate_degps);
       g_oben_object_enricher.DeleteEnrichInfos();

       /* Setting the max_num_object_enrichment for serl generation of CASP_dyn_obj_enrichment_list_S.*/
       p_output->dyn_obj_enrichment_list->max_num_object_enrichment = p_output->dyn_obj_enrichment_list->num_object_enrichment;
    }
    else
    {
        g_oben_data.error = CASP_EC_INPUT_INVALID;
        g_oben_object_enricher.init(g_oben_data.full_cfg);
    }

}

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code CASP_EC_INPUT_NULL is set.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 507}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void Process(const struct OBEN_input_S *p_input,
                    struct OBEN_output_S *p_output)
{
    struct OBEN_input_S loc_input;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct CASP_ext_aeb_ess_input_S default_aeb_ess_input;
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
    /* check all non feedback inputs */
    if (   (NULL != p_input->road_model)
        && ((NULL != p_input->ego_path_gen) || (!g_oben_data.is_startup_complete))
        && ((NULL != p_input->host_state_gen) || (!g_oben_data.is_startup_complete))
        && (NULL != p_input->ego_lane_change)
        && (NULL != p_input->dynamic_object_list)
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)        
        && (NULL != p_input->construction_area_objects)
#endif        
        && (NULL != p_input->me4_ext_object_info_list))
    {
        /* copy input to make it overrideable */
        loc_input = *p_input;

        /* check feedback signals */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        if ((NULL == p_input->aeb_ess_input))
        {
            /* Default Values for Feedback Signals */
            GetDefaultfeedback(&default_aeb_ess_input);
            loc_input.aeb_ess_input = &default_aeb_ess_input;
        }
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/

        if (   (NULL == p_input->host_state_gen)
            || (NULL == p_input->ego_path_gen))
        {
            p_output->dyn_obj_enrichment_list->valid = FALSE;
            p_output->obj_detection_range->valid = FALSE;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            p_output->ca_obj_enrichment_list->valid = FALSE;
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/
            g_oben_data.error = CASP_EC_OUTPUT_INVALID;    
        }
        else
        {
            CalculateOutput(&loc_input, p_output);
            g_oben_data.is_startup_complete = TRUE;
        }
    }
    else
    {
        g_oben_data.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of OBEN_Update() */
        XOBEN_ERRT(NULL != p_input->road_model, ERRT_HIGH);
        XOBEN_ERRT(NULL != p_input->ego_path_gen, ERRT_HIGH);
        XOBEN_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XOBEN_ERRT(NULL != p_input->ego_lane_change, ERRT_HIGH);
        XOBEN_ERRT(NULL != p_input->dynamic_object_list, ERRT_HIGH);
        XOBEN_ERRT(NULL != p_input->me4_ext_object_info_list, ERRT_HIGH);
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
        XOBEN_ERRT(NULL != p_input->construction_area_objects, ERRT_HIGH);
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 * \brief This function performs the complete reset of the module.
 *
 * All stored data is erased and set to a defined state. The configuration parameters are set to the default
 * configuration values. The default configuration can be changed by calling COMP_SetConfig() afterwards.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 449}
 * \req{30180_SWReqSpec_ADSP_Rating, 451}
 * \req{30180_SWReqSpec_ADSP_Rating, 452}
 * \req{30180_SWReqSpec_ADSP_Rating, 453}
 * \req{30180_SWReqSpec_ADSP_Rating, 454}
 * \req{30180_SWReqSpec_ADSP_Rating, 533}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void OBEN_Init(void)
{
    /* Reset config structures. */
    g_oben_data.full_cfg.var_cfg = NULL;
    (void)memset(&g_oben_data.full_cfg.cfg, 0, sizeof(g_oben_data.full_cfg.cfg));

    /* Reset that worker config was set. */
    g_oben_data.config_is_set = FALSE;
    g_oben_data.var_config_is_set = FALSE;
    g_oben_data.last_timestamp_valid = FALSE;
    g_oben_data.max_time_difference_us = 200000U;

    g_oben_data.status = CASP_SC_ERROR;
    g_oben_data.error = CASP_EC_SETUP_INCOMPLETE;

    g_oben_object_enricher.init(g_oben_data.full_cfg);
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    g_oben_object_enricher.ca_init();
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
}


/**
* \brief Sets the variant dependent configuration parameters of the worker.
*
* It is required to set this config type at first.
* It is required to set a valid variant config before the first call of OBEN_Update().
* It is required to call OBEN_Reset() after setting the worker configurations (regard comments at OBEN_Reset()).
*
* \param[in] p_config    Pointer to the configuration structure.
*
* \return TRUE if config was set successfully, FALSE if config points to NULL.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 449}
* \req{30180_SWReqSpec_ADSP_Rating, 457}
* \req{30180_SWReqSpec_ADSP_Rating, 458}
* \req{30180_SWReqSpec_ADSP_Rating, 459}
* \req{30180_SWReqSpec_ADSP_Rating, 460}
* \req{30180_SWReqSpec_ADSP_Rating, 461}
*
* \verification
* \vrevw
* \vunit
*/
bool_T OBEN_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_oben_data.full_cfg.var_cfg = p_config;
        g_oben_data.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XOBEN_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}


/**
 * \brief Get the configuration parameters of the worker.
 *
 * When no configuration parameters are set the default configuration parameters are returned.
 *
 * \param[out] p_config Pointer to the worker configuration structure.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 464}
 * \req{30180_SWReqSpec_ADSP_Rating, 465}
 * \req{30180_SWReqSpec_ADSP_Rating, 466}
 * \req{30180_SWReqSpec_ADSP_Rating, 467}
 * \req{30180_SWReqSpec_ADSP_Rating, 468}
 * \req{30180_SWReqSpec_ADSP_Rating, 469}
 * \req{30180_SWReqSpec_ADSP_Rating, 470}
 * \req{30180_SWReqSpec_ADSP_Rating, 471}
 * \req{30180_SWReqSpec_ADSP_Rating, 472}
 *
 * \verification
 * \vrevw
 * \vunit
 */

void OBEN_GetConfig(struct OBEN_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (TRUE == g_oben_data.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_oben_data.full_cfg.cfg;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XOBEN_ERRT(FALSE, ERRT_HIGH);
    }
}


/**
 * \brief Set the worker configuration.
 *
 * If this function is not called a default configuration is used that is set during the initialization of the worker.
 *
 * \return TRUE if config was set successfully, FALSE if one or more config values are inside the wrong range.
 * \param[in] p_config Pointer to worker configuration structure.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 464}
 * \req{30180_SWReqSpec_ADSP_Rating, 465}
 * \req{30180_SWReqSpec_ADSP_Rating, 466}
 * \req{30180_SWReqSpec_ADSP_Rating, 467}
 * \req{30180_SWReqSpec_ADSP_Rating, 468}
 * \req{30180_SWReqSpec_ADSP_Rating, 469}
 * \req{30180_SWReqSpec_ADSP_Rating, 470}
 * \req{30180_SWReqSpec_ADSP_Rating, 471}
 * \req{30180_SWReqSpec_ADSP_Rating, 472}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T OBEN_SetConfig(const struct OBEN_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        g_oben_data.full_cfg.cfg = *p_config;
        g_oben_data.config_is_set = TRUE;
        config_valid = TRUE;
    }
    /* else if is needed because otherwise deferencing of config in case of NULL possible */
    else
    {
        XOBEN_ERRT(NULL != p_config, ERRT_HIGH);
    }

    return config_valid;
}


/**
 * \brief This function performs the complete reset of the module.
 *
 * All stored data is erased and set to a defined state. Only the parameters that are accessible with SetConfig() keep
 * their value and aren't changed.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 449}
 * \req{30180_SWReqSpec_ADSP_Rating, 487}
 * \req{30180_SWReqSpec_ADSP_Rating, 488}
 * \req{30180_SWReqSpec_ADSP_Rating, 489}
 * \req{30180_SWReqSpec_ADSP_Rating, 490}
 * \req{30180_SWReqSpec_ADSP_Rating, 491}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void OBEN_Reset(void)
{
    /* Check if all worker configuration types are set. */
    if ((FALSE != g_oben_data.config_is_set) &&
        (FALSE != g_oben_data.var_config_is_set))
    {
        /* Reset all static variables that are not related to the worker configuration. */
        g_oben_object_enricher.init(g_oben_data.full_cfg);
        g_oben_object_enricher.resetObject();

        g_oben_data.is_startup_complete = FALSE;
        g_oben_data.update_count = 0U;

#if (defined (XOBEN_DBG_ENABLE))
        g_oben_data.dbg_data = OBEN_dbg_data_S();
#endif /* (defined (XOBEN_DBG_ENABLE)) */

        g_oben_data.status = CASP_SC_STANDBY;
        g_oben_data.error = CASP_EC_NONE;
    }
    else
    {
        g_oben_data.status = CASP_SC_ERROR;
        g_oben_data.error = CASP_EC_CONFIG_INVALID;
    }
}


/**
 * \brief Cyclic update function of the module.
 *
 * The user shall call this function every time that new results are expected (according to the input data).
 *
 * \param[in] input Input data for the worker
 * \param[in] output Output data of the worker
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 500}
 * \req{30180_SWReqSpec_ADSP_Rating, 501}
 * \req{30180_SWReqSpec_ADSP_Rating, 502}
 * \req{30180_SWReqSpec_ADSP_Rating, 503}
 * \req{30180_SWReqSpec_ADSP_Rating, 504}
 * \req{30180_SWReqSpec_ADSP_Rating, 505}
 * \req{30180_SWReqSpec_ADSP_Rating, 506}
 * \req{30180_SWReqSpec_ADSP_Rating, 507}
 * \req{30180_SWReqSpec_ADSP_Rating, 508}
 * \req{30180_SWReqSpec_ADSP_Rating, 509}
 * \req{30180_SWReqSpec_ADSP_Rating, 510}
 * \req{30180_SWReqSpec_ADSP_Rating, 511}
 * \req{30180_SWReqSpec_ADSP_Rating, 533}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void OBEN_Update(const struct OBEN_input_S input,
                 struct OBEN_output_S output)
{
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_UPDATE);
#endif
    /* invalidate all output */
    SetOutputInvalid(&output);

    if (CASP_SC_STANDBY == g_oben_data.status)
    {
        /* check output */
        if (   (NULL != output.dyn_obj_enrichment_list)
            && (NULL != output.obj_detection_range)
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            && (NULL != output.collision_target_info)
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            && (NULL != output.ca_obj_enrichment_list)
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
           )
        {
            g_oben_data.status = CASP_SC_UPDATING;
            
            Process(&input, &output);
            ++g_oben_data.update_count;

            if (CASP_SC_ERROR != g_oben_data.status)
            {
                g_oben_data.status = CASP_SC_STANDBY;
            }
        }
        else
        {
            g_oben_data.error = CASP_EC_OUTPUT_NULL;
            g_oben_data.status = CASP_SC_ERROR;
            XOBEN_ERRT(NULL != output.dyn_obj_enrichment_list, ERRT_HIGH);
            XOBEN_ERRT(NULL != output.obj_detection_range, ERRT_HIGH);
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            XOBEN_ERRT(NULL != output.collision_target_info, ERRT_HIGH);
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            XOBEN_ERRT(NULL != output.ca_obj_enrichment_list, ERRT_HIGH);
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
        }
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save off
#endif
    else if (CASP_SC_ERROR != g_oben_data.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_oben_data.error = CASP_EC_NOT_IN_STANDBY;
        g_oben_data.status = CASP_SC_ERROR;
    }
    else
    {
        /* keep old error code */
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save on
#endif

#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StopMeasurement(XRUTM_RUNTIME_OBEN_UPDATE);

    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_UPDATE_LANE_PROBABILITIES);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_DETERMINE_LANE_ASSIGNMENT_AND_STATUS);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_UPDATE_PATH_PROBABILITIES);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_DETERMINE_PATH_ASSIGNMENT);

    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_PERFORM_VLN);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_COMPUTE_LANE_WIDTH_AT_DETECT_END);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_CALCULATE_DISTANCE);
    ZADSP_StopMeasurementIfSuspended(XRUTM_RUNTIME_OBEN_COMPUTE_PROBABILITY);

    g_oben_data.runtime.update_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_UPDATE);
    g_oben_data.runtime.enrich_objects_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_ENRICH_OBJECTS);
    g_oben_data.runtime.collision_target_enrichment_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_COLLISION_TARGET_ENRICHMENT);

    g_oben_data.runtime.update_lane_probabilities_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_LANE_PROBABILITIES);
    g_oben_data.runtime.determine_lane_assignment_and_status_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_LANE_ASSIGNMENT_AND_STATUS);
    g_oben_data.runtime.update_path_probabilities_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_PATH_PROBABILITIES);
    g_oben_data.runtime.determine_path_assignment_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_PATH_ASSIGNMENT);

    g_oben_data.runtime.perform_vln_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_PERFORM_VLN);
    g_oben_data.runtime.compute_lane_width_at_detect_end_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_LANE_WIDTH_AT_DETECT_END);
    g_oben_data.runtime.calculate_distance_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_CALCULATE_DISTANCE);
    g_oben_data.runtime.compute_probability_us = ZADSP_GetMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_PROBABILITY);
#endif
}


/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 493}
 * \req{30180_SWReqSpec_ADSP_Rating, 495}
 * \req{30180_SWReqSpec_ADSP_Rating, 497}
 * \req{30180_SWReqSpec_ADSP_Rating, 498}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_status_code_E OBEN_GetState(void)
{
    return g_oben_data.status;
}


/**
 * \brief Get the worker error code.
 *
 * An error is returned only once. After the call of this function the error code is reset to CASP_EC_NONE. The error
 * code will only be unequal to CASP_EC_NONE if the same error happens again or another error occurs.
 *
 * \return The worker error code.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 493}
 * \req{30180_SWReqSpec_ADSP_Rating, 495}
 * \req{30180_SWReqSpec_ADSP_Rating, 497}
 * \req{30180_SWReqSpec_ADSP_Rating, 498}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_error_code_E OBEN_GetError(void)
{
    const enum CASP_error_code_E ret_val = g_oben_data.error;

    if (CASP_SC_ERROR != g_oben_data.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_oben_data.error = CASP_EC_NONE;
    }

    return ret_val;
}

#ifdef XOBEN_DBG_ENABLE
/**
 * \brief Get the worker debug information.
 *
 * \param[out] dbg_data Pointer to the worker debug data structure.
 */
void OBEN_GetDebugData(struct OBEN_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_oben_data.dbg_data;
    }
    else
    {
        XOBEN_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif

#ifdef XOBEN_ENABLE_RUNTIME
struct OBEN_runtime_info_S OBEN_GetRuntime(void)
{
    return g_oben_data.runtime;
}
#endif

/**
 * end of doxygen command ingroup
 * \}
 */
