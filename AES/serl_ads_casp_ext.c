#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_ext.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_gen.h"


void SA_Dec_struct_CASP_adj_lane_object_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_adj_lane_object_info_S* const p_value)
{
    SA_Dec_struct_CASP_shil_adj_lane_obj_info_S(p, p_pos, &p_value->shil_adjacent_lane_info);
    SA_Dec_struct_CASP_obj_collision_info_S(p, p_pos, &p_value->obj_coll_info_left_lane);
    SA_Dec_struct_CASP_obj_collision_info_S(p, p_pos, &p_value->obj_coll_info_right_lane);
    SA_Dec_struct_CASP_ego_lane_obj_coll_info_S(p, p_pos, &p_value->obj_coll_info_front_ego_lane);
    SA_Dec_struct_CASP_ego_lane_obj_coll_info_S(p, p_pos, &p_value->obj_coll_info_rear_ego_lane);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->allowed_spd_left_lane_cmps = Decode_u16(p, p_pos);
    p_value->allowed_spd_right_lane_cmps = Decode_u16(p, p_pos);
    p_value->allowed_spd_ego_lane_cmps = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_adj_lane_object_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_adj_lane_object_info_S* const p_value)
{
    SA_Enc_struct_CASP_shil_adj_lane_obj_info_S(p, p_pos, &p_value->shil_adjacent_lane_info);
    SA_Enc_struct_CASP_obj_collision_info_S(p, p_pos, &p_value->obj_coll_info_left_lane);
    SA_Enc_struct_CASP_obj_collision_info_S(p, p_pos, &p_value->obj_coll_info_right_lane);
    SA_Enc_struct_CASP_ego_lane_obj_coll_info_S(p, p_pos, &p_value->obj_coll_info_front_ego_lane);
    SA_Enc_struct_CASP_ego_lane_obj_coll_info_S(p, p_pos, &p_value->obj_coll_info_rear_ego_lane);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->allowed_spd_left_lane_cmps);
    Encode_u16(p, p_pos, p_value->allowed_spd_right_lane_cmps);
    Encode_u16(p, p_pos, p_value->allowed_spd_ego_lane_cmps);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_aeb_state_E SA_Dec_enum_CASP_aeb_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_aeb_state_E value;
    
    value = (enum CASP_aeb_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_aeb_state_E(u8* const p, u32* const p_pos, const enum CASP_aeb_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_aeb_trigger_source_E SA_Dec_enum_CASP_aeb_trigger_source_E(const u8* const p, u32* const p_pos)
{
    enum CASP_aeb_trigger_source_E value;
    
    value = (enum CASP_aeb_trigger_source_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_aeb_trigger_source_E(u8* const p, u32* const p_pos, const enum CASP_aeb_trigger_source_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_aes_ess_availability_E SA_Dec_enum_CASP_aes_ess_availability_E(const u8* const p, u32* const p_pos)
{
    enum CASP_aes_ess_availability_E value;
    
    value = (enum CASP_aes_ess_availability_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_aes_ess_availability_E(u8* const p, u32* const p_pos, const enum CASP_aes_ess_availability_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_aes_ess_free_path_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_aes_ess_free_path_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->trgt_lat_dst_to_left_at_ego_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_right_at_ego_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_left_at_col_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_right_at_col_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_next_left_at_ego_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_next_right_at_ego_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_next_left_at_col_cm = Decode_si16(p, p_pos);
    p_value->trgt_lat_dst_to_next_right_at_col_cm = Decode_si16(p, p_pos);
    p_value->dist_to_collision_cm = Decode_si16(p, p_pos);
    p_value->required_decel_current_ttc_cmps2 = Decode_si16(p, p_pos);
    p_value->time_to_collision_ms = Decode_u16(p, p_pos);
    p_value->steering_offset_to_left_cm = Decode_u16(p, p_pos);
    p_value->steering_offset_to_right_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_left_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_right_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_next_left_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_next_right_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_next_lane_threshold_cm = Decode_u16(p, p_pos);
    p_value->free_path_to_in_lane_threshold_cm = Decode_u16(p, p_pos);
    p_value->aes_ttc_threshold_ms = Decode_u16(p, p_pos);
    p_value->ego_dist_to_left_boundary_cm = Decode_u16(p, p_pos);
    p_value->ego_dist_to_right_boundary_cm = Decode_u16(p, p_pos);
    p_value->lat_freespace_beyond_trgt_cm = Decode_u16(p, p_pos);
    p_value->target_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->steering_allowed_in_lane = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->steering_allowed_in_adjacent_lane = SA_Dec_enum_CASP_aes_ess_lane_allowance_E(p, p_pos);
    p_value->adjacent_lanes_availability = SA_Dec_enum_CASP_aes_ess_availability_E(p, p_pos);
    p_value->collision_trgt_id = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_aes_alert_on = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_aes_ess_free_path_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_aes_ess_free_path_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_left_at_ego_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_right_at_ego_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_left_at_col_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_right_at_col_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_next_left_at_ego_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_next_right_at_ego_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_next_left_at_col_cm);
    Encode_si16(p, p_pos, p_value->trgt_lat_dst_to_next_right_at_col_cm);
    Encode_si16(p, p_pos, p_value->dist_to_collision_cm);
    Encode_si16(p, p_pos, p_value->required_decel_current_ttc_cmps2);
    Encode_u16(p, p_pos, p_value->time_to_collision_ms);
    Encode_u16(p, p_pos, p_value->steering_offset_to_left_cm);
    Encode_u16(p, p_pos, p_value->steering_offset_to_right_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_left_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_right_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_next_left_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_next_right_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_next_lane_threshold_cm);
    Encode_u16(p, p_pos, p_value->free_path_to_in_lane_threshold_cm);
    Encode_u16(p, p_pos, p_value->aes_ttc_threshold_ms);
    Encode_u16(p, p_pos, p_value->ego_dist_to_left_boundary_cm);
    Encode_u16(p, p_pos, p_value->ego_dist_to_right_boundary_cm);
    Encode_u16(p, p_pos, p_value->lat_freespace_beyond_trgt_cm);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->target_classification);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->steering_allowed_in_lane);
    SA_Enc_enum_CASP_aes_ess_lane_allowance_E(p, p_pos, p_value->steering_allowed_in_adjacent_lane);
    SA_Enc_enum_CASP_aes_ess_availability_E(p, p_pos, p_value->adjacent_lanes_availability);
    Encode_u8(p, p_pos, p_value->collision_trgt_id);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_aes_alert_on);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_aes_ess_lane_allowance_E SA_Dec_enum_CASP_aes_ess_lane_allowance_E(const u8* const p, u32* const p_pos)
{
    enum CASP_aes_ess_lane_allowance_E value;
    
    value = (enum CASP_aes_ess_lane_allowance_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_aes_ess_lane_allowance_E(u8* const p, u32* const p_pos, const enum CASP_aes_ess_lane_allowance_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_alca_ext_transitions_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_alca_ext_transitions_S* const p_value)
{
    p_value->use_ext_available = Decode_bool_T(p, p_pos);
    p_value->available = Decode_bool_T(p, p_pos);
    p_value->use_ext_request_reject = Decode_bool_T(p, p_pos);
    p_value->request_reject = Decode_bool_T(p, p_pos);
    p_value->is_lc_finished = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_alca_ext_transitions_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_alca_ext_transitions_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->use_ext_available);
    Encode_bool_T(p, p_pos, p_value->available);
    Encode_bool_T(p, p_pos, p_value->use_ext_request_reject);
    Encode_bool_T(p, p_pos, p_value->request_reject);
    Encode_bool_T(p, p_pos, p_value->is_lc_finished);
}

enum CASP_alca_mode_E SA_Dec_enum_CASP_alca_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_alca_mode_E value;
    
    value = (enum CASP_alca_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_alca_mode_E(u8* const p, u32* const p_pos, const enum CASP_alca_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_blinker_info_E SA_Dec_enum_CASP_blinker_info_E(const u8* const p, u32* const p_pos)
{
    enum CASP_blinker_info_E value;
    
    value = (enum CASP_blinker_info_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_blinker_info_E(u8* const p, u32* const p_pos, const enum CASP_blinker_info_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_brake_request_state_E SA_Dec_enum_CASP_brake_request_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_brake_request_state_E value;
    
    value = (enum CASP_brake_request_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_brake_request_state_E(u8* const p, u32* const p_pos, const enum CASP_brake_request_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_brake_system_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_brake_system_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->park_brake_operation_status = SA_Dec_enum_CASP_park_brake_oper_status_E(p, p_pos);
    p_value->brake_pedal_pressed = Decode_bool_T(p, p_pos);
    p_value->brake_in_error = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->brake_pedal_pos_pcnt = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_brake_system_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_brake_system_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_park_brake_oper_status_E(p, p_pos, p_value->park_brake_operation_status);
    Encode_bool_T(p, p_pos, p_value->brake_pedal_pressed);
    Encode_bool_T(p, p_pos, p_value->brake_in_error);
    Encode_bool_T(p, p_pos, p_value->valid);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_u8(p, p_pos, p_value->brake_pedal_pos_pcnt);
}

enum CASP_classification_E SA_Dec_enum_CASP_classification_E(const u8* const p, u32* const p_pos)
{
    enum CASP_classification_E value;
    
    value = (enum CASP_classification_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_classification_E(u8* const p, u32* const p_pos, const enum CASP_classification_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_desired_speed_request_E SA_Dec_enum_CASP_desired_speed_request_E(const u8* const p, u32* const p_pos)
{
    enum CASP_desired_speed_request_E value;
    
    value = (enum CASP_desired_speed_request_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_desired_speed_request_E(u8* const p, u32* const p_pos, const enum CASP_desired_speed_request_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_driver_acc_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_acc_input_S* const p_value)
{
    SA_Dec_struct_CASP_ext_decel_request_S(p, p_pos, &p_value->ext_decel_request);
    (void) memcpy(&p_value->ext_factor_desired_dist[0], &p[*p_pos], 8);
    *p_pos += 8U;
    p_value->max_set_speed = Decode_u8(p, p_pos);
    p_value->min_set_speed = Decode_u8(p, p_pos);
    p_value->driver_mode = Decode_u8(p, p_pos);
    p_value->curve_mode = Decode_u8(p, p_pos);
    p_value->ext_set_speed_value = Decode_u8(p, p_pos);
    p_value->ext_desired_time_gap_idx = Decode_u8(p, p_pos);
    p_value->set_speed_delta_req = Decode_si8(p, p_pos);
    p_value->ext_set_speed_req = SA_Dec_enum_CASP_desired_speed_request_E(p, p_pos);
    p_value->possible_faster_lane_side = SA_Dec_enum_CASP_possbl_faster_lane_side_E(p, p_pos);
    p_value->activation_set_req = Decode_bool_T(p, p_pos);
    p_value->activation_res_req = Decode_bool_T(p, p_pos);
    p_value->cancel_req = Decode_bool_T(p, p_pos);
    p_value->set_speed_incr_small_req = Decode_bool_T(p, p_pos);
    p_value->set_speed_decr_small_req = Decode_bool_T(p, p_pos);
    p_value->is_enabled = Decode_bool_T(p, p_pos);
    p_value->set_speed_incr_big_req = Decode_bool_T(p, p_pos);
    p_value->set_speed_decr_big_req = Decode_bool_T(p, p_pos);
    p_value->set_dist_next_req = Decode_bool_T(p, p_pos);
    p_value->set_dist_prev_req = Decode_bool_T(p, p_pos);
    p_value->set_speed_reset_req = Decode_bool_T(p, p_pos);
    p_value->driver_input_during_autorest = Decode_bool_T(p, p_pos);
    p_value->ext_desired_time_gap_req = Decode_bool_T(p, p_pos);
    p_value->inhibit_low_speed_curve = Decode_bool_T(p, p_pos);
    p_value->inhibit_preboost = Decode_bool_T(p, p_pos);
    p_value->inhibit_curve_ctrl_no_pred = Decode_bool_T(p, p_pos);
    p_value->inhibit_undertake_prev = Decode_bool_T(p, p_pos);
    p_value->override_undertake_prev = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_acc_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_acc_input_S* const p_value)
{
    SA_Enc_struct_CASP_ext_decel_request_S(p, p_pos, &p_value->ext_decel_request);
    (void) memcpy(&p[*p_pos], &p_value->ext_factor_desired_dist[0], 8);
    *p_pos += 8U;
    Encode_u8(p, p_pos, p_value->max_set_speed);
    Encode_u8(p, p_pos, p_value->min_set_speed);
    Encode_u8(p, p_pos, p_value->driver_mode);
    Encode_u8(p, p_pos, p_value->curve_mode);
    Encode_u8(p, p_pos, p_value->ext_set_speed_value);
    Encode_u8(p, p_pos, p_value->ext_desired_time_gap_idx);
    Encode_si8(p, p_pos, p_value->set_speed_delta_req);
    SA_Enc_enum_CASP_desired_speed_request_E(p, p_pos, p_value->ext_set_speed_req);
    SA_Enc_enum_CASP_possbl_faster_lane_side_E(p, p_pos, p_value->possible_faster_lane_side);
    Encode_bool_T(p, p_pos, p_value->activation_set_req);
    Encode_bool_T(p, p_pos, p_value->activation_res_req);
    Encode_bool_T(p, p_pos, p_value->cancel_req);
    Encode_bool_T(p, p_pos, p_value->set_speed_incr_small_req);
    Encode_bool_T(p, p_pos, p_value->set_speed_decr_small_req);
    Encode_bool_T(p, p_pos, p_value->is_enabled);
    Encode_bool_T(p, p_pos, p_value->set_speed_incr_big_req);
    Encode_bool_T(p, p_pos, p_value->set_speed_decr_big_req);
    Encode_bool_T(p, p_pos, p_value->set_dist_next_req);
    Encode_bool_T(p, p_pos, p_value->set_dist_prev_req);
    Encode_bool_T(p, p_pos, p_value->set_speed_reset_req);
    Encode_bool_T(p, p_pos, p_value->driver_input_during_autorest);
    Encode_bool_T(p, p_pos, p_value->ext_desired_time_gap_req);
    Encode_bool_T(p, p_pos, p_value->inhibit_low_speed_curve);
    Encode_bool_T(p, p_pos, p_value->inhibit_preboost);
    Encode_bool_T(p, p_pos, p_value->inhibit_curve_ctrl_no_pred);
    Encode_bool_T(p, p_pos, p_value->inhibit_undertake_prev);
    Encode_bool_T(p, p_pos, p_value->override_undertake_prev);
}

void SA_Dec_struct_CASP_driver_alca_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_alca_input_S* const p_value)
{
    SA_Dec_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Dec_struct_CASP_alca_ext_transitions_S(p, p_pos, &p_value->ext_transitions);
    p_value->mode = SA_Dec_enum_CASP_alca_mode_E(p, p_pos);
    p_value->handsoff_level = SA_Dec_enum_CASP_lcs_hands_off_level_E(p, p_pos);
    p_value->lane_change_request = SA_Dec_enum_CASP_lane_change_req_E(p, p_pos);
    p_value->lane_change_mode = SA_Dec_enum_CASP_lc_intensity_E(p, p_pos);
    p_value->is_active = Decode_bool_T(p, p_pos);
    p_value->auto_overtake_inhibit_right = Decode_bool_T(p, p_pos);
    p_value->auto_overtake_inhibit_left = Decode_bool_T(p, p_pos);
    p_value->is_overtake_confirmed = Decode_bool_T(p, p_pos);
    p_value->is_ramp_on_off_confirmed = Decode_bool_T(p, p_pos);
    p_value->is_dodging_confirmed = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_alca_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_alca_input_S* const p_value)
{
    SA_Enc_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Enc_struct_CASP_alca_ext_transitions_S(p, p_pos, &p_value->ext_transitions);
    SA_Enc_enum_CASP_alca_mode_E(p, p_pos, p_value->mode);
    SA_Enc_enum_CASP_lcs_hands_off_level_E(p, p_pos, p_value->handsoff_level);
    SA_Enc_enum_CASP_lane_change_req_E(p, p_pos, p_value->lane_change_request);
    SA_Enc_enum_CASP_lc_intensity_E(p, p_pos, p_value->lane_change_mode);
    Encode_bool_T(p, p_pos, p_value->is_active);
    Encode_bool_T(p, p_pos, p_value->auto_overtake_inhibit_right);
    Encode_bool_T(p, p_pos, p_value->auto_overtake_inhibit_left);
    Encode_bool_T(p, p_pos, p_value->is_overtake_confirmed);
    Encode_bool_T(p, p_pos, p_value->is_ramp_on_off_confirmed);
    Encode_bool_T(p, p_pos, p_value->is_dodging_confirmed);
}

void SA_Dec_struct_CASP_driver_ess_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_ess_input_S* const p_value)
{
    SA_Dec_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    p_value->driver_evasive_steering_status = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->inhibit_to_heading_alignment = Decode_bool_T(p, p_pos);
    p_value->is_active = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_ess_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_ess_input_S* const p_value)
{
    SA_Enc_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->driver_evasive_steering_status);
    Encode_bool_T(p, p_pos, p_value->inhibit_to_heading_alignment);
    Encode_bool_T(p, p_pos, p_value->is_active);
}

void SA_Dec_struct_CASP_driver_hmi_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_hmi_input_S* const p_value)
{
    SA_Dec_struct_CASP_driver_acc_input_S(p, p_pos, &p_value->acc_input);
    SA_Dec_struct_CASP_driver_pacc_input_S(p, p_pos, &p_value->pacc_input);
    SA_Dec_struct_CASP_driver_lat_input_S(p, p_pos, &p_value->lat_input);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->displayed_speed_100th = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->speed_unit = SA_Dec_enum_CASP_speed_unit_E(p, p_pos);
}

void SA_Enc_struct_CASP_driver_hmi_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_hmi_input_S* const p_value)
{
    SA_Enc_struct_CASP_driver_acc_input_S(p, p_pos, &p_value->acc_input);
    SA_Enc_struct_CASP_driver_pacc_input_S(p, p_pos, &p_value->pacc_input);
    SA_Enc_struct_CASP_driver_lat_input_S(p, p_pos, &p_value->lat_input);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->displayed_speed_100th);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_speed_unit_E(p, p_pos, p_value->speed_unit);
}

void SA_Dec_struct_CASP_driver_lat_common_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_lat_common_input_S* const p_value)
{
    p_value->eps_status = SA_Dec_enum_CASP_eps_status_E(p, p_pos);
    p_value->steer_mode_changing = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_lat_common_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_lat_common_input_S* const p_value)
{
    SA_Enc_enum_CASP_eps_status_E(p, p_pos, p_value->eps_status);
    Encode_bool_T(p, p_pos, p_value->steer_mode_changing);
}

void SA_Dec_struct_CASP_driver_lat_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_lat_input_S* const p_value)
{
    SA_Dec_struct_CASP_driver_lat_common_input_S(p, p_pos, &p_value->common);
    SA_Dec_struct_CASP_driver_lcs_input_S(p, p_pos, &p_value->lcs);
    SA_Dec_struct_CASP_driver_lka_input_S(p, p_pos, &p_value->lka);
    SA_Dec_struct_CASP_driver_ldw_input_S(p, p_pos, &p_value->ldw);
    SA_Dec_struct_CASP_driver_alca_input_S(p, p_pos, &p_value->alca);
    SA_Dec_struct_CASP_driver_ess_input_S(p, p_pos, &p_value->ess);
}

void SA_Enc_struct_CASP_driver_lat_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_lat_input_S* const p_value)
{
    SA_Enc_struct_CASP_driver_lat_common_input_S(p, p_pos, &p_value->common);
    SA_Enc_struct_CASP_driver_lcs_input_S(p, p_pos, &p_value->lcs);
    SA_Enc_struct_CASP_driver_lka_input_S(p, p_pos, &p_value->lka);
    SA_Enc_struct_CASP_driver_ldw_input_S(p, p_pos, &p_value->ldw);
    SA_Enc_struct_CASP_driver_alca_input_S(p, p_pos, &p_value->alca);
    SA_Enc_struct_CASP_driver_ess_input_S(p, p_pos, &p_value->ess);
}

void SA_Dec_struct_CASP_driver_lcs_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_lcs_input_S* const p_value)
{
    SA_Dec_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    p_value->handsoff_level = SA_Dec_enum_CASP_lcs_hands_off_level_E(p, p_pos);
    p_value->mrm_trigger = SA_Dec_enum_CASP_mrm_trigger_E(p, p_pos);
    p_value->shil_ext_cancellation_rate = SA_Dec_enum_CASP_shil_cancellation_rate_E(p, p_pos);
    p_value->is_active = Decode_bool_T(p, p_pos);
    p_value->is_switch_on = Decode_bool_T(p, p_pos);
    p_value->shil_inhibit = Decode_bool_T(p, p_pos);
    p_value->allow_shil_opposite_deact = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_lcs_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_lcs_input_S* const p_value)
{
    SA_Enc_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Enc_enum_CASP_lcs_hands_off_level_E(p, p_pos, p_value->handsoff_level);
    SA_Enc_enum_CASP_mrm_trigger_E(p, p_pos, p_value->mrm_trigger);
    SA_Enc_enum_CASP_shil_cancellation_rate_E(p, p_pos, p_value->shil_ext_cancellation_rate);
    Encode_bool_T(p, p_pos, p_value->is_active);
    Encode_bool_T(p, p_pos, p_value->is_switch_on);
    Encode_bool_T(p, p_pos, p_value->shil_inhibit);
    Encode_bool_T(p, p_pos, p_value->allow_shil_opposite_deact);
}

void SA_Dec_struct_CASP_driver_ldw_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_ldw_input_S* const p_value)
{
    SA_Dec_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    p_value->mode = SA_Dec_enum_CASP_ldw_mode_E(p, p_pos);
    p_value->is_active = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_ldw_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_ldw_input_S* const p_value)
{
    SA_Enc_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Enc_enum_CASP_ldw_mode_E(p, p_pos, p_value->mode);
    Encode_bool_T(p, p_pos, p_value->is_active);
}

void SA_Dec_struct_CASP_driver_lka_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_lka_input_S* const p_value)
{
    SA_Dec_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    p_value->mode = SA_Dec_enum_CASP_lka_mode_E(p, p_pos);
    p_value->reference_offset_cm = Decode_u8(p, p_pos);
    p_value->phase2_offset_shift_cm = Decode_u8(p, p_pos);
    p_value->is_bicycle_enabled = Decode_bool_T(p, p_pos);
    p_value->is_vcm_enabled = Decode_bool_T(p, p_pos);
    p_value->is_lanes_enabled = Decode_bool_T(p, p_pos);
    p_value->is_elk_lanes_enabled = Decode_bool_T(p, p_pos);
    p_value->is_elk_veh_stat_w_offs_enabled = Decode_bool_T(p, p_pos);
    p_value->is_elk_vcm_enabled = Decode_bool_T(p, p_pos);
    p_value->is_active = Decode_bool_T(p, p_pos);
    p_value->is_switch_on = Decode_bool_T(p, p_pos);
    p_value->is_veh_oncoming_enabled = Decode_bool_T(p, p_pos);
    p_value->is_bike_oncoming_enabled = Decode_bool_T(p, p_pos);
    p_value->is_road_edge_enabled = Decode_bool_T(p, p_pos);
    p_value->is_veh_overtake_enabled = Decode_bool_T(p, p_pos);
    p_value->is_bike_overtake_enabled = Decode_bool_T(p, p_pos);
    p_value->enable_shift_phase2 = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_lka_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_lka_input_S* const p_value)
{
    SA_Enc_struct_CASP_latfunc_inhibits_S(p, p_pos, &p_value->inhibits);
    SA_Enc_enum_CASP_lka_mode_E(p, p_pos, p_value->mode);
    Encode_u8(p, p_pos, p_value->reference_offset_cm);
    Encode_u8(p, p_pos, p_value->phase2_offset_shift_cm);
    Encode_bool_T(p, p_pos, p_value->is_bicycle_enabled);
    Encode_bool_T(p, p_pos, p_value->is_vcm_enabled);
    Encode_bool_T(p, p_pos, p_value->is_lanes_enabled);
    Encode_bool_T(p, p_pos, p_value->is_elk_lanes_enabled);
    Encode_bool_T(p, p_pos, p_value->is_elk_veh_stat_w_offs_enabled);
    Encode_bool_T(p, p_pos, p_value->is_elk_vcm_enabled);
    Encode_bool_T(p, p_pos, p_value->is_active);
    Encode_bool_T(p, p_pos, p_value->is_switch_on);
    Encode_bool_T(p, p_pos, p_value->is_veh_oncoming_enabled);
    Encode_bool_T(p, p_pos, p_value->is_bike_oncoming_enabled);
    Encode_bool_T(p, p_pos, p_value->is_road_edge_enabled);
    Encode_bool_T(p, p_pos, p_value->is_veh_overtake_enabled);
    Encode_bool_T(p, p_pos, p_value->is_bike_overtake_enabled);
    Encode_bool_T(p, p_pos, p_value->enable_shift_phase2);
}

void SA_Dec_struct_CASP_driver_pacc_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_pacc_input_S* const p_value)
{
    p_value->speed_limit_confirm_mode = SA_Dec_enum_CASP_speed_limit_confirm_mode_E(p, p_pos);
    p_value->speed_limit_confirmation_status = SA_Dec_enum_CASP_speed_limit_confirm_status_E(p, p_pos);
    p_value->const_speed_offset = Decode_si8(p, p_pos);
    p_value->speed_lim_unlimited = Decode_u8(p, p_pos);
    p_value->driver_mode_curve = Decode_u8(p, p_pos);
    p_value->is_pred_curve_enabled = Decode_bool_T(p, p_pos);
    p_value->is_pred_intersection_enabled = Decode_bool_T(p, p_pos);
    p_value->is_pred_highway_exit_enabled = Decode_bool_T(p, p_pos);
    p_value->inhibit_next_event = Decode_bool_T(p, p_pos);
    p_value->inhibit_curve_ctrl_pred = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_pacc_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_pacc_input_S* const p_value)
{
    SA_Enc_enum_CASP_speed_limit_confirm_mode_E(p, p_pos, p_value->speed_limit_confirm_mode);
    SA_Enc_enum_CASP_speed_limit_confirm_status_E(p, p_pos, p_value->speed_limit_confirmation_status);
    Encode_si8(p, p_pos, p_value->const_speed_offset);
    Encode_u8(p, p_pos, p_value->speed_lim_unlimited);
    Encode_u8(p, p_pos, p_value->driver_mode_curve);
    Encode_bool_T(p, p_pos, p_value->is_pred_curve_enabled);
    Encode_bool_T(p, p_pos, p_value->is_pred_intersection_enabled);
    Encode_bool_T(p, p_pos, p_value->is_pred_highway_exit_enabled);
    Encode_bool_T(p, p_pos, p_value->inhibit_next_event);
    Encode_bool_T(p, p_pos, p_value->inhibit_curve_ctrl_pred);
}

enum CASP_driver_seatbelt_status_E SA_Dec_enum_CASP_driver_seatbelt_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_driver_seatbelt_status_E value;
    
    value = (enum CASP_driver_seatbelt_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_driver_seatbelt_status_E(u8* const p, u32* const p_pos, const enum CASP_driver_seatbelt_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_dt_intersection_pt_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_dt_intersection_pt_info_S* const p_value)
{
    p_value->time_to_intersection_ms = Decode_u16(p, p_pos);
    p_value->distance_to_intersection_cm = Decode_u16(p, p_pos);
    p_value->target_tti_ms = Decode_u16(p, p_pos);
}

void SA_Enc_struct_CASP_dt_intersection_pt_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_dt_intersection_pt_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->time_to_intersection_ms);
    Encode_u16(p, p_pos, p_value->distance_to_intersection_cm);
    Encode_u16(p, p_pos, p_value->target_tti_ms);
}

enum CASP_ego_lane_departure_stat_E SA_Dec_enum_CASP_ego_lane_departure_stat_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ego_lane_departure_stat_E value;
    
    value = (enum CASP_ego_lane_departure_stat_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ego_lane_departure_stat_E(u8* const p, u32* const p_pos, const enum CASP_ego_lane_departure_stat_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_ego_lane_obj_coll_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ego_lane_obj_coll_info_S* const p_value)
{
    p_value->obj_ttc_ms = Decode_u16(p, p_pos);
    p_value->obj_abs_speed_cmps = Decode_si16(p, p_pos);
    p_value->obj_dtc_cm = Decode_si16(p, p_pos);
    p_value->obj_id = Decode_u8(p, p_pos);
    p_value->object_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->is_obj_present = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ego_lane_obj_coll_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ego_lane_obj_coll_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->obj_ttc_ms);
    Encode_si16(p, p_pos, p_value->obj_abs_speed_cmps);
    Encode_si16(p, p_pos, p_value->obj_dtc_cm);
    Encode_u8(p, p_pos, p_value->obj_id);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->object_classification);
    Encode_bool_T(p, p_pos, p_value->is_obj_present);
}

enum CASP_eps_status_E SA_Dec_enum_CASP_eps_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_eps_status_E value;
    
    value = (enum CASP_eps_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_eps_status_E(u8* const p, u32* const p_pos, const enum CASP_eps_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_ext_aeb_ess_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ext_aeb_ess_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->decel_request_cmps2 = Decode_si16(p, p_pos);
    p_value->time_to_collision_ms = Decode_u16(p, p_pos);
    p_value->aeb_state = SA_Dec_enum_CASP_aeb_state_E(p, p_pos);
    p_value->aeb_trigger_source = SA_Dec_enum_CASP_aeb_trigger_source_E(p, p_pos);
    p_value->decel_state = SA_Dec_enum_CASP_brake_request_state_E(p, p_pos);
    p_value->aeb_target_id = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_aeb_warning = Decode_bool_T(p, p_pos);
    p_value->is_aeb_braking = Decode_bool_T(p, p_pos);
    p_value->is_aeb_available = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ext_aeb_ess_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ext_aeb_ess_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->decel_request_cmps2);
    Encode_u16(p, p_pos, p_value->time_to_collision_ms);
    SA_Enc_enum_CASP_aeb_state_E(p, p_pos, p_value->aeb_state);
    SA_Enc_enum_CASP_aeb_trigger_source_E(p, p_pos, p_value->aeb_trigger_source);
    SA_Enc_enum_CASP_brake_request_state_E(p, p_pos, p_value->decel_state);
    Encode_u8(p, p_pos, p_value->aeb_target_id);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_aeb_warning);
    Encode_bool_T(p, p_pos, p_value->is_aeb_braking);
    Encode_bool_T(p, p_pos, p_value->is_aeb_available);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_ext_collision_target_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ext_collision_target_S* const p_value)
{
    SA_Dec_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_entry);
    SA_Dec_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_exit);
    p_value->projected_target_velocity_cmps = Decode_si16(p, p_pos);
    p_value->track_id = Decode_u8(p, p_pos);
    p_value->target_cta_info = SA_Dec_enum_CASP_target_cta_E(p, p_pos);
    p_value->has_collision = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ext_collision_target_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ext_collision_target_S* const p_value)
{
    SA_Enc_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_entry);
    SA_Enc_struct_CASP_dt_intersection_pt_info_S(p, p_pos, &p_value->pt_of_exit);
    Encode_si16(p, p_pos, p_value->projected_target_velocity_cmps);
    Encode_u8(p, p_pos, p_value->track_id);
    SA_Enc_enum_CASP_target_cta_E(p, p_pos, p_value->target_cta_info);
    Encode_bool_T(p, p_pos, p_value->has_collision);
}

