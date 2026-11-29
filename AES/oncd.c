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
 * \file oncd.c
 * \ingroup ONCD
 * \brief ONCD public interface implementation
 *
 * Architect: Dominik Lenk
 * Owner: Philipp Hugger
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
#include "oncd.h"
#include "DADI_full_cfg_S.h"
#ifdef XONCD_DBG_ENABLE
#    include "oncd_dbg.h"
#endif /* XONCD_DBG_ENABLE */
#include "oncd_polynomial_operations.h"
#include "oncd_pedestrian_detection.h"
#include "oncd_loc.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "casp_obj.h"
#include "casp_gen.h"
#include "casp_mat.h"

#include "mtli.h"
#include "mtlisiconv.h"
#include "errt.h"
#include "mtlifloat.h"


/**
 * \addtogroup ONCD
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
#define MAX_TIME_DIFFERENCE_US        (f32)200000.0F     /* 200 milli seconds */
#define EPS                           (f32)0.0001F       /* Epsilon */
#define MAX_TIME_DIFF_INPUTS_US (200000U) /* max time difference between different inputs: 200 milliseconds */

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
struct eshil_search_info_S
{
    si16 x_cm;
    si16 y_cm;
    si16 host_overlap_perc;
    si16 host_lane_clearance_cm;
    si16 vehicle_abs_speed_10th_mps;
    u16  vehicle_ttc_100th_s;
    u8 obj_ind;
    u8 curr_obj_id;
    u8 prev_obj_id;
    enum CASP_clearance_side_E clearance_classification;
    enum CASP_classification_E vehicle_classification;
};
/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct oncd_data_S
{
    /**
     * worker configuration
     */
    struct ONCD_cfg_S config;
    /**
     * variant configuration pointer
     */
    const struct CASP_variant_cfg_S *p_variant_config;
    /**
     * vulnerable road user information
     */
    struct ONCD_vru_infos_S vru_infos;
    /**
     * eshil target information
     */
    struct eshil_search_info_S eshil_result;
#ifdef XONCD_DBG_ENABLE
    /**
     * debug data
     */
    struct ONCD_dbg_data_S dbg_data;
#endif
    /**
     * Place holder for storing the d parameter the previous left boundary polynomial
     */
    si16 left_boundary_old_cm;
    /**
     * Place holder for storing the d parameter the previous right boundary polynomial
     */
    si16 right_boundary_old_cm;
    /**
     * counter for holding the eshil target
     */
    si16 hold_eshil_trgt;
    /**
     * place holder for holding the  target speed
     */
    si16 stored_speed_cmps;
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
     * counter for holding the left adjacent vehicle
     */
    u8 hold_left_adjacent_veh;
    /**
     * counter for holding the right adjacent vehicle
     */
    u8 hold_right_adjacent_veh;
    /**
     * flag indicating if variant configuration is set or not
     */
    bool_T var_config_is_set;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;
    /**
     * flag indicating if left lane crossing is active
     */
    bool_T left_lane_crossing_active;
    /**
     * flag indicating if right lane crossing is active
     */
    bool_T right_lane_crossing_active;
    /**
     * flag indicating if left lane vehicle will collide or not
     */
    bool_T left_veh_will_collide;
    /**
     * flag indicating if right lane vehicle will collide or not
     */
    bool_T right_veh_will_collide;
    /**
     * flag indicating that startup is complete
     */
    bool_T is_startup_complete;
    /**
     * flag indicating that ca_obj_enrichment_list input is valid (valid flag and delta timestamp checks)
     */
    bool_T is_ca_input_valid;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 */
static struct oncd_data_S g_oncd_data;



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
static void GetDefaultConfig(struct ONCD_cfg_S *p_config);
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
static void SetOutputInvalid(const struct ONCD_output_S *p_output);


static u16 CheckForOncomingVehicles(const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                    const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
                                    struct CASP_oncoming_vehicle_info_S* oncoming_vehicle_info,
                                    const struct CASP_road_model_S* road_model,
                                    const bool_T isLeftLane
                                    );


static void CheckForCollision(const u16 llane_array_ind_obj,
                              const u16 rlane_array_ind_obj,
                              const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                              const struct CASP_road_model_S* road_model,
                              struct CASP_oncoming_vehicles_info_S* oncoming_vehicle_info);


static void GetLaneBoundaryCrossing(const struct CASP_road_model_S* road_model,
                                    bool_T *left_crossing,
                                    bool_T *right_crossing);

static void SetcollisionFlag(const u16 array_ind_obj,
                             const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                             const struct CASP_oncoming_vehicle_info_S* oncoming_vehicle_info,
                             const u8 hold_adjacent_veh,
                             bool_T *veh_will_collide);

static f32 CalculateMaxLateralOffset(const struct CASP_road_model_S* road_model);

static f32 EvaluatePoly(const f32 x_m, const struct MTLI_cubic_polynomial_f32_S* const polynomial);

static f32 CalculateDistance (const f32 x_obj, const f32 y_obj,
                             const struct MTLI_cubic_polynomial_f32_S* const poly);

static bool_T CheckEshilTargetRelevancy(const struct CASP_dynamic_object_S* obj,
                                        const struct CASP_dyn_obj_enrichment_S* obj_enr,
                                        const struct CASP_road_model_S* road_model,
                                        bool_T *close_to_left_boundary,
                                        bool_T *close_to_right_boundary
                                        );

static bool_T CheckEshilVicinityRegion(const struct CASP_dynamic_object_S* obj,
                                       const struct CASP_gen_dynamic_object_list_S* dynamic_object_list
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                       ,const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                      );

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
static bool_T CheckEshilStationaryTargetRelevancy(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                                    const struct CASP_road_model_S* road_model,
                                                    bool_T *close_to_left_boundary,
                                                    bool_T *close_to_right_boundary);

static bool_T CheckCAEshilVicinityRegion(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                         const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list,
                                         const struct CASP_gen_dynamic_object_list_S* dynamic_object_list);

static bool_T isCATargetOverlapValid(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                     const struct CASP_ego_path_gen_S* const ego_path,
                                     const struct CASP_road_model_S* const road_model,
                                     const struct CASP_host_state_base_S* host_state_gen,
                                     const bool_T* close_to_left_boundary,
                                     const bool_T* close_to_right_boundary,
                                     u8* ovlp_pct);
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

static f32 PerformVirtualEgoPath(struct MTLI_cubic_polynomial_f32_S* virtual_ego_path,
                                 const struct CASP_ego_path_gen_S* const ego_path,
                                 const struct CASP_road_model_S* const road_model,
                                 const f32 look_ahead_pos_m,
                                 const bool_T* close_to_left_boundary,
                                 const bool_T* close_to_right_boundary,
                                 const enum CASP_lane_id_E lane_assignment);

static si16 ComputeOverlap(const si16 trgt_dist_to_path_cm,
                                 const si16 target_width_cm,
                                 const si16 half_tube_width_cm );

static bool_T isTargetOverlapValid(const struct CASP_dynamic_object_S* obj,
                                   const struct CASP_dyn_obj_enrichment_S* obj_enr,
                                   const struct CASP_ego_path_gen_S* const ego_path,
                                   const struct CASP_road_model_S* const road_model,
                                   const struct CASP_host_state_base_S* host_state_gen,
                                   const bool_T* close_to_left_boundary,
                                   const bool_T* close_to_right_boundary,
                                   u8* ovlp_pct);

static void DetermineEshilTarget(const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                 const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                 const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list,
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                 const struct CASP_ego_path_gen_S* ego_path,
                                 const struct CASP_road_model_S* road_model,
                                 const struct CASP_host_state_base_S* host_state_gen,
                                 struct CASP_eshil_target_info_S* eshil_target_info
                                );

#ifdef XONCD_TEST_ENABLE
static void PrepareObjectsForTest( struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                    struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
                                    const struct CASP_road_model_S* road_model
                                  );
/**
 * \brief Conversion from u8 to boolean
 */
static INLINE bool_T isTrue(u8 val);
#endif


/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/**
* \brief Clear the memory of the module output structure. Set version ID, timestamp and update count.
* Increment internal update counter.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 501}
* \req{30180_SWReqSpec_ADSP_Rating, 502}
*
* \param[out] oncoming_vehicle_info     CASP Oncoming Vehicle Info
* \param[out] vru_lane_info          CASP Vulnerable rooad user lane info
* \param[in]  timestamp_us              timestamp in microseconds to be used for module output
*/
static void PrepareOncomingVehInfoForOutput(struct CASP_oncoming_vehicles_info_S* oncoming_vehicle_info,
                                            struct CASP_vru_lane_info_S* vru_lane_info,
                                            struct CASP_eshil_target_info_S* eshil_target_info,
                                            const u32 timestamp_us)
{
    (void)memset(oncoming_vehicle_info, 0, sizeof(*oncoming_vehicle_info));
    (void)memset(vru_lane_info, 0, sizeof(*vru_lane_info));
    (void)memset(eshil_target_info, 0, sizeof(*eshil_target_info));
    oncoming_vehicle_info->timestamp_us = timestamp_us;
    oncoming_vehicle_info->update_count = g_oncd_data.update_count;
    vru_lane_info->timestamp_us = timestamp_us;
    vru_lane_info->update_count = g_oncd_data.update_count;
    eshil_target_info->timestamp_us = timestamp_us;
    eshil_target_info->update_count = g_oncd_data.update_count;
}

/**
* \brief Get the default configuration parameters of the module.
*
* \param[in,out] p_config    Pointer to component configuration structure.
*/
static void GetDefaultConfig(struct ONCD_cfg_S *p_config)
{
    static const struct ONCD_cfg_S default_config = ONCD_CFG_S_DEF;
    *p_config = default_config;

#ifdef XONCD_TEST_ENABLE
    p_config->test_mode = TRUE;
#endif
}

/**
 * \brief Sets output to invalid.
 *
 * The valid flag of the output is set to FALSE if the output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 537}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void SetOutputInvalid(const struct ONCD_output_S *p_output)
{
    if (NULL != p_output->oncoming_vehicle_info)
    {
        p_output->oncoming_vehicle_info->valid = FALSE;
    }
    if (NULL != p_output->vru_lane_info)
    {
        p_output->vru_lane_info->valid = FALSE;
    }
    if (NULL != p_output->eshil_target_info)
    {
        p_output->eshil_target_info->valid = FALSE;
    }
}

/**
 * \brief Checks that the input data can be processed
 * \details Checks the valid flags of the inputs
 * \param[in] input Input data for the worker
 * \return TRUE if the given inputs are valid, FALSE otherwise
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 538}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T CheckInputs(const struct ONCD_input_S *const input)
{
    bool_T data_is_valid = TRUE;

    /* if ALL input structs are valid */
    data_is_valid = input->road_model->valid;
    data_is_valid = data_is_valid && (TRUE == input->ego_path_gen->valid);
    data_is_valid = data_is_valid && (TRUE == input->host_state_gen->valid);
    data_is_valid = data_is_valid && (TRUE == input->dynamic_object_list->valid);
    data_is_valid = data_is_valid && (TRUE == input->dyn_obj_enrichment_list->valid);

    return data_is_valid;
}

/**
 * \brief Checks if the timestamps for the inputs are not too far apart
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 536}
 *
 * \param[in] input ONCD input struct
 * \return TRUE if the inputs timing is correct, FALSE otherwise
*/
static bool_T CheckInputsTiming(const struct ONCD_input_S *const input)
{
    const u32 t1 = input->road_model->timestamp_us;
    const u32 t2 = input->ego_path_gen->timestamp_us;
    const u32 t3 = input->host_state_gen->timestamp_us;
    const u32 t4 = input->dynamic_object_list->timestamp_us;
    const u32 t5 = input->dyn_obj_enrichment_list->timestamp_us;

    const u32 timestamp_diff_1_us = MTLI_MinDeltaU32(t1, t2);
    const u32 timestamp_diff_2_us = MTLI_MinDeltaU32(t1, t3);
    const u32 timestamp_diff_3_us = MTLI_MinDeltaU32(t1, t4);
    const u32 timestamp_diff_4_us = MTLI_MinDeltaU32(t1, t5);

    bool_T timing_is_valid;

    /* timestamps for inputs must not be too far apart*/
    timing_is_valid = timestamp_diff_1_us <= MAX_TIME_DIFF_INPUTS_US;
    timing_is_valid = timing_is_valid && (timestamp_diff_2_us <= MAX_TIME_DIFF_INPUTS_US);
    timing_is_valid = timing_is_valid && (timestamp_diff_3_us <= MAX_TIME_DIFF_INPUTS_US);
    timing_is_valid = timing_is_valid && (timestamp_diff_4_us <= MAX_TIME_DIFF_INPUTS_US);

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    const u32 t6 = input->ca_obj_enrichment_list->timestamp_us;
    const u32 timestamp_diff_5_us = MTLI_MinDeltaU32(t1, t6);
    g_oncd_data.is_ca_input_valid = (input->ca_obj_enrichment_list->valid) && (timestamp_diff_5_us <= MAX_TIME_DIFF_INPUTS_US);
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

    return timing_is_valid;
}

