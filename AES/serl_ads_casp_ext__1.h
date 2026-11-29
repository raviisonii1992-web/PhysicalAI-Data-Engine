#ifndef I_SERL_ADS_CASP_EXT_H_
#define I_SERL_ADS_CASP_EXT_H_

#include "casp_ext.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_CASP_adj_lane_object_info_S(const u8* const p, u32* const p_pos, struct CASP_adj_lane_object_info_S* const p_value);

void SA_Enc_struct_CASP_adj_lane_object_info_S(u8* const p, u32* const p_pos, const struct CASP_adj_lane_object_info_S* const p_value);

enum CASP_aeb_state_E SA_Dec_enum_CASP_aeb_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_aeb_state_E(u8* const p, u32* const p_pos, const enum CASP_aeb_state_E value);

enum CASP_aeb_trigger_source_E SA_Dec_enum_CASP_aeb_trigger_source_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_aeb_trigger_source_E(u8* const p, u32* const p_pos, const enum CASP_aeb_trigger_source_E value);

enum CASP_aes_ess_availability_E SA_Dec_enum_CASP_aes_ess_availability_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_aes_ess_availability_E(u8* const p, u32* const p_pos, const enum CASP_aes_ess_availability_E value);

void SA_Dec_struct_CASP_aes_ess_free_path_S(const u8* const p, u32* const p_pos, struct CASP_aes_ess_free_path_S* const p_value);

void SA_Enc_struct_CASP_aes_ess_free_path_S(u8* const p, u32* const p_pos, const struct CASP_aes_ess_free_path_S* const p_value);

enum CASP_aes_ess_lane_allowance_E SA_Dec_enum_CASP_aes_ess_lane_allowance_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_aes_ess_lane_allowance_E(u8* const p, u32* const p_pos, const enum CASP_aes_ess_lane_allowance_E value);

void SA_Dec_struct_CASP_alca_ext_transitions_S(const u8* const p, u32* const p_pos, struct CASP_alca_ext_transitions_S* const p_value);

void SA_Enc_struct_CASP_alca_ext_transitions_S(u8* const p, u32* const p_pos, const struct CASP_alca_ext_transitions_S* const p_value);

enum CASP_alca_mode_E SA_Dec_enum_CASP_alca_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_alca_mode_E(u8* const p, u32* const p_pos, const enum CASP_alca_mode_E value);

enum CASP_blinker_info_E SA_Dec_enum_CASP_blinker_info_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_blinker_info_E(u8* const p, u32* const p_pos, const enum CASP_blinker_info_E value);

enum CASP_brake_request_state_E SA_Dec_enum_CASP_brake_request_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_brake_request_state_E(u8* const p, u32* const p_pos, const enum CASP_brake_request_state_E value);

void SA_Dec_struct_CASP_brake_system_input_S(const u8* const p, u32* const p_pos, struct CASP_brake_system_input_S* const p_value);

void SA_Enc_struct_CASP_brake_system_input_S(u8* const p, u32* const p_pos, const struct CASP_brake_system_input_S* const p_value);

enum CASP_classification_E SA_Dec_enum_CASP_classification_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_classification_E(u8* const p, u32* const p_pos, const enum CASP_classification_E value);

enum CASP_desired_speed_request_E SA_Dec_enum_CASP_desired_speed_request_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_desired_speed_request_E(u8* const p, u32* const p_pos, const enum CASP_desired_speed_request_E value);

void SA_Dec_struct_CASP_driver_acc_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_acc_input_S* const p_value);

void SA_Enc_struct_CASP_driver_acc_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_acc_input_S* const p_value);

void SA_Dec_struct_CASP_driver_alca_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_alca_input_S* const p_value);

void SA_Enc_struct_CASP_driver_alca_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_alca_input_S* const p_value);

void SA_Dec_struct_CASP_driver_ess_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_ess_input_S* const p_value);

void SA_Enc_struct_CASP_driver_ess_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_ess_input_S* const p_value);

void SA_Dec_struct_CASP_driver_hmi_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_hmi_input_S* const p_value);

void SA_Enc_struct_CASP_driver_hmi_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_hmi_input_S* const p_value);

void SA_Dec_struct_CASP_driver_lat_common_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_lat_common_input_S* const p_value);

void SA_Enc_struct_CASP_driver_lat_common_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_lat_common_input_S* const p_value);

void SA_Dec_struct_CASP_driver_lat_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_lat_input_S* const p_value);

