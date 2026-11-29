#ifndef I_SERL_ADS_CASP_FUN_H_
#define I_SERL_ADS_CASP_FUN_H_

#include "casp_fun.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_CASP_acc_info_S(const u8* const p, u32* const p_pos, struct CASP_acc_info_S* const p_value);

void SA_Enc_struct_CASP_acc_info_S(u8* const p, u32* const p_pos, const struct CASP_acc_info_S* const p_value);

enum CASP_acc_leading_car_display_E SA_Dec_enum_CASP_acc_leading_car_display_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_acc_leading_car_display_E(u8* const p, u32* const p_pos, const enum CASP_acc_leading_car_display_E value);

void SA_Dec_struct_CASP_acc_state_hmi_S(const u8* const p, u32* const p_pos, struct CASP_acc_state_hmi_S* const p_value);

void SA_Enc_struct_CASP_acc_state_hmi_S(u8* const p, u32* const p_pos, const struct CASP_acc_state_hmi_S* const p_value);

enum CASP_acc_state_info_E SA_Dec_enum_CASP_acc_state_info_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_acc_state_info_E(u8* const p, u32* const p_pos, const enum CASP_acc_state_info_E value);

enum CASP_acc_warning_indication_E SA_Dec_enum_CASP_acc_warning_indication_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_acc_warning_indication_E(u8* const p, u32* const p_pos, const enum CASP_acc_warning_indication_E value);

void SA_Dec_struct_CASP_accf_fail_state_S(const u8* const p, u32* const p_pos, struct CASP_accf_fail_state_S* const p_value);

void SA_Enc_struct_CASP_accf_fail_state_S(u8* const p, u32* const p_pos, const struct CASP_accf_fail_state_S* const p_value);

void SA_Dec_struct_CASP_accf_generic_input_S(const u8* const p, u32* const p_pos, struct CASP_accf_generic_input_S* const p_value);

void SA_Enc_struct_CASP_accf_generic_input_S(u8* const p, u32* const p_pos, const struct CASP_accf_generic_input_S* const p_value);

void SA_Dec_struct_CASP_accf_generic_outputs_S(const u8* const p, u32* const p_pos, struct CASP_accf_generic_outputs_S* const p_value);

void SA_Enc_struct_CASP_accf_generic_outputs_S(u8* const p, u32* const p_pos, const struct CASP_accf_generic_outputs_S* const p_value);

void SA_Dec_struct_CASP_accf_inhibit_events_S(const u8* const p, u32* const p_pos, struct CASP_accf_inhibit_events_S* const p_value);

void SA_Enc_struct_CASP_accf_inhibit_events_S(u8* const p, u32* const p_pos, const struct CASP_accf_inhibit_events_S* const p_value);

void SA_Dec_struct_CASP_accf_inhibit_flags_S(const u8* const p, u32* const p_pos, struct CASP_accf_inhibit_flags_S* const p_value);

void SA_Enc_struct_CASP_accf_inhibit_flags_S(u8* const p, u32* const p_pos, const struct CASP_accf_inhibit_flags_S* const p_value);

void SA_Dec_struct_CASP_accf_inhibit_processed_S(const u8* const p, u32* const p_pos, struct CASP_accf_inhibit_processed_S* const p_value);

void SA_Enc_struct_CASP_accf_inhibit_processed_S(u8* const p, u32* const p_pos, const struct CASP_accf_inhibit_processed_S* const p_value);

void SA_Dec_struct_CASP_accf_inhibit_signals_S(const u8* const p, u32* const p_pos, struct CASP_accf_inhibit_signals_S* const p_value);

void SA_Enc_struct_CASP_accf_inhibit_signals_S(u8* const p, u32* const p_pos, const struct CASP_accf_inhibit_signals_S* const p_value);

void SA_Dec_struct_CASP_accf_lim_ctrl_speed_S(const u8* const p, u32* const p_pos, struct CASP_accf_lim_ctrl_speed_S* const p_value);

void SA_Enc_struct_CASP_accf_lim_ctrl_speed_S(u8* const p, u32* const p_pos, const struct CASP_accf_lim_ctrl_speed_S* const p_value);

void SA_Dec_struct_CASP_accf_mode_flags_S(const u8* const p, u32* const p_pos, struct CASP_accf_mode_flags_S* const p_value);

void SA_Enc_struct_CASP_accf_mode_flags_S(u8* const p, u32* const p_pos, const struct CASP_accf_mode_flags_S* const p_value);

void SA_Dec_struct_CASP_accf_start_logic_flags_S(const u8* const p, u32* const p_pos, struct CASP_accf_start_logic_flags_S* const p_value);

void SA_Enc_struct_CASP_accf_start_logic_flags_S(u8* const p, u32* const p_pos, const struct CASP_accf_start_logic_flags_S* const p_value);

void SA_Dec_struct_CASP_accf_state_composite_S(const u8* const p, u32* const p_pos, struct CASP_accf_state_composite_S* const p_value);

void SA_Enc_struct_CASP_accf_state_composite_S(u8* const p, u32* const p_pos, const struct CASP_accf_state_composite_S* const p_value);

