#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_rat.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_gen.h"
#include "serl_ads_casp_lne.h"
#include "serl_ads_casp_me4.h"
#include "serl_ads_casp_obj.h"
#include "serl_ads_mtlifloat_types.h"


void SA_Dec_struct_CASP_acc_ego_model_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_acc_ego_model_info_S* const p_value)
{
    SA_Dec_struct_CASP_acc_lookahead_data_S(p, p_pos, &p_value->acc_lookahead_data);
    SA_Dec_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limit_list_ego_lane);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->faster_lane_side = SA_Dec_enum_CASP_faster_lane_side_E(p, p_pos);
    p_value->driving_side = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_acc_ego_model_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_acc_ego_model_info_S* const p_value)
{
    SA_Enc_struct_CASP_acc_lookahead_data_S(p, p_pos, &p_value->acc_lookahead_data);
    SA_Enc_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limit_list_ego_lane);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_faster_lane_side_E(p, p_pos, p_value->faster_lane_side);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->driving_side);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_acc_lookahead_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_acc_lookahead_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->curve_radius_ahead_m = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_acc_lookahead_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_acc_lookahead_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->curve_radius_ahead_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_ca_selected_target_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ca_selected_target_S* const p_value)
{
    SA_Dec_struct_CASP_ca_obj_enrichment_S(p, p_pos, &p_value->extended_info);
    p_value->distance_to_bumper_cm = Decode_si32(p, p_pos);
    p_value->object_age_ms = Decode_u16(p, p_pos);
    p_value->is_lost = Decode_bool_T(p, p_pos);
    p_value->is_lost_wo_target_age = Decode_bool_T(p, p_pos);
    p_value->is_selected = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ca_selected_target_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ca_selected_target_S* const p_value)
{
    SA_Enc_struct_CASP_ca_obj_enrichment_S(p, p_pos, &p_value->extended_info);
    Encode_si32(p, p_pos, p_value->distance_to_bumper_cm);
    Encode_u16(p, p_pos, p_value->object_age_ms);
    Encode_bool_T(p, p_pos, p_value->is_lost);
    Encode_bool_T(p, p_pos, p_value->is_lost_wo_target_age);
    Encode_bool_T(p, p_pos, p_value->is_selected);
}

enum CASP_clearance_side_E SA_Dec_enum_CASP_clearance_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_clearance_side_E value;
    
    value = (enum CASP_clearance_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_clearance_side_E(u8* const p, u32* const p_pos, const enum CASP_clearance_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_collision_target_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_collision_target_S* const p_value)
{
    SA_Dec_struct_CASP_box_S(p, p_pos, &p_value->box);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->time_to_collision_ms = Decode_u16(p, p_pos);
    p_value->object_age_ms = Decode_u16(p, p_pos);
    p_value->distance_to_collision_cm = Decode_si16(p, p_pos);
    p_value->overlap_left_cm = Decode_si16(p, p_pos);
    p_value->overlap_right_cm = Decode_si16(p, p_pos);
    p_value->acceleration_cmps2 = Decode_si16(p, p_pos);
    p_value->long_speed_cmps = Decode_si16(p, p_pos);
    p_value->lat_speed_cmps = Decode_si16(p, p_pos);
    p_value->abs_speed_cmps = Decode_si16(p, p_pos);
    p_value->track_id = Decode_u8(p, p_pos);
    p_value->classification_prob_pcnt = Decode_u8(p, p_pos);
    p_value->impact_location_pcnt = Decode_si8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->is_surpressed = Decode_bool_T(p, p_pos);
    p_value->is_stopped = Decode_bool_T(p, p_pos);
    p_value->is_collision_target_lost = Decode_bool_T(p, p_pos);
    p_value->is_seen_by_front_camera = Decode_bool_T(p, p_pos);
    p_value->is_countertraffic_or_overtakin = Decode_bool_T(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
}

void SA_Enc_struct_CASP_collision_target_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_collision_target_S* const p_value)
{
    SA_Enc_struct_CASP_box_S(p, p_pos, &p_value->box);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->time_to_collision_ms);
    Encode_u16(p, p_pos, p_value->object_age_ms);
    Encode_si16(p, p_pos, p_value->distance_to_collision_cm);
    Encode_si16(p, p_pos, p_value->overlap_left_cm);
    Encode_si16(p, p_pos, p_value->overlap_right_cm);
    Encode_si16(p, p_pos, p_value->acceleration_cmps2);
    Encode_si16(p, p_pos, p_value->long_speed_cmps);
    Encode_si16(p, p_pos, p_value->lat_speed_cmps);
    Encode_si16(p, p_pos, p_value->abs_speed_cmps);
    Encode_u8(p, p_pos, p_value->track_id);
    Encode_u8(p, p_pos, p_value->classification_prob_pcnt);
    Encode_si8(p, p_pos, p_value->impact_location_pcnt);
    Encode_bool_T(p, p_pos, p_value->valid);
    Encode_bool_T(p, p_pos, p_value->is_surpressed);
    Encode_bool_T(p, p_pos, p_value->is_stopped);
    Encode_bool_T(p, p_pos, p_value->is_collision_target_lost);
    Encode_bool_T(p, p_pos, p_value->is_seen_by_front_camera);
    Encode_bool_T(p, p_pos, p_value->is_countertraffic_or_overtakin);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->classification);
}

