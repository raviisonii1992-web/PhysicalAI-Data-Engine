#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_ema.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_gen.h"
#include "serl_ads_casp_lne.h"
#include "serl_ads_gl2dfloat_types.h"


enum CASP_lanes_opposite_dir_E SA_Dec_enum_CASP_lanes_opposite_dir_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lanes_opposite_dir_E value;
    
    value = (enum CASP_lanes_opposite_dir_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lanes_opposite_dir_E(u8* const p, u32* const p_pos, const enum CASP_lanes_opposite_dir_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_map_gps_position_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_map_gps_position_S* const p_value)
{
    p_value->longitude = Decode_f32(p, p_pos);
    p_value->latitude = Decode_f32(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_map_gps_position_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_map_gps_position_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->longitude);
    Encode_f32(p, p_pos, p_value->latitude);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_map_horizon_country_E SA_Dec_enum_CASP_map_horizon_country_E(const u8* const p, u32* const p_pos)
{
    enum CASP_map_horizon_country_E value;
    
    value = (enum CASP_map_horizon_country_E) Decode_u16(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_map_horizon_country_E(u8* const p, u32* const p_pos, const enum CASP_map_horizon_country_E value)
{
    Encode_u16(p, p_pos, (u16)value);
}

void SA_Dec_struct_CASP_map_horizon_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_map_horizon_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Dec_struct_CASP_trafficsign_info_S(p, p_pos, &p_value->traffic_signs_data[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        SA_Dec_struct_CASP_speed_limit_info_S(p, p_pos, &p_value->speed_limit_data[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_stub_info_S(p, p_pos, &p_value->stubs[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Dec_struct_CASP_segment_info_S(p, p_pos, &p_value->road_segments[i_dim1]);
    }
    SA_Dec_struct_CASP_map_gps_position_S(p, p_pos, &p_value->gps_position);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        SA_Dec_struct_CASP_curve_S(p, p_pos, &p_value->curves_ahead[i_dim1]);
    }
    SA_Dec_struct_CASP_curve_S(p, p_pos, &p_value->curve_roundabout);
    SA_Dec_struct_CASP_map_metadata_S(p, p_pos, &p_value->map_metadata);
    SA_Dec_struct_CASP_road_waypoints_S(p, p_pos, &p_value->road_waypoints);
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Dec_struct_CASP_map_horizon_lane_seg_S(p, p_pos, &p_value->lanes_segments[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->timestamp_position_us = Decode_u32(p, p_pos);
    p_value->distance_traveled_cm = Decode_si16(p, p_pos);
    p_value->opposite_lanes = SA_Dec_enum_CASP_lanes_opposite_dir_E(p, p_pos);
    p_value->traffic_signs_count = Decode_u8(p, p_pos);
    p_value->speed_limits_count = Decode_u8(p, p_pos);
    p_value->stubs_count = Decode_u8(p, p_pos);
    p_value->road_segments_count = Decode_u8(p, p_pos);
    p_value->lanes_segments_count = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->road_class = SA_Dec_enum_CASP_road_classification_E(p, p_pos);
    p_value->road_type = SA_Dec_enum_CASP_map_hor_road_type_E(p, p_pos);
    p_value->current_country = SA_Dec_enum_CASP_map_horizon_country_E(p, p_pos);
    p_value->reset_flag = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_map_horizon_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_map_horizon_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Enc_struct_CASP_trafficsign_info_S(p, p_pos, &p_value->traffic_signs_data[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        SA_Enc_struct_CASP_speed_limit_info_S(p, p_pos, &p_value->speed_limit_data[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_stub_info_S(p, p_pos, &p_value->stubs[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)10;++i_dim1)
    {
        SA_Enc_struct_CASP_segment_info_S(p, p_pos, &p_value->road_segments[i_dim1]);
    }
    SA_Enc_struct_CASP_map_gps_position_S(p, p_pos, &p_value->gps_position);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        SA_Enc_struct_CASP_curve_S(p, p_pos, &p_value->curves_ahead[i_dim1]);
    }
    SA_Enc_struct_CASP_curve_S(p, p_pos, &p_value->curve_roundabout);
    SA_Enc_struct_CASP_map_metadata_S(p, p_pos, &p_value->map_metadata);
    SA_Enc_struct_CASP_road_waypoints_S(p, p_pos, &p_value->road_waypoints);
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Enc_struct_CASP_map_horizon_lane_seg_S(p, p_pos, &p_value->lanes_segments[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u32(p, p_pos, p_value->timestamp_position_us);
    Encode_si16(p, p_pos, p_value->distance_traveled_cm);
    SA_Enc_enum_CASP_lanes_opposite_dir_E(p, p_pos, p_value->opposite_lanes);
    Encode_u8(p, p_pos, p_value->traffic_signs_count);
    Encode_u8(p, p_pos, p_value->speed_limits_count);
    Encode_u8(p, p_pos, p_value->stubs_count);
    Encode_u8(p, p_pos, p_value->road_segments_count);
    Encode_u8(p, p_pos, p_value->lanes_segments_count);
    Encode_u8(p, p_pos, p_value->update_count);
    SA_Enc_enum_CASP_road_classification_E(p, p_pos, p_value->road_class);
    SA_Enc_enum_CASP_map_hor_road_type_E(p, p_pos, p_value->road_type);
    SA_Enc_enum_CASP_map_horizon_country_E(p, p_pos, p_value->current_country);
    Encode_bool_T(p, p_pos, p_value->reset_flag);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_map_horizon_lane_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_map_horizon_lane_S* const p_value)
{
    p_value->first_pred = Decode_u8(p, p_pos);
    p_value->last_pred = Decode_u8(p, p_pos);
    p_value->prio_pred = Decode_u8(p, p_pos);
    p_value->arrow_marking = Decode_u8(p, p_pos);
    p_value->lane_type = SA_Dec_enum_CASP_lane_type_E(p, p_pos);
    p_value->inner_boundary_type = SA_Dec_enum_CASP_boundary_type_E(p, p_pos);
    p_value->yield_indicator = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_map_horizon_lane_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_map_horizon_lane_S* const p_value)
{
    Encode_u8(p, p_pos, p_value->first_pred);
    Encode_u8(p, p_pos, p_value->last_pred);
    Encode_u8(p, p_pos, p_value->prio_pred);
    Encode_u8(p, p_pos, p_value->arrow_marking);
    SA_Enc_enum_CASP_lane_type_E(p, p_pos, p_value->lane_type);
    SA_Enc_enum_CASP_boundary_type_E(p, p_pos, p_value->inner_boundary_type);
    Encode_bool_T(p, p_pos, p_value->yield_indicator);
}

void SA_Dec_struct_CASP_map_horizon_lane_seg_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_map_horizon_lane_seg_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)14;++i_dim1)
    {
        SA_Dec_struct_CASP_map_horizon_lane_S(p, p_pos, &p_value->lanes[i_dim1]);
    }
    p_value->dist_to_start_m = Decode_u16(p, p_pos);
    p_value->dist_to_end_m = Decode_u16(p, p_pos);
    p_value->outer_boundary_type = SA_Dec_enum_CASP_boundary_type_E(p, p_pos);
    p_value->num_lanes = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_map_horizon_lane_seg_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_map_horizon_lane_seg_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)14;++i_dim1)
    {
        SA_Enc_struct_CASP_map_horizon_lane_S(p, p_pos, &p_value->lanes[i_dim1]);
    }
    Encode_u16(p, p_pos, p_value->dist_to_start_m);
    Encode_u16(p, p_pos, p_value->dist_to_end_m);
    SA_Enc_enum_CASP_boundary_type_E(p, p_pos, p_value->outer_boundary_type);
    Encode_u8(p, p_pos, p_value->num_lanes);
}

void SA_Dec_struct_CASP_map_metadata_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_map_metadata_S* const p_value)
{
    p_value->region_code = Decode_u16(p, p_pos);
    p_value->map_version_year = Decode_u16(p, p_pos);
    p_value->map_version_quarter = Decode_u8(p, p_pos);
    p_value->speed_unit = SA_Dec_enum_CASP_speed_unit_E(p, p_pos);
    p_value->driving_side = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_map_metadata_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_map_metadata_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->region_code);
    Encode_u16(p, p_pos, p_value->map_version_year);
    Encode_u8(p, p_pos, p_value->map_version_quarter);
    SA_Enc_enum_CASP_speed_unit_E(p, p_pos, p_value->speed_unit);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->driving_side);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_reconstructor_bool_E SA_Dec_enum_CASP_reconstructor_bool_E(const u8* const p, u32* const p_pos)
{
    enum CASP_reconstructor_bool_E value;
    
    value = (enum CASP_reconstructor_bool_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_reconstructor_bool_E(u8* const p, u32* const p_pos, const enum CASP_reconstructor_bool_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_road_waypoints_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_waypoints_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)25;++i_dim1)
    {
        SA_Dec_struct_GL2D_point_f32_S(p, p_pos, &p_value->waypoints_m[i_dim1]);
    }
    p_value->num_waypoints = Decode_u16(p, p_pos);
}

void SA_Enc_struct_CASP_road_waypoints_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_waypoints_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)25;++i_dim1)
    {
        SA_Enc_struct_GL2D_point_f32_S(p, p_pos, &p_value->waypoints_m[i_dim1]);
    }
    Encode_u16(p, p_pos, p_value->num_waypoints);
}

void SA_Dec_struct_CASP_segment_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_segment_info_S* const p_value)
{
    p_value->start_m = Decode_u16(p, p_pos);
    p_value->end_m = Decode_u16(p, p_pos);
    p_value->form_of_way = SA_Dec_enum_CASP_road_classification_E(p, p_pos);
    p_value->is_calculated_route = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->is_tunnel = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->is_bridge = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->road_type = SA_Dec_enum_CASP_map_hor_road_type_E(p, p_pos);
    p_value->relative_probability = Decode_u8(p, p_pos);
    p_value->no_of_lanes_in_driving_direction = Decode_u8(p, p_pos);
    p_value->no_of_lanes_in_opposite_direction = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_segment_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_segment_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->start_m);
    Encode_u16(p, p_pos, p_value->end_m);
    SA_Enc_enum_CASP_road_classification_E(p, p_pos, p_value->form_of_way);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_calculated_route);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_tunnel);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_bridge);
    SA_Enc_enum_CASP_map_hor_road_type_E(p, p_pos, p_value->road_type);
    Encode_u8(p, p_pos, p_value->relative_probability);
    Encode_u8(p, p_pos, p_value->no_of_lanes_in_driving_direction);
    Encode_u8(p, p_pos, p_value->no_of_lanes_in_opposite_direction);
}

