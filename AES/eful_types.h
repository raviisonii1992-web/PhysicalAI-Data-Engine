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

/** \file eful_types.h
 *
 * \ingroup EFUL
 * \brief EFUL - Internal Type Definitions.
 *
 * Source:    eful_types.h
 * Architect: Dominik Lenk
 * Owner: Safa Kaya
 */

#ifndef I_EFUL_TYPES_H
#define I_EFUL_TYPES_H


#include "dstdbool.h"
#include "dstdint.h"

#include "casp_fun.h"


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup EFUL
 * \{
 */

/**
 * \brief EFUL State Evaluation Signals
 */
struct EFUL_state_transitions_S
{
    bool_T fail;
    bool_T suspend;
    bool_T disabled;
    bool_T suspend_to_available;
    bool_T available_to_suspend;
    bool_T available_to_r2a;
    bool_T r2a_to_available;
    bool_T r2a_to_assist;
    bool_T assist_to_available;
    bool_T assist_to_wait;
    bool_T assist_to_r2a;
    bool_T wait_to_suspend;
    bool_T wait_to_return2path;
    bool_T return2path_to_suspend;
    bool_T inhibit_flag;
    bool_T assist_to_align;
    bool_T align_to_available;
};

/**
 * \brief Feedback data
 */
struct EFUL_feedback_data_S
{
    enum CASP_ess_state_info_E ess_state;
    enum CASP_emer_steer_mode_E evasive_steering_mode;
};

/**
 * \brief ESS Preprocessing Signals
 */
struct EFUL_preprocessing_S
{
    u16 max_allow_lat_disp_no_lanes_cm;
    u8 current_track_id;
    enum CASP_side_E driv_evas_dir_maneuver;
    enum CASP_emer_steer_mode_E evasive_steering_mode;
    bool_T speed_valid;
    bool_T veh_speed_range_flag;
    bool_T veh_rel_speed_range_flag;
    bool_T bike_speed_range_flag;
    bool_T bike_rel_speed_range_flag;
    bool_T vru_speed_range_flag;
    bool_T lane_width_flag;
    bool_T is_lat_acceleration_valid;
    bool_T aeb_trigger_source;
    bool_T ess_scenario_valid;
    bool_T aes_scenario_valid;
    bool_T pot_coll_detected_adj_lane;
    bool_T adjacent_lane_invalid;
    bool_T maneuver_completed;
    bool_T driver_ovrl_str_flag;
    bool_T driver_ovrl_gas_pedal_flag;
    bool_T driver_ovrl_braking_pressed_flag;
    bool_T driver_overule_flag;
    bool_T driving_direction_valid;
    bool_T coll_target_lost_flag;
    bool_T coll_target_change_flag;
    bool_T hands_off_flag;
    bool_T max_procedure_time_over;
    bool_T collision_target_still_ahead;
    bool_T is_wait_time_exceeded;
    bool_T is_ess_no_lane_valid;
    bool_T is_return_path_allowed;
    bool_T is_head_on_target;
    bool_T is_valid_head_on_target;
    bool_T is_target_class_supported;
    bool_T head_on_dist_valid;
    bool_T head_on_angle_valid;
    bool_T head_on_lat_vel_valid;
    bool_T is_steady_state;
    bool_T is_ttc_steer_reached;
    bool_T is_ego_passed_collision_target;
    bool_T is_heading_align_time_exceeded;
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EFUL_TYPES_H */
