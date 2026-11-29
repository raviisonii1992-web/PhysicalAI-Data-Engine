#ifndef I_SERL_ADS_CASP_DRV_H_
#define I_SERL_ADS_CASP_DRV_H_

#include "casp_drv.h"


#ifdef __cplusplus
extern "C"{
#endif

void SA_Dec_struct_CASP_acc_speed_distance_info_S(const u8* const p, u32* const p_pos, struct CASP_acc_speed_distance_info_S* const p_value);

void SA_Enc_struct_CASP_acc_speed_distance_info_S(u8* const p, u32* const p_pos, const struct CASP_acc_speed_distance_info_S* const p_value);

enum CASP_dms_alert_sts_E SA_Dec_enum_CASP_dms_alert_sts_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_dms_alert_sts_E(u8* const p, u32* const p_pos, const enum CASP_dms_alert_sts_E value);

enum CASP_dms_cancel_reason_E SA_Dec_enum_CASP_dms_cancel_reason_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_dms_cancel_reason_E(u8* const p, u32* const p_pos, const enum CASP_dms_cancel_reason_E value);

void SA_Dec_struct_CASP_dms_driver_state_S(const u8* const p, u32* const p_pos, struct CASP_dms_driver_state_S* const p_value);

void SA_Enc_struct_CASP_dms_driver_state_S(u8* const p, u32* const p_pos, const struct CASP_dms_driver_state_S* const p_value);

enum CASP_driver_attentive_status_E SA_Dec_enum_CASP_driver_attentive_status_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_driver_attentive_status_E(u8* const p, u32* const p_pos, const enum CASP_driver_attentive_status_E value);

enum CASP_driver_maneuver_sts_E SA_Dec_enum_CASP_driver_maneuver_sts_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_driver_maneuver_sts_E(u8* const p, u32* const p_pos, const enum CASP_driver_maneuver_sts_E value);

void SA_Dec_struct_CASP_driver_state_S(const u8* const p, u32* const p_pos, struct CASP_driver_state_S* const p_value);

void SA_Enc_struct_CASP_driver_state_S(u8* const p, u32* const p_pos, const struct CASP_driver_state_S* const p_value);

void SA_Dec_struct_CASP_drsm_driver_state_S(const u8* const p, u32* const p_pos, struct CASP_drsm_driver_state_S* const p_value);

void SA_Enc_struct_CASP_drsm_driver_state_S(u8* const p, u32* const p_pos, const struct CASP_drsm_driver_state_S* const p_value);

enum CASP_drsm_maneuver_type_E SA_Dec_enum_CASP_drsm_maneuver_type_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_drsm_maneuver_type_E(u8* const p, u32* const p_pos, const enum CASP_drsm_maneuver_type_E value);

enum CASP_eyes_on_road_sts_E SA_Dec_enum_CASP_eyes_on_road_sts_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_eyes_on_road_sts_E(u8* const p, u32* const p_pos, const enum CASP_eyes_on_road_sts_E value);

enum CASP_occupant_consciousness_lvl_E SA_Dec_enum_CASP_occupant_consciousness_lvl_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_occupant_consciousness_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_consciousness_lvl_E value);

enum CASP_occupant_distraction_lvl_E SA_Dec_enum_CASP_occupant_distraction_lvl_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_occupant_distraction_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_distraction_lvl_E value);

enum CASP_occupant_drowsy_lvl_E SA_Dec_enum_CASP_occupant_drowsy_lvl_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_occupant_drowsy_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_drowsy_lvl_E value);

enum CASP_occupant_fatigue_lvl_E SA_Dec_enum_CASP_occupant_fatigue_lvl_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_occupant_fatigue_lvl_E(u8* const p, u32* const p_pos, const enum CASP_occupant_fatigue_lvl_E value);

enum CASP_relevant_maneuver_side_E SA_Dec_enum_CASP_relevant_maneuver_side_E(const u8* const p, u32* const p_pos);

void SA_Enc_enum_CASP_relevant_maneuver_side_E(u8* const p, u32* const p_pos, const enum CASP_relevant_maneuver_side_E value);
/* ---------------------------------------------------------------------------------- */
/* CASP_acc_speed_distance_info_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_acc_speed_distance_info_S */
u32 SERL_ADS_EncodeStruct_CASP_acc_speed_distance_info_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_acc_speed_distance_info_S* const p_value);

/* Decode function for CASP_acc_speed_distance_info_S */
u32 SERL_ADS_DecodeStruct_CASP_acc_speed_distance_info_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_acc_speed_distance_info_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_driver_state_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_driver_state_S* const p_value);

/* Decode function for CASP_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_driver_state_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_drsm_driver_state_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_drsm_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_drsm_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_drsm_driver_state_S* const p_value);

/* Decode function for CASP_drsm_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_drsm_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_drsm_driver_state_S* const p_value);
/* ---------------------------------------------------------------------------------- */


/* ---------------------------------------------------------------------------------- */
/* CASP_dms_driver_state_S */
/* ---------------------------------------------------------------------------------- */
/* Encode function for CASP_dms_driver_state_S */
u32 SERL_ADS_EncodeStruct_CASP_dms_driver_state_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct CASP_dms_driver_state_S* const p_value);

/* Decode function for CASP_dms_driver_state_S */
u32 SERL_ADS_DecodeStruct_CASP_dms_driver_state_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct CASP_dms_driver_state_S* const p_value);
/* ---------------------------------------------------------------------------------- */


#ifdef __cplusplus
}
#endif

#endif /* I_SERL_ADS_CASP_DRV_H_ */
