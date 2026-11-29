#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_ctl.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_fun.h"


enum CASP_accel_req_reason_E SA_Dec_enum_CASP_accel_req_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_accel_req_reason_E value;
    
    value = (enum CASP_accel_req_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_accel_req_reason_E(u8* const p, u32* const p_pos, const enum CASP_accel_req_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_fusa_hands_off_violation_E SA_Dec_enum_CASP_fusa_hands_off_violation_E(const u8* const p, u32* const p_pos)
{
    enum CASP_fusa_hands_off_violation_E value;
    
    value = (enum CASP_fusa_hands_off_violation_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_fusa_hands_off_violation_E(u8* const p, u32* const p_pos, const enum CASP_fusa_hands_off_violation_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_hold_status_request_E SA_Dec_enum_CASP_hold_status_request_E(const u8* const p, u32* const p_pos)
{
    enum CASP_hold_status_request_E value;
    
    value = (enum CASP_hold_status_request_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_hold_status_request_E(u8* const p, u32* const p_pos, const enum CASP_hold_status_request_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_jerk_level_E SA_Dec_enum_CASP_jerk_level_E(const u8* const p, u32* const p_pos)
{
    enum CASP_jerk_level_E value;
    
    value = (enum CASP_jerk_level_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_jerk_level_E(u8* const p, u32* const p_pos, const enum CASP_jerk_level_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lat_control_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_control_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->curvature_request_pm = Decode_f32(p, p_pos);
    p_value->lateral_torque_request_mnm = Decode_si16(p, p_pos);
    p_value->steering_whl_ang_req_100thdeg = Decode_si16(p, p_pos);
    p_value->steering_control_factor = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_control_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_control_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_f32(p, p_pos, p_value->curvature_request_pm);
    Encode_si16(p, p_pos, p_value->lateral_torque_request_mnm);
    Encode_si16(p, p_pos, p_value->steering_whl_ang_req_100thdeg);
    Encode_u8(p, p_pos, p_value->steering_control_factor);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_fusa_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_input_S* const p_value)
{
    SA_Dec_struct_CASP_lat_fusa_input_data_S(p, p_pos, &p_value->asil_data);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->crc8 = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_input_S* const p_value)
{
    SA_Enc_struct_CASP_lat_fusa_input_data_S(p, p_pos, &p_value->asil_data);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->crc8);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_fusa_input_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_input_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->steer_wheel_torque_mnm = Decode_si16(p, p_pos);
    p_value->steer_wheel_vel_ddegps = Decode_si16(p, p_pos);
    p_value->lat_accel_cmps2 = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->driver_hands_on_wheel = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_input_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_input_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->steer_wheel_torque_mnm);
    Encode_si16(p, p_pos, p_value->steer_wheel_vel_ddegps);
    Encode_si16(p, p_pos, p_value->lat_accel_cmps2);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->driver_hands_on_wheel);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_fusa_out_ctrl_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_out_ctrl_S* const p_value)
{
    p_value->lateral_torque_request_mnm = Decode_si16(p, p_pos);
    p_value->steering_whl_ang_req_100thdeg = Decode_si16(p, p_pos);
    p_value->steering_control_factor = Decode_u8(p, p_pos);
    p_value->lat_func_state = SA_Dec_enum_CASP_lcs_state_E(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_out_ctrl_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_out_ctrl_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->lateral_torque_request_mnm);
    Encode_si16(p, p_pos, p_value->steering_whl_ang_req_100thdeg);
    Encode_u8(p, p_pos, p_value->steering_control_factor);
    SA_Enc_enum_CASP_lcs_state_E(p, p_pos, p_value->lat_func_state);
}

void SA_Dec_struct_CASP_lat_fusa_out_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_out_flags_S* const p_value)
{
    p_value->hands_off_timing_violation = SA_Dec_enum_CASP_fusa_hands_off_violation_E(p, p_pos);
    p_value->driver_take_over = Decode_bool_T(p, p_pos);
    p_value->lat_acc_violated = Decode_bool_T(p, p_pos);
    p_value->lat_jerk_violated = Decode_bool_T(p, p_pos);
    p_value->ramp_up_limit_violation = Decode_bool_T(p, p_pos);
    p_value->ptf_fusa_internal_failure = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_out_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_out_flags_S* const p_value)
{
    SA_Enc_enum_CASP_fusa_hands_off_violation_E(p, p_pos, p_value->hands_off_timing_violation);
    Encode_bool_T(p, p_pos, p_value->driver_take_over);
    Encode_bool_T(p, p_pos, p_value->lat_acc_violated);
    Encode_bool_T(p, p_pos, p_value->lat_jerk_violated);
    Encode_bool_T(p, p_pos, p_value->ramp_up_limit_violation);
    Encode_bool_T(p, p_pos, p_value->ptf_fusa_internal_failure);
}

void SA_Dec_struct_CASP_lat_fusa_output_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_output_S* const p_value)
{
    SA_Dec_struct_CASP_lat_fusa_output_data_S(p, p_pos, &p_value->asil_data);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->crc8 = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_output_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_output_S* const p_value)
{
    SA_Enc_struct_CASP_lat_fusa_output_data_S(p, p_pos, &p_value->asil_data);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->crc8);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_fusa_output_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_fusa_output_data_S* const p_value)
{
    SA_Dec_struct_CASP_lat_fusa_out_ctrl_S(p, p_pos, &p_value->ctrl_output);
    SA_Dec_struct_CASP_lat_fusa_out_flags_S(p, p_pos, &p_value->safety_flags);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_fusa_output_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_fusa_output_data_S* const p_value)
{
    SA_Enc_struct_CASP_lat_fusa_out_ctrl_S(p, p_pos, &p_value->ctrl_output);
    SA_Enc_struct_CASP_lat_fusa_out_flags_S(p, p_pos, &p_value->safety_flags);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_loct_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_loct_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->accel_request_mmps2 = Decode_si16(p, p_pos);
    p_value->jerk_level = SA_Dec_enum_CASP_jerk_level_E(p, p_pos);
    p_value->accel_request_reason = SA_Dec_enum_CASP_accel_req_reason_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->planning_inp_was_used = Decode_bool_T(p, p_pos);
    p_value->roundabout_exit_flag = Decode_bool_T(p, p_pos);
    p_value->host_in_roundabout = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_loct_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_loct_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->accel_request_mmps2);
    SA_Enc_enum_CASP_jerk_level_E(p, p_pos, p_value->jerk_level);
    SA_Enc_enum_CASP_accel_req_reason_E(p, p_pos, p_value->accel_request_reason);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->planning_inp_was_used);
    Encode_bool_T(p, p_pos, p_value->roundabout_exit_flag);
    Encode_bool_T(p, p_pos, p_value->host_in_roundabout);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_longitud_control_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_longitud_control_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->acc_accel_request_cmps2 = Decode_si16(p, p_pos);
    p_value->acc_accel_request_raw_cmps2 = Decode_si16(p, p_pos);
    p_value->acc_real_dist_cm = Decode_u16(p, p_pos);
    p_value->acc_target_dist_cm = Decode_u16(p, p_pos);
    p_value->max_jerk_lim_cmps3 = Decode_u16(p, p_pos);
    p_value->min_jerk_lim_cmps3 = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->torque_control_mode = SA_Dec_enum_CASP_torque_ctrl_mode_E(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_longitud_control_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_longitud_control_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->acc_accel_request_cmps2);
    Encode_si16(p, p_pos, p_value->acc_accel_request_raw_cmps2);
    Encode_u16(p, p_pos, p_value->acc_real_dist_cm);
    Encode_u16(p, p_pos, p_value->acc_target_dist_cm);
    Encode_u16(p, p_pos, p_value->max_jerk_lim_cmps3);
    Encode_u16(p, p_pos, p_value->min_jerk_lim_cmps3);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_torque_ctrl_mode_E(p, p_pos, p_value->torque_control_mode);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_fusa_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_input_S* const p_value)
{
    SA_Dec_struct_CASP_lot_fusa_input_data_S(p, p_pos, &p_value->asil_data);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->crc8 = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_input_S* const p_value)
{
    SA_Enc_struct_CASP_lot_fusa_input_data_S(p, p_pos, &p_value->asil_data);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->crc8);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_fusa_input_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_input_data_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->vehicle_speed_cmps = Decode_u16(p, p_pos);
    p_value->throttle_pos_dpcnt = Decode_u16(p, p_pos);
    p_value->longitud_accel_cmps2 = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->inhibit_by_brake = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_input_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_input_data_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->vehicle_speed_cmps);
    Encode_u16(p, p_pos, p_value->throttle_pos_dpcnt);
    Encode_si16(p, p_pos, p_value->longitud_accel_cmps2);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_brake);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_fusa_out_ctrl_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_out_ctrl_S* const p_value)
{
    p_value->req_whl_brk_trq_nm = Decode_si16(p, p_pos);
    p_value->acc_accel_request_cmps2 = Decode_si16(p, p_pos);
    p_value->req_whl_pwt_trq_nm = Decode_si16(p, p_pos);
    p_value->acc_state = SA_Dec_enum_CASP_acc_state_info_E(p, p_pos);
    p_value->fusa_lotq_available = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_out_ctrl_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_out_ctrl_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->req_whl_brk_trq_nm);
    Encode_si16(p, p_pos, p_value->acc_accel_request_cmps2);
    Encode_si16(p, p_pos, p_value->req_whl_pwt_trq_nm);
    SA_Enc_enum_CASP_acc_state_info_E(p, p_pos, p_value->acc_state);
    Encode_bool_T(p, p_pos, p_value->fusa_lotq_available);
}