/**
 * \brief Calculates the output of the worker.
 *
 * If an error occurs the error code is set to CASP_EC_INPUT_INVALID, CASP_EC_CRITICAL or CASP_EC_OUTPUT_INVALID and the
 * status code may change to CASP_SC_ERROR indicating a reset is required.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 500}
 * \req{30180_SWReqSpec_ADSP_Rating, 501}
 * \req{30180_SWReqSpec_ADSP_Rating, 502}
 * \req{30180_SWReqSpec_ADSP_Rating, 503}
 * \req{30180_SWReqSpec_ADSP_Rating, 504}
 * \req{30180_SWReqSpec_ADSP_Rating, 505}
 * \req{30180_SWReqSpec_ADSP_Rating, 537}
 * \req{30180_SWReqSpec_ADSP_Rating, 318}
 * \req{30180_SWReqSpec_ADSP_Rating, 331}
 * \req{30180_SWReqSpec_ADSP_Rating, 332}
 * \req{30180_SWReqSpec_ADSP_Rating, 354}
 * \req{30180_SWReqSpec_ADSP_Rating, 344}
 * \req{30180_SWReqSpec_ADSP_Rating, 345}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 * \verification
 * \vrevw
 * \vunit
 */
static void CalculateOutput(const struct ONCD_input_S *p_input,
                            const struct ONCD_output_S *p_output)
{
    /* local input needed for save testing in car */
    struct ONCD_input_S input_loc = *p_input;

    /* check if input data is valid */
    bool_T input_valid = CheckInputs(&input_loc);
    bool_T input_timing_valid = CheckInputsTiming(&input_loc);

    if (FALSE == input_timing_valid)
    {
        g_oncd_data.error = CASP_EC_INPUT_INVALID;
    }
    /* prepare output lane assignment list */
    PrepareOncomingVehInfoForOutput(p_output->oncoming_vehicle_info,
                                    p_output->vru_lane_info,
                                    p_output->eshil_target_info,
                                    input_loc.road_model->timestamp_us
                                    );
    if(TRUE == input_valid)
    {
        u16 llane_array_ind_obj;
        u16 rlane_array_ind_obj;
        struct ONCD_full_config_S full_config;

        full_config.calibration = &g_oncd_data.config;
        full_config.variant = g_oncd_data.p_variant_config;

#ifdef XONCD_TEST_ENABLE
        /* This part is only important for the test mode to guarantee safe testing */
        if (TRUE == isTrue(g_oncd_data.config.test_mode))
        {
            struct CASP_gen_dynamic_object_list_S test_dynamic_object_list = *input_loc.dynamic_object_list;
            struct CASP_dyn_obj_enrichment_list_S test_dyn_obj_enrichment_list = *input_loc.dyn_obj_enrichment_list;
            input_loc.dynamic_object_list = &test_dynamic_object_list;
            input_loc.dyn_obj_enrichment_list = &test_dyn_obj_enrichment_list;
            PrepareObjectsForTest( &test_dynamic_object_list,
                                    &test_dyn_obj_enrichment_list,
                                    input_loc.road_model
                                  );
        }
#endif
        /* Get Left Oncoming Vehicle Info */
        llane_array_ind_obj = CheckForOncomingVehicles( input_loc.dynamic_object_list,
                                                        input_loc.dyn_obj_enrichment_list,
                                                        &p_output->oncoming_vehicle_info->oncoming_left_lane,
                                                        input_loc.road_model,
                                                        TRUE
                                                      );
        /* Get Right Oncoming Vehicle Info */
        rlane_array_ind_obj = CheckForOncomingVehicles( input_loc.dynamic_object_list,
                                                        input_loc.dyn_obj_enrichment_list,
                                                        &p_output->oncoming_vehicle_info->oncoming_right_lane,
                                                        input_loc.road_model,
                                                        FALSE
                                                      );
        CheckForCollision(llane_array_ind_obj,
                          rlane_array_ind_obj,
                          input_loc.dynamic_object_list,
                          input_loc.road_model,
                          p_output->oncoming_vehicle_info
                         );
        ONCD_DetectVrus(&input_loc, &full_config, &g_oncd_data.vru_infos);

        ONCD_PopulateVruOutput(&g_oncd_data.vru_infos, p_output->vru_lane_info);

#ifdef XONCD_DBG_ENABLE
        ONCD_PopulateVruDbgOutput(&g_oncd_data.vru_infos, &input_loc, &full_config, &g_oncd_data.dbg_data);
#endif
        DetermineEshilTarget(input_loc.dynamic_object_list,
                                  input_loc.dyn_obj_enrichment_list,
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                  input_loc.ca_obj_enrichment_list,
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                  input_loc.ego_path_gen,
                                  input_loc.road_model,
                                  input_loc.host_state_gen,
                                  p_output->eshil_target_info
);

        p_output->oncoming_vehicle_info->valid = TRUE;
        p_output->vru_lane_info->valid = TRUE;
        p_output->eshil_target_info->valid = TRUE;
    }
    else
    {
        g_oncd_data.error = CASP_EC_INPUT_INVALID;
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
static void Process(const struct ONCD_input_S *p_input,
                    const struct ONCD_output_S *p_output)
{
    /* check all non feedback inputs */

    if (   (NULL != p_input->road_model)
        && ((NULL != p_input->ego_path_gen) || !g_oncd_data.is_startup_complete)
        && ((NULL != p_input->host_state_gen) || !g_oncd_data.is_startup_complete)
        && (NULL != p_input->dynamic_object_list)
        && (NULL != p_input->dyn_obj_enrichment_list)
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
        && (NULL != p_input->ca_obj_enrichment_list)
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
        )
    {
        if (   (NULL == p_input->host_state_gen)
            || (NULL == p_input->ego_path_gen))
        {
            p_output->oncoming_vehicle_info->valid = FALSE;
            p_output->vru_lane_info->valid = FALSE;
            p_output->eshil_target_info->valid = FALSE;
            g_oncd_data.error = CASP_EC_OUTPUT_INVALID;
        }
        else
        {
            CalculateOutput(p_input, p_output);
            g_oncd_data.is_startup_complete = TRUE;
        }
    }
    else
    {
        g_oncd_data.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of ONCD_Update() */
        XONCD_ERRT(NULL != p_input->road_model, ERRT_HIGH);
        XONCD_ERRT(NULL != p_input->ego_path_gen, ERRT_HIGH);
        XONCD_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XONCD_ERRT(NULL != p_input->dynamic_object_list, ERRT_HIGH);
        XONCD_ERRT(NULL != p_input->dyn_obj_enrichment_list, ERRT_HIGH);
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
        XONCD_ERRT(NULL != p_input->ca_obj_enrichment_list, ERRT_HIGH);
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
    }
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \brief This function sets the configuration of the worker to an initial state. It is required to set all configuration types
 * newly after the call of this function.
 *
 * It is required to call this function at first at startup.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 449}
 * \req{30180_SWReqSpec_ADSP_Rating, 451}
 * \req{30180_SWReqSpec_ADSP_Rating, 452}
 * \req{30180_SWReqSpec_ADSP_Rating, 453}
 * \req{30180_SWReqSpec_ADSP_Rating, 454}
 * \req{30180_SWReqSpec_ADSP_Rating, 537}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ONCD_Init(void)
{
    const struct ONCD_cfg_S zero_config = { 0 };

    /* Reset config structures. */
    g_oncd_data.p_variant_config = NULL;
    g_oncd_data.config = zero_config;

    /* Reset that worker config was set. */
    g_oncd_data.config_is_set = FALSE;
    g_oncd_data.var_config_is_set = FALSE;

    g_oncd_data.status = CASP_SC_ERROR;
    g_oncd_data.error = CASP_EC_SETUP_INCOMPLETE;
}

/**
* \brief Sets the variant dependent configuration parameters of the worker.
*
* It is required to set this config type at first.
* It is required to set a valid variant config before the first call of ONCD_Update().
* It is required to call ONCD_Reset() after setting the worker configurations (regard comments at ONCD_Reset()).
*
* \param[in] p_config    Pointer to the configuration structure.
*
* \return TRUE if config was set successfully, FALSE if config points to NULL.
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
bool_T ONCD_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_oncd_data.p_variant_config = p_config;
        g_oncd_data.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XONCD_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}


/**
* \brief Get the current set configuration parameters of the worker. If no valid config was set yet this function will return
* the default configuration parameters of the worker.
*
* \param[in,out] p_config    Pointer to component configuration structure.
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
void ONCD_GetConfig(struct ONCD_cfg_S* p_config)
{
    if (p_config != NULL)
    {
        if (FALSE != g_oncd_data.config_is_set)
        {
            *p_config = g_oncd_data.config;
        }
        else
        {
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XONCD_ERRT(FALSE, ERRT_HIGH);
    }
}


/**
* \brief Sets the worker configuration.
*
* It is required to call this interface after ONCD_SetVariantConfig() at startup.
* It is required to set a valid config before the first call of ONCD_Update().
* It is required to call ONCD_Reset() after setting the worker configurations (regard comments at ONCD_Reset()).
*
* \param[in] p_config    Pointer to component configuration structure.
*
* \return TRUE if the given config was set, FALSE if:
*         - one or more of the given configuration parameters are not in the specified range
*         - config points to NULL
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
bool_T ONCD_SetConfig(const struct ONCD_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (p_config != NULL)
    {

        g_oncd_data.config = *p_config;
        g_oncd_data.config_is_set = TRUE;
        ret_val = TRUE;

    }
    else
    {
        XONCD_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}


/**
 * \brief This function sets all worker internal variables to initial default values (except for variables related to the
 * different worker configuration types, the set configuration won't be changed).
 *
 * It is required to call this function at startup before the first call of ONCD_Update() or when the system shall be
 * reset.
 *
 * It is required that all worker configuration parameter types (volatile, non-volatile, variant) are set and valid
 * before the call of this function. If this function fails it will not be possible to call ONCD_Update().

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
void ONCD_Reset(void)
{
    /* Check if all worker configuration types are set. */
    if ((FALSE != g_oncd_data.var_config_is_set) &&
        (FALSE != g_oncd_data.config_is_set))
    {
        /* Reset all static variables that are not related to the worker configuration. */
#ifdef XONCD_DBG_ENABLE
        (void)memset(&g_oncd_data.dbg_data, 0, sizeof(g_oncd_data.dbg_data));
#endif

        g_oncd_data.update_count = 0;
        g_oncd_data.left_lane_crossing_active = FALSE;
        g_oncd_data.right_lane_crossing_active = FALSE;
        g_oncd_data.hold_left_adjacent_veh = 0;
        g_oncd_data.hold_right_adjacent_veh = 0;
        (void)memset(&g_oncd_data.vru_infos, 0, sizeof(g_oncd_data.vru_infos));
        g_oncd_data.left_boundary_old_cm = 0;
        g_oncd_data.right_boundary_old_cm = 0;
        g_oncd_data.left_veh_will_collide = FALSE;
        g_oncd_data.right_veh_will_collide = FALSE;
        g_oncd_data.is_startup_complete = FALSE;
        g_oncd_data.is_ca_input_valid = FALSE;
        g_oncd_data.hold_eshil_trgt = 0;
        g_oncd_data.stored_speed_cmps = 0;

        g_oncd_data.eshil_result.clearance_classification = CASP_CLR_INVALID;
        g_oncd_data.eshil_result.host_lane_clearance_cm = SI16_MAX;
        g_oncd_data.eshil_result.host_overlap_perc = SI16_MAX;
        g_oncd_data.eshil_result.curr_obj_id = U8_MAX;
        g_oncd_data.eshil_result.prev_obj_id = U8_MAX;
        g_oncd_data.eshil_result.obj_ind = U8_MAX;
        g_oncd_data.eshil_result.vehicle_abs_speed_10th_mps = SI16_MAX;
        g_oncd_data.eshil_result.vehicle_classification = CASP_C_UNKNOWN;
        g_oncd_data.eshil_result.vehicle_ttc_100th_s = U16_MAX;
        g_oncd_data.eshil_result.x_cm = SI16_MAX;
        g_oncd_data.eshil_result.y_cm = SI16_MAX;

        /* Set status and error code. */
        g_oncd_data.status = CASP_SC_STANDBY;
        g_oncd_data.error = CASP_EC_NONE;
    }
    else
    {
        g_oncd_data.status = CASP_SC_ERROR;
        g_oncd_data.error = CASP_EC_CONFIG_INVALID;
    }
}


/**
* \brief Update function of the worker. The output data is derived from the given input data.
*
* It is required to set all worker configuration types and to call ONCD_Reset() before the first call of this function.
* It is required that the worker is in state CASP_SC_STANDBY before the call of this function.
* It is required to call ONCD_GetState() and ONCD_GetError() afterwards to check if an error occurred during execution
* of the function.
* It is required to call ONCD_Reset() in case the worker goes into state CASP_SC_ERROR with error code
* CASP_EC_CRITICAL after the call of this function.
*
* \param[in]     input     Input data for the worker.
* \param[in,out] output    Output data of the worker.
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
* \req{30180_SWReqSpec_ADSP_Rating, 537}
*
* \verification
* \vrevw
* \vunit
*/
void ONCD_Update(const struct ONCD_input_S input,
                 struct ONCD_output_S output)
{
    /* invalidate all output */
    SetOutputInvalid(&output);

    if (CASP_SC_STANDBY == g_oncd_data.status)
    {
        /* check output */
        if (    (NULL != output.oncoming_vehicle_info)
             && (NULL != output.vru_lane_info)
             && (NULL != output.eshil_target_info)
           )
        {
            g_oncd_data.status = CASP_SC_UPDATING;

            Process(&input, &output);
            ++g_oncd_data.update_count;

            if (CASP_SC_ERROR != g_oncd_data.status)
            {
                g_oncd_data.status = CASP_SC_STANDBY;
            }
        }
        else
        {
            g_oncd_data.error = CASP_EC_OUTPUT_NULL;
            g_oncd_data.status = CASP_SC_ERROR;
            XONCD_ERRT(NULL != output.oncoming_vehicle_info, ERRT_HIGH);
            XONCD_ERRT(NULL != output.vru_lane_info,ERRT_HIGH);
            XONCD_ERRT(NULL != output.eshil_target_info, ERRT_HIGH);
        }
    }
    else if (CASP_SC_ERROR != g_oncd_data.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_oncd_data.error = CASP_EC_NOT_IN_STANDBY;
        g_oncd_data.status = CASP_SC_ERROR;
    }
    else
    {
        /* keep old error code */
    }
}

/**
* \brief Returns the current worker state.
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 493}
* \req{30180_SWReqSpec_ADSP_Rating, 495}
*
* \verification
* \vrevw
* \vunit
*/
enum CASP_status_code_E ONCD_GetState(void)
{
    return g_oncd_data.status;
}


/**
* \brief Returns the current worker error code.
*
* ATTENTION:
* - In case the returned code is CASP_EC_CRITICAL it is required to call ONCD_Reset() before further
*   processing with ONCD_Update() can be done!
* - In case the returned code is CASP_EC_NOT_IN_STANDBY the error code will be reset after the call of this function.
*   If the worker is still not in state CASP_SC_STANDBY after the next call of ONCD_Update() the error code
*   CASP_EC_NOT_IN_STANDBY will be set again.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 493}
* \req{30180_SWReqSpec_ADSP_Rating, 495}
*
* \verification
* \vrevw
* \vunit
*/
enum CASP_error_code_E ONCD_GetError(void)
{
    enum CASP_error_code_E ret_val = g_oncd_data.error;

    if (CASP_SC_ERROR != g_oncd_data.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_oncd_data.error = CASP_EC_NONE;
    }

    return ret_val;
}

#ifdef XONCD_DBG_ENABLE
/**
* \brief Get the worker debug information.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 497}
* \req{30180_SWReqSpec_ADSP_Rating, 498}
*
* \param[in, out] p_dbg_data    Pointer to the worker debug data structure.
*
* \verification
* \vrevw
*/
void ONCD_GetDebugData(struct ONCD_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_oncd_data.dbg_data;
    }
    else
    {
        XONCD_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif


#ifdef XONCD_TEST_ENABLE
/**
 * \brief Conversion from u8 to boolean
 */
static INLINE bool_T isTrue(u8 val)
{
   return (1U <= val);
}
/**
* \brief This function is for the test mode to guarantee safe testing
* \param[in] dynamic_object_list
* \param[in] dyn_obj_enrichment_list
* \param[in,out] road_model
*/
static void PrepareObjectsForTest( struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                    struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
                                    const struct CASP_road_model_S* road_model
                                  )
{
    u16 i = 0u;
    u16 width_cm = 400u;
    u8 num_objs = MTLI_MinU8(dynamic_object_list->num_objects, (u8)CASP_EMOD_MAX_NUM_OBJECTS);


    if ((CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_L].type)
        && (CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_R].type))
    {
        width_cm = MTLI_ConvFloorF32ToU16((road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d
            - road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d) * MTLI_M_TO_CM_F32);
    }

    if((width_cm >= (u16)SI16_MAX) || (width_cm <= (u16)0))
    {
        XONCD_ERRT(FALSE, ERRT_HIGH);
    }

    if (CASP_SIDE_RIGHT == road_model->driving_side)
    {
        /* Go through all objects in dynamic object list */
        for (i = 0u; i < num_objs; i++)
        {
            dynamic_object_list->objects[i].box.pos_with_covar_matrix.y_cm -= (si16)width_cm;
            if (dyn_obj_enrichment_list->object_enrichment[i].lane_assignment == CASP_LI_OUTSIDE_LEFT)
            {
                dyn_obj_enrichment_list->object_enrichment[i].lane_assignment = CASP_LI_LEFT;
            }
        }
    }
    else if (CASP_SIDE_LEFT == road_model->driving_side)
    {
        /* Go through all objects in dynamic object list */
        for (i = 0u; i < num_objs; i++)
        {
            dynamic_object_list->objects[i].box.pos_with_covar_matrix.y_cm += (si16)width_cm;
            if (dyn_obj_enrichment_list->object_enrichment[i].lane_assignment == CASP_LI_OUTSIDE_RIGHT)
            {
                dyn_obj_enrichment_list->object_enrichment[i].lane_assignment = CASP_LI_RIGHT;
            }
        }
    }
    else
    {
        /* do nothing */
    }

}
#endif

