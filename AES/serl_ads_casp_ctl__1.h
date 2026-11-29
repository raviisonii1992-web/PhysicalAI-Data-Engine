#ifndef I_SERL_ADS_CASP_CTL_H_
#define I_SERL_ADS_CASP_CTL_H_

#include "casp_ctl.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_accel_req_reason_E SA_Dec_enum_CASP_accel_req_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_accel_req_reason_E(u8* const p, u32* const p_pos, const enum CASP_accel_req_reason_E value);

enum CASP_fusa_hands_off_violation_E SA_Dec_enum_CASP_fusa_hands_off_violation_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_fusa_hands_off_violation_E(u8* const p, u32* const p_pos, const enum CASP_fusa_hands_off_violation_E value);

enum CASP_hold_status_request_E SA_Dec_enum_CASP_hold_status_request_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_hold_status_request_E(u8* const p, u32* const p_pos, const enum CASP_hold_status_request_E value);

enum CASP_jerk_level_E SA_Dec_enum_CASP_jerk_level_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_jerk_level_E(u8* const p, u32* const p_pos, const enum CASP_jerk_level_E value);

void SA_Dec_struct_CASP_lat_control_S(const u8* const p, u32* const p_pos, struct CASP_lat_control_S* const p_value);

void SA_Enc_struct_CASP_lat_control_S(u8* const p, u32* const p_pos, const struct CASP_lat_control_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_input_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_input_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_input_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_input_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_input_data_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_input_data_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_input_data_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_input_data_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_out_ctrl_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_out_ctrl_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_out_ctrl_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_out_ctrl_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_out_flags_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_out_flags_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_out_flags_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_out_flags_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_output_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_output_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_output_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_output_S* const p_value);

void SA_Dec_struct_CASP_lat_fusa_output_data_S(const u8* const p, u32* const p_pos, struct CASP_lat_fusa_output_data_S* const p_value);

void SA_Enc_struct_CASP_lat_fusa_output_data_S(u8* const p, u32* const p_pos, const struct CASP_lat_fusa_output_data_S* const p_value);

void SA_Dec_struct_CASP_loct_info_S(const u8* const p, u32* const p_pos, struct CASP_loct_info_S* const p_value);

void SA_Enc_struct_CASP_loct_info_S(u8* const p, u32* const p_pos, const struct CASP_loct_info_S* const p_value);

void SA_Dec_struct_CASP_longitud_control_S(const u8* const p, u32* const p_pos, struct CASP_longitud_control_S* const p_value);

void SA_Enc_struct_CASP_longitud_control_S(u8* const p, u32* const p_pos, const struct CASP_longitud_control_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_input_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_input_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_input_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_input_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_input_data_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_input_data_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_input_data_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_input_data_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_out_ctrl_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_out_ctrl_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_out_ctrl_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_out_ctrl_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_out_flags_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_out_flags_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_out_flags_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_out_flags_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_output_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_output_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_output_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_output_S* const p_value);

void SA_Dec_struct_CASP_lot_fusa_output_data_S(const u8* const p, u32* const p_pos, struct CASP_lot_fusa_output_data_S* const p_value);

void SA_Enc_struct_CASP_lot_fusa_output_data_S(u8* const p, u32* const p_pos, const struct CASP_lot_fusa_output_data_S* const p_value);

void SA_Dec_struct_CASP_lot_torque_control_S(const u8* const p, u32* const p_pos, struct CASP_lot_torque_control_S* const p_value);

void SA_Enc_struct_CASP_lot_torque_control_S(u8* const p, u32* const p_pos, const struct CASP_lot_torque_control_S* const p_value);

void SA_Dec_struct_CASP_lot_torque_input_S(const u8* const p, u32* const p_pos, struct CASP_lot_torque_input_S* const p_value);

void SA_Enc_struct_CASP_lot_torque_input_S(u8* const p, u32* const p_pos, const struct CASP_lot_torque_input_S* const p_value);

enum CASP_torque_ctrl_mode_E SA_Dec_enum_CASP_torque_ctrl_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_torque_ctrl_mode_E(u8* const p, u32* const p_pos, const enum CASP_torque_ctrl_mode_E value);
/* ---------------------------------------------------------------------------------- */
/* CASP_lat_control_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_control_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_control_S* const p_value);

/* Decode function for CASP_lat_control_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_control_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_longitud_control_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_longitud_control_S */
u32 SERL_ADS_EncodeStruct_CASP_longitud_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_longitud_control_S* const p_value);

/* Decode function for CASP_longitud_control_S */
u32 SERL_ADS_DecodeStruct_CASP_longitud_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_longitud_control_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_loct_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_loct_info_S */
u32 SERL_ADS_EncodeStruct_CASP_loct_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_loct_info_S* const p_value);

/* Decode function for CASP_loct_info_S */
u32 SERL_ADS_DecodeStruct_CASP_loct_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_loct_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lot_torque_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lot_torque_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_torque_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_torque_input_S* const p_value);

/* Decode function for CASP_lot_torque_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_torque_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_torque_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lot_fusa_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lot_fusa_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_fusa_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_fusa_input_S* const p_value);

/* Decode function for CASP_lot_fusa_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_fusa_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_fusa_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lat_fusa_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_fusa_input_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_fusa_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_fusa_input_S* const p_value);

/* Decode function for CASP_lat_fusa_input_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_fusa_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_fusa_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lot_fusa_output_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lot_fusa_output_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_fusa_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_fusa_output_S* const p_value);

/* Decode function for CASP_lot_fusa_output_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_fusa_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_fusa_output_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lat_fusa_output_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lat_fusa_output_S */
u32 SERL_ADS_EncodeStruct_CASP_lat_fusa_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lat_fusa_output_S* const p_value);

/* Decode function for CASP_lat_fusa_output_S */
u32 SERL_ADS_DecodeStruct_CASP_lat_fusa_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lat_fusa_output_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lot_torque_control_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lot_torque_control_S */
u32 SERL_ADS_EncodeStruct_CASP_lot_torque_control_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lot_torque_control_S* const p_value);

/* Decode function for CASP_lot_torque_control_S */
u32 SERL_ADS_DecodeStruct_CASP_lot_torque_control_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lot_torque_control_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_CTL_H_ */
