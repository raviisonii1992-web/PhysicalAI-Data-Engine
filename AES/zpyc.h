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

/** \file zpyc.h
 *
 * Generic DAS-related zipy streams.
 * ZPYC is a generic module providing zipy streams for DAS.
 * ZPYC can be included by any DAS-related module directly.
 *
 */

#ifndef I_ZPYC_H
#define I_ZPYC_H

#include "dstdbit.h"
#include "dstdint.h"

#define ZPYC_MAX_NUM_MAP_FEATURES 10
#define ZPYC_MAX_NUM_MAP_WAYPOINTS 5
#define ZPYC_MAX_NUM_GROUND_LINES 5

/** defines all supported subsystems */
enum ZPYC_subsystem_E
{
    ZPYC_SS_ODOM,       /**< represents the Odometry Subsystem. */
    ZPYC_SS_GMPM,       /**< represents the grid-map based Planing Subsystem. */
    ZPYC_SS_OBJM,       /**< represents the Object Detection Subsystem. */
    ZPYC_SS_FILM,       /**< represents the Feature Interpretation Layer Subsystem. */
    ZPYC_SS_COLM,       /**< represents the Collision Avoidance Subsystem. */
    ZPYC_SS_MOPM,       /**< represents the Motion Planing Subsystem. */
    ZPYC_SS_VDIM,       /**< represents the Vehicle Display Layer Subsystem*/
    ZPYC_SS_VTRM,       /**< represents the Vehicle Trajectory Manager Subsystem */
    ZPYC_SS_TANM,       /**< represents the Trailer Assist Subsystem */
    ZPYC_SS_PFLM,       /**< represents the Path Follower Subsystem */
    ZPYC_SS_CNT         /**< represents the number of subsystems */
};

struct ZPYC_static_map_feature_S
{
    sibitfield pt_x_cm                :12;
    sibitfield pt_y_cm                :12;
    bitfield is_high                  :1;
    bitfield is_unsharp               :1;
    bitfield is_curb                  :1;
    bitfield fila_curb                :1;
    bitfield is_submerging            :1;
    bitfield max_std_2cm              :5;
    bitfield attribute_confidence     :6;
    bitfield tracking_status          :1;
    bitfield age                      :3;
    bitfield trend                    :2;
    bitfield uls_source               :1;
    bitfield cam_source               :1;
};

struct ZPYC_static_map_features_S
{
    struct ZPYC_static_map_feature_S features[ZPYC_MAX_NUM_MAP_FEATURES];
    u8 num_map_features;
    u8 max_num_map_features;
};

struct ZPYC_map_dbg_data_S
{
    struct ZPYC_static_map_features_S map_features;
    bitfield num_valid_map_features        :4;
    /* cluster data */
    bitfield cluster_data_valid            :1;
    sibitfield start_point_x_cm            :12;
    sibitfield start_point_y_cm            :12;
    sibitfield end_point_x_cm              :12;
    sibitfield end_point_y_cm              :12;
    bitfield confidence                    :7;
    bitfield high_percent                  :7;
    bitfield regr_line_quality_cm          :4;
    bitfield height_curb                   :2;
    bitfield is_actively_measured          :1;
    bitfield is_new_snapshot_static_points :1;
    bitfield pd_fusion_on                  :1;
    bitfield static_cam_fusion_on          :1;
    bitfield is_new_snapshot_clusters      :1;
    bitfield reserve                       :2;
};

struct ZPYC_dynamic_map_feature_S
{
    sibitfield pt_x_cm                  :12;
    sibitfield pt_y_cm                  :12;
    bitfield ground_velocity_dm_s       :6;
    bitfield velocity_orientation_deg   :9;
    bitfield max_std_2cm                :5;
    bitfield conf_pd                    :7;
    bitfield conf_obj                   :7;
    bitfield source                     :3;
    bitfield tracking_model             :1;
    bitfield is_new_snapshot_dyn_points :1;
    bitfield reserve                    :1;
};

struct ZPYC_slot_data_S
{
    bitfield fila_status                    :16;