void SA_Dec_struct_CASP_common_lateral_act_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_common_lateral_act_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->curve_radius_m = Decode_si16(p, p_pos);
    p_value->stable_lane_width_cm = Decode_u16(p, p_pos);
    p_value->actual_lane_width_cm = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->lane_departure_status = SA_Dec_enum_CASP_lateral_deprt_status_E(p, p_pos);
    p_value->lcs_lane_info = SA_Dec_enum_CASP_lcs_lane_info_E(p, p_pos);
    p_value->ego_line_crossing_status = SA_Dec_enum_CASP_line_crossing_direction_E(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_common_lateral_act_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_common_lateral_act_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->curve_radius_m);
    Encode_u16(p, p_pos, p_value->stable_lane_width_cm);
    Encode_u16(p, p_pos, p_value->actual_lane_width_cm);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_lateral_deprt_status_E(p, p_pos, p_value->lane_departure_status);
    SA_Enc_enum_CASP_lcs_lane_info_E(p, p_pos, p_value->lcs_lane_info);
    SA_Enc_enum_CASP_line_crossing_direction_E(p, p_pos, p_value->ego_line_crossing_status);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_ego_lane_change_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ego_lane_change_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->status = SA_Dec_enum_CASP_ego_lane_status_E(p, p_pos);
    p_value->lane_change_direction = SA_Dec_enum_CASP_lane_change_direction_E(p, p_pos);
}

void SA_Enc_struct_CASP_ego_lane_change_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ego_lane_change_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_ego_lane_status_E(p, p_pos, p_value->status);
    SA_Enc_enum_CASP_lane_change_direction_E(p, p_pos, p_value->lane_change_direction);
}

enum CASP_ego_lane_status_E SA_Dec_enum_CASP_ego_lane_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ego_lane_status_E value;
    
    value = (enum CASP_ego_lane_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ego_lane_status_E(u8* const p, u32* const p_pos, const enum CASP_ego_lane_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_elk_activation_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_elk_activation_data_S* const p_value)
{
    p_value->left_line_curvature = Decode_f32(p, p_pos);
    p_value->right_line_curvature = Decode_f32(p, p_pos);
    p_value->left_line_curvature_rate = Decode_f32(p, p_pos);
    p_value->right_line_curvature_rate = Decode_f32(p, p_pos);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->left_line_yaw_angle_10th_mrad = Decode_si16(p, p_pos);
    p_value->right_line_yaw_angle_10th_mrad = Decode_si16(p, p_pos);
    p_value->dist_to_left_line_bumper_cm = Decode_si16(p, p_pos);
    p_value->dist_to_right_line_bumper_cm = Decode_si16(p, p_pos);
    p_value->lat_speed_to_left_bound_cmps = Decode_si16(p, p_pos);
    p_value->lat_speed_to_right_bound_cmps = Decode_si16(p, p_pos);
    p_value->time_to_bound_crossing_left_ms = Decode_u16(p, p_pos);
    p_value->time_to_bound_crossing_right_ms = Decode_u16(p, p_pos);
    p_value->time_to_lane_crossing_left_ms = Decode_u16(p, p_pos);
    p_value->time_to_lane_crossing_right_ms = Decode_u16(p, p_pos);
    p_value->boundary_type_left = SA_Dec_enum_CASP_boundary_type_E(p, p_pos);
    p_value->boundary_type_right = SA_Dec_enum_CASP_boundary_type_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_rb_present_next_to_left_line = Decode_bool_T(p, p_pos);
    p_value->is_rb_present_next_to_right_line = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_elk_activation_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_elk_activation_data_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->left_line_curvature);
    Encode_f32(p, p_pos, p_value->right_line_curvature);
    Encode_f32(p, p_pos, p_value->left_line_curvature_rate);
    Encode_f32(p, p_pos, p_value->right_line_curvature_rate);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->left_line_yaw_angle_10th_mrad);
    Encode_si16(p, p_pos, p_value->right_line_yaw_angle_10th_mrad);
    Encode_si16(p, p_pos, p_value->dist_to_left_line_bumper_cm);
    Encode_si16(p, p_pos, p_value->dist_to_right_line_bumper_cm);
    Encode_si16(p, p_pos, p_value->lat_speed_to_left_bound_cmps);
    Encode_si16(p, p_pos, p_value->lat_speed_to_right_bound_cmps);
    Encode_u16(p, p_pos, p_value->time_to_bound_crossing_left_ms);
    Encode_u16(p, p_pos, p_value->time_to_bound_crossing_right_ms);
    Encode_u16(p, p_pos, p_value->time_to_lane_crossing_left_ms);
    Encode_u16(p, p_pos, p_value->time_to_lane_crossing_right_ms);
    SA_Enc_enum_CASP_boundary_type_E(p, p_pos, p_value->boundary_type_left);
    SA_Enc_enum_CASP_boundary_type_E(p, p_pos, p_value->boundary_type_right);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_rb_present_next_to_left_line);
    Encode_bool_T(p, p_pos, p_value->is_rb_present_next_to_right_line);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_elmo_ref_polynomials_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_elmo_ref_polynomials_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->lcs_reference_polynomial);
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->elk_reference_polynomial);
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->left_adj_reference_polynomial);
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->right_adj_reference_polynomial);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lcs_reference_validity_range_m = Decode_u8(p, p_pos);
    p_value->elk_reference_validity_range_m = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->lcs_reference_valid = Decode_bool_T(p, p_pos);
    p_value->elk_reference_valid = Decode_bool_T(p, p_pos);
    p_value->left_adj_reference_valid = Decode_bool_T(p, p_pos);
    p_value->right_adj_reference_valid = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_elmo_ref_polynomials_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_elmo_ref_polynomials_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->lcs_reference_polynomial);
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->elk_reference_polynomial);
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->left_adj_reference_polynomial);
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->right_adj_reference_polynomial);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->lcs_reference_validity_range_m);
    Encode_u8(p, p_pos, p_value->elk_reference_validity_range_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->lcs_reference_valid);
    Encode_bool_T(p, p_pos, p_value->elk_reference_valid);
    Encode_bool_T(p, p_pos, p_value->left_adj_reference_valid);
    Encode_bool_T(p, p_pos, p_value->right_adj_reference_valid);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_encroachment_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_encroachment_info_S* const p_value)
{
    p_value->host_overlap_perc = Decode_si16(p, p_pos);
    p_value->host_lane_clearance_cm = Decode_si16(p, p_pos);
    p_value->clearance_classification = SA_Dec_enum_CASP_clearance_side_E(p, p_pos);
}

