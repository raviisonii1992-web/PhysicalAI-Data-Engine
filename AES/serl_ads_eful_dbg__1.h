#ifndef I_SERL_ADS_EFUL_DBG_H_
#define I_SERL_ADS_EFUL_DBG_H_

#include "eful_dbg.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_EFUL_dbg_data_S(const u8* const p, u32* const p_pos, struct EFUL_dbg_data_S* const p_value);

void SA_Enc_struct_EFUL_dbg_data_S(u8* const p, u32* const p_pos, const struct EFUL_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* EFUL_dbg_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for EFUL_dbg_data_S */
u32 SERL_ADS_EncodeStruct_EFUL_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct EFUL_dbg_data_S* const p_value);

/* Decode function for EFUL_dbg_data_S */
u32 SERL_ADS_DecodeStruct_EFUL_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct EFUL_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_EFUL_DBG_H_ */
