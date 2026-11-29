#ifndef I_SERL_ADS_CASP_EMA_H_
#define I_SERL_ADS_CASP_EMA_H_

#include "casp_ema.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_lanes_opposite_dir_E SA_Dec_enum_CASP_lanes_opposite_dir_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lanes_opposite_dir_E(u8* const p, u32* const p_pos, const enum CASP_lanes_opposite_dir_E value);

void SA_Dec_struct_CASP_map_gps_position_S(const u8* const p, u32* const p_pos, struct CASP_map_gps_position_S* const p_value);

void SA_Enc_struct_CASP_map_gps_position_S(u8* const p, u32* const p_pos, const struct CASP_map_gps_position_S* const p_value);

enum CASP_map_horizon_country_E SA_Dec_enum_CASP_map_horizon_country_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_map_horizon_country_E(u8* const p, u32* const p_pos, const enum CASP_map_horizon_country_E value);

void SA_Dec_struct_CASP_map_horizon_info_S(const u8* const p, u32* const p_pos, struct CASP_map_horizon_info_S* const p_value);

void SA_Enc_struct_CASP_map_horizon_info_S(u8* const p, u32* const p_pos, const struct CASP_map_horizon_info_S* const p_value);

void SA_Dec_struct_CASP_map_horizon_lane_S(const u8* const p, u32* const p_pos, struct CASP_map_horizon_lane_S* const p_value);

void SA_Enc_struct_CASP_map_horizon_lane_S(u8* const p, u32* const p_pos, const struct CASP_map_horizon_lane_S* const p_value);

void SA_Dec_struct_CASP_map_horizon_lane_seg_S(const u8* const p, u32* const p_pos, struct CASP_map_horizon_lane_seg_S* const p_value);

void SA_Enc_struct_CASP_map_horizon_lane_seg_S(u8* const p, u32* const p_pos, const struct CASP_map_horizon_lane_seg_S* const p_value);

void SA_Dec_struct_CASP_map_metadata_S(const u8* const p, u32* const p_pos, struct CASP_map_metadata_S* const p_value);

void SA_Enc_struct_CASP_map_metadata_S(u8* const p, u32* const p_pos, const struct CASP_map_metadata_S* const p_value);

enum CASP_reconstructor_bool_E SA_Dec_enum_CASP_reconstructor_bool_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_reconstructor_bool_E(u8* const p, u32* const p_pos, const enum CASP_reconstructor_bool_E value);

void SA_Dec_struct_CASP_road_waypoints_S(const u8* const p, u32* const p_pos, struct CASP_road_waypoints_S* const p_value);

void SA_Enc_struct_CASP_road_waypoints_S(u8* const p, u32* const p_pos, const struct CASP_road_waypoints_S* const p_value);

void SA_Dec_struct_CASP_segment_info_S(const u8* const p, u32* const p_pos, struct CASP_segment_info_S* const p_value);

void SA_Enc_struct_CASP_segment_info_S(u8* const p, u32* const p_pos, const struct CASP_segment_info_S* const p_value);

enum CASP_sign_location_E SA_Dec_enum_CASP_sign_location_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_sign_location_E(u8* const p, u32* const p_pos, const enum CASP_sign_location_E value);

enum CASP_stub_classification_E SA_Dec_enum_CASP_stub_classification_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_stub_classification_E(u8* const p, u32* const p_pos, const enum CASP_stub_classification_E value);

void SA_Dec_struct_CASP_stub_info_S(const u8* const p, u32* const p_pos, struct CASP_stub_info_S* const p_value);

void SA_Enc_struct_CASP_stub_info_S(u8* const p, u32* const p_pos, const struct CASP_stub_info_S* const p_value);

enum CASP_traffic_signs_type_E SA_Dec_enum_CASP_traffic_signs_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_traffic_signs_type_E(u8* const p, u32* const p_pos, const enum CASP_traffic_signs_type_E value);

void SA_Dec_struct_CASP_trafficsign_info_S(const u8* const p, u32* const p_pos, struct CASP_trafficsign_info_S* const p_value);

void SA_Enc_struct_CASP_trafficsign_info_S(u8* const p, u32* const p_pos, const struct CASP_trafficsign_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_map_horizon_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_map_horizon_info_S */
u32 SERL_ADS_EncodeStruct_CASP_map_horizon_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_map_horizon_info_S* const p_value);

/* Decode function for CASP_map_horizon_info_S */
u32 SERL_ADS_DecodeStruct_CASP_map_horizon_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_map_horizon_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_EMA_H_ */