void SA_Enc_struct_CASP_driver_lat_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_lat_input_S* const p_value);

void SA_Dec_struct_CASP_driver_lcs_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_lcs_input_S* const p_value);

void SA_Enc_struct_CASP_driver_lcs_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_lcs_input_S* const p_value);

void SA_Dec_struct_CASP_driver_ldw_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_ldw_input_S* const p_value);

void SA_Enc_struct_CASP_driver_ldw_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_ldw_input_S* const p_value);

void SA_Dec_struct_CASP_driver_lka_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_lka_input_S* const p_value);

void SA_Enc_struct_CASP_driver_lka_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_lka_input_S* const p_value);

void SA_Dec_struct_CASP_driver_pacc_input_S(const u8* const p, u32* const p_pos, struct CASP_driver_pacc_input_S* const p_value);

void SA_Enc_struct_CASP_driver_pacc_input_S(u8* const p, u32* const p_pos, const struct CASP_driver_pacc_input_S* const p_value);

enum CASP_driver_seatbelt_status_E SA_Dec_enum_CASP_driver_seatbelt_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_driver_seatbelt_status_E(u8* const p, u32* const p_pos, const enum CASP_driver_seatbelt_status_E value);

void SA_Dec_struct_CASP_dt_intersection_pt_info_S(const u8* const p, u32* const p_pos, struct CASP_dt_intersection_pt_info_S* const p_value);

void SA_Enc_struct_CASP_dt_intersection_pt_info_S(u8* const p, u32* const p_pos, const struct CASP_dt_intersection_pt_info_S* const p_value);

enum CASP_ego_lane_departure_stat_E SA_Dec_enum_CASP_ego_lane_departure_stat_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ego_lane_departure_stat_E(u8* const p, u32* const p_pos, const enum CASP_ego_lane_departure_stat_E value);

void SA_Dec_struct_CASP_ego_lane_obj_coll_info_S(const u8* const p, u32* const p_pos, struct CASP_ego_lane_obj_coll_info_S* const p_value);

void SA_Enc_struct_CASP_ego_lane_obj_coll_info_S(u8* const p, u32* const p_pos, const struct CASP_ego_lane_obj_coll_info_S* const p_value);

enum CASP_eps_status_E SA_Dec_enum_CASP_eps_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_eps_status_E(u8* const p, u32* const p_pos, const enum CASP_eps_status_E value);

void SA_Dec_struct_CASP_ext_aeb_ess_input_S(const u8* const p, u32* const p_pos, struct CASP_ext_aeb_ess_input_S* const p_value);

void SA_Enc_struct_CASP_ext_aeb_ess_input_S(u8* const p, u32* const p_pos, const struct CASP_ext_aeb_ess_input_S* const p_value);

void SA_Dec_struct_CASP_ext_collision_target_S(const u8* const p, u32* const p_pos, struct CASP_ext_collision_target_S* const p_value);

void SA_Enc_struct_CASP_ext_collision_target_S(u8* const p, u32* const p_pos, const struct CASP_ext_collision_target_S* const p_value);

void SA_Dec_struct_CASP_ext_collision_targets_S(const u8* const p, u32* const p_pos, struct CASP_ext_collision_targets_S* const p_value);

void SA_Enc_struct_CASP_ext_collision_targets_S(u8* const p, u32* const p_pos, const struct CASP_ext_collision_targets_S* const p_value);

void SA_Dec_struct_CASP_ext_decel_request_S(const u8* const p, u32* const p_pos, struct CASP_ext_decel_request_S* const p_value);

void SA_Enc_struct_CASP_ext_decel_request_S(u8* const p, u32* const p_pos, const struct CASP_ext_decel_request_S* const p_value);

void SA_Dec_struct_CASP_extended_veh_input_signals_S(const u8* const p, u32* const p_pos, struct CASP_extended_veh_input_signals_S* const p_value);

void SA_Enc_struct_CASP_extended_veh_input_signals_S(u8* const p, u32* const p_pos, const struct CASP_extended_veh_input_signals_S* const p_value);

enum CASP_gear_pos_actual_E SA_Dec_enum_CASP_gear_pos_actual_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_gear_pos_actual_E(u8* const p, u32* const p_pos, const enum CASP_gear_pos_actual_E value);

enum CASP_gear_shift_request_E SA_Dec_enum_CASP_gear_shift_request_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_gear_shift_request_E(u8* const p, u32* const p_pos, const enum CASP_gear_shift_request_E value);

