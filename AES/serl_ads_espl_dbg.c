#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_espl_dbg.h"

/* Adding dependent serializer headers */
#include "serl_ads_gl2dfloat_types.h"


void SA_Dec_struct_ESPL_dbg_data_S(
    const u8* const p,
    u32* const p_pos,
    struct ESPL_dbg_data_S* const p_value)
{
    SA_Dec_struct_GL2D_frame_f32_S(p, p_pos, &p_value->ego_motion_est);
    p_value->act_blocking_id = Decode_u8(p, p_pos);
    p_value->max_lat_acc_10th_mps2 = Decode_u8(p, p_pos);
    p_value->opt_init_lat_acc_10th_mps2 = Decode_u8(p, p_pos);
    p_value->opt_nb_steps = Decode_u8(p, p_pos);
}

void SA_Enc_struct_ESPL_dbg_data_S(
    u8* const p,
    u32* const p_pos,
    const struct ESPL_dbg_data_S* const p_value)
{
    SA_Enc_struct_GL2D_frame_f32_S(p, p_pos, &p_value->ego_motion_est);
    Encode_u8(p, p_pos, p_value->act_blocking_id);
    Encode_u8(p, p_pos, p_value->max_lat_acc_10th_mps2);
    Encode_u8(p, p_pos, p_value->opt_init_lat_acc_10th_mps2);
    Encode_u8(p, p_pos, p_value->opt_nb_steps);
}


/* Encode function for ESPL_dbg_data_S */
u32 SERL_ADS_EncodeStruct_ESPL_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct ESPL_dbg_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_ESPL_DBG_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_ESPL_DBG_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_ESPL_DBG_DATA_S.version );
        if(SERL_ADS_ESPL_DBG_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_ESPL_dbg_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_ESPL_DBG_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_ESPL_DBG_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for ESPL_dbg_data_S */
u32 SERL_ADS_DecodeStruct_ESPL_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct ESPL_dbg_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_ESPL_DBG_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_ESPL_dbg_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