void SA_Enc_struct_CASP_encroachment_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_encroachment_info_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->host_overlap_perc);
    Encode_si16(p, p_pos, p_value->host_lane_clearance_cm);
    SA_Enc_enum_CASP_clearance_side_E(p, p_pos, p_value->clearance_classification);
}

void SA_Dec_struct_CASP_eshil_target_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_eshil_target_info_S* const p_value)
{
    SA_Dec_struct_CASP_encroachment_info_S(p, p_pos, &p_value->encroachment_info);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->vehicle_abs_speed_10th_mps = Decode_si16(p, p_pos);
    p_value->y_pos_100th_m = Decode_si16(p, p_pos);
    p_value->vehicle_ttc_100th_s = Decode_u16(p, p_pos);
    p_value->id_veh = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->vehicle_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
}

void SA_Enc_struct_CASP_eshil_target_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_eshil_target_info_S* const p_value)
{
    SA_Enc_struct_CASP_encroachment_info_S(p, p_pos, &p_value->encroachment_info);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->vehicle_abs_speed_10th_mps);
    Encode_si16(p, p_pos, p_value->y_pos_100th_m);
    Encode_u16(p, p_pos, p_value->vehicle_ttc_100th_s);
    Encode_u8(p, p_pos, p_value->id_veh);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->vehicle_classification);
}

void SA_Dec_struct_CASP_gen_selected_target_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_gen_selected_target_S* const p_value)
{
    SA_Dec_struct_CASP_dyn_obj_enrichment_S(p, p_pos, &p_value->extended_info);
    SA_Dec_struct_CASP_accel_with_covar_matrix_S(p, p_pos, &p_value->accel);
    SA_Dec_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos);
    SA_Dec_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel);
    p_value->distance_to_bumper_cm = Decode_si32(p, p_pos);
    p_value->length_cm = Decode_u16(p, p_pos);
    p_value->width_cm = Decode_u16(p, p_pos);
    p_value->object_age_ms = Decode_u16(p, p_pos);
    p_value->is_lost = Decode_bool_T(p, p_pos);
    p_value->is_lost_wo_target_age = Decode_bool_T(p, p_pos);
    p_value->target_is_braking = Decode_bool_T(p, p_pos);
    p_value->is_selected = Decode_bool_T(p, p_pos);
    p_value->intended_cutout = Decode_bool_T(p, p_pos);
    p_value->is_cutin = Decode_bool_T(p, p_pos);
    p_value->is_faster_lane_target = Decode_bool_T(p, p_pos);
    p_value->motion_type = SA_Dec_enum_CASP_motion_type_E(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->blinker_direction = SA_Dec_enum_CASP_blinker_info_E(p, p_pos);
    p_value->simult_lane_change = SA_Dec_enum_CASP_lane_change_direction_E(p, p_pos);
}

