#ifndef I_SERL_ADS_CASP_EGO_H_
#define I_SERL_ADS_CASP_EGO_H_

#include "casp_ego.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_dr_dir_E SA_Dec_enum_CASP_dr_dir_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_dr_dir_E(u8* const p, u32* const p_pos, const enum CASP_dr_dir_E value);

void SA_Dec_struct_CASP_ego_path_gen_S(const u8* const p, u32* const p_pos, struct CASP_ego_path_gen_S* const p_value);

void SA_Enc_struct_CASP_ego_path_gen_S(u8* const p, u32* const p_pos, const struct CASP_ego_path_gen_S* const p_value);

enum CASP_friction_source_status_E SA_Dec_enum_CASP_friction_source_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_friction_source_status_E(u8* const p, u32* const p_pos, const enum CASP_friction_source_status_E value);

void SA_Dec_struct_CASP_hands_off_info_S(const u8* const p, u32* const p_pos, struct CASP_hands_off_info_S* const p_value);

void SA_Enc_struct_CASP_hands_off_info_S(u8* const p, u32* const p_pos, const struct CASP_hands_off_info_S* const p_value);

void SA_Dec_struct_CASP_host_state_base_S(const u8* const p, u32* const p_pos, struct CASP_host_state_base_S* const p_value);

void SA_Enc_struct_CASP_host_state_base_S(u8* const p, u32* const p_pos, const struct CASP_host_state_base_S* const p_value);

void SA_Dec_struct_CASP_online_calibration_status_S(const u8* const p, u32* const p_pos, struct CASP_online_calibration_status_S* const p_value);

void SA_Enc_struct_CASP_online_calibration_status_S(u8* const p, u32* const p_pos, const struct CASP_online_calibration_status_S* const p_value);

void SA_Dec_struct_CASP_road_angle_estimation_S(const u8* const p, u32* const p_pos, struct CASP_road_angle_estimation_S* const p_value);

void SA_Enc_struct_CASP_road_angle_estimation_S(u8* const p, u32* const p_pos, const struct CASP_road_angle_estimation_S* const p_value);

void SA_Dec_struct_CASP_road_load_estimation_S(const u8* const p, u32* const p_pos, struct CASP_road_load_estimation_S* const p_value);

void SA_Enc_struct_CASP_road_load_estimation_S(u8* const p, u32* const p_pos, const struct CASP_road_load_estimation_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_ego_path_gen_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_ego_path_gen_S */
u32 SERL_ADS_EncodeStruct_CASP_ego_path_gen_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ego_path_gen_S* const p_value);

/* Decode function for CASP_ego_path_gen_S */
u32 SERL_ADS_DecodeStruct_CASP_ego_path_gen_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ego_path_gen_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_host_state_base_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_host_state_base_S */
u32 SERL_ADS_EncodeStruct_CASP_host_state_base_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_host_state_base_S* const p_value);

/* Decode function for CASP_host_state_base_S */
u32 SERL_ADS_DecodeStruct_CASP_host_state_base_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_host_state_base_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_hands_off_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_hands_off_info_S */
u32 SERL_ADS_EncodeStruct_CASP_hands_off_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_hands_off_info_S* const p_value);

/* Decode function for CASP_hands_off_info_S */
u32 SERL_ADS_DecodeStruct_CASP_hands_off_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_hands_off_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_road_load_estimation_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_road_load_estimation_S */
u32 SERL_ADS_EncodeStruct_CASP_road_load_estimation_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_load_estimation_S* const p_value);

/* Decode function for CASP_road_load_estimation_S */
u32 SERL_ADS_DecodeStruct_CASP_road_load_estimation_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_load_estimation_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_road_angle_estimation_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_road_angle_estimation_S */
u32 SERL_ADS_EncodeStruct_CASP_road_angle_estimation_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_angle_estimation_S* const p_value);

/* Decode function for CASP_road_angle_estimation_S */
u32 SERL_ADS_DecodeStruct_CASP_road_angle_estimation_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_angle_estimation_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_EGO_H_ */
