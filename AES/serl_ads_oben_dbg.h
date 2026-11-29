#ifndef I_SERL_ADS_OBEN_DBG_H_
#define I_SERL_ADS_OBEN_DBG_H_

#include "oben_dbg.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_OBEN_construction_area_info_S(const u8* const p, u32* const p_pos, struct OBEN_construction_area_info_S* const p_value);

void SA_Enc_struct_OBEN_construction_area_info_S(u8* const p, u32* const p_pos, const struct OBEN_construction_area_info_S* const p_value);

void SA_Dec_struct_OBEN_dbg_data_S(const u8* const p, u32* const p_pos, struct OBEN_dbg_data_S* const p_value);

void SA_Enc_struct_OBEN_dbg_data_S(u8* const p, u32* const p_pos, const struct OBEN_dbg_data_S* const p_value);

void SA_Dec_struct_OBEN_input_info_S(const u8* const p, u32* const p_pos, struct OBEN_input_info_S* const p_value);

void SA_Enc_struct_OBEN_input_info_S(u8* const p, u32* const p_pos, const struct OBEN_input_info_S* const p_value);

void SA_Dec_struct_OBEN_object_info_S(const u8* const p, u32* const p_pos, struct OBEN_object_info_S* const p_value);

void SA_Enc_struct_OBEN_object_info_S(u8* const p, u32* const p_pos, const struct OBEN_object_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* OBEN_dbg_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for OBEN_dbg_data_S */
u32 SERL_ADS_EncodeStruct_OBEN_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct OBEN_dbg_data_S* const p_value);

/* Decode function for OBEN_dbg_data_S */
u32 SERL_ADS_DecodeStruct_OBEN_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct OBEN_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_OBEN_DBG_H_ */
