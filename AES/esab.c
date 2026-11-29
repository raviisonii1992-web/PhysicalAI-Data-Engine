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
 * \file esab.c
 * \ingroup ESAB
 * \brief Emergency Steering ArBitration
 *
 * Architect: Dominik Lenk (Valeo, DSF-EUF)
 * Owner: Fabian Nuber (Valeo, DSF-EUF)
 *
 */


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstring.h"
#include "dstdbool.h"
#include "dfloat.h"

#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "esab.h"
#ifdef XESAB_DBG_ENABLE
#include "esab_dbg.h"
#endif /* XESAB_DBG_ENABLE */

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "casp_gen.h"

#include "mtli.h"
#include "mtlifloat.h"
#include "mtlisiconv.h"

/**
 * \addtogroup ESAB
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/**
 * \brief Converts from radians to 10th of milliradians.
 */
#define RAD_TO_10TH_MRAD (10.0F * MTLI_RAD_TO_MRAD_F32)
/**
 * \brief Default time used for yaw rate pole calculation
 * \verification
 * \vrevw
 */
#define DEFAULT_CYCLE_TIME_S        (0.02F)         /* 20 milliseconds */
/**
 * \brief upper bound for lookahead dist calc from veh vel
 * \verification
 * \vrevw
 */
#define LIN_LOOKAHEAD_DIST_MAX_M          (60.0F)

/**
 * \brief lower bound for lookahead dist calc from veh vel
 * \verification
 * \vrevw
 */
#define LIN_LOOKAHEAD_DIST_MIN_M          (0.0F)
/**
 * \brief Maximum timestamp difference allowed for data to be valid
 * \verification
 * \vrevw
 */
#define MAX_TS_DIFF_US              (200000U)
/**
 * \brief control ramp maximum factor
 * \verification
 * \vrevw
 */
#define CTRL_MAX_FAC (100U)

/**
 * \brief lane width for controller if no further width is determined
 * \verification
 * \vrevw
 */
#define DEFAULT_LANE_WIDTH_CM (300U)

/**
 * \brief threshold above the yawrate part for cap part determination will be deactivated
 * \verification
 * \vrevw
 */
#define CAP_YAWRATE_POL_DEACT_THRES (1000.0F)


/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
 * \brief Enum indicating the validity/usability of the inputs
 *
 * \verification
 * \vrevw
 */
enum esab_inputs_validity_E
{
    ESAB_IV_INVALID = 0,
    ESAB_IV_NEW_INPUTS = 1,
    ESAB_IV_FIRST_INPUTS = 2
};

/**
 * \brief Enum of polynomial data identifier
 *
 * \verification
 * \vrevw
 */
enum esab_lc_poly_out_data_id_E
{
    /* id for lateral(y) position calculation */
    LC_POLY_OUT_YPOS = 0,
    /* id for orientation(angle) deviation calculation */
    LC_POLY_OUT_ANG = 1,
    /* id for curvature calculation */
    LC_POLY_OUT_CURV = 2
};

/**
 * \brief Stores the data necessary for filtering the lateral outputs
 *
 * \verification
 * \vrevw
 */
struct esab_filtering_data_S
{
    f32 previous_ref_poly_d_coeff;
    f32 previous_dist_to_ref_m;
    f32 previous_lah_dist_to_ref_m;
    f32 previous_curvature;
    f32 previous_lah_curvature;
    f32 previous_cap_angle_rad;
    f32 previous_lah_cap_angle_rad;
    f32 prev_cap_angle_line_based_rad;
    f32 prev_cap_angle_ywrt_based_rad;
    f32 prev_ego_lane_width_fbu_m;
};


/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct esab_data_S
{
    /** \brief worker configuration */
    struct ESAB_cfg_S config;
    /** \brief variant configuration pointer */
    const struct CASP_variant_cfg_S *p_variant_config;
    /** \brief Struct to store the previous values of the outputs that need filtering */
    struct esab_filtering_data_S filtering_data;
    /** \brief Position of the front bumper in meters (used for all calculations) */
    f32 front_bumper_pos_m;
    /** \brief Timestamp delta from the previous cycle in seconds */
    f32 delta_ts_from_prev_s;
    /** \brief Last timestamp value */
    u32 last_timestamp_us;
    /** \brief timestamp when last new path was planned */
    u32 new_path_timestamp_us;
    /** \brief status of worker */
    enum CASP_status_code_E status;
    /** \brief error code of worker */
    enum CASP_error_code_E error;
    /** \brief counter for output of worker */
    u8 update_count;
    /** \brief Was the last timestamp valid? */
    bool_T last_timestamp_valid;
    /** \brief flag indicating if variant configuration is set or not */
    bool_T var_config_is_set;
    /** \brief flag indicating if worker configuration is set or not */
    bool_T config_is_set;
    /** \brief flag indicate phase after new planned path*/
    bool_T new_planning_phase;
    /** \brief flag indicate ess starts*/
    bool_T is_start_emer_steering;
    /** \brief flag indicate not ess function starts*/
    bool_T is_start_none_emer_steering;
};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/**
 * \brief Internal data of the worker. This is the only static global variable allowed.
 * \verification
 * \vrevw
 */
static struct esab_data_S g_esab;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

