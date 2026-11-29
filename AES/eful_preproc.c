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
 * \file eful_preproc.c
 * \ingroup EFUL
 * \brief EFUL - Emergency Function Logic
 *
 * Source:    eful_preproc.c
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
#include "eful_preproc.h"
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
/**
 * \brief Convert from 10th to 1th Resolution and SEC to MSEC
 *
 * \verification
 * \vrevw
 */
#define EFUL_10TH_S_TO_MSEC 100U

/**
 * \brief Conversion constant for resolution.
 * \verification
 * \vrevw
 */
#define EFUL_10TH_TO_1TH_RES 0.1F
#define EFUL_100TH_TO_1TH_RES 0.01F

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/**
 * \brief Information about the timer
 */
struct timer_data_S
{
    /**
     * Start time in microseconds
     */
    u32 start_time_us;
    /**
     * Indicates that timer is on or off
     */
    bool_T timer_on;
};

/**
 * \brief Structure to group driver overrule related information
 */
struct driver_overrule_data_S
{
    /**
     * Steering torque timer by driver overrule
     */
    struct timer_data_S steering_torque;
    /**
     * Gas pedal pressed timer by driver overrule
     */
    struct timer_data_S gas_pedal;
    /**
     * Brake pressed timer by driver overrule
     */
    struct timer_data_S brake_pressed;
};

/**
 * \brief Structure to group driver evasion related information
 */
struct driver_evasion_data_S
{
    /**
     * start time for driver evasion direction
     */
    u32 start_time_us;
    /**
     * Final evasion direction by driver
     */
    enum CASP_side_E maneuver;
    /**
     * Start evasion direction by driver
     */
    enum CASP_side_E start_maneuver;
    /**
     * Start evasion direction for return path by driver
     */
    enum CASP_side_E start_ret_maneuver;
    /**
     * flag indicating that driver evasion direction is set
     */
    bool_T is_set;
    /**
     * TODO
     */
    bool_T is_ret_str_dir_set;
    /**
     * Indicates that timer is on or off
     */
    bool_T timer_on;
};

/**
 * \brief Structure to group collision target related information
 */
struct collision_target_data_S
{
    /**
     * timer for collison target passed
     */
    struct timer_data_S passed;
    /**
     * timer for collision target lost
     */
    struct timer_data_S lost;
    /**
     * Track ID from collision target
     */
    u8 current_track_id;
    /**
     * Track ID from collision target
     */
    enum CASP_classification_E classification;
    /**
     * indicator for collision target is ahead
     */
    bool_T still_ahead;


};

/**
 * \brief The preprocessing static data - struct definition
 */
struct eful_preproc_S
{
    /**
     * variant configuration
     */
    const struct CASP_variant_cfg_S *p_variant_cfg;
    /**
     * worker configuration
     */
    const struct EFUL_cfg_S *p_cfg;
    /**
     * Driver overrule data
     */
    struct driver_overrule_data_S driver_overrule;
    /**
     * Driver evasion direction data
     */
    struct driver_evasion_data_S evasion_direction;
    /**
     * Collision target data
     */
    struct collision_target_data_S collision_target;
    /**
     * Timer for maximum emergency steering maneuver
     */
    struct timer_data_S max_procedure;
    /**
     * Timer of checking objects in the near of the host vehicle for no lane scenario
     */
    struct timer_data_S adjacent_lane_crossed_timer;
    /**
     * Timer data for the duration in WAIT-State
     */
    struct timer_data_S wait_state_duration;
    /**
     * Timer data for the duration in HEADING_ALIGNMENT State
     */
    struct timer_data_S heading_align_duration;
    /**
     * Timer data for the return evasive direction decision time
     */
    struct timer_data_S return_evasive_dir_dec_time;
    /**
     * Timer data for the return evasive direction decision time
     */
    u16 max_allow_lat_disp_prev_cm;
    /**
     * Previous flag of speed range for vehicle
     */
    bool_T veh_speed_range_flag_prev;
    /**
     * Previous flag for relative speed range for vehicle
     */
    bool_T veh_rel_speed_range_flag_prev;
    /**
     * Previous flag of speed range for motorbike
     */
    bool_T bike_speed_range_flag_prev;
    /**
     * Previous flag for relative speed range for motorbike
     */
    bool_T bike_rel_speed_range_flag_prev;
    /**
     * Previous flag of speed range for VRU
     */
    bool_T vru_speed_range_flag_prev;
    /**
     * Previous flag for speed within valid range
     */
    bool_T speed_range_flag_prev;
    /**
     * Previous flag for lane width within valid range
     */
    bool_T lane_width_flag_prev;
    /**
     * Previous flag for adjacent lane crossed
     */
    bool_T adjacent_lane_crossed_prev;
    /**
     * Previous flag for lateral acceleration
     */
    bool_T is_lat_acceleration_valid_prev;
    /**
     * Previous flag of speed range for vehicle
     */
    bool_T is_no_lane_scenario_valid_prev;
    /**
     * Previous flag for maximimum allowed lateral displacement
     */
    bool_T is_max_allow_lat_disp_valid_prev;
    /**
     * Previous flag for head-on target speed within valid range
     * 
     */
    bool_T head_on_speed_valid_prev;
    /**
     * Previous flag for head-on target distance within valid range
     */
    bool_T head_on_dist_valid_prev;
    /**
     * Previous flag for head-on target angle within valid range
     */
    bool_T head_on_angle_valid_prev;
    /**
     * Previous flag for head-on target lateral velocity within valid range
     */
    bool_T head_on_lat_vel_valid_prev;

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
static struct eful_preproc_S g_eful_preproc = {0};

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
static bool_T CheckRange(u16 value,
                         u16 lower_in_th,
                         u16 lower_out_th,
                         u16 higher_in_th,
                         u16 higher_out_th,
                         bool_T flag_prev);
static void GetSpeedRange(const struct EFUL_input_S *p_input,
                          struct EFUL_preprocessing_S *p_preproc);
static bool_T GetLaneWidthRange(const struct EFUL_input_S *p_input);
static bool_T CheckLatAcceleration(const struct EFUL_input_S *p_input);
static bool_T GetAebTriggerSource(const struct EFUL_input_S *p_input);
static bool_T IsHeadOnTarget(const struct EFUL_input_S *p_input);
static bool_T EvaluateHeadOnTarget(const struct EFUL_input_S *p_input,
                                   struct EFUL_preprocessing_S *p_preproc);
static bool_T EvaluateAesScenario(const struct EFUL_input_S *p_input, struct EFUL_preprocessing_S *p_preproc, enum CASP_ess_state_info_E ess_state);
static bool_T EvaluateTargetForEvasiveSteering(const struct EFUL_input_S *p_input,
                                               struct EFUL_preprocessing_S *p_preproc);
static bool_T EvaluateEssScenario(const struct EFUL_input_S *p_input,
                                  struct EFUL_preprocessing_S *p_preproc,
                                  enum CASP_ess_state_info_E ess_state);
static enum CASP_side_E DetermineDrivEvasionDirection(const struct EFUL_input_S *p_input,
                                                                          enum CASP_ess_state_info_E ess_state,
                                                                          const struct EFUL_preprocessing_S *p_preproc);
static bool_T DetermineEssNoLaneScenario(const struct EFUL_input_S *p_input,
                                         enum CASP_side_E driv_evas_dir_maneuver,
                                         enum CASP_ess_state_info_E ess_state);
static u16 GetMaxAllowLateralDis(const struct EFUL_input_S *p_input,
                                 enum CASP_side_E driv_evas_dir_maneuver,
                                 enum CASP_ess_state_info_E ess_state,
                                 bool_T is_no_lane_scenario_valid);
static bool_T CheckAdjLaneCrossed(const struct EFUL_input_S *p_input,
                                  enum CASP_side_E driv_evas_dir_maneuver,
                                  enum CASP_ess_state_info_E ess_state,
                                  bool_T is_no_lane_scenario_valid);
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
static bool_T EvaluateCollisionRiskAdjLane(const struct EFUL_input_S *p_input,
                                           enum CASP_side_E driv_evas_dir_maneuver,
                                           bool_T adjacent_lane_crossed);
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */
static bool_T EvaluateAdjacentLane(const struct EFUL_input_S *p_input,
                                   const struct EFUL_preprocessing_S *p_preproc_data,
                                   enum CASP_side_E driv_evas_dir_maneuver,
                                   bool_T adjacent_lane_crossed,
                                   bool_T is_no_lane_scenario_valid);
static bool_T GetManeuverComplete(const struct EFUL_input_S *p_input,
                                  bool_T collision_target_still_ahead);
static bool_T RunTimer(const struct EFUL_input_S *p_input,
                       struct timer_data_S *p_data,
                       f32 threshold_ms,
                       bool_T is_active);
static bool_T GetDriverOverruleFlag(const struct EFUL_input_S *p_input,
                                    struct EFUL_preprocessing_S *p_preproc);
static bool_T GetDrivingDirectionValid(const struct EFUL_input_S *p_input);
static bool_T GetCollTargetLost(const struct EFUL_input_S *p_input,
                                bool_T collision_target_still_ahead);
static bool_T GetCollTargetChange(const struct EFUL_input_S *p_input,
                                  u8 current_track_id,
                                  enum CASP_ess_state_info_E ess_state);
static bool_T GetHandsOffFlag(const struct EFUL_input_S *p_input);
static bool_T GetMaxProcedureDurationOver(const struct EFUL_input_S *p_input,
                                          enum CASP_ess_state_info_E ess_state);
static bool_T CheckWaitTimeLimit(const struct EFUL_input_S *p_input,
                                 enum CASP_ess_state_info_E ess_state);
static bool_T EvaluateReturnToPath(const struct EFUL_input_S *p_input,
                                   bool_T is_ret_str_direction_set);
static void ArbitrateSpeedRange(enum CASP_classification_E coll_target_classification,
                                struct EFUL_preprocessing_S *p_preproc);
INLINE static f32 GetElapsedTimeMs(u32 start_time_us, u32 end_time_us);
static enum CASP_emer_steer_mode_E DetermineEvasiveSteeringMode(const struct EFUL_input_S *p_input,
                                                                const struct EFUL_preprocessing_S *p_preproc,
                                                                const struct EFUL_feedback_data_S *p_feedback);
static bool_T DetermineCollTargetStillAhead(const struct EFUL_input_S *p_input,
                                            enum CASP_ess_state_info_E ess_state);
static bool_T DetermineTtcSteerReached(const struct EFUL_input_S *p_input);
static bool_T GetEgoPassedCollisionTarget(const struct EFUL_input_S *p_input);
static bool_T CheckHeadingAlignTimeLimit(const struct EFUL_input_S *p_input,
                                         enum CASP_ess_state_info_E ess_state);
INLINE static bool_T isTrue(u8 val);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
    /******************************************************************************/
    /*                       Definition of local functions */
    /******************************************************************************/

    /******************************************************************************/
    /*                      Definition of exported functions */
    /******************************************************************************/

/**
 * \brief Check if value is within valid range
 *
 * \param[in] value:         current value
 * \param[in] lower_in_th:   threshold for lower in
 * \param[in] lower_out_th:  threshold for lower out
 * \param[in] higher_in_th:  threshold for higher in
 * \param[in] higher_out_th: threshold for higher out
 * \param[in] flag_prev:     flag from previous cycle
 * \return flag: TRUE if value is within valid range, otherwise FALSE
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T CheckRange(u16 value,
                         u16 lower_in_th,
                         u16 lower_out_th,
                         u16 higher_in_th,
                         u16 higher_out_th,
                         bool_T flag_prev)
{
    bool_T flag;

    /* TODO: Adapt Data type from function argument */
    const bool_T out_of_range =    (value < lower_out_th)
                                || (value > higher_out_th);

    const bool_T in_range =    (value >= lower_in_th)
                            && (value <= higher_in_th);

    if (TRUE == out_of_range)
    {
        flag = FALSE;
    }
    else if (TRUE == in_range)
    {
        flag = TRUE;
    }
    else
    {
        flag = flag_prev;
    }