    /* slot_data */
    sibitfield car_to_slot_x_cm             :12;
    sibitfield car_to_slot_y_cm             :12;
    bitfield car_to_slot_angle_u11f         :11 ;
    sibitfield car_mean_passing_p1_x_cm     :10;
    sibitfield car_mean_passing_p1_y_cm     :10;
    sibitfield car_mean_passing_p2_x_cm     :10;
    sibitfield car_mean_passing_p2_y_cm     :10;
    sibitfield goal_frame_x_cm              :11;
    sibitfield goal_frame_y_cm              :11;
    bitfield goal_frame_angle_u8f           :8 ;
    bitfield slot_allocation                :4 ;
    bitfield slot_type                      :3 ;
    bitfield slot_alignment                 :2;
    sibitfield slot_start_p1_x_cm           :11;
    sibitfield slot_start_p1_y_cm           :11;
    sibitfield slot_start_p2_x_cm           :11;
    sibitfield slot_start_p2_y_cm           :11;
    sibitfield slot_start_p3_x_cm           :11;
    sibitfield slot_start_p3_y_cm           :11;
    bitfield slot_start_type                :3 ;
    bitfield slot_start_classification      :5 ;
    sibitfield slot_end_p1_x_cm             :11;
    sibitfield slot_end_p1_y_cm             :11;
    sibitfield slot_end_p2_x_cm             :11;
    sibitfield slot_end_p2_y_cm             :11;
    sibitfield slot_end_p3_x_cm             :11;
    sibitfield slot_end_p3_y_cm             :11;
    bitfield slot_end_type                  :3 ;
    bitfield slot_end_classification        :5 ;
    sibitfield obj_side_prim_p1_x_cm        :11;
    sibitfield obj_side_prim_p1_y_cm        :11;
    sibitfield obj_side_prim_p2_x_cm        :11;
    sibitfield obj_side_prim_p2_y_cm        :11;
    bitfield obj_side_prim_type             :3 ;
    sibitfield obj_side_sec_p1_x_cm         :11;
    sibitfield obj_side_sec_p1_y_cm         :11;
    sibitfield obj_side_sec_p2_x_cm         :11;
    sibitfield obj_side_sec_p2_y_cm         :11;
    bitfield obj_side_sec_type              :3 ;
    sibitfield obj_opp_side_start_p1_x_cm   :11;
    sibitfield obj_opp_side_start_p1_y_cm   :11;
    sibitfield obj_opp_side_start_p2_x_cm   :11;
    sibitfield obj_opp_side_start_p2_y_cm   :11;
    bitfield obj_opp_side_start_type        :3 ;
    sibitfield obj_opp_side_end_p1_x_cm     :11;
    sibitfield obj_opp_side_end_p1_y_cm     :11;
    sibitfield obj_opp_side_end_p2_x_cm     :11;
    sibitfield obj_opp_side_end_p2_y_cm     :11;
    bitfield obj_opp_side_end_type          :3 ;
    bitfield slot_properties                :23;
    bitfield suppress_reason                :7 ;
    bitfield goal_align_x                   :3 ;
    bitfield goal_align_y                   :4 ;
    bitfield id                             :8 ;
    bitfield is_new_snapshot_slots          :1 ;
};

struct ZPYC_safe_slot_data_S
{
    sibitfield start_object_corner_pt_x_cm  :11;
    sibitfield start_object_corner_pt_y_cm  :11;
    sibitfield start_object_depth_pt_x_cm   :11;
    sibitfield start_object_depth_pt_y_cm   :11;
    sibitfield end_object_corner_pt_x_cm    :11;
    sibitfield end_object_corner_pt_y_cm    :11;
    sibitfield end_object_depth_pt_x_cm     :11;
    sibitfield end_object_depth_pt_y_cm     :11;
    sibitfield side_obj_start_pt_x_cm       :11;
    sibitfield side_obj_start_pt_y_cm       :11;
    sibitfield side_obj_end_pt_x_cm         :11;
    sibitfield side_obj_end_pt_y_cm         :11;
    bitfield side_obj_type                  :4 ;
};

/* extension to slot data */
struct ZPYC_ground_marks_data_S
{
    sibitfield ground_marker_point1_x_cm     :11;
    sibitfield ground_marker_point1_y_cm     :11;
    sibitfield ground_marker_point2_x_cm     :11;
    sibitfield ground_marker_point2_y_cm     :11;
    sibitfield ground_marker_point3_x_cm     :11;
    sibitfield ground_marker_point3_y_cm     :11;
    sibitfield ground_marker_point4_x_cm     :11;
    sibitfield ground_marker_point4_y_cm     :11;
};

struct ZPYC_ground_line_S
{
    sibitfield start_mark_pos_x_cm           :12;
    sibitfield start_mark_pos_y_cm           :12;
    bitfield start_mark_ang_u11f             :11;
    bitfield start_mark_type                 :4 ;
    sibitfield end_mark_pos_x_cm             :12;
    sibitfield end_mark_pos_y_cm             :12;
    bitfield end_mark_ang_u11f               :11;
    bitfield end_mark_type                   :4 ;
    bitfield is_high_confidence              :1 ;
    bitfield reserve                         :1 ;
};

struct ZPYC_ground_lines_S
{
    struct ZPYC_ground_line_S ground_lines[ZPYC_MAX_NUM_GROUND_LINES];
    u8 num_ground_lines;
    u8 max_num_ground_lines;
};