/**
 * \brief GetDefaultEsabConfig returns the default configuration
 * \param[out] p_config: the default configuration
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void GetDefaultEsabConfig(struct ESAB_cfg_S* p_config);
/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void SetEsabOutputInvalid(const struct ESAB_output_S *p_output);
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
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1162}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1163}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void CalculateEsabOutput(const struct ESAB_input_S *p_input,
                                const struct ESAB_output_S *p_output);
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
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void ProcessEsab(const struct ESAB_input_S *p_input,
                        const struct ESAB_output_S *p_output);


/**
 * \brief Reset all the relevant data for the module
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void ResetEsabExecutionData(void);

/**
 * \brief Generates Input usability info
 * \param[in]  timestamp_us time stamp in micro seconds
 * \return input usability info
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static enum esab_inputs_validity_E AreInputsUsable(u32 timestamp_us);


/**
* \brief The function applies a low pass filter on the given inputs
* \param[in] unfiltered_data: data calculated during the current cycle
* \param[in] alpha: filtering coefficient
* \param[in] previous_data: data calculated during the previous cycle
* \return filtered data
* \details function applies a low pass filter on the given inputs.
*          It uses the following formula:
*              filtered_data = alpha x unfiltered_data + (1 - alpha) x previous_data
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 LowPassFilter(f32 unfiltered_data, f32 alpha, f32 previous_data);

/**
 * \brief Compute data for given x-position from 5th order polynom
 * \param[in] p_polys: 5th order polynomials
 * \param[in] xi: given x-position
 * \param[in] poly_out_id: define the output return data
 * \return data related to inputs
 *
 * \Details see doxygen chapter "Fundermental for 5th order path"
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetermineFrom5thOrderPoly(const struct CASP_lat_plan_quintic_poly_S* const p_polys[],
                                     f32 xi, enum esab_lc_poly_out_data_id_E poly_out_id);

/**
 * \brief The function computes the cap angle to be used for lateral control
 * \param[in] p_lane_polys: reference lanes
 * \param[in] p_host_state_gen: Pointer to the host data
 * \param[in] p_config: controller preparation specific parameter
 * \param[in] inputs_usability: This used to differentiate between the first valid cycle and subsequent ones
 * \param[in] x_m: x position
 * \param[in] road_curvature:   Curvature of the road at bumper level in 1/meters
 * \return filtered cap angle of the lane boundary in 10 x milliradians
 *
 * \details  This function computes the cap angle then filters it using vehicle yaw rate
 *               as well as a low pass filter
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1158}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static si16 ComputeCapAngle10thMrad(const struct CASP_lat_plan_quintic_poly_S* const p_lane_polys[],
                                    const struct CASP_host_state_base_S* const p_host_state_gen,
                                    const struct ESAB_lat_preparation_cfg_S* p_config,
                                    enum esab_inputs_validity_E inputs_usability,
                                    f32 x_m, f32 road_curvature);

/**
 * \brief This function computes the distance to reference at lookahead
 * \param[in] p_ref_polys Pointers to the relevant reference path
 * \param[in] p_host_state_gen Pointer to the host kinematics
 * \param[in] p_config: controller preparation specific parameter
 * \param[in] inputs_usability input usability flag
 * \param[in] deactivate_pos_ctrl postion control deactivation flag
 * \details The lookahead distance to reference is the distance between
 * the vehicle pos based on vehicle speed and yawrate,
 * and the offset of the reference polynomial both taken at lookahead
 * \return Distance to reference at lookahead
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1160}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetermineLah2DistRefPath(const struct CASP_lat_plan_quintic_poly_S* const p_ref_polys[],
                                    const struct CASP_host_state_base_S* const p_host_state_gen,
                                    const struct ESAB_lat_preparation_cfg_S* p_config,
                                    enum esab_inputs_validity_E inputs_usability, bool_T deactivate_pos_ctrl);

/**
 * \brief This function computes the distance to reference at lookahead
 * \param[in] p_ref_polys Pointers to the relevant reference path
 * \param[in] p_host_state_gen Pointer to the host kinematics
 * \param[in] p_config: controller preparation specific parameter
 * \param[in] cap_angle_bump_rad heading angle of reference polynomial computed at bumper level in rad
 * \param[in] inputs_usability usability status
 * \param[in] deactivate_pos_ctrl position control deactivation flag
 * \details The lookahead distance to reference is the distance between
 * the vehicle pos based on vehicle speed and angle,
 * and the offset of the reference polynomial both taken at lookahead
 * \return Distance to reference at lookahead
 *
 * \requirements
 * \reqnd
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetermineLinLahDistRef2Path(const struct CASP_lat_plan_quintic_poly_S* const p_ref_polys[],
                                       const struct CASP_host_state_base_S* const p_host_state_gen,
                                       const struct ESAB_lat_preparation_cfg_S* p_config,
                                       f32 cap_angle_bump_rad,
                                       enum esab_inputs_validity_E inputs_usability,
                                       bool_T deactivate_pos_ctrl);

/**
 * \brief The function processes the curvature information
 * \param[in]  curvature           curvature of the road in floating point representation
 * \param[out] radius              Pointer to the radius in the Ego Lane Model output
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1157}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void ProcessCurvatureInformation(f32 curvature, si16* radius);

/**
 * \brief Determines lookahead new path factor
 * \param[inout] p_new_planning: flag new path planning phase
 * \param[inout] p_new_path_time: time when new path planning started
 * \param[in] start_new_planning: flag new path is activated
 * \param[in] lah_recover_time: time after maneuver activation the original look ahead point is reached for curv. calc.
 * \param[in] curr_time: current time
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 DetermineLahNewPathFac(bool_T* p_new_planning, u32* p_new_path_time, bool_T start_new_planning, f32 lah_recover_time, u32 curr_time);

/**
 * \brief Compute the lateral planning output based on the reference polynomial
 * \param[in] p_host_state_gen: host state data
 * \param[in] p_config: controller preparation specific parameter
 * \param[in] inputs_usability: usability status
 * \param[in] p_reference_polynomial: reference polynomial
 * \param[out] p_lat_status_output: lateral status data
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1156}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1157}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1158}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1159}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1160}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 1388}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void ComputePlanningOutputs(const struct CASP_host_state_base_S* p_host_state_gen,
                                   const struct ESAB_lat_preparation_cfg_S* p_config,
                                   enum esab_inputs_validity_E inputs_usability,
                                   const struct CASP_lat_plan_quintic_poly_S* const p_ref_polynomials[],
                                   struct CASP_lat_status_S* const p_lat_status_output,
                                   bool_T l_hold_reference, bool_T deactivate_pos_ctrl, bool_T is_new_path_set);


/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

static void GetDefaultEsabConfig(struct ESAB_cfg_S* p_config)
{
    struct ESAB_cfg_S cfg = ESAB_CFG_S_DEF;
    *p_config = cfg;
}


static void SetEsabOutputInvalid(const struct ESAB_output_S *p_output)
{
    if (NULL != p_output->lat_status)
    {
        p_output->lat_status->valid = FALSE;
    }
}

static enum esab_inputs_validity_E AreInputsUsable(u32 timestamp_us)
{
    enum esab_inputs_validity_E inputs_usability;
    u32 delta_ts_from_prev_us = (u32)(DEFAULT_CYCLE_TIME_S*MTLI_SEC_TO_USEC_F32);

    if (g_esab.last_timestamp_valid)
    {
        delta_ts_from_prev_us = MTLI_MinDeltaU32Inl(timestamp_us, g_esab.last_timestamp_us);

        /* Check that the timing between inputs is consistent */
        if (delta_ts_from_prev_us <= MAX_TS_DIFF_US)
        {
            inputs_usability = ESAB_IV_NEW_INPUTS;
        }
        else
        {
            /* The timing between the last valid input and the current one is too big,
               ignore history and consider the current input as the first valid one */
            inputs_usability = ESAB_IV_FIRST_INPUTS;
        }

        g_esab.last_timestamp_us = timestamp_us;

    }
    else
    {
        inputs_usability = ESAB_IV_FIRST_INPUTS;
        g_esab.last_timestamp_us = timestamp_us;
        g_esab.last_timestamp_valid = TRUE;
    }

    g_esab.delta_ts_from_prev_s = (f32)delta_ts_from_prev_us * MTLI_USEC_TO_SEC_F32;

    return (inputs_usability);
}