void SA_Dec_struct_CASP_gyro_sensor_input_S(const u8* const p, u32* const p_pos, struct CASP_gyro_sensor_input_S* const p_value);

void SA_Enc_struct_CASP_gyro_sensor_input_S(u8* const p, u32* const p_pos, const struct CASP_gyro_sensor_input_S* const p_value);

enum CASP_lane_change_req_E SA_Dec_enum_CASP_lane_change_req_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lane_change_req_E(u8* const p, u32* const p_pos, const enum CASP_lane_change_req_E value);

void SA_Dec_struct_CASP_latfunc_inhibits_S(const u8* const p, u32* const p_pos, struct CASP_latfunc_inhibits_S* const p_value);

void SA_Enc_struct_CASP_latfunc_inhibits_S(u8* const p, u32* const p_pos, const struct CASP_latfunc_inhibits_S* const p_value);

enum CASP_lc_intensity_E SA_Dec_enum_CASP_lc_intensity_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lc_intensity_E(u8* const p, u32* const p_pos, const enum CASP_lc_intensity_E value);

enum CASP_lcs_hands_off_level_E SA_Dec_enum_CASP_lcs_hands_off_level_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lcs_hands_off_level_E(u8* const p, u32* const p_pos, const enum CASP_lcs_hands_off_level_E value);

enum CASP_ldw_mode_E SA_Dec_enum_CASP_ldw_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ldw_mode_E(u8* const p, u32* const p_pos, const enum CASP_ldw_mode_E value);

enum CASP_lever_pos_E SA_Dec_enum_CASP_lever_pos_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lever_pos_E(u8* const p, u32* const p_pos, const enum CASP_lever_pos_E value);

enum CASP_lka_mode_E SA_Dec_enum_CASP_lka_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_lka_mode_E(u8* const p, u32* const p_pos, const enum CASP_lka_mode_E value);

enum CASP_mrm_trigger_E SA_Dec_enum_CASP_mrm_trigger_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_mrm_trigger_E(u8* const p, u32* const p_pos, const enum CASP_mrm_trigger_E value);

void SA_Dec_struct_CASP_obj_collision_info_S(const u8* const p, u32* const p_pos, struct CASP_obj_collision_info_S* const p_value);

void SA_Enc_struct_CASP_obj_collision_info_S(u8* const p, u32* const p_pos, const struct CASP_obj_collision_info_S* const p_value);

enum CASP_park_brake_oper_status_E SA_Dec_enum_CASP_park_brake_oper_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_park_brake_oper_status_E(u8* const p, u32* const p_pos, const enum CASP_park_brake_oper_status_E value);

enum CASP_possbl_faster_lane_side_E SA_Dec_enum_CASP_possbl_faster_lane_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_possbl_faster_lane_side_E(u8* const p, u32* const p_pos, const enum CASP_possbl_faster_lane_side_E value);

void SA_Dec_struct_CASP_powertrain_input_S(const u8* const p, u32* const p_pos, struct CASP_powertrain_input_S* const p_value);

void SA_Enc_struct_CASP_powertrain_input_S(u8* const p, u32* const p_pos, const struct CASP_powertrain_input_S* const p_value);

enum CASP_road_harshness_lvl_E SA_Dec_enum_CASP_road_harshness_lvl_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_road_harshness_lvl_E(u8* const p, u32* const p_pos, const enum CASP_road_harshness_lvl_E value);

enum CASP_road_type_E SA_Dec_enum_CASP_road_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_road_type_E(u8* const p, u32* const p_pos, const enum CASP_road_type_E value);

void SA_Dec_struct_CASP_shil_adj_lane_obj_info_S(const u8* const p, u32* const p_pos, struct CASP_shil_adj_lane_obj_info_S* const p_value);

void SA_Enc_struct_CASP_shil_adj_lane_obj_info_S(u8* const p, u32* const p_pos, const struct CASP_shil_adj_lane_obj_info_S* const p_value);

enum CASP_shil_cancellation_rate_E SA_Dec_enum_CASP_shil_cancellation_rate_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_shil_cancellation_rate_E(u8* const p, u32* const p_pos, const enum CASP_shil_cancellation_rate_E value);

enum CASP_speed_limit_confirm_mode_E SA_Dec_enum_CASP_speed_limit_confirm_mode_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_speed_limit_confirm_mode_E(u8* const p, u32* const p_pos, const enum CASP_speed_limit_confirm_mode_E value);