enum CASP_sign_location_E SA_Dec_enum_CASP_sign_location_E(const u8* const p, u32* const p_pos)
{
    enum CASP_sign_location_E value;
    
    value = (enum CASP_sign_location_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_sign_location_E(u8* const p, u32* const p_pos, const enum CASP_sign_location_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_stub_classification_E SA_Dec_enum_CASP_stub_classification_E(const u8* const p, u32* const p_pos)
{
    enum CASP_stub_classification_E value;
    
    value = (enum CASP_stub_classification_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_stub_classification_E(u8* const p, u32* const p_pos, const enum CASP_stub_classification_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_stub_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_stub_info_S* const p_value)
{
    p_value->path_id = Decode_u32(p, p_pos);
    p_value->sub_path_id = Decode_u32(p, p_pos);
    p_value->offset_m = Decode_u16(p, p_pos);
    p_value->turn_angle = Decode_si16(p, p_pos);
    p_value->relative_probability = Decode_u8(p, p_pos);
    p_value->no_of_lanes_in_driving_direction = Decode_u8(p, p_pos);
    p_value->no_of_lanes_in_opposite_direction = Decode_u8(p, p_pos);
    p_value->form_of_way = Decode_u8(p, p_pos);
    p_value->is_complex_intersection = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->is_right_of_way = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->is_calculated_route = SA_Dec_enum_CASP_reconstructor_bool_E(p, p_pos);
    p_value->classification = SA_Dec_enum_CASP_stub_classification_E(p, p_pos);
}

void SA_Enc_struct_CASP_stub_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_stub_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->path_id);
    Encode_u32(p, p_pos, p_value->sub_path_id);
    Encode_u16(p, p_pos, p_value->offset_m);
    Encode_si16(p, p_pos, p_value->turn_angle);
    Encode_u8(p, p_pos, p_value->relative_probability);
    Encode_u8(p, p_pos, p_value->no_of_lanes_in_driving_direction);
    Encode_u8(p, p_pos, p_value->no_of_lanes_in_opposite_direction);
    Encode_u8(p, p_pos, p_value->form_of_way);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_complex_intersection);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_right_of_way);
    SA_Enc_enum_CASP_reconstructor_bool_E(p, p_pos, p_value->is_calculated_route);
    SA_Enc_enum_CASP_stub_classification_E(p, p_pos, p_value->classification);
}

enum CASP_traffic_signs_type_E SA_Dec_enum_CASP_traffic_signs_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_traffic_signs_type_E value;
    
