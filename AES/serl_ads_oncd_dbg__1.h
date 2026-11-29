#ifndef I_SERL_ADS_ONCD_DBG_H_
#define I_SERL_ADS_ONCD_DBG_H_

#include "oncd_dbg.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_ONCD_dbg_data_S(const u8* const p, u32* const p_pos, struct ONCD_dbg_data_S* const p_value);

void SA_Enc_struct_ONCD_dbg_data_S(u8* const p, u32* const p_pos, const struct ONCD_dbg_data_S* const p_value);

void SA_Dec_struct_ONCD_lanes_info_S(const u8* const p, u32* const p_pos, struct ONCD_lanes_info_S* const p_value);

void SA_Enc_struct_ONCD_lanes_info_S(u8* const p, u32* const p_pos, const struct ONCD_lanes_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* ONCD_dbg_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for ONCD_dbg_data_S */
u32 SERL_ADS_EncodeStruct_ONCD_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct ONCD_dbg_data_S* const p_value);

/* Decode function for ONCD_dbg_data_S */
u32 SERL_ADS_DecodeStruct_ONCD_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct ONCD_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_ONCD_DBG_H_ */
