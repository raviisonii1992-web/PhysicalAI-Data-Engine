#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_ego.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_mtlifloat_types.h"


enum CASP_dr_dir_E SA_Dec_enum_CASP_dr_dir_E(const u8* const p, u32* const p_pos)
{
    enum CASP_dr_dir_E value;
    
    value = (enum CASP_dr_dir_E) Decode_si8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_dr_dir_E(u8* const p, u32* const p_pos, const enum CASP_dr_dir_E value)
{
    Encode_si8(p, p_pos, (si8)value);
}

void SA_Dec_struct_CASP_ego_path_gen_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_ego_path_gen_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynom);
    p_value->current_curvature_1m = Decode_f32(p, p_pos);
    p_value->predicted_curvature_1m = Decode_f32(p, p_pos);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->max_x_dist_m = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_ego_path_gen_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_ego_path_gen_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynom);
    Encode_f32(p, p_pos, p_value->current_curvature_1m);
    Encode_f32(p, p_pos, p_value->predicted_curvature_1m);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->max_x_dist_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_friction_source_status_E SA_Dec_enum_CASP_friction_source_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_friction_source_status_E value;
    
    value = (enum CASP_friction_source_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_friction_source_status_E(u8* const p, u32* const p_pos, const enum CASP_friction_source_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_hands_off_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_hands_off_info_S* const p_value)
{
    SA_Dec_struct_CASP_online_calibration_status_S(p, p_pos, &p_value->online_calib_status);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->hands_off_time_10th_s = Decode_u16(p, p_pos);
    p_value->hands_off_time_internal_10th_s = Decode_u16(p, p_pos);
    p_value->hands_off_time_nn_10th_s = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_hands_off_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_hands_off_info_S* const p_value)
{
    SA_Enc_struct_CASP_online_calibration_status_S(p, p_pos, &p_value->online_calib_status);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->hands_off_time_10th_s);
    Encode_u16(p, p_pos, p_value->hands_off_time_internal_10th_s);
    Encode_u16(p, p_pos, p_value->hands_off_time_nn_10th_s);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_host_state_base_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_host_state_base_S* const p_value)
{
    p_value->yaw_rate_degps = Decode_f32(p, p_pos);
    p_value->yaw_rate_offset_degps = Decode_f32(p, p_pos);
    p_value->velocity_long_mps = Decode_f32(p, p_pos);
    p_value->velocity_lat_mps = Decode_f32(p, p_pos);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->steer_wheel_angle_ddeg = Decode_si16(p, p_pos);
    p_value->steer_wheel_angle_offset_ddeg = Decode_si16(p, p_pos);
    p_value->steer_wheel_angle_vel_ddegps = Decode_si16(p, p_pos);
    p_value->steer_wheel_torque_mnm = Decode_si16(p, p_pos);
    p_value->acceleration_long_mmpss = Decode_si16(p, p_pos);
    p_value->acceleration_lat_mmpss = Decode_si16(p, p_pos);
    p_value->hands_off_time_10th_s = Decode_u16(p, p_pos);
    p_value->hands_off_time_internal_10th_s = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->driving_direction = SA_Dec_enum_CASP_dr_dir_E(p, p_pos);
    p_value->blinker_info = SA_Dec_enum_CASP_blinker_info_E(p, p_pos);
    p_value->standstill = Decode_bool_T(p, p_pos);
    p_value->odometrie_valid = Decode_bool_T(p, p_pos);
    p_value->steer_wheel_offset_abnormal = Decode_bool_T(p, p_pos);
    p_value->yaw_rate_abnormal = Decode_bool_T(p, p_pos);
    p_value->yaw_rate_offset_abnormal = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_host_state_base_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_host_state_base_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->yaw_rate_degps);
    Encode_f32(p, p_pos, p_value->yaw_rate_offset_degps);
    Encode_f32(p, p_pos, p_value->velocity_long_mps);
    Encode_f32(p, p_pos, p_value->velocity_lat_mps);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->steer_wheel_angle_ddeg);
    Encode_si16(p, p_pos, p_value->steer_wheel_angle_offset_ddeg);
    Encode_si16(p, p_pos, p_value->steer_wheel_angle_vel_ddegps);
    Encode_si16(p, p_pos, p_value->steer_wheel_torque_mnm);
    Encode_si16(p, p_pos, p_value->acceleration_long_mmpss);
    Encode_si16(p, p_pos, p_value->acceleration_lat_mmpss);
    Encode_u16(p, p_pos, p_value->hands_off_time_10th_s);
    Encode_u16(p, p_pos, p_value->hands_off_time_internal_10th_s);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_dr_dir_E(p, p_pos, p_value->driving_direction);
    SA_Enc_enum_CASP_blinker_info_E(p, p_pos, p_value->blinker_info);
    Encode_bool_T(p, p_pos, p_value->standstill);
    Encode_bool_T(p, p_pos, p_value->odometrie_valid);
    Encode_bool_T(p, p_pos, p_value->steer_wheel_offset_abnormal);
    Encode_bool_T(p, p_pos, p_value->yaw_rate_abnormal);
    Encode_bool_T(p, p_pos, p_value->yaw_rate_offset_abnormal);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_online_calibration_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_online_calibration_status_S* const p_value)
{
    p_value->corrected_torque = Decode_f32(p, p_pos);
    p_value->friction_source_status = SA_Dec_enum_CASP_friction_source_status_E(p, p_pos);
    p_value->is_online_hands_on = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_online_calibration_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_online_calibration_status_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->corrected_torque);
    SA_Enc_enum_CASP_friction_source_status_E(p, p_pos, p_value->friction_source_status);
    Encode_bool_T(p, p_pos, p_value->is_online_hands_on);
}