struct ZPYC_line_parking_data_S
{
    struct ZPYC_ground_marks_data_S slot_ground_marks;
    struct ZPYC_ground_lines_S ground_lines;
    bitfield is_new_snapshot                 :1;
    bitfield num_ground_lines                :7;
};

/* MOPL sends either ZPYC_parkin_pok_data_S, ZPYC_parkout_pok_data_S or ZPYC_active_parking_data_S depending on
 * slot search mode and active operator */
struct ZPYC_parkin_pok_data_S
{
    bitfield slot_id                         :8;
    bitfield pab_ok                          :1;
    bitfield peb_ok                          :1;
    bitfield pef_ok                          :1;
    bitfield gpf_ok                          :1;
    bitfield pab_no_pok_reason               :5;
    bitfield peb_no_pok_reason               :5;
    bitfield pef_no_pok_reason               :5;
    bitfield gpf_no_pok_reason               :5;
};

struct ZPYC_parkout_pok_data_S
{
    bitfield slot_id                         :8;
    bitfield oaf_ok                          :1;
    bitfield oef_ok                          :1;
    bitfield oeb_ok                          :1;
    bitfield oaf_no_pok_reason               :5;
    bitfield oef_no_pok_reason               :5;
    bitfield oeb_no_pok_reason               :5;
    bitfield reserve                         :6;
};

struct ZPYC_park_out_nvm_data_S
{
    sibitfield curb_p1_x_cm                  :11;
    sibitfield curb_p1_y_cm                  :11;
    sibitfield curb_p2_x_cm                  :11;
    sibitfield curb_p2_y_cm                  :11;
    bitfield curb_spacial_alloc_mux          :2 ;       /* left/right/front/rear */
    bitfield out_goal_angle_u8f              :8 ;
    bitfield out_slot_id                     :8 ;
    bitfield side_inverted_out_slot_id       :8 ;
    bitfield invalid_man                     :8 ;
    bitfield nvm_data_set                    :1 ;
    bitfield reserve                         :1 ;
};

struct ZPYC_active_parking_data_S
{
    bitfield is_ponr_reached                  :1 ;
    bitfield is_safety_reduced                :1 ;
    bitfield is_path_to_goal                  :1 ;
    bitfield is_goal_pos_reached              :1 ;
    bitfield step_number                      :3 ;
    bitfield shifted_goal                     :1 ;
    bitfield plan_case                        :8 ;
};

struct ZPYC_exploration_data_S
{
    sibitfield near_wa_range_deg_start        :7;      /*range[-45deg,45deg]*/
    sibitfield near_wa_range_deg_end          :7;      /*range[-45deg,45deg]*/
    sibitfield medium_wa_range_deg_start      :7;      /*range[-45deg,45deg]*/
    sibitfield medium_wa_range_deg_end        :7;      /*range[-45deg,45deg]*/
    sibitfield far_wa_range_deg_start         :7;      /*range[-45deg,45deg]*/
    sibitfield far_wa_range_deg_end           :7;      /*range[-45deg,45deg]*/
    bitfield dist_near_cm                     :8 ;      /*range[0,255cm]     */
    bitfield dist_medium_cm                   :8 ;      /*range[0,255cm]     */
    bitfield dist_far_cm                      :8 ;      /*range[0,255cm]     */
    bitfield dist_max_straight_cm             :8 ;      /*range[0,255cm]     */
    bitfield allow_mexp_steering              :1 ;      /*                   */
    bitfield pause_reason                     :2 ;      /*                   */
    bitfield obstacle_avoidance_active        :1 ;      /*                   */
    bitfield straight_dist_fwd_cm             :5 ;      /*resolution 5cm, if neg send 0     */
    bitfield straight_dist_bwd_cm             :5 ;      /*resolution 5cm  if neg send 0   */
    bitfield target_angle_deg                 :8 ;      /*range[-90,90]      */
};

/* data sent only if active operator is path_follower or P4UH */
struct ZPYC_path_follow_data_S
{
    bitfield contour_error_2cm                :6;
    bitfield pause_reason                     :2;
    bitfield current_element_idx              :8;
};

struct ZPYC_cbr_data_S
{
    sibitfield cbr_dtc_hard_avoid_off_cm       :10;      /*range[0,10m]  */
    sibitfield cbr_most_critical_pt_pos_x_cm   :11;      /*range[-5m,5m] */
    sibitfield cbr_most_critical_pt_pos_y_cm   :11;      /*range[-5m,5m] */
};

struct ZPYC_ebm_data_S
{
    bitfield pd_size_for_prediction_cm         :8;       /*range[0,30m]  */
    sibitfield cbr_dtc_hard_avoid_off_cm       :10;       /*range[0,10m]  */
    sibitfield cbr_most_critical_pt_pos_x_cm   :11;       /*range[-5m,5m] */
    sibitfield cbr_most_critical_pt_pos_y_cm   :11;       /*range[-5m,5m] */
};

