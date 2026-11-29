#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_casp_lne.h"

/* Adding dependent serializer headers */
#include "serl_ads_casp_ext.h"
#include "serl_ads_casp_gen.h"
#include "serl_ads_casp_me4.h"
#include "serl_ads_mtlifloat_types.h"


enum CASP_adj_lane_type_E SA_Dec_enum_CASP_adj_lane_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_adj_lane_type_E value;
    
    value = (enum CASP_adj_lane_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_adj_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_adj_lane_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_adv_lane_id_E SA_Dec_enum_CASP_adv_lane_id_E(const u8* const p, u32* const p_pos)
{
    enum CASP_adv_lane_id_E value;
    
    value = (enum CASP_adv_lane_id_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_adv_lane_id_E(u8* const p, u32* const p_pos, const enum CASP_adv_lane_id_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_boundary_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_boundary_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    p_value->detect_end_m = Decode_u8(p, p_pos);
    p_value->detect_start_m = Decode_u8(p, p_pos);
    p_value->existence_prob_pcnt = Decode_u8(p, p_pos);
    p_value->unextended_detect_end_m = Decode_u8(p, p_pos);
    p_value->line_width_cm = Decode_u8(p, p_pos);
    p_value->color = SA_Dec_enum_CASP_line_color_E(p, p_pos);
    p_value->func_lane_usability = SA_Dec_enum_CASP_func_lane_usability_E(p, p_pos);
    p_value->origin = SA_Dec_enum_CASP_line_origin_E(p, p_pos);
    p_value->position = SA_Dec_enum_CASP_boundary_position_E(p, p_pos);
    p_value->quality = SA_Dec_enum_CASP_lane_quality_E(p, p_pos);
    p_value->type = SA_Dec_enum_CASP_boundary_type_E(p, p_pos);
}

void SA_Enc_struct_CASP_boundary_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_boundary_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    Encode_u8(p, p_pos, p_value->detect_end_m);
    Encode_u8(p, p_pos, p_value->detect_start_m);
    Encode_u8(p, p_pos, p_value->existence_prob_pcnt);
    Encode_u8(p, p_pos, p_value->unextended_detect_end_m);
    Encode_u8(p, p_pos, p_value->line_width_cm);
    SA_Enc_enum_CASP_line_color_E(p, p_pos, p_value->color);
    SA_Enc_enum_CASP_func_lane_usability_E(p, p_pos, p_value->func_lane_usability);
    SA_Enc_enum_CASP_line_origin_E(p, p_pos, p_value->origin);
    SA_Enc_enum_CASP_boundary_position_E(p, p_pos, p_value->position);
    SA_Enc_enum_CASP_lane_quality_E(p, p_pos, p_value->quality);
    SA_Enc_enum_CASP_boundary_type_E(p, p_pos, p_value->type);
}

enum CASP_boundary_position_E SA_Dec_enum_CASP_boundary_position_E(const u8* const p, u32* const p_pos)
{
    enum CASP_boundary_position_E value;
    
    value = (enum CASP_boundary_position_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_boundary_position_E(u8* const p, u32* const p_pos, const enum CASP_boundary_position_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_boundary_type_E SA_Dec_enum_CASP_boundary_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_boundary_type_E value;
    
    value = (enum CASP_boundary_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_boundary_type_E(u8* const p, u32* const p_pos, const enum CASP_boundary_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_condition_specifcation_E SA_Dec_enum_CASP_condition_specifcation_E(const u8* const p, u32* const p_pos)
{
    enum CASP_condition_specifcation_E value;
    
    value = (enum CASP_condition_specifcation_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_condition_specifcation_E(u8* const p, u32* const p_pos, const enum CASP_condition_specifcation_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_curve_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_curve_S* const p_value)
{
    p_value->curvature = Decode_f32(p, p_pos);
    p_value->curve_start_m = Decode_u16(p, p_pos);
    p_value->curve_end_m = Decode_u16(p, p_pos);
}

void SA_Enc_struct_CASP_curve_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_curve_S* const p_value)
{
    Encode_f32(p, p_pos, p_value->curvature);
    Encode_u16(p, p_pos, p_value->curve_start_m);
    Encode_u16(p, p_pos, p_value->curve_end_m);
}

enum CASP_faster_lane_side_E SA_Dec_enum_CASP_faster_lane_side_E(const u8* const p, u32* const p_pos)
{
    enum CASP_faster_lane_side_E value;
    
    value = (enum CASP_faster_lane_side_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_faster_lane_side_E(u8* const p, u32* const p_pos, const enum CASP_faster_lane_side_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_func_lane_usability_E SA_Dec_enum_CASP_func_lane_usability_E(const u8* const p, u32* const p_pos)
{
    enum CASP_func_lane_usability_E value;
    
    value = (enum CASP_func_lane_usability_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_func_lane_usability_E(u8* const p, u32* const p_pos, const enum CASP_func_lane_usability_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_gen_lane_boundaries_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_gen_lane_boundaries_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Dec_struct_CASP_boundary_S(p, p_pos, &p_value->boundaries[i_dim1]);
    }
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->count = Decode_u16(p, p_pos);
    p_value->road_type = SA_Dec_enum_CASP_road_type_E(p, p_pos);
    p_value->construction_area = SA_Dec_enum_CASP_me4_constr_area_loc_E(p, p_pos);
    p_value->highway_exit_location = SA_Dec_enum_CASP_highway_exit_location_E(p, p_pos);
    p_value->unext_det_range_med_quality_m = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_gen_lane_boundaries_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_gen_lane_boundaries_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Enc_struct_CASP_boundary_S(p, p_pos, &p_value->boundaries[i_dim1]);
    }
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->count);
    SA_Enc_enum_CASP_road_type_E(p, p_pos, p_value->road_type);
    SA_Enc_enum_CASP_me4_constr_area_loc_E(p, p_pos, p_value->construction_area);
    SA_Enc_enum_CASP_highway_exit_location_E(p, p_pos, p_value->highway_exit_location);
    Encode_u8(p, p_pos, p_value->unext_det_range_med_quality_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_highway_exit_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_highway_exit_S* const p_value)
{
    SA_Dec_struct_CASP_curve_S(p, p_pos, &p_value->curve);
    SA_Dec_struct_CASP_speed_limit_S(p, p_pos, &p_value->speed_limit_data);
    p_value->exit_start_m = Decode_u16(p, p_pos);
    p_value->exit_direction = SA_Dec_enum_CASP_highway_exit_direct_E(p, p_pos);
    p_value->is_calculated_route = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_highway_exit_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_highway_exit_S* const p_value)
{
    SA_Enc_struct_CASP_curve_S(p, p_pos, &p_value->curve);
    SA_Enc_struct_CASP_speed_limit_S(p, p_pos, &p_value->speed_limit_data);
    Encode_u16(p, p_pos, p_value->exit_start_m);
    SA_Enc_enum_CASP_highway_exit_direct_E(p, p_pos, p_value->exit_direction);
    Encode_bool_T(p, p_pos, p_value->is_calculated_route);
}

enum CASP_highway_exit_direct_E SA_Dec_enum_CASP_highway_exit_direct_E(const u8* const p, u32* const p_pos)
{
    enum CASP_highway_exit_direct_E value;
    
    value = (enum CASP_highway_exit_direct_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_highway_exit_direct_E(u8* const p, u32* const p_pos, const enum CASP_highway_exit_direct_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_highway_exit_location_E SA_Dec_enum_CASP_highway_exit_location_E(const u8* const p, u32* const p_pos)
{
    enum CASP_highway_exit_location_E value;
    
    value = (enum CASP_highway_exit_location_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_highway_exit_location_E(u8* const p, u32* const p_pos, const enum CASP_highway_exit_location_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_host_lane_type_E SA_Dec_enum_CASP_host_lane_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_host_lane_type_E value;
    
    value = (enum CASP_host_lane_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_host_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_host_lane_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_intersection_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_intersection_S* const p_value)
{
    SA_Dec_struct_CASP_curve_S(p, p_pos, &p_value->roundabout_curve);
    p_value->intersection_start_m = Decode_u16(p, p_pos);
    p_value->intersection_ahead_type = SA_Dec_enum_CASP_intersection_type_E(p, p_pos);
}

void SA_Enc_struct_CASP_intersection_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_intersection_S* const p_value)
{
    SA_Enc_struct_CASP_curve_S(p, p_pos, &p_value->roundabout_curve);
    Encode_u16(p, p_pos, p_value->intersection_start_m);
    SA_Enc_enum_CASP_intersection_type_E(p, p_pos, p_value->intersection_ahead_type);
}

enum CASP_intersection_type_E SA_Dec_enum_CASP_intersection_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_intersection_type_E value;
    
    value = (enum CASP_intersection_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_intersection_type_E(u8* const p, u32* const p_pos, const enum CASP_intersection_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_id_E SA_Dec_enum_CASP_lane_id_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_id_E value;
    
    value = (enum CASP_lane_id_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_id_E(u8* const p, u32* const p_pos, const enum CASP_lane_id_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_index_accuracy_E SA_Dec_enum_CASP_lane_index_accuracy_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_index_accuracy_E value;
    
    value = (enum CASP_lane_index_accuracy_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_index_accuracy_E(u8* const p, u32* const p_pos, const enum CASP_lane_index_accuracy_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_quality_E SA_Dec_enum_CASP_lane_quality_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_quality_E value;
    
    value = (enum CASP_lane_quality_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_quality_E(u8* const p, u32* const p_pos, const enum CASP_lane_quality_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_lane_type_E SA_Dec_enum_CASP_lane_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_lane_type_E value;
    
    value = (enum CASP_lane_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_lane_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_line_color_E SA_Dec_enum_CASP_line_color_E(const u8* const p, u32* const p_pos)
{
    enum CASP_line_color_E value;
    
    value = (enum CASP_line_color_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_line_color_E(u8* const p, u32* const p_pos, const enum CASP_line_color_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_line_origin_E SA_Dec_enum_CASP_line_origin_E(const u8* const p, u32* const p_pos)
{
    enum CASP_line_origin_E value;
    
    value = (enum CASP_line_origin_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_line_origin_E(u8* const p, u32* const p_pos, const enum CASP_line_origin_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_map_hor_road_type_E SA_Dec_enum_CASP_map_hor_road_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_map_hor_road_type_E value;
    
    value = (enum CASP_map_hor_road_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_map_hor_road_type_E(u8* const p, u32* const p_pos, const enum CASP_map_hor_road_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_road_classification_E SA_Dec_enum_CASP_road_classification_E(const u8* const p, u32* const p_pos)
{
    enum CASP_road_classification_E value;
    
    value = (enum CASP_road_classification_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_road_classification_E(u8* const p, u32* const p_pos, const enum CASP_road_classification_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_road_event_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_event_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        SA_Dec_struct_CASP_curve_S(p, p_pos, &p_value->curves_ahead[i_dim1]);
    }
    SA_Dec_struct_CASP_highway_exit_S(p, p_pos, &p_value->highway_exit_ahead);
    SA_Dec_struct_CASP_intersection_S(p, p_pos, &p_value->intersection_ahead);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->curve_count = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->reset_flag = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_road_event_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_event_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        SA_Enc_struct_CASP_curve_S(p, p_pos, &p_value->curves_ahead[i_dim1]);
    }
    SA_Enc_struct_CASP_highway_exit_S(p, p_pos, &p_value->highway_exit_ahead);
    SA_Enc_struct_CASP_intersection_S(p, p_pos, &p_value->intersection_ahead);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u8(p, p_pos, p_value->curve_count);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_bool_T(p, p_pos, p_value->reset_flag);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_road_model_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_model_S* const p_value)
{
    u16 i_dim1;

    SA_Dec_struct_CASP_road_event_list_S(p, p_pos, &p_value->road_event_list);
    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Dec_struct_CASP_boundary_S(p, p_pos, &p_value->boundaries[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        SA_Dec_struct_CASP_tracked_boundary_S(p, p_pos, &p_value->tracked_boundaries[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Dec_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limits_per_lane[i_dim1]);
    }
    SA_Dec_struct_CASP_road_segments_info_S(p, p_pos, &p_value->road_segments);
    p_value->timestamp_us = Decode_u32(p, p_pos);
    p_value->stable_ego_lane_width_cm = Decode_u16(p, p_pos);
    p_value->current_ego_lane_width_cm = Decode_u16(p, p_pos);
    p_value->egolane_detect_range_m = Decode_u8(p, p_pos);
    p_value->unextended_detect_range_m = Decode_u8(p, p_pos);
    p_value->unext_det_range_med_quality_m = Decode_u8(p, p_pos);
    p_value->update_count = Decode_u8(p, p_pos);
    p_value->num_lanes_on_left_side = Decode_u8(p, p_pos);
    p_value->num_lanes_on_right_side = Decode_u8(p, p_pos);
    p_value->faster_lane_side = SA_Dec_enum_CASP_faster_lane_side_E(p, p_pos);
    p_value->driving_side = SA_Dec_enum_CASP_side_E(p, p_pos);
    p_value->adj_lane_type_left = SA_Dec_enum_CASP_adj_lane_type_E(p, p_pos);
    p_value->adj_lane_type_right = SA_Dec_enum_CASP_adj_lane_type_E(p, p_pos);
    p_value->host_lane_type = SA_Dec_enum_CASP_host_lane_type_E(p, p_pos);
    p_value->road_type = SA_Dec_enum_CASP_road_type_E(p, p_pos);
    p_value->road_class = SA_Dec_enum_CASP_road_classification_E(p, p_pos);
    p_value->is_on_highway_entry_ramp = Decode_bool_T(p, p_pos);
    p_value->is_ego_on_slow_lane = Decode_bool_T(p, p_pos);
    p_value->is_highway_entry = Decode_bool_T(p, p_pos);
    p_value->is_stable_ego_lane_width_expired = Decode_bool_T(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_road_model_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_model_S* const p_value)
{
    u16 i_dim1;

    SA_Enc_struct_CASP_road_event_list_S(p, p_pos, &p_value->road_event_list);
    for(i_dim1=0;i_dim1<(u16)8;++i_dim1)
    {
        SA_Enc_struct_CASP_boundary_S(p, p_pos, &p_value->boundaries[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)4;++i_dim1)
    {
        SA_Enc_struct_CASP_tracked_boundary_S(p, p_pos, &p_value->tracked_boundaries[i_dim1]);
    }
    for(i_dim1=0;i_dim1<(u16)5;++i_dim1)
    {
        SA_Enc_struct_CASP_speed_limit_list_S(p, p_pos, &p_value->speed_limits_per_lane[i_dim1]);
    }
    SA_Enc_struct_CASP_road_segments_info_S(p, p_pos, &p_value->road_segments);
    Encode_u32(p, p_pos, p_value->timestamp_us);
    Encode_u16(p, p_pos, p_value->stable_ego_lane_width_cm);
    Encode_u16(p, p_pos, p_value->current_ego_lane_width_cm);
    Encode_u8(p, p_pos, p_value->egolane_detect_range_m);
    Encode_u8(p, p_pos, p_value->unextended_detect_range_m);
    Encode_u8(p, p_pos, p_value->unext_det_range_med_quality_m);
    Encode_u8(p, p_pos, p_value->update_count);
    Encode_u8(p, p_pos, p_value->num_lanes_on_left_side);
    Encode_u8(p, p_pos, p_value->num_lanes_on_right_side);
    SA_Enc_enum_CASP_faster_lane_side_E(p, p_pos, p_value->faster_lane_side);
    SA_Enc_enum_CASP_side_E(p, p_pos, p_value->driving_side);
    SA_Enc_enum_CASP_adj_lane_type_E(p, p_pos, p_value->adj_lane_type_left);
    SA_Enc_enum_CASP_adj_lane_type_E(p, p_pos, p_value->adj_lane_type_right);
    SA_Enc_enum_CASP_host_lane_type_E(p, p_pos, p_value->host_lane_type);
    SA_Enc_enum_CASP_road_type_E(p, p_pos, p_value->road_type);
    SA_Enc_enum_CASP_road_classification_E(p, p_pos, p_value->road_class);
    Encode_bool_T(p, p_pos, p_value->is_on_highway_entry_ramp);
    Encode_bool_T(p, p_pos, p_value->is_ego_on_slow_lane);
    Encode_bool_T(p, p_pos, p_value->is_highway_entry);
    Encode_bool_T(p, p_pos, p_value->is_stable_ego_lane_width_expired);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_road_seg_lane_type_E SA_Dec_enum_CASP_road_seg_lane_type_E(const u8* const p, u32* const p_pos)
{
    enum CASP_road_seg_lane_type_E value;
    
    value = (enum CASP_road_seg_lane_type_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_road_seg_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_road_seg_lane_type_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_road_segment_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_segment_S* const p_value)
{
    u16 i_dim1;

    p_value->dist_to_end_m = Decode_u16(p, p_pos);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->lane_type[i_dim1] = SA_Dec_enum_CASP_road_seg_lane_type_E(p, p_pos);
    }
    (void) memcpy(&p_value->lane_id[0], &p[*p_pos], 6);
    *p_pos += 6U;
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        p_value->lane_navi[i_dim1] = Decode_bool_T(p, p_pos);
    }
    p_value->lane_num = Decode_u8(p, p_pos);
}

void SA_Enc_struct_CASP_road_segment_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_segment_S* const p_value)
{
    u16 i_dim1;

    Encode_u16(p, p_pos, p_value->dist_to_end_m);
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        SA_Enc_enum_CASP_road_seg_lane_type_E(p, p_pos, p_value->lane_type[i_dim1]);
    }
    (void) memcpy(&p[*p_pos], &p_value->lane_id[0], 6);
    *p_pos += 6U;
    for(i_dim1=0;i_dim1<(u16)6;++i_dim1)
    {
        Encode_bool_T(p, p_pos, p_value->lane_navi[i_dim1]);
    }
    Encode_u8(p, p_pos, p_value->lane_num);
}

void SA_Dec_struct_CASP_road_segments_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_road_segments_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Dec_struct_CASP_road_segment_S(p, p_pos, &p_value->segments[i_dim1]);
    }
    p_value->ego_lane_len_m = Decode_u16(p, p_pos);
    p_value->route_horizon_end_m = Decode_u16(p, p_pos);
    p_value->last_seg_lane_navi_dist_m = Decode_u16(p, p_pos);
    p_value->road_seg_num = Decode_u8(p, p_pos);
    p_value->ego_lane_idx = Decode_u8(p, p_pos);
    p_value->last_seg_lane_navi_idx = Decode_u8(p, p_pos);
    p_value->last_seg_lane_navi_req_lc = Decode_si8(p, p_pos);
    p_value->ego_lane_idx_accuracy = SA_Dec_enum_CASP_lane_index_accuracy_E(p, p_pos);
}

void SA_Enc_struct_CASP_road_segments_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_road_segments_info_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Enc_struct_CASP_road_segment_S(p, p_pos, &p_value->segments[i_dim1]);
    }
    Encode_u16(p, p_pos, p_value->ego_lane_len_m);
    Encode_u16(p, p_pos, p_value->route_horizon_end_m);
    Encode_u16(p, p_pos, p_value->last_seg_lane_navi_dist_m);
    Encode_u8(p, p_pos, p_value->road_seg_num);
    Encode_u8(p, p_pos, p_value->ego_lane_idx);
    Encode_u8(p, p_pos, p_value->last_seg_lane_navi_idx);
    Encode_si8(p, p_pos, p_value->last_seg_lane_navi_req_lc);
    SA_Enc_enum_CASP_lane_index_accuracy_E(p, p_pos, p_value->ego_lane_idx_accuracy);
}

void SA_Dec_struct_CASP_speed_limit_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_speed_limit_S* const p_value)
{
    p_value->offset_dist_start_cm = Decode_u32(p, p_pos);
    p_value->y_dist_cm = Decode_si16(p, p_pos);
    p_value->id = Decode_u8(p, p_pos);
    p_value->speed_limit = Decode_u8(p, p_pos);
    p_value->speed_unit = SA_Dec_enum_CASP_speed_unit_E(p, p_pos);
    p_value->speed_limit_existence_conf = SA_Dec_enum_CASP_traf_confidence_E(p, p_pos);
    p_value->sign_source = SA_Dec_enum_CASP_traf_info_source_E(p, p_pos);
    p_value->vehicle_specific = SA_Dec_enum_CASP_vehicle_specification_E(p, p_pos);
    p_value->time_specific = SA_Dec_enum_CASP_time_specifcation_E(p, p_pos);
    p_value->condition = SA_Dec_enum_CASP_condition_specifcation_E(p, p_pos);
}

void SA_Enc_struct_CASP_speed_limit_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_speed_limit_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->offset_dist_start_cm);
    Encode_si16(p, p_pos, p_value->y_dist_cm);
    Encode_u8(p, p_pos, p_value->id);
    Encode_u8(p, p_pos, p_value->speed_limit);
    SA_Enc_enum_CASP_speed_unit_E(p, p_pos, p_value->speed_unit);
    SA_Enc_enum_CASP_traf_confidence_E(p, p_pos, p_value->speed_limit_existence_conf);
    SA_Enc_enum_CASP_traf_info_source_E(p, p_pos, p_value->sign_source);
    SA_Enc_enum_CASP_vehicle_specification_E(p, p_pos, p_value->vehicle_specific);
    SA_Enc_enum_CASP_time_specifcation_E(p, p_pos, p_value->time_specific);
    SA_Enc_enum_CASP_condition_specifcation_E(p, p_pos, p_value->condition);
}

void SA_Dec_struct_CASP_speed_limit_info_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_speed_limit_info_S* const p_value)
{
    p_value->speed_limit_start = Decode_u32(p, p_pos);
    p_value->speed_limit = Decode_u8(p, p_pos);
    p_value->vehicle_specific = SA_Dec_enum_CASP_vehicle_specification_E(p, p_pos);
    p_value->time_specific = SA_Dec_enum_CASP_time_specifcation_E(p, p_pos);
    p_value->condition = SA_Dec_enum_CASP_condition_specifcation_E(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_speed_limit_info_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_speed_limit_info_S* const p_value)
{
    Encode_u32(p, p_pos, p_value->speed_limit_start);
    Encode_u8(p, p_pos, p_value->speed_limit);
    SA_Enc_enum_CASP_vehicle_specification_E(p, p_pos, p_value->vehicle_specific);
    SA_Enc_enum_CASP_time_specifcation_E(p, p_pos, p_value->time_specific);
    SA_Enc_enum_CASP_condition_specifcation_E(p, p_pos, p_value->condition);
    Encode_bool_T(p, p_pos, p_value->valid);
}

void SA_Dec_struct_CASP_speed_limit_list_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_speed_limit_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Dec_struct_CASP_speed_limit_S(p, p_pos, &p_value->speed_limit_list[i_dim1]);
    }
    p_value->num_speed_limits = Decode_u8(p, p_pos);
    p_value->valid = Decode_bool_T(p, p_pos);
}

void SA_Enc_struct_CASP_speed_limit_list_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_speed_limit_list_S* const p_value)
{
    u16 i_dim1;

    for(i_dim1=0;i_dim1<(u16)3;++i_dim1)
    {
        SA_Enc_struct_CASP_speed_limit_S(p, p_pos, &p_value->speed_limit_list[i_dim1]);
    }
    Encode_u8(p, p_pos, p_value->num_speed_limits);
    Encode_bool_T(p, p_pos, p_value->valid);
}

enum CASP_time_specifcation_E SA_Dec_enum_CASP_time_specifcation_E(const u8* const p, u32* const p_pos)
{
    enum CASP_time_specifcation_E value;
    
    value = (enum CASP_time_specifcation_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_time_specifcation_E(u8* const p, u32* const p_pos, const enum CASP_time_specifcation_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

void SA_Dec_struct_CASP_tracked_boundary_S(
    const u8* const p,
    u32* const p_pos,
    struct CASP_tracked_boundary_S* const p_value)
{
    SA_Dec_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    p_value->start_m = Decode_si16(p, p_pos);
    p_value->end_m = Decode_si16(p, p_pos);
}

void SA_Enc_struct_CASP_tracked_boundary_S(
    u8* const p,
    u32* const p_pos,
    const struct CASP_tracked_boundary_S* const p_value)
{
    SA_Enc_struct_MTLI_cubic_polynomial_f32_S(p, p_pos, &p_value->polynomial);
    Encode_si16(p, p_pos, p_value->start_m);
    Encode_si16(p, p_pos, p_value->end_m);
}

enum CASP_traf_confidence_E SA_Dec_enum_CASP_traf_confidence_E(const u8* const p, u32* const p_pos)
{
    enum CASP_traf_confidence_E value;
    
    value = (enum CASP_traf_confidence_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_traf_confidence_E(u8* const p, u32* const p_pos, const enum CASP_traf_confidence_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_traf_info_source_E SA_Dec_enum_CASP_traf_info_source_E(const u8* const p, u32* const p_pos)
{
    enum CASP_traf_info_source_E value;
    
    value = (enum CASP_traf_info_source_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_traf_info_source_E(u8* const p, u32* const p_pos, const enum CASP_traf_info_source_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}

enum CASP_vehicle_specification_E SA_Dec_enum_CASP_vehicle_specification_E(const u8* const p, u32* const p_pos)
{
    enum CASP_vehicle_specification_E value;
    
    value = (enum CASP_vehicle_specification_E) Decode_u8(p, p_pos);
    
    return value;
}

void SA_Enc_enum_CASP_vehicle_specification_E(u8* const p, u32* const p_pos, const enum CASP_vehicle_specification_E value)
{
    Encode_u8(p, p_pos, (u8)value);
}


/* Encode function for CASP_gen_lane_boundaries_S */
u32 SERL_ADS_EncodeStruct_CASP_gen_lane_boundaries_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_gen_lane_boundaries_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_GEN_LANE_BOUNDARIES_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_GEN_LANE_BOUNDARIES_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_GEN_LANE_BOUNDARIES_S.version );
        if(SERL_ADS_CASP_GEN_LANE_BOUNDARIES_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_gen_lane_boundaries_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_GEN_LANE_BOUNDARIES_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_GEN_LANE_BOUNDARIES_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_gen_lane_boundaries_S */
u32 SERL_ADS_DecodeStruct_CASP_gen_lane_boundaries_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_gen_lane_boundaries_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_GEN_LANE_BOUNDARIES_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_gen_lane_boundaries_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_road_event_list_S */
u32 SERL_ADS_EncodeStruct_CASP_road_event_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_event_list_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROAD_EVENT_LIST_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_EVENT_LIST_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_EVENT_LIST_S.version );
        if(SERL_ADS_CASP_ROAD_EVENT_LIST_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_road_event_list_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROAD_EVENT_LIST_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROAD_EVENT_LIST_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_road_event_list_S */
u32 SERL_ADS_DecodeStruct_CASP_road_event_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_event_list_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROAD_EVENT_LIST_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_road_event_list_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}


/* Encode function for CASP_road_model_S */
u32 SERL_ADS_EncodeStruct_CASP_road_model_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_model_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_CASP_ROAD_MODEL_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_MODEL_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_CASP_ROAD_MODEL_S.version );
        if(SERL_ADS_CASP_ROAD_MODEL_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_CASP_road_model_S(byteArray, &pos, p_value);

        if(SERL_ADS_CASP_ROAD_MODEL_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_CASP_ROAD_MODEL_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for CASP_road_model_S */
u32 SERL_ADS_DecodeStruct_CASP_road_model_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_model_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_CASP_ROAD_MODEL_S.version == serl_header.version))
    {
        SA_Dec_struct_CASP_road_model_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

