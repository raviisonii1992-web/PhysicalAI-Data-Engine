#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_oben_dbg.h"



void SA_Dec_struct_OBEN_construction_area_info_S(
    const u8* const p,
    u32* const p_pos,
    struct OBEN_construction_area_info_S* const p_value)
{
    (void) memcpy(&p_value->lane_probs[0], &p[*p_pos], 6);
    *p_pos += 6U;
    (void) memcpy(&p_value->path_probs[0], &p[*p_pos], 4);
    *p_pos += 4U;
    p_value->id = Decode_u8(p, p_pos);
}

void SA_Enc_struct_OBEN_construction_area_info_S(
    u8* const p,
    u32* const p_pos,
    const struct OBEN_construction_area_info_S* const p_value)
{
    (void) memcpy(&p[*p_pos], &p_value->lane_probs[0], 6);
    *p_pos += 6U;
    (void) memcpy(&p[*p_pos], &p_value->path_probs[0], 4);
    *p_pos += 4U;
    Encode_u8(p, p_pos, p_value->id);
}

void SA_Dec_struct_OBEN_dbg_data_S(
    const u8* const p,
    u32* const p_pos,
    struct OBEN_dbg_data_S* const p_value)
{
    u16 i_dim1;

    SA_Dec_struct_OBEN_input_info_S(p, p_pos, &p_value->input);
    for(i_dim1=0;i_dim1<(u16)40;++i_dim1)
    {
        SA_Dec_struct_OBEN_object_info_S(p, p_pos, &p_value->object_info[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_OBEN_construction_area_info_S(p, p_pos, &p_value->ca_info[i_dim1]);
    }
    p_value->num_object_infos = Decode_u32(p, p_pos);
    p_value->num_ca_infos = Decode_u32(p, p_pos);
}

void SA_Enc_struct_OBEN_dbg_data_S(
    u8* const p,
    u32* const p_pos,
    const struct OBEN_dbg_data_S* const p_value)
{
    u16 i_dim1;

    SA_Enc_struct_OBEN_input_info_S(p, p_pos, &p_value->input);
    for(i_dim1=0;i_dim1<(u16)40;++i_dim1)
    {
        SA_Enc_struct_OBEN_object_info_S(p, p_pos, &p_value->object_info[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_OBEN_construction_area_info_S(p, p_pos, &p_value->ca_info[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->num_object_infos);
    Encode_u32(p, p_pos, p_value->num_ca_infos);
}

void SA_Dec_struct_OBEN_input_info_S(
    const u8* const p,
    u32* const p_pos,
    struct OBEN_input_info_S* const p_value)
{
    p_value->timestamp_dyn_obj_list_us = Decode_u32(p, p_pos);
    p_value->timestamp_ego_lane_change_us = Decode_u32(p, p_pos);
    p_value->timestamp_ego_path_us = Decode_u32(p, p_pos);
    p_value->timestamp_host_state_us = Decode_u32(p, p_pos);
    p_value->timestamp_me_info_us = Decode_u32(p, p_pos);
    p_value->timestamp_road_model_us = Decode_u32(p, p_pos);
    p_value->all_data_valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_OBEN_input_info_S(
    u8* const p,
    u32* const p_pos,
    const struct OBEN_input_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_dyn_obj_list_us);
    Encode_u32(p, p_pos, p_value->timestamp_ego_lane_change_us);
    Encode_u32(p, p_pos, p_value->timestamp_ego_path_us);
    Encode_u32(p, p_pos, p_value->timestamp_host_state_us);
    Encode_u32(p, p_pos, p_value->timestamp_me_info_us);
    Encode_u32(p, p_pos, p_value->timestamp_road_model_us);
    Encode_bool_T(p, p_pos, p_value->all_data_valid);
}

void SA_Dec_struct_OBEN_object_info_S(
    const u8* const p,
    u32* const p_pos,
    struct OBEN_object_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->lane_probs[i_dim1] = Decode_f32(p, p_pos);
    }
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->lane_change_probs[i_dim1] = Decode_f32(p, p_pos);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        p_value->path_probs[i_dim1] = Decode_f32(p, p_pos);
    }
    p_value->speed_towards_rel_lane_cmps = Decode_si16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
}

void SA_Enc_struct_OBEN_object_info_S(
    u8* const p,
    u32* const p_pos,
    const struct OBEN_object_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        Encode_f32(p, p_pos, p_value->lane_probs[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        Encode_f32(p, p_pos, p_value->lane_change_probs[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        Encode_f32(p, p_pos, p_value->path_probs[i_dim1]);
    }
    Encode_si16(p, p_pos, p_value->speed_towards_rel_lane_cmps);
    Encode_u8(p, p_pos, p_value->id);
}


/* Encode function for OBEN_dbg_data_S */
u32 SERL_ADS_EncodeStruct_OBEN_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct OBEN_dbg_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_OBEN_DBG_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_OBEN_DBG_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_OBEN_DBG_DATA_S.version );
        if(SERL_ADS_OBEN_DBG_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_OBEN_dbg_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_OBEN_DBG_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_OBEN_DBG_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for OBEN_dbg_data_S */
u32 SERL_ADS_DecodeStruct_OBEN_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct OBEN_dbg_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_OBEN_DBG_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_OBEN_dbg_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