void SA_Dec_struct_CASP_lot_fusa_out_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_out_flags_S* const p_value)
{
    p_value->acc_active_while_drv_braking = Decode_bool_T(p, p_pos);
    p_value->brk_while_drv_overide = Decode_bool_T(p, p_pos);
    p_value->ptf_fusa_internal_failure = Decode_bool_T(p, p_pos);
    p_value->acc_initializing = Decode_bool_T(p, p_pos);
    p_value->target_accel_limit_violation = Decode_bool_T(p, p_pos);
    p_value->target_decel_limit_violation = Decode_bool_T(p, p_pos);
    p_value->target_jerk_limit_violation = Decode_bool_T(p, p_pos);
    p_value->target_elka_mrm_lim_violation = Decode_bool_T(p, p_pos);
    p_value->current_accel_limit_violation = Decode_bool_T(p, p_pos);
    p_value->current_decel_limit_violation = Decode_bool_T(p, p_pos);
    p_value->current_jerk_limit_violation = Decode_bool_T(p, p_pos);
    p_value->current_elka_mrm_lim_violation = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_out_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_out_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->acc_active_while_drv_braking);
    Encode_bool_T(p, p_pos, p_value->brk_while_drv_overide);
    Encode_bool_T(p, p_pos, p_value->ptf_fusa_internal_failure);
    Encode_bool_T(p, p_pos, p_value->acc_initializing);
    Encode_bool_T(p, p_pos, p_value->target_accel_limit_violation);
    Encode_bool_T(p, p_pos, p_value->target_decel_limit_violation);
    Encode_bool_T(p, p_pos, p_value->target_jerk_limit_violation);
    Encode_bool_T(p, p_pos, p_value->target_elka_mrm_lim_violation);
    Encode_bool_T(p, p_pos, p_value->current_accel_limit_violation);
    Encode_bool_T(p, p_pos, p_value->current_decel_limit_violation);
    Encode_bool_T(p, p_pos, p_value->current_jerk_limit_violation);
    Encode_bool_T(p, p_pos, p_value->current_elka_mrm_lim_violation);
}

