#ifndef I_SERL_ADS_CASP_ME4_H_
#define I_SERL_ADS_CASP_ME4_H_

#include "casp_me4.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_me4_cipv_free_space_stat_E SA_Dec_enum_CASP_me4_cipv_free_space_stat_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_cipv_free_space_stat_E(u8* const p, u32* const p_pos, const enum CASP_me4_cipv_free_space_stat_E value);

enum CASP_me4_cipv_lost_status_E SA_Dec_enum_CASP_me4_cipv_lost_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_cipv_lost_status_E(u8* const p, u32* const p_pos, const enum CASP_me4_cipv_lost_status_E value);

enum CASP_me4_co_driving_side_E SA_Dec_enum_CASP_me4_co_driving_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_co_driving_side_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_driving_side_E value);

enum CASP_me4_co_failsafe_code_E SA_Dec_enum_CASP_me4_co_failsafe_code_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_co_failsafe_code_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_failsafe_code_E value);

enum CASP_me4_co_region_code_E SA_Dec_enum_CASP_me4_co_region_code_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_co_region_code_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_region_code_E value);

enum CASP_me4_co_road_type_E SA_Dec_enum_CASP_me4_co_road_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_co_road_type_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_road_type_E value);

void SA_Dec_struct_CASP_me4_common_info_S(const u8* const p, u32* const p_pos, struct CASP_me4_common_info_S* const p_value);

void SA_Enc_struct_CASP_me4_common_info_S(u8* const p, u32* const p_pos, const struct CASP_me4_common_info_S* const p_value);

enum CASP_me4_constr_area_loc_E SA_Dec_enum_CASP_me4_constr_area_loc_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_constr_area_loc_E(u8* const p, u32* const p_pos, const enum CASP_me4_constr_area_loc_E value);

void SA_Dec_struct_CASP_me4_ext_object_info_list_S(const u8* const p, u32* const p_pos, struct CASP_me4_ext_object_info_list_S* const p_value);

void SA_Enc_struct_CASP_me4_ext_object_info_list_S(u8* const p, u32* const p_pos, const struct CASP_me4_ext_object_info_list_S* const p_value);

void SA_Dec_struct_CASP_me4_extended_object_info_S(const u8* const p, u32* const p_pos, struct CASP_me4_extended_object_info_S* const p_value);

void SA_Enc_struct_CASP_me4_extended_object_info_S(u8* const p, u32* const p_pos, const struct CASP_me4_extended_object_info_S* const p_value);

void SA_Dec_struct_CASP_me4_failsafe_S(const u8* const p, u32* const p_pos, struct CASP_me4_failsafe_S* const p_value);

void SA_Enc_struct_CASP_me4_failsafe_S(u8* const p, u32* const p_pos, const struct CASP_me4_failsafe_S* const p_value);

enum CASP_me4_lane_assignment_E SA_Dec_enum_CASP_me4_lane_assignment_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_lane_assignment_E(u8* const p, u32* const p_pos, const enum CASP_me4_lane_assignment_E value);

void SA_Dec_struct_CASP_me4_measuring_status_S(const u8* const p, u32* const p_pos, struct CASP_me4_measuring_status_S* const p_value);

void SA_Enc_struct_CASP_me4_measuring_status_S(u8* const p, u32* const p_pos, const struct CASP_me4_measuring_status_S* const p_value);

enum CASP_me4_motion_cat_E SA_Dec_enum_CASP_me4_motion_cat_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_me4_motion_cat_E(u8* const p, u32* const p_pos, const enum CASP_me4_motion_cat_E value);

void SA_Dec_struct_CASP_me4_traffic_sign_S(const u8* const p, u32* const p_pos, struct CASP_me4_traffic_sign_S* const p_value);

void SA_Enc_struct_CASP_me4_traffic_sign_S(u8* const p, u32* const p_pos, const struct CASP_me4_traffic_sign_S* const p_value);

void SA_Dec_struct_CASP_me4_traffic_sign_list_S(const u8* const p, u32* const p_pos, struct CASP_me4_traffic_sign_list_S* const p_value);

void SA_Enc_struct_CASP_me4_traffic_sign_list_S(u8* const p, u32* const p_pos, const struct CASP_me4_traffic_sign_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_me4_ext_object_info_list_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_me4_ext_object_info_list_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_ext_object_info_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_ext_object_info_list_S* const p_value);

/* Decode function for CASP_me4_ext_object_info_list_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_ext_object_info_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_ext_object_info_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_me4_traffic_sign_list_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_me4_traffic_sign_list_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_traffic_sign_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_traffic_sign_list_S* const p_value);

/* Decode function for CASP_me4_traffic_sign_list_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_traffic_sign_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_traffic_sign_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_me4_common_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_me4_common_info_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_common_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_common_info_S* const p_value);

/* Decode function for CASP_me4_common_info_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_common_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_common_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_me4_failsafe_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_me4_failsafe_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_failsafe_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_failsafe_S* const p_value);

/* Decode function for CASP_me4_failsafe_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_failsafe_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_failsafe_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_ME4_H_ */
