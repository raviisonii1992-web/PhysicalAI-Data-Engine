#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_eful_dbg.h"



void SA_Dec_struct_EFUL_dbg_data_S(
    const u8* const p,
    u32* const p_pos,
    struct EFUL_dbg_data_S* const p_value)
{
    p_value->ess_switch_on = Decode_bool_T(p, p_pos);
    p_value->ess_on = Decode_bool_T(p, p_pos);
    p_value->ess_active = Decode_bool_T(p, p_pos);
    p_value->speed_range_flag = Decode_bool_T(p, p_pos);
    p_value->lane_width_flag = Decode_bool_T(p, p_pos);
    p_value->lateral_acceleration_valid = Decode_bool_T(p, p_pos);
    p_value->driver_overrule_flag = Decode_bool_T(p, p_pos);
    p_value->driver_ovrl_str = Decode_bool_T(p, p_pos);
    p_value->driver_ovrl_gas_pedal = Decode_bool_T(p, p_pos);
    p_value->driver_ovrl_braking_pressed = Decode_bool_T(p, p_pos);
    p_value->maneuver_completed = Decode_bool_T(p, p_pos);
    p_value->inhibit_flag = Decode_bool_T(p, p_pos);
    p_value->vehicle_sensor_fail_condition = Decode_bool_T(p, p_pos);
    p_value->driving_direction_invalid = Decode_bool_T(p, p_pos);
    p_value->hands_off_flag = Decode_bool_T(p, p_pos);
    p_value->ess_scenario_valid = Decode_bool_T(p, p_pos);
    p_value->pot_coll_detected_adj_lane = Decode_bool_T(p, p_pos);
    p_value->coll_target_change = Decode_bool_T(p, p_pos);
    p_value->adjacent_lane_invalid = Decode_bool_T(p, p_pos);
    p_value->max_procedure_time_over = Decode_bool_T(p, p_pos);
    p_value->coll_target_lost_flag = Decode_bool_T(p, p_pos);
    p_value->is_return_path_allowed = Decode_bool_T(p, p_pos);
    p_value->is_wait_time_exceeded = Decode_bool_T(p, p_pos);
    p_value->fail_flag = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_EFUL_dbg_data_S(
    u8* const p,
    u32* const p_pos,
    const struct EFUL_dbg_data_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->ess_switch_on);
    Encode_bool_T(p, p_pos, p_value->ess_on);
    Encode_bool_T(p, p_pos, p_value->ess_active);
    Encode_bool_T(p, p_pos, p_value->speed_range_flag);
    Encode_bool_T(p, p_pos, p_value->lane_width_flag);
    Encode_bool_T(p, p_pos, p_value->lateral_acceleration_valid);
    Encode_bool_T(p, p_pos, p_value->driver_overrule_flag);
    Encode_bool_T(p, p_pos, p_value->driver_ovrl_str);
    Encode_bool_T(p, p_pos, p_value->driver_ovrl_gas_pedal);
    Encode_bool_T(p, p_pos, p_value->driver_ovrl_braking_pressed);
    Encode_bool_T(p, p_pos, p_value->maneuver_completed);
    Encode_bool_T(p, p_pos, p_value->inhibit_flag);
    Encode_bool_T(p, p_pos, p_value->vehicle_sensor_fail_condition);
    Encode_bool_T(p, p_pos, p_value->driving_direction_invalid);
    Encode_bool_T(p, p_pos, p_value->hands_off_flag);
    Encode_bool_T(p, p_pos, p_value->ess_scenario_valid);
    Encode_bool_T(p, p_pos, p_value->pot_coll_detected_adj_lane);
    Encode_bool_T(p, p_pos, p_value->coll_target_change);
    Encode_bool_T(p, p_pos, p_value->adjacent_lane_invalid);
    Encode_bool_T(p, p_pos, p_value->max_procedure_time_over);
    Encode_bool_T(p, p_pos, p_value->coll_target_lost_flag);
    Encode_bool_T(p, p_pos, p_value->is_return_path_allowed);
    Encode_bool_T(p, p_pos, p_value->is_wait_time_exceeded);
    Encode_bool_T(p, p_pos, p_value->fail_flag);
}


/* Encode function for EFUL_dbg_data_S */
u32 SERL_ADS_EncodeStruct_EFUL_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct EFUL_dbg_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_EFUL_DBG_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_EFUL_DBG_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_EFUL_DBG_DATA_S.version );
        if(SERL_ADS_EFUL_DBG_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_EFUL_dbg_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_EFUL_DBG_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_EFUL_DBG_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for EFUL_dbg_data_S */
u32 SERL_ADS_DecodeStruct_EFUL_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct EFUL_dbg_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_EFUL_DBG_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_EFUL_dbg_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