struct ZPYC_iebm_data_S
{
    sibitfield compensated_dtc_cm               :11;     /*range[-10m,10m] */
    bitfield relative_speed_10thkph             :9 ;     /*range [0,50kph] */
    bitfield iebm_status                        :2 ;
    bitfield warn_brake_flag                    :1 ;
    bitfield acc_pedal_inhibition_flag          :1 ;
    bitfield target_veh_deceleration_cm_s2      :10;
    bitfield reserve                            :6;
};

struct ZPYC_vtrm_waypoint_S
{
    si16 x_cm;
    si16 y_cm;
    u8 ang_u8f;
    si8 rear_wheel_ang_si8f;
};

struct ZPYC_vtrm_data_S
{
    struct ZPYC_vtrm_waypoint_S first_waypoint;
    struct ZPYC_vtrm_waypoint_S last_waypoint;
    struct ZPYC_vtrm_waypoint_S waypoints[ZPYC_MAX_NUM_MAP_WAYPOINTS];
    bitfield num_points_sent                    :3;
    bitfield mux_waypoint_index                 :12;
    bitfield total_wps_to_send                  :12;
    bitfield frozen_traj_id                     :4; /*0-10 P4UH,11=reserved, 12=UNDO_EXPL, 13=BDA, 14=EXT,15=NO*/
    bitfield current_traj_id                    :4;/*0-10 P4UH,11=reserved, 12=UNDO_EXPL, 13=BDA, 14=EXT,15=NO*/
    bitfield bda_rec_status                     :2;
    bitfield bda_path_length_dm                 :11;
    bitfield bda_rec_abort_reason               :3;
    bitfield bda_dist_dev_2cm                   :5;
    bitfield bda_ang_dev_5th_deg                :5; /*range 0-6deg */
    bitfield bda_opt_ongoing                    :1;
    bitfield bda_reset                          :1;
    bitfield reserve                            :1;
};

struct ZPYC_vslam_data_S
{
    bitfield slm_update_status                 :2;
    bitfield slm_response                      :4;
    bitfield vslam_state                       :4;
    bitfield vslam_last_ex_cmd                 :4;
    bitfield vslam_kf_available                :1;
    bitfield vslam_kfm_available               :1;
    sibitfield vslam_kfm_pos_x_dm              :5;
    sibitfield vslam_kfm_pos_y_dm              :5;
    bitfield vslam_live_counter_updated        :1;
    bitfield reserve                           :5;
};

struct ZPYC_waypoint_prop_S
{
    bitfield min_dist_right_dm                 :4;
    bitfield min_dist_left_dm                  :4;
};

struct ZPYC_vtrm_bda2_p4uh_data_S
{
    struct ZPYC_waypoint_prop_S waypoint_prop[ZPYC_MAX_NUM_MAP_WAYPOINTS];
    /* trajectory data */
    bitfield current_traj_id                   :4;
    bitfield is_traj_id_occupied               :1;
    bitfield traj_length_m                     :8;
    bitfield traj_loc_status_to_end            :4;
    bitfield traj_path_length_to_end_m         :5;
    bitfield traj_loc_status_to_start          :4;
    bitfield traj_path_length_to_start_m       :5;
    bitfield traj_dist_since_last_loc_m        :4;
    sibitfield traj_compens_first_wp_x_cm      :16;
    sibitfield traj_compens_first_wp_y_cm      :16;
    bitfield traj_compens_first_wp_ang_u8f     :8;
    bitfield traj_compens_correct              :1;
    bitfield num_wps_to_add_vmap               :2;
    bitfield num_wps_to_remove_vmap            :2;
    bitfield num_recordings                    :4;
    bitfield localization_mode                 :2;
    bitfield p4uh_start_rec                    :1;
    bitfield p4uh_stop_rec                     :1;
    bitfield p4uh_delete                       :1;
    bitfield bda_v2                            :1;
    bitfield bda_slam_used                     :1;
    bitfield bda_obst_avoid_ongoing            :1;
    bitfield vslam_statemachine                :5;
    bitfield vslam_statemachine_events         :5;
    bitfield gmps_path_planning_mode           :3;
    bitfield gmps_path_planning_output         :3;
    bitfield traj_token_check_failed           :1;
    bitfield reserve                           :3;
};

struct ZPYC_bda2_p4uh_data_S
{
    struct ZPYC_vslam_data_S vslam_data;
    struct ZPYC_vtrm_bda2_p4uh_data_S vtrm_bda2_p4uh_data;
};