enum CASP_speed_limit_confirm_status_E SA_Dec_enum_CASP_speed_limit_confirm_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_speed_limit_confirm_status_E(u8* const p, u32* const p_pos, const enum CASP_speed_limit_confirm_status_E value);

void SA_Dec_struct_CASP_speed_sensor_input_S(const u8* const p, u32* const p_pos, struct CASP_speed_sensor_input_S* const p_value);

void SA_Enc_struct_CASP_speed_sensor_input_S(u8* const p, u32* const p_pos, const struct CASP_speed_sensor_input_S* const p_value);

enum CASP_speed_unit_E SA_Dec_enum_CASP_speed_unit_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_speed_unit_E(u8* const p, u32* const p_pos, const enum CASP_speed_unit_E value);

void SA_Dec_struct_CASP_steering_sensor_input_S(const u8* const p, u32* const p_pos, struct CASP_steering_sensor_input_S* const p_value);

void SA_Enc_struct_CASP_steering_sensor_input_S(u8* const p, u32* const p_pos, const struct CASP_steering_sensor_input_S* const p_value);

enum CASP_target_cta_E SA_Dec_enum_CASP_target_cta_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_target_cta_E(u8* const p, u32* const p_pos, const enum CASP_target_cta_E value);

void SA_Dec_struct_CASP_temperature_sensor_input_S(const u8* const p, u32* const p_pos, struct CASP_temperature_sensor_input_S* const p_value);

void SA_Enc_struct_CASP_temperature_sensor_input_S(u8* const p, u32* const p_pos, const struct CASP_temperature_sensor_input_S* const p_value);

void SA_Dec_struct_CASP_veh_input_signals_S(const u8* const p, u32* const p_pos, struct CASP_veh_input_signals_S* const p_value);

void SA_Enc_struct_CASP_veh_input_signals_S(u8* const p, u32* const p_pos, const struct CASP_veh_input_signals_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_driver_hmi_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_driver_hmi_input_S */
u32 SERL_ADS_EncodeStruct_CASP_driver_hmi_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_driver_hmi_input_S* const p_value);

/* Decode function for CASP_driver_hmi_input_S */
u32 SERL_ADS_DecodeStruct_CASP_driver_hmi_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_driver_hmi_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_temperature_sensor_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_temperature_sensor_input_S */
u32 SERL_ADS_EncodeStruct_CASP_temperature_sensor_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_temperature_sensor_input_S* const p_value);

/* Decode function for CASP_temperature_sensor_input_S */
u32 SERL_ADS_DecodeStruct_CASP_temperature_sensor_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_temperature_sensor_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_veh_input_signals_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_veh_input_signals_S */
u32 SERL_ADS_EncodeStruct_CASP_veh_input_signals_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_veh_input_signals_S* const p_value);

/* Decode function for CASP_veh_input_signals_S */
u32 SERL_ADS_DecodeStruct_CASP_veh_input_signals_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_veh_input_signals_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_ext_aeb_ess_input_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_ext_aeb_ess_input_S */
u32 SERL_ADS_EncodeStruct_CASP_ext_aeb_ess_input_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ext_aeb_ess_input_S* const p_value);

/* Decode function for CASP_ext_aeb_ess_input_S */
u32 SERL_ADS_DecodeStruct_CASP_ext_aeb_ess_input_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ext_aeb_ess_input_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_adj_lane_object_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_adj_lane_object_info_S */
u32 SERL_ADS_EncodeStruct_CASP_adj_lane_object_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_adj_lane_object_info_S* const p_value);

/* Decode function for CASP_adj_lane_object_info_S */
u32 SERL_ADS_DecodeStruct_CASP_adj_lane_object_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_adj_lane_object_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_ext_collision_targets_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_ext_collision_targets_S */
u32 SERL_ADS_EncodeStruct_CASP_ext_collision_targets_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ext_collision_targets_S* const p_value);

/* Decode function for CASP_ext_collision_targets_S */
u32 SERL_ADS_DecodeStruct_CASP_ext_collision_targets_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ext_collision_targets_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_aes_ess_free_path_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_aes_ess_free_path_S */
u32 SERL_ADS_EncodeStruct_CASP_aes_ess_free_path_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_aes_ess_free_path_S* const p_value);

/* Decode function for CASP_aes_ess_free_path_S */
u32 SERL_ADS_DecodeStruct_CASP_aes_ess_free_path_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_aes_ess_free_path_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_EXT_H_ */