/**
* \brief Calculate the maximum lateral offset to the extended boundary.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 318}
* \req{30180_SWReqSpec_ADSP_Rating, 697}
* \req{30180_SWReqSpec_ADSP_Rating, 698}
* \req{30180_SWReqSpec_ADSP_Rating, 331}
* \req{30180_SWReqSpec_ADSP_Rating, 699}
* \req{30180_SWReqSpec_ADSP_Rating, 700}
* \req{30180_SWReqSpec_ADSP_Rating, 332}
* \req{30180_SWReqSpec_ADSP_Rating, 701}
* \req{30180_SWReqSpec_ADSP_Rating, 354}
* \req{30180_SWReqSpec_ADSP_Rating, 702}
*
* \param[in]  road_model
* \return     max_y_offset
*
*/
static f32 CalculateMaxLateralOffset(const struct CASP_road_model_S* road_model)
{
    f32 lane_width_m;
    /* Maximum lateral offset to extended boundary */
    f32 max_y_offset = 0.0f;

    if ((CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_L].type)
        && (CASP_BT_NONE != road_model->boundaries[CASP_BOUNDARY_IDX_R].type))
    {
        lane_width_m = road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d
            - road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d;
    }
    else
    {
        lane_width_m = g_oncd_data.config.min_lane_width_m;
    }

    lane_width_m = MTLI_MinF32(lane_width_m, g_oncd_data.config.max_lane_width_m);
    lane_width_m = MTLI_MaxF32(lane_width_m, g_oncd_data.config.min_lane_width_m);
    max_y_offset = lane_width_m * g_oncd_data.config.onc_obj_offs_ego_lane_fraction;
    return max_y_offset;
}

/**
* \brief Check if an oncoming vehicle is driving in adjacent lane.
*
* \param[in]  dynamic_object_list           information about objects
* \param[in]  dyn_obj_enrichment_list       enrichment list
* \param[in]  road_model                    road model information
* \param[out] oncoming_vehicle_info         oncoming vehicle output
* \return closest_oncoming_obj_ind          index of the closeset object in relevant lane
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 697}
* \req{30180_SWReqSpec_ADSP_Rating, 698}
* \req{30180_SWReqSpec_ADSP_Rating, 699}
* \req{30180_SWReqSpec_ADSP_Rating, 700}
* \req{30180_SWReqSpec_ADSP_Rating, 701}
* \req{30180_SWReqSpec_ADSP_Rating, 702}
*
* \verification
* \vrevw
* \vunit
*/