struct ZPYC_tang_data_S
{
    bitfield cv_hitch_angle_u11f              :11; /*range [0,2047]*/
    bitfield filtered_hitch_angle_u11f        :11; /*range [0,2047]*/
    bitfield effective_trailer_wheelbase_cm   :11; /*range [0,20m]*/
    bitfield suspend_est_trailer_wheelbase    :1 ; /*              */
    bitfield estimator_state                  :3 ; /*              */
    bitfield max_avail_hitch_ang_u11f         :11; /*range [0,2047]*/
};

struct ZPYC_odot_input_S
{
    bitfield timestamp_2us                   :32;
    bitfield impulse_cnt_fr                  :16;
    bitfield impulse_cnt_valid_fr            :1;
    bitfield impulse_cnt_fl                  :16;
    bitfield impulse_cnt_valid_fl            :1;
    bitfield impulse_cnt_rr                  :16;
    bitfield impulse_cnt_valid_rr            :1;
    bitfield impulse_cnt_rl                  :16;
    bitfield impulse_cnt_valid_rl            :1;
    sibitfield wheel_dir_fr                  :2;
    bitfield wheel_dir_valid_fr              :1;
    sibitfield wheel_dir_fl                  :2;
    bitfield wheel_dir_valid_fl              :1;
    sibitfield wheel_dir_rr                  :2;
    bitfield wheel_dir_valid_rr              :1;
    sibitfield wheel_dir_rl                  :2;
    bitfield wheel_dir_valid_rl              :1;
    bitfield wheel_dir_timestamp_2us         :32;
    sibitfield wheel_speed_rpm_fr            :2;
    bitfield wheel_speed_valid_fr            :1;
    sibitfield wheel_speed_rpm_fl            :2;
    bitfield wheel_speed_valid_fl            :1;
    sibitfield wheel_speed_rpm_rr            :2;
    bitfield wheel_speed_valid_rr            :1;
    sibitfield wheel_speed_rpm_rl            :2;
    bitfield wheel_speed_valid_rl            :1;
    bitfield wheel_speed_timestamp_2us       :32;
    sibitfield steering_angle_si16f          :16;
    bitfield steering_angle_valid            :1;
    bitfield steering_angle_timestamp_2us    :32;
    sibitfield rear_angle_si16f              :16;
    bitfield rear_angle_valid                :1;
    bitfield rear_angle_timestamp_2us        :32;
    sibitfield steering_moment_10th_nm       :16;
    bitfield steering_moment_valid           :1;
    bitfield steering_moment_timestamp_2us   :32;
    sibitfield long_acc_mm_per_s2            :16;
    bitfield long_acc_valid                  :1;
    bitfield long_acc_timestamp_2us          :32;
    sibitfield lat_acc_mm_per_s2             :16;
    bitfield lat_acc_valid                   :1;
    bitfield lat_acc_timestamp_2us           :32;
    sibitfield z_acc_mm_per_s2               :16;
    bitfield z_acc_valid                     :1;
    bitfield z_acc_timestamp_2us             :32;
    sibitfield yaw_rate_si16f_s              :16;
    bitfield yaw_rate_valid                  :1;
    bitfield yawrate_timestamp_2us           :32;
    sibitfield outside_temperature_deg_cels  :8;
    bitfield outside_temperature_valid       :1;
    bitfield brake_intervention_active       :1;
    bitfield brake_intervention_valid        :1;
    bitfield veh_speed_100th_kph             :16;
    bitfield gear_lever_pos                  :3;
    sibitfield reserve                       :7;
};

struct ZPYC_odot_ext_input_S
{
    bitfield external_pos_timestamp          :32;
    sibitfield external_pos_x_mm             :32;
    sibitfield external_pos_y_mm             :32;
    bitfield external_pos_angle_u16f         :16;
    bitfield external_pos_valid              :1;
    sibitfield extended_pos_z_mm             :32;
    bitfield extended_pos_z_valid            :1;
    bitfield extended_pos_pitch_angle_u16f   :16;
    bitfield extended_pos_pitch_angle_valid  :1;
    bitfield extended_pos_roll_angle_u16f    :16;
    bitfield extended_pos_roll_angle_valid   :1;
    sibitfield steering_angle_si16f          :16;
    bitfield steering_angle_valid            :1;
    bitfield steering_angle_timestamp_2us    :32;
    sibitfield rear_angle_si16f              :16;
    bitfield rear_angle_valid                :1;
    bitfield rear_angle_timestamp_2us        :32;
    sibitfield steering_moment_10th_nm       :16;
    bitfield steering_moment_valid           :1;
    bitfield steering_moment_timestamp_2us   :32;
    sibitfield long_acc_mm_per_s2            :16;
    bitfield long_acc_valid                  :1;
    bitfield long_acc_timestamp_2us          :32;
    sibitfield lat_acc_mm_per_s2             :16;
    bitfield lat_acc_valid                   :1;
    bitfield lat_acc_timestamp_2us           :32;
    sibitfield z_acc_mm_per_s2               :16;
    bitfield z_acc_valid                     :1;
    bitfield z_acc_timestamp_2us             :32;
    sibitfield yaw_rate_si16f_s              :16;
    bitfield yaw_rate_valid                  :1;
    bitfield yawrate_timestamp_2us           :32;
    sibitfield outside_temperature_deg_cels  :8;
    bitfield outside_temperature_valid       :1;
    bitfield brake_intervention_active       :1;
    bitfield brake_intervention_valid        :1;
    bitfield veh_speed_100th_kph             :16;
    bitfield gear_lever_pos                  :3;
    bitfield standstill                      :1;
    sibitfield driving_direction             :2;
    sibitfield warning_direction             :2;
    sibitfield reserve                       :2;
};