    return flag;
}

/**
 * \brief Check if speed of the vehicle is within the valid range.
 *
 * \param[in] p_input: Input of the worker
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 648}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 649}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 880}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 881}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static void GetSpeedRange(const struct EFUL_input_S *p_input,
                          struct EFUL_preprocessing_S *p_preproc)
{
    u16 abs_rel_speed_kmph;
    si16 rel_speed_kmph = MTLI_ConvRoundF32ToSi16(((f32)p_input->collision_target_info->abs_speed_cmps * MTLI_CMPS_TO_KPH_F32)
                                                    - (p_input->host_state_gen->velocity_long_mps * MTLI_MPS_TO_KPH_F32));

    /* Consider only negative relative speed*/
    abs_rel_speed_kmph = (rel_speed_kmph < 0) ? MTLI_AbsSi16(rel_speed_kmph) : U16_MAX;

    f32 display_speed = (f32)p_input->hmi_input->displayed_speed_100th * 0.01F;

    if (CASP_SU_MILES == p_input->hmi_input->speed_unit)
    {
        /* If conditions correct then the unit is miles per hour (mph) */
        display_speed *= MTLI_MILES_TO_KM_F32;
    }

    /* speed range check for vehicle */
    p_preproc->veh_speed_range_flag = CheckRange( MTLI_ConvRoundF32ToU16(display_speed),
                                                (u16)g_eful_preproc.p_cfg->veh_lower_in_kmph,
                                                (u16)g_eful_preproc.p_cfg->veh_lower_out_kmph,
                                                (u16)g_eful_preproc.p_cfg->veh_higher_in_kmph,
                                                (u16)g_eful_preproc.p_cfg->veh_higher_out_kmph,
                                                g_eful_preproc.veh_speed_range_flag_prev);

    g_eful_preproc.veh_speed_range_flag_prev = p_preproc->veh_speed_range_flag;

    /* reletive speed range check for vehicle */
    p_preproc->veh_rel_speed_range_flag = CheckRange(abs_rel_speed_kmph,
                                                     0U,
                                                     0U,
                                                     (u16)g_eful_preproc.p_cfg->veh_rel_higher_in_kmph,
                                                     (u16)g_eful_preproc.p_cfg->veh_rel_higher_out_kmph,
                                                     g_eful_preproc.veh_rel_speed_range_flag_prev);

    g_eful_preproc.veh_rel_speed_range_flag_prev = p_preproc->veh_rel_speed_range_flag;

    /* speed range check for motorbike */
    p_preproc->bike_speed_range_flag = CheckRange( MTLI_ConvRoundF32ToU16(display_speed),
                                                 (u16)g_eful_preproc.p_cfg->bike_lower_in_kmph,
                                                 (u16)g_eful_preproc.p_cfg->bike_lower_out_kmph,
                                                 (u16)g_eful_preproc.p_cfg->bike_higher_in_kmph,
                                                 (u16)g_eful_preproc.p_cfg->bike_higher_out_kmph,
                                                 g_eful_preproc.bike_speed_range_flag_prev);

    g_eful_preproc.bike_speed_range_flag_prev = p_preproc->bike_speed_range_flag;

    /* reletive speed range check for motorbike */
    p_preproc->bike_rel_speed_range_flag = CheckRange(abs_rel_speed_kmph,
                                                      0U,
                                                      0U,
                                                      (u16)g_eful_preproc.p_cfg->bike_rel_higher_in_kmph,
                                                      (u16)g_eful_preproc.p_cfg->bike_rel_higher_out_kmph,
                                                      g_eful_preproc.bike_rel_speed_range_flag_prev);

    g_eful_preproc.bike_rel_speed_range_flag_prev = p_preproc->bike_rel_speed_range_flag;

    /* speed range check for vru */
    p_preproc->vru_speed_range_flag = CheckRange( MTLI_ConvRoundF32ToU16(display_speed),
                                                (u16)g_eful_preproc.p_cfg->vru_lower_in_kmph,
                                                (u16)g_eful_preproc.p_cfg->vru_lower_out_kmph,
                                                (u16)g_eful_preproc.p_cfg->vru_higher_in_kmph,
                                                (u16)g_eful_preproc.p_cfg->vru_higher_out_kmph,
                                                g_eful_preproc.vru_speed_range_flag_prev);

    g_eful_preproc.vru_speed_range_flag_prev = p_preproc->vru_speed_range_flag;
}

/**
 * \brief Check if the lane width is within the valid range.
 *
 * \param[in] p_input: Input of the worker
 * \return lane width flag
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 650}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 652}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 653}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 882}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetLaneWidthRange(const struct EFUL_input_S *p_input)
{
    bool_T lane_width_flag;
    bool_T no_lane_scenario =    isTrue(g_eful_preproc.p_cfg->is_ess_no_lanes_allowed)
                              && (CASP_LQ_DETECTED != p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L].quality)
                              && (CASP_LQ_DETECTED != p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R].quality);

    if (no_lane_scenario)
    {
        lane_width_flag = TRUE;
    }
    else
    {
        lane_width_flag = CheckRange(p_input->common_lat_act_data->stable_lane_width_cm,
                                     g_eful_preproc.p_cfg->lanewidth_min_in_cm,
                                     g_eful_preproc.p_cfg->lanewidth_min_out_cm,
                                     g_eful_preproc.p_cfg->lanewidth_max_in_cm,
                                     g_eful_preproc.p_cfg->lanewidth_max_out_cm,
                                     g_eful_preproc.lane_width_flag_prev);
    }

    g_eful_preproc.lane_width_flag_prev = lane_width_flag;

    return lane_width_flag;
}

/**
 * \brief Checking if lateral acceleration is in valid range
 *
 * \param[in] p_input: Input of the worker
 * \return is_lat_acceleration_valid
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T CheckLatAcceleration(const struct EFUL_input_S *p_input)
{
    bool_T is_lat_acceleration_valid ;

    if(   (g_eful_preproc.evasion_direction.start_maneuver != CASP_SIDE_UNKNOWN)
       || g_eful_preproc.evasion_direction.is_set)
    {
      is_lat_acceleration_valid = TRUE;
    }
    else
    {
        
      is_lat_acceleration_valid = CheckRange(MTLI_AbsSi16(p_input->host_state_gen->acceleration_lat_mmpss),
                                                        0U,
                                                        0U,
                                                        (u16)g_eful_preproc.p_cfg->max_lat_acc_threshold_in_dmpss * 100U,
                                                        (u16)g_eful_preproc.p_cfg->max_lat_acc_threshold_out_dmpss * 100U,
                                                        g_eful_preproc.is_lat_acceleration_valid_prev);
    }

    g_eful_preproc.is_lat_acceleration_valid_prev = is_lat_acceleration_valid;

    return is_lat_acceleration_valid;
}

/**
 * \brief Check the detection source of aeb
 *
 * \param[in] p_input: Input of the worker
 * \param[in] ess_state: Current State of ESS
 * \return aeb_trigger_source
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1071}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetAebTriggerSource(const struct EFUL_input_S *p_input)
{
    bool_T aeb_trigger_source;

    if (isTrue(g_eful_preproc.p_cfg->is_sim_aeb_warning_or_braking))
    {
        aeb_trigger_source = TRUE;
    }
    else
    {
        aeb_trigger_source =    (CASP_ATS_FC_ONLY == p_input->aeb_ess_input->aeb_trigger_source)
                             || (CASP_ATS_FUSION == p_input->aeb_ess_input->aeb_trigger_source);
    }

    return aeb_trigger_source;
}
/**
 * \brief Check if the target is head-on
 *
 * \param[in] p_input: Input of the worker
 * \return is_head_on: TRUE if target is head-on, otherwise FALSE
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T IsHeadOnTarget(const struct EFUL_input_S *p_input) 
{  
    /* Target is physically oncoming Target must be moving against us at least ~10 kph */
    bool_T target_is_oncoming =
        (p_input->collision_target_info->long_speed_cmps < MTLI_ConvRoundF32ToSi16(-10.0F * MTLI_KPH_TO_CMPS_F32));

    return target_is_oncoming;
}

/**
 * \brief Evaluate if the AES scenario conditions are valid.
 *
 * \param[in] p_input: Input of the worker
 * \param[in,out] p_preproc: Preprocessing data of the worker
 * \param[in] ess_state: Current State of ESS
 * \return is_valid: TRUE if AES scenario conditions are valid, otherwise FALSE
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T EvaluateAesScenario(const struct EFUL_input_S *p_input, 
                                  struct EFUL_preprocessing_S *p_preproc, 
                                  enum CASP_ess_state_info_E ess_state)
{
    bool_T is_valid = FALSE;
    if (   (CASP_ESI_AVAILABLE == ess_state) 
        || (CASP_ESI_READY_TO_ASSIST == ess_state))
    {
        if (isTrue(g_eful_preproc.p_cfg->is_aes_enabled))
        {
            if (p_preproc->is_head_on_target)
            {
                if (isTrue(g_eful_preproc.p_cfg->is_aes_head_on_enabled))
                {
                    is_valid = EvaluateHeadOnTarget(p_input, p_preproc);
                }
            }
            else
            {
                is_valid = EvaluateTargetForEvasiveSteering(p_input, p_preproc);
            }
        }
    }
    if (is_valid)
    {
        g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
        g_eful_preproc.collision_target.classification = p_input->collision_target_info->classification;
    }
    else 
    {
        if ((CASP_ESI_DISABLED == ess_state) 
        || (CASP_ESI_FAIL == ess_state) 
        || (CASP_ESI_SUSPEND == ess_state))
        {
            g_eful_preproc.collision_target.current_track_id = U8_MAX;
            g_eful_preproc.collision_target.classification = CASP_C_UNKNOWN;
        }
    }

    p_preproc->current_track_id = g_eful_preproc.collision_target.current_track_id;
    return is_valid;
}

/**
 * \brief Evaluate if the Head-On Target conditions are valid (Speed, Distance,
 * Angle, Lat Velocity). Uses CheckRange to apply hysteresis (In/Out thresholds)
 * automatically.
 *
 * \param[in] p_input: Input of the worker
 * \param[out] p_preproc: Preprocessing data of the worker
 * \return is_valid: TRUE if target parameters are within valid ranges.
 */
static bool_T EvaluateHeadOnTarget(const struct EFUL_input_S *p_input,
                                   struct EFUL_preprocessing_S *p_preproc) 
{
    bool_T is_valid = FALSE;
    bool_T speed_valid = FALSE;
    bool_T dtc_valid = FALSE;
    bool_T angle_valid = FALSE;
    bool_T lat_vel_valid = FALSE;
    bool_T head_on_lat_vel_valid = FALSE;
    bool_T head_on_angle_valid = FALSE;

    f32 display_speed_kph;
    f32 abs_rel_obj_angle_deg;
    const enum CASP_classification_E classification = p_input->collision_target_info->classification;

    /* 1. Prepare Inputs */
    display_speed_kph = (f32)p_input->hmi_input->displayed_speed_100th * EFUL_100TH_TO_1TH_RES;
    if (CASP_SU_MILES == p_input->hmi_input->speed_unit)
    {
        display_speed_kph *= MTLI_MILES_TO_KM_F32;
    }

    abs_rel_obj_angle_deg = MTLI_AbsF32(MTLI_ConvRadTo180Deg(
        (f32)p_input->collision_target_info->box.orientation_mrad *
        MTLI_MRAD_TO_RAD_F32));

