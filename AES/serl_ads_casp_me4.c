#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_me4.h"



enum CASP_me4_cipv_free_space_stat_E SA_Dec_enum_CASP_me4_cipv_free_space_stat_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_cipv_free_space_stat_E value;
    
    value = (enum CASP_me4_cipv_free_space_stat_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_cipv_free_space_stat_E(u8* const p, u32* const p_pos, const enum CASP_me4_cipv_free_space_stat_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_me4_cipv_lost_status_E SA_Dec_enum_CASP_me4_cipv_lost_status_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_cipv_lost_status_E value;
    
    value = (enum CASP_me4_cipv_lost_status_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_cipv_lost_status_E(u8* const p, u32* const p_pos, const enum CASP_me4_cipv_lost_status_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_me4_co_driving_side_E SA_Dec_enum_CASP_me4_co_driving_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_co_driving_side_E value;
    
    value = (enum CASP_me4_co_driving_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_co_driving_side_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_driving_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_me4_co_failsafe_code_E SA_Dec_enum_CASP_me4_co_failsafe_code_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_co_failsafe_code_E value;
    
    value = (enum CASP_me4_co_failsafe_code_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_co_failsafe_code_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_failsafe_code_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_me4_co_region_code_E SA_Dec_enum_CASP_me4_co_region_code_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_co_region_code_E value;
    
    value = (enum CASP_me4_co_region_code_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_co_region_code_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_region_code_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_me4_co_road_type_E SA_Dec_enum_CASP_me4_co_road_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_co_road_type_E value;
    
    value = (enum CASP_me4_co_road_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_co_road_type_E(u8* const p, u32* const p_pos, const enum CASP_me4_co_road_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_me4_common_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_common_info_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->road_type = SA_Dec_enum_CASP_me4_co_road_type_E(p, p_pos);
    p_value->region_code = SA_Dec_enum_CASP_me4_co_region_code_E(p, p_pos);
    p_value->driving_side = SA_Dec_enum_CASP_me4_co_driving_side_E(p, p_pos);
    p_value->is_highspeed_road = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_me4_common_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_common_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_me4_co_road_type_E(p, p_pos, p_value->road_type);
    SA_Enc_enum_CASP_me4_co_region_code_E(p, p_pos, p_value->region_code);
    SA_Enc_enum_CASP_me4_co_driving_side_E(p, p_pos, p_value->driving_side);
    Encode_bool_T(p, p_pos, p_value->is_highspeed_road);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_me4_constr_area_loc_E SA_Dec_enum_CASP_me4_constr_area_loc_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_constr_area_loc_E value;
    
    value = (enum CASP_me4_constr_area_loc_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_constr_area_loc_E(u8* const p, u32* const p_pos, const enum CASP_me4_constr_area_loc_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_me4_ext_object_info_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_ext_object_info_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)20;++i_dim1)
    {
        SA_Dec_struct_CASP_me4_extended_object_info_S(p, p_pos, &p_value->object_infos[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->element_count = Decode_u16(p, p_pos);
    p_value->id_cipv = Decode_u8(p, p_pos);
    p_value->number_of_video_obje = Decode_u8(p, p_pos);
    p_value->number_of_video_vehicles = Decode_u8(p, p_pos);
    p_value->sync_frame_index = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->has_cut_lane = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->cipv_free_space = SA_Dec_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos);
    p_value->cipv_lost = SA_Dec_enum_CASP_me4_cipv_lost_status_E(p, p_pos);
}

void SA_Enc_struct_CASP_me4_ext_object_info_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_ext_object_info_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)20;++i_dim1)
    {
        SA_Enc_struct_CASP_me4_extended_object_info_S(p, p_pos, &p_value->object_infos[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->element_count);
    Encode_u8(p, p_pos, p_value->id_cipv);
    Encode_u8(p, p_pos, p_value->number_of_video_obje);
    Encode_u8(p, p_pos, p_value->number_of_video_vehicles);
    Encode_u8(p, p_pos, p_value->sync_frame_index);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->has_cut_lane);
    Encode_bool_T(p, p_pos, p_value->valid);
    SA_Enc_enum_CASP_me4_cipv_free_space_stat_E(p, p_pos, p_value->cipv_free_space);
    SA_Enc_enum_CASP_me4_cipv_lost_status_E(p, p_pos, p_value->cipv_lost);
}

void SA_Dec_struct_CASP_me4_extended_object_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_extended_object_info_S* const p_value)
{
    SA_Dec_struct_CASP_me4_measuring_status_S(p, p_pos, &p_value->measuring_status);
    p_value->obj_dist_to_ego_lane_cm = Decode_si16(p, p_pos);
    p_value->object_id = Decode_u8(p, p_pos);
    p_value->left_angle_predicted = Decode_bool_T(p, p_pos);
    p_value->right_angle_predicted = Decode_bool_T(p, p_pos);
    p_value->turn_indicator_left = Decode_bool_T(p, p_pos);
    p_value->turn_indicator_right = Decode_bool_T(p, p_pos);
    p_value->brake_light_flag = Decode_bool_T(p, p_pos);
    p_value->motion_category = SA_Dec_enum_CASP_me4_motion_cat_E(p, p_pos);
    p_value->lane_assignment = SA_Dec_enum_CASP_me4_lane_assignment_E(p, p_pos);
}

void SA_Enc_struct_CASP_me4_extended_object_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_extended_object_info_S* const p_value)
{
    SA_Enc_struct_CASP_me4_measuring_status_S(p, p_pos, &p_value->measuring_status);
    Encode_si16(p, p_pos, p_value->obj_dist_to_ego_lane_cm);
    Encode_u8(p, p_pos, p_value->object_id);
    Encode_bool_T(p, p_pos, p_value->left_angle_predicted);
    Encode_bool_T(p, p_pos, p_value->right_angle_predicted);
    Encode_bool_T(p, p_pos, p_value->turn_indicator_left);
    Encode_bool_T(p, p_pos, p_value->turn_indicator_right);
    Encode_bool_T(p, p_pos, p_value->brake_light_flag);
    SA_Enc_enum_CASP_me4_motion_cat_E(p, p_pos, p_value->motion_category);
    SA_Enc_enum_CASP_me4_lane_assignment_E(p, p_pos, p_value->lane_assignment);
}

void SA_Dec_struct_CASP_me4_failsafe_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_failsafe_S* const p_value)
{
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->fs_blurred_image = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_low_sun = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_rain = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_fog = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_sun_ray = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_splashes = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_partial_blockage = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_full_blockage = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_frozen_windshield = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_out_of_focus = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_out_of_calib = SA_Dec_enum_CASP_me4_co_failsafe_code_E(p, p_pos);
    p_value->fs_tsr_out_of_calib = Decode_bool_T(p, p_pos);
    p_value->fs_tsr_out_of_calib_aeb = Decode_bool_T(p, p_pos);
    p_value->fs_tsr_out_of_calib_yaw = Decode_bool_T(p, p_pos);
    p_value->fs_tsr_out_of_calib_horizon = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_me4_failsafe_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_failsafe_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_blurred_image);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_low_sun);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_rain);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_fog);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_sun_ray);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_splashes);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_partial_blockage);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_full_blockage);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_frozen_windshield);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_out_of_focus);
    SA_Enc_enum_CASP_me4_co_failsafe_code_E(p, p_pos, p_value->fs_out_of_calib);
    Encode_bool_T(p, p_pos, p_value->fs_tsr_out_of_calib);
    Encode_bool_T(p, p_pos, p_value->fs_tsr_out_of_calib_aeb);
    Encode_bool_T(p, p_pos, p_value->fs_tsr_out_of_calib_yaw);
    Encode_bool_T(p, p_pos, p_value->fs_tsr_out_of_calib_horizon);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_me4_lane_assignment_E SA_Dec_enum_CASP_me4_lane_assignment_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_lane_assignment_E value;
    
    value = (enum CASP_me4_lane_assignment_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_lane_assignment_E(u8* const p, u32* const p_pos, const enum CASP_me4_lane_assignment_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_me4_measuring_status_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_measuring_status_S* const p_value)
{
    p_value->is_new = Decode_bool_T(p, p_pos);
    p_value->is_measured = Decode_bool_T(p, p_pos);
    p_value->is_valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_me4_measuring_status_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_measuring_status_S* const p_value)
{
    Encode_bool_T(p, p_pos, p_value->is_new);
    Encode_bool_T(p, p_pos, p_value->is_measured);
    Encode_bool_T(p, p_pos, p_value->is_valid);
}

enum CASP_me4_motion_cat_E SA_Dec_enum_CASP_me4_motion_cat_E(const u8* const p, u32* const p_pos)
{
    enum CASP_me4_motion_cat_E value;
    
    value = (enum CASP_me4_motion_cat_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_me4_motion_cat_E(u8* const p, u32* const p_pos, const enum CASP_me4_motion_cat_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_me4_traffic_sign_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_traffic_sign_S* const p_value)
{
    p_value->pos_x = Decode_f32(p, p_pos);
    p_value->pos_y = Decode_f32(p, p_pos);
    p_value->sign_type = Decode_u16(p, p_pos);
    p_value->sign_type_sub = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_me4_traffic_sign_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_traffic_sign_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->pos_x);
    Encode_f32(p, p_pos, p_value->pos_y);
    Encode_u16(p, p_pos, p_value->sign_type);
    Encode_u8(p, p_pos, p_value->sign_type_sub);
}

void SA_Dec_struct_CASP_me4_traffic_sign_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_me4_traffic_sign_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Dec_struct_CASP_me4_traffic_sign_S(p, p_pos, &p_value->signs[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->element_count = Decode_u16(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
    p_value->tsr_enable = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_me4_traffic_sign_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_me4_traffic_sign_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Enc_struct_CASP_me4_traffic_sign_S(p, p_pos, &p_value->signs[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->element_count);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
    Encode_bool_T(p, p_pos, p_value->tsr_enable);
}


/* Encode function for CASP_me4_ext_object_info_list_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_ext_object_info_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_ext_object_info_list_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ME4_EXT_OBJECT_INFO_LIST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ME4_EXT_OBJECT_INFO_LIST_S.version );
        if(SERL_ADS_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_me4_ext_object_info_list_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ME4_EXT_OBJECT_INFO_LIST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_me4_ext_object_info_list_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_ext_object_info_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_ext_object_info_list_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ME4_EXT_OBJECT_INFO_LIST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_me4_ext_object_info_list_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_me4_traffic_sign_list_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_traffic_sign_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_traffic_sign_list_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ME4_TRAFFIC_SIGN_LIST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ME4_TRAFFIC_SIGN_LIST_S.version );
        if(SERL_ADS_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_me4_traffic_sign_list_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ME4_TRAFFIC_SIGN_LIST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_me4_traffic_sign_list_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_traffic_sign_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_traffic_sign_list_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ME4_TRAFFIC_SIGN_LIST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_me4_traffic_sign_list_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_me4_common_info_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_common_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_common_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ME4_COMMON_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ME4_COMMON_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ME4_COMMON_INFO_S.version );
        if(SERL_ADS_CASP_ME4_COMMON_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_me4_common_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ME4_COMMON_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ME4_COMMON_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_me4_common_info_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_common_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_common_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ME4_COMMON_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_me4_common_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_me4_failsafe_S */
u32 SERL_ADS_EncodeStruct_CASP_me4_failsafe_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_me4_failsafe_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ME4_FAILSAFE_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ME4_FAILSAFE_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ME4_FAILSAFE_S.version );
        if(SERL_ADS_CASP_ME4_FAILSAFE_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_me4_failsafe_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ME4_FAILSAFE_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ME4_FAILSAFE_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_me4_failsafe_S */
u32 SERL_ADS_DecodeStruct_CASP_me4_failsafe_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_me4_failsafe_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ME4_FAILSAFE_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_me4_failsafe_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