struct ZPYC_odot_output_S
{
    sibitfield veh_pos_x_mm                  :32;
    sibitfield veh_pos_y_mm                  :32;
    bitfield veh_pos_angle_u16f              :16;
    bitfield veh_pos_timestamp_2us           :32;
    bitfield veh_pos_s_mm                    :32;
    bitfield veh_speed_10thkph               :10;
    sibitfield front_wheel_angle_10thdeg     :10;
    bitfield fast_standstill                 :1 ;
    bitfield slow_standstill                 :1 ;
    bitfield is_reliable                     :1 ;
    bitfield driving_dir                     :2 ;
    bitfield dr_dist_against_gear_cm         :7 ;
};

struct ZPYC_dapm_fun_data_S
{
    sibitfield veh_contour_corner_x_cm       :10;
    bitfield veh_contour_corner_y_cm         :7;
    bitfield vehicle_corner_index            :4;
    bitfield is_safe_contour                 :1;
    bitfield dapm_runtime_10thms             :8;
    bitfield subsystem_state                 :3;
    bitfield subsystem_error_code            :2;
    bitfield subsystem_safety_flag           :1;
    bitfield subsystem_index                 :4;
    bitfield trailer_hitch_mounted           :1;
    sibitfield gnss_pos_u16f                 :16;
    bitfield is_gnss_pos_long_valid          :1;
    bitfield slot_search_mode                :2;
    bitfield active_operator                 :4;
    sibitfield most_critical_pt_dtc_pos_x_cm :11;
    sibitfield most_critical_pt_dtc_pos_y_cm :11;
    sibitfield most_critical_pt_dts_pos_x_cm :11;
    sibitfield most_critical_pt_dts_pos_y_cm :11;
    bitfield reserve                         :4;
};

struct ZPYC_maneuver_operator_data_S
{
    bitfield operation_state                   :4;
    bitfield operation_abort_reason            :5;
    bitfield frozen_ms                         :4;
    bitfield frozen_slot_id                    :8;
    bitfield req_lat_ctrl_active               :1;
    bitfield req_lot_ctrl_active               :1;
    bitfield req_rear_axle_ctrl                :1;
    bitfield is_rear_axle_ctrl_active          :1;
    bitfield is_ctrl_sys_active                :1;
    bitfield path_id                           :8;
    bitfield dist_to_virt_axis_cm              :8;
    sibitfield path_seg_start_frame_x_cm       :12;
    sibitfield path_seg_start_frame_y_cm       :12;
    bitfield path_seg_start_frame_angle_u8f    :8;
    sibitfield path_seg_radius_cm              :13;
    bitfield path_seg_length_cm                :10;
    bitfield path_seg_mux_id                   :4;
    sibitfield veh_pos_x_cm                    :12;
    sibitfield veh_pos_y_cm                    :12;
    bitfield veh_pos_angle_u11f                :11;
    bitfield current_hitch_angle_u8f           :8;
    bitfield req_front_wheel_angle_u8f         :8;
    bitfield req_rear_wheel_angle_u8f          :8;
    bitfield min_angle_u8f                     :8;
    bitfield max_angle_u8f                     :8;
    bitfield max_allowed_init_steering_u8f     :8;
    bitfield lat_ctrl_mode                     :3;
    bitfield required_hitch_angle_u8f          :8;
    bitfield trailer_wheel_base_cm             :9;
    bitfield bumper_to_hitch_cm                :10;
    sibitfield dist_to_stop_cm                 :10;
    sibitfield dist_to_collision_cm            :10;
    sibitfield dist_to_hint_cm                 :10;
    bitfield relative_speed_eb_10thkph         :9;
    bitfield lot_ctrl_mode                     :3;
    bitfield gear_change_request_allowed       :1;
    bitfield reserve                           :7;
};

