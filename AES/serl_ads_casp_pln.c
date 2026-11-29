#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_pln.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_fun.h"
#include "serl_ads_casp_gen.h"
#include "serl_ads_casp_obj.h"
#include "serl_ads_casp_rat.h"
#include "serl_ads_gl2dfloat_types.h"
#include "serl_ads_mtlifloat_types.h"


enum CASP_acc_hway_dist_set_disp_E SA_Dec_enum_CASP_acc_hway_dist_set_disp_E(const u8* const p, u32* const p_pos)
{
    enum CASP_acc_hway_dist_set_disp_E value;
    
    value = (enum CASP_acc_hway_dist_set_disp_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_acc_hway_dist_set_disp_E(u8* const p, u32* const p_pos, const enum CASP_acc_hway_dist_set_disp_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_accel_lim_profile_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accel_lim_profile_S* const p_value)
{
    p_value->min_accel_profile_mpss = Decode_f32(p, p_pos);
    p_value->max_accel_profile_mpss = Decode_f32(p, p_pos);
    p_value->min_accel_profile_cc_mpss = Decode_f32(p, p_pos);
    p_value->max_accel_profile_cc_mpss = Decode_f32(p, p_pos);
    p_value->min_accel_prof_standstil_mpss = Decode_f32(p, p_pos);
}

void SA_Enc_struct_CASP_accel_lim_profile_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accel_lim_profile_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->min_accel_profile_mpss);
    Encode_f32(p, p_pos, p_value->max_accel_profile_mpss);
    Encode_f32(p, p_pos, p_value->min_accel_profile_cc_mpss);
    Encode_f32(p, p_pos, p_value->max_accel_profile_cc_mpss);
    Encode_f32(p, p_pos, p_value->min_accel_prof_standstil_mpss);
}

void SA_Dec_struct_CASP_crossing_target_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_crossing_target_S* const p_value)
{
    SA_Dec_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos);
    SA_Dec_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel);
    SA_Dec_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_dt_entry);
    SA_Dec_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_dt_exit);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->length_cm = Decode_u16(p, p_pos);
    p_value->width_cm = Decode_u16(p, p_pos);
    p_value->age_ms = Decode_u16(p, p_pos);
    p_value->projected_target_velocity_cmps = Decode_si16(p, p_pos);
    p_value->existence_prob_pcnt = Decode_u8(p, p_pos);
    p_value->track_id = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->has_collision = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->crossing_target_side = SA_Dec_enum_CASP_side_E(p, p_pos);
}

void SA_Enc_struct_CASP_crossing_target_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_crossing_target_S* const p_value)
{
    SA_Enc_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos);
    SA_Enc_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel);
    SA_Enc_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_dt_entry);
    SA_Enc_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_dt_exit);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->length_cm);
    Encode_u16(p, p_pos, p_value->width_cm);
    Encode_u16(p, p_pos, p_value->age_ms);
    Encode_si16(p, p_pos, p_value->projected_target_velocity_cmps);
    Encode_u8(p, p_pos, p_value->existence_prob_pcnt);
    Encode_u8(p, p_pos, p_value->track_id);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->has_collision);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->classification);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->crossing_target_side);
}

void SA_Dec_struct_CASP_desired_distances_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_desired_distances_S* const p_value)
{
    p_value->desired_dist_cm = Decode_si16(p, p_pos);
    p_value->desired_dist_short_cm = Decode_si16(p, p_pos);
    p_value->desired_dist_on_target_speed_cm = Decode_si16(p, p_pos);
    p_value->desrd_dst_on_target_spd_short_cm = Decode_si16(p, p_pos);
    p_value->desired_dist_on_ego_spd_raw_cm = Decode_si16(p, p_pos);
    p_value->desired_dist_standstill_cm = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_desired_distances_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_desired_distances_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->desired_dist_cm);
    Encode_si16(p, p_pos, p_value->desired_dist_short_cm);
    Encode_si16(p, p_pos, p_value->desired_dist_on_target_speed_cm);
    Encode_si16(p, p_pos, p_value->desrd_dst_on_target_spd_short_cm);
    Encode_si16(p, p_pos, p_value->desired_dist_on_ego_spd_raw_cm);
    Encode_si16(p, p_pos, p_value->desired_dist_standstill_cm);
}