void SA_Enc_struct_CASP_gen_selected_target_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_gen_selected_target_S* const p_value)
{
    SA_Enc_struct_CASP_dyn_obj_enrichment_S(p, p_pos, &p_value->extended_info);
    SA_Enc_struct_CASP_accel_with_covar_matrix_S(p, p_pos, &p_value->accel);
    SA_Enc_struct_CASP_pos_with_covar_matrix_S(p, p_pos, &p_value->pos);
    SA_Enc_struct_CASP_vel_with_covar_matrix_S(p, p_pos, &p_value->vel);
    Encode_si32(p, p_pos, p_value->distance_to_bumper_cm);
    Encode_u16(p, p_pos, p_value->length_cm);
    Encode_u16(p, p_pos, p_value->width_cm);
    Encode_u16(p, p_pos, p_value->object_age_ms);
    Encode_bool_T(p, p_pos, p_value->is_lost);
    Encode_bool_T(p, p_pos, p_value->is_lost_wo_target_age);
    Encode_bool_T(p, p_pos, p_value->target_is_braking);
    Encode_bool_T(p, p_pos, p_value->is_selected);
    Encode_bool_T(p, p_pos, p_value->intended_cutout);
    Encode_bool_T(p, p_pos, p_value->is_cutin);
    Encode_bool_T(p, p_pos, p_value->is_faster_lane_target);
    SA_Enc_enum_CASP_motion_type_E(p, p_pos, p_value->motion_type);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->classification);
    SA_Enc_enum_CASP_blinker_info_E(p, p_pos, p_value->blinker_direction);
    SA_Enc_enum_CASP_lane_change_direction_E(p, p_pos, p_value->simult_lane_change);
}