struct ZPYC_vctl_data_S
{
    bitfield seq_path_start                    :1 ;
    bitfield seq_path_data                     :16;
    sibitfield req_front_wheel_10thdeg         :10;
    sibitfield req_rear_wheel_ang_10thdeg      :10;
    sibitfield seg_wheel_ang_10thdeg           :10;
    sibitfield strf_filtered_wheel_ang_10thdeg :10;
    sibitfield vctl_target_wheel_ang_10thdeg   :10;
    sibitfield vctl_cmd_rear_wheel_ang_10thdeg :10;
    sibitfield pipo_req_wheel_ang_vel_10thdegs :10;
    sibitfield paco_cmd_wheel_ang_vel_10thdegs :10;
    bitfield vpex_used_dist_to_stop_cm         :10;   /*range [-2,8m]        */
    bitfield vpex_cmd_acc_cm_s2                :10;   /*range [-9,1.24m/s^2] */
    bitfield current_drivable_vel_10thkph      :7 ;   /*range[0,12kph]       */
    bitfield seg_max_velocity_10thkph          :7 ;   /*range[0,12kph]       */
    sibitfield position_control_lag_mm         :10;
    sibitfield orientation_control_lag_20thdeg :9 ;   /*res 0.05deg          */
    bitfield  pos_on_path_cm                   :11;   /*[0,20m]              */
    bitfield cmd_transmission_dir              :2 ;
    bitfield is_ready_for_acceleration         :1 ;
    bitfield lot_ctrl_action                   :4 ;
    bitfield abort_criterion                   :3 ;
    bitfield is_steer_back_active              :1 ;
    bitfield reserve                           :4 ;
};

struct ZPYC_acous_sector_data_S
{
    sibitfield acous_pt_x_cm                     :10;
    sibitfield acous_pt_y_cm                     :10;
    bitfield acous_distance_cm                   :9 ;
    bitfield acous_region                        :2 ;
    bitfield acous_trend                         :3 ;
    bitfield acous_is_critical                   :1 ;
    bitfield reserve                             :5 ;
};

struct ZPYC_optic_sector_data_S
{
    sibitfield optic_pt_x_cm                     :10;
    sibitfield optic_pt_y_cm                     :10;
    bitfield reset_req                           :1 ;
    bitfield is_optical_crit                     :1 ;
    bitfield optic_dist_cm                       :9 ;
    bitfield reserve                             :1 ;
};

struct ZPYC_sect_data_S
{
    struct ZPYC_optic_sector_data_S optic_sectors[16];
    struct ZPYC_acous_sector_data_S acous_sectors[2];
    bitfield is_front_right_sectors_data         :1;
    bitfield boolean_flag_bits                   :8;
    bitfield config_bit_flags                    :4;
    bitfield boolean_rslts_bits                  :2;
    bitfield scan_state_bits                     :16;
    bitfield reserve                             :1;
};

struct ZPYC_error_data_S
{
    u8 file_name[9];
    u16 line_number;
};

struct ZPYC_errt_data_S
{
    struct ZPYC_error_data_S errors[3];
};

struct ZPYC_bsde_side_data_S
{
    bitfield proba_traffic_perc             : 7;
    bitfield proba_infra_perc               : 7;
    bitfield proba_noise_perc               : 7;
    bitfield cd_active                      : 1;
    bitfield cd_proba_traffic_perc          : 7;
    bitfield cd_proba_infra_perc            : 7;
    bitfield cd_proba_noise_perc            : 7;
    bitfield cd_proba_approach_perc         : 7;

    sibitfield noise_sensor_state_si32      : 32;
    bitfield sensor_quiet                   : 1;
    bitfield wind_turb_filter_active        : 1;

    bitfield hold_warning                   : 1;
    bitfield issue_warning                  : 1;
    bitfield prevent_alert                  : 1;
    bitfield pre_state_active               : 1;

    bitfield dist_fsx_mm                    : 16;
    bitfield dist_fox_mm                    : 16;
    bitfield dist_rsx_mm                    : 16;
    bitfield dist_rox_mm                    : 16;
    bitfield dist_rix_mm                    : 16;

    bitfield echo_type_rox                  : 3;

    bitfield reserve                        : 5;
};

struct ZPYC_dsfe_data_S
{
    bitfield odom_tstamp_2us                : 32;
    bitfield proba_highway_perc             : 7;
    bitfield veh_spd_kph                    : 8;
    sibitfield mean_angle_vel_deg_s_si16    : 16;
    bitfield veh_orientation_u16f           : 16; /* Unit: deg, Resolution: 360/65536, Range: [0, 360[ */
    bitfield front_wheel_filter_active      : 1;

    struct ZPYC_bsde_side_data_S bsde_side[2];
};

struct ZPYC_das_version_S
{
    u8 hash[8]; /* used commit hash */
    u8 tag[20]; /* used commit tag, if no tag then it is empty */
    u8 name[8]; /* name of the block for which the information is sent: LSMS/USPM/CV */
};

