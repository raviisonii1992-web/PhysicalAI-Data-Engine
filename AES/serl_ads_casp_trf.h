#ifndef I_SERL_ADS_CASP_TRF_H_
#define I_SERL_ADS_CASP_TRF_H_

#include "casp_trf.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_conditional_info_speed_limit_E SA_Dec_enum_CASP_conditional_info_speed_limit_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_conditional_info_speed_limit_E(u8* const p, u32* const p_pos, const enum CASP_conditional_info_speed_limit_E value);

enum CASP_fsa_failure_reason_E SA_Dec_enum_CASP_fsa_failure_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_fsa_failure_reason_E(u8* const p, u32* const p_pos, const enum CASP_fsa_failure_reason_E value);

enum CASP_fsa_speed_limit_source_E SA_Dec_enum_CASP_fsa_speed_limit_source_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_fsa_speed_limit_source_E(u8* const p, u32* const p_pos, const enum CASP_fsa_speed_limit_source_E value);

enum CASP_fsa_status_E SA_Dec_enum_CASP_fsa_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_fsa_status_E(u8* const p, u32* const p_pos, const enum CASP_fsa_status_E value);

void SA_Dec_struct_CASP_fused_speed_limit_info_S(const u8* const p, u32* const p_pos, struct CASP_fused_speed_limit_info_S* const p_value);

void SA_Enc_struct_CASP_fused_speed_limit_info_S(u8* const p, u32* const p_pos, const struct CASP_fused_speed_limit_info_S* const p_value);

enum CASP_traf_sign_type_E SA_Dec_enum_CASP_traf_sign_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_traf_sign_type_E(u8* const p, u32* const p_pos, const enum CASP_traf_sign_type_E value);

void SA_Dec_struct_CASP_traffic_rules_S(const u8* const p, u32* const p_pos, struct CASP_traffic_rules_S* const p_value);

void SA_Enc_struct_CASP_traffic_rules_S(u8* const p, u32* const p_pos, const struct CASP_traffic_rules_S* const p_value);

void SA_Dec_struct_CASP_traffic_sign_S(const u8* const p, u32* const p_pos, struct CASP_traffic_sign_S* const p_value);

void SA_Enc_struct_CASP_traffic_sign_S(u8* const p, u32* const p_pos, const struct CASP_traffic_sign_S* const p_value);

void SA_Dec_struct_CASP_traffic_sign_list_S(const u8* const p, u32* const p_pos, struct CASP_traffic_sign_list_S* const p_value);

void SA_Enc_struct_CASP_traffic_sign_list_S(u8* const p, u32* const p_pos, const struct CASP_traffic_sign_list_S* const p_value);

void SA_Dec_struct_CASP_traffic_signs_on_path_S(const u8* const p, u32* const p_pos, struct CASP_traffic_signs_on_path_S* const p_value);

void SA_Enc_struct_CASP_traffic_signs_on_path_S(u8* const p, u32* const p_pos, const struct CASP_traffic_signs_on_path_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_traffic_signs_on_path_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_traffic_signs_on_path_S */
u32 SERL_ADS_EncodeStruct_CASP_traffic_signs_on_path_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_traffic_signs_on_path_S* const p_value);

/* Decode function for CASP_traffic_signs_on_path_S */
u32 SERL_ADS_DecodeStruct_CASP_traffic_signs_on_path_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_traffic_signs_on_path_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_traffic_rules_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_traffic_rules_S */
u32 SERL_ADS_EncodeStruct_CASP_traffic_rules_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_traffic_rules_S* const p_value);

/* Decode function for CASP_traffic_rules_S */
u32 SERL_ADS_DecodeStruct_CASP_traffic_rules_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_traffic_rules_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_fused_speed_limit_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_fused_speed_limit_info_S */
u32 SERL_ADS_EncodeStruct_CASP_fused_speed_limit_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_fused_speed_limit_info_S* const p_value);

/* Decode function for CASP_fused_speed_limit_info_S */
u32 SERL_ADS_DecodeStruct_CASP_fused_speed_limit_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_fused_speed_limit_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_TRF_H_ */