static void CalculateEsabOutput(const struct ESAB_input_S *p_input,
                                const struct ESAB_output_S *p_output)
{
    enum esab_inputs_validity_E inputs_usability = ESAB_IV_INVALID;
    bool_T def_emer_func_valid = FALSE, def_lateral_fun_valid = FALSE;
    bool_T is_ess_active = FALSE;
    bool_T is_error = FALSE;

    /* 0. check input dependent of FI configuration */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    if ((p_input->host_state_gen->valid) && (p_input->emergency_steering_profile->valid))
    {
        def_emer_func_valid = TRUE;
    }
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    if (p_input->host_state_gen->valid && p_input->lat_planning_output->valid && p_input->lateral_function_status->valid)
    {
        def_lateral_fun_valid = TRUE;
    }
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
    if (!def_emer_func_valid && !def_lateral_fun_valid)
    {
        is_error = TRUE;
        g_esab.error = CASP_EC_INPUT_INVALID;
    }

    if (!is_error)
    {
        /* prepare output data */
        (void)memset(p_output->lat_status, 0, sizeof(*(p_output->lat_status)));
        p_output->lat_status->update_count = g_esab.update_count;
        p_output->lat_status->timestamp_us = p_input->host_state_gen->timestamp_us;
        inputs_usability = AreInputsUsable(p_input->host_state_gen->timestamp_us);
        

        /* 1. emergency steering */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        if (def_emer_func_valid)
        {
            is_ess_active = p_input->emergency_steering_profile->ess_active;

            if (is_ess_active)
            {
                const struct CASP_lat_plan_quintic_poly_S* p_quintic_poly[2] =
                { &p_input->emergency_steering_profile->ess_path.arbitrated_reference_poly,
                  &p_input->emergency_steering_profile->ess_path.secondary_reference_poly };

                if (g_esab.is_start_emer_steering)
                {
                    (void)memset(&g_esab.filtering_data, 0, sizeof(g_esab.filtering_data));
                    g_esab.is_start_emer_steering = FALSE;
                    g_esab.new_planning_phase = FALSE;
                }

                ComputePlanningOutputs(p_input->host_state_gen, &g_esab.config.lat_preparation_ess_cfg, inputs_usability,
                                       p_quintic_poly, p_output->lat_status, FALSE, p_input->emergency_steering_profile->deactivate_pos_ctrl, FALSE);

                p_output->lat_status->lane_width_cm = DEFAULT_LANE_WIDTH_CM;
                p_output->lat_status->control_instruction_factor = CTRL_MAX_FAC;
                p_output->lat_status->control_mode = CASP_LCM_EMERGENCY_STEER;
            }
            else
            {
                g_esab.is_start_emer_steering = TRUE;
            }
        }
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

        /* 2. normal path control - only relevant when ESS not active */
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
        if (def_lateral_fun_valid)
        {
            if (FALSE == is_ess_active)
            {
                const struct CASP_lat_plan_quintic_poly_S* p_quintic_poly[2] =
                { &p_input->lat_planning_output->arbitrated_reference_poly,
                  &p_input->lat_planning_output->secondary_reference_poly };

                if (g_esab.is_start_none_emer_steering)
                {
                    (void)memset(&g_esab.filtering_data, 0, sizeof(g_esab.filtering_data));
                    g_esab.is_start_none_emer_steering = FALSE;
                    g_esab.new_planning_phase = FALSE;
                }

                ComputePlanningOutputs(p_input->host_state_gen, &g_esab.config.lat_preparation_cfg,
                                       inputs_usability, p_quintic_poly, p_output->lat_status,
                                       p_input->lat_planning_output->hold_reference,
                                       p_input->lat_planning_output->deactivate_pos_ctrl,
                                       p_input->lat_planning_output->is_new_path_set);

                p_output->lat_status->lane_width_cm = p_input->lat_planning_output->lane_width_cm;
                p_output->lat_status->control_instruction_factor = p_input->lateral_function_status->common.control_instruction_factor;
                p_output->lat_status->control_mode = p_input->lateral_function_status->common.control_mode_comfort;

                /* SLCA control mode are not known from LACT, both modes will be handled as LCS_HIGH */
                if ((CASP_LCM_SLCA_NOMINAL == p_output->lat_status->control_mode) || (CASP_LCM_SLCA_ABORT == p_output->lat_status->control_mode))
                {
                    p_output->lat_status->control_mode = CASP_LCM_LCS_HIGH;
                }

                /* LKA plan mode use LCS controller */
                if( (1U == g_esab.config.use_lcs_controller_for_lka)
                    && ( (CASP_LCM_LKA_STEER_ASSIST == p_output->lat_status->control_mode)
                         || (CASP_LCM_LKA_PRE_CONTROL == p_output->lat_status->control_mode)))
                {
                    p_output->lat_status->control_mode = CASP_LCM_LCS_HIGH;
                }

                /* ESHIL control mode are not known from LACT, will be handled with LCS mode */
                if (CASP_LCM_LKA_ESHIL == p_output->lat_status->control_mode)
                {
                    if(p_input->lat_planning_output->deactivate_eshil_ctrl)
                    {
                        p_output->lat_status->control_mode = CASP_LCM_NONE;
                    }
                    else
                    {
                        p_output->lat_status->control_mode = CASP_LCM_LKA_ESHIL;
                    }
                }
            }
            else
            {
                g_esab.is_start_none_emer_steering = TRUE;
            }
        }
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
    }

    /* set update count for output */
    if (!is_error)
    {
        p_output->lat_status->valid = TRUE;
    }

    if (FALSE == p_output->lat_status->valid)
    {
        g_esab.last_timestamp_valid = FALSE;
    }
}