    /* 2. Evaluate based on Classification */
    switch (classification)
    {
    case CASP_C_CAR:
    case CASP_C_TRUCK:
    case CASP_C_MOTORBIKE:
    {
        bool_T lat_vel_dir_opposite = FALSE;
        const bool_T target_moves_right_rel_to_ego = p_input->collision_target_info->lat_speed_cmps < 0;
        const enum CASP_side_E steering_allowed = p_input->aes_ess_free_path->steering_allowed_in_lane;

        if (CASP_SIDE_LEFT == steering_allowed)
        {
            lat_vel_dir_opposite = target_moves_right_rel_to_ego;
        }
        else if (CASP_SIDE_RIGHT == steering_allowed)
        {
            lat_vel_dir_opposite = !target_moves_right_rel_to_ego;
        }
        else
        {
            /* steering_allowed is None */
        }

        if (classification == CASP_C_MOTORBIKE)
        {
            speed_valid = CheckRange(MTLI_ConvRoundF32ToU16(display_speed_kph),
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_bike_lower_in_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_bike_lower_out_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_bike_higher_in_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_bike_higher_out_kmph,
                                     g_eful_preproc.head_on_speed_valid_prev);

            dtc_valid = CheckRange(MTLI_ConvRoundF32ToU16((f32)p_input->collision_target_info->distance_to_collision_cm * MTLI_CM_TO_M_F32),
                                    0U, 0U, g_eful_preproc.p_cfg->headon_cfg.head_on_bike_stable_dtc_in_m,
                                    g_eful_preproc.p_cfg->headon_cfg.head_on_bike_stable_dtc_out_m,
                                    g_eful_preproc.head_on_dist_valid_prev);
        }
        else /* CASP_C_CAR or CASP_C_TRUCK */
        {
            speed_valid = CheckRange(MTLI_ConvRoundF32ToU16(display_speed_kph),
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_veh_lower_in_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_veh_lower_out_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_veh_higher_in_kmph,
                                     g_eful_preproc.p_cfg->headon_cfg.head_on_veh_higher_out_kmph,
                                     g_eful_preproc.head_on_speed_valid_prev);

            dtc_valid = CheckRange(MTLI_ConvRoundF32ToU16((f32)p_input->collision_target_info->distance_to_collision_cm * MTLI_CM_TO_M_F32),
                                    0U, 0U, g_eful_preproc.p_cfg->headon_cfg.head_on_veh_stable_dtc_in_m,
                                    g_eful_preproc.p_cfg->headon_cfg.head_on_veh_stable_dtc_out_m,
                                    g_eful_preproc.head_on_dist_valid_prev);
        }

        /* Angle and Lateral Velocity checks are common for VEHICLE and BIKE */
        angle_valid = CheckRange(MTLI_ConvRoundF32ToU16(abs_rel_obj_angle_deg),
                                 180U - (u16)g_eful_preproc.p_cfg->headon_cfg.head_on_veh_angle_in_deg,
                                 180U - (u16)g_eful_preproc.p_cfg->headon_cfg.head_on_veh_angle_out_deg,
                                 180U, 180U, g_eful_preproc.head_on_angle_valid_prev);

        lat_vel_valid = CheckRange(MTLI_ConvRoundF32ToU16(MTLI_AbsF32((f32)p_input->collision_target_info->lat_speed_cmps)),
                                   0U, 0U,
                                   MTLI_ConvRoundF32ToU16(g_eful_preproc.p_cfg->headon_cfg.head_on_veh_lat_vel_in_mps * MTLI_M_TO_CM_F32),
                                   MTLI_ConvRoundF32ToU16(g_eful_preproc.p_cfg->headon_cfg.head_on_veh_lat_vel_out_mps * MTLI_M_TO_CM_F32),
                                   g_eful_preproc.head_on_lat_vel_valid_prev);

        if (p_input->collision_target_info->valid && speed_valid && dtc_valid)
        {
            /*For AES scenarios, ignore the Head-On target angle and lateral velocity if traveling opposite to
             * steering_allowed_in_lane*/
            if (isTrue(g_eful_preproc.p_cfg->is_aes_head_on_enabled) && lat_vel_dir_opposite)
            {
                is_valid = TRUE;
                head_on_lat_vel_valid = TRUE;
                head_on_angle_valid = TRUE;
            }
            else
            {
                is_valid = angle_valid && lat_vel_valid;
                head_on_lat_vel_valid = lat_vel_valid;
                head_on_angle_valid = angle_valid;
            }
        }

        if (is_valid)
        {
            g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
            g_eful_preproc.collision_target.classification = classification;
        }
        break;
    }
    case CASP_C_PEDESTRIAN:
    case CASP_C_BICYCLE:
    {
        u16 dist_in_m;
        u16 dist_out_m;
        f32 angle_th_deg;

        speed_valid = CheckRange(MTLI_ConvRoundF32ToU16(display_speed_kph),
                                 g_eful_preproc.p_cfg->headon_cfg.head_on_vru_lower_in_kmph,
                                 g_eful_preproc.p_cfg->headon_cfg.head_on_vru_lower_out_kmph,
                                 g_eful_preproc.p_cfg->headon_cfg.head_on_vru_higher_in_kmph,
                                 g_eful_preproc.p_cfg->headon_cfg.head_on_vru_higher_out_kmph,
                                 g_eful_preproc.head_on_speed_valid_prev);

        if (classification == CASP_C_PEDESTRIAN)
        {
            dist_in_m = g_eful_preproc.p_cfg->headon_cfg.head_on_pd_stable_dtc_in_m;
            dist_out_m = g_eful_preproc.p_cfg->headon_cfg.head_on_pd_stable_dtc_out_m;
        }
        else /* CASP_C_BICYCLE */
        {
            dist_in_m = g_eful_preproc.p_cfg->headon_cfg.head_on_bicyc_stable_dtc_in_m;
            dist_out_m = g_eful_preproc.p_cfg->headon_cfg.head_on_bicyc_stable_dtc_out_m;
        }

        dtc_valid = CheckRange(
            MTLI_ConvRoundF32ToU16((f32)p_input->collision_target_info->distance_to_collision_cm * MTLI_CM_TO_M_F32), 
            0U, 
            0U, 
            dist_in_m, 
            dist_out_m, 
            g_eful_preproc.head_on_dist_valid_prev);
        
        angle_th_deg = (f32)g_eful_preproc.p_cfg->headon_cfg.pd_abs_rel_angle_max_th_deg;
        angle_valid = abs_rel_obj_angle_deg <= (180.0F - angle_th_deg);

        is_valid = speed_valid && dtc_valid && angle_valid && p_input->collision_target_info->valid;

        head_on_lat_vel_valid = TRUE;
        head_on_angle_valid = angle_valid;

        if (is_valid)
        {
            g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
            g_eful_preproc.collision_target.classification = classification;
        }
        break;
    }
    case CASP_C_UNKNOWN:
    case CASP_C_NA:
    case CASP_C_BOUNDARY:
    case CASP_C_ANIMAL:
    case CASP_C_RESERVED:
    case CASP_C_TRAVERSABLE:
    case CASP_C_UNDER_DRIVEABLE:
    default:
        g_eful_preproc.collision_target.current_track_id = U8_MAX;
        g_eful_preproc.collision_target.classification = CASP_C_UNKNOWN;
        break;
    }

    /* 3. Update Preprocessing Flags */
    p_preproc->head_on_dist_valid = dtc_valid;
    p_preproc->head_on_angle_valid = head_on_angle_valid;
    p_preproc->head_on_lat_vel_valid = head_on_lat_vel_valid;
    p_preproc->is_target_class_supported =    (classification == CASP_C_CAR)
                                           || (classification == CASP_C_TRUCK)
                                           || (classification == CASP_C_MOTORBIKE)
                                           || (classification == CASP_C_PEDESTRIAN)
                                           || (classification == CASP_C_BICYCLE);

    /* 4. Update History Flags */
    g_eful_preproc.head_on_speed_valid_prev = speed_valid;
    g_eful_preproc.head_on_dist_valid_prev = dtc_valid;
    g_eful_preproc.head_on_angle_valid_prev = angle_valid;
    g_eful_preproc.head_on_lat_vel_valid_prev = lat_vel_valid;

    return is_valid;
}