void SA_Dec_struct_CASP_lot_fusa_output_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_output_S* const p_value)
{
    SA_Dec_struct_CASP_lot_fusa_output_data_S(p, p_pos, &p_value->asil_data);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->crc8 = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_output_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_output_S* const p_value)
{
    SA_Enc_struct_CASP_lot_fusa_output_data_S(p, p_pos, &p_value->asil_data);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->crc8);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_fusa_output_data_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_fusa_output_data_S* const p_value)
{
    SA_Dec_struct_CASP_lot_fusa_out_ctrl_S(p, p_pos, &p_value->ctrl_output);
    SA_Dec_struct_CASP_lot_fusa_out_flags_S(p, p_pos, &p_value->safety_flags);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_fusa_output_data_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_fusa_output_data_S* const p_value)
{
    SA_Enc_struct_CASP_lot_fusa_out_ctrl_S(p, p_pos, &p_value->ctrl_output);
    SA_Enc_struct_CASP_lot_fusa_out_flags_S(p, p_pos, &p_value->safety_flags);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_torque_control_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_torque_control_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->req_whl_brk_trq_nm = Decode_si16(p, p_pos);
    p_value->req_whl_pwt_trq_nm = Decode_si16(p, p_pos);
    p_value->req_whl_creeping_trq_nm = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->hold_status_request = SA_Dec_enum_CASP_hold_status_request_E(p, p_pos);
    p_value->is_brk_ctrl_req = Decode_bool_T(p, p_pos);
    p_value->is_pwt_ctrl_req = Decode_bool_T(p, p_pos);
    p_value->is_creeping_ctrl_req = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_torque_control_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_torque_control_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->req_whl_brk_trq_nm);
    Encode_si16(p, p_pos, p_value->req_whl_pwt_trq_nm);
    Encode_si16(p, p_pos, p_value->req_whl_creeping_trq_nm);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_hold_status_request_E(p, p_pos, p_value->hold_status_request);
    Encode_bool_T(p, p_pos, p_value->is_brk_ctrl_req);
    Encode_bool_T(p, p_pos, p_value->is_pwt_ctrl_req);
    Encode_bool_T(p, p_pos, p_value->is_creeping_ctrl_req);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lot_torque_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lot_torque_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->brk_pressure_kpa = Decode_si16(p, p_pos);
    p_value->brk_whl_trq_est_nm = Decode_si16(p, p_pos);
    p_value->min_whl_trq_for_release_nm = Decode_si16(p, p_pos);
    p_value->min_pwt_whl_trq_nm = Decode_si16(p, p_pos);
    p_value->max_pwt_whl_trq_nm = Decode_si16(p, p_pos);
    p_value->est_pwt_whl_trq_nm = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_brk_trq_transferred = Decode_bool_T(p, p_pos);
    p_value->is_pwt_trq_transferred = Decode_bool_T(p, p_pos);
    p_value->is_vehicle_hold = Decode_bool_T(p, p_pos);
    p_value->is_gear_shift_in_progress = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lot_torque_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lot_torque_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->brk_pressure_kpa);
    Encode_si16(p, p_pos, p_value->brk_whl_trq_est_nm);
    Encode_si16(p, p_pos, p_value->min_whl_trq_for_release_nm);
    Encode_si16(p, p_pos, p_value->min_pwt_whl_trq_nm);
    Encode_si16(p, p_pos, p_value->max_pwt_whl_trq_nm);
    Encode_si16(p, p_pos, p_value->est_pwt_whl_trq_nm);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_brk_trq_transferred);
    Encode_bool_T(p, p_pos, p_value->is_pwt_trq_transferred);
    Encode_bool_T(p, p_pos, p_value->is_vehicle_hold);
    Encode_bool_T(p, p_pos, p_value->is_gear_shift_in_progress);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_torque_ctrl_mode_E SA_Dec_enum_CASP_torque_ctrl_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_torque_ctrl_mode_E value;
    
    value = (enum CASP_torque_ctrl_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_torque_ctrl_mode_E(u8* const p, u32* const p_pos, const enum CASP_torque_ctrl_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}


/* Encode function for CASP_lat_control_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_control_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_CONTROL_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_CONTROL_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_CONTROL_S.version );
        if(SERL_ADS_CASP_LAT_CONTROL_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_control_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_CONTROL_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_CONTROL_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_control_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_control_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_CONTROL_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_control_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_longitud_control_S */
u32 SERL_ADS_EncodeStruct_CASP_longitud_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_longitud_control_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LONGITUD_CONTROL_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LONGITUD_CONTROL_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LONGITUD_CONTROL_S.version );
        if(SERL_ADS_CASP_LONGITUD_CONTROL_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_longitud_control_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LONGITUD_CONTROL_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LONGITUD_CONTROL_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_longitud_control_S */
u32 SERL_ADS_DecodeStruct_CASP_longitud_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_longitud_control_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LONGITUD_CONTROL_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_longitud_control_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_loct_info_S */
u32 SERL_ADS_EncodeStruct_CASP_loct_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_loct_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LOCT_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LOCT_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LOCT_INFO_S.version );
        if(SERL_ADS_CASP_LOCT_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_loct_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LOCT_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LOCT_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_loct_info_S */
u32 SERL_ADS_DecodeStruct_CASP_loct_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_loct_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LOCT_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_loct_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lot_torque_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_torque_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_torque_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LOT_TORQUE_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LOT_TORQUE_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LOT_TORQUE_INPUT_S.version );
        if(SERL_ADS_CASP_LOT_TORQUE_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lot_torque_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LOT_TORQUE_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LOT_TORQUE_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lot_torque_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_torque_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_torque_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LOT_TORQUE_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lot_torque_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lot_fusa_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_fusa_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_fusa_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LOT_FUSA_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LOT_FUSA_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LOT_FUSA_INPUT_S.version );
        if(SERL_ADS_CASP_LOT_FUSA_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lot_fusa_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LOT_FUSA_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LOT_FUSA_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lot_fusa_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_fusa_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_fusa_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LOT_FUSA_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lot_fusa_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lat_fusa_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_fusa_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_fusa_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_FUSA_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUSA_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUSA_INPUT_S.version );
        if(SERL_ADS_CASP_LAT_FUSA_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_fusa_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_FUSA_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_FUSA_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_fusa_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_fusa_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_fusa_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_FUSA_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_fusa_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lot_fusa_output_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_fusa_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_fusa_output_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LOT_FUSA_OUTPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LOT_FUSA_OUTPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LOT_FUSA_OUTPUT_S.version );
        if(SERL_ADS_CASP_LOT_FUSA_OUTPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lot_fusa_output_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LOT_FUSA_OUTPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LOT_FUSA_OUTPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lot_fusa_output_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_fusa_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_fusa_output_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LOT_FUSA_OUTPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lot_fusa_output_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lat_fusa_output_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_fusa_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_fusa_output_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_FUSA_OUTPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUSA_OUTPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUSA_OUTPUT_S.version );
        if(SERL_ADS_CASP_LAT_FUSA_OUTPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_fusa_output_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_FUSA_OUTPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_FUSA_OUTPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_fusa_output_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_fusa_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_fusa_output_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_FUSA_OUTPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_fusa_output_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lot_torque_control_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_torque_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_torque_control_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LOT_TORQUE_CONTROL_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LOT_TORQUE_CONTROL_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LOT_TORQUE_CONTROL_S.version );
        if(SERL_ADS_CASP_LOT_TORQUE_CONTROL_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lot_torque_control_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LOT_TORQUE_CONTROL_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LOT_TORQUE_CONTROL_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lot_torque_control_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_torque_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_torque_control_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LOT_TORQUE_CONTROL_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lot_torque_control_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

