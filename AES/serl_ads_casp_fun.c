#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_fun.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_gen.h"


void SA_Dec_struct_CASP_acc_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_acc_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->acc_start_with_accel_or_res = Decode_bool_T(p, p_pos);
    p_value->driver_accel_pressed = Decode_bool_T(p, p_pos);
    p_value->keep_brake_activated = Decode_bool_T(p, p_pos);
    p_value->limit_accel_ext_autorest = Decode_bool_T(p, p_pos);
    p_value->is_lost = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->acc_state_info = SA_Dec_enum_CASP_acc_state_info_E(p, p_pos);
    p_value->acc_warning = SA_Dec_enum_CASP_acc_warning_indication_E(p, p_pos);
}

void SA_Enc_struct_CASP_acc_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_acc_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->acc_start_with_accel_or_res);
    Encode_bool_T(p, p_pos, p_value->driver_accel_pressed);
    Encode_bool_T(p, p_pos, p_value->keep_brake_activated);
    Encode_bool_T(p, p_pos, p_value->limit_accel_ext_autorest);
    Encode_bool_T(p, p_pos, p_value->is_lost);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_acc_state_info_E(p, p_pos, p_value->acc_state_info);
    SA_Enc_enum_CASP_acc_warning_indication_E(p, p_pos, p_value->acc_warning);
}

enum CASP_acc_leading_car_display_E SA_Dec_enum_CASP_acc_leading_car_display_E(const u8* const p, u32* const p_pos)
{
    enum CASP_acc_leading_car_display_E value;
    
    value = (enum CASP_acc_leading_car_display_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_acc_leading_car_display_E(u8* const p, u32* const p_pos, const enum CASP_acc_leading_car_display_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_acc_state_hmi_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_acc_state_hmi_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->acc_control_active = Decode_bool_T(p, p_pos);
    p_value->acc_driver_brake_request = Decode_bool_T(p, p_pos);
    p_value->acc_start_with_accel_or_res = Decode_bool_T(p, p_pos);
    p_value->acc_system_error_active = Decode_bool_T(p, p_pos);
    p_value->fs_acc_off_weather = Decode_bool_T(p, p_pos);
    p_value->fs_acc_off_weather_me_only = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->acc_leading_car_display = SA_Dec_enum_CASP_acc_leading_car_display_E(p, p_pos);
    p_value->acc_state_info = SA_Dec_enum_CASP_acc_state_info_E(p, p_pos);
}

void SA_Enc_struct_CASP_acc_state_hmi_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_acc_state_hmi_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->acc_control_active);
    Encode_bool_T(p, p_pos, p_value->acc_driver_brake_request);
    Encode_bool_T(p, p_pos, p_value->acc_start_with_accel_or_res);
    Encode_bool_T(p, p_pos, p_value->acc_system_error_active);
    Encode_bool_T(p, p_pos, p_value->fs_acc_off_weather);
    Encode_bool_T(p, p_pos, p_value->fs_acc_off_weather_me_only);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_acc_leading_car_display_E(p, p_pos, p_value->acc_leading_car_display);
    SA_Enc_enum_CASP_acc_state_info_E(p, p_pos, p_value->acc_state_info);
}

enum CASP_acc_state_info_E SA_Dec_enum_CASP_acc_state_info_E(const u8* const p, u32* const p_pos)
{
    enum CASP_acc_state_info_E value;
    
    value = (enum CASP_acc_state_info_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_acc_state_info_E(u8* const p, u32* const p_pos, const enum CASP_acc_state_info_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_acc_warning_indication_E SA_Dec_enum_CASP_acc_warning_indication_E(const u8* const p, u32* const p_pos)
{
    enum CASP_acc_warning_indication_E value;
    
    value = (enum CASP_acc_warning_indication_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_acc_warning_indication_E(u8* const p, u32* const p_pos, const enum CASP_acc_warning_indication_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_accf_fail_state_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_fail_state_S* const p_value)
{
    p_value->DTC_failure_w1 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_wo1 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_w2 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_wo2 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_w3 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_wo3 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_w4 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_tw3 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_two3 = Decode_bool_T(p, p_pos);
    p_value->DTC_failure_tw4 = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_camera_status = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_cam_status_me = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_fail_state_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_fail_state_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->DTC_failure_w1);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_wo1);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_w2);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_wo2);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_w3);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_wo3);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_w4);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_tw3);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_two3);
    Encode_bool_T(p, p_pos, p_value->DTC_failure_tw4);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_camera_status);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_cam_status_me);
}