enum CASP_lane_change_direction_E SA_Dec_enum_CASP_lane_change_direction_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_change_direction_E value;
    
    value = (enum CASP_lane_change_direction_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_change_direction_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_direction_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_change_usability_E SA_Dec_enum_CASP_lane_change_usability_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_change_usability_E value;
    
    value = (enum CASP_lane_change_usability_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_change_usability_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_usability_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lane_object_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lane_object_info_S* const p_value)
{
    p_value->dist_ego_rear_to_trgt_front_cm = Decode_si16(p, p_pos);
    p_value->dist_ego_front_to_trgt_rear_cm = Decode_si16(p, p_pos);
    p_value->long_speed_cmps = Decode_si16(p, p_pos);
    p_value->long_acc_cmps2 = Decode_si16(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->blinker_direction = SA_Dec_enum_CASP_blinker_info_E(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->is_brake_light_on = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lane_object_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lane_object_info_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->dist_ego_rear_to_trgt_front_cm);
    Encode_si16(p, p_pos, p_value->dist_ego_front_to_trgt_rear_cm);
    Encode_si16(p, p_pos, p_value->long_speed_cmps);
    Encode_si16(p, p_pos, p_value->long_acc_cmps2);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->classification);
    SA_Enc_enum_CASP_blinker_info_E(p, p_pos, p_value->blinker_direction);
    Encode_u8(p, p_pos, p_value->id);
    Encode_bool_T(p, p_pos, p_value->is_brake_light_on);
}

void SA_Dec_struct_CASP_lane_objects_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lane_objects_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_left[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_right[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Dec_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_2nd_left[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Dec_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_2nd_right[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_lane_object_info_S(p, p_pos, &p_value->ego[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->num_adj_left = Decode_u8(p, p_pos);
    p_value->num_adj_right = Decode_u8(p, p_pos);
    p_value->num_ego = Decode_u8(p, p_pos);
    p_value->adj_left_first_front_obj_idx = Decode_u8(p, p_pos);
    p_value->adj_right_first_front_obj_idx = Decode_u8(p, p_pos);
    p_value->ego_first_front_obj_idx = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lane_objects_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lane_objects_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_left[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_right[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Enc_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_2nd_left[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Enc_struct_CASP_lane_object_info_S(p, p_pos, &p_value->adj_2nd_right[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_lane_object_info_S(p, p_pos, &p_value->ego[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->num_adj_left);
    Encode_u8(p, p_pos, p_value->num_adj_right);
    Encode_u8(p, p_pos, p_value->num_ego);
    Encode_u8(p, p_pos, p_value->adj_left_first_front_obj_idx);
    Encode_u8(p, p_pos, p_value->adj_right_first_front_obj_idx);
    Encode_u8(p, p_pos, p_value->ego_first_front_obj_idx);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_lateral_deprt_status_E SA_Dec_enum_CASP_lateral_deprt_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lateral_deprt_status_E value;
    
    value = (enum CASP_lateral_deprt_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lateral_deprt_status_E(u8* const p, u32* const p_pos, const enum CASP_lateral_deprt_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lcs_activation_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lcs_activation_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->activation_status = SA_Dec_enum_CASP_lcs_activation_status_E(p, p_pos);
    p_value->lane_recognition_status = SA_Dec_enum_CASP_lcs_lane_recogn_stat_E(p, p_pos);
    p_value->heading_angle_10th_mrad = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lcs_activation_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lcs_activation_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_lcs_activation_status_E(p, p_pos, p_value->activation_status);
    SA_Enc_enum_CASP_lcs_lane_recogn_stat_E(p, p_pos, p_value->lane_recognition_status);
    Encode_si16(p, p_pos, p_value->heading_angle_10th_mrad);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_lcs_activation_status_E SA_Dec_enum_CASP_lcs_activation_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lcs_activation_status_E value;
    
    value = (enum CASP_lcs_activation_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lcs_activation_status_E(u8* const p, u32* const p_pos, const enum CASP_lcs_activation_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lcs_lane_info_E SA_Dec_enum_CASP_lcs_lane_info_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lcs_lane_info_E value;
    
    value = (enum CASP_lcs_lane_info_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lcs_lane_info_E(u8* const p, u32* const p_pos, const enum CASP_lcs_lane_info_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lcs_lane_recogn_stat_E SA_Dec_enum_CASP_lcs_lane_recogn_stat_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lcs_lane_recogn_stat_E value;
    
    value = (enum CASP_lcs_lane_recogn_stat_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lcs_lane_recogn_stat_E(u8* const p, u32* const p_pos, const enum CASP_lcs_lane_recogn_stat_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_line_crossing_direction_E SA_Dec_enum_CASP_line_crossing_direction_E(const u8* const p, u32* const p_pos)
{
    enum CASP_line_crossing_direction_E value;
    
    value = (enum CASP_line_crossing_direction_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_line_crossing_direction_E(u8* const p, u32* const p_pos, const enum CASP_line_crossing_direction_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_long_targets_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_long_targets_S* const p_value)
{
    SA_Dec_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->primary_target);
    SA_Dec_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->left_lane_change_target);
    SA_Dec_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->right_lane_change_target);
    SA_Dec_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->undertake_target);
    SA_Dec_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->pedestrian_target);
    SA_Dec_struct_CASP_ca_selected_target_S(p, p_pos, &p_value->construction_area_target);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lock_on_dist_cm = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->obj_detected_in_ego_lane = Decode_bool_T(p, p_pos);
    p_value->unselected_slower_obj_ahead = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_long_targets_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_long_targets_S* const p_value)
{
    SA_Enc_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->primary_target);
    SA_Enc_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->left_lane_change_target);
    SA_Enc_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->right_lane_change_target);
    SA_Enc_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->undertake_target);
    SA_Enc_struct_CASP_gen_selected_target_S(p, p_pos, &p_value->pedestrian_target);
    SA_Enc_struct_CASP_ca_selected_target_S(p, p_pos, &p_value->construction_area_target);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->lock_on_dist_cm);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->obj_detected_in_ego_lane);
    Encode_bool_T(p, p_pos, p_value->unselected_slower_obj_ahead);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_obstruction_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_obstruction_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->obstruction_status_system = SA_Dec_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos);
    p_value->obstruction_status_vision = SA_Dec_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_obstruction_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_obstruction_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos, p_value->obstruction_status_system);
    SA_Enc_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos, p_value->obstruction_status_vision);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_oncoming_vehicle_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_oncoming_vehicle_info_S* const p_value)
{
    p_value->oncoming_vehicle_abs_speed_cmps = Decode_si16(p, p_pos);
    p_value->y_pos_for_oncoming_vehicle_cm = Decode_si16(p, p_pos);
    p_value->oncoming_vehicle_ttc_ms = Decode_u16(p, p_pos);
    p_value->id_oncoming_veh = Decode_u8(p, p_pos);
    p_value->vehicle_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->oncoming_veh_in_adjacent_lane = Decode_bool_T(p, p_pos);
    p_value->oncoming_vehicle_will_colide = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_oncoming_vehicle_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_oncoming_vehicle_info_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->oncoming_vehicle_abs_speed_cmps);
    Encode_si16(p, p_pos, p_value->y_pos_for_oncoming_vehicle_cm);
    Encode_u16(p, p_pos, p_value->oncoming_vehicle_ttc_ms);
    Encode_u8(p, p_pos, p_value->id_oncoming_veh);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->vehicle_classification);
    Encode_bool_T(p, p_pos, p_value->oncoming_veh_in_adjacent_lane);
    Encode_bool_T(p, p_pos, p_value->oncoming_vehicle_will_colide);
}

void SA_Dec_struct_CASP_oncoming_vehicles_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_oncoming_vehicles_info_S* const p_value)
{
    SA_Dec_struct_CASP_oncoming_vehicle_info_S(p, p_pos, &p_value->oncoming_left_lane);
    SA_Dec_struct_CASP_oncoming_vehicle_info_S(p, p_pos, &p_value->oncoming_right_lane);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_oncoming_vehicles_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_oncoming_vehicles_info_S* const p_value)
{
    SA_Enc_struct_CASP_oncoming_vehicle_info_S(p, p_pos, &p_value->oncoming_left_lane);
    SA_Enc_struct_CASP_oncoming_vehicle_info_S(p, p_pos, &p_value->oncoming_right_lane);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_shil_activation_status_E SA_Dec_enum_CASP_shil_activation_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_shil_activation_status_E value;
    
    value = (enum CASP_shil_activation_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_shil_activation_status_E(u8* const p, u32* const p_pos, const enum CASP_shil_activation_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_shil_shift_reason_E SA_Dec_enum_CASP_shil_shift_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_shil_shift_reason_E value;
    
    value = (enum CASP_shil_shift_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_shil_shift_reason_E(u8* const p, u32* const p_pos, const enum CASP_shil_shift_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_shil_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_shil_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->shil_cancellation_rate = SA_Dec_enum_CASP_shil_cancellation_rate_E(p, p_pos);
    p_value->shil_shift_in_lane_status = SA_Dec_enum_CASP_shil_activation_status_E(p, p_pos);
    p_value->shil_shift_reason = SA_Dec_enum_CASP_shil_shift_reason_E(p, p_pos);
}

void SA_Enc_struct_CASP_shil_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_shil_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_shil_cancellation_rate_E(p, p_pos, p_value->shil_cancellation_rate);
    SA_Enc_enum_CASP_shil_activation_status_E(p, p_pos, p_value->shil_shift_in_lane_status);
    SA_Enc_enum_CASP_shil_shift_reason_E(p, p_pos, p_value->shil_shift_reason);
}

void SA_Dec_struct_CASP_slca_activation_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_slca_activation_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->left_lane_curve_radius_m = Decode_u16(p, p_pos);
    p_value->right_lane_curve_radius_m = Decode_u16(p, p_pos);
    p_value->adj_lane_type_left = SA_Dec_enum_CASP_adj_lane_type_E(p, p_pos);
    p_value->adj_lane_type_right = SA_Dec_enum_CASP_adj_lane_type_E(p, p_pos);
    p_value->adj_lane_usability_left = SA_Dec_enum_CASP_lane_change_usability_E(p, p_pos);
    p_value->adj_lane_usability_right = SA_Dec_enum_CASP_lane_change_usability_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->all_wheels_inside_ego_lane = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_slca_activation_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_slca_activation_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->left_lane_curve_radius_m);
    Encode_u16(p, p_pos, p_value->right_lane_curve_radius_m);
    SA_Enc_enum_CASP_adj_lane_type_E(p, p_pos, p_value->adj_lane_type_left);
    SA_Enc_enum_CASP_adj_lane_type_E(p, p_pos, p_value->adj_lane_type_right);
    SA_Enc_enum_CASP_lane_change_usability_E(p, p_pos, p_value->adj_lane_usability_left);
    SA_Enc_enum_CASP_lane_change_usability_E(p, p_pos, p_value->adj_lane_usability_right);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->all_wheels_inside_ego_lane);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_vehicle_following_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_vehicle_following_info_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->path_polynomial);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->concurrent_objects_count = Decode_u8(p, p_pos);
    p_value->conf_pcnt = Decode_u8(p, p_pos);
    p_value->detect_end_m = Decode_u8(p, p_pos);
    p_value->detect_start_m = Decode_si8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->path_polynomial_valid = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_vehicle_following_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_vehicle_following_info_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->path_polynomial);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->concurrent_objects_count);
    Encode_u8(p, p_pos, p_value->conf_pcnt);
    Encode_u8(p, p_pos, p_value->detect_end_m);
    Encode_si8(p, p_pos, p_value->detect_start_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->path_polynomial_valid);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_vru_collision_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_vru_collision_info_S* const p_value)
{
    p_value->abs_vel_cmps = Decode_si16(p, p_pos);
    p_value->y_pos_in_lane_cm = Decode_si16(p, p_pos);
    p_value->ttc_in_lane_ms = Decode_u16(p, p_pos);
    p_value->id_in_lane = Decode_u8(p, p_pos);
    p_value->object_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->speed_status = SA_Dec_enum_CASP_motion_type_E(p, p_pos);
    p_value->is_in_lane = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_vru_collision_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_vru_collision_info_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->abs_vel_cmps);
    Encode_si16(p, p_pos, p_value->y_pos_in_lane_cm);
    Encode_u16(p, p_pos, p_value->ttc_in_lane_ms);
    Encode_u8(p, p_pos, p_value->id_in_lane);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->object_classification);
    SA_Enc_enum_CASP_motion_type_E(p, p_pos, p_value->speed_status);
    Encode_bool_T(p, p_pos, p_value->is_in_lane);
}

void SA_Dec_struct_CASP_vru_lane_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_vru_lane_info_S* const p_value)
{
    SA_Dec_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->ego_lane);
    SA_Dec_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->adj_lane_left);
    SA_Dec_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->adj_lane_right);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_vru_lane_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_vru_lane_info_S* const p_value)
{
    SA_Enc_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->ego_lane);
    SA_Enc_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->adj_lane_left);
    SA_Enc_struct_CASP_vru_collision_info_S(p, p_pos, &p_value->adj_lane_right);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}