static u16 CheckForOncomingVehicles( const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                     const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
                                     struct CASP_oncoming_vehicle_info_S* oncoming_vehicle_info,
                                     const struct CASP_road_model_S* road_model,
                                     const bool_T isLeftLane
                                   )
{

    struct MTLI_cubic_polynomial_f32_S boundary_poly;
    si16 nearest_obj_x_pos_cm = SI16_MAX;
    si16 closest_oncoming_obj_y_pos_cm = SI16_MAX;
    u16 ttc_ms = U16_MAX;
    u16 closest_oncoming_obj_ind = U16_MAX;
    u16 i = 0U;
    u8 hold_adjacent_veh = 0U;
    u8 closest_oncoming_obj_id = U8_MAX;
    bool_T lane_crossing_active =  FALSE;
    bool_T oncoming_vehicle = FALSE;
    bool_T boundary_valid;
    enum CASP_lane_id_E lane;
    enum CASP_classification_E closest_oncoming_obj_class = CASP_C_UNKNOWN;

    if (TRUE == isLeftLane)
    {
        lane = CASP_LI_LEFT;
        boundary_poly = road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial;
        boundary_valid = road_model->boundaries[CASP_BOUNDARY_IDX_L].type != CASP_BT_NONE;
        lane_crossing_active = g_oncd_data.left_lane_crossing_active;
        hold_adjacent_veh = g_oncd_data.hold_left_adjacent_veh;
    }
    else
    {
        lane = CASP_LI_RIGHT;
        boundary_poly = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial;
        boundary_valid = road_model->boundaries[CASP_BOUNDARY_IDX_R].type != CASP_BT_NONE;
        lane_crossing_active = g_oncd_data.right_lane_crossing_active;
        hold_adjacent_veh = g_oncd_data.hold_right_adjacent_veh;
    }

    /* Go through all objects in dynamic object list */
    XONCD_ERRT(dynamic_object_list->num_objects <= (u8)CASP_EMOD_MAX_NUM_OBJECTS, ERRT_HIGH);
    for (i = 0; i < dynamic_object_list->num_objects; i++)
    {
        /* Get velocity of object and check if it is oncoming */
        si16 oncoming_velocity = -dynamic_object_list->objects[i].vel_with_covar_matrix.abs_x_cmps;

        if (oncoming_velocity >= g_oncd_data.config.min_vel_in_oncoming_dir_cmps)
        {
            /* Object id */
            u8 obj_id = dynamic_object_list->objects[i].track.id;

            /* Classification Info of the Object */

            enum CASP_classification_E obj_class =  dynamic_object_list->objects[i].classification_info.classification;

            /* Get position of object */
            si16 obj_x_pos_cm = dynamic_object_list->objects[i].box.pos_with_covar_matrix.x_cm;
            si16 obj_y_pos_cm = dynamic_object_list->objects[i].box.pos_with_covar_matrix.y_cm;

            enum CASP_lane_id_E lane_id = dyn_obj_enrichment_list->object_enrichment[i].lane_assignment;
            bool_T lateral_dist_small = FALSE;

            /* Check lateral velocity and x position of object */
            bool_T reasonable_x_pos = ((obj_x_pos_cm > 0)
                                 && ((f32)obj_x_pos_cm < (g_oncd_data.config.max_x_pos_object_m * MTLI_M_TO_CM_F32)));


            f32 boundary_y_m = (f32)U32_MAX;
            f32 max_y_offset = CalculateMaxLateralOffset(road_model);

            /* Get lane boundary at x position of object */
            if (TRUE == boundary_valid)
            {
                boundary_y_m = ONCD_EvaluateLaneBoundaryPoly(&boundary_poly, (f32)obj_x_pos_cm*MTLI_CM_TO_M_F32);
            }
            else
            {
                /* do nothing */
            }

            /* Check if objects lateral position is close to boundary */
            lateral_dist_small = (    (((f32)obj_y_pos_cm*MTLI_CM_TO_M_F32) > (boundary_y_m - max_y_offset))
                                    && (((f32)obj_y_pos_cm*MTLI_CM_TO_M_F32) < (boundary_y_m + max_y_offset))
                                    && ((obj_y_pos_cm > 0) == isLeftLane)
                                 );
            /* conditions to consider a oncoming vehicle as relevant:
               - is in relevant lane
               - is in ego lane and ego vehicle is currently crossing
               - is out of range, but close to boundary
            */
            if (   ((lane_id == lane) && (FALSE == lane_crossing_active))
                 ||((lane_id == CASP_LI_EGO) && (TRUE == lane_crossing_active))
                 ||(  ((lane_id == CASP_LI_OUT_OF_LONGI_DETECT_RNG) || (lane_id == CASP_LI_UNKNOWN))
                    && (TRUE == lateral_dist_small)))
            {

                /* Check if it is the nearest relevant oncoming object */
                if ((obj_x_pos_cm < nearest_obj_x_pos_cm) && (TRUE == reasonable_x_pos))
                {
                    closest_oncoming_obj_ind = i;
                    nearest_obj_x_pos_cm = obj_x_pos_cm;
                    closest_oncoming_obj_y_pos_cm = obj_y_pos_cm;
                    closest_oncoming_obj_id = obj_id;
                    closest_oncoming_obj_class = obj_class;
                    g_oncd_data.stored_speed_cmps = dynamic_object_list->objects[i].vel_with_covar_matrix.abs_x_cmps;
                    oncoming_vehicle = TRUE;
                }
                else
                {
                    /* Not nearest relevant object */
                }
             }
             else
             {
                 /* object not relevant */
             }

        }
        else
        {
           /* object not oncoming */
        }
    }

    /* Set result to output struct */
    if (TRUE == oncoming_vehicle)
    {
        si16 offset_rear_axle_front_bump_cm =
            (si16)g_oncd_data.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm
            + (si16)g_oncd_data.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm;
        /* Calculate time to collision */
        /* need to change according to the ref point */
        u16 dist_cm = (u16)MTLI_MaxSi16(nearest_obj_x_pos_cm - offset_rear_axle_front_bump_cm, 0);
        u16 rel_vel_cmps =
            MTLI_AbsSi16(dynamic_object_list->objects[closest_oncoming_obj_ind].vel_with_covar_matrix.rel_x_cmps);

        if (0U == rel_vel_cmps)
        {
            XONCD_ERRT(FALSE, ERRT_HIGH);
        }
        else
        {
            ttc_ms = MTLI_MulDivSatU16(dist_cm, 1000U, rel_vel_cmps);
        }

        oncoming_vehicle_info->oncoming_vehicle_ttc_ms = ttc_ms;

        if (ttc_ms <= g_oncd_data.config.max_precontrol_ttc_ms)
        {
           hold_adjacent_veh = g_oncd_data.config.num_cycles_hold_adjacent;
        }
        else
        {
            /* do noting */
        }

#ifdef XONCD_DBG_ENABLE

        /* to do :  change type si16 to u16 */
        if (CASP_LI_LEFT == dyn_obj_enrichment_list->object_enrichment[closest_oncoming_obj_ind].lane_assignment)
        {
            g_oncd_data.dbg_data.left_lane.array_ind = closest_oncoming_obj_ind;
            g_oncd_data.dbg_data.left_lane.ttc_ms = (si16)MTLI_LimU16(ttc_ms, 0U, SI16_MAX);
        }
        else if (CASP_LI_EGO == dyn_obj_enrichment_list->object_enrichment[closest_oncoming_obj_ind].lane_assignment)
        {
            g_oncd_data.dbg_data.ego_lane.array_ind = closest_oncoming_obj_ind;
            g_oncd_data.dbg_data.ego_lane.ttc_ms = (si16)MTLI_LimU16(ttc_ms, 0U, SI16_MAX);
        }
        else if (CASP_LI_RIGHT == dyn_obj_enrichment_list->object_enrichment[closest_oncoming_obj_ind].lane_assignment)
        {
            g_oncd_data.dbg_data.right_lane.array_ind = closest_oncoming_obj_ind;
            g_oncd_data.dbg_data.right_lane.ttc_ms = (si16)MTLI_LimU16(ttc_ms, 0U, SI16_MAX);
        }
        else
        {
            /* should not reach here */
        }
        if (CASP_LI_LEFT == lane)
        {
            if (TRUE == boundary_valid)
            {
                g_oncd_data.dbg_data.left_lane.y_pos_bound_cm = (si16)MTLI_M_TO_CM_F32 *
                    (si16)ONCD_EvaluateLaneBoundaryPoly(&boundary_poly,
                    (f32)dynamic_object_list->objects[i].box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);
            }
            else
            {
                g_oncd_data.dbg_data.left_lane.y_pos_bound_cm = SI16_MAX;
            }
        }
        else
        {
            if (TRUE == boundary_valid)
            {
                g_oncd_data.dbg_data.right_lane.y_pos_bound_cm = (si16)MTLI_M_TO_CM_F32 *
                   (si16)ONCD_EvaluateLaneBoundaryPoly(&boundary_poly,
                   (f32)dynamic_object_list->objects[i].box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);
            }
            else
            {
                g_oncd_data.dbg_data.right_lane.y_pos_bound_cm = SI16_MAX;
            }
        }
#endif

    }
    else if (hold_adjacent_veh > 0U)
    {
        hold_adjacent_veh--;
    }
    else
    {
        /* reset TTC if no oncoming vehicle and debounce expired */
        oncoming_vehicle_info->oncoming_vehicle_ttc_ms = 0;
    }


    if (hold_adjacent_veh > 0U)
    {
        oncoming_vehicle_info->oncoming_veh_in_adjacent_lane = TRUE;
        oncoming_vehicle_info->oncoming_vehicle_abs_speed_cmps = g_oncd_data.stored_speed_cmps;
        oncoming_vehicle_info->y_pos_for_oncoming_vehicle_cm = closest_oncoming_obj_y_pos_cm;
        oncoming_vehicle_info->id_oncoming_veh = closest_oncoming_obj_id;
        oncoming_vehicle_info->vehicle_classification = closest_oncoming_obj_class;
    }
    else
    {
        oncoming_vehicle_info->oncoming_veh_in_adjacent_lane = FALSE;
        oncoming_vehicle_info->oncoming_vehicle_abs_speed_cmps = 0;
        oncoming_vehicle_info->y_pos_for_oncoming_vehicle_cm = 0;
        oncoming_vehicle_info->id_oncoming_veh = U8_MAX;
        oncoming_vehicle_info->vehicle_classification = CASP_C_UNKNOWN;
    }

    if (CASP_LI_LEFT == lane)
    {
        g_oncd_data.hold_left_adjacent_veh = hold_adjacent_veh;
    }
    else
    {
        g_oncd_data.hold_right_adjacent_veh = hold_adjacent_veh;
    }
    return closest_oncoming_obj_ind;
}


/**
* \brief Check if ego vehicle will cross the center lane and collide with oncoming vehicle.
*
* \param[in]  array_ind_obj                 index of relevant object
* \param[in]  dynamic_object_list           information about objects
* \param[in]  road_model                    road model information
* \param[out] oncoming_vehicle_info         oncoming vehicle output
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 703}
* \req{30180_SWReqSpec_ADSP_Rating, 704}
* \req{30180_SWReqSpec_ADSP_Rating, 705}
* \req{30180_SWReqSpec_ADSP_Rating, 706}
*
* \verification
* \vrevw
* \vunit
*/
static void CheckForCollision( const u16 llane_array_ind_obj,
                               const u16 rlane_array_ind_obj,
                               const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                               const struct CASP_road_model_S* road_model,
                               struct CASP_oncoming_vehicles_info_S* oncoming_vehicle_info
                             )
{
    bool_T left_crossing = FALSE;
    bool_T right_crossing = FALSE;
    /* Check if ego vehicle will cross the center line */
    GetLaneBoundaryCrossing(road_model, &left_crossing, &right_crossing);

#ifdef XONCD_DBG_ENABLE
    g_oncd_data.dbg_data.center_line_crossing_active = left_crossing || right_crossing;
#endif

    if (left_crossing && (U16_MAX != llane_array_ind_obj))
    {
        /* Check if ego vehicle would collide with a left oncoming vehicle */
        SetcollisionFlag(llane_array_ind_obj, dynamic_object_list,
                         &oncoming_vehicle_info->oncoming_left_lane,
                         g_oncd_data.hold_left_adjacent_veh,
                         &g_oncd_data.left_veh_will_collide);
        XONCD_ERRT(llane_array_ind_obj < (u8)CASP_EMOD_MAX_NUM_OBJECTS, ERRT_ASSERT);
    }
    else
    {
        g_oncd_data.left_veh_will_collide = FALSE;
    }
    if (right_crossing && (U16_MAX != rlane_array_ind_obj))
    {
        /* Check if ego vehicle would collide with a right oncoming vehicle */
        SetcollisionFlag(rlane_array_ind_obj, dynamic_object_list,
                         &oncoming_vehicle_info->oncoming_right_lane,
                         g_oncd_data.hold_right_adjacent_veh,
                         &g_oncd_data.right_veh_will_collide);
        XONCD_ERRT(rlane_array_ind_obj < (u8)CASP_EMOD_MAX_NUM_OBJECTS, ERRT_ASSERT);
    }
    else
    {
        g_oncd_data.right_veh_will_collide = FALSE;
    }
    oncoming_vehicle_info->oncoming_left_lane.oncoming_vehicle_will_colide =  g_oncd_data.left_veh_will_collide;
    oncoming_vehicle_info->oncoming_right_lane.oncoming_vehicle_will_colide =  g_oncd_data.right_veh_will_collide;
}

/**
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 333}
* \req{30180_SWReqSpec_ADSP_Rating, 703}
* \req{30180_SWReqSpec_ADSP_Rating, 704}
* \req{30180_SWReqSpec_ADSP_Rating, 334}
* \req{30180_SWReqSpec_ADSP_Rating, 705}
* \req{30180_SWReqSpec_ADSP_Rating, 706}
*
*/
static void SetcollisionFlag(const u16 array_ind_obj,
                             const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                             const struct CASP_oncoming_vehicle_info_S* oncoming_vehicle_info,
                             const u8 hold_adjacent_veh,
                             bool_T *veh_will_collide)
{
    if (TRUE == oncoming_vehicle_info->oncoming_veh_in_adjacent_lane)
    {
        /* Check if vehicle in adjacent lane detected in this cycle */
        if (g_oncd_data.config.num_cycles_hold_adjacent == hold_adjacent_veh)
        {
            /* Calculate time to collision */
            /* need to do change it according to the ref point */
            u16 dist_cm =
                    (u16)dynamic_object_list->objects[array_ind_obj].box.pos_with_covar_matrix.x_cm;
            u16 rel_vel_cmps =
                MTLI_AbsSi16(dynamic_object_list->objects[array_ind_obj].vel_with_covar_matrix.rel_x_cmps);

            u16 ttc_ms = U16_MAX;

            if (0U == rel_vel_cmps)
            {
                XONCD_ERRT(FALSE, ERRT_HIGH);
            }
            else
            {
                ttc_ms = MTLI_MulDivSatU16(dist_cm, 1000U, rel_vel_cmps);
            }

            /* Check if ego vehicle would collide within defined time */
            *veh_will_collide = (ttc_ms <= g_oncd_data.config.max_ttc_ms);
        }
        else
        {
            /* vehicle in adjacent lane was not detected in this cycle,
               but set same result as before due to hold functionality */
        }
    }
    else
    {
       *veh_will_collide = FALSE;
    }
}


/**
* \brief Check if ego vehicle will cross the center lane and if so, get the crossing position.
* Precondition: New timestamp > old timestamp
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 318}
* \req{30180_SWReqSpec_ADSP_Rating, 697}
* \req{30180_SWReqSpec_ADSP_Rating, 698}
* \req{30180_SWReqSpec_ADSP_Rating, 331}
* \req{30180_SWReqSpec_ADSP_Rating, 699}
* \req{30180_SWReqSpec_ADSP_Rating, 700}
* \req{30180_SWReqSpec_ADSP_Rating, 332}
* \req{30180_SWReqSpec_ADSP_Rating, 701}
* \req{30180_SWReqSpec_ADSP_Rating, 354}
* \req{30180_SWReqSpec_ADSP_Rating, 702}
*
* \param[in]  road_model
* \return crossing
*/