enum CASP_dshil_state_E SA_Dec_enum_CASP_dshil_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_dshil_state_E value;
    
    value = (enum CASP_dshil_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_dshil_state_E(u8* const p, u32* const p_pos, const enum CASP_dshil_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_emergency_steering_profile_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_emergency_steering_profile_S* const p_value)
{
    SA_Dec_struct_CASP_planned_path_S(p, p_pos, &p_value->ess_path);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->ess_active = Decode_bool_T(p, p_pos);
    p_value->deactivate_pos_ctrl = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_emergency_steering_profile_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_emergency_steering_profile_S* const p_value)
{
    SA_Enc_struct_CASP_planned_path_S(p, p_pos, &p_value->ess_path);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->ess_active);
    Encode_bool_T(p, p_pos, p_value->deactivate_pos_ctrl);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_espl_blocking_reason_E SA_Dec_enum_CASP_espl_blocking_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_espl_blocking_reason_E value;
    
    value = (enum CASP_espl_blocking_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_espl_blocking_reason_E(u8* const p, u32* const p_pos, const enum CASP_espl_blocking_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_ess_hmi_warning_E SA_Dec_enum_CASP_ess_hmi_warning_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ess_hmi_warning_E value;
    
    value = (enum CASP_ess_hmi_warning_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ess_hmi_warning_E(u8* const p, u32* const p_pos, const enum CASP_ess_hmi_warning_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_ess_planning_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ess_planning_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->ess_steering_request = SA_Dec_enum_CASP_ess_hmi_warning_E(p, p_pos);
    p_value->blocking_reason = SA_Dec_enum_CASP_espl_blocking_reason_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->ess_active = Decode_bool_T(p, p_pos);
    p_value->maneuver_executed = Decode_bool_T(p, p_pos);
    p_value->return_maneuver_executed = Decode_bool_T(p, p_pos);
    p_value->heading_alignment_complete = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ess_planning_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ess_planning_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_ess_hmi_warning_E(p, p_pos, p_value->ess_steering_request);
    SA_Enc_enum_CASP_espl_blocking_reason_E(p, p_pos, p_value->blocking_reason);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->ess_active);
    Encode_bool_T(p, p_pos, p_value->maneuver_executed);
    Encode_bool_T(p, p_pos, p_value->return_maneuver_executed);
    Encode_bool_T(p, p_pos, p_value->heading_alignment_complete);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_interspace_preference_E SA_Dec_enum_CASP_interspace_preference_E(const u8* const p, u32* const p_pos)
{
    enum CASP_interspace_preference_E value;
    
    value = (enum CASP_interspace_preference_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_interspace_preference_E(u8* const p, u32* const p_pos, const enum CASP_interspace_preference_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lane_change_plan_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lane_change_plan_status_S* const p_value)
{
    u16 i_dim1;

    p_value->timestamp_us = Decode_u32(p, p_pos);
    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        p_value->lc_distance_m[i_dim1] = Decode_u16(p, p_pos);
    }
    p_value->time_to_pt_no_return_ms = Decode_u16(p, p_pos);
    p_value->pred_time_to_cross_lane_ms = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_pt_no_return_reached = Decode_bool_T(p, p_pos);
    p_value->is_lane_chng_trajectory_valid = Decode_bool_T(p, p_pos);
    p_value->is_maneuver_complete = Decode_bool_T(p, p_pos);
    p_value->is_heading_correction_complete = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lane_change_plan_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lane_change_plan_status_S* const p_value)
{
    u16 i_dim1;

    Encode_u32(p, p_pos, p_value->timestamp_us);
    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        Encode_u16(p, p_pos, p_value->lc_distance_m[i_dim1]);
    }
    Encode_u16(p, p_pos, p_value->time_to_pt_no_return_ms);
    Encode_u16(p, p_pos, p_value->pred_time_to_cross_lane_ms);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_pt_no_return_reached);
    Encode_bool_T(p, p_pos, p_value->is_lane_chng_trajectory_valid);
    Encode_bool_T(p, p_pos, p_value->is_maneuver_complete);
    Encode_bool_T(p, p_pos, p_value->is_heading_correction_complete);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_plan_quintic_poly_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_plan_quintic_poly_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->coeffs[i_dim1] = Decode_f32(p, p_pos);
    }
    p_value->x_shift = Decode_f32(p, p_pos);
    p_value->x_start = Decode_f32(p, p_pos);
    p_value->x_end = Decode_f32(p, p_pos);
}

void SA_Enc_struct_CASP_lat_plan_quintic_poly_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_plan_quintic_poly_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        Encode_f32(p, p_pos, p_value->coeffs[i_dim1]);
    }
    Encode_f32(p, p_pos, p_value->x_shift);
    Encode_f32(p, p_pos, p_value->x_start);
    Encode_f32(p, p_pos, p_value->x_end);
}