/**
 * \brief Determine ESS Scenario
 *
 * \param[in]  p_input:   Input of the worker
 * \param[in]  ess_state: Current state of ESS
 * \param[out] p_preproc: Output of the worker
 * \return ess_scenario_valid: TRUE if it is a valid ess scenario, otherwise
 * FALSE
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1409}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1410}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1411}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1745}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1746}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1747}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1748}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1749}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1750}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1751}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1752}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1753}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T EvaluateTargetForEvasiveSteering(const struct EFUL_input_S *p_input,
                                               struct EFUL_preprocessing_S *p_preproc)
{
    bool_T is_valid = FALSE;

    const f32 abs_rel_obj_angle_deg =
        MTLI_AbsF32(MTLI_ConvRadTo180Deg((f32)p_input->collision_target_info->box.orientation_mrad * MTLI_MRAD_TO_RAD_F32));

    switch (p_input->collision_target_info->classification)
    {
        case CASP_C_CAR:
            p_preproc->is_target_class_supported = TRUE;
            if (   (p_input->collision_target_info->distance_to_collision_cm > 0)
                && (p_preproc->veh_speed_range_flag)
                && (p_preproc->veh_rel_speed_range_flag))
            {
                is_valid = p_input->collision_target_info->valid;
                g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
                g_eful_preproc.collision_target.classification = CASP_C_CAR;
            }
            break;

        case CASP_C_TRUCK:
            p_preproc->is_target_class_supported = isTrue(g_eful_preproc.p_cfg->is_ess_large_vehicle_allowed);
            if (   isTrue(g_eful_preproc.p_cfg->is_ess_large_vehicle_allowed)
                && (p_input->collision_target_info->distance_to_collision_cm > 0)
                && (p_preproc->veh_speed_range_flag)
                && (p_preproc->veh_rel_speed_range_flag))
            {
                is_valid = p_input->collision_target_info->valid;
                g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
                g_eful_preproc.collision_target.classification = CASP_C_TRUCK;
            }
            break;

        case CASP_C_MOTORBIKE:
            p_preproc->is_target_class_supported = isTrue(g_eful_preproc.p_cfg->is_ess_ptw_allowed);
            if (   isTrue(g_eful_preproc.p_cfg->is_ess_ptw_allowed)
                && (p_input->collision_target_info->distance_to_collision_cm > 0)
                && (p_preproc->bike_speed_range_flag)
                && (p_preproc->bike_rel_speed_range_flag))
            {
                is_valid = p_input->collision_target_info->valid;
                g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
                g_eful_preproc.collision_target.classification = CASP_C_MOTORBIKE;
            }
            break;

        case CASP_C_PEDESTRIAN:
        {
            p_preproc->is_target_class_supported = isTrue(g_eful_preproc.p_cfg->is_ess_vru_allowed);
            const bool_T angle_valid = (   (   isTrue(g_eful_preproc.p_cfg->is_ess_crossing_pd_allowed)
                                            && (abs_rel_obj_angle_deg <= (f32)g_eful_preproc.p_cfg->pd_cross_abs_rel_ang_max_th_deg))
                                        || (abs_rel_obj_angle_deg <= (f32)g_eful_preproc.p_cfg->pd_abs_rel_angle_max_th_deg));
            p_preproc->head_on_angle_valid = angle_valid;
            if (   isTrue(g_eful_preproc.p_cfg->is_ess_vru_allowed)
                && (p_input->collision_target_info->distance_to_collision_cm > 0)
                && (p_preproc->vru_speed_range_flag)
                && angle_valid)
            {
                is_valid = p_input->collision_target_info->valid;
                g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
                g_eful_preproc.collision_target.classification = CASP_C_PEDESTRIAN;
            }
            break;
        }

        case CASP_C_BICYCLE:
        {
            p_preproc->is_target_class_supported = isTrue(g_eful_preproc.p_cfg->is_ess_vru_allowed);
            const bool_T angle_valid = (abs_rel_obj_angle_deg <= (f32)g_eful_preproc.p_cfg->bicyc_abs_rel_angle_max_th_deg);
            p_preproc->head_on_angle_valid = angle_valid;
            if (   isTrue(g_eful_preproc.p_cfg->is_ess_vru_allowed)
                && (p_input->collision_target_info->distance_to_collision_cm > 0)
                && (p_preproc->vru_speed_range_flag)
                && angle_valid)
            {
                is_valid = p_input->collision_target_info->valid;
                g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
                g_eful_preproc.collision_target.classification = CASP_C_BICYCLE;
            }
            break;
        }

        case CASP_C_UNKNOWN:
        case CASP_C_NA:
        case CASP_C_BOUNDARY:
        case CASP_C_ANIMAL:
        case CASP_C_RESERVED:
        case CASP_C_TRAVERSABLE:
        case CASP_C_UNDER_DRIVEABLE:
        default:
            p_preproc->is_target_class_supported = FALSE;
            g_eful_preproc.collision_target.current_track_id = U8_MAX;
            g_eful_preproc.collision_target.classification = CASP_C_UNKNOWN;
            break;
    }

    return is_valid;
}

static bool_T EvaluateEssScenario(const struct EFUL_input_S *p_input,
                                  struct EFUL_preprocessing_S *p_preproc,
                                  enum CASP_ess_state_info_E ess_state)
{
    bool_T ess_scenario_valid = FALSE;


    if (p_preproc->is_head_on_target)
    {
        if (   (CASP_ESI_AVAILABLE == ess_state)
            || (CASP_ESI_READY_TO_ASSIST == ess_state)) /* Activation checks only */
        {     

            if (isTrue(g_eful_preproc.p_cfg->is_ess_head_on_enabled))
                {
                    ess_scenario_valid = EvaluateHeadOnTarget(p_input, p_preproc);
                }
        }
        else 
        {
            if ( (CASP_ESI_DISABLED == ess_state) 
            || (CASP_ESI_FAIL == ess_state) 
            || (CASP_ESI_SUSPEND == ess_state))
            {
                g_eful_preproc.collision_target.current_track_id = U8_MAX;
                g_eful_preproc.collision_target.classification = CASP_C_UNKNOWN;
            }
        }
    }

    else /* Non-head-on target */
    {
        if (CASP_ESI_AVAILABLE == ess_state) 
        {
            ess_scenario_valid = EvaluateTargetForEvasiveSteering(p_input, p_preproc);
        }
    }
        /* If valid, store the target info. Otherwise, cleanup in inactive states */
    if (ess_scenario_valid)
    {
        g_eful_preproc.collision_target.current_track_id = p_input->collision_target_info->track_id;
        g_eful_preproc.collision_target.classification = p_input->collision_target_info->classification;
    }
    else 
    {
        if ( (CASP_ESI_DISABLED == ess_state) 
            || (CASP_ESI_FAIL == ess_state) 
            || (CASP_ESI_SUSPEND == ess_state))
        {
            g_eful_preproc.collision_target.current_track_id = U8_MAX;
            g_eful_preproc.collision_target.classification = CASP_C_UNKNOWN;
        }
    }

    p_preproc->current_track_id = g_eful_preproc.collision_target.current_track_id;
    return ess_scenario_valid;
}
/**
 * \brief Calculate the Driver Evasion Direction Manouever
 *
 * \param[in] p_input:   Input of the worker
 * \param[in] ess_state: Current state of ESS
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1368}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1369}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1370}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static enum CASP_side_E DetermineDrivEvasionDirection(const struct EFUL_input_S *p_input,
                                                                          enum CASP_ess_state_info_E ess_state, 
                                                                          const struct EFUL_preprocessing_S *p_preproc)
{
    f32 elapsed_time_ms;
    enum CASP_side_E driv_evas_dir_maneuver;
    enum CASP_side_E return_driv_evas_dir_maneuver;
    bool_T left_evasiv_direction, right_evasiv_direction;
    bool_T is_ret_str_th_passed;
    bool_T is_ret_str_dec_time_passed;

    if (ess_state == CASP_ESI_READY_TO_ASSIST)
    {
        if (!g_eful_preproc.evasion_direction.is_set)
        {
            left_evasiv_direction = (p_input->host_state_gen->steer_wheel_angle_vel_ddegps >= (si16)g_eful_preproc.p_cfg->str_speed_th_10th_degps)
                                    && (p_input->host_state_gen->steer_wheel_angle_ddeg >= (si16)g_eful_preproc.p_cfg->str_angle_th_10th_deg)
                                    && (p_input->host_state_gen->steer_wheel_torque_mnm >= (si16)g_eful_preproc.p_cfg->str_trq_th_mnm);

            right_evasiv_direction = (p_input->host_state_gen->steer_wheel_angle_vel_ddegps <= -(si16)g_eful_preproc.p_cfg->str_speed_th_10th_degps)
                                     && (p_input->host_state_gen->steer_wheel_angle_ddeg <= -(si16)g_eful_preproc.p_cfg->str_angle_th_10th_deg)
                                     && (p_input->host_state_gen->steer_wheel_torque_mnm <= -(si16)g_eful_preproc.p_cfg->str_trq_th_mnm);

            if (isTrue(g_eful_preproc.p_cfg->test_ignore_coll_trgt))
            {
                left_evasiv_direction = left_evasiv_direction
                                        && (CASP_BI_RIGHT == p_input->veh_input_signals->ext_veh_input_signals.blinker_info);

                right_evasiv_direction = right_evasiv_direction
                                         && (CASP_BI_LEFT == p_input->veh_input_signals->ext_veh_input_signals.blinker_info);
            }

            if (left_evasiv_direction &&
                ((CASP_SIDE_LEFT == p_input->hmi_input->lat_input.ess.driver_evasive_steering_status) ||
                 (CASP_SIDE_UNKNOWN == p_input->hmi_input->lat_input.ess.driver_evasive_steering_status)))
            {
                driv_evas_dir_maneuver = CASP_SIDE_LEFT;
            }
            else if (right_evasiv_direction &&
                     ((CASP_SIDE_RIGHT == p_input->hmi_input->lat_input.ess.driver_evasive_steering_status) ||
                      (CASP_SIDE_UNKNOWN == p_input->hmi_input->lat_input.ess.driver_evasive_steering_status)))
            {
                driv_evas_dir_maneuver = CASP_SIDE_RIGHT;
            }
            else
            {
                if (p_preproc->evasive_steering_mode == CASP_ESM_AES_IN_LANE)
                {
                    if (p_input->aes_ess_free_path->steering_allowed_in_lane == CASP_SIDE_LEFT)
                    {
                        driv_evas_dir_maneuver = CASP_SIDE_LEFT;
                    }
                    else if (p_input->aes_ess_free_path->steering_allowed_in_lane == CASP_SIDE_RIGHT)
                    {
                        driv_evas_dir_maneuver = CASP_SIDE_RIGHT;
                    }
                    else
                    {
                        driv_evas_dir_maneuver = CASP_SIDE_UNKNOWN;
                    }
                }
                else
                {
                    driv_evas_dir_maneuver = CASP_SIDE_UNKNOWN;
                }
            }

            /* For AES maneuvers (no driver input), set direction immediately.
             * For ESS maneuvers (driver input detected), use the timer to debounce the action. */
            if (!(left_evasiv_direction || right_evasiv_direction) &&
                (driv_evas_dir_maneuver != CASP_SIDE_UNKNOWN) &&
                (p_preproc->evasive_steering_mode == CASP_ESM_AES_IN_LANE))
            {
                /* AES case: Set direction immediately */
                g_eful_preproc.evasion_direction.maneuver = driv_evas_dir_maneuver;
                g_eful_preproc.evasion_direction.is_set = TRUE;
                g_eful_preproc.evasion_direction.start_ret_maneuver = g_eful_preproc.evasion_direction.maneuver;
                g_eful_preproc.evasion_direction.timer_on = FALSE;
                g_eful_preproc.evasion_direction.start_time_us = 0U;
            }
            else
            {
                /* ESS case: Use existing timer logic to debounce driver input */
                if (driv_evas_dir_maneuver != g_eful_preproc.evasion_direction.maneuver)
                {
                    if ((!g_eful_preproc.evasion_direction.timer_on)
                        || (g_eful_preproc.evasion_direction.start_maneuver != driv_evas_dir_maneuver))
                    {
                        /* Timer on and set the current timestap */
                        g_eful_preproc.evasion_direction.start_time_us = p_input->host_state_gen->timestamp_us;
                        g_eful_preproc.evasion_direction.timer_on = TRUE;

                        /* Set the first start driver evasion direction */
                        g_eful_preproc.evasion_direction.start_maneuver = driv_evas_dir_maneuver;
                    }
                    else
                    {
                        elapsed_time_ms = GetElapsedTimeMs(g_eful_preproc.evasion_direction.start_time_us,
                                                           p_input->host_state_gen->timestamp_us);

                        if (elapsed_time_ms >= (f32)g_eful_preproc.p_cfg->dec_time_driver_evas_dir_ms)
                        {
                            /* Set current driver evasion direction after elapsed time is over */
                            g_eful_preproc.evasion_direction.maneuver = driv_evas_dir_maneuver;
                            g_eful_preproc.evasion_direction.is_set = TRUE;
                            g_eful_preproc.evasion_direction.start_ret_maneuver = g_eful_preproc.evasion_direction.maneuver;

                            /* Timer off and reset */
                            g_eful_preproc.evasion_direction.timer_on = FALSE;
                            g_eful_preproc.evasion_direction.start_time_us = 0U;
                        }
                    }
                }
                else
                {
                    /* Timer off and reset */
                    g_eful_preproc.evasion_direction.timer_on = FALSE;
                    g_eful_preproc.evasion_direction.start_time_us = 0U;
                }
            }
        }
        /* If direction is already set, do nothing to maintain the value. */
    }
    else if (CASP_ESI_EVASION_ASSIST == ess_state)
    {
        /* Direction is sticky during active evasion, do nothing. */
    }
    else if (   (CASP_ESI_WAIT == ess_state)
             && !g_eful_preproc.evasion_direction.is_ret_str_dir_set)
    {
        if (g_eful_preproc.evasion_direction.start_ret_maneuver != CASP_SIDE_UNKNOWN)
        {
            /* Reset direction evasion state*/
            g_eful_preproc.evasion_direction.maneuver = CASP_SIDE_UNKNOWN;

            if (CASP_SIDE_LEFT == g_eful_preproc.evasion_direction.start_ret_maneuver)
            {
                is_ret_str_th_passed=    (p_input->host_state_gen->steer_wheel_angle_vel_ddegps <= -(si16)g_eful_preproc.p_cfg->str_speed_ret_th_10th_degps)
                                      && (p_input->host_state_gen->steer_wheel_angle_ddeg <= -(si16)g_eful_preproc.p_cfg->str_angle_ret_th_10th_deg);

                return_driv_evas_dir_maneuver = CASP_SIDE_RIGHT;
            }
            else
            {
                is_ret_str_th_passed =    (p_input->host_state_gen->steer_wheel_angle_vel_ddegps >= (si16)g_eful_preproc.p_cfg->str_speed_ret_th_10th_degps)
                                       && (p_input->host_state_gen->steer_wheel_angle_ddeg >= (si16)g_eful_preproc.p_cfg->str_angle_ret_th_10th_deg);

                return_driv_evas_dir_maneuver = CASP_SIDE_LEFT;
            }

            is_ret_str_dec_time_passed = RunTimer(p_input,
                                                  &g_eful_preproc.return_evasive_dir_dec_time,
                                                  (f32)g_eful_preproc.p_cfg->dec_time_driver_evas_dir_ms,
                                                  is_ret_str_th_passed);

            if (is_ret_str_dec_time_passed)
            {
                g_eful_preproc.evasion_direction.maneuver = return_driv_evas_dir_maneuver;
                g_eful_preproc.evasion_direction.is_ret_str_dir_set = TRUE;
                g_eful_preproc.evasion_direction.start_ret_maneuver = CASP_SIDE_UNKNOWN;
            }
        }
        else
        {
            g_eful_preproc.return_evasive_dir_dec_time.timer_on= FALSE;
            g_eful_preproc.return_evasive_dir_dec_time.start_time_us = 0U;
        }
    }
    else 
    {
        if (  (CASP_ESI_AVAILABLE == ess_state)
                || (CASP_ESI_DISABLED == ess_state)
                || (CASP_ESI_FAIL == ess_state)
                || (CASP_ESI_SUSPEND == ess_state) ) /*Handle all other non-active states*/
        {
            g_eful_preproc.evasion_direction.is_set = FALSE;
            g_eful_preproc.evasion_direction.start_maneuver = CASP_SIDE_UNKNOWN;
            g_eful_preproc.evasion_direction.maneuver = CASP_SIDE_UNKNOWN;
            g_eful_preproc.evasion_direction.start_ret_maneuver = CASP_SIDE_UNKNOWN;
            g_eful_preproc.evasion_direction.is_ret_str_dir_set = FALSE;
            
        }
        /*Timer off and Reset*/
        g_eful_preproc.evasion_direction.timer_on = FALSE;
        g_eful_preproc.evasion_direction.start_time_us = 0U;
        g_eful_preproc.return_evasive_dir_dec_time.timer_on = FALSE;
        g_eful_preproc.return_evasive_dir_dec_time.start_time_us = 0U;
}

    return g_eful_preproc.evasion_direction.maneuver;
}
/**
 * \brief Check if it is a no lane scenario
 *
 * \param[in] p_input:                Input of the worker
 * \param[in] driv_evas_dir_maneuver: Direction of the evasive maneuver
 * \param[in] ess_state:              Current ESS state
 * \return is_ess_no_lane_valid: True if ess no lane scenario is vaild, otherwise not
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T DetermineEssNoLaneScenario(const struct EFUL_input_S *p_input,
                                         enum CASP_side_E driv_evas_dir_maneuver,
                                         enum CASP_ess_state_info_E ess_state)
{
    bool_T is_ess_no_lane_valid;

    if (   (CASP_SIDE_UNKNOWN != driv_evas_dir_maneuver)
        && (CASP_ESI_READY_TO_ASSIST == ess_state))
    {
        const struct CASP_boundary_S *next;
        const struct CASP_boundary_S *next_next;
        si16 dist_re_cm;

        if (CASP_SIDE_RIGHT == driv_evas_dir_maneuver)
        {
            next = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R];
            next_next = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_RR];
            dist_re_cm = p_input->ess_activation_data->dist_right_re_cm;
        }
        else
        {
            next = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L];
            next_next = &p_input->road_model->boundaries[CASP_BOUNDARY_IDX_LL];
            dist_re_cm = p_input->ess_activation_data->dist_left_re_cm;
        }

        if (   (next->quality != CASP_LQ_DETECTED)
            && (next_next->quality != CASP_LQ_DETECTED)
            && (dist_re_cm != SI16_MAX))
        {
            is_ess_no_lane_valid = TRUE;
        }
        else
        {
            is_ess_no_lane_valid = g_eful_preproc.is_no_lane_scenario_valid_prev;
        }
    }
    else
    {
        /* Reset */
        if (   (CASP_ESI_DISABLED == ess_state)
            || (CASP_ESI_FAIL == ess_state)
            || (CASP_ESI_SUSPEND == ess_state))
        {
            is_ess_no_lane_valid = FALSE;
        }
        else
        {
            is_ess_no_lane_valid = g_eful_preproc.is_no_lane_scenario_valid_prev;
        }
    }

    g_eful_preproc.is_no_lane_scenario_valid_prev = is_ess_no_lane_valid;

    return is_ess_no_lane_valid;
}