static void ProcessEsab(const struct ESAB_input_S *p_input,
                        const struct ESAB_output_S *p_output)
{
    /* check all non feedback inputs */
    if (   (NULL != p_input->host_state_gen)
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        && (NULL != p_input->emergency_steering_profile)
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
        && (NULL != p_input->lat_planning_output)
        && (NULL != p_input->lateral_function_status)
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
        )
    {
        CalculateEsabOutput(p_input, p_output);
    }
    else
    {
        g_esab.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of ESAB_Update() */

        XESAB_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
        XESAB_ERRT(NULL != p_input->emergency_steering_profile, ERRT_HIGH);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
        XESAB_ERRT(NULL != p_input->lat_planning_output, ERRT_HIGH);
        XESAB_ERRT(NULL != p_input->lateral_function_status, ERRT_HIGH);
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
    }
}

static void ResetEsabExecutionData(void)
{
    /* Reset the first call and the last TS valid flags */
    g_esab.last_timestamp_valid = FALSE;
    g_esab.is_start_emer_steering = TRUE;
    g_esab.is_start_none_emer_steering = TRUE;
    g_esab.new_planning_phase = FALSE;

    (void)memset(&g_esab.filtering_data, 0, sizeof(g_esab.filtering_data));

    /* Position of the front bumper in meters (used for all calculations) */
    g_esab.front_bumper_pos_m = ((f32)g_esab.p_variant_config->veh_dimensions.dist_cam_to_rear_axis_cm
                                 + (f32)g_esab.p_variant_config->veh_dimensions.dist_cam_to_front_bumper_cm)
                                * MTLI_CM_TO_M_F32;
}

static f32 LowPassFilter(f32 unfiltered_data, f32 alpha, f32 previous_data)
{
    f32 filtered_data;

    filtered_data = (alpha * unfiltered_data) + ((1.0F - alpha) * previous_data);

    return filtered_data;
}

static f32 DetermineFrom5thOrderPoly(const struct CASP_lat_plan_quintic_poly_S* const p_polys[],
                                     f32 xi, enum esab_lc_poly_out_data_id_E poly_out_id)
{
    f32 fy1,fy2, fyt;
    f32 ret_val;
    f32 x_sum = 1.0F;
    f32 xi1;
    u8 i, pi;

    /* select relevant polynomial path */
    pi = (xi <  p_polys[0]->x_end) ? 0U : 1U;

    xi1 = xi - p_polys[pi]->x_shift;
    switch(poly_out_id)
    {
    case LC_POLY_OUT_YPOS:
        /* determine y with a5*x^5+...a1*x+a0 */
        ret_val = p_polys[pi]->coeffs[0];
        for(i=1U; i<6U; ++i)
        {
            x_sum *= xi1;
            ret_val += (p_polys[pi]->coeffs[i] * x_sum);
        }
        break;

    case LC_POLY_OUT_ANG:
        /* determine 1st derivative y'=5*a5*x^4+...+a1 */
        fy1 = p_polys[pi]->coeffs[1];
        for(i=2U; i<6U; ++i)
        {
            x_sum *= xi1;
            fy1 += ((f32)i * p_polys[pi]->coeffs[i] * x_sum);
        }
        /* determine angle from 1st derivative */
        ret_val = MTLI_AtanF32Rad(fy1);
        break;

    case LC_POLY_OUT_CURV:
        /* determine 1st and 2nd derivative y'=5*a5*x^4+...+a1, y''=5*4*a5*x^3+...+2*a2 */
        fy1 = p_polys[pi]->coeffs[1];
        fy2 = 0.0F;
        for(i=2U; i<6U; ++i)
        {
            fy2 += (((f32)i-1.0F)*(f32)i * p_polys[pi]->coeffs[i] * x_sum);
            x_sum *= xi1;
            fy1 += ((f32)i * p_polys[pi]->coeffs[i] * x_sum);
        }
        /* determine curvature as following: curvature =  fy2./(1+fy1.^2).^(3/2) */
        (void)MTLI_SqrtF32(&fyt,1.0F+(fy1*fy1));
        ret_val = fy2/(fyt*fyt*fyt);
        break;

#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
    default:
        /* COVERAGE */
        /*<< Unreachable default switch case. All valid enum values are handled above. >>*/
        /*do nothing*/
        break;
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
    }

    return ret_val;
}

