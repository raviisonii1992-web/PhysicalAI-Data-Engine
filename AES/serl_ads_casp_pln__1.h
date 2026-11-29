#ifndef I_SERL_ADS_CASP_PLN_H_
#define I_SERL_ADS_CASP_PLN_H_

#include "casp_pln.h"


#ifdef __cplusplus
extern "C"{
#endif

enum CASP_acc_hway_dist_set_disp_E SA_Dec_enum_CASP_acc_hway_dist_set_disp_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_acc_hway_dist_set_disp_E(u8* const p, u32* const p_pos, const enum CASP_acc_hway_dist_set_disp_E value);

void SA_Dec_struct_CASP_accel_lim_profile_S(const u8* const p, u32* const p_pos, struct CASP_accel_lim_profile_S* const p_value);

void SA_Enc_struct_CASP_accel_lim_profile_S(u8* const p, u32* const p_pos, const struct CASP_accel_lim_profile_S* const p_value);

void SA_Dec_struct_CASP_crossing_target_S(const u8* const p, u32* const p_pos, struct CASP_crossing_target_S* const p_value);

void SA_Enc_struct_CASP_crossing_target_S(u8* const p, u32* const p_pos, const struct CASP_crossing_target_S* const p_value);

void SA_Dec_struct_CASP_desired_distances_S(const u8* const p, u32* const p_pos, struct CASP_desired_distances_S* const p_value);

void SA_Enc_struct_CASP_desired_distances_S(u8* const p, u32* const p_pos, const struct CASP_desired_distances_S* const p_value);

enum CASP_dshil_state_E SA_Dec_enum_CASP_dshil_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_dshil_state_E(u8* const p, u32* const p_pos, const enum CASP_dshil_state_E value);

void SA_Dec_struct_CASP_emergency_steering_profile_S(const u8* const p, u32* const p_pos, struct CASP_emergency_steering_profile_S* const p_value);

void SA_Enc_struct_CASP_emergency_steering_profile_S(u8* const p, u32* const p_pos, const struct CASP_emergency_steering_profile_S* const p_value);

enum CASP_espl_blocking_reason_E SA_Dec_enum_CASP_espl_blocking_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_espl_blocking_reason_E(u8* const p, u32* const p_pos, const enum CASP_espl_blocking_reason_E value);

enum CASP_ess_hmi_warning_E SA_Dec_enum_CASP_ess_hmi_warning_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ess_hmi_warning_E(u8* const p, u32* const p_pos, const enum CASP_ess_hmi_warning_E value);

void SA_Dec_struct_CASP_ess_planning_status_S(const u8* const p, u32* const p_pos, struct CASP_ess_planning_status_S* const p_value);

void SA_Enc_struct_CASP_ess_planning_status_S(u8* const p, u32* const p_pos, const struct CASP_ess_planning_status_S* const p_value);

enum CASP_interspace_preference_E SA_Dec_enum_CASP_interspace_preference_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_interspace_preference_E(u8* const p, u32* const p_pos, const enum CASP_interspace_preference_E value);

void SA_Dec_struct_CASP_lane_change_plan_status_S(const u8* const p, u32* const p_pos, struct CASP_lane_change_plan_status_S* const p_value);

void SA_Enc_struct_CASP_lane_change_plan_status_S(u8* const p, u32* const p_pos, const struct CASP_lane_change_plan_status_S* const p_value);

void SA_Dec_struct_CASP_lat_plan_quintic_poly_S(const u8* const p, u32* const p_pos, struct CASP_lat_plan_quintic_poly_S* const p_value);

void SA_Enc_struct_CASP_lat_plan_quintic_poly_S(u8* const p, u32* const p_pos, const struct CASP_lat_plan_quintic_poly_S* const p_value);

void SA_Dec_struct_CASP_lateral_planning_S(const u8* const p, u32* const p_pos, struct CASP_lateral_planning_S* const p_value);

void SA_Enc_struct_CASP_lateral_planning_S(u8* const p, u32* const p_pos, const struct CASP_lateral_planning_S* const p_value);

void SA_Dec_struct_CASP_lc_planned_min_times_S(const u8* const p, u32* const p_pos, struct CASP_lc_planned_min_times_S* const p_value);

void SA_Enc_struct_CASP_lc_planned_min_times_S(u8* const p, u32* const p_pos, const struct CASP_lc_planned_min_times_S* const p_value);

void SA_Dec_struct_CASP_lc_time_thresholds_S(const u8* const p, u32* const p_pos, struct CASP_lc_time_thresholds_S* const p_value);

void SA_Enc_struct_CASP_lc_time_thresholds_S(u8* const p, u32* const p_pos, const struct CASP_lc_time_thresholds_S* const p_value);

void SA_Dec_struct_CASP_lcs_traject_plan_status_S(const u8* const p, u32* const p_pos, struct CASP_lcs_traject_plan_status_S* const p_value);

void SA_Enc_struct_CASP_lcs_traject_plan_status_S(u8* const p, u32* const p_pos, const struct CASP_lcs_traject_plan_status_S* const p_value);

void SA_Dec_struct_CASP_lka_traject_plan_status_S(const u8* const p, u32* const p_pos, struct CASP_lka_traject_plan_status_S* const p_value);

void SA_Enc_struct_CASP_lka_traject_plan_status_S(u8* const p, u32* const p_pos, const struct CASP_lka_traject_plan_status_S* const p_value);

void SA_Dec_struct_CASP_long_plan_status_S(const u8* const p, u32* const p_pos, struct CASP_long_plan_status_S* const p_value);

void SA_Enc_struct_CASP_long_plan_status_S(u8* const p, u32* const p_pos, const struct CASP_long_plan_status_S* const p_value);

void SA_Dec_struct_CASP_long_planning_S(const u8* const p, u32* const p_pos, struct CASP_long_planning_S* const p_value);

void SA_Enc_struct_CASP_long_planning_S(u8* const p, u32* const p_pos, const struct CASP_long_planning_S* const p_value);

void SA_Dec_struct_CASP_planned_path_S(const u8* const p, u32* const p_pos, struct CASP_planned_path_S* const p_value);

void SA_Enc_struct_CASP_planned_path_S(u8* const p, u32* const p_pos, const struct CASP_planned_path_S* const p_value);

enum CASP_planning_strategy_E SA_Dec_enum_CASP_planning_strategy_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_planning_strategy_E(u8* const p, u32* const p_pos, const enum CASP_planning_strategy_E value);

void SA_Dec_struct_CASP_planning_to_dmod_S(const u8* const p, u32* const p_pos, struct CASP_planning_to_dmod_S* const p_value);

void SA_Enc_struct_CASP_planning_to_dmod_S(u8* const p, u32* const p_pos, const struct CASP_planning_to_dmod_S* const p_value);

enum CASP_ropl_state_E SA_Dec_enum_CASP_ropl_state_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ropl_state_E(u8* const p, u32* const p_pos, const enum CASP_ropl_state_E value);

enum CASP_ropl_takeover_reason_E SA_Dec_enum_CASP_ropl_takeover_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_ropl_takeover_reason_E(u8* const p, u32* const p_pos, const enum CASP_ropl_takeover_reason_E value);

void SA_Dec_struct_CASP_route_plan_S(const u8* const p, u32* const p_pos, struct CASP_route_plan_S* const p_value);

void SA_Enc_struct_CASP_route_plan_S(u8* const p, u32* const p_pos, const struct CASP_route_plan_S* const p_value);

enum CASP_route_plan_case_E SA_Dec_enum_CASP_route_plan_case_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_route_plan_case_E(u8* const p, u32* const p_pos, const enum CASP_route_plan_case_E value);

void SA_Dec_struct_CASP_route_plan_status_S(const u8* const p, u32* const p_pos, struct CASP_route_plan_status_S* const p_value);

void SA_Enc_struct_CASP_route_plan_status_S(u8* const p, u32* const p_pos, const struct CASP_route_plan_status_S* const p_value);

void SA_Dec_struct_CASP_slca_hmi_output_S(const u8* const p, u32* const p_pos, struct CASP_slca_hmi_output_S* const p_value);

void SA_Enc_struct_CASP_slca_hmi_output_S(u8* const p, u32* const p_pos, const struct CASP_slca_hmi_output_S* const p_value);

void SA_Dec_struct_CASP_spd_lim_ctrl_dist_info_S(const u8* const p, u32* const p_pos, struct CASP_spd_lim_ctrl_dist_info_S* const p_value);

void SA_Enc_struct_CASP_spd_lim_ctrl_dist_info_S(u8* const p, u32* const p_pos, const struct CASP_spd_lim_ctrl_dist_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */
/* CASP_planning_to_dmod_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_planning_to_dmod_S */
u32 SERL_ADS_EncodeStruct_CASP_planning_to_dmod_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_planning_to_dmod_S* const p_value);

/* Decode function for CASP_planning_to_dmod_S */
u32 SERL_ADS_DecodeStruct_CASP_planning_to_dmod_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_planning_to_dmod_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_long_planning_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_long_planning_S */
u32 SERL_ADS_EncodeStruct_CASP_long_planning_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_planning_S* const p_value);