/**
 * \brief Maximum Allowed Lateral Displacement For No Lane Scenario
 *
 * \param[in] p_input:                   Input of the worker
 * \param[in] driv_evas_dir_maneuver:    Direction of the evasive maneuver
 * \param[in] ess_state:                 Current ESS state
 * \param[in] is_no_lane_scenario_valid: Input of no lane scenario
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static u16 GetMaxAllowLateralDis(const struct EFUL_input_S *p_input,
                                 enum CASP_side_E driv_evas_dir_maneuver,
                                 enum CASP_ess_state_info_E ess_state,
                                 bool_T is_no_lane_scenario_valid)
{
    si16 dist_re_cm;
    u16 abs_dist_re_cm;
    u16 max_allow_lat_disp_no_lanes_cm = 0U;
    bool_T is_valid;

    if (   (CASP_SIDE_UNKNOWN != driv_evas_dir_maneuver)
        && is_no_lane_scenario_valid)
    {
        dist_re_cm = (CASP_SIDE_RIGHT == driv_evas_dir_maneuver) ? p_input->ess_activation_data->dist_right_re_cm
                                                                : p_input->ess_activation_data->dist_left_re_cm;

        abs_dist_re_cm = (dist_re_cm > 0) ? MTLI_AbsSi16(dist_re_cm) : 0U;

        is_valid = CheckRange(abs_dist_re_cm,
                              (u16)g_eful_preproc.p_cfg->min_activatable_clear_in_dm * 10U,
                              (u16)g_eful_preproc.p_cfg->min_activatable_clear_out_dm * 10U,
                              U16_MAX,
                              U16_MAX,
                              g_eful_preproc.is_max_allow_lat_disp_valid_prev);

        if (CASP_ESI_EVASION_ASSIST == ess_state)
        {
            max_allow_lat_disp_no_lanes_cm = g_eful_preproc.max_allow_lat_disp_prev_cm;
        }
        else
        {
            max_allow_lat_disp_no_lanes_cm = is_valid ? MTLI_MinU16(abs_dist_re_cm, (u16)g_eful_preproc.p_cfg->min_activatable_clear_in_dm * 10U) : 0U;
        }

        g_eful_preproc.is_max_allow_lat_disp_valid_prev = is_valid;
    }

    /* Reset */
    if (   (CASP_ESI_DISABLED == ess_state)
        || (CASP_ESI_FAIL == ess_state)
        || (CASP_ESI_SUSPEND == ess_state))
    {
        g_eful_preproc.is_max_allow_lat_disp_valid_prev = FALSE;
    }

    g_eful_preproc.max_allow_lat_disp_prev_cm = max_allow_lat_disp_no_lanes_cm;

    return max_allow_lat_disp_no_lanes_cm;
}

/**
 * \brief Check if adjacent lane is crossed
 *
 * \param[in] p_input:                Input of the worker
 * \param[in] driv_evas_dir_maneuver: Current evasion direction by driver
 * \param[in] ess_state:              Current state of ESS
 * \return adjacent_lane_crossed: TRUE if adjacent lane is crossed, otherwise FALSE
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1154}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T CheckAdjLaneCrossed(const struct EFUL_input_S *p_input,
                                  enum CASP_side_E driv_evas_dir_maneuver,
                                  enum CASP_ess_state_info_E ess_state,
                                  bool_T is_no_lane_scenario_valid)
{
    bool_T adjacent_lane_crossed;
    bool_T is_time_passed;

    if (   (CASP_ESI_READY_TO_ASSIST != ess_state)
        && (CASP_ESI_EVASION_ASSIST != ess_state)
        && (CASP_ESI_RETURN_TO_PATH != ess_state)
        && (   (CASP_ESI_WAIT == ess_state)
            && (!g_eful_preproc.evasion_direction.is_ret_str_dir_set)))
    {
        adjacent_lane_crossed = FALSE;
    }
    else
    {
        if (is_no_lane_scenario_valid)
        {
            is_time_passed = RunTimer(p_input,
                                      &g_eful_preproc.adjacent_lane_crossed_timer,
                                      (f32)g_eful_preproc.p_cfg->adj_lane_check_duration_ms,
                                      is_no_lane_scenario_valid);

            if (is_time_passed)
            {
                adjacent_lane_crossed = TRUE;
            }
            else
            {
                adjacent_lane_crossed = g_eful_preproc.adjacent_lane_crossed_prev;
            }
        }
        else
        {
            if (   (   (CASP_LCD_CROSSING_LEFT == p_input->common_lat_act_data->ego_line_crossing_status)
                    && (CASP_SIDE_LEFT == driv_evas_dir_maneuver))
                || (   (CASP_LCD_CROSSING_RIGHT == p_input->common_lat_act_data->ego_line_crossing_status)
                    && (CASP_SIDE_RIGHT == driv_evas_dir_maneuver)))
            {
                adjacent_lane_crossed = TRUE;
            }
            else
            {
                adjacent_lane_crossed = g_eful_preproc.adjacent_lane_crossed_prev;
            }
        }
    }

    g_eful_preproc.adjacent_lane_crossed_prev = adjacent_lane_crossed;

    /* Reset Timer */
    if (!is_no_lane_scenario_valid)
    {
        g_eful_preproc.adjacent_lane_crossed_timer.timer_on = FALSE;
    }

    return adjacent_lane_crossed;
}

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
/**
 * \brief Evaluate the collision risk of the adjacent lane based on the driver evasion direction.
 *        If adjacent lane is crossed then not consider this function anymore
 *
 * \param[in] p_input:                Input of the worker
 * \param[in] driv_evas_dir_maneuver: Current evasion direction by driver
 * \param[in] adjacent_lane_crossed:  True, if adjacent lane is crossed
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1075}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T EvaluateCollisionRiskAdjLane(const struct EFUL_input_S *p_input,
                                           enum CASP_side_E driv_evas_dir_maneuver,
                                           bool_T adjacent_lane_crossed)
{
    si16 front_obj_dtc_cm, rear_obj_dtc_cm;
    u16 front_obj_ttc_ms, rear_obj_ttc_ms;
    bool_T is_side_object_present;
    bool_T obj_adj_lane_front_detected, obj_adj_lane_rear_detected;
    bool_T pot_coll_detected = FALSE;

    const f32 host_speed_cmpms = (f32)p_input->veh_input_signals->speed_sensor_input.vehicle_speed_cmps * MTLI_MSEC_TO_SEC_F32;

    if (   (CASP_SIDE_UNKNOWN != driv_evas_dir_maneuver)
        && !isTrue(g_eful_preproc.p_cfg->test_ignore_coll_trgt)
        && !adjacent_lane_crossed)
    {
        if (CASP_SIDE_LEFT == driv_evas_dir_maneuver)
        {
            front_obj_dtc_cm = p_input->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_dtc_cm;
            rear_obj_dtc_cm = p_input->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_dtc_cm;

            front_obj_ttc_ms = p_input->adj_lane_obj_info->obj_coll_info_left_lane.front_obj_ttc_ms;
            rear_obj_ttc_ms = p_input->adj_lane_obj_info->obj_coll_info_left_lane.rear_obj_ttc_ms;

            is_side_object_present = p_input->adj_lane_obj_info->obj_coll_info_left_lane.is_side_object_present;
        }
        else
        {
            front_obj_dtc_cm = p_input->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_dtc_cm;
            rear_obj_dtc_cm = p_input->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_dtc_cm;

            front_obj_ttc_ms = p_input->adj_lane_obj_info->obj_coll_info_right_lane.front_obj_ttc_ms;
            rear_obj_ttc_ms = p_input->adj_lane_obj_info->obj_coll_info_right_lane.rear_obj_ttc_ms;

            is_side_object_present = p_input->adj_lane_obj_info->obj_coll_info_right_lane.is_side_object_present;
        }

        obj_adj_lane_front_detected =    (  (f32)front_obj_dtc_cm
                                          < ((f32)g_eful_preproc.p_cfg->front_adj_obj_time_gap_min_ms * host_speed_cmpms))
                                      || (front_obj_ttc_ms < g_eful_preproc.p_cfg->front_adj_obj_ttc_min_ms);

        obj_adj_lane_rear_detected =    (  (f32)rear_obj_dtc_cm
                                         < ((f32)g_eful_preproc.p_cfg->rear_adj_obj_time_gap_min_ms* host_speed_cmpms))
                                     || (rear_obj_ttc_ms < g_eful_preproc.p_cfg->rear_adj_obj_ttc_min_ms);

        if (   is_side_object_present
            || obj_adj_lane_front_detected
            || obj_adj_lane_rear_detected)
        {
            pot_coll_detected = TRUE;
        }
    }

    return pot_coll_detected;
}
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */

/**
 * \brief Check the adjacent lane based on driver steering direction.
 *
 * \param[in] p_input: Input of the worker
 * \return adjacent_lane_valid: TRUE, if hands off time expired the threshold
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1074}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T EvaluateAdjacentLane(const struct EFUL_input_S *p_input,
                                   const struct EFUL_preprocessing_S *p_preproc_data,
                                   enum CASP_side_E driv_evas_dir_maneuver,
                                   bool_T adjacent_lane_crossed,
                                   bool_T is_no_lane_scenario_valid)
{

    bool_T adjacent_lane_invalid = FALSE;
    if (   (CASP_SIDE_UNKNOWN != driv_evas_dir_maneuver)
        && !adjacent_lane_crossed
        && !is_no_lane_scenario_valid)
    {
        enum CASP_adj_lane_type_E adj_lane_type;
        bool_T adj_lane_not_driveable;
        bool_T adj_lane_not_crossable;
        bool_T oncoming_lane_is_forbidden = FALSE; /* Our final result for oncoming checks */

        if (CASP_SIDE_RIGHT == driv_evas_dir_maneuver)
        {
            adj_lane_type = p_input->ess_activation_data->adj_lane_type_right;
            adj_lane_not_driveable = !p_input->ess_activation_data->is_right_lane_drivable;
            adj_lane_not_crossable = !p_input->ess_activation_data->is_right_lane_bound_crossable;
        }
        else /* Handles LEFT maneuver */
        {
            adj_lane_type = p_input->ess_activation_data->adj_lane_type_left;
            adj_lane_not_driveable = !p_input->ess_activation_data->is_left_lane_drivable;
            adj_lane_not_crossable = !p_input->ess_activation_data->is_left_lane_bound_crossable;
        }

        /*
         * MODE-DEPENDENT ONCOMING LOGIC
         */
        /* CASE 1: The maneuver is driver-initiated (ESS) */
        if (CASP_ESM_ESS == p_preproc_data->evasive_steering_mode)
        {
            /* If the "master switch" is OFF AND it's an oncoming lane, it's forbidden. */
            if ((0U == g_eful_preproc.p_cfg->is_ess_on_oncoming_adj_lane_enabled) 
            && (CASP_ALT_ONCOMING_LANE == adj_lane_type))
            {
                oncoming_lane_is_forbidden = TRUE;
            }
            /* If the switch is ENABLED, we must perform the real-time TTC check. */
            else 
            {
#if (F_AD_ONCD_INFO == F_DAS_ON)
                if (((CASP_SIDE_LEFT == driv_evas_dir_maneuver) 
                && (p_input->oncoming_vehicle_info->oncoming_left_lane.oncoming_veh_in_adjacent_lane) 
                && (p_input->oncoming_vehicle_info->oncoming_left_lane.oncoming_vehicle_ttc_ms < 
                    (u32)g_eful_preproc.p_cfg->oncoming_adj_lane_obj_ttc_ms)) 
                || ((CASP_SIDE_RIGHT == driv_evas_dir_maneuver) 
                && (p_input->oncoming_vehicle_info->oncoming_right_lane.oncoming_veh_in_adjacent_lane) 
                && (p_input->oncoming_vehicle_info->oncoming_right_lane.oncoming_vehicle_ttc_ms < 
                    (u32)g_eful_preproc.p_cfg->oncoming_adj_lane_obj_ttc_ms)))
                {
                    /* Dynamic threat detected! */
                    oncoming_lane_is_forbidden = TRUE;
                }
                else
                {
                    /* No dynamic threat detected. Lane is allowed. */
                    oncoming_lane_is_forbidden = FALSE;
                }
#endif /* (F_AD_ONCD_INFO == F_DAS_ON) */
            }
        }
        else 
        {
            if (CASP_ALT_ONCOMING_LANE == adj_lane_type)
            {
                oncoming_lane_is_forbidden = TRUE;
            }
        }  

        adjacent_lane_invalid =    adj_lane_not_driveable
                                || adj_lane_not_crossable
                                || oncoming_lane_is_forbidden /* Use the comprehensive oncoming check here */
                                || (CASP_ALT_HIGHWAY_EXIT == adj_lane_type); 
    }

    return adjacent_lane_invalid;
}

/**
 * \brief Check if collision target is in front of host vehicle
 *
 * \param[in] p_input: Input of the worker
 * \param[in] ess_state: Current ESS-State
 * \return
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T DetermineCollTargetStillAhead(const struct EFUL_input_S *p_input,
                                            enum CASP_ess_state_info_E ess_state)
{
    if (   (CASP_ESI_READY_TO_ASSIST != ess_state)
        && (CASP_ESI_EVASION_ASSIST != ess_state))
    {
        g_eful_preproc.collision_target.still_ahead = TRUE;
    }
    else
    {
        if (p_input->collision_target_info->distance_to_collision_cm <= 0)
        {
            g_eful_preproc.collision_target.still_ahead = FALSE;
        }
    }

    return g_eful_preproc.collision_target.still_ahead;
}

/**
 * \brief Determine if Maneuver complete
 *
 * \param[in] p_input: Input of the worker
 * \param[in] ess_state: Current state of ESS
 * \param[in] collision_target_still_ahead: Indicates that the collision target is still ahead or passed
 *
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1171}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetManeuverComplete(const struct EFUL_input_S *p_input,
                                  bool_T collision_target_still_ahead)
{
    bool_T maneuver_completed = FALSE;
    bool_T collision_target_passed = FALSE;

    if (p_input->ess_planning_state->ess_active)
    {
        collision_target_passed = RunTimer(p_input,
                                           &g_eful_preproc.collision_target.passed,
                                           (f32)g_eful_preproc.p_cfg->time_since_dtc_zero_thresh_ms,
                                           !collision_target_still_ahead);

        if (   collision_target_passed
            || p_input->ess_planning_state->maneuver_executed)
        {
            /* maneuver is complete after elapsed time is over */
            maneuver_completed = TRUE;

            /* Set timer of collision passed target off and reset */
            g_eful_preproc.collision_target.passed.start_time_us = 0U;
            g_eful_preproc.collision_target.passed.timer_on = FALSE;
        }
    }
    else
    {
        /* Set timer of collision passed target off and reset */
        g_eful_preproc.collision_target.passed.start_time_us = 0U;
        g_eful_preproc.collision_target.passed.timer_on = FALSE;
    }

    return maneuver_completed;
}
/**
 * \brief Start counting as soon as the activation condition is met. Compare with the specified threshold.
 *
 * \param[in] p_input: Input of the worker
 * \return True if the timer exceeds the specified threshold value
 *
 */
static bool_T RunTimer(const struct EFUL_input_S *p_input,
                       struct timer_data_S *p_data,
                       f32 threshold_ms,
                       bool_T is_active)
{
    f32 elapsed_time_ms;
    bool_T ret_val = FALSE;

    if (p_data->timer_on)
    {
        if (is_active)
        {
            elapsed_time_ms = GetElapsedTimeMs(p_data->start_time_us,
                                               p_input->host_state_gen->timestamp_us);

            if (elapsed_time_ms >= threshold_ms)
            {
                ret_val = TRUE;

                /* Set Timer off and reset start time */
                p_data->start_time_us = 0U;
                p_data->timer_on = FALSE;
            }
        }
        else
        {
            /* Timer off and reset start time */
            p_data->start_time_us = 0U;
            p_data->timer_on = FALSE;
        }
    }
    else
    {
        if (is_active)
        {
            /* Timer on and set the current timestap */
            p_data->start_time_us = p_input->host_state_gen->timestamp_us;
            p_data->timer_on = TRUE;
        }
    }

    return ret_val;
}

/**
 * \brief Check if driver makes a overrule
 *
 * \param[in] p_input: Input of the worker
 * \return driver_overule_flag: TRUE driver makes a overrule, FALSE otherwise
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 902}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetDriverOverruleFlag(const struct EFUL_input_S *p_input,
                                    struct EFUL_preprocessing_S *p_preproc)
{
    bool_T driver_overule_flag = FALSE;
    bool_T driver_ovrl_str_flag = FALSE;
    bool_T driver_ovrl_gas_pedal_flag = FALSE;
    bool_T driver_ovrl_braking_pressed_flag = FALSE;

    /* Activation conditions */

    const bool_T is_active_str_trq = (   (p_input->host_state_gen->steer_wheel_torque_mnm >= ((si16)g_eful_preproc.p_cfg->ovrl_str_trq_th_10th_Nm * 100))
                                      || (p_input->host_state_gen->steer_wheel_torque_mnm <= (-(si16)g_eful_preproc.p_cfg->ovrl_str_trq_th_10th_Nm * 100)));

    const bool_T is_active_gas_pedal =    p_input->veh_input_signals->powertrain_input.throttle_pos_dpcnt
                                       >= g_eful_preproc.p_cfg->ovrl_throttle_pos_th_dpcnt;

    const bool_T is_active_braking_pressed =    p_input->veh_input_signals->brake_system_input.brake_pedal_pos_pcnt
                                             >= g_eful_preproc.p_cfg->ovrl_brake_pedal_pos_th_pcnt;

    if (p_input->ess_planning_state->ess_active)
    {
        driver_ovrl_str_flag = RunTimer(p_input,
                                        &g_eful_preproc.driver_overrule.steering_torque,
                                        (f32)g_eful_preproc.p_cfg->dec_time_driver_overrule_ms,
                                        is_active_str_trq);

        driver_ovrl_gas_pedal_flag = RunTimer(p_input,
                                              &g_eful_preproc.driver_overrule.gas_pedal,
                                              (f32)g_eful_preproc.p_cfg->dec_time_driver_overrule_ms,
                                              is_active_gas_pedal);

        driver_ovrl_braking_pressed_flag = RunTimer(p_input,
                                                    &g_eful_preproc.driver_overrule.brake_pressed,
                                                    (f32)g_eful_preproc.p_cfg->dec_time_driver_overrule_ms,
                                                    is_active_braking_pressed);
    }
    else
    {
        g_eful_preproc.driver_overrule.steering_torque.timer_on = FALSE;
        g_eful_preproc.driver_overrule.gas_pedal.timer_on = FALSE;
        g_eful_preproc.driver_overrule.brake_pressed.timer_on = FALSE;
    }

    p_preproc->driver_ovrl_str_flag = driver_ovrl_str_flag;
    p_preproc->driver_ovrl_gas_pedal_flag = driver_ovrl_gas_pedal_flag;
    p_preproc->driver_ovrl_braking_pressed_flag = driver_ovrl_braking_pressed_flag;

    driver_overule_flag =   p_preproc->driver_ovrl_str_flag
                         || p_preproc->driver_ovrl_gas_pedal_flag
                         || p_preproc->driver_ovrl_braking_pressed_flag;

    return driver_overule_flag;
}