static si16 ComputeCapAngle10thMrad(const struct CASP_lat_plan_quintic_poly_S* const p_lane_polys[],
                                    const struct CASP_host_state_base_S* const p_host_state_gen,
                                    const struct ESAB_lat_preparation_cfg_S* p_config,
                                    enum esab_inputs_validity_E inputs_usability,
                                    f32 x_m, f32 road_curvature)
{
    /* Total cap Angle of the vehicle in radians */
    f32 cap_angle_total_rad;
    /* Cap Angle of the vehicle in radians, computed form the lane markings' data */
    f32 cap_angle_line_based_rad;
    /* Cap Angle of the vehicle in radians, computed from the yaw rate data */
    f32 cap_angle_ywrt_based_rad = 0.0F;
    /* Yawrate cap angle filter value determined from pole config param */
    f32 ywrt_cap_angle_filter;

    /* Line heading (cap_angle) at some x position: y'(x) = 3ax^2 + 2bx + c */
    cap_angle_line_based_rad = DetermineFrom5thOrderPoly(p_lane_polys,x_m,LC_POLY_OUT_ANG);

    if (ESAB_IV_NEW_INPUTS == inputs_usability)
    {
        if (CAP_YAWRATE_POL_DEACT_THRES >= p_config->ywrt_based_cap_angle_pole)
        {
            /* pole is filtering parameter -> cross over from line based to yaw_rate based cap angle
             * Proposed default value of pole: 0.2Hz. That means a pole value of 0.2*2*PI = 1.26
             */
            /* Calculate cap angle dot */
            cap_angle_ywrt_based_rad = (road_curvature * p_host_state_gen->velocity_long_mps) -
                    MTLI_ConvDegToRad(p_host_state_gen->yaw_rate_degps);

            (void)MTLI_ExpF32(&ywrt_cap_angle_filter, -p_config->ywrt_based_cap_angle_pole * DEFAULT_CYCLE_TIME_S);
             ywrt_cap_angle_filter = 1.0F - ywrt_cap_angle_filter;

            /* calculate cap angle from cap angle dot and high pass filter */
            /* the integral + high pass filter leads again to a low pass filter */
            cap_angle_ywrt_based_rad = LowPassFilter(cap_angle_ywrt_based_rad / p_config->ywrt_based_cap_angle_pole,
                                                     ywrt_cap_angle_filter,
                                                     g_esab.filtering_data.prev_cap_angle_ywrt_based_rad);

            /* Low pass filter the cap angle */
            cap_angle_line_based_rad = LowPassFilter(cap_angle_line_based_rad, ywrt_cap_angle_filter,
                                                     g_esab.filtering_data.prev_cap_angle_line_based_rad);
        }

        /* cap angle = low passed filtered line based cap angle and high passed filtered yaw-rate-based cap-angle */
        cap_angle_total_rad = cap_angle_line_based_rad + cap_angle_ywrt_based_rad;

        /* Filter the cap angle */
        cap_angle_total_rad = LowPassFilter(cap_angle_total_rad,
                                            p_config->cap_angle_filtering_param,
                                            g_esab.filtering_data.previous_cap_angle_rad);
    }
    else
    {
        cap_angle_total_rad = cap_angle_line_based_rad;
    }

    /* Store the values calculated during the current cycle for filtering during the next cycle */
    g_esab.filtering_data.previous_cap_angle_rad        = cap_angle_total_rad;
    g_esab.filtering_data.prev_cap_angle_line_based_rad = cap_angle_line_based_rad;
    g_esab.filtering_data.prev_cap_angle_ywrt_based_rad = cap_angle_ywrt_based_rad;

    return(MTLI_ConvRoundF32ToSi16(cap_angle_total_rad * MTLI_RAD_TO_MRAD_F32 * 10.0F));
}

static f32 DetermineLah2DistRefPath(const struct CASP_lat_plan_quintic_poly_S* const p_ref_polys[],
                                    const struct CASP_host_state_base_S* const p_host_state_gen,
                                    const struct ESAB_lat_preparation_cfg_S* p_config,
                                    enum esab_inputs_validity_E inputs_usability, bool_T deactivate_pos_ctrl)
{
    /* Lateral offset of the reference at lookahead in meters */
    f32 y_ofs_to_ref_lah;
    /* Ego-path-based estimation of the ego position at lookahead in meters */
    f32 y_est_ego_position_lah;
    /* Distance to reference at lookahead */
    f32 y_dist_to_ref_lah;
    /* driven distance in lookahead time*/
    f32 dist_lah;
    /* angle of lookahead position */
    f32 ang_lah;
    /* x position of distance lookahead */
    f32 x_lah;
    /* cosinus of angle half */
    f32 cos_ang_half;

    dist_lah = g_esab.front_bumper_pos_m;
    dist_lah += (p_host_state_gen->velocity_long_mps * p_config->dist2ref_lookahead_time_s);

    /* determine y position of ego circle path based on current yawrate at lookahead positon*/
    if(!MTLI_IsZeroF32(p_host_state_gen->yaw_rate_degps))
    {
        f32 path_radius =p_host_state_gen->velocity_long_mps/MTLI_ConvDegToRad(p_host_state_gen->yaw_rate_degps);
        ang_lah = dist_lah / path_radius;
        (void)MTLI_LimitF32(&ang_lah,-MTLI_PI_F32*0.25F, MTLI_PI_F32*0.25F);
        y_est_ego_position_lah = path_radius *(1.0F - MTLI_CosF32Rad(ang_lah));
    }
    else
    {
        ang_lah = 0.0F;
        y_est_ego_position_lah = 0.0F;
    }