void SA_Dec_struct_CASP_lateral_planning_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lateral_planning_S* const p_value)
{
    SA_Dec_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->arbitrated_reference_poly);
    SA_Dec_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->secondary_reference_poly);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lane_width_cm = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->hold_reference = Decode_bool_T(p, p_pos);
    p_value->deactivate_pos_ctrl = Decode_bool_T(p, p_pos);
    p_value->deactivate_eshil_ctrl = Decode_bool_T(p, p_pos);
    p_value->is_new_path_set = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->shil_cancellation_rate = SA_Dec_enum_CASP_shil_cancellation_rate_E(p, p_pos);
    p_value->shil_shift_in_lane_status = SA_Dec_enum_CASP_shil_activation_status_E(p, p_pos);
    p_value->shil_shift_reason = SA_Dec_enum_CASP_shil_shift_reason_E(p, p_pos);
}

void SA_Enc_struct_CASP_lateral_planning_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lateral_planning_S* const p_value)
{
    SA_Enc_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->arbitrated_reference_poly);
    SA_Enc_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->secondary_reference_poly);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->lane_width_cm);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->hold_reference);
    Encode_bool_T(p, p_pos, p_value->deactivate_pos_ctrl);
    Encode_bool_T(p, p_pos, p_value->deactivate_eshil_ctrl);
    Encode_bool_T(p, p_pos, p_value->is_new_path_set);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_shil_cancellation_rate_E(p, p_pos, p_value->shil_cancellation_rate);
    SA_Enc_enum_CASP_shil_activation_status_E(p, p_pos, p_value->shil_shift_in_lane_status);
    SA_Enc_enum_CASP_shil_shift_reason_E(p, p_pos, p_value->shil_shift_reason);
}

void SA_Dec_struct_CASP_lc_planned_min_times_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lc_planned_min_times_S* const p_value)
{
    p_value->planned_timegap_front_10th_s = Decode_u8(p, p_pos);
    p_value->planned_timegap_rear_10th_s = Decode_u8(p, p_pos);
    p_value->planned_ttc_front_10th_s = Decode_u8(p, p_pos);
    p_value->planned_ttc_rear_10th_s = Decode_u8(p, p_pos);
    p_value->time_to_lc_eval_point_10th_s = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_lc_planned_min_times_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lc_planned_min_times_S* const p_value)
{
    Encode_u8(p, p_pos, p_value->planned_timegap_front_10th_s);
    Encode_u8(p, p_pos, p_value->planned_timegap_rear_10th_s);
    Encode_u8(p, p_pos, p_value->planned_ttc_front_10th_s);
    Encode_u8(p, p_pos, p_value->planned_ttc_rear_10th_s);
    Encode_u8(p, p_pos, p_value->time_to_lc_eval_point_10th_s);
}

void SA_Dec_struct_CASP_lc_time_thresholds_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lc_time_thresholds_S* const p_value)
{
    p_value->min_timegap_thr_front_10th_s = Decode_u8(p, p_pos);
    p_value->min_timegap_thr_rear_10th_s = Decode_u8(p, p_pos);
    p_value->min_ttc_thr_front_10th_s = Decode_u8(p, p_pos);
    p_value->min_ttc_thr_rear_10th_s = Decode_u8(p, p_pos);
    p_value->used_timegap_ttc_thr_fac_pcnt = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_lc_time_thresholds_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lc_time_thresholds_S* const p_value)
{
    Encode_u8(p, p_pos, p_value->min_timegap_thr_front_10th_s);
    Encode_u8(p, p_pos, p_value->min_timegap_thr_rear_10th_s);
    Encode_u8(p, p_pos, p_value->min_ttc_thr_front_10th_s);
    Encode_u8(p, p_pos, p_value->min_ttc_thr_rear_10th_s);
    Encode_u8(p, p_pos, p_value->used_timegap_ttc_thr_fac_pcnt);
}