void SA_Dec_struct_CASP_accf_transition_flags_S(const u8* const p, u32* const p_pos, struct CASP_accf_transition_flags_S* const p_value);

void SA_Enc_struct_CASP_accf_transition_flags_S(u8* const p, u32* const p_pos, const struct CASP_accf_transition_flags_S* const p_value);

enum CASP_alca_func_state_E SA_Dec_enum_CASP_alca_func_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_alca_func_state_E(u8* const p, u32* const p_pos, const enum CASP_alca_func_state_E value);

enum CASP_arbitration_state_E SA_Dec_enum_CASP_arbitration_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_arbitration_state_E(u8* const p, u32* const p_pos, const enum CASP_arbitration_state_E value);

void SA_Dec_struct_CASP_emer_func_plan_input_S(const u8* const p, u32* const p_pos, struct CASP_emer_func_plan_input_S* const p_value);

void SA_Enc_struct_CASP_emer_func_plan_input_S(u8* const p, u32* const p_pos, const struct CASP_emer_func_plan_input_S* const p_value);

void SA_Dec_struct_CASP_emer_func_status_hmi_S(const u8* const p, u32* const p_pos, struct CASP_emer_func_status_hmi_S* const p_value);

void SA_Enc_struct_CASP_emer_func_status_hmi_S(u8* const p, u32* const p_pos, const struct CASP_emer_func_status_hmi_S* const p_value);

enum CASP_emer_steer_mode_E SA_Dec_enum_CASP_emer_steer_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_emer_steer_mode_E(u8* const p, u32* const p_pos, const enum CASP_emer_steer_mode_E value);

enum CASP_ess_state_info_E SA_Dec_enum_CASP_ess_state_info_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ess_state_info_E(u8* const p, u32* const p_pos, const enum CASP_ess_state_info_E value);

enum CASP_lane_change_avlblty_E SA_Dec_enum_CASP_lane_change_avlblty_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_change_avlblty_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_avlblty_E value);

enum CASP_lat_control_mode_E SA_Dec_enum_CASP_lat_control_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lat_control_mode_E(u8* const p, u32* const p_pos, const enum CASP_lat_control_mode_E value);

enum CASP_lat_decel_req_source_E SA_Dec_enum_CASP_lat_decel_req_source_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lat_decel_req_source_E(u8* const p, u32* const p_pos, const enum CASP_lat_decel_req_source_E value);

void SA_Dec_struct_CASP_lat_decel_request_S(const u8* const p, u32* const p_pos, struct CASP_lat_decel_request_S* const p_value);

void SA_Enc_struct_CASP_lat_decel_request_S(u8* const p, u32* const p_pos, const struct CASP_lat_decel_request_S* const p_value);

void SA_Dec_struct_CASP_lat_func_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_S* const p_value);

void SA_Enc_struct_CASP_lat_func_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_S* const p_value);

void SA_Dec_struct_CASP_lat_func_alca_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_alca_S* const p_value);

void SA_Enc_struct_CASP_lat_func_alca_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_alca_S* const p_value);

enum CASP_lat_func_cancel_reason_E SA_Dec_enum_CASP_lat_func_cancel_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lat_func_cancel_reason_E(u8* const p, u32* const p_pos, const enum CASP_lat_func_cancel_reason_E value);

void SA_Dec_struct_CASP_lat_func_common_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_common_S* const p_value);

void SA_Enc_struct_CASP_lat_func_common_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_common_S* const p_value);

void SA_Dec_struct_CASP_lat_func_lcs_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_lcs_S* const p_value);

void SA_Enc_struct_CASP_lat_func_lcs_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_lcs_S* const p_value);

void SA_Dec_struct_CASP_lat_func_ldw_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_ldw_S* const p_value);

void SA_Enc_struct_CASP_lat_func_ldw_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_ldw_S* const p_value);

void SA_Dec_struct_CASP_lat_func_lka_S(const u8* const p, u32* const p_pos, struct CASP_lat_func_lka_S* const p_value);

void SA_Enc_struct_CASP_lat_func_lka_S(u8* const p, u32* const p_pos, const struct CASP_lat_func_lka_S* const p_value);

enum CASP_lat_lc_traj_plan_mode_E SA_Dec_enum_CASP_lat_lc_traj_plan_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lat_lc_traj_plan_mode_E(u8* const p, u32* const p_pos, const enum CASP_lat_lc_traj_plan_mode_E value);

void SA_Dec_struct_CASP_lat_status_S(const u8* const p, u32* const p_pos, struct CASP_lat_status_S* const p_value);

void SA_Enc_struct_CASP_lat_status_S(u8* const p, u32* const p_pos, const struct CASP_lat_status_S* const p_value);

enum CASP_lcs_state_E SA_Dec_enum_CASP_lcs_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lcs_state_E(u8* const p, u32* const p_pos, const enum CASP_lcs_state_E value);

void SA_Dec_struct_CASP_lcs_state_info_S(const u8* const p, u32* const p_pos, struct CASP_lcs_state_info_S* const p_value);