    /* determine y position from the path adapted to lookahead position */
    cos_ang_half = MTLI_CosF32Rad(ang_lah*0.5F);
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
    if (!MTLI_IsZeroF32(cos_ang_half))
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage restore
#endif
    {
        x_lah = dist_lah / cos_ang_half;
    }
    else
    {
        /* COVERAGE */
        /*<< Unreachable else path. cos_ang_half is always positive since ang_lah is limited to [-pi/4, pi/4]. >>*/
        x_lah = dist_lah ;
    }
    y_ofs_to_ref_lah = DetermineFrom5thOrderPoly(p_ref_polys,x_lah,LC_POLY_OUT_YPOS);


    /* Now compute and filter the distance to reference */
    y_dist_to_ref_lah = deactivate_pos_ctrl ? 0.0F : (y_ofs_to_ref_lah - y_est_ego_position_lah);

    if (ESAB_IV_NEW_INPUTS == inputs_usability)
    {
        y_dist_to_ref_lah = LowPassFilter(y_dist_to_ref_lah,
                                          p_config->lah_distance_filtering_param,
                                          g_esab.filtering_data.previous_lah_dist_to_ref_m);
    }
    g_esab.filtering_data.previous_lah_dist_to_ref_m = y_dist_to_ref_lah;

    return(y_dist_to_ref_lah);
}

static f32 DetermineLinLahDistRef2Path(const struct CASP_lat_plan_quintic_poly_S* const p_ref_polys[],
                                       const struct CASP_host_state_base_S* const p_host_state_gen,
                                       const struct ESAB_lat_preparation_cfg_S* p_config,
                                       f32 cap_angle_bump_rad,
                                       enum esab_inputs_validity_E inputs_usability,
                                       bool_T deactivate_pos_ctrl)
{
    /* Distance to reference at lookahead */
    f32 dist_to_ref_lah_m;
    /* look ahead distance */
    f32 lookahead_dist_m;
    /* look ahead time */
    f32 lookahead_time_s;
    /* adjusted cap angle  on bumper level */
    f32 adjusted_cap_angle_bump_rad;



    lookahead_time_s = p_config->lin_lookahead_time_s;

    /* Now compute the lookahead distance, and limit it in the desired range */
    lookahead_dist_m = p_host_state_gen->velocity_long_mps * lookahead_time_s;
    (void)MTLI_LimitF32(&lookahead_dist_m, LIN_LOOKAHEAD_DIST_MIN_M, LIN_LOOKAHEAD_DIST_MAX_M);

    /* Adjust the value of the cap angle to be in the range -pi to pi */
    adjusted_cap_angle_bump_rad = MTLI_GetRadInRange(cap_angle_bump_rad);

    /* The distance to reference at lookahead is the linear extrapolation of the distance at bumper level,
     * assuming the vehicle is driving straight (cap angle based) */
    if (!deactivate_pos_ctrl)
    {
        dist_to_ref_lah_m = DetermineFrom5thOrderPoly(p_ref_polys,g_esab.front_bumper_pos_m,LC_POLY_OUT_YPOS);
    }
    else
    {
        dist_to_ref_lah_m = 0.0F;
    }
    dist_to_ref_lah_m += (lookahead_dist_m * MTLI_TanF32Rad(adjusted_cap_angle_bump_rad));


    /* Filter the distance when relevant (not when we have a first input or a duplicated one) */
    if (ESAB_IV_NEW_INPUTS == inputs_usability)
    {
       dist_to_ref_lah_m = LowPassFilter(dist_to_ref_lah_m,
               p_config->lah_distance_filtering_param,
               g_esab.filtering_data.previous_lah_dist_to_ref_m);
    }
    g_esab.filtering_data.previous_lah_dist_to_ref_m = dist_to_ref_lah_m;

    return(dist_to_ref_lah_m);
}

static void ProcessCurvatureInformation(f32 curvature, si16* radius)
{
    f32 radius_f32;

    /* Protect against division by zero */
    if (!MTLI_IsZeroF32(curvature))
    {
        /* Radius is 1/curvature */
        radius_f32 = 1.0F / curvature;

        /* Check for overflow */
        if ((radius_f32 >= MTLI_SI16_MAX_F32) || (radius_f32 <= MTLI_SI16_MIN_F32))
        {
            *radius = SI16_MAX;
        }
        else
        {
            *radius = MTLI_ConvRoundF32ToSi16(radius_f32);
        }
    }
    else
    {
        *radius = SI16_MAX;
    }
}

static f32 DetermineLahNewPathFac(bool_T* p_new_planning, u32* p_new_path_time, bool_T start_new_planning, f32 lah_recover_time, u32 curr_time)
{
    f32 new_path_fac = 1.0F;
    f32 time_after_new_path;

    if (start_new_planning)
    {
        *p_new_path_time = curr_time;
    }

    if (*p_new_planning)
    {
        time_after_new_path = (f32)MTLI_MinDeltaU32Inl(curr_time, *p_new_path_time) * MTLI_USEC_TO_SEC_F32;
        if (time_after_new_path > lah_recover_time)
        {
            *p_new_planning = FALSE;
        }
        else
        {
            new_path_fac = (lah_recover_time > 0.1F) ? (time_after_new_path / lah_recover_time) : 1.0F;
        }
    }

    return new_path_fac;
}