void SA_Dec_struct_CASP_lcs_traject_plan_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lcs_traject_plan_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->dshil_state = SA_Dec_enum_CASP_dshil_state_E(p, p_pos);
    p_value->dshil_reference_distance_cm = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lcs_traject_plan_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lcs_traject_plan_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_dshil_state_E(p, p_pos, p_value->dshil_state);
    Encode_si16(p, p_pos, p_value->dshil_reference_distance_cm);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lka_traject_plan_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lka_traject_plan_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_lka_trajectory_valid = Decode_bool_T(p, p_pos);
    p_value->is_manoeuvre_complete = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lka_traject_plan_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lka_traject_plan_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_lka_trajectory_valid);
    Encode_bool_T(p, p_pos, p_value->is_manoeuvre_complete);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_long_plan_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_long_plan_status_S* const p_value)
{
    SA_Dec_struct_CASP_lc_planned_min_times_S(p, p_pos, &p_value->lc_planned_min_times);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lc_pred_end_distance_m = Decode_u16(p, p_pos);
    p_value->time_lc_pos_starts_10th_s = Decode_u8(p, p_pos);
    p_value->time_lc_pos_ends_10th_s = Decode_u8(p, p_pos);
    p_value->t_until_decel_on_primary_10th_s = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_long_plan_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_long_plan_status_S* const p_value)
{
    SA_Enc_struct_CASP_lc_planned_min_times_S(p, p_pos, &p_value->lc_planned_min_times);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->lc_pred_end_distance_m);
    Encode_u8(p, p_pos, p_value->time_lc_pos_starts_10th_s);
    Encode_u8(p, p_pos, p_value->time_lc_pos_ends_10th_s);
    Encode_u8(p, p_pos, p_value->t_until_decel_on_primary_10th_s);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_long_planning_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_long_planning_S* const p_value)
{
    SA_Dec_struct_CASP_accel_lim_profile_S(p, p_pos, &p_value->accel_lim_profile);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_primary_trgt);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_left_lane_change_trgt);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_right_lane_change_trgt);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_undertake_trgt);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_pedestrian_trgt);
    SA_Dec_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_construction_area_trgt);
    p_value->acceleration_request_trpz_mps2 = Decode_f32(p, p_pos);
    p_value->goal_speed_cmps = Decode_f32(p, p_pos);
    p_value->predicted_curve_speed_cmps = Decode_f32(p, p_pos);
    p_value->final_goal_accel_mps2 = Decode_f32(p, p_pos);
    p_value->max_lat_accel_mps2 = Decode_f32(p, p_pos);
    p_value->roundabout_goal_speed_cmps = Decode_f32(p, p_pos);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->des_timegap_high_speed_10th_s = Decode_u8(p, p_pos);
    p_value->predictive_curve_active_idx = Decode_u8(p, p_pos);
    p_value->reaching_end_of_curve = Decode_bool_T(p, p_pos);
    p_value->is_undertake_prevention_active = Decode_bool_T(p, p_pos);
    p_value->is_primary_target_considered = Decode_bool_T(p, p_pos);
    p_value->is_undertake_target_considered = Decode_bool_T(p, p_pos);
    p_value->is_left_lc_target_considered = Decode_bool_T(p, p_pos);
    p_value->is_right_lc_target_considered = Decode_bool_T(p, p_pos);
    p_value->is_accel_req_from_undertake = Decode_bool_T(p, p_pos);
    p_value->is_accel_req_from_lc_trgt = Decode_bool_T(p, p_pos);
    p_value->is_accel_req_from_pedestrian = Decode_bool_T(p, p_pos);
    p_value->is_pedestrian_target_considered = Decode_bool_T(p, p_pos);
    p_value->is_braking_not_sufficient = Decode_bool_T(p, p_pos);
    p_value->is_construction_area_target_considered = Decode_bool_T(p, p_pos);
    p_value->host_driving_in_roundabout = Decode_bool_T(p, p_pos);
    p_value->is_maintaining_speed_roundabout = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->planning_strategy = SA_Dec_enum_CASP_planning_strategy_E(p, p_pos);
    p_value->selected_timegap = SA_Dec_enum_CASP_acc_hway_dist_set_disp_E(p, p_pos);
}