    value = (enum CASP_traffic_signs_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_traffic_signs_type_E(u8* const p, u32* const p_pos, const enum CASP_traffic_signs_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_trafficsign_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_trafficsign_info_S* const p_value)
{
    p_value->offset_m = Decode_u16(p, p_pos);
    p_value->value = Decode_u8(p, p_pos);
    p_value->lane = Decode_u8(p, p_pos);
    p_value->traffic = SA_Dec_enum_CASP_traffic_signs_type_E(p, p_pos);
    p_value->vehicle_specific = SA_Dec_enum_CASP_vehicle_specification_E(p, p_pos);
    p_value->time_specific = SA_Dec_enum_CASP_time_specifcation_E(p, p_pos);
    p_value->condition = SA_Dec_enum_CASP_condition_specifcation_E(p, p_pos);
    p_value->location = SA_Dec_enum_CASP_sign_location_E(p, p_pos);
}

void SA_Enc_struct_CASP_trafficsign_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_trafficsign_info_S* const p_value)
{
    Encode_u16(p, p_pos, p_value->offset_m);
    Encode_u8(p, p_pos, p_value->value);
    Encode_u8(p, p_pos, p_value->lane);
    SA_Enc_enum_CASP_traffic_signs_type_E(p, p_pos, p_value->traffic);
    SA_Enc_enum_CASP_vehicle_specification_E(p, p_pos, p_value->vehicle_specific);
    SA_Enc_enum_CASP_time_specifcation_E(p, p_pos, p_value->time_specific);
    SA_Enc_enum_CASP_condition_specifcation_E(p, p_pos, p_value->condition);
    SA_Enc_enum_CASP_sign_location_E(p, p_pos, p_value->location);
}


/* Encode function for CASP_map_horizon_info_S */
u32 SERL_ADS_EncodeStruct_CASP_map_horizon_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_map_horizon_info_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_MAP_HORIZON_INFO_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_MAP_HORIZON_INFO_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_MAP_HORIZON_INFO_S.version );
        if(SERL_ADS_CASP_MAP_HORIZON_INFO_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_map_horizon_info_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_MAP_HORIZON_INFO_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_MAP_HORIZON_INFO_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_map_horizon_info_S */
u32 SERL_ADS_DecodeStruct_CASP_map_horizon_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_map_horizon_info_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_MAP_HORIZON_INFO_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_map_horizon_info_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