static void ComputePlanningOutputs(const struct CASP_host_state_base_S* p_host_state_gen,
                                   const struct ESAB_lat_preparation_cfg_S* p_config,
                                   enum esab_inputs_validity_E inputs_usability,
                                   const struct CASP_lat_plan_quintic_poly_S* const p_ref_polynomials[],
                                   struct CASP_lat_status_S* const p_lat_status_output,
                                   bool_T l_hold_reference, bool_T deactivate_pos_ctrl, bool_T is_new_path_set)
{
    /* Distance to reference */
    f32 dist_to_ref_m;
    /* Curvature of the road in 1/m */
    f32 road_curvature;
    /* Distance to reference */
    f32 dist_to_ref_lah_m;
    /* Curvature of the road in 1/m */
    f32 road_curvature_lah;
    /* Cap (or heading) angle of the vehicle at lookahead */
    f32 cap_angle_lah_rad;
    /* x value to use for the polynomial calculations in meters */
    f32 x_m;
    /* new path lookahead time factor after path reset by new maneuver planning */
    f32 new_path_fac;

    /* Holding reference flag comes from planning */
    if(l_hold_reference)
    {
        /* These outputs should freeze the last calculated value */
        p_lat_status_output->cap_angle_10th_mrad =
                MTLI_ConvRoundF32ToSi16(g_esab.filtering_data.previous_cap_angle_rad * MTLI_RAD_TO_MRAD_F32 * 10.0F);
        p_lat_status_output->look_ahead_cap_angle_10th_mrad =
                MTLI_ConvRoundF32ToSi16(g_esab.filtering_data.previous_lah_cap_angle_rad * MTLI_RAD_TO_MRAD_F32 * 10.0F);
        p_lat_status_output->look_ahead_y_dist_cm =
                MTLI_ConvRoundF32ToSi16(g_esab.filtering_data.previous_lah_dist_to_ref_m * MTLI_M_TO_CM_F32);
        p_lat_status_output->dist_to_reference_cm =
                MTLI_ConvRoundF32ToSi16(g_esab.filtering_data.previous_dist_to_ref_m * MTLI_M_TO_CM_F32);
        ProcessCurvatureInformation(g_esab.filtering_data.previous_curvature,&p_lat_status_output->curve_radius_m);
        ProcessCurvatureInformation(g_esab.filtering_data.previous_lah_curvature,&p_lat_status_output->curve_radius_lah_m);
    }
    else
    {
        /************************ Compute the bumper level outputs ************************/
        /**********************************************************************************/
        /* Here use the position of the front bumper for the calculations */
        x_m = g_esab.front_bumper_pos_m;

        /* lane_curvature = Curvature of lane (positive when turning left) */
        /* Line curvature (line_curvature) at front bumper: y''(x) = 6ax + 2b [1/m] */
        road_curvature = DetermineFrom5thOrderPoly(p_ref_polynomials,x_m,LC_POLY_OUT_CURV);

        if (ESAB_IV_NEW_INPUTS == inputs_usability)
        {
            /* Filter the curvature */
            road_curvature = LowPassFilter(road_curvature, p_config->curvature_filtering_param,
                g_esab.filtering_data.previous_curvature);
        }
        g_esab.filtering_data.previous_curvature   = road_curvature;

        /* Process the curvature to determine the radius */
        ProcessCurvatureInformation(road_curvature, &p_lat_status_output->curve_radius_m);

        /* Compute the cap angle from the reference polynomial */
        p_lat_status_output->cap_angle_10th_mrad =
                ComputeCapAngle10thMrad(p_ref_polynomials, p_host_state_gen, p_config,
                                        inputs_usability, x_m, road_curvature);

        /* Determine the distance to reference at front bumper level using the reference polynomial */
        if (!deactivate_pos_ctrl)
        {
            dist_to_ref_m = DetermineFrom5thOrderPoly(p_ref_polynomials,x_m,LC_POLY_OUT_YPOS);
        }
        else
        {
            dist_to_ref_m = 0.0F;
        }

        /* Filter the distance to reference */
        if (ESAB_IV_NEW_INPUTS == inputs_usability)
        {
            dist_to_ref_m = LowPassFilter(dist_to_ref_m,
                    p_config->distance_filtering_param,
                    g_esab.filtering_data.previous_dist_to_ref_m);
        }
        g_esab.filtering_data.previous_dist_to_ref_m = dist_to_ref_m;

        /* The distance to reference is in meters, convert to centimeters */
        p_lat_status_output->dist_to_reference_cm = MTLI_ConvRoundF32ToSi16(dist_to_ref_m * MTLI_M_TO_CM_F32);


        /************************** Compute the lookahead outputs *************************/
        /**********************************************************************************/

        /* Line heading (cap_angle) at some x position: y'(x) = 3ax^2 + 2bx + c */
        x_m = g_esab.front_bumper_pos_m + (p_host_state_gen->velocity_long_mps * p_config->cap_angle_lah_time_s);
        cap_angle_lah_rad = DetermineFrom5thOrderPoly(p_ref_polynomials,x_m,LC_POLY_OUT_ANG);

        g_esab.new_planning_phase = g_esab.new_planning_phase || is_new_path_set;
        new_path_fac = DetermineLahNewPathFac(&g_esab.new_planning_phase, &g_esab.new_path_timestamp_us,
                                              is_new_path_set, p_config->lah_curvature_recover_time_s,
                                              p_host_state_gen->timestamp_us);

        /* lane_curvature = Curvature of lane (positive when turning left) */
        /* Line curvature (line_curvature) at front bumper: y''(x) = 6ax + 2b [1/m] */
        x_m = g_esab.front_bumper_pos_m + (p_host_state_gen->velocity_long_mps *p_config->curve_radius_lah_time_s * new_path_fac);
        road_curvature_lah = DetermineFrom5thOrderPoly(p_ref_polynomials,x_m,LC_POLY_OUT_CURV);

        if (ESAB_IV_NEW_INPUTS == inputs_usability)
        {
            /* Low pass filter the lookahead cap angle */
            cap_angle_lah_rad = LowPassFilter(cap_angle_lah_rad,
                   p_config->lah_cap_angle_filtering_param,
                            g_esab.filtering_data.previous_lah_cap_angle_rad);
            /* Filter the curvature */
            road_curvature_lah = LowPassFilter(road_curvature_lah,
                    p_config->lah_curvature_filtering_param,
                    g_esab.filtering_data.previous_lah_curvature);
        }
        g_esab.filtering_data.previous_lah_cap_angle_rad = cap_angle_lah_rad;
        g_esab.filtering_data.previous_lah_curvature     = road_curvature_lah;

        p_lat_status_output->look_ahead_cap_angle_10th_mrad =
                MTLI_ConvRoundF32ToSi16(cap_angle_lah_rad * MTLI_RAD_TO_MRAD_F32 * 10.0F);
        /* reference cap angle for LACT is cap_angle_10th_mrad -> to use lah term reference has do been overwritten(when mode activated) */
        if(1U == g_esab.config.use_lah_cap_angle)
        {
            p_lat_status_output->cap_angle_10th_mrad = p_lat_status_output->look_ahead_cap_angle_10th_mrad;
        }
        ProcessCurvatureInformation(road_curvature_lah, &p_lat_status_output->curve_radius_lah_m);

        /* Overwrite curve radius_m with lah curve_radius for output */
        if(0U == g_esab.config.use_split_curv_radius)
        {
            p_lat_status_output->curve_radius_m = p_lat_status_output->curve_radius_lah_m;
        }

        if(0U == p_config->dist2ref_use_lin_lookahead)
        {
            /* Determine the lookahead distance to reference based on ego path estimation */
            dist_to_ref_lah_m = DetermineLah2DistRefPath(p_ref_polynomials, p_host_state_gen,p_config, inputs_usability, deactivate_pos_ctrl);
        }
        else
        {
            /* Use a linear extrapolation approach for calculating the lookahead distance to reference */
            dist_to_ref_lah_m = DetermineLinLahDistRef2Path(p_ref_polynomials, p_host_state_gen, p_config,
                                                            (f32)p_lat_status_output->cap_angle_10th_mrad / 10000.0F,
                                                            inputs_usability, deactivate_pos_ctrl);
        }


        /* The distance to reference is in meters, convert to centimeters */
        p_lat_status_output->look_ahead_y_dist_cm = MTLI_ConvRoundF32ToSi16(dist_to_ref_lah_m * MTLI_M_TO_CM_F32);
    }
}





