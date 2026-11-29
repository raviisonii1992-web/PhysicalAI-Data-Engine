#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_trf.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ema.h"
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_gen.h"
#include "serl_ads_casp_lne.h"


enum CASP_conditional_info_speed_limit_E SA_Dec_enum_CASP_conditional_info_speed_limit_E(const u8* const p, u32* const p_pos)
{
    enum CASP_conditional_info_speed_limit_E value;
    
    value = (enum CASP_conditional_info_speed_limit_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_conditional_info_speed_limit_E(u8* const p, u32* const p_pos, const enum CASP_conditional_info_speed_limit_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_fsa_failure_reason_E SA_Dec_enum_CASP_fsa_failure_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_fsa_failure_reason_E value;
    
    value = (enum CASP_fsa_failure_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_fsa_failure_reason_E(u8* const p, u32* const p_pos, const enum CASP_fsa_failure_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_fsa_speed_limit_source_E SA_Dec_enum_CASP_fsa_speed_limit_source_E(const u8* const p, u32* const p_pos)
{
    enum CASP_fsa_speed_limit_source_E value;
    
    value = (enum CASP_fsa_speed_limit_source_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_fsa_speed_limit_source_E(u8* const p, u32* const p_pos, const enum CASP_fsa_speed_limit_source_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_fsa_status_E SA_Dec_enum_CASP_fsa_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_fsa_status_E value;
    
    value = (enum CASP_fsa_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_fsa_status_E(u8* const p, u32* const p_pos, const enum CASP_fsa_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_fused_speed_limit_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_fused_speed_limit_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->conditional_info = SA_Dec_enum_CASP_conditional_info_speed_limit_E(p, p_pos);
    p_value->speed_unit = SA_Dec_enum_CASP_speed_unit_E(p, p_pos);
    p_value->speed_limit_source = SA_Dec_enum_CASP_fsa_speed_limit_source_E(p, p_pos);
    p_value->status = SA_Dec_enum_CASP_fsa_status_E(p, p_pos);
    p_value->failure_reason = SA_Dec_enum_CASP_fsa_failure_reason_E(p, p_pos);
    p_value->main_speed_limit = Decode_u8(p, p_pos);
    p_value->speed_limit_confidence = Decode_u8(p, p_pos);
    p_value->min_speed_limit_vision = Decode_u8(p, p_pos);
    p_value->advisory_speed_limit_vision = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->is_new_speed_limit_vision = Decode_bool_T(p, p_pos);
    p_value->is_advisory_speed_limit_vision = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_fused_speed_limit_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_fused_speed_limit_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_conditional_info_speed_limit_E(p, p_pos, p_value->conditional_info);
    SA_Enc_enum_CASP_speed_unit_E(p, p_pos, p_value->speed_unit);
    SA_Enc_enum_CASP_fsa_speed_limit_source_E(p, p_pos, p_value->speed_limit_source);
    SA_Enc_enum_CASP_fsa_status_E(p, p_pos, p_value->status);
    SA_Enc_enum_CASP_fsa_failure_reason_E(p, p_pos, p_value->failure_reason);
    Encode_u8(p, p_pos, p_value->main_speed_limit);
    Encode_u8(p, p_pos, p_value->speed_limit_confidence);
    Encode_u8(p, p_pos, p_value->min_speed_limit_vision);
    Encode_u8(p, p_pos, p_value->advisory_speed_limit_vision);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->is_new_speed_limit_vision);
    Encode_bool_T(p, p_pos, p_value->is_advisory_speed_limit_vision);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_traf_sign_type_E SA_Dec_enum_CASP_traf_sign_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_traf_sign_type_E value;
    
    value = (enum CASP_traf_sign_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_traf_sign_type_E(u8* const p, u32* const p_pos, const enum CASP_traf_sign_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_traffic_rules_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_traffic_rules_S* const p_value)
{
    SA_Dec_struct_CASP_traffic_sign_list_S(p, p_pos, &p_value->traffic_signs);
    SA_Dec_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limits);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->current_country = SA_Dec_enum_CASP_map_horizon_country_E(p, p_pos);
    p_value->driving_side = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_traffic_rules_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_traffic_rules_S* const p_value)
{
    SA_Enc_struct_CASP_traffic_sign_list_S(p, p_pos, &p_value->traffic_signs);
    SA_Enc_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limits);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_map_horizon_country_E(p, p_pos, p_value->current_country);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->driving_side);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_traffic_sign_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_traffic_sign_S* const p_value)
{
    p_value->offsetPos_X = Decode_u16(p, p_pos);
    p_value->offsetPos_Y = Decode_u16(p, p_pos);
    p_value->signType = SA_Dec_enum_CASP_traf_sign_type_E(p, p_pos);
    p_value->trafficSignExistenceConf = SA_Dec_enum_CASP_traf_confidence_E(p, p_pos);
    p_value->signSource = SA_Dec_enum_CASP_traf_info_source_E(p, p_pos);
}

void SA_Enc_struct_CASP_traffic_sign_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_traffic_sign_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->offsetPos_X);
    Encode_u16(p, p_pos, p_value->offsetPos_Y);
    SA_Enc_enum_CASP_traf_sign_type_E(p, p_pos, p_value->signType);
    SA_Enc_enum_CASP_traf_confidence_E(p, p_pos, p_value->trafficSignExistenceConf);
    SA_Enc_enum_CASP_traf_info_source_E(p, p_pos, p_value->signSource);
}

void SA_Dec_struct_CASP_traffic_sign_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_traffic_sign_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Dec_struct_CASP_traffic_sign_S(p, p_pos, &p_value->trafficSignList[i_dim1]);
    }
    p_value->numTrafficSigns = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_traffic_sign_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_traffic_sign_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Enc_struct_CASP_traffic_sign_S(p, p_pos, &p_value->trafficSignList[i_dim1]);
    }
    Encode_u8(p, p_pos, p_value->numTrafficSigns);
}

void SA_Dec_struct_CASP_traffic_signs_on_path_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_traffic_signs_on_path_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Dec_struct_CASP_traffic_sign_S(p, p_pos, &p_value->traffic_signs[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->num_traffic_signs = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_traffic_signs_on_path_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_traffic_signs_on_path_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Enc_struct_CASP_traffic_sign_S(p, p_pos, &p_value->traffic_signs[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->num_traffic_signs);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}


/* Encode function for CASP_traffic_signs_on_path_S */
u32 SERL_ADS_EncodeStruct_CASP_traffic_signs_on_path_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_traffic_signs_on_path_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_TRAFFIC_SIGNS_ON_PATH_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_TRAFFIC_SIGNS_ON_PATH_S.version );
        if(SERL_ADS_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_traffic_signs_on_path_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_TRAFFIC_SIGNS_ON_PATH_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_traffic_signs_on_path_S */
u32 SERL_ADS_DecodeStruct_CASP_traffic_signs_on_path_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_traffic_signs_on_path_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_TRAFFIC_SIGNS_ON_PATH_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_traffic_signs_on_path_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_traffic_rules_S */
u32 SERL_ADS_EncodeStruct_CASP_traffic_rules_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_traffic_rules_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_TRAFFIC_RULES_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_TRAFFIC_RULES_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_TRAFFIC_RULES_S.version );
        if(SERL_ADS_CASP_TRAFFIC_RULES_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_traffic_rules_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_TRAFFIC_RULES_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_TRAFFIC_RULES_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_traffic_rules_S */
u32 SERL_ADS_DecodeStruct_CASP_traffic_rules_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_traffic_rules_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_TRAFFIC_RULES_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_traffic_rules_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_fused_speed_limit_info_S */
u32 SERL_ADS_EncodeStruct_CASP_fused_speed_limit_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_fused_speed_limit_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_FUSED_SPEED_LIMIT_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_FUSED_SPEED_LIMIT_INFO_S.version );
        if(SERL_ADS_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_fused_speed_limit_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_FUSED_SPEED_LIMIT_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_fused_speed_limit_info_S */
u32 SERL_ADS_DecodeStruct_CASP_fused_speed_limit_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_fused_speed_limit_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_FUSED_SPEED_LIMIT_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_fused_speed_limit_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

