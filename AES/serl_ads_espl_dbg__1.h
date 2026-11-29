#ifndef I_SERL_ADS_ESPL_DBG_H_
#define I_SERL_ADS_ESPL_DBG_H_

#include "espl_dbg.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_ESPL_dbg_data_S(const u8* const p, u32* const p_pos, struct ESPL_dbg_data_S* const p_value);

void SA_Enc_struct_ESPL_dbg_data_S(u8* const p, u32* const p_pos, const struct ESPL_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* ESPL_dbg_data_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for ESPL_dbg_data_S */
u32 SERL_ADS_EncodeStruct_ESPL_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct ESPL_dbg_data_S* const p_value);

/* Decode function for ESPL_dbg_data_S */
u32 SERL_ADS_DecodeStruct_ESPL_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct ESPL_dbg_data_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_ESPL_DBG_H_ */