void SA_Enc_struct_CASP_long_planning_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_long_planning_S* const p_value)
{
    SA_Enc_struct_CASP_accel_lim_profile_S(p, p_pos, &p_value->accel_lim_profile);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_primary_trgt);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_left_lane_change_trgt);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_right_lane_change_trgt);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_undertake_trgt);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_pedestrian_trgt);
    SA_Enc_struct_CASP_desired_distances_S(p, p_pos, &p_value->des_dist_construction_area_trgt);
    Encode_f32(p, p_pos, p_value->acceleration_request_trpz_mps2);
    Encode_f32(p, p_pos, p_value->goal_speed_cmps);
    Encode_f32(p, p_pos, p_value->predicted_curve_speed_cmps);
    Encode_f32(p, p_pos, p_value->final_goal_accel_mps2);
    Encode_f32(p, p_pos, p_value->max_lat_accel_mps2);
    Encode_f32(p, p_pos, p_value->roundabout_goal_speed_cmps);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_u8(p, p_pos, p_value->des_timegap_high_speed_10th_s);
    Encode_u8(p, p_pos, p_value->predictive_curve_active_idx);
    Encode_bool_T(p, p_pos, p_value->reaching_end_of_curve);
    Encode_bool_T(p, p_pos, p_value->is_undertake_prevention_active);
    Encode_bool_T(p, p_pos, p_value->is_primary_target_considered);
    Encode_bool_T(p, p_pos, p_value->is_undertake_target_considered);
    Encode_bool_T(p, p_pos, p_value->is_left_lc_target_considered);
    Encode_bool_T(p, p_pos, p_value->is_right_lc_target_considered);
    Encode_bool_T(p, p_pos, p_value->is_accel_req_from_undertake);
    Encode_bool_T(p, p_pos, p_value->is_accel_req_from_lc_trgt);
    Encode_bool_T(p, p_pos, p_value->is_accel_req_from_pedestrian);
    Encode_bool_T(p, p_pos, p_value->is_pedestrian_target_considered);
    Encode_bool_T(p, p_pos, p_value->is_braking_not_sufficient);
    Encode_bool_T(p, p_pos, p_value->is_construction_area_target_considered);
    Encode_bool_T(p, p_pos, p_value->host_driving_in_roundabout);
    Encode_bool_T(p, p_pos, p_value->is_maintaining_speed_roundabout);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_planning_strategy_E(p, p_pos, p_value->planning_strategy);
    SA_Enc_enum_CASP_acc_hway_dist_set_disp_E(p, p_pos, p_value->selected_timegap);
}