void SA_Dec_struct_CASP_accf_generic_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_generic_input_S* const p_value)
{
    SA_Dec_struct_CASP_accf_inhibit_flags_S(p, p_pos, &p_value->inhibit_flags);
    SA_Dec_struct_CASP_accf_transition_flags_S(p, p_pos, &p_value->transition_flags);
    SA_Dec_struct_CASP_accf_start_logic_flags_S(p, p_pos, &p_value->start_logic_flags);
    SA_Dec_struct_CASP_accf_mode_flags_S(p, p_pos, &p_value->mode_flags);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_generic_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_generic_input_S* const p_value)
{
    SA_Enc_struct_CASP_accf_inhibit_flags_S(p, p_pos, &p_value->inhibit_flags);
    SA_Enc_struct_CASP_accf_transition_flags_S(p, p_pos, &p_value->transition_flags);
    SA_Enc_struct_CASP_accf_start_logic_flags_S(p, p_pos, &p_value->start_logic_flags);
    SA_Enc_struct_CASP_accf_mode_flags_S(p, p_pos, &p_value->mode_flags);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_accf_generic_outputs_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_generic_outputs_S* const p_value)
{
    SA_Dec_struct_CASP_accf_state_composite_S(p, p_pos, &p_value->acc_state_composite);
    SA_Dec_struct_CASP_accf_inhibit_signals_S(p, p_pos, &p_value->inhibit_signals);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_short_autorest_active = Decode_bool_T(p, p_pos);
    p_value->is_ext_autorest_active = Decode_bool_T(p, p_pos);
    p_value->is_stop_distance_ok = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_generic_outputs_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_generic_outputs_S* const p_value)
{
    SA_Enc_struct_CASP_accf_state_composite_S(p, p_pos, &p_value->acc_state_composite);
    SA_Enc_struct_CASP_accf_inhibit_signals_S(p, p_pos, &p_value->inhibit_signals);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_short_autorest_active);
    Encode_bool_T(p, p_pos, p_value->is_ext_autorest_active);
    Encode_bool_T(p, p_pos, p_value->is_stop_distance_ok);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_accf_inhibit_events_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_inhibit_events_S* const p_value)
{
    p_value->speed_out_of_range = Decode_bool_T(p, p_pos);
    p_value->speed_too_high = Decode_bool_T(p, p_pos);
    p_value->speed_too_low = Decode_bool_T(p, p_pos);
    p_value->accel_out_of_range = Decode_bool_T(p, p_pos);
    p_value->low_distance_to_target = Decode_bool_T(p, p_pos);
    p_value->target_vehicle_lost = Decode_bool_T(p, p_pos);
    p_value->vsa_off = Decode_bool_T(p, p_pos);
    p_value->vsa_active_short_time = Decode_bool_T(p, p_pos);
    p_value->vsa_active_long_time = Decode_bool_T(p, p_pos);
    p_value->abs_active_short_time = Decode_bool_T(p, p_pos);
    p_value->abs_active_long_time = Decode_bool_T(p, p_pos);
    p_value->wheel_spin_detected = Decode_bool_T(p, p_pos);
    p_value->rear_wheels_locked = Decode_bool_T(p, p_pos);
    p_value->driven_dist_too_short = Decode_bool_T(p, p_pos);
    p_value->ignition_init_not_ready = Decode_bool_T(p, p_pos);
    p_value->inhibit_initializing_system = Decode_bool_T(p, p_pos);
    p_value->transmission_in_neutral = Decode_bool_T(p, p_pos);
    p_value->transmission_in_L = Decode_bool_T(p, p_pos);
    p_value->transmission_in_parking = Decode_bool_T(p, p_pos);
    p_value->transmission_in_reverse = Decode_bool_T(p, p_pos);
    p_value->transmission_not_in_drive = Decode_bool_T(p, p_pos);
    p_value->MT_transmission_in_N = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_gear_1_or_mt_r = Decode_bool_T(p, p_pos);
    p_value->transmission_in_1 = Decode_bool_T(p, p_pos);
    p_value->transmission_in_2 = Decode_bool_T(p, p_pos);
    p_value->transmission_in_B = Decode_bool_T(p, p_pos);
    p_value->transmission_in_S = Decode_bool_T(p, p_pos);
    p_value->decel_by_paddle_shift = Decode_bool_T(p, p_pos);
    p_value->shift_up_req_long = Decode_bool_T(p, p_pos);
    p_value->shift_down_req_long = Decode_bool_T(p, p_pos);
    p_value->clutch_pressed = Decode_bool_T(p, p_pos);
    p_value->clutch_pressed_long = Decode_bool_T(p, p_pos);
    p_value->inhibit_brake_relay = Decode_bool_T(p, p_pos);
    p_value->inhibit_wheel_speed_sens = Decode_bool_T(p, p_pos);
    p_value->change_to_asl_isa = Decode_bool_T(p, p_pos);
    p_value->inhib_no_memory_speed = Decode_bool_T(p, p_pos);
    p_value->cancel_pressed = Decode_bool_T(p, p_pos);
    p_value->inhibit_brake_pressed = Decode_bool_T(p, p_pos);
    p_value->system_off_by_driver = Decode_bool_T(p, p_pos);
    p_value->epb_operated_by_driver = Decode_bool_T(p, p_pos);
    p_value->seatbelt_not_fastened = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_sonar_cmtc = Decode_bool_T(p, p_pos);
    p_value->inhibit_steep_hill = Decode_bool_T(p, p_pos);
    p_value->inhibit_steep_hill_up = Decode_bool_T(p, p_pos);
    p_value->inhibit_steep_hill_down = Decode_bool_T(p, p_pos);
    p_value->engine_rpm_too_high = Decode_bool_T(p, p_pos);
    p_value->engine_rpm_too_low = Decode_bool_T(p, p_pos);
    p_value->out_of_driving_mode = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_aeb = Decode_bool_T(p, p_pos);
    p_value->hold_time_long = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_parking_sonar_brake = Decode_bool_T(p, p_pos);
    p_value->brakepad_hightemp_standby = Decode_bool_T(p, p_pos);
    p_value->brakepad_hightemp_fallback = Decode_bool_T(p, p_pos);
    p_value->inhibit_by_drive_not_ready = Decode_bool_T(p, p_pos);
    p_value->inhibit_brakepad_temp_calc = Decode_bool_T(p, p_pos);
    p_value->inhibit_after_switch_press = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_inhibit_events_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_inhibit_events_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->speed_out_of_range);
    Encode_bool_T(p, p_pos, p_value->speed_too_high);
    Encode_bool_T(p, p_pos, p_value->speed_too_low);
    Encode_bool_T(p, p_pos, p_value->accel_out_of_range);
    Encode_bool_T(p, p_pos, p_value->low_distance_to_target);
    Encode_bool_T(p, p_pos, p_value->target_vehicle_lost);
    Encode_bool_T(p, p_pos, p_value->vsa_off);
    Encode_bool_T(p, p_pos, p_value->vsa_active_short_time);
    Encode_bool_T(p, p_pos, p_value->vsa_active_long_time);
    Encode_bool_T(p, p_pos, p_value->abs_active_short_time);
    Encode_bool_T(p, p_pos, p_value->abs_active_long_time);
    Encode_bool_T(p, p_pos, p_value->wheel_spin_detected);
    Encode_bool_T(p, p_pos, p_value->rear_wheels_locked);
    Encode_bool_T(p, p_pos, p_value->driven_dist_too_short);
    Encode_bool_T(p, p_pos, p_value->ignition_init_not_ready);
    Encode_bool_T(p, p_pos, p_value->inhibit_initializing_system);
    Encode_bool_T(p, p_pos, p_value->transmission_in_neutral);
    Encode_bool_T(p, p_pos, p_value->transmission_in_L);
    Encode_bool_T(p, p_pos, p_value->transmission_in_parking);
    Encode_bool_T(p, p_pos, p_value->transmission_in_reverse);
    Encode_bool_T(p, p_pos, p_value->transmission_not_in_drive);
    Encode_bool_T(p, p_pos, p_value->MT_transmission_in_N);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_gear_1_or_mt_r);
    Encode_bool_T(p, p_pos, p_value->transmission_in_1);
    Encode_bool_T(p, p_pos, p_value->transmission_in_2);
    Encode_bool_T(p, p_pos, p_value->transmission_in_B);
    Encode_bool_T(p, p_pos, p_value->transmission_in_S);
    Encode_bool_T(p, p_pos, p_value->decel_by_paddle_shift);
    Encode_bool_T(p, p_pos, p_value->shift_up_req_long);
    Encode_bool_T(p, p_pos, p_value->shift_down_req_long);
    Encode_bool_T(p, p_pos, p_value->clutch_pressed);
    Encode_bool_T(p, p_pos, p_value->clutch_pressed_long);
    Encode_bool_T(p, p_pos, p_value->inhibit_brake_relay);
    Encode_bool_T(p, p_pos, p_value->inhibit_wheel_speed_sens);
    Encode_bool_T(p, p_pos, p_value->change_to_asl_isa);
    Encode_bool_T(p, p_pos, p_value->inhib_no_memory_speed);
    Encode_bool_T(p, p_pos, p_value->cancel_pressed);
    Encode_bool_T(p, p_pos, p_value->inhibit_brake_pressed);
    Encode_bool_T(p, p_pos, p_value->system_off_by_driver);
    Encode_bool_T(p, p_pos, p_value->epb_operated_by_driver);
    Encode_bool_T(p, p_pos, p_value->seatbelt_not_fastened);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_sonar_cmtc);
    Encode_bool_T(p, p_pos, p_value->inhibit_steep_hill);
    Encode_bool_T(p, p_pos, p_value->inhibit_steep_hill_up);
    Encode_bool_T(p, p_pos, p_value->inhibit_steep_hill_down);
    Encode_bool_T(p, p_pos, p_value->engine_rpm_too_high);
    Encode_bool_T(p, p_pos, p_value->engine_rpm_too_low);
    Encode_bool_T(p, p_pos, p_value->out_of_driving_mode);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_aeb);
    Encode_bool_T(p, p_pos, p_value->hold_time_long);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_parking_sonar_brake);
    Encode_bool_T(p, p_pos, p_value->brakepad_hightemp_standby);
    Encode_bool_T(p, p_pos, p_value->brakepad_hightemp_fallback);
    Encode_bool_T(p, p_pos, p_value->inhibit_by_drive_not_ready);
    Encode_bool_T(p, p_pos, p_value->inhibit_brakepad_temp_calc);
    Encode_bool_T(p, p_pos, p_value->inhibit_after_switch_press);
}

