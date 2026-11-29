#ifndef I_SERL_ADS_CASP_LNE_H_
#define I_SERL_ADS_CASP_LNE_H_

#include "casp_lne.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_adj_lane_type_E SA_Dec_enum_CASP_adj_lane_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_adj_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_adj_lane_type_E value);

enum CASP_adv_lane_id_E SA_Dec_enum_CASP_adv_lane_id_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_adv_lane_id_E(u8* const p, u32* const p_pos, const enum CASP_adv_lane_id_E value);

void SA_Dec_struct_CASP_boundary_S(const u8* const p, u32* const p_pos, struct CASP_boundary_S* const p_value);

void SA_Enc_struct_CASP_boundary_S(u8* const p, u32* const p_pos, const struct CASP_boundary_S* const p_value);

enum CASP_boundary_position_E SA_Dec_enum_CASP_boundary_position_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_boundary_position_E(u8* const p, u32* const p_pos, const enum CASP_boundary_position_E value);

enum CASP_boundary_type_E SA_Dec_enum_CASP_boundary_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_boundary_type_E(u8* const p, u32* const p_pos, const enum CASP_boundary_type_E value);

enum CASP_condition_specifcation_E SA_Dec_enum_CASP_condition_specifcation_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_condition_specifcation_E(u8* const p, u32* const p_pos, const enum CASP_condition_specifcation_E value);

void SA_Dec_struct_CASP_curve_S(const u8* const p, u32* const p_pos, struct CASP_curve_S* const p_value);

void SA_Enc_struct_CASP_curve_S(u8* const p, u32* const p_pos, const struct CASP_curve_S* const p_value);

enum CASP_faster_lane_side_E SA_Dec_enum_CASP_faster_lane_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_faster_lane_side_E(u8* const p, u32* const p_pos, const enum CASP_faster_lane_side_E value);

enum CASP_func_lane_usability_E SA_Dec_enum_CASP_func_lane_usability_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_func_lane_usability_E(u8* const p, u32* const p_pos, const enum CASP_func_lane_usability_E value);

void SA_Dec_struct_CASP_gen_lane_boundaries_S(const u8* const p, u32* const p_pos, struct CASP_gen_lane_boundaries_S* const p_value);

void SA_Enc_struct_CASP_gen_lane_boundaries_S(u8* const p, u32* const p_pos, const struct CASP_gen_lane_boundaries_S* const p_value);

void SA_Dec_struct_CASP_highway_exit_S(const u8* const p, u32* const p_pos, struct CASP_highway_exit_S* const p_value);

void SA_Enc_struct_CASP_highway_exit_S(u8* const p, u32* const p_pos, const struct CASP_highway_exit_S* const p_value);

enum CASP_highway_exit_direct_E SA_Dec_enum_CASP_highway_exit_direct_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_highway_exit_direct_E(u8* const p, u32* const p_pos, const enum CASP_highway_exit_direct_E value);

enum CASP_highway_exit_location_E SA_Dec_enum_CASP_highway_exit_location_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_highway_exit_location_E(u8* const p, u32* const p_pos, const enum CASP_highway_exit_location_E value);

enum CASP_host_lane_type_E SA_Dec_enum_CASP_host_lane_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_host_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_host_lane_type_E value);

void SA_Dec_struct_CASP_intersection_S(const u8* const p, u32* const p_pos, struct CASP_intersection_S* const p_value);

void SA_Enc_struct_CASP_intersection_S(u8* const p, u32* const p_pos, const struct CASP_intersection_S* const p_value);

enum CASP_intersection_type_E SA_Dec_enum_CASP_intersection_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_intersection_type_E(u8* const p, u32* const p_pos, const enum CASP_intersection_type_E value);

enum CASP_lane_id_E SA_Dec_enum_CASP_lane_id_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_id_E(u8* const p, u32* const p_pos, const enum CASP_lane_id_E value);

enum CASP_lane_index_accuracy_E SA_Dec_enum_CASP_lane_index_accuracy_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_index_accuracy_E(u8* const p, u32* const p_pos, const enum CASP_lane_index_accuracy_E value);

enum CASP_lane_quality_E SA_Dec_enum_CASP_lane_quality_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_quality_E(u8* const p, u32* const p_pos, const enum CASP_lane_quality_E value);

enum CASP_lane_type_E SA_Dec_enum_CASP_lane_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_lane_type_E value);

enum CASP_line_color_E SA_Dec_enum_CASP_line_color_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_line_color_E(u8* const p, u32* const p_pos, const enum CASP_line_color_E value);

enum CASP_line_origin_E SA_Dec_enum_CASP_line_origin_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_line_origin_E(u8* const p, u32* const p_pos, const enum CASP_line_origin_E value);

