#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_oncd_dbg.h"



void SA_Dec_struct_ONCD_dbg_data_S(
    const u8* const p,
    u32* const p_pos,
    struct ONCD_dbg_data_S* const p_value)
{
    SA_Dec_struct_ONCD_lanes_info_S(p, p_pos, &p_value->ego_lane);
    SA_Dec_struct_ONCD_lanes_info_S(p, p_pos, &p_value->right_lane);
    SA_Dec_struct_ONCD_lanes_info_S(p, p_pos, &p_value->left_lane);
    p_value->center_line_crossing_active = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_ONCD_dbg_data_S(
    u8* const p,
    u32* const p_pos,
    const struct ONCD_dbg_data_S* const p_value)
{
    SA_Enc_struct_ONCD_lanes_info_S(p, p_pos, &p_value->ego_lane);
    SA_Enc_struct_ONCD_lanes_info_S(p, p_pos, &p_value->right_lane);
    SA_Enc_struct_ONCD_lanes_info_S(p, p_pos, &p_value->left_lane);
    Encode_bool_T(p, p_pos, p_value->center_line_crossing_active);
}

void SA_Dec_struct_ONCD_lanes_info_S(
    const u8* const p,
    u32* const p_pos,
    struct ONCD_lanes_info_S* const p_value)
{
    p_value->bound_y_near_cm = Decode_si16(p, p_pos);
    p_value->y_pos_bound_cm = Decode_si16(p, p_pos);
    p_value->vru_x_cm = Decode_si16(p, p_pos);
    p_value->vru_pos_bound_y_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_x_min_cm = Decode_si16(p, p_pos);
    p_value->bound_y_far_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_x_max_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_width_near_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_width_far_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_offset_near_cm = Decode_si16(p, p_pos);
    p_value->vru_zone_offset_far_cm = Decode_si16(p, p_pos);
    p_value->array_ind = Decode_u16(p, p_pos);
    p_value->ttc_ms = Decode_si16(p, p_pos);
    p_value->vru_id = Decode_u8(p, p_pos);
    p_value->nearest_not_relev_reason = Decode_u8(p, p_pos);
}

void SA_Enc_struct_ONCD_lanes_info_S(
    u8* const p,
    u32* const p_pos,
    const struct ONCD_lanes_info_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->bound_y_near_cm);
    Encode_si16(p, p_pos, p_value->y_pos_bound_cm);
    Encode_si16(p, p_pos, p_value->vru_x_cm);
    Encode_si16(p, p_pos, p_value->vru_pos_bound_y_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_x_min_cm);
    Encode_si16(p, p_pos, p_value->bound_y_far_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_x_max_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_width_near_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_width_far_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_offset_near_cm);
    Encode_si16(p, p_pos, p_value->vru_zone_offset_far_cm);
    Encode_u16(p, p_pos, p_value->array_ind);
    Encode_si16(p, p_pos, p_value->ttc_ms);
    Encode_u8(p, p_pos, p_value->vru_id);
    Encode_u8(p, p_pos, p_value->nearest_not_relev_reason);
}


/* Encode function for ONCD_dbg_data_S */
u32 SERL_ADS_EncodeStruct_ONCD_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct ONCD_dbg_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_ONCD_DBG_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_ONCD_DBG_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_ONCD_DBG_DATA_S.version );
        if(SERL_ADS_ONCD_DBG_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_ONCD_dbg_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_ONCD_DBG_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_ONCD_DBG_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for ONCD_dbg_data_S */
u32 SERL_ADS_DecodeStruct_ONCD_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct ONCD_dbg_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_ONCD_DBG_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_ONCD_dbg_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