void SA_Dec_struct_CASP_accf_inhibit_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_inhibit_flags_S* const p_value)
{
    p_value->inhibit_suspended = Decode_bool_T(p, p_pos);
    p_value->inhibit_waiting = Decode_bool_T(p, p_pos);
    p_value->inhibit_failure = Decode_bool_T(p, p_pos);
    p_value->inhibit_off = Decode_bool_T(p, p_pos);
    p_value->inhibit_fallback = Decode_bool_T(p, p_pos);
    p_value->inhibit_short_autorest = Decode_bool_T(p, p_pos);
    p_value->inhibit_ext_autorest = Decode_bool_T(p, p_pos);
    p_value->inhibit_is_lost = Decode_bool_T(p, p_pos);
    p_value->inhibit_is_lost_slope = Decode_bool_T(p, p_pos);
    p_value->allow_rts_w_brake_pedal = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_inhibit_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_inhibit_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->inhibit_suspended);
    Encode_bool_T(p, p_pos, p_value->inhibit_waiting);
    Encode_bool_T(p, p_pos, p_value->inhibit_failure);
    Encode_bool_T(p, p_pos, p_value->inhibit_off);
    Encode_bool_T(p, p_pos, p_value->inhibit_fallback);
    Encode_bool_T(p, p_pos, p_value->inhibit_short_autorest);
    Encode_bool_T(p, p_pos, p_value->inhibit_ext_autorest);
    Encode_bool_T(p, p_pos, p_value->inhibit_is_lost);
    Encode_bool_T(p, p_pos, p_value->inhibit_is_lost_slope);
    Encode_bool_T(p, p_pos, p_value->allow_rts_w_brake_pedal);
}

void SA_Dec_struct_CASP_accf_inhibit_processed_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_inhibit_processed_S* const p_value)
{
    (void) memcpy(&p_value->prioritized_transitions_vector[0], &p[*p_pos], 61);
    *p_pos += 61U;
    p_value->inhibit_num = Decode_u8(p, p_pos);
    p_value->sys_off_inhib = Decode_bool_T(p, p_pos);
    p_value->sb_noact_inhib = Decode_bool_T(p, p_pos);
    p_value->sb_park_inhib = Decode_bool_T(p, p_pos);
    p_value->fb_hold_inhib = Decode_bool_T(p, p_pos);
    p_value->fb_follow_inhib = Decode_bool_T(p, p_pos);
    p_value->immediate_brake_release = Decode_bool_T(p, p_pos);
    p_value->immediate_drive_release = Decode_bool_T(p, p_pos);
    p_value->system_off_by_system = Decode_bool_T(p, p_pos);
    p_value->standby_by_system = Decode_bool_T(p, p_pos);
    p_value->standby_by_driver = Decode_bool_T(p, p_pos);
    p_value->system_off_by_driver = Decode_bool_T(p, p_pos);
    p_value->temporary_failure = Decode_bool_T(p, p_pos);
    p_value->cancel_timer_set = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_inhibit_processed_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_inhibit_processed_S* const p_value)
{
    (void) memcpy(&p[*p_pos], &p_value->prioritized_transitions_vector[0], 61);
    *p_pos += 61U;
    Encode_u8(p, p_pos, p_value->inhibit_num);
    Encode_bool_T(p, p_pos, p_value->sys_off_inhib);
    Encode_bool_T(p, p_pos, p_value->sb_noact_inhib);
    Encode_bool_T(p, p_pos, p_value->sb_park_inhib);
    Encode_bool_T(p, p_pos, p_value->fb_hold_inhib);
    Encode_bool_T(p, p_pos, p_value->fb_follow_inhib);
    Encode_bool_T(p, p_pos, p_value->immediate_brake_release);
    Encode_bool_T(p, p_pos, p_value->immediate_drive_release);
    Encode_bool_T(p, p_pos, p_value->system_off_by_system);
    Encode_bool_T(p, p_pos, p_value->standby_by_system);
    Encode_bool_T(p, p_pos, p_value->standby_by_driver);
    Encode_bool_T(p, p_pos, p_value->system_off_by_driver);
    Encode_bool_T(p, p_pos, p_value->temporary_failure);
    Encode_bool_T(p, p_pos, p_value->cancel_timer_set);
}

void SA_Dec_struct_CASP_accf_inhibit_signals_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_inhibit_signals_S* const p_value)
{
    SA_Dec_struct_CASP_accf_lim_ctrl_speed_S(p, p_pos, &p_value->lim_ctrl_speed);
    SA_Dec_struct_CASP_accf_inhibit_events_S(p, p_pos, &p_value->inhibit_events);
    SA_Dec_struct_CASP_accf_inhibit_processed_S(p, p_pos, &p_value->inhibit_processed);
    SA_Dec_struct_CASP_accf_fail_state_S(p, p_pos, &p_value->fail_state);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_inhibit_signals_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_inhibit_signals_S* const p_value)
{
    SA_Enc_struct_CASP_accf_lim_ctrl_speed_S(p, p_pos, &p_value->lim_ctrl_speed);
    SA_Enc_struct_CASP_accf_inhibit_events_S(p, p_pos, &p_value->inhibit_events);
    SA_Enc_struct_CASP_accf_inhibit_processed_S(p, p_pos, &p_value->inhibit_processed);
    SA_Enc_struct_CASP_accf_fail_state_S(p, p_pos, &p_value->fail_state);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_accf_lim_ctrl_speed_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_lim_ctrl_speed_S* const p_value)
{
    p_value->max_ctrl_speed_mps = Decode_f32(p, p_pos);
    p_value->min_ctrl_speed_mps = Decode_f32(p, p_pos);
}