enum CASP_map_hor_road_type_E SA_Dec_enum_CASP_map_hor_road_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_map_hor_road_type_E(u8* const p, u32* const p_pos, const enum CASP_map_hor_road_type_E value);

enum CASP_road_classification_E SA_Dec_enum_CASP_road_classification_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_road_classification_E(u8* const p, u32* const p_pos, const enum CASP_road_classification_E value);

void SA_Dec_struct_CASP_road_event_list_S(const u8* const p, u32* const p_pos, struct CASP_road_event_list_S* const p_value);

void SA_Enc_struct_CASP_road_event_list_S(u8* const p, u32* const p_pos, const struct CASP_road_event_list_S* const p_value);

void SA_Dec_struct_CASP_road_model_S(const u8* const p, u32* const p_pos, struct CASP_road_model_S* const p_value);

void SA_Enc_struct_CASP_road_model_S(u8* const p, u32* const p_pos, const struct CASP_road_model_S* const p_value);

enum CASP_road_seg_lane_type_E SA_Dec_enum_CASP_road_seg_lane_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_road_seg_lane_type_E(u8* const p, u32* const p_pos, const enum CASP_road_seg_lane_type_E value);

void SA_Dec_struct_CASP_road_segment_S(const u8* const p, u32* const p_pos, struct CASP_road_segment_S* const p_value);

void SA_Enc_struct_CASP_road_segment_S(u8* const p, u32* const p_pos, const struct CASP_road_segment_S* const p_value);

void SA_Dec_struct_CASP_road_segments_info_S(const u8* const p, u32* const p_pos, struct CASP_road_segments_info_S* const p_value);

void SA_Enc_struct_CASP_road_segments_info_S(u8* const p, u32* const p_pos, const struct CASP_road_segments_info_S* const p_value);

void SA_Dec_struct_CASP_speed_limit_S(const u8* const p, u32* const p_pos, struct CASP_speed_limit_S* const p_value);

void SA_Enc_struct_CASP_speed_limit_S(u8* const p, u32* const p_pos, const struct CASP_speed_limit_S* const p_value);

void SA_Dec_struct_CASP_speed_limit_info_S(const u8* const p, u32* const p_pos, struct CASP_speed_limit_info_S* const p_value);

void SA_Enc_struct_CASP_speed_limit_info_S(u8* const p, u32* const p_pos, const struct CASP_speed_limit_info_S* const p_value);

void SA_Dec_struct_CASP_speed_limit_list_S(const u8* const p, u32* const p_pos, struct CASP_speed_limit_list_S* const p_value);

void SA_Enc_struct_CASP_speed_limit_list_S(u8* const p, u32* const p_pos, const struct CASP_speed_limit_list_S* const p_value);

enum CASP_time_specifcation_E SA_Dec_enum_CASP_time_specifcation_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_time_specifcation_E(u8* const p, u32* const p_pos, const enum CASP_time_specifcation_E value);

void SA_Dec_struct_CASP_tracked_boundary_S(const u8* const p, u32* const p_pos, struct CASP_tracked_boundary_S* const p_value);

void SA_Enc_struct_CASP_tracked_boundary_S(u8* const p, u32* const p_pos, const struct CASP_tracked_boundary_S* const p_value);

enum CASP_traf_confidence_E SA_Dec_enum_CASP_traf_confidence_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_traf_confidence_E(u8* const p, u32* const p_pos, const enum CASP_traf_confidence_E value);

enum CASP_traf_info_source_E SA_Dec_enum_CASP_traf_info_source_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_traf_info_source_E(u8* const p, u32* const p_pos, const enum CASP_traf_info_source_E value);

enum CASP_vehicle_specification_E SA_Dec_enum_CASP_vehicle_specification_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_vehicle_specification_E(u8* const p, u32* const p_pos, const enum CASP_vehicle_specification_E value);
/* ---------------------------------------------------------------------------------- */
/* CASP_gen_lane_boundaries_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_gen_lane_boundaries_S */
u32 SERL_ADS_EncodeStruct_CASP_gen_lane_boundaries_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_gen_lane_boundaries_S* const p_value);

/* Decode function for CASP_gen_lane_boundaries_S */
u32 SERL_ADS_DecodeStruct_CASP_gen_lane_boundaries_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_gen_lane_boundaries_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_road_event_list_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_road_event_list_S */
u32 SERL_ADS_EncodeStruct_CASP_road_event_list_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_event_list_S* const p_value);

/* Decode function for CASP_road_event_list_S */
u32 SERL_ADS_DecodeStruct_CASP_road_event_list_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_event_list_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_road_model_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_road_model_S */
u32 SERL_ADS_EncodeStruct_CASP_road_model_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_road_model_S* const p_value);

/* Decode function for CASP_road_model_S */
u32 SERL_ADS_DecodeStruct_CASP_road_model_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_road_model_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_LNE_H_ */