void SA_Enc_struct_CASP_lcs_state_info_S(u8* const p, u32* const p_pos, const struct CASP_lcs_state_info_S* const p_value);

void SA_Dec_struct_CASP_lcs_transition_flags_S(const u8* const p, u32* const p_pos, struct CASP_lcs_transition_flags_S* const p_value);

void SA_Enc_struct_CASP_lcs_transition_flags_S(u8* const p, u32* const p_pos, const struct CASP_lcs_transition_flags_S* const p_value);

enum CASP_ldw_state_E SA_Dec_enum_CASP_ldw_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ldw_state_E(u8* const p, u32* const p_pos, const enum CASP_ldw_state_E value);

enum CASP_lka_control_timing_E SA_Dec_enum_CASP_lka_control_timing_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_control_timing_E(u8* const p, u32* const p_pos, const enum CASP_lka_control_timing_E value);

void SA_Dec_struct_CASP_lka_drv_op_flags_S(const u8* const p, u32* const p_pos, struct CASP_lka_drv_op_flags_S* const p_value);

void SA_Enc_struct_CASP_lka_drv_op_flags_S(u8* const p, u32* const p_pos, const struct CASP_lka_drv_op_flags_S* const p_value);

enum CASP_lka_logic_mode_E SA_Dec_enum_CASP_lka_logic_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_logic_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_logic_mode_E value);

enum CASP_lka_mode_of_operation_E SA_Dec_enum_CASP_lka_mode_of_operation_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_mode_of_operation_E(u8* const p, u32* const p_pos, const enum CASP_lka_mode_of_operation_E value);

enum CASP_lka_state_E SA_Dec_enum_CASP_lka_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_state_E(u8* const p, u32* const p_pos, const enum CASP_lka_state_E value);

void SA_Dec_struct_CASP_lka_state_info_S(const u8* const p, u32* const p_pos, struct CASP_lka_state_info_S* const p_value);

void SA_Enc_struct_CASP_lka_state_info_S(u8* const p, u32* const p_pos, const struct CASP_lka_state_info_S* const p_value);

enum CASP_lka_termination_mode_E SA_Dec_enum_CASP_lka_termination_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_termination_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_termination_mode_E value);

enum CASP_lkas_mode_E SA_Dec_enum_CASP_lkas_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lkas_mode_E(u8* const p, u32* const p_pos, const enum CASP_lkas_mode_E value);

enum CASP_lkas_state_E SA_Dec_enum_CASP_lkas_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lkas_state_E(u8* const p, u32* const p_pos, const enum CASP_lkas_state_E value);

enum CASP_nop_state_E SA_Dec_enum_CASP_nop_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_nop_state_E(u8* const p, u32* const p_pos, const enum CASP_nop_state_E value);
/* ---------------------------------------------------------------------------------- */
/* CASP_accf_inhibit_signals_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_accf_inhibit_signals_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_inhibit_signals_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_inhibit_signals_S* const p_value);

/* Decode function for CASP_accf_inhibit_signals_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_inhibit_signals_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_inhibit_signals_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lat_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_status_S* const p_value);

/* Decode function for CASP_lat_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_acc_state_hmi_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_acc_state_hmi_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_state_hmi_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_state_hmi_S* const p_value);

/* Decode function for CASP_acc_state_hmi_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_state_hmi_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_state_hmi_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_acc_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_acc_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_info_S* const p_value);

/* Decode function for CASP_acc_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_emer_func_plan_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_emer_func_plan_input_S */
u32 SERL_ADS_EncodeStruct_CASP_emer_func_plan_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emer_func_plan_input_S* const p_value);

/* Decode function for CASP_emer_func_plan_input_S */
u32 SERL_ADS_DecodeStruct_CASP_emer_func_plan_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emer_func_plan_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_emer_func_status_hmi_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_emer_func_status_hmi_S */
u32 SERL_ADS_EncodeStruct_CASP_emer_func_status_hmi_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emer_func_status_hmi_S* const p_value);

/* Decode function for CASP_emer_func_status_hmi_S */
u32 SERL_ADS_DecodeStruct_CASP_emer_func_status_hmi_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emer_func_status_hmi_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lat_func_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_func_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_func_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_func_S* const p_value);

/* Decode function for CASP_lat_func_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_func_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_func_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_accf_generic_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_accf_generic_input_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_generic_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_generic_input_S* const p_value);

/* Decode function for CASP_accf_generic_input_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_generic_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_generic_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_accf_generic_outputs_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_accf_generic_outputs_S */
u32 SERL_ADS_EncodeStruct_CASP_accf_generic_outputs_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_accf_generic_outputs_S* const p_value);

/* Decode function for CASP_accf_generic_outputs_S */
u32 SERL_ADS_DecodeStruct_CASP_accf_generic_outputs_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_accf_generic_outputs_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lat_decel_request_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_decel_request_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_decel_request_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_decel_request_S* const p_value);

/* Decode function for CASP_lat_decel_request_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_decel_request_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_decel_request_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_FUN_H_ */