void SA_Enc_struct_CASP_accf_lim_ctrl_speed_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_lim_ctrl_speed_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->max_ctrl_speed_mps);
    Encode_f32(p, p_pos, p_value->min_ctrl_speed_mps);
}

void SA_Dec_struct_CASP_accf_mode_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_mode_flags_S* const p_value)
{
    p_value->cc_only = Decode_bool_T(p, p_pos);
    p_value->hold_state = Decode_bool_T(p, p_pos);
    p_value->system_active = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_mode_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_mode_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->cc_only);
    Encode_bool_T(p, p_pos, p_value->hold_state);
    Encode_bool_T(p, p_pos, p_value->system_active);
}

void SA_Dec_struct_CASP_accf_start_logic_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_start_logic_flags_S* const p_value)
{
    p_value->start_request = Decode_bool_T(p, p_pos);
    p_value->reset_autorestart_timer = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_start_logic_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_start_logic_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->start_request);
    Encode_bool_T(p, p_pos, p_value->reset_autorestart_timer);
}

void SA_Dec_struct_CASP_accf_state_composite_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_state_composite_S* const p_value)
{
    p_value->acc_state = SA_Dec_enum_CASP_acc_state_info_E(p, p_pos);
    p_value->cc_only = Decode_bool_T(p, p_pos);
    p_value->acc_active = Decode_bool_T(p, p_pos);
    p_value->acc_control_active = Decode_bool_T(p, p_pos);
    p_value->acc_control_hold = Decode_bool_T(p, p_pos);
    p_value->acc_cruise = Decode_bool_T(p, p_pos);
    p_value->acc_fallback = Decode_bool_T(p, p_pos);
    p_value->acc_follow = Decode_bool_T(p, p_pos);
    p_value->acc_on = Decode_bool_T(p, p_pos);
    p_value->acc_standby = Decode_bool_T(p, p_pos);
    p_value->acc_override = Decode_bool_T(p, p_pos);
    p_value->target_started = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_state_composite_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_state_composite_S* const p_value)
{
    SA_Enc_enum_CASP_acc_state_info_E(p, p_pos, p_value->acc_state);
    Encode_bool_T(p, p_pos, p_value->cc_only);
    Encode_bool_T(p, p_pos, p_value->acc_active);
    Encode_bool_T(p, p_pos, p_value->acc_control_active);
    Encode_bool_T(p, p_pos, p_value->acc_control_hold);
    Encode_bool_T(p, p_pos, p_value->acc_cruise);
    Encode_bool_T(p, p_pos, p_value->acc_fallback);
    Encode_bool_T(p, p_pos, p_value->acc_follow);
    Encode_bool_T(p, p_pos, p_value->acc_on);
    Encode_bool_T(p, p_pos, p_value->acc_standby);
    Encode_bool_T(p, p_pos, p_value->acc_override);
    Encode_bool_T(p, p_pos, p_value->target_started);
}

void SA_Dec_struct_CASP_accf_transition_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_accf_transition_flags_S* const p_value)
{
    p_value->standby_to_ctrl = Decode_bool_T(p, p_pos);
    p_value->standby_to_hold = Decode_bool_T(p, p_pos);
    p_value->standby_to_ready_to_start = Decode_bool_T(p, p_pos);
    p_value->fallback_to_standby = Decode_bool_T(p, p_pos);
    p_value->ctrl_to_fallback = Decode_bool_T(p, p_pos);
    p_value->ctrl_to_waiting = Decode_bool_T(p, p_pos);
    p_value->ctrl_to_suspended = Decode_bool_T(p, p_pos);
    p_value->cruise_to_hold = Decode_bool_T(p, p_pos);
    p_value->follow_to_ready_to_start = Decode_bool_T(p, p_pos);
    p_value->follow_to_hold = Decode_bool_T(p, p_pos);
    p_value->suspended_to_waiting = Decode_bool_T(p, p_pos);
    p_value->off_to_suspended = Decode_bool_T(p, p_pos);
    p_value->waiting_to_suspended = Decode_bool_T(p, p_pos);
    p_value->hold_to_follow = Decode_bool_T(p, p_pos);
    p_value->ready_to_start_to_cruise = Decode_bool_T(p, p_pos);
    p_value->ready_to_start_to_follow = Decode_bool_T(p, p_pos);
    p_value->to_sys_failure = Decode_bool_T(p, p_pos);
    p_value->to_off = Decode_bool_T(p, p_pos);
    p_value->override_active = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_accf_transition_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_accf_transition_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->standby_to_ctrl);
    Encode_bool_T(p, p_pos, p_value->standby_to_hold);
    Encode_bool_T(p, p_pos, p_value->standby_to_ready_to_start);
    Encode_bool_T(p, p_pos, p_value->fallback_to_standby);
    Encode_bool_T(p, p_pos, p_value->ctrl_to_fallback);
    Encode_bool_T(p, p_pos, p_value->ctrl_to_waiting);
    Encode_bool_T(p, p_pos, p_value->ctrl_to_suspended);
    Encode_bool_T(p, p_pos, p_value->cruise_to_hold);
    Encode_bool_T(p, p_pos, p_value->follow_to_ready_to_start);
    Encode_bool_T(p, p_pos, p_value->follow_to_hold);
    Encode_bool_T(p, p_pos, p_value->suspended_to_waiting);
    Encode_bool_T(p, p_pos, p_value->off_to_suspended);
    Encode_bool_T(p, p_pos, p_value->waiting_to_suspended);
    Encode_bool_T(p, p_pos, p_value->hold_to_follow);
    Encode_bool_T(p, p_pos, p_value->ready_to_start_to_cruise);
    Encode_bool_T(p, p_pos, p_value->ready_to_start_to_follow);
    Encode_bool_T(p, p_pos, p_value->to_sys_failure);
    Encode_bool_T(p, p_pos, p_value->to_off);
    Encode_bool_T(p, p_pos, p_value->override_active);
}