struct ZPYC_vct_devids_S
{
    /* lot. ctrl */
    bitfield cmd_gear_dir                   : 1;
    bitfield emergency_brake_state          : 2;
    bitfield time_delay_2ms                 : 8;
    bitfield compensated_dtc_2cm            : 7;

    /* lat. ctrl. */
    sibitfield cmd_front_wheel_angle_10thdeg  :10;
    sibitfield cmd_rear_wheel_angle_10thdeg   :10;
    sibitfield frenet_frame_x_cm              :12;
    sibitfield frenet_frame_y_cm              :12;
    sibitfield orientation_control_lag_10thdeg: 8;
    bitfield position_control_lag_cm          : 7;
    sibitfield target_wheel_angle_10thdeg     :10;
    sibitfield seg_wheel_angle_10thdeg        :10;

    bitfield reserve                          : 7;
};

struct ZPYC_fun_devids_S
{
    /*state*/
    bitfield dapm_state                     : 3;
    bitfield dapm_error_code                : 2;
    bitfield safety_flag                    : 1;
    bitfield active_maneuver                : 4;
    bitfield operation_state                : 5;
    bitfield abort_reason                   : 6;
    bitfield slot_search_mode               : 2;
    bitfield lot_ctrl_req                   : 1;
    bitfield lot_ctrl_active                : 1;
    bitfield lat_ctrl_req                   : 1;
    bitfield lat_ctrl_active                : 1;
    bitfield lat_ctrl_mode                  : 4;

    /*odom*/
    sibitfield veh_pos_x_cm                 :29;
    sibitfield veh_pos_y_cm                 :29;
    sibitfield veh_pos_angle_10thdeg        :12;
    bitfield veh_pos_timestamp_2us          :32;
    bitfield veh_speed_10thkph              : 8;
    sibitfield front_wheel_angle_10thdeg    :10;
    bitfield fast_standstill                : 1;
    bitfield slow_standstill                : 1;
    bitfield driving_dir                    : 1;
    bitfield is_odom_correct                : 1;
    bitfield gear_lever_pos                 : 3;
    bitfield used_wheel_circ_avg_cm         : 9;
    bitfield estimated_wheel_circ_avg_cm    : 9;
    sibitfield wheel_ang_offset_10thdeg     : 6;
    bitfield WCCA_x2_conditions             : 1;
    bitfield WCCA_x1_conditions             : 1;
    /*warining*/
    bitfield shortest_distance_front_cm     : 8;
    bitfield shortest_distance_rear_cm      : 8;
    bitfield acoustical_dist_front_cm       : 8;
    bitfield acoustical_dist_rear_cm        : 8;
    bitfield acoustic_is_critical_front     : 1;
    bitfield acoustic_is_critical_rear      : 1;
    bitfield acoustic_region_front          : 2;
    bitfield acoustic_region_rear           : 2;
    /* parking */
    bitfield slot_id                        : 8;
    sibitfield car_to_slot_x_cm             :12;
    sibitfield car_to_slot_y_cm             :12;
    sibitfield car_to_slot_angle_10thdeg    :12;
    bitfield slot_length_cm                 :10;
    bitfield slot_end_depth_cm              : 9;
    bitfield is_curb_detected               : 1;
    sibitfield goal_frame_x_cm              :11;
    sibitfield goal_frame_y_cm              :11;
    sibitfield goal_frame_angle_10thdeg     :12;
    bitfield slot_allocation                : 4;
    bitfield slot_type                      : 3;
    bitfield slot_alignment                 : 2;
    bitfield is_low2high_active             : 1;
    bitfield posok_peb                      : 1;
    bitfield posok_pef                      : 1;
    bitfield posok_pab                      : 1;
    bitfield peb_no_posok_reason            : 5;
    bitfield pef_no_posok_reason            : 5;
    bitfield pab_no_posok_reason            : 5;
    bitfield step_number                    : 4;
    bitfield is_safety_reduced              : 1;
    bitfield dts_2cm                        : 7;
    bitfield dtc_2cm                        : 7;
    bitfield reserve                        : 1;
};

struct ZPYC_ascp_data_S
{
  bitfield intervention_level                      :  3;
  bitfield bitmask_idle_reason                     : 15;
  sibitfield recommended_turning_radius_cm         : 28;
  sibitfield crit_obj_steer_res_clockw_pos_x_cm    : 11;
  sibitfield crit_obj_steer_res_clockw_pos_y_cm    : 11;
  sibitfield crit_obj_steer_res_ctrclockw_pos_x_cm : 11;
  sibitfield crit_obj_steer_res_ctrclockw_pos_y_cm : 11;
  sibitfield crit_obj_steer_intervention_pos_x_cm  : 11;
  sibitfield crit_obj_steer_intervention_pos_y_cm  : 11;
};


#endif /* I_ZPYC_H */
