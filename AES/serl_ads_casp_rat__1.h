#ifndef I_SERL_ADS_CASP_RAT_H_
#define I_SERL_ADS_CASP_RAT_H_

#include "casp_rat.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_CASP_acc_ego_model_info_S(const u8* const p, u32* const p_pos, struct CASP_acc_ego_model_info_S* const p_value);

void SA_Enc_struct_CASP_acc_ego_model_info_S(u8* const p, u32* const p_pos, const struct CASP_acc_ego_model_info_S* const p_value);

void SA_Dec_struct_CASP_acc_lookahead_data_S(const u8* const p, u32* const p_pos, struct CASP_acc_lookahead_data_S* const p_value);

void SA_Enc_struct_CASP_acc_lookahead_data_S(u8* const p, u32* const p_pos, const struct CASP_acc_lookahead_data_S* const p_value);

void SA_Dec_struct_CASP_ca_selected_target_S(const u8* const p, u32* const p_pos, struct CASP_ca_selected_target_S* const p_value);

void SA_Enc_struct_CASP_ca_selected_target_S(u8* const p, u32* const p_pos, const struct CASP_ca_selected_target_S* const p_value);

enum CASP_clearance_side_E SA_Dec_enum_CASP_clearance_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_clearance_side_E(u8* const p, u32* const p_pos, const enum CASP_clearance_side_E value);

void SA_Dec_struct_CASP_collision_target_S(const u8* const p, u32* const p_pos, struct CASP_collision_target_S* const p_value);

void SA_Enc_struct_CASP_collision_target_S(u8* const p, u32* const p_pos, const struct CASP_collision_target_S* const p_value);

void SA_Dec_struct_CASP_common_lateral_act_data_S(const u8* const p, u32* const p_pos, struct CASP_common_lateral_act_data_S* const p_value);

void SA_Enc_struct_CASP_common_lateral_act_data_S(u8* const p, u32* const p_pos, const struct CASP_common_lateral_act_data_S* const p_value);

void SA_Dec_struct_CASP_ego_lane_change_S(const u8* const p, u32* const p_pos, struct CASP_ego_lane_change_S* const p_value);

void SA_Enc_struct_CASP_ego_lane_change_S(u8* const p, u32* const p_pos, const struct CASP_ego_lane_change_S* const p_value);

enum CASP_ego_lane_status_E SA_Dec_enum_CASP_ego_lane_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ego_lane_status_E(u8* const p, u32* const p_pos, const enum CASP_ego_lane_status_E value);

void SA_Dec_struct_CASP_elk_activation_data_S(const u8* const p, u32* const p_pos, struct CASP_elk_activation_data_S* const p_value);

void SA_Enc_struct_CASP_elk_activation_data_S(u8* const p, u32* const p_pos, const struct CASP_elk_activation_data_S* const p_value);

void SA_Dec_struct_CASP_elmo_ref_polynomials_S(const u8* const p, u32* const p_pos, struct CASP_elmo_ref_polynomials_S* const p_value);

void SA_Enc_struct_CASP_elmo_ref_polynomials_S(u8* const p, u32* const p_pos, const struct CASP_elmo_ref_polynomials_S* const p_value);

void SA_Dec_struct_CASP_encroachment_info_S(const u8* const p, u32* const p_pos, struct CASP_encroachment_info_S* const p_value);

void SA_Enc_struct_CASP_encroachment_info_S(u8* const p, u32* const p_pos, const struct CASP_encroachment_info_S* const p_value);

void SA_Dec_struct_CASP_eshil_target_info_S(const u8* const p, u32* const p_pos, struct CASP_eshil_target_info_S* const p_value);

void SA_Enc_struct_CASP_eshil_target_info_S(u8* const p, u32* const p_pos, const struct CASP_eshil_target_info_S* const p_value);

void SA_Dec_struct_CASP_gen_selected_target_S(const u8* const p, u32* const p_pos, struct CASP_gen_selected_target_S* const p_value);

void SA_Enc_struct_CASP_gen_selected_target_S(u8* const p, u32* const p_pos, const struct CASP_gen_selected_target_S* const p_value);

enum CASP_lane_change_direction_E SA_Dec_enum_CASP_lane_change_direction_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_change_direction_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_direction_E value);

enum CASP_lane_change_usability_E SA_Dec_enum_CASP_lane_change_usability_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_change_usability_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_usability_E value);

void SA_Dec_struct_CASP_lane_object_info_S(const u8* const p, u32* const p_pos, struct CASP_lane_object_info_S* const p_value);

void SA_Enc_struct_CASP_lane_object_info_S(u8* const p, u32* const p_pos, const struct CASP_lane_object_info_S* const p_value);

void SA_Dec_struct_CASP_lane_objects_info_S(const u8* const p, u32* const p_pos, struct CASP_lane_objects_info_S* const p_value);