/* Decode function for CASP_long_planning_S */
u32 SERL_ADS_DecodeStruct_CASP_long_planning_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_planning_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_ess_planning_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_ess_planning_status_S */
u32 SERL_ADS_EncodeStruct_CASP_ess_planning_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_ess_planning_status_S* const p_value);

/* Decode function for CASP_ess_planning_status_S */
u32 SERL_ADS_DecodeStruct_CASP_ess_planning_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_ess_planning_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_emergency_steering_profile_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_emergency_steering_profile_S */
u32 SERL_ADS_EncodeStruct_CASP_emergency_steering_profile_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_emergency_steering_profile_S* const p_value);

/* Decode function for CASP_emergency_steering_profile_S */
u32 SERL_ADS_DecodeStruct_CASP_emergency_steering_profile_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_emergency_steering_profile_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lateral_planning_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lateral_planning_S */
u32 SERL_ADS_EncodeStruct_CASP_lateral_planning_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lateral_planning_S* const p_value);

/* Decode function for CASP_lateral_planning_S */
u32 SERL_ADS_DecodeStruct_CASP_lateral_planning_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lateral_planning_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lane_change_plan_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lane_change_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lane_change_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lane_change_plan_status_S* const p_value);

/* Decode function for CASP_lane_change_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lane_change_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lane_change_plan_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lka_traject_plan_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lka_traject_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lka_traject_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lka_traject_plan_status_S* const p_value);

/* Decode function for CASP_lka_traject_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lka_traject_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lka_traject_plan_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_lcs_traject_plan_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_lcs_traject_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_lcs_traject_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_lcs_traject_plan_status_S* const p_value);

/* Decode function for CASP_lcs_traject_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_lcs_traject_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_lcs_traject_plan_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_slca_hmi_output_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_slca_hmi_output_S */
u32 SERL_ADS_EncodeStruct_CASP_slca_hmi_output_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_slca_hmi_output_S* const p_value);

/* Decode function for CASP_slca_hmi_output_S */
u32 SERL_ADS_DecodeStruct_CASP_slca_hmi_output_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_slca_hmi_output_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_crossing_target_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_crossing_target_S */
u32 SERL_ADS_EncodeStruct_CASP_crossing_target_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_crossing_target_S* const p_value);

/* Decode function for CASP_crossing_target_S */
u32 SERL_ADS_DecodeStruct_CASP_crossing_target_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_crossing_target_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_long_plan_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_long_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_long_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_long_plan_status_S* const p_value);

/* Decode function for CASP_long_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_long_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_long_plan_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_route_plan_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_route_plan_S */
u32 SERL_ADS_EncodeStruct_CASP_route_plan_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_route_plan_S* const p_value);

/* Decode function for CASP_route_plan_S */
u32 SERL_ADS_DecodeStruct_CASP_route_plan_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_route_plan_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_route_plan_status_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_route_plan_status_S */
u32 SERL_ADS_EncodeStruct_CASP_route_plan_status_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_route_plan_status_S* const p_value);

/* Decode function for CASP_route_plan_status_S */
u32 SERL_ADS_DecodeStruct_CASP_route_plan_status_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_route_plan_status_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_PLN_H_ */