/* Encode function for CASP_shil_status_S */
u32 SERL_ADS_EncodeStruct_CASP_shil_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_shil_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_SHIL_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_SHIL_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_SHIL_STATUS_S.version );
        if(SERL_ADS_CASP_SHIL_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_shil_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_SHIL_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_SHIL_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_shil_status_S */
u32 SERL_ADS_DecodeStruct_CASP_shil_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_shil_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_SHIL_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_shil_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_oncoming_vehicles_info_S */
u32 SERL_ADS_EncodeStruct_CASP_oncoming_vehicles_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_oncoming_vehicles_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ONCOMING_VEHICLES_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ONCOMING_VEHICLES_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ONCOMING_VEHICLES_INFO_S.version );
        if(SERL_ADS_CASP_ONCOMING_VEHICLES_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_oncoming_vehicles_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ONCOMING_VEHICLES_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ONCOMING_VEHICLES_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_oncoming_vehicles_info_S */
u32 SERL_ADS_DecodeStruct_CASP_oncoming_vehicles_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_oncoming_vehicles_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ONCOMING_VEHICLES_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_oncoming_vehicles_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_eshil_target_info_S */
u32 SERL_ADS_EncodeStruct_CASP_eshil_target_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_eshil_target_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ESHIL_TARGET_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ESHIL_TARGET_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ESHIL_TARGET_INFO_S.version );
        if(SERL_ADS_CASP_ESHIL_TARGET_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_eshil_target_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ESHIL_TARGET_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ESHIL_TARGET_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_eshil_target_info_S */
u32 SERL_ADS_DecodeStruct_CASP_eshil_target_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_eshil_target_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ESHIL_TARGET_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_eshil_target_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_vru_lane_info_S */
u32 SERL_ADS_EncodeStruct_CASP_vru_lane_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_vru_lane_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_VRU_LANE_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_VRU_LANE_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_VRU_LANE_INFO_S.version );
        if(SERL_ADS_CASP_VRU_LANE_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_vru_lane_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_VRU_LANE_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_VRU_LANE_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_vru_lane_info_S */
u32 SERL_ADS_DecodeStruct_CASP_vru_lane_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_vru_lane_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_VRU_LANE_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_vru_lane_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_long_targets_S */
u32 SERL_ADS_EncodeStruct_CASP_long_targets_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_targets_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LONG_TARGETS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LONG_TARGETS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LONG_TARGETS_S.version );
        if(SERL_ADS_CASP_LONG_TARGETS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_long_targets_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LONG_TARGETS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LONG_TARGETS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_long_targets_S */
u32 SERL_ADS_DecodeStruct_CASP_long_targets_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_targets_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LONG_TARGETS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_long_targets_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_ego_lane_change_S */
u32 SERL_ADS_EncodeStruct_CASP_ego_lane_change_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ego_lane_change_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EGO_LANE_CHANGE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EGO_LANE_CHANGE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EGO_LANE_CHANGE_S.version );
        if(SERL_ADS_CASP_EGO_LANE_CHANGE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_ego_lane_change_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EGO_LANE_CHANGE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EGO_LANE_CHANGE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_ego_lane_change_S */
u32 SERL_ADS_DecodeStruct_CASP_ego_lane_change_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ego_lane_change_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EGO_LANE_CHANGE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_ego_lane_change_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_collision_target_S */
u32 SERL_ADS_EncodeStruct_CASP_collision_target_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_collision_target_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_COLLISION_TARGET_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_COLLISION_TARGET_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_COLLISION_TARGET_S.version );
        if(SERL_ADS_CASP_COLLISION_TARGET_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_collision_target_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_COLLISION_TARGET_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_COLLISION_TARGET_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_collision_target_S */
u32 SERL_ADS_DecodeStruct_CASP_collision_target_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_collision_target_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_COLLISION_TARGET_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_collision_target_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_vehicle_following_info_S */
u32 SERL_ADS_EncodeStruct_CASP_vehicle_following_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_vehicle_following_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_VEHICLE_FOLLOWING_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_VEHICLE_FOLLOWING_INFO_S.version );
        if(SERL_ADS_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_vehicle_following_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_VEHICLE_FOLLOWING_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_vehicle_following_info_S */
u32 SERL_ADS_DecodeStruct_CASP_vehicle_following_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_vehicle_following_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_VEHICLE_FOLLOWING_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_vehicle_following_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_elmo_ref_polynomials_S */
u32 SERL_ADS_EncodeStruct_CASP_elmo_ref_polynomials_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_elmo_ref_polynomials_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ELMO_REF_POLYNOMIALS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ELMO_REF_POLYNOMIALS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ELMO_REF_POLYNOMIALS_S.version );
        if(SERL_ADS_CASP_ELMO_REF_POLYNOMIALS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_elmo_ref_polynomials_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ELMO_REF_POLYNOMIALS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ELMO_REF_POLYNOMIALS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_elmo_ref_polynomials_S */
u32 SERL_ADS_DecodeStruct_CASP_elmo_ref_polynomials_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_elmo_ref_polynomials_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ELMO_REF_POLYNOMIALS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_elmo_ref_polynomials_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_common_lateral_act_data_S */
u32 SERL_ADS_EncodeStruct_CASP_common_lateral_act_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_common_lateral_act_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_COMMON_LATERAL_ACT_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_COMMON_LATERAL_ACT_DATA_S.version );
        if(SERL_ADS_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_common_lateral_act_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_COMMON_LATERAL_ACT_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_common_lateral_act_data_S */
u32 SERL_ADS_DecodeStruct_CASP_common_lateral_act_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_common_lateral_act_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_COMMON_LATERAL_ACT_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_common_lateral_act_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lcs_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_lcs_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lcs_activation_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LCS_ACTIVATION_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LCS_ACTIVATION_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LCS_ACTIVATION_DATA_S.version );
        if(SERL_ADS_CASP_LCS_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lcs_activation_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LCS_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LCS_ACTIVATION_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lcs_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_lcs_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lcs_activation_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LCS_ACTIVATION_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lcs_activation_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_elk_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_elk_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_elk_activation_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ELK_ACTIVATION_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ELK_ACTIVATION_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ELK_ACTIVATION_DATA_S.version );
        if(SERL_ADS_CASP_ELK_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_elk_activation_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ELK_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ELK_ACTIVATION_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_elk_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_elk_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_elk_activation_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ELK_ACTIVATION_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_elk_activation_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_slca_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_slca_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_slca_activation_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_SLCA_ACTIVATION_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_SLCA_ACTIVATION_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_SLCA_ACTIVATION_DATA_S.version );
        if(SERL_ADS_CASP_SLCA_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_slca_activation_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_SLCA_ACTIVATION_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_SLCA_ACTIVATION_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_slca_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_slca_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_slca_activation_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_SLCA_ACTIVATION_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_slca_activation_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_acc_ego_model_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_ego_model_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_ego_model_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACC_EGO_MODEL_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACC_EGO_MODEL_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACC_EGO_MODEL_INFO_S.version );
        if(SERL_ADS_CASP_ACC_EGO_MODEL_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_acc_ego_model_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACC_EGO_MODEL_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACC_EGO_MODEL_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_acc_ego_model_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_ego_model_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_ego_model_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACC_EGO_MODEL_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_acc_ego_model_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_obstruction_info_S */
u32 SERL_ADS_EncodeStruct_CASP_obstruction_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_obstruction_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_OBSTRUCTION_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_OBSTRUCTION_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_OBSTRUCTION_INFO_S.version );
        if(SERL_ADS_CASP_OBSTRUCTION_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_obstruction_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_OBSTRUCTION_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_OBSTRUCTION_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_obstruction_info_S */
u32 SERL_ADS_DecodeStruct_CASP_obstruction_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_obstruction_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_OBSTRUCTION_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_obstruction_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lane_objects_info_S */
u32 SERL_ADS_EncodeStruct_CASP_lane_objects_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lane_objects_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LANE_OBJECTS_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LANE_OBJECTS_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LANE_OBJECTS_INFO_S.version );
        if(SERL_ADS_CASP_LANE_OBJECTS_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lane_objects_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LANE_OBJECTS_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LANE_OBJECTS_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lane_objects_info_S */
u32 SERL_ADS_DecodeStruct_CASP_lane_objects_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lane_objects_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LANE_OBJECTS_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lane_objects_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