void SA_Enc_struct_CASP_lane_objects_info_S(u8* const p, u32* const p_pos, const struct CASP_lane_objects_info_S* const p_value);

enum CASP_lateral_deprt_status_E SA_Dec_enum_CASP_lateral_deprt_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lateral_deprt_status_E(u8* const p, u32* const p_pos, const enum CASP_lateral_deprt_status_E value);

void SA_Dec_struct_CASP_lcs_activation_data_S(const u8* const p, u32* const p_pos, struct CASP_lcs_activation_data_S* const p_value);

void SA_Enc_struct_CASP_lcs_activation_data_S(u8* const p, u32* const p_pos, const struct CASP_lcs_activation_data_S* const p_value);

enum CASP_lcs_activation_status_E SA_Dec_enum_CASP_lcs_activation_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lcs_activation_status_E(u8* const p, u32* const p_pos, const enum CASP_lcs_activation_status_E value);

enum CASP_lcs_lane_info_E SA_Dec_enum_CASP_lcs_lane_info_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lcs_lane_info_E(u8* const p, u32* const p_pos, const enum CASP_lcs_lane_info_E value);

enum CASP_lcs_lane_recogn_stat_E SA_Dec_enum_CASP_lcs_lane_recogn_stat_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lcs_lane_recogn_stat_E(u8* const p, u32* const p_pos, const enum CASP_lcs_lane_recogn_stat_E value);

enum CASP_line_crossing_direction_E SA_Dec_enum_CASP_line_crossing_direction_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_line_crossing_direction_E(u8* const p, u32* const p_pos, const enum CASP_line_crossing_direction_E value);

void SA_Dec_struct_CASP_long_targets_S(const u8* const p, u32* const p_pos, struct CASP_long_targets_S* const p_value);

void SA_Enc_struct_CASP_long_targets_S(u8* const p, u32* const p_pos, const struct CASP_long_targets_S* const p_value);

void SA_Dec_struct_CASP_obstruction_info_S(const u8* const p, u32* const p_pos, struct CASP_obstruction_info_S* const p_value);

void SA_Enc_struct_CASP_obstruction_info_S(u8* const p, u32* const p_pos, const struct CASP_obstruction_info_S* const p_value);

void SA_Dec_struct_CASP_oncoming_vehicle_info_S(const u8* const p, u32* const p_pos, struct CASP_oncoming_vehicle_info_S* const p_value);

void SA_Enc_struct_CASP_oncoming_vehicle_info_S(u8* const p, u32* const p_pos, const struct CASP_oncoming_vehicle_info_S* const p_value);

void SA_Dec_struct_CASP_oncoming_vehicles_info_S(const u8* const p, u32* const p_pos, struct CASP_oncoming_vehicles_info_S* const p_value);

void SA_Enc_struct_CASP_oncoming_vehicles_info_S(u8* const p, u32* const p_pos, const struct CASP_oncoming_vehicles_info_S* const p_value);

enum CASP_shil_activation_status_E SA_Dec_enum_CASP_shil_activation_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_shil_activation_status_E(u8* const p, u32* const p_pos, const enum CASP_shil_activation_status_E value);

enum CASP_shil_shift_reason_E SA_Dec_enum_CASP_shil_shift_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_shil_shift_reason_E(u8* const p, u32* const p_pos, const enum CASP_shil_shift_reason_E value);

void SA_Dec_struct_CASP_shil_status_S(const u8* const p, u32* const p_pos, struct CASP_shil_status_S* const p_value);

void SA_Enc_struct_CASP_shil_status_S(u8* const p, u32* const p_pos, const struct CASP_shil_status_S* const p_value);

void SA_Dec_struct_CASP_slca_activation_data_S(const u8* const p, u32* const p_pos, struct CASP_slca_activation_data_S* const p_value);

void SA_Enc_struct_CASP_slca_activation_data_S(u8* const p, u32* const p_pos, const struct CASP_slca_activation_data_S* const p_value);

void SA_Dec_struct_CASP_vehicle_following_info_S(const u8* const p, u32* const p_pos, struct CASP_vehicle_following_info_S* const p_value);

void SA_Enc_struct_CASP_vehicle_following_info_S(u8* const p, u32* const p_pos, const struct CASP_vehicle_following_info_S* const p_value);

void SA_Dec_struct_CASP_vru_collision_info_S(const u8* const p, u32* const p_pos, struct CASP_vru_collision_info_S* const p_value);

void SA_Enc_struct_CASP_vru_collision_info_S(u8* const p, u32* const p_pos, const struct CASP_vru_collision_info_S* const p_value);

void SA_Dec_struct_CASP_vru_lane_info_S(const u8* const p, u32* const p_pos, struct CASP_vru_lane_info_S* const p_value);