void SA_Dec_struct_CASP_road_angle_estimation_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_angle_estimation_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->estimated_gradient_100thperc = Decode_si16(p, p_pos);
    p_value->estimated_banking_mrad = Decode_si16(p, p_pos);
    p_value->acceleration_long_filtered_mmpss = Decode_si16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->estimated_gradient_valid = Decode_bool_T(p, p_pos);
    p_value->estimated_banking_valid = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_road_angle_estimation_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_angle_estimation_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->estimated_gradient_100thperc);
    Encode_si16(p, p_pos, p_value->estimated_banking_mrad);
    Encode_si16(p, p_pos, p_value->acceleration_long_filtered_mmpss);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->estimated_gradient_valid);
    Encode_bool_T(p, p_pos, p_value->estimated_banking_valid);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_road_load_estimation_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_load_estimation_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->coast_acceleration_mmpss = Decode_si16(p, p_pos);
    p_value->pwt_brake_acceleration_mmpss = Decode_si16(p, p_pos);
    p_value->estimated_vehicle_mass_kg = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_road_load_estimation_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_load_estimation_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_si16(p, p_pos, p_value->coast_acceleration_mmpss);
    Encode_si16(p, p_pos, p_value->pwt_brake_acceleration_mmpss);
    Encode_u16(p, p_pos, p_value->estimated_vehicle_mass_kg);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}


/* Encode function for CASP_ego_path_gen_S */
u32 SERL_ADS_EncodeStruct_CASP_ego_path_gen_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ego_path_gen_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_EGO_PATH_GEN_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_EGO_PATH_GEN_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_EGO_PATH_GEN_S.version );
        if(SERL_ADS_CASP_EGO_PATH_GEN_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_ego_path_gen_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_EGO_PATH_GEN_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_EGO_PATH_GEN_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_ego_path_gen_S */
u32 SERL_ADS_DecodeStruct_CASP_ego_path_gen_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ego_path_gen_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_EGO_PATH_GEN_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_ego_path_gen_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_host_state_base_S */
u32 SERL_ADS_EncodeStruct_CASP_host_state_base_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_host_state_base_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_HOST_STATE_BASE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_HOST_STATE_BASE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_HOST_STATE_BASE_S.version );
        if(SERL_ADS_CASP_HOST_STATE_BASE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_host_state_base_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_HOST_STATE_BASE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_HOST_STATE_BASE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_host_state_base_S */
u32 SERL_ADS_DecodeStruct_CASP_host_state_base_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_host_state_base_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_HOST_STATE_BASE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_host_state_base_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_hands_off_info_S */
u32 SERL_ADS_EncodeStruct_CASP_hands_off_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_hands_off_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_HANDS_OFF_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_HANDS_OFF_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_HANDS_OFF_INFO_S.version );
        if(SERL_ADS_CASP_HANDS_OFF_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_hands_off_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_HANDS_OFF_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_HANDS_OFF_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_hands_off_info_S */
u32 SERL_ADS_DecodeStruct_CASP_hands_off_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_hands_off_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_HANDS_OFF_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_hands_off_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_road_load_estimation_S */
u32 SERL_ADS_EncodeStruct_CASP_road_load_estimation_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_load_estimation_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROAD_LOAD_ESTIMATION_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_LOAD_ESTIMATION_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_LOAD_ESTIMATION_S.version );
        if(SERL_ADS_CASP_ROAD_LOAD_ESTIMATION_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_road_load_estimation_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROAD_LOAD_ESTIMATION_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROAD_LOAD_ESTIMATION_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_road_load_estimation_S */
u32 SERL_ADS_DecodeStruct_CASP_road_load_estimation_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_load_estimation_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROAD_LOAD_ESTIMATION_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_road_load_estimation_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_road_angle_estimation_S */
u32 SERL_ADS_EncodeStruct_CASP_road_angle_estimation_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_angle_estimation_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_ANGLE_ESTIMATION_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_ANGLE_ESTIMATION_S.version );
        if(SERL_ADS_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_road_angle_estimation_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROAD_ANGLE_ESTIMATION_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_road_angle_estimation_S */
u32 SERL_ADS_DecodeStruct_CASP_road_angle_estimation_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_angle_estimation_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROAD_ANGLE_ESTIMATION_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_road_angle_estimation_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

