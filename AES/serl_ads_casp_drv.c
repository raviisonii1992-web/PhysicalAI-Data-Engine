#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_drv.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_fun.h"
#include "serl_ads_casp_me4.h"


void SA_Dec_struct_CASP_acc_speed_distance_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_acc_speed_distance_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->acc_set_speed_unit = SA_Dec_enum_CASP_speed_unit_E(p, p_pos);
    p_value->acc_set_speed = Decode_u8(p, p_pos);
    p_value->acc_set_dist_index = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->pacc_spd_limit_current_id = Decode_u8(p, p_pos);
    p_value->pacc_spd_limit_next_id = Decode_u8(p, p_pos);
    p_value->pacc_spd_limit_next_next_id = Decode_u8(p, p_pos);
    p_value->pacc_spd_limit_to_confirm_id = Decode_u8(p, p_pos);
    p_value->pacc_enabled = Decode_bool_T(p, p_pos);
    p_value->pacc_active = Decode_bool_T(p, p_pos);
    p_value->primary_target_available = Decode_bool_T(p, p_pos);
    p_value->pacc_spd_limit_current_is_conf = Decode_bool_T(p, p_pos);
    p_value->pacc_spd_limit_next_is_conf = Decode_bool_T(p, p_pos);
    p_value->pacc_spd_limit_next_next_is_conf = Decode_bool_T(p, p_pos);
    p_value->pacc_spd_lim_confirm_req = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_acc_speed_distance_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_acc_speed_distance_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_speed_unit_E(p, p_pos, p_value->acc_set_speed_unit);
    Encode_u8(p, p_pos, p_value->acc_set_speed);
    Encode_u8(p, p_pos, p_value->acc_set_dist_index);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_u8(p, p_pos, p_value->pacc_spd_limit_current_id);
    Encode_u8(p, p_pos, p_value->pacc_spd_limit_next_id);
    Encode_u8(p, p_pos, p_value->pacc_spd_limit_next_next_id);
    Encode_u8(p, p_pos, p_value->pacc_spd_limit_to_confirm_id);
    Encode_bool_T(p, p_pos, p_value->pacc_enabled);
    Encode_bool_T(p, p_pos, p_value->pacc_active);
    Encode_bool_T(p, p_pos, p_value->primary_target_available);
    Encode_bool_T(p, p_pos, p_value->pacc_spd_limit_current_is_conf);
    Encode_bool_T(p, p_pos, p_value->pacc_spd_limit_next_is_conf);
    Encode_bool_T(p, p_pos, p_value->pacc_spd_limit_next_next_is_conf);
    Encode_bool_T(p, p_pos, p_value->pacc_spd_lim_confirm_req);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_dms_alert_sts_E SA_Dec_enum_CASP_dms_alert_sts_E(const u8* const p, u32* const p_pos)
{
    enum CASP_dms_alert_sts_E value;
    
    value = (enum CASP_dms_alert_sts_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_dms_alert_sts_E(u8* const p, u32* const p_pos, const enum CASP_dms_alert_sts_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_dms_cancel_reason_E SA_Dec_enum_CASP_dms_cancel_reason_E(const u8* const p, u32* const p_pos)
{
    enum CASP_dms_cancel_reason_E value;
    
    value = (enum CASP_dms_cancel_reason_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_dms_cancel_reason_E(u8* const p, u32* const p_pos, const enum CASP_dms_cancel_reason_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_dms_driver_state_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_dms_driver_state_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->distraction_lvl_sts = SA_Dec_enum_CASP_occupant_distraction_lvl_E(p, p_pos);
    p_value->distraction_alert_sts = SA_Dec_enum_CASP_dms_alert_sts_E(p, p_pos);
    p_value->fatigue_lvl_status = SA_Dec_enum_CASP_occupant_fatigue_lvl_E(p, p_pos);
    p_value->fatigue_alert_status = SA_Dec_enum_CASP_dms_alert_sts_E(p, p_pos);
    p_value->drowsy_lvl_sts = SA_Dec_enum_CASP_occupant_drowsy_lvl_E(p, p_pos);
    p_value->consciousness_sts = SA_Dec_enum_CASP_occupant_consciousness_lvl_E(p, p_pos);
    p_value->eyes_on_road_sts = SA_Dec_enum_CASP_eyes_on_road_sts_E(p, p_pos);
    p_value->dms_cancel_reason = SA_Dec_enum_CASP_dms_cancel_reason_E(p, p_pos);
}

void SA_Enc_struct_CASP_dms_driver_state_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_dms_driver_state_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_occupant_distraction_lvl_E(p, p_pos, p_value->distraction_lvl_sts);
    SA_Enc_enum_CASP_dms_alert_sts_E(p, p_pos, p_value->distraction_alert_sts);
    SA_Enc_enum_CASP_occupant_fatigue_lvl_E(p, p_pos, p_value->fatigue_lvl_status);
    SA_Enc_enum_CASP_dms_alert_sts_E(p, p_pos, p_value->fatigue_alert_status);
    SA_Enc_enum_CASP_occupant_drowsy_lvl_E(p, p_pos, p_value->drowsy_lvl_sts);
    SA_Enc_enum_CASP_occupant_consciousness_lvl_E(p, p_pos, p_value->consciousness_sts);
    SA_Enc_enum_CASP_eyes_on_road_sts_E(p, p_pos, p_value->eyes_on_road_sts);
    SA_Enc_enum_CASP_dms_cancel_reason_E(p, p_pos, p_value->dms_cancel_reason);
}

enum CASP_driver_attentive_status_E SA_Dec_enum_CASP_driver_attentive_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_driver_attentive_status_E value;
    
    value = (enum CASP_driver_attentive_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_driver_attentive_status_E(u8* const p, u32* const p_pos, const enum CASP_driver_attentive_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_driver_maneuver_sts_E SA_Dec_enum_CASP_driver_maneuver_sts_E(const u8* const p, u32* const p_pos)
{
    enum CASP_driver_maneuver_sts_E value;
    
    value = (enum CASP_driver_maneuver_sts_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_driver_maneuver_sts_E(u8* const p, u32* const p_pos, const enum CASP_driver_maneuver_sts_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_driver_state_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_driver_state_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->displayed_velocity_cmps = Decode_si16(p, p_pos);
    p_value->info_speed_limit_cmps = Decode_u16(p, p_pos);
    p_value->next_speed_limit_cmps = Decode_u16(p, p_pos);
    p_value->acc_set_speed_cmps = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->acc_set_dist_idx = Decode_u8(p, p_pos);
    p_value->driver_mode = Decode_u8(p, p_pos);
    p_value->desired_speed_request = SA_Dec_enum_CASP_desired_speed_request_E(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_driver_state_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_driver_state_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->displayed_velocity_cmps);
    Encode_u16(p, p_pos, p_value->info_speed_limit_cmps);
    Encode_u16(p, p_pos, p_value->next_speed_limit_cmps);
    Encode_u16(p, p_pos, p_value->acc_set_speed_cmps);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_u8(p, p_pos, p_value->acc_set_dist_idx);
    Encode_u8(p, p_pos, p_value->driver_mode);
    SA_Enc_enum_CASP_desired_speed_request_E(p, p_pos, p_value->desired_speed_request);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_drsm_driver_state_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_drsm_driver_state_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->driver_maneuver_sts = SA_Dec_enum_CASP_driver_maneuver_sts_E(p, p_pos);
    p_value->maneuver_type = SA_Dec_enum_CASP_drsm_maneuver_type_E(p, p_pos);
    p_value->relevant_side = SA_Dec_enum_CASP_relevant_maneuver_side_E(p, p_pos);
    p_value->driver_attentive_status = SA_Dec_enum_CASP_driver_attentive_status_E(p, p_pos);
    p_value->dms_cancel_reason = SA_Dec_enum_CASP_dms_cancel_reason_E(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_drsm_driver_state_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_drsm_driver_state_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    SA_Enc_enum_CASP_driver_maneuver_sts_E(p, p_pos, p_value->driver_maneuver_sts);
    SA_Enc_enum_CASP_drsm_maneuver_type_E(p, p_pos, p_value->maneuver_type);
    SA_Enc_enum_CASP_relevant_maneuver_side_E(p, p_pos, p_value->relevant_side);
    SA_Enc_enum_CASP_driver_attentive_status_E(p, p_pos, p_value->driver_attentive_status);
    SA_Enc_enum_CASP_dms_cancel_reason_E(p, p_pos, p_value->dms_cancel_reason);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_drsm_maneuver_type_E SA_Dec_enum_CASP_drsm_maneuver_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_drsm_maneuver_type_E value;
    
    value = (enum CASP_drsm_maneuver_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_drsm_maneuver_type_E(u8* const p, u32* const p_pos, const enum CASP_drsm_maneuver_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_eyes_on_road_sts_E SA_Dec_enum_CASP_eyes_on_road_sts_E(const u8* const p, u32* const p_pos)
{
    enum CASP_eyes_on_road_sts_E value;
    
    value = (enum CASP_eyes_on_road_sts_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_eyes_on_road_sts_E(u8* const p, u32* const p_pos, const enum CASP_eyes_on_road_sts_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_occupant_consciousness_lvl_E SA_Dec_enum_CASP_occupant_consciousness_lvl_E(const u8* const p, u32* const p_pos)
{
    enum CASP_occupant_consciousness_lvl_E value;
    
    value = (enum CASP_occupant_consciousness_lvl_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_occupant_consciousness_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_consciousness_lvl_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_occupant_distraction_lvl_E SA_Dec_enum_CASP_occupant_distraction_lvl_E(const u8* const p, u32* const p_pos)
{
    enum CASP_occupant_distraction_lvl_E value;
    
    value = (enum CASP_occupant_distraction_lvl_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_occupant_distraction_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_distraction_lvl_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_occupant_drowsy_lvl_E SA_Dec_enum_CASP_occupant_drowsy_lvl_E(const u8* const p, u32* const p_pos)
{
    enum CASP_occupant_drowsy_lvl_E value;
    
    value = (enum CASP_occupant_drowsy_lvl_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_occupant_drowsy_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_drowsy_lvl_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_occupant_fatigue_lvl_E SA_Dec_enum_CASP_occupant_fatigue_lvl_E(const u8* const p, u32* const p_pos)
{
    enum CASP_occupant_fatigue_lvl_E value;
    
    value = (enum CASP_occupant_fatigue_lvl_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_occupant_fatigue_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_fatigue_lvl_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_relevant_maneuver_side_E SA_Dec_enum_CASP_relevant_maneuver_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_relevant_maneuver_side_E value;
    
    value = (enum CASP_relevant_maneuver_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_relevant_maneuver_side_E(u8* const p, u32* const p_pos, const enum CASP_relevant_maneuver_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}


/* Encode function for CASP_acc_speed_distance_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_speed_distance_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_speed_distance_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ACC_SPEED_DISTANCE_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ACC_SPEED_DISTANCE_INFO_S.version );
        if(SERL_ADS_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_acc_speed_distance_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ACC_SPEED_DISTANCE_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_acc_speed_distance_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_speed_distance_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_speed_distance_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ACC_SPEED_DISTANCE_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_acc_speed_distance_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_driver_state_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_DRIVER_STATE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_DRIVER_STATE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_DRIVER_STATE_S.version );
        if(SERL_ADS_CASP_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_driver_state_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_DRIVER_STATE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_driver_state_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_DRIVER_STATE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_driver_state_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_drsm_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_drsm_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_drsm_driver_state_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_DRSM_DRIVER_STATE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_DRSM_DRIVER_STATE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_DRSM_DRIVER_STATE_S.version );
        if(SERL_ADS_CASP_DRSM_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_drsm_driver_state_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_DRSM_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_DRSM_DRIVER_STATE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_drsm_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_drsm_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_drsm_driver_state_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_DRSM_DRIVER_STATE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_drsm_driver_state_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_dms_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_dms_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_dms_driver_state_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_DMS_DRIVER_STATE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_DMS_DRIVER_STATE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_DMS_DRIVER_STATE_S.version );
        if(SERL_ADS_CASP_DMS_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_dms_driver_state_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_DMS_DRIVER_STATE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_DMS_DRIVER_STATE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_dms_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_dms_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_dms_driver_state_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_DMS_DRIVER_STATE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_dms_driver_state_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