/**
 * \brief Check if driving direction is valid
 *
 * \param[in] p_input: Input of the worker
 * \return TRUE if driving direction is valid, FALSE otherwise
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 716}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1069}
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1070}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetDrivingDirectionValid(const struct EFUL_input_S *p_input)
{
    bool_T driving_direction_valid;

    switch (g_eful_preproc.p_variant_cfg->transmission_type)
    {
    case (u8)CASP_TT_MT:
        switch (p_input->veh_input_signals->powertrain_input.gear_lever_pos)
        {
        case CASP_LP_SHIFT_IN_REVERSE:
        case CASP_LP_UNKNOWN:
            driving_direction_valid = FALSE;
            break;

        default:
            driving_direction_valid = TRUE;
            break;
        }
        break;

    case (u8)CASP_TT_AT:
    case (u8)CASP_TT_CVT:
        switch (p_input->veh_input_signals->powertrain_input.gear_lever_pos)
        {
        case CASP_LP_SHIFT_IN_NEUTRAL:
        case CASP_LP_SHIFT_IN_REVERSE:
        case CASP_LP_SHIFT_IN_PARKING:
        case CASP_LP_UNKNOWN:
            driving_direction_valid = FALSE;
            break;

        default:
            driving_direction_valid = TRUE;
            break;
        }
        break;

    case (u8)CASP_TT_UNKNOWN:
    default:
        driving_direction_valid = FALSE;
        break;
    }

    return driving_direction_valid;
}

/**
 * \brief Check if collision target lost conditions are valid
 *
 * \param[in] p_input:   Input of the worker
 * \param[in] ess_state: Current state of ESS
 * \param[in] collision_target_still_ahead: Indicates that the collision target is still ahead or passed.
 * \return collision_target_lost_flag: TRUE if collision lost flag passed the timer, FALSE otherwise
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1172}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetCollTargetLost(const struct EFUL_input_S *p_input,
                                bool_T collision_target_still_ahead)
{
    f32 elapsed_time_ms;
    bool_T collision_target_lost_flag = FALSE;

    if (   (p_input->ess_planning_state->ess_active)
        && collision_target_still_ahead)
    {
        if (SI16_MAX == p_input->collision_target_info->distance_to_collision_cm)
        {
            collision_target_lost_flag = TRUE;

            g_eful_preproc.collision_target.lost.timer_on = FALSE;
            g_eful_preproc.collision_target.lost.start_time_us = 0U;
        }
        else
        {
            if (p_input->collision_target_info->is_collision_target_lost)
            {
                if (!g_eful_preproc.collision_target.lost.timer_on)
                {
                    g_eful_preproc.collision_target.lost.timer_on = TRUE;
                    g_eful_preproc.collision_target.lost.start_time_us = p_input->host_state_gen->timestamp_us;
                }
                else
                {
                    elapsed_time_ms = GetElapsedTimeMs(g_eful_preproc.collision_target.lost.start_time_us,
                                                       p_input->host_state_gen->timestamp_us);

                    if (elapsed_time_ms >= (f32)g_eful_preproc.p_cfg->coll_trgt_lost_stby_time_ms)
                    {
                        collision_target_lost_flag = TRUE;

                        g_eful_preproc.collision_target.lost.timer_on = FALSE;
                        g_eful_preproc.collision_target.lost.start_time_us = 0U;
                    }
                }
            }
            else
            {
                g_eful_preproc.collision_target.lost.timer_on = FALSE;
                g_eful_preproc.collision_target.lost.start_time_us = 0U;
            }
        }
    }
    else
    {
        g_eful_preproc.collision_target.lost.timer_on = FALSE;
        g_eful_preproc.collision_target.lost.start_time_us = 0U;
    }

    return collision_target_lost_flag;
}

/**
 * \brief Check if the track_ID of the target has been changed
 *
 * \param[in] p_input: Input of the worker
 * \return
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 982}
 *
 * \verification
 * \vrevw
 * \vsoft
 */
static bool_T GetCollTargetChange(const struct EFUL_input_S *p_input,
                                  u8 current_track_id,
                                  enum CASP_ess_state_info_E ess_state)
{
    const bool_T coll_target_change =   (current_track_id != p_input->collision_target_info->track_id)
                                     && (U8_MAX != p_input->collision_target_info->track_id)
                                     && (   (CASP_ESI_EVASION_ASSIST == ess_state)
                                         || (CASP_ESI_WAIT == ess_state));
    return coll_target_change;
}

/**
 * \brief Check if hands are off the steering wheel.
 *
 * \param[in] p_input: Input of the worker
 * \return hands_off_flag: TRUE, if hands off time expired the threshold
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 910}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetHandsOffFlag(const struct EFUL_input_S *p_input)
{
    const bool_T hands_off_flag =    (p_input->host_state_gen->hands_off_time_10th_s * EFUL_10TH_S_TO_MSEC)
                                  >= g_eful_preproc.p_cfg->handsoff_max_thrs_ms;
    return hands_off_flag;
}

/**
 * \brief Check if ego has passed collision target.
 *
 * \param[in] p_input: Input of the worker
 * \return ego_passed_collision_target
 *
 * \requirements
 * \req{}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetEgoPassedCollisionTarget(const struct EFUL_input_S *p_input)
{
    bool_T ego_passed_collision_target;
    
    if (U8_MAX != p_input->collision_target_info->track_id)
    {
        const u16 half_combined_width_cm =
            (p_input->collision_target_info->box.width_cm + g_eful_preproc.p_variant_cfg->veh_dimensions.vehicle_width_cm) / 2U;
        const u16 abs_lat_pos_cm = (u16)MTLI_AbsSi16(p_input->collision_target_info->box.pos_with_covar_matrix.y_cm);
        
        const u16 lat_dist_bumper_to_target_cm = (abs_lat_pos_cm > half_combined_width_cm)
                                                     ? (abs_lat_pos_cm - half_combined_width_cm)
                                                     : 0U;
        
        const u16 threshold_pos_cm =   (  g_eful_preproc.p_variant_cfg->veh_dimensions.dist_cam_to_rear_axis_cm
                                        + g_eful_preproc.p_variant_cfg->veh_dimensions.dist_cam_to_front_bumper_cm)
                                     - g_eful_preproc.p_cfg->aes_heading_align_dtc_cm;
        
        /* reference point center is assumed based on adsm.c */
        XEFUL_ERRT(CASP_RPT_BOX_CENTER == p_input->collision_target_info->box.reference_point_type, ERRT_HIGH);
        /* target front bumper position */
        const si32 target_edge_pos_cm = (si32)p_input->collision_target_info->box.pos_with_covar_matrix.x_cm - ((si32)p_input->collision_target_info->box.length_cm / 2);
        
        
        ego_passed_collision_target =    (target_edge_pos_cm <= (si32)threshold_pos_cm)
                                      && (lat_dist_bumper_to_target_cm >= g_eful_preproc.p_cfg->aes_heading_align_lat_dist_cm);
    }
    else
    {
        /* no collision target available, set FALSE as default */
        ego_passed_collision_target = FALSE;
    }

    return ego_passed_collision_target;
}

/**
 * \brief Check the duration of the HEADING_ALIGNMENT state
 *
 * \param[in] p_input: Input of the worker
 * \param[in] ess_state: previous ESS state
 * \return is_heading_align_time_exceeded: TRUE, if Timer expired the time threshold
 *
 * \requirements
 * \req{}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T CheckHeadingAlignTimeLimit(const struct EFUL_input_S *p_input,
                                         enum CASP_ess_state_info_E ess_state)
{
    const bool_T is_active = (CASP_ESI_HEADING_ALIGNMENT == ess_state);

    bool_T is_heading_align_time_exceeded = RunTimer(p_input,
                                                     &g_eful_preproc.heading_align_duration,
                                                     (f32)g_eful_preproc.p_cfg->aes_max_heading_align_thrs_10th_sec * (f32)EFUL_10TH_S_TO_MSEC,
                                                     is_active);

    return is_heading_align_time_exceeded;
}

/**
 * \brief Check if the duration of the ess procedure over
 *
 * \param[in] p_input: Input of the worker
 * \return max_procedure_time_over: TRUE, if Timer expired the threshold
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, 1076}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T GetMaxProcedureDurationOver(const struct EFUL_input_S *p_input,
                                          enum CASP_ess_state_info_E ess_state)
{
    bool_T is_active =   (CASP_ESI_READY_TO_ASSIST == ess_state)
                      && !p_input->ess_planning_state->ess_active;

    bool_T max_procedure_time_over = RunTimer(p_input,
                                              &g_eful_preproc.max_procedure,
                                              (f32)g_eful_preproc.p_cfg->ess_support_start_time_ms,
                                              is_active);

    return max_procedure_time_over;
}

/**
 * \brief Check the duration of the WAIT state
 *
 * \param[in] p_input: Input of the worker
 * \param[in] ess_state: previous ESS state
 * \return is_wait_time_exceeded: TRUE, if Timer expired the time threshold
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T CheckWaitTimeLimit(const struct EFUL_input_S *p_input,
                                 enum CASP_ess_state_info_E ess_state)
{
    const bool_T is_active = (CASP_ESI_WAIT == ess_state);

    bool_T is_wait_time_exceeded = RunTimer(p_input,
                                            &g_eful_preproc.wait_state_duration,
                                            (f32)g_eful_preproc.p_cfg->wait_for_driver_return_input_ms,
                                            is_active);

    return is_wait_time_exceeded;
}

/**
 * \brief TODO
 *
 * \param[in] p_input: Input of the worker
 * \return TODO
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T EvaluateReturnToPath(const struct EFUL_input_S *p_input,
                                   bool_T is_ret_str_direction_set)
{
    const bool_T is_return_path_allowed =    is_ret_str_direction_set
                                          && !p_input->aeb_ess_input->is_aeb_braking
                                          && !p_input->aeb_ess_input->is_aeb_warning;
    return is_return_path_allowed;
}

/**
 * \brief Check if TTC <= TTC_Steer
 *
 * \param[in] p_input: Input of the worker
 * \return is_ttc_steer_reached
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static bool_T DetermineTtcSteerReached(const struct EFUL_input_S *p_input)
{
    bool_T valid_side = FALSE;
    bool_T is_ttc_steer_reached = FALSE;
    f32 overlap_cm = 0.0F;
    f32 safety_margin_cm = 0.0F;
    f32 j_y_limit_mps3 = g_eful_preproc.p_cfg->aes_ttc_steer_max_jerk_mps3;
    f32 a_y_limit_mps2 = g_eful_preproc.p_cfg->aes_ttc_steer_max_lat_accl_mps2;
    f32 t_silent_s = g_eful_preproc.p_cfg->aes_max_silent_buffer_time_s;

    switch (p_input->collision_target_info->classification)
    {
        case CASP_C_CAR:
        case CASP_C_TRUCK:
            safety_margin_cm = g_eful_preproc.p_cfg->safety_dist_veh_cm;
            break;
        case CASP_C_MOTORBIKE:
            safety_margin_cm = g_eful_preproc.p_cfg->safety_dist_bike_cm;
            break;
        case CASP_C_PEDESTRIAN:
        case CASP_C_BICYCLE:
            safety_margin_cm = g_eful_preproc.p_cfg->safety_dist_vru_cm;
            break;
        default:
            safety_margin_cm = 0.0F;
            break;
    }

    if (CASP_SIDE_RIGHT == p_input->aes_ess_free_path->steering_allowed_in_lane)
    {
        overlap_cm = (f32)p_input->collision_target_info->overlap_right_cm;
        valid_side = TRUE;
    }
    else if (CASP_SIDE_LEFT == p_input->aes_ess_free_path->steering_allowed_in_lane)
    {
        overlap_cm = (f32)p_input->collision_target_info->overlap_left_cm;
        valid_side = TRUE;
    }
    else
    {
        valid_side = FALSE;
    }

    if (valid_side && (MTLI_AbsF32(overlap_cm) > 0.0F))
    {
        f32 t_acc_s;
        f32 y_req_m = (MTLI_AbsF32(overlap_cm) + safety_margin_cm) * MTLI_CM_TO_M_F32;

        if (a_y_limit_mps2 < F32_EPS)
        {
            a_y_limit_mps2 = F32_EPS;
        }

        (void)MTLI_SqrtF32(&t_acc_s, (2.0F * y_req_m) / a_y_limit_mps2);
        f32 t_jerk_s = a_y_limit_mps2 / (2.0F * j_y_limit_mps3);
        f32 ttc_steer_s = t_acc_s + t_jerk_s + t_silent_s;
        u16 ttc_steer_ms = MTLI_ConvRoundF32ToU16(ttc_steer_s * MTLI_SEC_TO_MSEC_F32);

        if (p_input->collision_target_info->time_to_collision_ms <= ttc_steer_ms) 
        {
            is_ttc_steer_reached = TRUE;
        }
    }

    return is_ttc_steer_reached;
}

/**
 * \brief Check if the speed is in the valid range for the specific object
 *
 * \param[in]  coll_target_classification: Classification of collision target
 * \param[out] p_preproc:                  Pointer to the eful preprocessing data
 *
 * \requirements
 * \req{30150_SWReqSpec_ADSP_Function_Logic, TODO}
 *
 * \verification
 * \vreview
 * \vsoft
 */
