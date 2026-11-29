#ifndef I_SERL_ADS_CASP_GEN_H_
#define I_SERL_ADS_CASP_GEN_H_

#include "casp_gen.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_side_E SA_Dec_enum_CASP_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_side_E(u8* const p, u32* const p_pos, const enum CASP_side_E value);
#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_GEN_H_ */