void SA_Dec_struct_CASP_planned_path_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_planned_path_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    SA_Dec_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->arbitrated_reference_poly);
    SA_Dec_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->secondary_reference_poly);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_planned_path_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_planned_path_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    SA_Enc_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->arbitrated_reference_poly);
    SA_Enc_struct_CASP_lat_plan_quintic_poly_S(p, p_pos, &p_value->secondary_reference_poly);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_planning_strategy_E SA_Dec_enum_CASP_planning_strategy_E(const u8* const p, u32* const p_pos)
{
    enum CASP_planning_strategy_E value;
    
    value = (enum CASP_planning_strategy_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_planning_strategy_E(u8* const p, u32* const p_pos, const enum CASP_planning_strategy_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_planning_to_dmod_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_planning_to_dmod_S* const p_value)
{
    SA_Dec_struct_CASP_spd_lim_ctrl_dist_info_S(p, p_pos, &p_value->ctrl_dist_info_speed_limit);
    SA_Dec_struct_CASP_spd_lim_ctrl_dist_info_S(p, p_pos, &p_value->ctrl_dist_next_speed_limit);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->set_speed_request_cmps = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_planning_to_dmod_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_planning_to_dmod_S* const p_value)
{
    SA_Enc_struct_CASP_spd_lim_ctrl_dist_info_S(p, p_pos, &p_value->ctrl_dist_info_speed_limit);
    SA_Enc_struct_CASP_spd_lim_ctrl_dist_info_S(p, p_pos, &p_value->ctrl_dist_next_speed_limit);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->set_speed_request_cmps);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_ropl_state_E SA_Dec_enum_CASP_ropl_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ropl_state_E value;
    
    value = (enum CASP_ropl_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ropl_state_E(u8* const p, u32* const p_pos, const enum CASP_ropl_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_ropl_takeover_reason_E SA_Dec_enum_CASP_ropl_takeover_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ropl_takeover_reason_E value;
    
    value = (enum CASP_ropl_takeover_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ropl_takeover_reason_E(u8* const p, u32* const p_pos, const enum CASP_ropl_takeover_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_route_plan_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_route_plan_S* const p_value)
{
    SA_Dec_struct_CASP_lc_time_thresholds_S(p, p_pos, &p_value->lc_time_thresholds);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lc_start_distance_m = Decode_u16(p, p_pos);
    p_value->lc_end_distance_m = Decode_u16(p, p_pos);
    p_value->dist_to_desired_speed_m = Decode_u16(p, p_pos);
    p_value->desired_speed_100th_kph = Decode_u16(p, p_pos);
    p_value->acc_set_timegap_100th_s = Decode_u16(p, p_pos);
    p_value->route_plan_case = SA_Dec_enum_CASP_route_plan_case_E(p, p_pos);
    p_value->lc_direction = SA_Dec_enum_CASP_lane_change_direction_E(p, p_pos);
    p_value->lat_lc_traj_plan_mode = SA_Dec_enum_CASP_lat_lc_traj_plan_mode_E(p, p_pos);
    p_value->indicator_direction_req = SA_Dec_enum_CASP_lane_change_req_E(p, p_pos);
    p_value->lat_control_mode = SA_Dec_enum_CASP_lat_control_mode_E(p, p_pos);
    p_value->interspace_preference = SA_Dec_enum_CASP_interspace_preference_E(p, p_pos);
    p_value->ropl_state = SA_Dec_enum_CASP_ropl_state_E(p, p_pos);
    (void) memcpy(&p_value->lc_min_indicator_time_10th_s[0], &p[*p_pos], 3);
    *p_pos += 3U;
    p_value->lat_indiv_lc_start_vel_kph = Decode_u8(p, p_pos);
    p_value->lat_indiv_lc_end_vel_kph = Decode_u8(p, p_pos);
    p_value->lat_indiv_lc_sharp_fac_100th = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_auto_lc_upcoming = Decode_bool_T(p, p_pos);
    p_value->lat_block_lc_return_path = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_route_plan_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_route_plan_S* const p_value)
{
    SA_Enc_struct_CASP_lc_time_thresholds_S(p, p_pos, &p_value->lc_time_thresholds);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->lc_start_distance_m);
    Encode_u16(p, p_pos, p_value->lc_end_distance_m);
    Encode_u16(p, p_pos, p_value->dist_to_desired_speed_m);
    Encode_u16(p, p_pos, p_value->desired_speed_100th_kph);
    Encode_u16(p, p_pos, p_value->acc_set_timegap_100th_s);
    SA_Enc_enum_CASP_route_plan_case_E(p, p_pos, p_value->route_plan_case);
    SA_Enc_enum_CASP_lane_change_direction_E(p, p_pos, p_value->lc_direction);
    SA_Enc_enum_CASP_lat_lc_traj_plan_mode_E(p, p_pos, p_value->lat_lc_traj_plan_mode);
    SA_Enc_enum_CASP_lane_change_req_E(p, p_pos, p_value->indicator_direction_req);
    SA_Enc_enum_CASP_lat_control_mode_E(p, p_pos, p_value->lat_control_mode);
    SA_Enc_enum_CASP_interspace_preference_E(p, p_pos, p_value->interspace_preference);
    SA_Enc_enum_CASP_ropl_state_E(p, p_pos, p_value->ropl_state);
    (void) memcpy(&p[*p_pos], &p_value->lc_min_indicator_time_10th_s[0], 3);
    *p_pos += 3U;
    Encode_u8(p, p_pos, p_value->lat_indiv_lc_start_vel_kph);
    Encode_u8(p, p_pos, p_value->lat_indiv_lc_end_vel_kph);
    Encode_u8(p, p_pos, p_value->lat_indiv_lc_sharp_fac_100th);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_auto_lc_upcoming);
    Encode_bool_T(p, p_pos, p_value->lat_block_lc_return_path);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_route_plan_case_E SA_Dec_enum_CASP_route_plan_case_E(const u8* const p, u32* const p_pos)
{
    enum CASP_route_plan_case_E value;
    
    value = (enum CASP_route_plan_case_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_route_plan_case_E(u8* const p, u32* const p_pos, const enum CASP_route_plan_case_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_route_plan_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_route_plan_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->takeover_request = SA_Dec_enum_CASP_ropl_takeover_reason_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_route_plan_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_route_plan_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_ropl_takeover_reason_E(p, p_pos, p_value->takeover_request);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_slca_hmi_output_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_slca_hmi_output_S* const p_value)
{
    SA_Dec_struct_GL2D_point_f32_S(p, p_pos, &p_value->lane_change_final_point);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->lane_change_final_point_valid = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_slca_hmi_output_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_slca_hmi_output_S* const p_value)
{
    SA_Enc_struct_GL2D_point_f32_S(p, p_pos, &p_value->lane_change_final_point);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->lane_change_final_point_valid);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_spd_lim_ctrl_dist_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_spd_lim_ctrl_dist_info_S* const p_value)
{
    p_value->considered_spd_limit_cmps = Decode_u16(p, p_pos);
    p_value->ctrl_dist_to_spd_limit_cm = Decode_u16(p, p_pos);
}

void SA_Enc_struct_CASP_spd_lim_ctrl_dist_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_spd_lim_ctrl_dist_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->considered_spd_limit_cmps);
    Encode_u16(p, p_pos, p_value->ctrl_dist_to_spd_limit_cm);
}


/* Encode function for CASP_planning_to_dmod_S */
u32 SERL_ADS_EncodeStruct_CASP_planning_to_dmod_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_planning_to_dmod_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_PLANNING_TO_DMOD_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_PLANNING_TO_DMOD_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_PLANNING_TO_DMOD_S.version );
        if(SERL_ADS_CASP_PLANNING_TO_DMOD_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_planning_to_dmod_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_PLANNING_TO_DMOD_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_PLANNING_TO_DMOD_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_planning_to_dmod_S */
u32 SERL_ADS_DecodeStruct_CASP_planning_to_dmod_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_planning_to_dmod_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_PLANNING_TO_DMOD_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_planning_to_dmod_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_long_planning_S */
u32 SERL_ADS_EncodeStruct_CASP_long_planning_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_planning_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LONG_PLANNING_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LONG_PLANNING_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LONG_PLANNING_S.version );
        if(SERL_ADS_CASP_LONG_PLANNING_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_long_planning_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LONG_PLANNING_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LONG_PLANNING_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_long_planning_S */
u32 SERL_ADS_DecodeStruct_CASP_long_planning_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_planning_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LONG_PLANNING_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_long_planning_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_ess_planning_status_S */
u32 SERL_ADS_EncodeStruct_CASP_ess_planning_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ess_planning_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ESS_PLANNING_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ESS_PLANNING_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ESS_PLANNING_STATUS_S.version );
        if(SERL_ADS_CASP_ESS_PLANNING_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_ess_planning_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ESS_PLANNING_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ESS_PLANNING_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_ess_planning_status_S */
u32 SERL_ADS_DecodeStruct_CASP_ess_planning_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ess_planning_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ESS_PLANNING_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_ess_planning_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_emergency_steering_profile_S */
u32 SERL_ADS_EncodeStruct_CASP_emergency_steering_profile_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emergency_steering_profile_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EMERGENCY_STEERING_PROFILE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EMERGENCY_STEERING_PROFILE_S.version );
        if(SERL_ADS_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_emergency_steering_profile_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EMERGENCY_STEERING_PROFILE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_emergency_steering_profile_S */
u32 SERL_ADS_DecodeStruct_CASP_emergency_steering_profile_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emergency_steering_profile_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EMERGENCY_STEERING_PROFILE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_emergency_steering_profile_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lateral_planning_S */
u32 SERL_ADS_EncodeStruct_CASP_lateral_planning_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lateral_planning_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LATERAL_PLANNING_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LATERAL_PLANNING_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LATERAL_PLANNING_S.version );
        if(SERL_ADS_CASP_LATERAL_PLANNING_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lateral_planning_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LATERAL_PLANNING_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LATERAL_PLANNING_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lateral_planning_S */
u32 SERL_ADS_DecodeStruct_CASP_lateral_planning_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lateral_planning_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LATERAL_PLANNING_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lateral_planning_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lane_change_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lane_change_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lane_change_plan_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LANE_CHANGE_PLAN_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LANE_CHANGE_PLAN_STATUS_S.version );
        if(SERL_ADS_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lane_change_plan_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LANE_CHANGE_PLAN_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lane_change_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lane_change_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lane_change_plan_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LANE_CHANGE_PLAN_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lane_change_plan_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lka_traject_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lka_traject_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lka_traject_plan_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LKA_TRAJECT_PLAN_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LKA_TRAJECT_PLAN_STATUS_S.version );
        if(SERL_ADS_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lka_traject_plan_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LKA_TRAJECT_PLAN_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lka_traject_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lka_traject_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lka_traject_plan_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LKA_TRAJECT_PLAN_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lka_traject_plan_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lcs_traject_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lcs_traject_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lcs_traject_plan_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LCS_TRAJECT_PLAN_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LCS_TRAJECT_PLAN_STATUS_S.version );
        if(SERL_ADS_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lcs_traject_plan_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LCS_TRAJECT_PLAN_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lcs_traject_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lcs_traject_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lcs_traject_plan_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LCS_TRAJECT_PLAN_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lcs_traject_plan_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_slca_hmi_output_S */
u32 SERL_ADS_EncodeStruct_CASP_slca_hmi_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_slca_hmi_output_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_SLCA_HMI_OUTPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_SLCA_HMI_OUTPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_SLCA_HMI_OUTPUT_S.version );
        if(SERL_ADS_CASP_SLCA_HMI_OUTPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_slca_hmi_output_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_SLCA_HMI_OUTPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_SLCA_HMI_OUTPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_slca_hmi_output_S */
u32 SERL_ADS_DecodeStruct_CASP_slca_hmi_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_slca_hmi_output_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_SLCA_HMI_OUTPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_slca_hmi_output_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_crossing_target_S */
u32 SERL_ADS_EncodeStruct_CASP_crossing_target_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_crossing_target_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_CROSSING_TARGET_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_CROSSING_TARGET_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_CROSSING_TARGET_S.version );
        if(SERL_ADS_CASP_CROSSING_TARGET_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_crossing_target_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_CROSSING_TARGET_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_CROSSING_TARGET_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_crossing_target_S */
u32 SERL_ADS_DecodeStruct_CASP_crossing_target_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_crossing_target_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_CROSSING_TARGET_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_crossing_target_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_long_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_long_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_plan_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LONG_PLAN_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LONG_PLAN_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LONG_PLAN_STATUS_S.version );
        if(SERL_ADS_CASP_LONG_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_long_plan_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LONG_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LONG_PLAN_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_long_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_long_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_plan_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LONG_PLAN_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_long_plan_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_route_plan_S */
u32 SERL_ADS_EncodeStruct_CASP_route_plan_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_route_plan_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROUTE_PLAN_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROUTE_PLAN_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROUTE_PLAN_S.version );
        if(SERL_ADS_CASP_ROUTE_PLAN_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_route_plan_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROUTE_PLAN_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROUTE_PLAN_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_route_plan_S */
u32 SERL_ADS_DecodeStruct_CASP_route_plan_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_route_plan_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROUTE_PLAN_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_route_plan_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_route_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_route_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_route_plan_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROUTE_PLAN_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROUTE_PLAN_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROUTE_PLAN_STATUS_S.version );
        if(SERL_ADS_CASP_ROUTE_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_route_plan_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROUTE_PLAN_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROUTE_PLAN_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_route_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_route_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_route_plan_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROUTE_PLAN_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_route_plan_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