static void ArbitrateSpeedRange(enum CASP_classification_E coll_target_classification,
                                struct EFUL_preprocessing_S *p_preproc)
{
    switch (coll_target_classification)
    {
        case CASP_C_CAR:
        case CASP_C_TRUCK:
            p_preproc->speed_valid =    p_preproc->veh_speed_range_flag
                                     && p_preproc->veh_rel_speed_range_flag;
            break;

        case CASP_C_MOTORBIKE:
            p_preproc->speed_valid =    p_preproc->bike_speed_range_flag
                                     && p_preproc->bike_rel_speed_range_flag;
            break;

        case CASP_C_PEDESTRIAN:
        case CASP_C_BICYCLE:
            p_preproc->speed_valid = p_preproc->vru_speed_range_flag;
            break;

        case CASP_C_UNKNOWN:
        default:
            p_preproc->speed_valid = FALSE;
            break;
    }
}

/**
 * \brief Calcuates the elapsed time from start time to end time.
 *
 * \param[in] start_time_us: start time in usec
 * \param[in] end_time_us: end time in usec
 * \return elapsed time in msec
 */
INLINE static f32 GetElapsedTimeMs(u32 start_time_us, u32 end_time_us)
{
    u32 elapsed_time_us = end_time_us - start_time_us;

    return (f32)elapsed_time_us * MTLI_USEC_TO_MSEC_F32;
}

/**
 * \brief Conversion from u8 to boolean
 */
INLINE static bool_T isTrue(u8 val)
{
    return (0U != val);
}


/**
 * \brief Determine the evasive steering mode (ESS or AES) based on inputs.
 *
 * \param[in] p_input:    Input of the worker
 * \param[in] p_preproc:  Preprocessing data
 * \param[in] p_feedback: Feedback data
 * \return The determined evasive steering mode.
 */
static enum CASP_emer_steer_mode_E DetermineEvasiveSteeringMode(const struct EFUL_input_S *p_input,
                                                                const struct EFUL_preprocessing_S *p_preproc,
                                                                const struct EFUL_feedback_data_S *p_feedback)
{
    enum CASP_emer_steer_mode_E evasive_steering_mode = CASP_ESM_NONE;

    if (CASP_ESI_EVASION_ASSIST == p_feedback->ess_state)
    {
        if ((CASP_ESM_AES_IN_LANE == p_feedback->evasive_steering_mode) &&
            isTrue(g_eful_preproc.p_cfg->is_aes_enabled))
        {
            evasive_steering_mode = CASP_ESM_AES_IN_LANE;
        }
        else if (isTrue(g_eful_preproc.p_cfg->is_ess_enabled) &&
                 ((CASP_ESM_ESS == p_feedback->evasive_steering_mode) ||
                  (CASP_ESM_ESS_NO_ROAD_EDGE == p_feedback->evasive_steering_mode)))
        {
            evasive_steering_mode = p_feedback->evasive_steering_mode;
        }
        else
        {
            evasive_steering_mode = CASP_ESM_NONE;
        }
    }
    else if (CASP_ESI_READY_TO_ASSIST == p_feedback->ess_state)
    {
        const bool_T is_not_ess =
            ((CASP_ESM_ESS != p_feedback->evasive_steering_mode) &&
             (CASP_ESM_ESS_NO_ROAD_EDGE != p_feedback->evasive_steering_mode));

        const bool_T is_steering_allowed_in_lane =
            ((CASP_SIDE_LEFT == p_input->aes_ess_free_path->steering_allowed_in_lane) ||
             (CASP_SIDE_RIGHT == p_input->aes_ess_free_path->steering_allowed_in_lane));

        const bool_T are_lane_markers_detected =
            ((CASP_LQ_DETECTED == p_input->road_model->boundaries[CASP_BOUNDARY_IDX_L].quality) &&
             (CASP_LQ_DETECTED == p_input->road_model->boundaries[CASP_BOUNDARY_IDX_R].quality));

        const bool_T is_not_aes =
            ((CASP_ESM_AES_IN_LANE != p_feedback->evasive_steering_mode) &&
             (CASP_ESM_AES_NO_LANE != p_feedback->evasive_steering_mode));

        const bool_T is_driv_evas_dir_set =
            ((CASP_SIDE_LEFT == p_preproc->driv_evas_dir_maneuver) ||
             (CASP_SIDE_RIGHT == p_preproc->driv_evas_dir_maneuver));

        if (is_not_ess &&
            is_steering_allowed_in_lane &&
            are_lane_markers_detected &&
            p_preproc->is_ttc_steer_reached &&
            isTrue(g_eful_preproc.p_cfg->is_aes_enabled))
        {
            evasive_steering_mode = CASP_ESM_AES_IN_LANE;
        }
        else if (is_not_aes &&
                 is_driv_evas_dir_set &&
                 isTrue(g_eful_preproc.p_cfg->is_ess_enabled))
        {
            evasive_steering_mode = CASP_ESM_ESS;
        }
        else
        {
            evasive_steering_mode = CASP_ESM_NONE;
        }
    }
    else
    {
        evasive_steering_mode = CASP_ESM_NONE;
    }

    return evasive_steering_mode;
}

/**
 * \brief This function performs the complete reset of the sub module. All stored data is erased.
 */
void EFUL_PreProcInit(void)
{
    (void)memset(&g_eful_preproc, 0, sizeof(g_eful_preproc));
    g_eful_preproc.initialized = FALSE;
}

/**
 * \brief Resets all initial states
 *
 * \param[in] p_variant_cfg: Pointer to variant configuration
 * \param[in] p_cfg: Pointer to module configuration
 */
void EFUL_PreProcReset(const struct CASP_variant_cfg_S *p_variant_cfg,
                       const struct EFUL_cfg_S *p_cfg)
{
    (void)memset(&g_eful_preproc, 0, sizeof(g_eful_preproc));

    if ((NULL != p_cfg) && (NULL != p_variant_cfg))
    {
        g_eful_preproc.initialized = TRUE;

        g_eful_preproc.p_cfg = p_cfg;
        g_eful_preproc.p_variant_cfg = p_variant_cfg;

        g_eful_preproc.collision_target.current_track_id = U8_MAX;
        g_eful_preproc.evasion_direction.start_maneuver = CASP_SIDE_UNKNOWN;
        g_eful_preproc.evasion_direction.maneuver = CASP_SIDE_UNKNOWN;
        g_eful_preproc.evasion_direction.start_ret_maneuver = CASP_SIDE_UNKNOWN;

        g_eful_preproc.max_allow_lat_disp_prev_cm = 0U;

        g_eful_preproc.collision_target.still_ahead = TRUE;

        /* TODO: set initial values here */
    }
    else
    {
        XEFUL_ERRT(NULL != p_cfg, ERRT_HIGH);
        XEFUL_ERRT(NULL != p_variant_cfg, ERRT_HIGH);
        g_eful_preproc.initialized = FALSE;
    }
}

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief Performs an update for preprocessing data
 * \param[in] p_input: Pointer to alfu worker input
 * \param[out] p_prerpocessing: Pointer to the elkas preprocessing data
 * \return FALSE if evaluation could be done, TRUE otherwise
 */
void EFUL_PreProcUpdate(const struct EFUL_input_S *p_input,
                        const struct EFUL_feedback_data_S *p_feedback,
                        struct EFUL_preprocessing_S *p_preproc)
{
    bool_T adjacent_lane_crossed;

    if ((NULL != p_input) && (NULL != p_preproc) && (NULL != p_feedback))
    {
        if (TRUE == g_eful_preproc.initialized)
        {
            const u8 prev_track_id = g_eful_preproc.collision_target.current_track_id;
            p_preproc->is_target_class_supported = TRUE;
            p_preproc->head_on_dist_valid = TRUE;
            p_preproc->head_on_angle_valid = TRUE;
            p_preproc->head_on_lat_vel_valid = TRUE;
            GetSpeedRange(p_input, p_preproc);
            p_preproc->lane_width_flag = GetLaneWidthRange(p_input);

            p_preproc->is_head_on_target = IsHeadOnTarget(p_input);

            if (isTrue(g_eful_preproc.p_cfg->test_ignore_coll_trgt))
            {
                p_preproc->ess_scenario_valid = TRUE;
                p_preproc->aes_scenario_valid = TRUE;
                p_preproc->is_ttc_steer_reached = TRUE;
            }
            else
            {
                p_preproc->aes_scenario_valid = EvaluateAesScenario(p_input, p_preproc, p_feedback->ess_state);
                p_preproc->ess_scenario_valid = EvaluateEssScenario(p_input, p_preproc, p_feedback->ess_state);
                p_preproc->is_ttc_steer_reached = DetermineTtcSteerReached(p_input);
            }

            p_preproc->aeb_trigger_source = GetAebTriggerSource(p_input);
            p_preproc->evasive_steering_mode = DetermineEvasiveSteeringMode(p_input, p_preproc, p_feedback);
            p_preproc->driv_evas_dir_maneuver = DetermineDrivEvasionDirection(p_input, p_feedback->ess_state, p_preproc);

            if (isTrue(g_eful_preproc.p_cfg->is_ess_no_lanes_allowed))
            {
                p_preproc->is_ess_no_lane_valid = DetermineEssNoLaneScenario(p_input, p_preproc->driv_evas_dir_maneuver, p_feedback->ess_state);
                p_preproc->max_allow_lat_disp_no_lanes_cm = GetMaxAllowLateralDis(p_input, p_preproc->driv_evas_dir_maneuver, p_feedback->ess_state,  p_preproc->is_ess_no_lane_valid);
            }
            else
            {
                p_preproc->is_ess_no_lane_valid = FALSE;
                p_preproc->max_allow_lat_disp_no_lanes_cm = 0U;
            }
            p_preproc->is_lat_acceleration_valid =CheckLatAcceleration(p_input);
            adjacent_lane_crossed = CheckAdjLaneCrossed(p_input, p_preproc->driv_evas_dir_maneuver, p_feedback->ess_state, p_preproc->is_ess_no_lane_valid);

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            p_preproc->pot_coll_detected_adj_lane = EvaluateCollisionRiskAdjLane(p_input, p_preproc->driv_evas_dir_maneuver, adjacent_lane_crossed);
#else
            p_preproc->pot_coll_detected_adj_lane = FALSE;
#endif /* (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON) */

            p_preproc->adjacent_lane_invalid = EvaluateAdjacentLane(p_input, p_preproc, p_preproc->driv_evas_dir_maneuver, adjacent_lane_crossed, p_preproc->is_ess_no_lane_valid);
            p_preproc->collision_target_still_ahead = DetermineCollTargetStillAhead(p_input, p_feedback->ess_state);
            p_preproc->maneuver_completed = GetManeuverComplete(p_input, p_preproc->collision_target_still_ahead);
            p_preproc->driver_overule_flag = GetDriverOverruleFlag(p_input, p_preproc);
            p_preproc->driving_direction_valid = GetDrivingDirectionValid(p_input);
            p_preproc->coll_target_lost_flag = GetCollTargetLost(p_input, p_preproc->collision_target_still_ahead);
            p_preproc->coll_target_change_flag = GetCollTargetChange(p_input, prev_track_id, p_feedback->ess_state);
            p_preproc->hands_off_flag = GetHandsOffFlag(p_input);
            p_preproc->max_procedure_time_over = GetMaxProcedureDurationOver(p_input, p_feedback->ess_state);
            p_preproc->is_wait_time_exceeded = CheckWaitTimeLimit(p_input, p_feedback->ess_state);
            p_preproc->is_return_path_allowed = EvaluateReturnToPath(p_input, g_eful_preproc.evasion_direction.is_ret_str_dir_set);
            ArbitrateSpeedRange(g_eful_preproc.collision_target.classification, p_preproc);
            p_preproc->is_valid_head_on_target = p_preproc->is_head_on_target && 
                                                (p_preproc->aes_scenario_valid || 
                                                 p_preproc->ess_scenario_valid);
            p_preproc->is_ego_passed_collision_target = GetEgoPassedCollisionTarget(p_input);
            p_preproc->is_heading_align_time_exceeded = CheckHeadingAlignTimeLimit(p_input, p_feedback->ess_state);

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