void SA_Enc_struct_CASP_vru_lane_info_S(u8* const p, u32* const p_pos, const struct CASP_vru_lane_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_shil_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_shil_status_S */
u32 SERL_ADS_EncodeStruct_CASP_shil_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_shil_status_S* const p_value);

/* Decode function for CASP_shil_status_S */
u32 SERL_ADS_DecodeStruct_CASP_shil_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_shil_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_oncoming_vehicles_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_oncoming_vehicles_info_S */
u32 SERL_ADS_EncodeStruct_CASP_oncoming_vehicles_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_oncoming_vehicles_info_S* const p_value);

/* Decode function for CASP_oncoming_vehicles_info_S */
u32 SERL_ADS_DecodeStruct_CASP_oncoming_vehicles_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_oncoming_vehicles_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_eshil_target_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_eshil_target_info_S */
u32 SERL_ADS_EncodeStruct_CASP_eshil_target_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_eshil_target_info_S* const p_value);

/* Decode function for CASP_eshil_target_info_S */
u32 SERL_ADS_DecodeStruct_CASP_eshil_target_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_eshil_target_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_vru_lane_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_vru_lane_info_S */
u32 SERL_ADS_EncodeStruct_CASP_vru_lane_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_vru_lane_info_S* const p_value);

/* Decode function for CASP_vru_lane_info_S */
u32 SERL_ADS_DecodeStruct_CASP_vru_lane_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_vru_lane_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_long_targets_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_long_targets_S */
u32 SERL_ADS_EncodeStruct_CASP_long_targets_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_targets_S* const p_value);

/* Decode function for CASP_long_targets_S */
u32 SERL_ADS_DecodeStruct_CASP_long_targets_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_targets_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_ego_lane_change_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_ego_lane_change_S */
u32 SERL_ADS_EncodeStruct_CASP_ego_lane_change_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ego_lane_change_S* const p_value);

/* Decode function for CASP_ego_lane_change_S */
u32 SERL_ADS_DecodeStruct_CASP_ego_lane_change_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ego_lane_change_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_collision_target_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_collision_target_S */
u32 SERL_ADS_EncodeStruct_CASP_collision_target_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_collision_target_S* const p_value);

/* Decode function for CASP_collision_target_S */
u32 SERL_ADS_DecodeStruct_CASP_collision_target_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_collision_target_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_vehicle_following_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_vehicle_following_info_S */
u32 SERL_ADS_EncodeStruct_CASP_vehicle_following_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_vehicle_following_info_S* const p_value);

/* Decode function for CASP_vehicle_following_info_S */
u32 SERL_ADS_DecodeStruct_CASP_vehicle_following_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_vehicle_following_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_elmo_ref_polynomials_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_elmo_ref_polynomials_S */
u32 SERL_ADS_EncodeStruct_CASP_elmo_ref_polynomials_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_elmo_ref_polynomials_S* const p_value);

/* Decode function for CASP_elmo_ref_polynomials_S */
u32 SERL_ADS_DecodeStruct_CASP_elmo_ref_polynomials_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_elmo_ref_polynomials_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_common_lateral_act_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_common_lateral_act_data_S */
u32 SERL_ADS_EncodeStruct_CASP_common_lateral_act_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_common_lateral_act_data_S* const p_value);

/* Decode function for CASP_common_lateral_act_data_S */
u32 SERL_ADS_DecodeStruct_CASP_common_lateral_act_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_common_lateral_act_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lcs_activation_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lcs_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_lcs_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lcs_activation_data_S* const p_value);

/* Decode function for CASP_lcs_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_lcs_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lcs_activation_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_elk_activation_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_elk_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_elk_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_elk_activation_data_S* const p_value);

/* Decode function for CASP_elk_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_elk_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_elk_activation_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_slca_activation_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_slca_activation_data_S */
u32 SERL_ADS_EncodeStruct_CASP_slca_activation_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_slca_activation_data_S* const p_value);

/* Decode function for CASP_slca_activation_data_S */
u32 SERL_ADS_DecodeStruct_CASP_slca_activation_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_slca_activation_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_acc_ego_model_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_acc_ego_model_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_ego_model_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_ego_model_info_S* const p_value);

/* Decode function for CASP_acc_ego_model_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_ego_model_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_ego_model_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_obstruction_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_obstruction_info_S */
u32 SERL_ADS_EncodeStruct_CASP_obstruction_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_obstruction_info_S* const p_value);

/* Decode function for CASP_obstruction_info_S */
u32 SERL_ADS_DecodeStruct_CASP_obstruction_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_obstruction_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lane_objects_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lane_objects_info_S */
u32 SERL_ADS_EncodeStruct_CASP_lane_objects_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lane_objects_info_S* const p_value);

/* Decode function for CASP_lane_objects_info_S */
u32 SERL_ADS_DecodeStruct_CASP_lane_objects_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lane_objects_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_RAT_H_ */
