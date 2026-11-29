#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_gen.h"



enum CASP_side_E SA_Dec_enum_CASP_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_side_E value;
    
    value = (enum CASP_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_side_E(u8* const p, u32* const p_pos, const enum CASP_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