/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

void ESAB_Init(void)
{
    /* Reset that worker configurations were set. */
    g_esab.config_is_set = FALSE;
    g_esab.var_config_is_set = FALSE;

    g_esab.status = CASP_SC_ERROR;
    g_esab.error = CASP_EC_SETUP_INCOMPLETE;
}

bool_T ESAB_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources (this structure is used in all other workers too). */
        g_esab.p_variant_config = p_config;
        g_esab.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XESAB_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}

void ESAB_GetConfig(struct ESAB_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (g_esab.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_esab.config;
        }
        else
        {
            /* Return default config */         
            GetDefaultEsabConfig(p_config);

        }
    }
    else
    {
        XESAB_ERRT(FALSE, ERRT_HIGH);
    }
}

bool_T ESAB_SetConfig(const struct ESAB_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if(NULL != p_config)
    {
        g_esab.config = *p_config;
        g_esab.config_is_set = TRUE;
        config_valid = TRUE;

    }
    else
    {
        XESAB_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

void ESAB_Reset(void)
{
    if(   (g_esab.var_config_is_set)
       && (g_esab.config_is_set))
    {
        g_esab.update_count = 0U;
        g_esab.status = CASP_SC_STANDBY;
        g_esab.error = CASP_EC_NONE;      
        ResetEsabExecutionData();
    }
    else
    {
        g_esab.status = CASP_SC_ERROR;
        g_esab.error = CASP_EC_CONFIG_INVALID;
    }
}

void ESAB_Update(const struct ESAB_input_S input,
                 struct ESAB_output_S output)
{
    /* invalidate all output */
    SetEsabOutputInvalid(&output);

    if (CASP_SC_STANDBY == g_esab.status)
    {
        /* check all outputs */
        if(NULL != output.lat_status)
        {
            g_esab.status = CASP_SC_UPDATING;
            ProcessEsab(&input, &output);
            ++g_esab.update_count;

            if (CASP_SC_ERROR != g_esab.status)
            {
                g_esab.status = CASP_SC_STANDBY;
            }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
            else
            {
                /* COVERAGE */
                /*<< Unreachable false condition. ProcessEsab and CalculateEsabOutput do not change status to ERROR. >>*/
            }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
        }
        else
        {
            g_esab.error = CASP_EC_OUTPUT_NULL;
            g_esab.status = CASP_SC_ERROR;
            XESAB_ERRT(NULL != output.lat_status, ERRT_HIGH);
        }
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
    else if (CASP_SC_ERROR != g_esab.status)
    {
        /* COVERAGE */
        /*<< Unreachable condition because g_esab.status can only be STANDBY or ERROR. >>*/
        /* it is not expected to have parallel execution */
        g_esab.error = CASP_EC_NOT_IN_STANDBY;
        g_esab.status = CASP_SC_ERROR;
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
    else
    {
        /* keep old error code */
    }
}

enum CASP_status_code_E ESAB_GetState(void)
{
    return g_esab.status;
}

enum CASP_error_code_E ESAB_GetError(void)
{
    enum CASP_error_code_E ret_val = g_esab.error;

    if(CASP_SC_ERROR != g_esab.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_esab.error = CASP_EC_NONE;
    }
    return ret_val;
}

#ifdef XESAB_DBG_ENABLE
void ESAB_GetDebugData(struct ESAB_dbg_data_S* p_dbg_data)
{
    if(NULL != p_dbg_data)
    {
        p_dbg_data->dummy = 0;
    }
    else
    {
        XESAB_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif

/**
 * end of doxygen command ingroup
 * \}
 */