void SA_Dec_struct_CASP_ext_collision_targets_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ext_collision_targets_S* const p_value)
{
    u16 i_dim1;

    p_value->num_objects = Decode_u8(p, p_pos);
    p_value->max_num_objects = Decode_u8(p, p_pos);

    if (p_value->max_num_objects > (sizeof(p_value->objects) / sizeof(p_value->objects[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_objects > p_value->max_num_objects)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_objects;++i_dim1)
    {
        SA_Dec_struct_CASP_ext_collision_target_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ext_collision_targets_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ext_collision_targets_S* const p_value)
{
    u16 i_dim1;

    Encode_u8(p, p_pos, p_value->num_objects);
    Encode_u8(p, p_pos, p_value->max_num_objects);

    if (p_value->max_num_objects > (sizeof(p_value->objects) / sizeof(p_value->objects[0])))
    {
        _ASSERT(FALSE);
    }

    if (p_value->num_objects > p_value->max_num_objects)
    {
        _ASSERT(FALSE);
    }

    for(i_dim1=0;i_dim1<(u16)p_value->max_num_objects;++i_dim1)
    {
        SA_Enc_struct_CASP_ext_collision_target_S(p, p_pos, &p_value->objects[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_ext_decel_request_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ext_decel_request_S* const p_value)
{
    p_value->desired_decel_cmps2 = Decode_u16(p, p_pos);
    p_value->final_desired_speed_100th_kph = Decode_u16(p, p_pos);
    p_value->is_control_requested = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ext_decel_request_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ext_decel_request_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->desired_decel_cmps2);
    Encode_u16(p, p_pos, p_value->final_desired_speed_100th_kph);
    Encode_bool_T(p, p_pos, p_value->is_control_requested);
}

void SA_Dec_struct_CASP_extended_veh_input_signals_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_extended_veh_input_signals_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->driver_seatbelt_status = SA_Dec_enum_CASP_driver_seatbelt_status_E(p, p_pos);
    p_value->blinker_info = SA_Dec_enum_CASP_blinker_info_E(p, p_pos);
    p_value->road_harshness = SA_Dec_enum_CASP_road_harshness_lvl_E(p, p_pos);
    p_value->abs_control_active = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_extended_veh_input_signals_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_extended_veh_input_signals_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_driver_seatbelt_status_E(p, p_pos, p_value->driver_seatbelt_status);
    SA_Enc_enum_CASP_blinker_info_E(p, p_pos, p_value->blinker_info);
    SA_Enc_enum_CASP_road_harshness_lvl_E(p, p_pos, p_value->road_harshness);
    Encode_bool_T(p, p_pos, p_value->abs_control_active);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_gear_pos_actual_E SA_Dec_enum_CASP_gear_pos_actual_E(const u8* const p, u32* const p_pos)
{
    enum CASP_gear_pos_actual_E value;
    
    value = (enum CASP_gear_pos_actual_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_gear_pos_actual_E(u8* const p, u32* const p_pos, const enum CASP_gear_pos_actual_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_gear_shift_request_E SA_Dec_enum_CASP_gear_shift_request_E(const u8* const p, u32* const p_pos)
{
    enum CASP_gear_shift_request_E value;
    
    value = (enum CASP_gear_shift_request_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_gear_shift_request_E(u8* const p, u32* const p_pos, const enum CASP_gear_shift_request_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_gyro_sensor_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_gyro_sensor_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lat_accel_cmps2 = Decode_si16(p, p_pos);
    p_value->longitud_accel_cmps2 = Decode_si16(p, p_pos);
    p_value->yaw_rate_mradps = Decode_si16(p, p_pos);
    p_value->yaw_rate_sensor_in_error = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_gyro_sensor_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_gyro_sensor_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->lat_accel_cmps2);
    Encode_si16(p, p_pos, p_value->longitud_accel_cmps2);
    Encode_si16(p, p_pos, p_value->yaw_rate_mradps);
    Encode_bool_T(p, p_pos, p_value->yaw_rate_sensor_in_error);
    Encode_bool_T(p, p_pos, p_value->valid);
    Encode_u8(p, p_pos, p_value->update_count);
}

enum CASP_lane_change_req_E SA_Dec_enum_CASP_lane_change_req_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_change_req_E value;
    
    value = (enum CASP_lane_change_req_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_change_req_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_req_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_latfunc_inhibits_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_latfunc_inhibits_S* const p_value)
{
    p_value->inhibit_to_fail = Decode_bool_T(p, p_pos);
    p_value->inhibit_to_suspend = Decode_bool_T(p, p_pos);
    p_value->inhibit_to_available = Decode_bool_T(p, p_pos);
    p_value->inhibit_to_ready_to_assist = Decode_bool_T(p, p_pos);
    p_value->driver_overrule = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_latfunc_inhibits_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_latfunc_inhibits_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->inhibit_to_fail);
    Encode_bool_T(p, p_pos, p_value->inhibit_to_suspend);
    Encode_bool_T(p, p_pos, p_value->inhibit_to_available);
    Encode_bool_T(p, p_pos, p_value->inhibit_to_ready_to_assist);
    Encode_bool_T(p, p_pos, p_value->driver_overrule);
}

enum CASP_lc_intensity_E SA_Dec_enum_CASP_lc_intensity_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lc_intensity_E value;
    
    value = (enum CASP_lc_intensity_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lc_intensity_E(u8* const p, u32* const p_pos, const enum CASP_lc_intensity_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lcs_hands_off_level_E SA_Dec_enum_CASP_lcs_hands_off_level_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lcs_hands_off_level_E value;
    
    value = (enum CASP_lcs_hands_off_level_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lcs_hands_off_level_E(u8* const p, u32* const p_pos, const enum CASP_lcs_hands_off_level_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_ldw_mode_E SA_Dec_enum_CASP_ldw_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ldw_mode_E value;
    
    value = (enum CASP_ldw_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ldw_mode_E(u8* const p, u32* const p_pos, const enum CASP_ldw_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lever_pos_E SA_Dec_enum_CASP_lever_pos_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lever_pos_E value;
    
    value = (enum CASP_lever_pos_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lever_pos_E(u8* const p, u32* const p_pos, const enum CASP_lever_pos_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lka_mode_E SA_Dec_enum_CASP_lka_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_mode_E value;
    
    value = (enum CASP_lka_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_mrm_trigger_E SA_Dec_enum_CASP_mrm_trigger_E(const u8* const p, u32* const p_pos)
{
    enum CASP_mrm_trigger_E value;
    
    value = (enum CASP_mrm_trigger_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_mrm_trigger_E(u8* const p, u32* const p_pos, const enum CASP_mrm_trigger_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_obj_collision_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_obj_collision_info_S* const p_value)
{
    p_value->rear_critical_distance_cm = Decode_u16(p, p_pos);
    p_value->front_obj_ttc_ms = Decode_u16(p, p_pos);
    p_value->rear_obj_ttc_ms = Decode_u16(p, p_pos);
    p_value->front_obj_dtc_cm = Decode_si16(p, p_pos);
    p_value->rear_obj_dtc_cm = Decode_si16(p, p_pos);
    p_value->front_obj_id = Decode_u8(p, p_pos);
    p_value->rear_obj_id = Decode_u8(p, p_pos);
    p_value->side_obj_id = Decode_u8(p, p_pos);
    p_value->front_obj_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->rear_obj_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->side_obj_classification = SA_Dec_enum_CASP_classification_E(p, p_pos);
    p_value->is_front_obj_present = Decode_bool_T(p, p_pos);
    p_value->is_rear_obj_present = Decode_bool_T(p, p_pos);
    p_value->is_side_object_present = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_obj_collision_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_obj_collision_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->rear_critical_distance_cm);
    Encode_u16(p, p_pos, p_value->front_obj_ttc_ms);
    Encode_u16(p, p_pos, p_value->rear_obj_ttc_ms);
    Encode_si16(p, p_pos, p_value->front_obj_dtc_cm);
    Encode_si16(p, p_pos, p_value->rear_obj_dtc_cm);
    Encode_u8(p, p_pos, p_value->front_obj_id);
    Encode_u8(p, p_pos, p_value->rear_obj_id);
    Encode_u8(p, p_pos, p_value->side_obj_id);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->front_obj_classification);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->rear_obj_classification);
    SA_Enc_enum_CASP_classification_E(p, p_pos, p_value->side_obj_classification);
    Encode_bool_T(p, p_pos, p_value->is_front_obj_present);
    Encode_bool_T(p, p_pos, p_value->is_rear_obj_present);
    Encode_bool_T(p, p_pos, p_value->is_side_object_present);
}

enum CASP_park_brake_oper_status_E SA_Dec_enum_CASP_park_brake_oper_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_park_brake_oper_status_E value;
    
    value = (enum CASP_park_brake_oper_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_park_brake_oper_status_E(u8* const p, u32* const p_pos, const enum CASP_park_brake_oper_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_possbl_faster_lane_side_E SA_Dec_enum_CASP_possbl_faster_lane_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_possbl_faster_lane_side_E value;
    
    value = (enum CASP_possbl_faster_lane_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_possbl_faster_lane_side_E(u8* const p, u32* const p_pos, const enum CASP_possbl_faster_lane_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_powertrain_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_powertrain_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->engine_speed_rpm = Decode_u32(p, p_pos);
    p_value->throttle_pos_dpcnt = Decode_u16(p, p_pos);
    p_value->clutch_pedal_pressed = Decode_bool_T(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->gear_pos_current = SA_Dec_enum_CASP_gear_pos_actual_E(p, p_pos);
    p_value->gear_lever_pos = SA_Dec_enum_CASP_lever_pos_E(p, p_pos);
    p_value->gear_shift_request = SA_Dec_enum_CASP_gear_shift_request_E(p, p_pos);
}

void SA_Enc_struct_CASP_powertrain_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_powertrain_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u32(p, p_pos, p_value->engine_speed_rpm);
    Encode_u16(p, p_pos, p_value->throttle_pos_dpcnt);
    Encode_bool_T(p, p_pos, p_value->clutch_pedal_pressed);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_gear_pos_actual_E(p, p_pos, p_value->gear_pos_current);
    SA_Enc_enum_CASP_lever_pos_E(p, p_pos, p_value->gear_lever_pos);
    SA_Enc_enum_CASP_gear_shift_request_E(p, p_pos, p_value->gear_shift_request);
}

enum CASP_road_harshness_lvl_E SA_Dec_enum_CASP_road_harshness_lvl_E(const u8* const p, u32* const p_pos)
{
    enum CASP_road_harshness_lvl_E value;
    
    value = (enum CASP_road_harshness_lvl_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_road_harshness_lvl_E(u8* const p, u32* const p_pos, const enum CASP_road_harshness_lvl_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_road_type_E SA_Dec_enum_CASP_road_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_road_type_E value;
    
    value = (enum CASP_road_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_road_type_E(u8* const p, u32* const p_pos, const enum CASP_road_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_shil_adj_lane_obj_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_shil_adj_lane_obj_info_S* const p_value)
{
    p_value->is_rear_object_left_hold = Decode_bool_T(p, p_pos);
    p_value->is_rear_object_right_hold = Decode_bool_T(p, p_pos);
    p_value->is_side_object_left_hold = Decode_bool_T(p, p_pos);
    p_value->is_side_object_right_hold = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_shil_adj_lane_obj_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_shil_adj_lane_obj_info_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->is_rear_object_left_hold);
    Encode_bool_T(p, p_pos, p_value->is_rear_object_right_hold);
    Encode_bool_T(p, p_pos, p_value->is_side_object_left_hold);
    Encode_bool_T(p, p_pos, p_value->is_side_object_right_hold);
}

enum CASP_shil_cancellation_rate_E SA_Dec_enum_CASP_shil_cancellation_rate_E(const u8* const p, u32* const p_pos)
{
    enum CASP_shil_cancellation_rate_E value;
    
    value = (enum CASP_shil_cancellation_rate_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_shil_cancellation_rate_E(u8* const p, u32* const p_pos, const enum CASP_shil_cancellation_rate_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_speed_limit_confirm_mode_E SA_Dec_enum_CASP_speed_limit_confirm_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_speed_limit_confirm_mode_E value;
    
    value = (enum CASP_speed_limit_confirm_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_speed_limit_confirm_mode_E(u8* const p, u32* const p_pos, const enum CASP_speed_limit_confirm_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_speed_limit_confirm_status_E SA_Dec_enum_CASP_speed_limit_confirm_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_speed_limit_confirm_status_E value;
    
    value = (enum CASP_speed_limit_confirm_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_speed_limit_confirm_status_E(u8* const p, u32* const p_pos, const enum CASP_speed_limit_confirm_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_speed_sensor_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_speed_sensor_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->front_left_wheel_vel_10th_rpm = Decode_si16(p, p_pos);
    p_value->front_right_wheel_vel_10th_rpm = Decode_si16(p, p_pos);
    p_value->rear_left_wheel_vel_10th_rpm = Decode_si16(p, p_pos);
    p_value->rear_right_wheel_vel_10th_rpm = Decode_si16(p, p_pos);
    p_value->vehicle_speed_cmps = Decode_si16(p, p_pos);
    p_value->front_left_wheel_pulse_count = Decode_u8(p, p_pos);
    p_value->front_right_wheel_pulse_count = Decode_u8(p, p_pos);
    p_value->rear_left_wheel_pulse_count = Decode_u8(p, p_pos);
    p_value->rear_right_wheel_pulse_count = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->front_left_whl_speed_sens_fail = Decode_bool_T(p, p_pos);
    p_value->front_right_whl_speed_sens_fail = Decode_bool_T(p, p_pos);
    p_value->rear_left_wheel_speed_sens_fail = Decode_bool_T(p, p_pos);
    p_value->rear_right_whl_speed_sens_fail = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_speed_sensor_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_speed_sensor_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->front_left_wheel_vel_10th_rpm);
    Encode_si16(p, p_pos, p_value->front_right_wheel_vel_10th_rpm);
    Encode_si16(p, p_pos, p_value->rear_left_wheel_vel_10th_rpm);
    Encode_si16(p, p_pos, p_value->rear_right_wheel_vel_10th_rpm);
    Encode_si16(p, p_pos, p_value->vehicle_speed_cmps);
    Encode_u8(p, p_pos, p_value->front_left_wheel_pulse_count);
    Encode_u8(p, p_pos, p_value->front_right_wheel_pulse_count);
    Encode_u8(p, p_pos, p_value->rear_left_wheel_pulse_count);
    Encode_u8(p, p_pos, p_value->rear_right_wheel_pulse_count);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->front_left_whl_speed_sens_fail);
    Encode_bool_T(p, p_pos, p_value->front_right_whl_speed_sens_fail);
    Encode_bool_T(p, p_pos, p_value->rear_left_wheel_speed_sens_fail);
    Encode_bool_T(p, p_pos, p_value->rear_right_whl_speed_sens_fail);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_speed_unit_E SA_Dec_enum_CASP_speed_unit_E(const u8* const p, u32* const p_pos)
{
    enum CASP_speed_unit_E value;
    
    value = (enum CASP_speed_unit_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_speed_unit_E(u8* const p, u32* const p_pos, const enum CASP_speed_unit_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_steering_sensor_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_steering_sensor_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->steer_wheel_angle_ddeg = Decode_si16(p, p_pos);
    p_value->steer_wheel_torque_mnm = Decode_si16(p, p_pos);
    p_value->steer_wheel_vel_ddegps = Decode_si16(p, p_pos);
    p_value->eps_motor_torque_mnm = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->driver_hands_off_whl = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_steering_sensor_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_steering_sensor_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->steer_wheel_angle_ddeg);
    Encode_si16(p, p_pos, p_value->steer_wheel_torque_mnm);
    Encode_si16(p, p_pos, p_value->steer_wheel_vel_ddegps);
    Encode_si16(p, p_pos, p_value->eps_motor_torque_mnm);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->driver_hands_off_whl);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_target_cta_E SA_Dec_enum_CASP_target_cta_E(const u8* const p, u32* const p_pos)
{
    enum CASP_target_cta_E value;
    
    value = (enum CASP_target_cta_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_target_cta_E(u8* const p, u32* const p_pos, const enum CASP_target_cta_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_temperature_sensor_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_temperature_sensor_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->outside_temperature_deg_cels = Decode_si8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_temperature_sensor_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_temperature_sensor_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_si8(p, p_pos, p_value->outside_temperature_deg_cels);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_veh_input_signals_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_veh_input_signals_S* const p_value)
{
    SA_Dec_struct_CASP_extended_veh_input_signals_S(p, p_pos, &p_value->ext_veh_input_signals);
    SA_Dec_struct_CASP_brake_system_input_S(p, p_pos, &p_value->brake_system_input);
    SA_Dec_struct_CASP_powertrain_input_S(p, p_pos, &p_value->powertrain_input);
    SA_Dec_struct_CASP_steering_sensor_input_S(p, p_pos, &p_value->steering_sensor_input);
    SA_Dec_struct_CASP_speed_sensor_input_S(p, p_pos, &p_value->speed_sensor_input);
    SA_Dec_struct_CASP_gyro_sensor_input_S(p, p_pos, &p_value->gyro_sensor_input);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_veh_input_signals_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_veh_input_signals_S* const p_value)
{
    SA_Enc_struct_CASP_extended_veh_input_signals_S(p, p_pos, &p_value->ext_veh_input_signals);
    SA_Enc_struct_CASP_brake_system_input_S(p, p_pos, &p_value->brake_system_input);
    SA_Enc_struct_CASP_powertrain_input_S(p, p_pos, &p_value->powertrain_input);
    SA_Enc_struct_CASP_steering_sensor_input_S(p, p_pos, &p_value->steering_sensor_input);
    SA_Enc_struct_CASP_speed_sensor_input_S(p, p_pos, &p_value->speed_sensor_input);
    SA_Enc_struct_CASP_gyro_sensor_input_S(p, p_pos, &p_value->gyro_sensor_input);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}


/* Encode function for CASP_driver_hmi_input_S */
u32 SERL_ADS_EncodeStruct_CASP_driver_hmi_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_driver_hmi_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_DRIVER_HMI_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_DRIVER_HMI_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_DRIVER_HMI_INPUT_S.version );
        if(SERL_ADS_CASP_DRIVER_HMI_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_driver_hmi_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_DRIVER_HMI_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_DRIVER_HMI_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_driver_hmi_input_S */
u32 SERL_ADS_DecodeStruct_CASP_driver_hmi_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_driver_hmi_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_DRIVER_HMI_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_driver_hmi_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_temperature_sensor_input_S */
u32 SERL_ADS_EncodeStruct_CASP_temperature_sensor_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_temperature_sensor_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_TEMPERATURE_SENSOR_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_TEMPERATURE_SENSOR_INPUT_S.version );
        if(SERL_ADS_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_temperature_sensor_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_TEMPERATURE_SENSOR_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_temperature_sensor_input_S */
u32 SERL_ADS_DecodeStruct_CASP_temperature_sensor_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_temperature_sensor_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_TEMPERATURE_SENSOR_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_temperature_sensor_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_veh_input_signals_S */
u32 SERL_ADS_EncodeStruct_CASP_veh_input_signals_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_veh_input_signals_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_VEH_INPUT_SIGNALS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_VEH_INPUT_SIGNALS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_VEH_INPUT_SIGNALS_S.version );
        if(SERL_ADS_CASP_VEH_INPUT_SIGNALS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_veh_input_signals_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_VEH_INPUT_SIGNALS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_VEH_INPUT_SIGNALS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_veh_input_signals_S */
u32 SERL_ADS_DecodeStruct_CASP_veh_input_signals_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_veh_input_signals_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_VEH_INPUT_SIGNALS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_veh_input_signals_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_ext_aeb_ess_input_S */
u32 SERL_ADS_EncodeStruct_CASP_ext_aeb_ess_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ext_aeb_ess_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EXT_AEB_ESS_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EXT_AEB_ESS_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EXT_AEB_ESS_INPUT_S.version );
        if(SERL_ADS_CASP_EXT_AEB_ESS_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_ext_aeb_ess_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EXT_AEB_ESS_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EXT_AEB_ESS_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_ext_aeb_ess_input_S */
u32 SERL_ADS_DecodeStruct_CASP_ext_aeb_ess_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ext_aeb_ess_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EXT_AEB_ESS_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_ext_aeb_ess_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_adj_lane_object_info_S */
u32 SERL_ADS_EncodeStruct_CASP_adj_lane_object_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_adj_lane_object_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ADJ_LANE_OBJECT_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ADJ_LANE_OBJECT_INFO_S.version );
        if(SERL_ADS_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_adj_lane_object_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ADJ_LANE_OBJECT_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_adj_lane_object_info_S */
u32 SERL_ADS_DecodeStruct_CASP_adj_lane_object_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_adj_lane_object_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ADJ_LANE_OBJECT_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_adj_lane_object_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_ext_collision_targets_S */
u32 SERL_ADS_EncodeStruct_CASP_ext_collision_targets_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ext_collision_targets_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EXT_COLLISION_TARGETS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EXT_COLLISION_TARGETS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EXT_COLLISION_TARGETS_S.version );
        if(SERL_ADS_CASP_EXT_COLLISION_TARGETS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_ext_collision_targets_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EXT_COLLISION_TARGETS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EXT_COLLISION_TARGETS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_ext_collision_targets_S */
u32 SERL_ADS_DecodeStruct_CASP_ext_collision_targets_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ext_collision_targets_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EXT_COLLISION_TARGETS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_ext_collision_targets_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_aes_ess_free_path_S */
u32 SERL_ADS_EncodeStruct_CASP_aes_ess_free_path_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_aes_ess_free_path_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_AES_ESS_FREE_PATH_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_AES_ESS_FREE_PATH_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_AES_ESS_FREE_PATH_S.version );
        if(SERL_ADS_CASP_AES_ESS_FREE_PATH_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_aes_ess_free_path_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_AES_ESS_FREE_PATH_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_AES_ESS_FREE_PATH_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_aes_ess_free_path_S */
u32 SERL_ADS_DecodeStruct_CASP_aes_ess_free_path_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_aes_ess_free_path_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_AES_ESS_FREE_PATH_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_aes_ess_free_path_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