enum CASP_alca_func_state_E SA_Dec_enum_CASP_alca_func_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_alca_func_state_E value;
    
    value = (enum CASP_alca_func_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_alca_func_state_E(u8* const p, u32* const p_pos, const enum CASP_alca_func_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_arbitration_state_E SA_Dec_enum_CASP_arbitration_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_arbitration_state_E value;
    
    value = (enum CASP_arbitration_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_arbitration_state_E(u8* const p, u32* const p_pos, const enum CASP_arbitration_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_emer_func_plan_input_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_emer_func_plan_input_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->lane_safety_margin_cm = Decode_si16(p, p_pos);
    p_value->max_allow_lat_disp_no_lanes_cm = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->planning_direction = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->operation_mode = SA_Dec_enum_CASP_emer_steer_mode_E(p, p_pos);
    p_value->is_headon_target = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_emer_func_plan_input_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_emer_func_plan_input_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->lane_safety_margin_cm);
    Encode_u16(p, p_pos, p_value->max_allow_lat_disp_no_lanes_cm);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->planning_direction);
    SA_Enc_enum_CASP_emer_steer_mode_E(p, p_pos, p_value->operation_mode);
    Encode_bool_T(p, p_pos, p_value->is_headon_target);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_emer_func_status_hmi_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_emer_func_status_hmi_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->ess_state_info = SA_Dec_enum_CASP_ess_state_info_E(p, p_pos);
    p_value->evasion_direction = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->ess_cancel_reason = SA_Dec_enum_CASP_lat_func_cancel_reason_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_maneuver_completed = Decode_bool_T(p, p_pos);
    p_value->adj_lane_pot_coll_detected = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_emer_func_status_hmi_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_emer_func_status_hmi_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_ess_state_info_E(p, p_pos, p_value->ess_state_info);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->evasion_direction);
    SA_Enc_enum_CASP_lat_func_cancel_reason_E(p, p_pos, p_value->ess_cancel_reason);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_maneuver_completed);
    Encode_bool_T(p, p_pos, p_value->adj_lane_pot_coll_detected);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_emer_steer_mode_E SA_Dec_enum_CASP_emer_steer_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_emer_steer_mode_E value;
    
    value = (enum CASP_emer_steer_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_emer_steer_mode_E(u8* const p, u32* const p_pos, const enum CASP_emer_steer_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_ess_state_info_E SA_Dec_enum_CASP_ess_state_info_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ess_state_info_E value;
    
    value = (enum CASP_ess_state_info_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ess_state_info_E(u8* const p, u32* const p_pos, const enum CASP_ess_state_info_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_change_avlblty_E SA_Dec_enum_CASP_lane_change_avlblty_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_change_avlblty_E value;
    
    value = (enum CASP_lane_change_avlblty_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_change_avlblty_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_avlblty_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lat_control_mode_E SA_Dec_enum_CASP_lat_control_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lat_control_mode_E value;
    
    value = (enum CASP_lat_control_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lat_control_mode_E(u8* const p, u32* const p_pos, const enum CASP_lat_control_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lat_decel_req_source_E SA_Dec_enum_CASP_lat_decel_req_source_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lat_decel_req_source_E value;
    
    value = (enum CASP_lat_decel_req_source_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lat_decel_req_source_E(u8* const p, u32* const p_pos, const enum CASP_lat_decel_req_source_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lat_decel_request_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_decel_request_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->desired_decel_cmps2 = Decode_u16(p, p_pos);
    p_value->final_desired_speed_100th_kph = Decode_u16(p, p_pos);
    p_value->control_request = SA_Dec_enum_CASP_lat_decel_req_source_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_decel_request_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_decel_request_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->desired_decel_cmps2);
    Encode_u16(p, p_pos, p_value->final_desired_speed_100th_kph);
    SA_Enc_enum_CASP_lat_decel_req_source_E(p, p_pos, p_value->control_request);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_func_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_S* const p_value)
{
    SA_Dec_struct_CASP_lat_func_common_S(p, p_pos, &p_value->common);
    SA_Dec_struct_CASP_lat_func_lcs_S(p, p_pos, &p_value->lcs);
    SA_Dec_struct_CASP_lat_func_lka_S(p, p_pos, &p_value->lka);
    SA_Dec_struct_CASP_lat_func_ldw_S(p, p_pos, &p_value->ldw);
    SA_Dec_struct_CASP_lat_func_alca_S(p, p_pos, &p_value->alca);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_S* const p_value)
{
    SA_Enc_struct_CASP_lat_func_common_S(p, p_pos, &p_value->common);
    SA_Enc_struct_CASP_lat_func_lcs_S(p, p_pos, &p_value->lcs);
    SA_Enc_struct_CASP_lat_func_lka_S(p, p_pos, &p_value->lka);
    SA_Enc_struct_CASP_lat_func_ldw_S(p, p_pos, &p_value->ldw);
    SA_Enc_struct_CASP_lat_func_alca_S(p, p_pos, &p_value->alca);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_lat_func_alca_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_alca_S* const p_value)
{
    p_value->func_state = SA_Dec_enum_CASP_alca_func_state_E(p, p_pos);
    p_value->adj_lane_usability = SA_Dec_enum_CASP_lane_change_avlblty_E(p, p_pos);
    p_value->lane_avail_for_lane_change = SA_Dec_enum_CASP_lane_change_avlblty_E(p, p_pos);
    p_value->cancel_reason = SA_Dec_enum_CASP_lat_func_cancel_reason_E(p, p_pos);
    p_value->lc_traj_plan_mode = SA_Dec_enum_CASP_lat_lc_traj_plan_mode_E(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_alca_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_alca_S* const p_value)
{
    SA_Enc_enum_CASP_alca_func_state_E(p, p_pos, p_value->func_state);
    SA_Enc_enum_CASP_lane_change_avlblty_E(p, p_pos, p_value->adj_lane_usability);
    SA_Enc_enum_CASP_lane_change_avlblty_E(p, p_pos, p_value->lane_avail_for_lane_change);
    SA_Enc_enum_CASP_lat_func_cancel_reason_E(p, p_pos, p_value->cancel_reason);
    SA_Enc_enum_CASP_lat_lc_traj_plan_mode_E(p, p_pos, p_value->lc_traj_plan_mode);
}

enum CASP_lat_func_cancel_reason_E SA_Dec_enum_CASP_lat_func_cancel_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lat_func_cancel_reason_E value;
    
    value = (enum CASP_lat_func_cancel_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lat_func_cancel_reason_E(u8* const p, u32* const p_pos, const enum CASP_lat_func_cancel_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lat_func_common_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_common_S* const p_value)
{
    p_value->ego_lane_departure_status = SA_Dec_enum_CASP_ego_lane_departure_stat_E(p, p_pos);
    p_value->control_mode_comfort = SA_Dec_enum_CASP_lat_control_mode_E(p, p_pos);
    p_value->arbitration_mode = SA_Dec_enum_CASP_arbitration_state_E(p, p_pos);
    p_value->latfunc_requested_mode = SA_Dec_enum_CASP_lkas_mode_E(p, p_pos);
    p_value->nop_state = SA_Dec_enum_CASP_nop_state_E(p, p_pos);
    p_value->control_instruction_factor = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_common_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_common_S* const p_value)
{
    SA_Enc_enum_CASP_ego_lane_departure_stat_E(p, p_pos, p_value->ego_lane_departure_status);
    SA_Enc_enum_CASP_lat_control_mode_E(p, p_pos, p_value->control_mode_comfort);
    SA_Enc_enum_CASP_arbitration_state_E(p, p_pos, p_value->arbitration_mode);
    SA_Enc_enum_CASP_lkas_mode_E(p, p_pos, p_value->latfunc_requested_mode);
    SA_Enc_enum_CASP_nop_state_E(p, p_pos, p_value->nop_state);
    Encode_u8(p, p_pos, p_value->control_instruction_factor);
}

void SA_Dec_struct_CASP_lat_func_lcs_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_lcs_S* const p_value)
{
    SA_Dec_struct_CASP_lcs_state_info_S(p, p_pos, &p_value->info);
    p_value->state = SA_Dec_enum_CASP_lcs_state_E(p, p_pos);
    p_value->hands_off_level = SA_Dec_enum_CASP_lcs_hands_off_level_E(p, p_pos);
    p_value->cancel_reason = SA_Dec_enum_CASP_lat_func_cancel_reason_E(p, p_pos);
    p_value->mrm_trigger = SA_Dec_enum_CASP_mrm_trigger_E(p, p_pos);
    p_value->eps_forced_transition = Decode_bool_T(p, p_pos);
    p_value->driver_overruled = Decode_bool_T(p, p_pos);
    p_value->lat_func_hmi_activate = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_lcs_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_lcs_S* const p_value)
{
    SA_Enc_struct_CASP_lcs_state_info_S(p, p_pos, &p_value->info);
    SA_Enc_enum_CASP_lcs_state_E(p, p_pos, p_value->state);
    SA_Enc_enum_CASP_lcs_hands_off_level_E(p, p_pos, p_value->hands_off_level);
    SA_Enc_enum_CASP_lat_func_cancel_reason_E(p, p_pos, p_value->cancel_reason);
    SA_Enc_enum_CASP_mrm_trigger_E(p, p_pos, p_value->mrm_trigger);
    Encode_bool_T(p, p_pos, p_value->eps_forced_transition);
    Encode_bool_T(p, p_pos, p_value->driver_overruled);
    Encode_bool_T(p, p_pos, p_value->lat_func_hmi_activate);
}

void SA_Dec_struct_CASP_lat_func_ldw_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_ldw_S* const p_value)
{
    p_value->state = SA_Dec_enum_CASP_ldw_state_E(p, p_pos);
    p_value->custom_mode = SA_Dec_enum_CASP_ldw_mode_E(p, p_pos);
    p_value->cancel_reason = SA_Dec_enum_CASP_lat_func_cancel_reason_E(p, p_pos);
    p_value->steer_wheel_vibration_req = Decode_bool_T(p, p_pos);
    p_value->ldw_start_flag = Decode_bool_T(p, p_pos);
    p_value->ldw_start_re_flag = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_ldw_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_ldw_S* const p_value)
{
    SA_Enc_enum_CASP_ldw_state_E(p, p_pos, p_value->state);
    SA_Enc_enum_CASP_ldw_mode_E(p, p_pos, p_value->custom_mode);
    SA_Enc_enum_CASP_lat_func_cancel_reason_E(p, p_pos, p_value->cancel_reason);
    Encode_bool_T(p, p_pos, p_value->steer_wheel_vibration_req);
    Encode_bool_T(p, p_pos, p_value->ldw_start_flag);
    Encode_bool_T(p, p_pos, p_value->ldw_start_re_flag);
}

void SA_Dec_struct_CASP_lat_func_lka_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_func_lka_S* const p_value)
{
    SA_Dec_struct_CASP_lka_state_info_S(p, p_pos, &p_value->info);
    p_value->state = SA_Dec_enum_CASP_lka_state_E(p, p_pos);
    p_value->cancel_reason = SA_Dec_enum_CASP_lat_func_cancel_reason_E(p, p_pos);
    p_value->custom_mode = SA_Dec_enum_CASP_lka_mode_E(p, p_pos);
    p_value->termination_mode = SA_Dec_enum_CASP_lka_termination_mode_E(p, p_pos);
    p_value->number_of_activations = Decode_u8(p, p_pos);
    p_value->reference_offset_cm = Decode_u8(p, p_pos);
    p_value->phase2_offset_shift_cm = Decode_u8(p, p_pos);
    p_value->enable_shift_phase2 = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lat_func_lka_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_func_lka_S* const p_value)
{
    SA_Enc_struct_CASP_lka_state_info_S(p, p_pos, &p_value->info);
    SA_Enc_enum_CASP_lka_state_E(p, p_pos, p_value->state);
    SA_Enc_enum_CASP_lat_func_cancel_reason_E(p, p_pos, p_value->cancel_reason);
    SA_Enc_enum_CASP_lka_mode_E(p, p_pos, p_value->custom_mode);
    SA_Enc_enum_CASP_lka_termination_mode_E(p, p_pos, p_value->termination_mode);
    Encode_u8(p, p_pos, p_value->number_of_activations);
    Encode_u8(p, p_pos, p_value->reference_offset_cm);
    Encode_u8(p, p_pos, p_value->phase2_offset_shift_cm);
    Encode_bool_T(p, p_pos, p_value->enable_shift_phase2);
}

enum CASP_lat_lc_traj_plan_mode_E SA_Dec_enum_CASP_lat_lc_traj_plan_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lat_lc_traj_plan_mode_E value;
    
    value = (enum CASP_lat_lc_traj_plan_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lat_lc_traj_plan_mode_E(u8* const p, u32* const p_pos, const enum CASP_lat_lc_traj_plan_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lat_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lat_status_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->cap_angle_10th_mrad = Decode_si16(p, p_pos);
    p_value->curve_radius_lah_m = Decode_si16(p, p_pos);
    p_value->curve_radius_m = Decode_si16(p, p_pos);
    p_value->dist_to_reference_cm = Decode_si16(p, p_pos);
    p_value->look_ahead_cap_angle_10th_mrad = Decode_si16(p, p_pos);
    p_value->look_ahead_y_dist_cm = Decode_si16(p, p_pos);
    p_value->y_dist_to_lane_center_cm = Decode_si16(p, p_pos);
    p_value->lane_width_cm = Decode_u16(p, p_pos);
    p_value->control_instruction_factor = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->curve_detected = Decode_bool_T(p, p_pos);
    p_value->eps_forced_transition = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->control_mode = SA_Dec_enum_CASP_lat_control_mode_E(p, p_pos);
    p_value->ego_lane_departure_status = SA_Dec_enum_CASP_ego_lane_departure_stat_E(p, p_pos);
}

void SA_Enc_struct_CASP_lat_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lat_status_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->cap_angle_10th_mrad);
    Encode_si16(p, p_pos, p_value->curve_radius_lah_m);
    Encode_si16(p, p_pos, p_value->curve_radius_m);
    Encode_si16(p, p_pos, p_value->dist_to_reference_cm);
    Encode_si16(p, p_pos, p_value->look_ahead_cap_angle_10th_mrad);
    Encode_si16(p, p_pos, p_value->look_ahead_y_dist_cm);
    Encode_si16(p, p_pos, p_value->y_dist_to_lane_center_cm);
    Encode_u16(p, p_pos, p_value->lane_width_cm);
    Encode_u8(p, p_pos, p_value->control_instruction_factor);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->curve_detected);
    Encode_bool_T(p, p_pos, p_value->eps_forced_transition);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_lat_control_mode_E(p, p_pos, p_value->control_mode);
    SA_Enc_enum_CASP_ego_lane_departure_stat_E(p, p_pos, p_value->ego_lane_departure_status);
}

enum CASP_lcs_state_E SA_Dec_enum_CASP_lcs_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lcs_state_E value;
    
    value = (enum CASP_lcs_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lcs_state_E(u8* const p, u32* const p_pos, const enum CASP_lcs_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lcs_state_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lcs_state_info_S* const p_value)
{
    SA_Dec_struct_CASP_lcs_transition_flags_S(p, p_pos, &p_value->transition_flags);
    p_value->inhibit_operation_by_lat_arb = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lcs_state_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lcs_state_info_S* const p_value)
{
    SA_Enc_struct_CASP_lcs_transition_flags_S(p, p_pos, &p_value->transition_flags);
    Encode_bool_T(p, p_pos, p_value->inhibit_operation_by_lat_arb);
}

void SA_Dec_struct_CASP_lcs_transition_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lcs_transition_flags_S* const p_value)
{
    p_value->to_suspend = Decode_bool_T(p, p_pos);
    p_value->to_run = Decode_bool_T(p, p_pos);
    p_value->to_operation = Decode_bool_T(p, p_pos);
    p_value->operation_finish_cond = Decode_bool_T(p, p_pos);
    p_value->return_to_operation_cond = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lcs_transition_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lcs_transition_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->to_suspend);
    Encode_bool_T(p, p_pos, p_value->to_run);
    Encode_bool_T(p, p_pos, p_value->to_operation);
    Encode_bool_T(p, p_pos, p_value->operation_finish_cond);
    Encode_bool_T(p, p_pos, p_value->return_to_operation_cond);
}

enum CASP_ldw_state_E SA_Dec_enum_CASP_ldw_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_ldw_state_E value;
    
    value = (enum CASP_ldw_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_ldw_state_E(u8* const p, u32* const p_pos, const enum CASP_ldw_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lka_control_timing_E SA_Dec_enum_CASP_lka_control_timing_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_control_timing_E value;
    
    value = (enum CASP_lka_control_timing_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_control_timing_E(u8* const p, u32* const p_pos, const enum CASP_lka_control_timing_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lka_drv_op_flags_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lka_drv_op_flags_S* const p_value)
{
    p_value->cond_passed_winker_on = Decode_bool_T(p, p_pos);
    p_value->cond_passed_winker_off = Decode_bool_T(p, p_pos);
    p_value->cond_passed_brake_pedal = Decode_bool_T(p, p_pos);
    p_value->cond_passed_accel_pedal_1 = Decode_bool_T(p, p_pos);
    p_value->cond_passed_handsoff = Decode_bool_T(p, p_pos);
    p_value->cond_passed_str_vel_trq_1 = Decode_bool_T(p, p_pos);
    p_value->cond_passed_trq_vel_trq_1 = Decode_bool_T(p, p_pos);
    p_value->cond_passed_trq_vel_trq_2 = Decode_bool_T(p, p_pos);
    p_value->cond_passed_trq_vel_trq_3 = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lka_drv_op_flags_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lka_drv_op_flags_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->cond_passed_winker_on);
    Encode_bool_T(p, p_pos, p_value->cond_passed_winker_off);
    Encode_bool_T(p, p_pos, p_value->cond_passed_brake_pedal);
    Encode_bool_T(p, p_pos, p_value->cond_passed_accel_pedal_1);
    Encode_bool_T(p, p_pos, p_value->cond_passed_handsoff);
    Encode_bool_T(p, p_pos, p_value->cond_passed_str_vel_trq_1);
    Encode_bool_T(p, p_pos, p_value->cond_passed_trq_vel_trq_1);
    Encode_bool_T(p, p_pos, p_value->cond_passed_trq_vel_trq_2);
    Encode_bool_T(p, p_pos, p_value->cond_passed_trq_vel_trq_3);
}

enum CASP_lka_logic_mode_E SA_Dec_enum_CASP_lka_logic_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_logic_mode_E value;
    
    value = (enum CASP_lka_logic_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_logic_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_logic_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lka_mode_of_operation_E SA_Dec_enum_CASP_lka_mode_of_operation_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_mode_of_operation_E value;
    
    value = (enum CASP_lka_mode_of_operation_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_mode_of_operation_E(u8* const p, u32* const p_pos, const enum CASP_lka_mode_of_operation_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lka_state_E SA_Dec_enum_CASP_lka_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_state_E value;
    
    value = (enum CASP_lka_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_state_E(u8* const p, u32* const p_pos, const enum CASP_lka_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_lka_state_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_lka_state_info_S* const p_value)
{
    SA_Dec_struct_CASP_lka_drv_op_flags_S(p, p_pos, &p_value->driver_operation_flags);
    p_value->mode_of_operation = SA_Dec_enum_CASP_lka_mode_of_operation_E(p, p_pos);
    p_value->departure_status = SA_Dec_enum_CASP_ego_lane_departure_stat_E(p, p_pos);
    p_value->assist_time_10th_s = Decode_u8(p, p_pos);
    p_value->cyclist_flag = Decode_bool_T(p, p_pos);
    p_value->eshil_warning_request_flag = Decode_bool_T(p, p_pos);
    p_value->pedestrian_flag = Decode_bool_T(p, p_pos);
    p_value->run_flag = Decode_bool_T(p, p_pos);
    p_value->str_assist_operation_flag = Decode_bool_T(p, p_pos);
    p_value->str_assist_flag = Decode_bool_T(p, p_pos);
    p_value->str_info_req_flag = Decode_bool_T(p, p_pos);
    p_value->haptic_info_flag = Decode_bool_T(p, p_pos);
    p_value->pre_control_flag = Decode_bool_T(p, p_pos);
    p_value->oncoming_flag = Decode_bool_T(p, p_pos);
    p_value->lka_ready_flag = Decode_bool_T(p, p_pos);
    p_value->lane_marker_lost_flag = Decode_bool_T(p, p_pos);
    p_value->plan_to_centre = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_lka_state_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_lka_state_info_S* const p_value)
{
    SA_Enc_struct_CASP_lka_drv_op_flags_S(p, p_pos, &p_value->driver_operation_flags);
    SA_Enc_enum_CASP_lka_mode_of_operation_E(p, p_pos, p_value->mode_of_operation);
    SA_Enc_enum_CASP_ego_lane_departure_stat_E(p, p_pos, p_value->departure_status);
    Encode_u8(p, p_pos, p_value->assist_time_10th_s);
    Encode_bool_T(p, p_pos, p_value->cyclist_flag);
    Encode_bool_T(p, p_pos, p_value->eshil_warning_request_flag);
    Encode_bool_T(p, p_pos, p_value->pedestrian_flag);
    Encode_bool_T(p, p_pos, p_value->run_flag);
    Encode_bool_T(p, p_pos, p_value->str_assist_operation_flag);
    Encode_bool_T(p, p_pos, p_value->str_assist_flag);
    Encode_bool_T(p, p_pos, p_value->str_info_req_flag);
    Encode_bool_T(p, p_pos, p_value->haptic_info_flag);
    Encode_bool_T(p, p_pos, p_value->pre_control_flag);
    Encode_bool_T(p, p_pos, p_value->oncoming_flag);
    Encode_bool_T(p, p_pos, p_value->lka_ready_flag);
    Encode_bool_T(p, p_pos, p_value->lane_marker_lost_flag);
    Encode_bool_T(p, p_pos, p_value->plan_to_centre);
}

enum CASP_lka_termination_mode_E SA_Dec_enum_CASP_lka_termination_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lka_termination_mode_E value;
    
    value = (enum CASP_lka_termination_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lka_termination_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_termination_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lkas_mode_E SA_Dec_enum_CASP_lkas_mode_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lkas_mode_E value;
    
    value = (enum CASP_lkas_mode_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lkas_mode_E(u8* const p, u32* const p_pos, const enum CASP_lkas_mode_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lkas_state_E SA_Dec_enum_CASP_lkas_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lkas_state_E value;
    
    value = (enum CASP_lkas_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lkas_state_E(u8* const p, u32* const p_pos, const enum CASP_lkas_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_nop_state_E SA_Dec_enum_CASP_nop_state_E(const u8* const p, u32* const p_pos)
{
    enum CASP_nop_state_E value;
    
    value = (enum CASP_nop_state_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_nop_state_E(u8* const p, u32* const p_pos, const enum CASP_nop_state_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}


/* Encode function for CASP_accf_inhibit_signals_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_inhibit_signals_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_inhibit_signals_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_INHIBIT_SIGNALS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_INHIBIT_SIGNALS_S.version );
        if(SERL_ADS_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_accf_inhibit_signals_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACCF_INHIBIT_SIGNALS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_accf_inhibit_signals_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_inhibit_signals_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_inhibit_signals_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACCF_INHIBIT_SIGNALS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_accf_inhibit_signals_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lat_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_status_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_STATUS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_STATUS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_STATUS_S.version );
        if(SERL_ADS_CASP_LAT_STATUS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_status_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_STATUS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_STATUS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_status_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_STATUS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_status_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_acc_state_hmi_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_state_hmi_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_state_hmi_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACC_STATE_HMI_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACC_STATE_HMI_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACC_STATE_HMI_S.version );
        if(SERL_ADS_CASP_ACC_STATE_HMI_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_acc_state_hmi_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACC_STATE_HMI_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACC_STATE_HMI_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_acc_state_hmi_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_state_hmi_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_state_hmi_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACC_STATE_HMI_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_acc_state_hmi_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_acc_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACC_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACC_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACC_INFO_S.version );
        if(SERL_ADS_CASP_ACC_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_acc_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACC_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACC_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_acc_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACC_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_acc_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_emer_func_plan_input_S */
u32 SERL_ADS_EncodeStruct_CASP_emer_func_plan_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emer_func_plan_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EMER_FUNC_PLAN_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EMER_FUNC_PLAN_INPUT_S.version );
        if(SERL_ADS_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_emer_func_plan_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EMER_FUNC_PLAN_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_emer_func_plan_input_S */
u32 SERL_ADS_DecodeStruct_CASP_emer_func_plan_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emer_func_plan_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EMER_FUNC_PLAN_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_emer_func_plan_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_emer_func_status_hmi_S */
u32 SERL_ADS_EncodeStruct_CASP_emer_func_status_hmi_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emer_func_status_hmi_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EMER_FUNC_STATUS_HMI_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EMER_FUNC_STATUS_HMI_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EMER_FUNC_STATUS_HMI_S.version );
        if(SERL_ADS_CASP_EMER_FUNC_STATUS_HMI_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_emer_func_status_hmi_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EMER_FUNC_STATUS_HMI_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EMER_FUNC_STATUS_HMI_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_emer_func_status_hmi_S */
u32 SERL_ADS_DecodeStruct_CASP_emer_func_status_hmi_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emer_func_status_hmi_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EMER_FUNC_STATUS_HMI_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_emer_func_status_hmi_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lat_func_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_func_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_func_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_FUNC_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUNC_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_FUNC_S.version );
        if(SERL_ADS_CASP_LAT_FUNC_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_func_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_FUNC_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_FUNC_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_func_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_func_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_func_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_FUNC_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_func_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_accf_generic_input_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_generic_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_generic_input_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACCF_GENERIC_INPUT_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_GENERIC_INPUT_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_GENERIC_INPUT_S.version );
        if(SERL_ADS_CASP_ACCF_GENERIC_INPUT_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_accf_generic_input_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACCF_GENERIC_INPUT_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACCF_GENERIC_INPUT_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_accf_generic_input_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_generic_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_generic_input_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACCF_GENERIC_INPUT_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_accf_generic_input_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_accf_generic_outputs_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_generic_outputs_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_generic_outputs_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_GENERIC_OUTPUTS_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACCF_GENERIC_OUTPUTS_S.version );
        if(SERL_ADS_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_accf_generic_outputs_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACCF_GENERIC_OUTPUTS_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_accf_generic_outputs_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_generic_outputs_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_generic_outputs_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACCF_GENERIC_OUTPUTS_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_accf_generic_outputs_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_lat_decel_request_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_decel_request_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_decel_request_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_LAT_DECEL_REQUEST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_LAT_DECEL_REQUEST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_LAT_DECEL_REQUEST_S.version );
        if(SERL_ADS_CASP_LAT_DECEL_REQUEST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_lat_decel_request_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_LAT_DECEL_REQUEST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_LAT_DECEL_REQUEST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_lat_decel_request_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_decel_request_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_decel_request_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_LAT_DECEL_REQUEST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_lat_decel_request_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

