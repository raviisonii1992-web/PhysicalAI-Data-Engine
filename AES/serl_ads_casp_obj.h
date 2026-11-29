#ifndef I_SERL_ADS_CASP_OBJ_H_
#define I_SERL_ADS_CASP_OBJ_H_

#include "casp_obj.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_CASP_accel_with_covar_matrix_S(const u8* const p, u32* const p_pos, struct CASP_accel_with_covar_matrix_S* const p_value);

void SA_Enc_struct_CASP_accel_with_covar_matrix_S(u8* const p, u32* const p_pos, const struct CASP_accel_with_covar_matrix_S* const p_value);

void SA_Dec_struct_CASP_box_S(const u8* const p, u32* const p_pos, struct CASP_box_S* const p_value);

void SA_Enc_struct_CASP_box_S(u8* const p, u32* const p_pos, const struct CASP_box_S* const p_value);

void SA_Dec_struct_CASP_ca_obj_enrichment_S(const u8* const p, u32* const p_pos, struct CASP_ca_obj_enrichment_S* const p_value);

void SA_Enc_struct_CASP_ca_obj_enrichment_S(u8* const p, u32* const p_pos, const struct CASP_ca_obj_enrichment_S* const p_value);

void SA_Dec_struct_CASP_classification_info_S(const u8* const p, u32* const p_pos, struct CASP_classification_info_S* const p_value);

void SA_Enc_struct_CASP_classification_info_S(u8* const p, u32* const p_pos, const struct CASP_classification_info_S* const p_value);

enum CASP_cnstr_area_meas_status_E SA_Dec_enum_CASP_cnstr_area_meas_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_cnstr_area_meas_status_E(u8* const p, u32* const p_pos, const enum CASP_cnstr_area_meas_status_E value);

enum CASP_cnstr_area_obj_type_E SA_Dec_enum_CASP_cnstr_area_obj_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_cnstr_area_obj_type_E(u8* const p, u32* const p_pos, const enum CASP_cnstr_area_obj_type_E value);

void SA_Dec_struct_CASP_cnstr_area_object_S(const u8* const p, u32* const p_pos, struct CASP_cnstr_area_object_S* const p_value);

void SA_Enc_struct_CASP_cnstr_area_object_S(u8* const p, u32* const p_pos, const struct CASP_cnstr_area_object_S* const p_value);

void SA_Dec_struct_CASP_covar_matrix_S(const u8* const p, u32* const p_pos, struct CASP_covar_matrix_S* const p_value);

void SA_Enc_struct_CASP_covar_matrix_S(u8* const p, u32* const p_pos, const struct CASP_covar_matrix_S* const p_value);

void SA_Dec_struct_CASP_dyn_obj_enrichment_S(const u8* const p, u32* const p_pos, struct CASP_dyn_obj_enrichment_S* const p_value);

void SA_Enc_struct_CASP_dyn_obj_enrichment_S(u8* const p, u32* const p_pos, const struct CASP_dyn_obj_enrichment_S* const p_value);

void SA_Dec_struct_CASP_dyn_obj_enrichment_list_S(const u8* const p, u32* const p_pos, struct CASP_dyn_obj_enrichment_list_S* const p_value);

void SA_Enc_struct_CASP_dyn_obj_enrichment_list_S(u8* const p, u32* const p_pos, const struct CASP_dyn_obj_enrichment_list_S* const p_value);

void SA_Dec_struct_CASP_dynamic_object_S(const u8* const p, u32* const p_pos, struct CASP_dynamic_object_S* const p_value);

void SA_Enc_struct_CASP_dynamic_object_S(u8* const p, u32* const p_pos, const struct CASP_dynamic_object_S* const p_value);

void SA_Dec_struct_CASP_fcam_cnstr_area_S(const u8* const p, u32* const p_pos, struct CASP_fcam_cnstr_area_S* const p_value);

void SA_Enc_struct_CASP_fcam_cnstr_area_S(u8* const p, u32* const p_pos, const struct CASP_fcam_cnstr_area_S* const p_value);

void SA_Dec_struct_CASP_field_of_view_S(const u8* const p, u32* const p_pos, struct CASP_field_of_view_S* const p_value);

void SA_Enc_struct_CASP_field_of_view_S(u8* const p, u32* const p_pos, const struct CASP_field_of_view_S* const p_value);

void SA_Dec_struct_CASP_gen_dynamic_object_list_S(const u8* const p, u32* const p_pos, struct CASP_gen_dynamic_object_list_S* const p_value);

void SA_Enc_struct_CASP_gen_dynamic_object_list_S(u8* const p, u32* const p_pos, const struct CASP_gen_dynamic_object_list_S* const p_value);

enum CASP_lane_status_E SA_Dec_enum_CASP_lane_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_status_E(u8* const p, u32* const p_pos, const enum CASP_lane_status_E value);

enum CASP_motion_type_E SA_Dec_enum_CASP_motion_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_motion_type_E(u8* const p, u32* const p_pos, const enum CASP_motion_type_E value);

void SA_Dec_struct_CASP_pos_S(const u8* const p, u32* const p_pos, struct CASP_pos_S* const p_value);

void SA_Enc_struct_CASP_pos_S(u8* const p, u32* const p_pos, const struct CASP_pos_S* const p_value);

void SA_Dec_struct_CASP_pos_with_covar_matrix_S(const u8* const p, u32* const p_pos, struct CASP_pos_with_covar_matrix_S* const p_value);

void SA_Enc_struct_CASP_pos_with_covar_matrix_S(u8* const p, u32* const p_pos, const struct CASP_pos_with_covar_matrix_S* const p_value);

enum CASP_reference_point_type_E SA_Dec_enum_CASP_reference_point_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_reference_point_type_E(u8* const p, u32* const p_pos, const enum CASP_reference_point_type_E value);

void SA_Dec_struct_CASP_track_S(const u8* const p, u32* const p_pos, struct CASP_track_S* const p_value);

void SA_Enc_struct_CASP_track_S(u8* const p, u32* const p_pos, const struct CASP_track_S* const p_value);

void SA_Dec_struct_CASP_vel_with_covar_matrix_S(const u8* const p, u32* const p_pos, struct CASP_vel_with_covar_matrix_S* const p_value);

void SA_Enc_struct_CASP_vel_with_covar_matrix_S(u8* const p, u32* const p_pos, const struct CASP_vel_with_covar_matrix_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_dyn_obj_enrichment_list_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_dyn_obj_enrichment_list_S */
u32 SERL_ADS_EncodeStruct_CASP_dyn_obj_enrichment_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_dyn_obj_enrichment_list_S* const p_value);

/* Decode function for CASP_dyn_obj_enrichment_list_S */
u32 SERL_ADS_DecodeStruct_CASP_dyn_obj_enrichment_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_dyn_obj_enrichment_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_gen_dynamic_object_list_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_gen_dynamic_object_list_S */
u32 SERL_ADS_EncodeStruct_CASP_gen_dynamic_object_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_gen_dynamic_object_list_S* const p_value);

/* Decode function for CASP_gen_dynamic_object_list_S */
u32 SERL_ADS_DecodeStruct_CASP_gen_dynamic_object_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_gen_dynamic_object_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_fcam_cnstr_area_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_fcam_cnstr_area_S */
u32 SERL_ADS_EncodeStruct_CASP_fcam_cnstr_area_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_fcam_cnstr_area_S* const p_value);

/* Decode function for CASP_fcam_cnstr_area_S */
u32 SERL_ADS_DecodeStruct_CASP_fcam_cnstr_area_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_fcam_cnstr_area_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_OBJ_H_ */