static void GetLaneBoundaryCrossing(const struct CASP_road_model_S* road_model,
                                    bool_T *left_crossing,
                                    bool_T *right_crossing)
{
    si16 left_delta_y_cm = 0;
    si16 right_delta_y_cm = 0;

    /* Get relevant lane_distance to ego vehicle */

    bool_T left_lane_bndry_valid = road_model->boundaries[CASP_BOUNDARY_IDX_L].type != CASP_BT_NONE;
    bool_T right_lane_bndry_valid = road_model->boundaries[CASP_BOUNDARY_IDX_R].type != CASP_BT_NONE;
    si16 left_boundary_cm = MTLI_ConvRoundF32ToSi16(road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d * 100.0F);
    si16 right_boundary_cm = MTLI_ConvRoundF32ToSi16(road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d * 100.0F);

    if ((TRUE == left_lane_bndry_valid) && (TRUE == right_lane_bndry_valid))
    {
        /* delta distance to lane */
        left_delta_y_cm  = left_boundary_cm - g_oncd_data.left_boundary_old_cm;
        right_delta_y_cm = right_boundary_cm - g_oncd_data.right_boundary_old_cm;
        /* check for lane jump only lane jump to left */
        if (    (left_delta_y_cm > g_oncd_data.config.delta_y_lane_jump_cm)
             || (TRUE == g_oncd_data.left_lane_crossing_active)
           )
        {
            /* check if still changing the lane */
            if (    (right_boundary_cm < ((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2))
                 && (left_boundary_cm >((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2))
               )
            {
                /* reset lane changing flag */
                g_oncd_data.left_lane_crossing_active = FALSE;
            }
            else if (left_delta_y_cm < -g_oncd_data.config.delta_y_lane_jump_cm)
            {
                /* Primary lane is ego lane again */
                g_oncd_data.left_lane_crossing_active = FALSE;
                *left_crossing = TRUE;
            }
            else
            {
                /* ego vehicle changed the lane */
                g_oncd_data.left_lane_crossing_active = TRUE;
                *left_crossing = TRUE;
            }

        }
        /* right_delta_y_cm is negative if lane jump to right*/
        else if (( right_delta_y_cm < -g_oncd_data.config.delta_y_lane_jump_cm)
                  || (TRUE == g_oncd_data.right_lane_crossing_active))
        {
            if (    (left_boundary_cm > (-(si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2))
                 && (right_boundary_cm < ((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2))
               )
            {
                /* reset lane changing flag */
                g_oncd_data.right_lane_crossing_active = FALSE;
            }
            else if (right_delta_y_cm > g_oncd_data.config.delta_y_lane_jump_cm)
            {
                /* Primary lane is ego lane again */
                g_oncd_data.right_lane_crossing_active = FALSE;
                *right_crossing = TRUE;
            }
            else
            {
                /* ego vehicle changed the lane */
                g_oncd_data.right_lane_crossing_active = TRUE;
                *right_crossing = TRUE;
            }
        }
        else
        {
            /* ego vehicle did not change the lane */

            /* check if edge crosses left boundary */
            if (left_boundary_cm <= (((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2)
                                           + (si16)g_oncd_data.config.dist_to_bound_offset_cm))
            {
                *left_crossing = TRUE;
            }
            /* check if edge crosses right boundary */
            else if (right_boundary_cm >= (-((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2) -
                                           (si16)g_oncd_data.config.dist_to_bound_offset_cm))
            {
                *right_crossing = TRUE;
            }
            else
            {
                /* COVERAGE */
            }
        }
        /* Store data for next cycle */
        g_oncd_data.left_boundary_old_cm = left_boundary_cm;
        g_oncd_data.right_boundary_old_cm = right_boundary_cm;
    }
}

/**
* \brief Check if  the  object is  a relevant ESHIL target.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 715}
* \req{30180_SWReqSpec_ADSP_Rating, 716}
* \req{30180_SWReqSpec_ADSP_Rating, 973}
* \req{30180_SWReqSpec_ADSP_Rating, 718}
* \req{30180_SWReqSpec_ADSP_Rating, 719}
* \req{30180_SWReqSpec_ADSP_Rating, 720}

*
* \param[in]  dynamic object
* \param[in]  dynamic enricher object
* \return relev_eshil_trgt
*/


static bool_T CheckEshilTargetRelevancy(const struct CASP_dynamic_object_S* obj,
                                        const struct CASP_dyn_obj_enrichment_S* obj_enr,
                                        const struct CASP_road_model_S* road_model,
                                        bool_T *close_to_left_boundary,
                                        bool_T *close_to_right_boundary)
{
    bool_T  relev_eshil_trgt = FALSE;
    f32 delay_offset_ms = 30.0F; /* May be remove after the ttc config param is tuned */
    const bool_T ttc_relevancy = (obj_enr->time_to_collision_s * MTLI_SEC_TO_MSEC_F32) <= ((f32)g_oncd_data.config.eshil_cfg.min_ttc_ms + delay_offset_ms);
    const bool_T is_vru = (    (CASP_C_PEDESTRIAN == obj->classification_info.classification)
                            || (CASP_C_BICYCLE == obj->classification_info.classification));

    if (ttc_relevancy)
    {
        enum CASP_lane_id_E shil_obj_lane_id = obj_enr->lane_assignment;
        const f32 max_y_offset = 0.8F; /* change to config */
        const f32 left_boundary_y_m = ONCD_EvaluateLaneBoundaryPoly(&road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial,
                                                                    (f32)obj->box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);
        const f32 right_boundary_y_m = ONCD_EvaluateLaneBoundaryPoly(&road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial,
                                                                     (f32)obj->box.pos_with_covar_matrix.x_cm * MTLI_CM_TO_M_F32);

        *close_to_left_boundary =       (((f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32) > (left_boundary_y_m - max_y_offset))
                                      &&(((f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32) < (left_boundary_y_m + max_y_offset));

        *close_to_right_boundary =      (((f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32) > (right_boundary_y_m - max_y_offset))
                                      &&(((f32)obj->box.pos_with_covar_matrix.y_cm * MTLI_CM_TO_M_F32) < (right_boundary_y_m + max_y_offset));

        const bool_T close_to_lane_boundary = (*close_to_left_boundary || *close_to_right_boundary);

        if (    (CASP_LI_LEFT == shil_obj_lane_id)
             || (CASP_LI_RIGHT == shil_obj_lane_id)
             || (CASP_LI_EGO == shil_obj_lane_id)
             || ((CASP_LI_UNKNOWN == shil_obj_lane_id) && close_to_lane_boundary)
           )
        {
            if (is_vru)
            {
                const si16 angle_threshold_deg_begin = (si16)g_oncd_data.config.eshil_cfg.trgt_abs_rel_angle_max_th_deg;
                const si16 angle_threshold_deg_end = 180 - (si16)g_oncd_data.config.eshil_cfg.trgt_abs_rel_angle_max_th_deg;
                const f32 obj_angle_rad = (f32)obj->box.orientation_mrad * MTLI_MRAD_TO_RAD_F32;
                const si16 obj_angle = MTLI_ConvRoundF32ToSi16(MTLI_AbsF32(obj_angle_rad) * 180.0F * MTLI_INV_PI_F32);

                relev_eshil_trgt = (obj_angle < angle_threshold_deg_begin) || (obj_angle > angle_threshold_deg_end);
            }
            else
            {
                const si16 abs_x_speed_cmps_thres = 85; /*corresponds to 3 kph */
                /*consider dynamic objects with speed less than 3 kph to be relevant eshil target*/
                relev_eshil_trgt = (CASP_MT_STATIONARY == obj->motion_type) || (CASP_MT_DYNAMIC_NOW_STATIC == obj->motion_type)
                                || ((CASP_MT_DYNAMIC == obj->motion_type) && (obj->vel_with_covar_matrix.abs_x_cmps <= abs_x_speed_cmps_thres)); 
            }
        }
        else
        {
            /* Not the Relevant lane */
        }
    }
    else
    {
        /* Not TTC relevant*/
    }
    return relev_eshil_trgt;
}

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
static bool_T CheckEshilStationaryTargetRelevancy(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                                  const struct CASP_road_model_S* road_model,
                                                  bool_T *close_to_left_boundary,
                                                  bool_T *close_to_right_boundary)
{
    bool_T  relev_eshil_trgt = FALSE;
    f32 delay_offset_ms = 30.0F; /* May be remove after the ttc config param is tuned */
    const bool_T ttc_relevancy = (ca_obj_enr->time_to_collision_s * MTLI_SEC_TO_MSEC_F32) <= ((f32)g_oncd_data.config.ca_eshil_cfg.ca_min_ttc_ms + delay_offset_ms);

    if (ttc_relevancy)
    {
        enum CASP_lane_id_E eshil_obj_lane_id = ca_obj_enr->lane_assignment;
        const f32 max_y_offset = 0.8F; /* change to config */
        const f32 left_boundary_y_m = ONCD_EvaluateLaneBoundaryPoly(&road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial,
                                        (f32)ca_obj_enr->ca_pos.x_cm * MTLI_CM_TO_M_F32);
        const f32 right_boundary_y_m = ONCD_EvaluateLaneBoundaryPoly(&road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial,
                                        (f32)ca_obj_enr->ca_pos.x_cm * MTLI_CM_TO_M_F32);

        *close_to_left_boundary =       (((f32)ca_obj_enr->ca_pos.y_cm * MTLI_CM_TO_M_F32) > (left_boundary_y_m - max_y_offset))
                                      &&(((f32)ca_obj_enr->ca_pos.y_cm * MTLI_CM_TO_M_F32) < (left_boundary_y_m + max_y_offset));

        *close_to_right_boundary =      (((f32)ca_obj_enr->ca_pos.y_cm * MTLI_CM_TO_M_F32) > (right_boundary_y_m - max_y_offset))
                                      &&(((f32)ca_obj_enr->ca_pos.y_cm * MTLI_CM_TO_M_F32) < (right_boundary_y_m + max_y_offset));

        const bool_T close_to_lane_boundary = (*close_to_left_boundary || *close_to_right_boundary);

        if (   (CASP_LI_LEFT == eshil_obj_lane_id)
            || (CASP_LI_RIGHT == eshil_obj_lane_id)
            || (CASP_LI_EGO == eshil_obj_lane_id)
            || ((CASP_LI_UNKNOWN == eshil_obj_lane_id) && close_to_lane_boundary))
        {
            relev_eshil_trgt = TRUE;
        }
        else
        {
            /* Not the Relevant lane */
        }
    }
    else
    {
        /* Not TTC relevant*/
    }
    return relev_eshil_trgt;
}

static bool_T CheckCAEshilVicinityRegion(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                         const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list,
                                         const struct CASP_gen_dynamic_object_list_S* dynamic_object_list)
{
    bool_T clear_vicinity = TRUE;
    si16 y_max;
    si16 y_min;
    si16 x_max;
    si16 x_min;
    u8 ca_obj_index;
    u8 obj_index;
    const u8 num_ca_objects = MTLI_MinU8(ca_obj_enrichment_list->ca_obj_count, CASP_CNSTR_AREA_ELEMENTS_MAX);
    XONCD_ERRT(num_ca_objects == ca_obj_enrichment_list->ca_obj_count, ERRT_HIGH);

    x_max = ca_obj_enr->ca_pos.x_cm + ((si16)ca_obj_enr->width_cm / 2)
                                    + (si16)g_oncd_data.config.ca_eshil_cfg.ca_vicinity_length_front_cm;
    x_min = ca_obj_enr->ca_pos.x_cm - ((si16)g_oncd_data.config.ca_eshil_cfg.ca_vicinity_length_rear_cm + ((si16)ca_obj_enr->width_cm / 2));

    if (ca_obj_enr->ca_pos.y_cm >= 0)
    {
        y_min = ca_obj_enr->ca_pos.y_cm - ((si16)g_oncd_data.config.ca_eshil_cfg.ca_vicinity_width_cm + ((si16)ca_obj_enr->width_cm / 2));
        y_max = ca_obj_enr->ca_pos.y_cm - ((si16)ca_obj_enr->width_cm / 2);
    }
    else
    {
        y_max = ca_obj_enr->ca_pos.y_cm + (si16)g_oncd_data.config.ca_eshil_cfg.ca_vicinity_width_cm + ((si16)ca_obj_enr->width_cm / 2);
        y_min = ca_obj_enr->ca_pos.y_cm + ((si16)ca_obj_enr->width_cm / 2);
    }

    for (ca_obj_index = 0; clear_vicinity && (ca_obj_index < num_ca_objects); ++ca_obj_index)
    {
        const struct CASP_ca_obj_enrichment_S *ca_obstacle_obj = &ca_obj_enrichment_list->ca_obj_enrichment[ca_obj_index];

        if((ca_obstacle_obj->ca_pos.x_cm < x_max) && (ca_obstacle_obj->ca_pos.x_cm > x_min))
        {
            if((ca_obstacle_obj->ca_pos.y_cm < y_max) && (ca_obstacle_obj->ca_pos.y_cm > y_min))
            {
                clear_vicinity = FALSE;
                g_oncd_data.hold_eshil_trgt = 0;
            }
        }
    }

    if (clear_vicinity)
    {
        const u8 num_dyn_objects = MTLI_MinU8(dynamic_object_list->num_objects, (u8)CASP_EMOD_MAX_NUM_OBJECTS);
        XONCD_ERRT(num_dyn_objects == dynamic_object_list->num_objects, ERRT_HIGH);
        for (obj_index = 0; clear_vicinity && (obj_index < num_dyn_objects); ++obj_index)
        {
            const struct CASP_dynamic_object_S *obstacle_obj = &dynamic_object_list->objects[obj_index];

            if((obstacle_obj->box.pos_with_covar_matrix.x_cm < x_max) && (obstacle_obj->box.pos_with_covar_matrix.x_cm > x_min))
            {
                if((obstacle_obj->box.pos_with_covar_matrix.y_cm < y_max) && (obstacle_obj->box.pos_with_covar_matrix.y_cm > y_min))
                {
                    clear_vicinity = FALSE;
                    g_oncd_data.hold_eshil_trgt = 0;
                }
            }
        }
    }
    else
    {
        /*clear_vicinity = FALSE;*/
    }


    return clear_vicinity;
}
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

/**
* \brief Check if any other object is presenrt in the ESHIL Vicinty region.
* Precondition: New timestamp > old timestamp
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 715}
* \req{30180_SWReqSpec_ADSP_Rating, 716}
* \req{30180_SWReqSpec_ADSP_Rating, 973}
* \req{30180_SWReqSpec_ADSP_Rating, 718}
* \req{30180_SWReqSpec_ADSP_Rating, 719}
* \req{30180_SWReqSpec_ADSP_Rating, 720}

*
* \param[in]  dynamic object
* \param[in]  dynamic  object list
* \return clear_vicinity
*/


static bool_T CheckEshilVicinityRegion(const struct CASP_dynamic_object_S* obj,
                                       const struct CASP_gen_dynamic_object_list_S* dynamic_object_list
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                       ,const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                       )
{

    bool_T clear_vicinity = TRUE;
    si16 y_max;
    si16 y_min;
    si16 x_max;
    si16 x_min;
    u8 obj_index;
    u8 ca_obj_index;
    const u8 num_dyn_objects = MTLI_MinU8(dynamic_object_list->num_objects, (u8)CASP_EMOD_MAX_NUM_OBJECTS);
    XONCD_ERRT(num_dyn_objects == dynamic_object_list->num_objects, ERRT_HIGH);

    x_max = (obj->box.pos_with_covar_matrix.x_cm + (si16)obj->box.length_cm)
            + (si16)g_oncd_data.config.eshil_cfg.vicinity_length_front_cm;
    x_min = obj->box.pos_with_covar_matrix.x_cm - (si16)g_oncd_data.config.eshil_cfg.vicinity_length_rear_cm;

    if (obj->box.pos_with_covar_matrix.y_cm >= 0)
    {
        y_min = obj->box.pos_with_covar_matrix.y_cm - ((si16)g_oncd_data.config.eshil_cfg.vicinity_width_cm + ((si16)obj->box.width_cm / 2));
        y_max = obj->box.pos_with_covar_matrix.y_cm - ((si16)obj->box.width_cm / 2);
    }

    else
    {
        y_max = obj->box.pos_with_covar_matrix.y_cm + (si16)g_oncd_data.config.eshil_cfg.vicinity_width_cm + ((si16)obj->box.width_cm / 2);
        y_min = obj->box.pos_with_covar_matrix.y_cm + ((si16)obj->box.width_cm / 2);
    }

    for (obj_index = 0; clear_vicinity && (obj_index < num_dyn_objects); ++obj_index)
    {
        const struct CASP_dynamic_object_S *obstacle_obj = &dynamic_object_list->objects[obj_index];

        if((obstacle_obj->box.pos_with_covar_matrix.x_cm < x_max) && (obstacle_obj->box.pos_with_covar_matrix.x_cm > x_min))
        {
            if((obstacle_obj->box.pos_with_covar_matrix.y_cm < y_max) && (obstacle_obj->box.pos_with_covar_matrix.y_cm > y_min))
            {
                clear_vicinity = FALSE;
                g_oncd_data.hold_eshil_trgt = 0;
            }
        }
    }

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)

    if (clear_vicinity)
    {
        u8 num_ca_objects = 0U;

        if (g_oncd_data.is_ca_input_valid)
        {
            num_ca_objects = MTLI_MinU8(ca_obj_enrichment_list->ca_obj_count, CASP_CNSTR_AREA_ELEMENTS_MAX);
            XONCD_ERRT(num_ca_objects == ca_obj_enrichment_list->ca_obj_count, ERRT_HIGH);
        }
        for (ca_obj_index = 0; clear_vicinity && (ca_obj_index < num_ca_objects); ++ca_obj_index)
        {
            const struct CASP_ca_obj_enrichment_S *ca_obstacle_obj = &ca_obj_enrichment_list->ca_obj_enrichment[ca_obj_index];

            if((ca_obstacle_obj->ca_pos.x_cm < x_max) && (ca_obstacle_obj->ca_pos.x_cm > x_min))
            {
                if((ca_obstacle_obj->ca_pos.y_cm < y_max) && (ca_obstacle_obj->ca_pos.y_cm > y_min))
                {
                    clear_vicinity = FALSE;
                    g_oncd_data.hold_eshil_trgt = 0;
                }
            }
        }

    }
    else
    {
       /* clear_vicinity = FALSE; */
    }

#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

    return clear_vicinity;
}

/**
* \brief Compute overlap in cm of a target object to a path
* Path could be lane tube or ego path tube
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 973}
*
* \param[in]  orthogonal ditance in cm of target object to path polynomial
* \param[in]  target object width in cm
* \param[in]  path tube width in cm
* \return overlap in cm of target in path tube
*/
static si16 ComputeOverlap(const si16 trgt_dist_to_path_cm, const si16 target_width_cm, const si16 half_tube_width_cm)
{
    si16 ovrlap_wit_pathtube_cm;

    const si16 left_edge_path_cm    = half_tube_width_cm;
    const si16 right_edge_path_cm   = -left_edge_path_cm;
    const si16 half_target_width_cm = target_width_cm / 2;
    const si16 left_edge_target_cm  = trgt_dist_to_path_cm + half_target_width_cm;
    const si16 right_edge_target_cm = trgt_dist_to_path_cm - half_target_width_cm;
    const si16 left_edge_cm         = MTLI_MinSi16(left_edge_path_cm,left_edge_target_cm);
    const si16 right_edge_cm        = MTLI_MaxSi16(right_edge_path_cm,right_edge_target_cm);

    ovrlap_wit_pathtube_cm = left_edge_cm - right_edge_cm;

    return ovrlap_wit_pathtube_cm;
}

static f32 EvaluatePoly(const f32 x_m, const struct MTLI_cubic_polynomial_f32_S* const polynomial)
{
    f32 result;
    const bool_T compute_success = MTLI_EvalPoly3rdDegF32(&result, polynomial, x_m);
    XONCD_ERRT(TRUE == compute_success, ERRT_HIGH);
    return result;
}


/**
 * \brief Calculate distance of object to polyline.
 * \param[in] object
 * \param[in] poly
 * \return distance
 */
static f32 CalculateDistance (const f32 x_obj, const f32 y_obj, const struct MTLI_cubic_polynomial_f32_S* const poly)
{
    /* config*/
    const f32 epsilon = 0.05F;
    const f32 epsilon_max = 0.5F;
    u32 cancel_cnt = 5U;

    f32 x = 0.0F;
    f32 x1 = x_obj; /* initial guess*/
    f32 distance_m = 0.0F;

    /* object*/
    const f32 u = x_obj;
    const f32 v = y_obj;

    /* polynomial*/
    const f32 a = poly->a;
    const f32 b = poly->b;
    const f32 c = poly->c;
    const f32 d = poly->d;

    f32 fx1 = 0.0F;
    f32 fx2 = 0.0F;
    f32 x_diff = F32_MAX;

    /* Newton*/
    do
    {
        x = x1;

        fx1 = (2.0F*(x-u)) + (2.0F*((3.0F*a*x*x) + (2.0F*b*x) + c) * (((a*x*x*x) + (b*x*x) + (c*x) + d) - v));
        fx2 = 2.0F + (2.0F * ((6.0F*a*x) + (2.0F*b)) * (((a*x*x*x) + (b*x*x) + (c*x) + d) -v))
              + (2.0F * ((3.0F*a*x*x) + (2.0F*b*x) + c) * ((3.0F*a*x*x) + (2.0F*b*x) + c));

        if(MTLI_IsZeroF32(fx2) == FALSE)
        {
            x1 = x - (fx1 / fx2);
            x_diff = MTLI_AbsF32(x1 - x);
            cancel_cnt--;
        }
        else
        {
            x_diff = F32_MAX;
            cancel_cnt = 0;
        }

    }
    while ((x_diff >= epsilon) && (cancel_cnt > 0U));

    /* check if calculation was successful*/
    if (x_diff < epsilon_max)
    {
        f32 x_diff_m;
        f32 y_diff_m;
        bool_T result_valid;
        const f32 poly_y = EvaluatePoly(x1, poly);

        result_valid = MTLI_SquareF32(&x_diff_m, u - x1);
        result_valid = result_valid && MTLI_SquareF32(&y_diff_m, v - poly_y);
        result_valid = result_valid && MTLI_SqrtF32(&distance_m, x_diff_m + y_diff_m);

        if (TRUE == result_valid)
        {
            const f32 sign = (v >= poly_y) ? 1.0F : -1.0F;
            distance_m = sign * distance_m;
        }
        else
        {
            distance_m = v - EvaluatePoly(u, poly);
        }
    }
    else
    {
        distance_m = v - EvaluatePoly(u, poly);
    }

    return distance_m;
}

static f32 PerformVirtualEgoPath(struct MTLI_cubic_polynomial_f32_S* virtual_ego_path,
                                 const struct CASP_ego_path_gen_S* const ego_path,
                                 const struct CASP_road_model_S* const road_model,
                                 const f32 look_ahead_pos_m,
                                 const bool_T* close_to_left_boundary,
                                 const bool_T* close_to_right_boundary,
                                 const enum CASP_lane_id_E lane_assignment)
{
    f32 p_path_poly_slope = 0.0F;
    f32 p_lane_poly_slope = 0.0F;


    f32 pos_at_lookahead =  MTLI_MinF32(25.0F, look_ahead_pos_m);
    const struct MTLI_cubic_polynomial_f32_S* ego_path_poly = &ego_path->polynom;

    /* Constructing the virtual ego path */
    if ( (TRUE == *close_to_left_boundary) || (CASP_LI_LEFT == lane_assignment))
    {
    virtual_ego_path->a = road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.a;
    virtual_ego_path->b = road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.b;
    virtual_ego_path->c = road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.c;
    virtual_ego_path->d = 0.0F;
    }
    else if ((TRUE == *close_to_right_boundary) || (CASP_LI_RIGHT == lane_assignment))
    {
    virtual_ego_path->a = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.a;
    virtual_ego_path->b = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.b;
    virtual_ego_path->c = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.c;
    virtual_ego_path->d = 0.0F;
    }
    else /* To do: Additional constraints */
    {
    virtual_ego_path->a = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.a;
    virtual_ego_path->b = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.b;
    virtual_ego_path->c = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.c;
    virtual_ego_path->d = 0.0F;
    }

    bool_T is_true = MTLI_EvalDerivPoly3rdDegF32(&p_path_poly_slope, ego_path_poly, pos_at_lookahead);
    is_true = is_true && MTLI_EvalDerivPoly3rdDegF32(&p_lane_poly_slope, virtual_ego_path, pos_at_lookahead);
    XONCD_ERRT(is_true, ERRT_HIGH);
    const f32 cap_angle_lane = MTLI_AtanF32Rad(p_lane_poly_slope);
    const f32 cap_angle_path = MTLI_AtanF32Rad(p_path_poly_slope);

    f32 cap_diff_angle_ddeg =MTLI_AbsSatDiffF32(cap_angle_lane, cap_angle_path) * (1800.0F * MTLI_INV_PI_F32);

    return cap_diff_angle_ddeg;

}

/**
* \brief compute the ego path based overlap  with ESHIL target and check it is vaid.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 715}
* \req{30180_SWReqSpec_ADSP_Rating, 716}
* \req{30180_SWReqSpec_ADSP_Rating, 973}
* \req{30180_SWReqSpec_ADSP_Rating, 718}
* \req{30180_SWReqSpec_ADSP_Rating, 719}
* \req{30180_SWReqSpec_ADSP_Rating, 720}

*
* \param[in]  dynamic object
* \param[in]  ego_path
* \param[out] ovlp_pct
* \return result
*/


static bool_T isTargetOverlapValid(const struct CASP_dynamic_object_S* obj,
                                   const struct CASP_dyn_obj_enrichment_S* obj_enr,
                                   const struct CASP_ego_path_gen_S* const ego_path,
                                   const struct CASP_road_model_S* const road_model,
                                   const struct CASP_host_state_base_S* host_state_gen,
                                   const bool_T* close_to_left_boundary,
                                   const bool_T* close_to_right_boundary,
                                   u8* ovlp_pct)
{
    bool_T result =  FALSE;
    struct MTLI_cubic_polynomial_f32_S virtual_ego_path;
    si16   ovrlap_wit_pathtube_cm = 0;
    si16   ovlp_perc_unlmtd;
    const bool_T is_vru = (   (CASP_C_PEDESTRIAN == obj->classification_info.classification)
                           || (CASP_C_BICYCLE == obj->classification_info.classification)
                          );

    const f32 look_ahead_pos_in_sec = (f32)g_oncd_data.config.eshil_cfg.look_ahead_pos_in_msec * MTLI_MSEC_TO_SEC_F32;
    const f32 look_ahead_pos = look_ahead_pos_in_sec  * host_state_gen->velocity_long_mps;
    f32 cap_angle_diff_ddeg = PerformVirtualEgoPath(&virtual_ego_path, ego_path, road_model, look_ahead_pos,
               close_to_left_boundary, close_to_right_boundary, obj_enr->lane_assignment);

    /* added the guard for the ego path*/
    if (ego_path->max_x_dist_m >= MTLI_ConvRoundF32ToU8((f32)obj_enr->rear_center_point.x_cm * MTLI_CM_TO_M_F32))
    {
        const si16 safety_dist = (si16)g_oncd_data.config.eshil_cfg.safety_dist_drv_tube_cm;
        const si16 half_driving_tube_width_cm = safety_dist + ((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2);
        const f32 cap_angle_diff_thresh_ddeg = (f32)g_oncd_data.config.eshil_cfg.cap_ang_diff_thresh_ddeg;
        if (cap_angle_diff_ddeg < cap_angle_diff_thresh_ddeg) /* Make the angle threshold config */
        {
            const f32 x_m = (f32)obj_enr->rear_center_point.x_cm * MTLI_CM_TO_M_F32;
            const f32 y_m = (f32)obj_enr->rear_center_point.y_cm * MTLI_CM_TO_M_F32;
            const f32  dist_to_vegopath_m = CalculateDistance(x_m , y_m, &virtual_ego_path);
            const si16 dist_to_vegopath_cm = MTLI_ConvRoundF32ToSi16(dist_to_vegopath_m * MTLI_M_TO_CM_F32);
            /* calculate the overlap using distance to the replaced virtual ego path polynomial */
            ovrlap_wit_pathtube_cm = ComputeOverlap(dist_to_vegopath_cm,
                                                          (si16)obj->box.width_cm,
                                                          half_driving_tube_width_cm);

        }
        else
        {
            /* calculate the overlap using distance to the replaced original ego path polynomial */
            ovrlap_wit_pathtube_cm = ComputeOverlap( obj_enr->distance_to_ego_path_cm,
                                                      (si16)obj->box.width_cm,
                                                      half_driving_tube_width_cm);
        }
    }
    else
    {
        /* Do we need overlap computation */
    }

    ovlp_perc_unlmtd = MTLI_MulDivSatSi16(ovrlap_wit_pathtube_cm, 100, (si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm);
    *ovlp_pct = (u8)MTLI_LimSi16(ovlp_perc_unlmtd,0,100);

    if ( !is_vru && (*ovlp_pct >= g_oncd_data.config.eshil_cfg.drv_tube_min_overlap_veh_pcnt))
    {
       result = TRUE;
    }
    else if (is_vru && (*ovlp_pct >= g_oncd_data.config.eshil_cfg.drv_tube_min_overlap_vru_pcnt))
    {
       result = TRUE;
    }
    else
    {
        g_oncd_data.hold_eshil_trgt = 0;
    }
    return result;
}

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
/**
* \brief compute the ego path based overlap with CA ESHIL target and check it is vaid.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 923}
*/

static bool_T isCATargetOverlapValid(const struct CASP_ca_obj_enrichment_S* ca_obj_enr,
                                   const struct CASP_ego_path_gen_S* const ego_path,
                                   const struct CASP_road_model_S* const road_model,
                                   const struct CASP_host_state_base_S* host_state_gen,
                                   const bool_T* close_to_left_boundary,
                                   const bool_T* close_to_right_boundary,
                                   u8* ovlp_pct)
{

    struct MTLI_cubic_polynomial_f32_S virtual_ego_path;
    si16   ovrlap_wit_pathtube_cm = 0;
    si16   ovlp_perc_unlmtd;
    bool_T result =  FALSE;

    const f32 look_ahead_pos_in_sec = (f32)g_oncd_data.config.eshil_cfg.look_ahead_pos_in_msec * MTLI_MSEC_TO_SEC_F32;
    const f32 look_ahead_pos = look_ahead_pos_in_sec  * host_state_gen->velocity_long_mps;
    f32 cap_angle_diff_ddeg = PerformVirtualEgoPath(&virtual_ego_path, ego_path, road_model, look_ahead_pos,
                                                   close_to_left_boundary, close_to_right_boundary, ca_obj_enr->lane_assignment);

    /* added the guard for the ego path*/
    if (ego_path->max_x_dist_m >= MTLI_ConvRoundF32ToU8((f32)ca_obj_enr->ca_pos.x_cm * MTLI_CM_TO_M_F32))
    {
        const si16 safety_dist = (si16)g_oncd_data.config.ca_eshil_cfg.ca_safety_dist_drv_tube_cm;
        const si16 half_driving_tube_width_cm = safety_dist + ((si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm / 2);
        const f32 cap_angle_diff_thresh_ddeg = (f32)g_oncd_data.config.eshil_cfg.cap_ang_diff_thresh_ddeg;
        if (cap_angle_diff_ddeg < cap_angle_diff_thresh_ddeg) /* Make the angle threshold config */
        {
            const f32 x_m = (f32)ca_obj_enr->ca_pos.x_cm * MTLI_CM_TO_M_F32;
            const f32 y_m = (f32)ca_obj_enr->ca_pos.y_cm * MTLI_CM_TO_M_F32;
            const f32  dist_to_vegopath_m = CalculateDistance(x_m , y_m, &virtual_ego_path);
            const si16 dist_to_vegopath_cm = MTLI_ConvRoundF32ToSi16(dist_to_vegopath_m * MTLI_M_TO_CM_F32);
            /* calculate the overlap using distance to the replaced virtual ego path polynomial */
            ovrlap_wit_pathtube_cm = ComputeOverlap(dist_to_vegopath_cm,
                                                          (si16)ca_obj_enr->width_cm,
                                                          half_driving_tube_width_cm);

        }
        else
        {
            /* calculate the overlap using distance to the replaced original ego path polynomial */
            ovrlap_wit_pathtube_cm = ComputeOverlap( ca_obj_enr->distance_to_ego_path_cm,
                                                      (si16)ca_obj_enr->width_cm,
                                                      half_driving_tube_width_cm);
        }
    }
    else
    {
        /* Do we need overlap computation */
    }

    ovlp_perc_unlmtd = MTLI_MulDivSatSi16(ovrlap_wit_pathtube_cm, 100, (si16)g_oncd_data.p_variant_config->veh_dimensions.vehicle_width_cm);
    *ovlp_pct = (u8)MTLI_LimSi16(ovlp_perc_unlmtd,0,100);
    if (*ovlp_pct >= g_oncd_data.config.ca_eshil_cfg.drv_tube_min_overlap_ca_pcnt)
    {
       result = TRUE;
    }
    else
    {
        g_oncd_data.hold_eshil_trgt = 0;
    }
    return result;
}
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
/**
* \brief Determine the ESHIL Target and fill the output interfaces with the required information.
*
* \requirements
* \req{30180_SWReqSpec_ADSP_Rating, 715}
* \req{30180_SWReqSpec_ADSP_Rating, 716}
* \req{30180_SWReqSpec_ADSP_Rating, 973}
* \req{30180_SWReqSpec_ADSP_Rating, 718}
* \req{30180_SWReqSpec_ADSP_Rating, 719}
* \req{30180_SWReqSpec_ADSP_Rating, 720}

*
* \param[in]  dynamic_object_list
* \param[in]  dyn_obj_enrichment_list
* \param[in]  road_model
* \param[in]  ego_path
* \param[out] eshil_target_info
*/

static void DetermineEshilTarget(const struct CASP_gen_dynamic_object_list_S* dynamic_object_list,
                                 const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list,
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                 const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list,
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                 const struct CASP_ego_path_gen_S* ego_path,
                                 const struct CASP_road_model_S* road_model,
                                 const struct CASP_host_state_base_S* host_state_gen,
                                 struct CASP_eshil_target_info_S* eshil_target_info
                                )
{
    si16 nearest_shil_obj_x_pos_cm = SI16_MAX;
    u8 obj_index;
    u8 ca_obj_idx;
    u8 ovlp_pct = 0U;
    bool_T boundary_valid;
    bool_T nearest_ca_shil_target = FALSE;
    bool_T nearest_dyn_shil_target = FALSE;
    bool_T nearest_close_to_left_bound = FALSE;
    bool_T nearest_close_to_rght_bound = FALSE;
    bool_T close_to_left_boundary;
    bool_T close_to_right_boundary;
    const u8 num_dyn_objects = MTLI_MinU8(dynamic_object_list->num_objects, (u8)CASP_EMOD_MAX_NUM_OBJECTS);
    XONCD_ERRT(num_dyn_objects == dynamic_object_list->num_objects, ERRT_HIGH);

    /* Checking the whether both the boundary is valid */

    boundary_valid = (road_model->boundaries[CASP_BOUNDARY_IDX_L].type != CASP_BT_NONE) &&
                     (road_model->boundaries[CASP_BOUNDARY_IDX_R].type != CASP_BT_NONE) &&
                     (road_model->boundaries[CASP_BOUNDARY_IDX_L].quality != CASP_LQ_NOT_AVAILABLE) &&
                     (road_model->boundaries[CASP_BOUNDARY_IDX_R].quality != CASP_LQ_NOT_AVAILABLE);

    for (obj_index = 0U; obj_index < num_dyn_objects; ++obj_index)
    {
        const struct CASP_dynamic_object_S *obj = &dynamic_object_list->objects[obj_index];
        const struct CASP_dyn_obj_enrichment_S *obj_enr = &dyn_obj_enrichment_list->object_enrichment[obj_index];

        /* Object is relevant
         *  - if TTC is less than the set config value
         *  - if object class is not pedestrian or bicycle,  and motion type is stationary or dynamic now static
         *  - if object class is pedestrian or bicycle, any motion type but with in a constrained region based on object angle
         */

        const bool_T obj_relevant = CheckEshilTargetRelevancy(obj,obj_enr, road_model, &close_to_left_boundary, &close_to_right_boundary);

        if(obj_relevant)
        {
            /* need to do : mapping with Id after testing with FRT*/
            if (obj->box.pos_with_covar_matrix.x_cm <= nearest_shil_obj_x_pos_cm)
            {
                nearest_shil_obj_x_pos_cm  = obj->box.pos_with_covar_matrix.x_cm;
                g_oncd_data.eshil_result.x_cm  = obj->box.pos_with_covar_matrix.x_cm;
                g_oncd_data.eshil_result.y_cm = obj->box.pos_with_covar_matrix.y_cm;
                g_oncd_data.eshil_result.obj_ind = obj_index;
                g_oncd_data.eshil_result.curr_obj_id = obj->track.id;
                nearest_dyn_shil_target = TRUE;
                nearest_close_to_left_bound = close_to_left_boundary;
                nearest_close_to_rght_bound = close_to_right_boundary;
            }
            else
            {
                /* not the nearest eshil target */
            }
        }
        else
        {
            /* not the relevant object */
        }
   }
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    u8 num_ca_objects = 0U;

    if (g_oncd_data.is_ca_input_valid)
    {
        num_ca_objects = MTLI_MinU8(ca_obj_enrichment_list->ca_obj_count, CASP_CNSTR_AREA_ELEMENTS_MAX);
        XONCD_ERRT(num_ca_objects == ca_obj_enrichment_list->ca_obj_count, ERRT_HIGH);
    }

    for (ca_obj_idx = 0U; ca_obj_idx < num_ca_objects; ++ca_obj_idx)
    {
        const struct CASP_ca_obj_enrichment_S* ca_obj_enr = &ca_obj_enrichment_list->ca_obj_enrichment[ca_obj_idx];

        /* Object is relevant
        *  - if TTC is less than the set config value
        *  - if object class is not pedestrian or bicycle,  and motion type is stationary or dynamic now static
        *  - if object class is pedestrian or bicycle, any motion type but with in a constrained region based on object angle
        */
        const bool_T obj_relevant = CheckEshilStationaryTargetRelevancy(ca_obj_enr, road_model, &close_to_left_boundary,
                                                                        &close_to_right_boundary);
        if(obj_relevant)
        {
            /* need to do : mapping with Id after testing with FRT*/
            if (ca_obj_enr->ca_pos.x_cm <= nearest_shil_obj_x_pos_cm)
            {
                nearest_shil_obj_x_pos_cm  = ca_obj_enr->ca_pos.x_cm;
                g_oncd_data.eshil_result.x_cm  = ca_obj_enr->ca_pos.x_cm;
                g_oncd_data.eshil_result.y_cm = ca_obj_enr->ca_pos.y_cm;
                g_oncd_data.eshil_result.obj_ind = ca_obj_idx;
                g_oncd_data.eshil_result.curr_obj_id = ca_obj_enr->id;
                nearest_ca_shil_target = TRUE;
                nearest_close_to_left_bound = close_to_left_boundary;
                nearest_close_to_rght_bound = close_to_right_boundary;

                /*map valid cone ID (255U) to valid eshil object ID (0U)*/
                /*Valid cone ID*/
                if ( U8_MAX == g_oncd_data.eshil_result.curr_obj_id)
                {
                    g_oncd_data.eshil_result.curr_obj_id = 0U;
                }
            }
            else
            {
                /* not the nearest eshil target */
            }
        }
        else
        {
            /* not the relevant object */
        }
    }

    if (nearest_ca_shil_target && nearest_dyn_shil_target)
    {
        /* construction area object is the nearest*/
        nearest_dyn_shil_target = FALSE;
    }
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

   if  ( boundary_valid
    && ( nearest_ca_shil_target || nearest_dyn_shil_target))
   {
        bool_T ca_eshil_target = FALSE;
        bool_T dyn_eshil_target = FALSE;
        u16 obj_width_cm = 0U;

        /* eshil target is dynamic object*/
        if ( (nearest_dyn_shil_target)
        && (isTargetOverlapValid(&dynamic_object_list->objects[g_oncd_data.eshil_result.obj_ind],
                                 &dyn_obj_enrichment_list->object_enrichment[g_oncd_data.eshil_result.obj_ind],
                                 ego_path, road_model,  host_state_gen, &nearest_close_to_left_bound, &nearest_close_to_rght_bound, &ovlp_pct)
            || (    (U8_MAX != g_oncd_data.eshil_result.prev_obj_id)
                && (g_oncd_data.eshil_result.curr_obj_id == g_oncd_data.eshil_result.prev_obj_id)
                && (CASP_C_CA_OBJECT != g_oncd_data.eshil_result.vehicle_classification)) /* hysterisys for overlap condition*/
            )
        && (CheckEshilVicinityRegion(&dynamic_object_list->objects[g_oncd_data.eshil_result.obj_ind]
                                     ,dynamic_object_list
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                     ,ca_obj_enrichment_list
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                    )
            ))

        {
            const struct CASP_dyn_obj_enrichment_S *obj_enr = &dyn_obj_enrichment_list->object_enrichment[g_oncd_data.eshil_result.obj_ind];
            const struct CASP_dynamic_object_S *obj = &dynamic_object_list->objects[g_oncd_data.eshil_result.obj_ind];
            dyn_eshil_target = TRUE;
            obj_width_cm = obj->box.width_cm;
            g_oncd_data.eshil_result.vehicle_ttc_100th_s = MTLI_ConvRoundF32ToU16(obj_enr->time_to_collision_s * 100.0F);
            g_oncd_data.eshil_result.vehicle_abs_speed_10th_mps = obj_enr->abs_speed_cmps / 10;
            g_oncd_data.eshil_result.vehicle_classification = obj->classification_info.classification;
            g_oncd_data.eshil_result.host_overlap_perc = (si16)ovlp_pct;
            g_oncd_data.eshil_result.prev_obj_id = obj->track.id;
        }

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    /* eshil target is ca object*/
        else if( (nearest_ca_shil_target)
        && (isCATargetOverlapValid(&ca_obj_enrichment_list->ca_obj_enrichment[g_oncd_data.eshil_result.obj_ind],
                                   ego_path, road_model, host_state_gen, &nearest_close_to_left_bound, &nearest_close_to_rght_bound, &ovlp_pct)
            || (   (U8_MAX != g_oncd_data.eshil_result.prev_obj_id)
                && (g_oncd_data.eshil_result.curr_obj_id == g_oncd_data.eshil_result.prev_obj_id)
                && (CASP_C_CA_OBJECT == g_oncd_data.eshil_result.vehicle_classification)) /* hysterisys for overlap condition*/
            )
        && (CheckCAEshilVicinityRegion(&ca_obj_enrichment_list->ca_obj_enrichment[g_oncd_data.eshil_result.obj_ind],
                                        ca_obj_enrichment_list, dynamic_object_list))
                )
        {
            const struct CASP_ca_obj_enrichment_S *ca_obj_enr = &ca_obj_enrichment_list->ca_obj_enrichment[g_oncd_data.eshil_result.obj_ind];
            ca_eshil_target = TRUE;
            obj_width_cm = ca_obj_enr->width_cm;
            g_oncd_data.eshil_result.vehicle_ttc_100th_s = MTLI_ConvRoundF32ToU16(ca_obj_enr->time_to_collision_s * 100.0F);
            g_oncd_data.eshil_result.vehicle_abs_speed_10th_mps = 0;
            g_oncd_data.eshil_result.vehicle_classification = CASP_C_CA_OBJECT;
            g_oncd_data.eshil_result.host_overlap_perc = (si16)ovlp_pct;
            g_oncd_data.eshil_result.prev_obj_id = g_oncd_data.eshil_result.curr_obj_id;
        }
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

        else
        {
            /* Do nothing*/
        }

        if ( (dyn_eshil_target == TRUE) || (ca_eshil_target == TRUE))
        {
            struct MTLI_cubic_polynomial_f32_S center_lane_polynom;
            si16 lat_distance_cm;
            const si16 p_elka_shil_clearance_side_threshold = 50; /* Move to config parameter with next change */

            const si16 lane_width_cm = MTLI_ConvRoundF32ToSi16(
                        (road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d  - road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d) * MTLI_M_TO_CM_F32);
            const si16 half_lane_width_cm = lane_width_cm / 2;

            const f32 center_lane_dcoeff = (road_model->boundaries[CASP_BOUNDARY_IDX_L].polynomial.d  + road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.d) / 2.0F;
            const f32 x_m = (f32)g_oncd_data.eshil_result.x_cm * MTLI_CM_TO_M_F32;
            const f32 y_m = (f32)g_oncd_data.eshil_result.y_cm * MTLI_CM_TO_M_F32;

            /* constructing a polynomial through the center of the lane */

            /* needs to do quality check in next set of changes */

            center_lane_polynom.a = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.a;
            center_lane_polynom.b = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.b;
            center_lane_polynom.c = road_model->boundaries[CASP_BOUNDARY_IDX_R].polynomial.c;
            center_lane_polynom.d = center_lane_dcoeff;

            lat_distance_cm = MTLI_ConvRoundF32ToSi16(CalculateDistance(x_m , y_m, &center_lane_polynom) * MTLI_M_TO_CM_F32);

            g_oncd_data.hold_eshil_trgt = (si16)g_oncd_data.config.max_cycles_hold_eshil;

            g_oncd_data.eshil_result.host_lane_clearance_cm =  ((si16)MTLI_AbsSi16(lat_distance_cm) + half_lane_width_cm) - ((si16)obj_width_cm/2);

            if (g_oncd_data.eshil_result.host_lane_clearance_cm > lane_width_cm)
            {
                g_oncd_data.eshil_result.clearance_classification = CASP_CLR_CENTER;
            }
            else if ((lat_distance_cm > -p_elka_shil_clearance_side_threshold) && (lat_distance_cm < p_elka_shil_clearance_side_threshold))
            {
                g_oncd_data.eshil_result.clearance_classification = CASP_CLR_INVALID;
            }
            else if (lat_distance_cm > p_elka_shil_clearance_side_threshold)
            {
                g_oncd_data.eshil_result.clearance_classification = CASP_CLR_RIGHT;
            }
            else if (lat_distance_cm < -p_elka_shil_clearance_side_threshold)
            {
                g_oncd_data.eshil_result.clearance_classification = CASP_CLR_LEFT;
            }
            else
            {
                /* do nothing */
            }
        }
        else
        {

        }
    }
    else if (g_oncd_data.hold_eshil_trgt > 0)
    {
            g_oncd_data.hold_eshil_trgt--;
    }
    else
    {
        /* Do Nothing */
    }
    if (g_oncd_data.hold_eshil_trgt > 0)
    {
        eshil_target_info->encroachment_info.host_overlap_perc = g_oncd_data.eshil_result.host_overlap_perc;
        eshil_target_info->encroachment_info.host_lane_clearance_cm = g_oncd_data.eshil_result.host_lane_clearance_cm;
        eshil_target_info->encroachment_info.clearance_classification = g_oncd_data.eshil_result.clearance_classification;
        if (( CASP_C_CA_OBJECT == g_oncd_data.eshil_result.vehicle_classification)
         && ( 0U == g_oncd_data.eshil_result.curr_obj_id))
        {
            /*unmap and return the cone ID to its original id, U8_MAX valid id of cone */
            eshil_target_info->id_veh = U8_MAX;
        }
        else
        {
            eshil_target_info->id_veh = g_oncd_data.eshil_result.curr_obj_id;
        }
        eshil_target_info->vehicle_abs_speed_10th_mps = g_oncd_data.eshil_result.vehicle_abs_speed_10th_mps;
        eshil_target_info->vehicle_classification = g_oncd_data.eshil_result.vehicle_classification;
        eshil_target_info->y_pos_100th_m = g_oncd_data.eshil_result.y_cm;
        eshil_target_info->vehicle_ttc_100th_s = g_oncd_data.eshil_result.vehicle_ttc_100th_s;
    }
    else
    {
        /* reset data if no eshil target vehicle and debounce expired */

        g_oncd_data.hold_eshil_trgt = 0;
        eshil_target_info->id_veh = U8_MAX;
        eshil_target_info->encroachment_info.host_overlap_perc = SI16_MAX;
        eshil_target_info->encroachment_info.host_lane_clearance_cm = SI16_MAX;
        eshil_target_info->encroachment_info.clearance_classification = CASP_CLR_INVALID;
        eshil_target_info->vehicle_abs_speed_10th_mps = SI16_MAX;
        eshil_target_info->vehicle_classification = CASP_C_UNKNOWN;
        eshil_target_info->y_pos_100th_m = SI16_MAX;
        eshil_target_info->vehicle_ttc_100th_s = U16_MAX;

        /* clearing eshil_result structure */

        g_oncd_data.eshil_result.clearance_classification = CASP_CLR_INVALID;
        g_oncd_data.eshil_result.host_lane_clearance_cm = SI16_MAX;
        g_oncd_data.eshil_result.host_overlap_perc = SI16_MAX;
        g_oncd_data.eshil_result.curr_obj_id = U8_MAX;
        g_oncd_data.eshil_result.prev_obj_id = U8_MAX;
        g_oncd_data.eshil_result.obj_ind = U8_MAX;
        g_oncd_data.eshil_result.vehicle_abs_speed_10th_mps = SI16_MAX;
        g_oncd_data.eshil_result.vehicle_classification = CASP_C_UNKNOWN;
        g_oncd_data.eshil_result.vehicle_ttc_100th_s = U16_MAX;
        g_oncd_data.eshil_result.x_cm = SI16_MAX;
        g_oncd_data.eshil_result.y_cm = SI16_MAX;
    }
}

/**
 * end of doxygen command ingroup
 * \}
 */
