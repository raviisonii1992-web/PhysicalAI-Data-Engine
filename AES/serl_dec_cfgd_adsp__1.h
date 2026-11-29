
/* PRQA S 5630,5720 EOF */
/* << The descriptive body is derived from the name of a data structure. \
   So its name will follow the data structure name and the length will be longer than \
   the length of the data structure which can have a maximum of 31 bytes >> */

/* PRQA S 2217 EOF */
/* << The size of the code depends on the number of members defined in the cfgd structure and cannot be changed. >> */
#ifndef I_SERL_DEC_CFGD_ADSP_H
#define I_SERL_DEC_CFGD_ADSP_H

#include "dstdint.h"
#include "dapm_cfg.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*KEY: ACCF_cfg_S*/
#if (ACCF_W_ENABLE == F_DAS_ON)
void SERL_DecACCF_cfg_S(struct ACCF_cfg_S* p_accf_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ACCF_W_ENABLE == F_DAS_ON) */

/*KEY: ALCD_cfg_S*/
#if (ALCD_W_ENABLE == F_DAS_ON)
void SERL_DecALCD_cfg_S(struct ALCD_cfg_S* p_alcd_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ALCD_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_speed_thresh_cfg_S(struct ALFU_lcs_speed_thresh_cfg_S* p_alfu_lcs_speed_thresh_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_lane_recog_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_lane_recog_cfg_S(struct ALFU_lcs_lane_recog_cfg_S* p_alfu_lcs_lane_recog_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_handsoff_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_handsoff_cfg_S(struct ALFU_lcs_handsoff_cfg_S* p_alfu_lcs_handsoff_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_steering_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_steering_cfg_S(struct ALFU_lcs_steering_cfg_S* p_alfu_lcs_steering_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_preproc_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_preproc_cfg_S(struct ALFU_lcs_preproc_cfg_S* p_alfu_lcs_preproc_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_cfg_S(struct ALFU_lcs_cfg_S* p_alfu_lcs_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_steering_torque_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_steering_torque_cfg_S(struct ALFU_lka_steering_torque_cfg_S* p_alfu_lka_steering_torque_cfg,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_driver_operation_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_driver_operation_cfg_S(struct ALFU_lka_driver_operation_cfg_S* p_alfu_lka_driver_operation_cfg,
                                             const u8* p,
                                             u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_operation_time_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_operation_time_cfg_S(struct ALFU_lka_operation_time_cfg_S* p_alfu_lka_operation_time_cfg,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_speed_ranges_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_speed_ranges_cfg_S(struct ALFU_lka_speed_ranges_cfg_S* p_alfu_lka_speed_ranges_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_vehicle_status_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_vehicle_status_cfg_S(struct ALFU_lka_vehicle_status_cfg_S* p_alfu_lka_vehicle_status_cfg,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_lane_width_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_lane_width_cfg_S(struct ALFU_lka_lane_width_cfg_S* p_alfu_lka_lane_width_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_host_in_lane_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_host_in_lane_cfg_S(struct ALFU_lka_host_in_lane_cfg_S* p_alfu_lka_host_in_lane_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_environment_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_environment_cfg_S(struct ALFU_lka_environment_cfg_S* p_alfu_lka_environment_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_thresholds_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_thresholds_cfg_S(struct ALFU_lka_thresholds_cfg_S* p_alfu_lka_thresholds_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_ldw_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_ldw_cfg_S(struct ALFU_lka_ldw_cfg_S* p_alfu_lka_ldw_cfg,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_critical_modes_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_critical_modes_S(struct ALFU_lka_critical_modes_S* p_alfu_lka_critical_modes,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_dms_safety_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_dms_safety_cfg_S(struct ALFU_lka_dms_safety_cfg_S* p_alfu_lka_dms_safety_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_assistance_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_assistance_cfg_S(struct ALFU_lka_assistance_cfg_S* p_alfu_lka_assistance_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_eshil_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_eshil_cfg_S(struct ALFU_lka_eshil_cfg_S* p_alfu_lka_eshil_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_maneuver_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_maneuver_cfg_S(struct ALFU_lka_maneuver_cfg_S* p_alfu_lka_maneuver_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_cfg_S(struct ALFU_lka_cfg_S* p_alfu_lka_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_slca_speed_thresh_cfg_S(struct ALFU_slca_speed_thresh_cfg_S* p_alfu_slca_speed_thresh_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_slca_cfg_S(struct ALFU_slca_cfg_S* p_alfu_slca_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_arb_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_arb_cfg_S(struct ALFU_arb_cfg_S* p_alfu_arb_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_hmi_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_hmi_cfg_S(struct ALFU_hmi_cfg_S* p_alfu_hmi_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_gen_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_gen_cfg_S(struct ALFU_gen_cfg_S* p_alfu_gen_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_cfg_S(struct ALFU_cfg_S* p_alfu_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_speed_limit_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_speed_limit_cfg_S(struct DIVA_speed_limit_cfg_S* p_diva_speed_limit_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_speed_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_set_speed_cfg_S(struct DIVA_set_speed_cfg_S* p_diva_set_speed_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_dist_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_set_dist_cfg_S(struct DIVA_set_dist_cfg_S* p_diva_set_dist_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_cfg_S(struct DIVA_cfg_S* p_diva_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_pre_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_pre_overtake_cfg_S(struct DRSM_pre_overtake_cfg_S* p_drsm_pre_overtake_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_post_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_post_overtake_cfg_S(struct DRSM_post_overtake_cfg_S* p_drsm_post_overtake_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_oncoming_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_oncoming_cfg_S(struct DRSM_oncoming_cfg_S* p_drsm_oncoming_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_highway_entry_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_highway_entry_cfg_S(struct DRSM_highway_entry_cfg_S* p_drsm_highway_entry_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_shil_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_shil_cfg_S(struct DRSM_shil_cfg_S* p_drsm_shil_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_dms_fault_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_dms_fault_cfg_S(struct DRSM_dms_fault_cfg_S* p_drsm_dms_fault_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_cfg_S(struct DRSM_cfg_S* p_drsm_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_headon_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void SERL_DecEFUL_headon_cfg_S(struct EFUL_headon_cfg_S* p_eful_headon_cfg,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void SERL_DecEFUL_cfg_S(struct EFUL_cfg_S* p_eful_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_low_control_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_low_control_config_S(struct EGOW_low_control_config_S* p_egow_low_control_config,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_design_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_design_cfg_S(struct EGOW_design_cfg_S* p_egow_design_cfg,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_in_out_range_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_in_out_range_cfg_S(struct EGOW_in_out_range_cfg_S* p_egow_in_out_range_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_driving_straight_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_driving_straight_config_S(struct EGOW_driving_straight_config_S* p_egow_driving_straight_config,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_yaw_rate_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_yaw_rate_config_S(struct EGOW_yaw_rate_config_S* p_egow_yaw_rate_config,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_cfg_S(struct EGOW_cfg_S* p_egow_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGPR_cfg_S*/
#if (EGPR_W_ENABLE == F_DAS_ON)
void SERL_DecEGPR_cfg_S(struct EGPR_cfg_S* p_egpr_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (EGPR_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_pli_range_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void SERL_DecELCH_pli_range_S(struct ELCH_pli_range_S* p_elch_pli_range,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_cfg_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void SERL_DecELCH_cfg_S(struct ELCH_cfg_S* p_elch_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_common_lateral_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_common_lateral_cfg_S(struct ELMO02_common_lateral_cfg_S* p_elmo02_common_lateral_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_lcs_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_lcs_specific_cfg_S(struct ELMO02_lcs_specific_cfg_S* p_elmo02_lcs_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_elk_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_elk_specific_cfg_S(struct ELMO02_elk_specific_cfg_S* p_elmo02_elk_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_acc_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_acc_specific_cfg_S(struct ELMO02_acc_specific_cfg_S* p_elmo02_acc_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_slca_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_slca_specific_cfg_S(struct ELMO02_slca_specific_cfg_S* p_elmo02_slca_specific_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_ess_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_ess_specific_cfg_S(struct ELMO02_ess_specific_cfg_S* p_elmo02_ess_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_cfg_S(struct ELMO02_cfg_S* p_elmo02_cfg,
                          const u8* p,
                          u32* p_pos);
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_lat_preparation_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void SERL_DecESAB_lat_preparation_cfg_S(struct ESAB_lat_preparation_cfg_S* p_esab_lat_preparation_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void SERL_DecESAB_cfg_S(struct ESAB_cfg_S* p_esab_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESPL_cfg_S*/
#if (ESPL_W_ENABLE == F_DAS_ON)
void SERL_DecESPL_cfg_S(struct ESPL_cfg_S* p_espl_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ESPL_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_acc_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_acc_cfg_S(struct FUSA_acc_cfg_S* p_fusa_acc_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_handsoff_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_lcs_handsoff_cfg_S(struct FUSA_lcs_handsoff_cfg_S* p_fusa_lcs_handsoff_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_lcs_cfg_S(struct FUSA_lcs_cfg_S* p_fusa_lcs_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_data_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_cfg_data_S(struct FUSA_cfg_data_S* p_fusa_cfg_data,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_cfg_S(struct FUSA_cfg_S* p_fusa_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_low_control_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_low_control_cfg_S(struct HODL_low_control_cfg_S* p_hodl_low_control_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_online_calib_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_online_calib_cfg_S(struct HODL_online_calib_cfg_S* p_hodl_online_calib_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_cfg_S(struct HODL_cfg_S* p_hodl_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODN_cfg_S*/
#if (HODN_W_ENABLE == F_DAS_ON)
void SERL_DecHODN_cfg_S(struct HODN_cfg_S* p_hodn_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (HODN_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_curv_plan_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_curv_plan_cfg_S(struct LAAP_curv_plan_cfg_S* p_laap_curv_plan_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lcs_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_lcs_specific_cfg_S(struct LAAP_lcs_specific_cfg_S* p_laap_lcs_specific_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lka_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_lka_specific_cfg_S(struct LAAP_lka_specific_cfg_S* p_laap_lka_specific_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_shil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_shil_specific_cfg_S(struct LAAP_shil_specific_cfg_S* p_laap_shil_specific_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_slca_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_slca_specific_cfg_S(struct LAAP_slca_specific_cfg_S* p_laap_slca_specific_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_dshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_dshil_specific_cfg_S(struct LAAP_dshil_specific_cfg_S* p_laap_dshil_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_eshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_eshil_specific_cfg_S(struct LAAP_eshil_specific_cfg_S* p_laap_eshil_specific_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_cfg_S(struct LAAP_cfg_S* p_laap_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_core_parameters_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_core_parameters_S(struct LACT_core_parameters_S* p_lact_core_parameters,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_llc_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_llc_config_S(struct LACT_llc_config_S* p_lact_llc_config,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_rate_limiter_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_rate_limiter_config_S(struct LACT_rate_limiter_config_S* p_lact_rate_limiter_config,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_curv_based_limit_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_curv_based_limit_config_S(struct LACT_curv_based_limit_config_S* p_lact_curv_based_limit_config,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_adv_ramp_up_freeze_cfg_S*/
void SERL_DecLACT_adv_ramp_up_freeze_cfg_S(struct LACT_adv_ramp_up_freeze_cfg_S* p_lact_adv_ramp_up_freeze_cfg,
                                           const u8* p,
                                           u32* p_pos);

/*KEY: LACT_dtorq_based_ratio_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_dtorq_based_ratio_config_S(struct LACT_dtorq_based_ratio_config_S* p_lact_dtorq_based_ratio_config,
                                             const u8* p,
                                             u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_usg_estimator_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_usg_estimator_config_S(struct LACT_usg_estimator_config_S* p_lact_usg_estimator_config,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_dtorq_pos_err_lim_S*/
void SERL_DecLACT_dtorq_pos_err_lim_S(struct LACT_dtorq_pos_err_lim_S* p_lact_dtorq_pos_err_lim,
                                      const u8* p,
                                      u32* p_pos);

/*KEY: LACT_cfg_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_cfg_S(struct LACT_cfg_S* p_lact_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dist_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_dist_ctrl_S(struct LOCT_dist_ctrl_S* p_loct_dist_ctrl,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_vel_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_vel_ctrl_S(struct LOCT_vel_ctrl_S* p_loct_vel_ctrl,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_acct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_acct_config_S(struct LOCT_acct_config_S* p_loct_acct_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_curve_ctrl_S(struct LOCT_curve_ctrl_S* p_loct_curve_ctrl,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_crct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_crct_config_S(struct LOCT_crct_config_S* p_loct_crct_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_lsbg_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_lsbg_config_S(struct LOCT_lsbg_config_S* p_loct_lsbg_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_lim_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_curve_lim_S(struct LOCT_curve_lim_S* p_loct_curve_lim,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_sfct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_sfct_config_S(struct LOCT_sfct_config_S* p_loct_sfct_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_shared_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_shared_config_S(struct LOCT_shared_config_S* p_loct_shared_config,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trfl_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trfl_config_S(struct LOCT_trfl_config_S* p_loct_trfl_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trapezoid_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trapezoid_S(struct LOCT_trapezoid_S* p_loct_trapezoid,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_activation_logic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_activation_logic_S(struct LOCT_activation_logic_S* p_loct_activation_logic,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_desired_stop_dist_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_desired_stop_dist_S(struct LOCT_desired_stop_dist_S* p_loct_desired_stop_dist,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_tuning_factors_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_tuning_factors_S(struct LOCT_tuning_factors_S* p_loct_tuning_factors,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dive_in_control_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_dive_in_control_S(struct LOCT_dive_in_control_S* p_loct_dive_in_control,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_generic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trpz_generic_S(struct LOCT_trpz_generic_S* p_loct_trpz_generic,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trpz_config_S(struct LOCT_trpz_config_S* p_loct_trpz_config,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_cfg_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_cfg_S(struct LOCT_cfg_S* p_loct_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOTQ_cfg_S*/
#if (LOTQ_W_ENABLE == F_DAS_ON)
void SERL_DecLOTQ_cfg_S(struct LOTQ_cfg_S* p_lotq_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (LOTQ_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_crossing_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_crossing_cfg_S(struct LOTR_crossing_cfg_S* p_lotr_crossing_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_lock_on_off_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_lock_on_off_range_S(struct LOTR_lock_on_off_range_S* p_lotr_lock_on_off_range,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ego_path_conf_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_ego_path_conf_range_S(struct LOTR_ego_path_conf_range_S* p_lotr_ego_path_conf_range,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sncipv_lock_on_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_sncipv_lock_on_range_S(struct LOTR_sncipv_lock_on_range_S* p_lotr_sncipv_lock_on_range,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_sncipv_obj_config_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_path_sncipv_obj_config_S(struct LOTR_path_sncipv_obj_config_S* p_lotr_path_sncipv_obj_config,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_based_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_radius_based_range_S(struct LOTR_radius_based_range_S* p_lotr_radius_based_range,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_reachability_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_reachability_range_S(struct LOTR_reachability_range_S* p_lotr_reachability_range,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_ahead_estimation_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_radius_ahead_estimation_S(struct LOTR_radius_ahead_estimation_S* p_lotr_radius_ahead_estimation,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_target_in_safety_distance_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_target_in_safety_distance_S(struct LOTR_target_in_safety_distance_S* p_lotr_target_in_safety_distance,
                                              const u8* p,
                                              u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_ncipv_static_obj_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_path_ncipv_static_obj_S(struct LOTR_path_ncipv_static_obj_S* p_lotr_path_ncipv_static_obj,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ghost_filter_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_ghost_filter_cfg_S(struct LOTR_ghost_filter_cfg_S* p_lotr_ghost_filter_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_pedestrian_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_pedestrian_selection_S(struct LOTR_pedestrian_selection_S* p_lotr_pedestrian_selection,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sobj_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_sobj_selection_S(struct LOTR_sobj_selection_S* p_lotr_sobj_selection,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_multi_trgt_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_multi_trgt_selection_S(struct LOTR_multi_trgt_selection_S* p_lotr_multi_trgt_selection,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_no_free_path_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_no_free_path_S(struct LOTR_no_free_path_S* p_lotr_no_free_path,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_cfg_S(struct LOTR_cfg_S* p_lotr_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: MADE_cfg_S*/
#if (MADE_W_ENABLE == F_DAS_ON)
void SERL_DecMADE_cfg_S(struct MADE_cfg_S* p_made_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (MADE_W_ENABLE == F_DAS_ON) */

/*KEY: OBEN_cfg_S*/
#if (OBEN_W_ENABLE == F_DAS_ON)
void SERL_DecOBEN_cfg_S(struct OBEN_cfg_S* p_oben_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (OBEN_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_eshil_cfg_S(struct ONCD_eshil_cfg_S* p_oncd_eshil_cfg,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_ca_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_ca_eshil_cfg_S(struct ONCD_ca_eshil_cfg_S* p_oncd_ca_eshil_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_cfg_S(struct ONCD_cfg_S* p_oncd_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: RLES_cfg_S*/
#if (RLES_W_ENABLE == F_DAS_ON)
void SERL_DecRLES_cfg_S(struct RLES_cfg_S* p_rles_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (RLES_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_splitting_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_splitting_cfg_S(struct ROMO_lane_splitting_cfg_S* p_romo_lane_splitting_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_reconstruct_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_reconstruct_cfg_S(struct ROMO_lane_reconstruct_cfg_S* p_romo_lane_reconstruct_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_extrapolate_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_extrapolate_cfg_S(struct ROMO_lane_extrapolate_cfg_S* p_romo_lane_extrapolate_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_width_check_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_width_check_cfg_S(struct ROMO_lane_width_check_cfg_S* p_romo_lane_width_check_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwe_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_hwe_cfg_S(struct ROMO_hwe_cfg_S* p_romo_hwe_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_Invalidation_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_Invalidation_cfg_S(struct ROMO_Invalidation_cfg_S* p_romo_invalidation_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_road_events_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_road_events_cfg_S(struct ROMO_road_events_cfg_S* p_romo_road_events_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwn_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_hwn_cfg_S(struct ROMO_hwn_cfg_S* p_romo_hwn_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_cfg_S(struct ROMO_cfg_S* p_romo_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_proposal_eff_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_lc_proposal_eff_cfg_S(struct ROPL_lc_proposal_eff_cfg_S* p_ropl_lc_proposal_eff_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_req_check_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_lc_req_check_cfg_S(struct ROPL_lc_req_check_cfg_S* p_ropl_lc_req_check_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_traffic_fac_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_traffic_fac_cfg_S(struct ROPL_traffic_fac_cfg_S* p_ropl_traffic_fac_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_cfg_S(struct ROPL_cfg_S* p_ropl_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_general_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_general_cfg_S(struct SHIL_general_cfg_S* p_shil_general_cfg,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_boundary_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_boundary_cfg_S(struct SHIL_shift_for_boundary_cfg_S* p_shil_shift_for_boundary_cfg,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_vehicle_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_vehicle_cfg_S(struct SHIL_shift_for_vehicle_cfg_S* p_shil_shift_for_vehicle_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_obstacles_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_obstacles_cfg_S(struct SHIL_shift_for_obstacles_cfg_S* p_shil_shift_for_obstacles_cfg,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_wide_rd_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_wide_rd_cfg_S(struct SHIL_shift_wide_rd_cfg_S* p_shil_shift_wide_rd_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_cfg_S(struct SHIL_cfg_S* p_shil_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pre_boost_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_pre_boost_cfg_S(struct TRAC_pre_boost_cfg_S* p_trac_pre_boost_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_in_dist_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_speed_in_dist_cfg_S(struct TRAC_speed_in_dist_cfg_S* p_trac_speed_in_dist_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_lim_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_speed_lim_cfg_S(struct TRAC_speed_lim_cfg_S* p_trac_speed_lim_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_set_speed_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_set_speed_cfg_S(struct TRAC_set_speed_cfg_S* p_trac_set_speed_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_curve_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_curve_cfg_S(struct TRAC_curve_cfg_S* p_trac_curve_cfg,
                              const u8* p,
                              u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_gen_act_cfg_S(struct TRAC_stop_gen_act_cfg_S* p_trac_stop_gen_act_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_behavior_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_gen_behavior_cfg_S(struct TRAC_stop_gen_behavior_cfg_S* p_trac_stop_gen_behavior_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_act_cfg_S(struct TRAC_stop_no_stat_trg_act_cfg_S* p_trac_stop_no_stat_trg_act_cfg,
                                             const u8* p,
                                             u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_bhr_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_bhr_cfg_S(struct TRAC_stop_no_stat_trg_bhr_cfg_S* p_trac_stop_no_stat_trg_bhr_cfg,
                                             const u8* p,
                                             u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_deact_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_deact_S(struct TRAC_stop_no_stat_trg_deact_S* p_trac_stop_no_stat_trg_deact,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stopping_cfg_S(struct TRAC_stopping_cfg_S* p_trac_stopping_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_veh_plan_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_veh_plan_S(struct TRAC_veh_plan_S* p_trac_veh_plan,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ext_request_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_ext_request_S(struct TRAC_ext_request_S* p_trac_ext_request,
                                const u8* p,
                                u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_undertake_prev_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_undertake_prev_S(struct TRAC_undertake_prev_S* p_trac_undertake_prev,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_constr_area_obj_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_constr_area_obj_cfg_S(struct TRAC_constr_area_obj_cfg_S* p_trac_constr_area_obj_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pedestrian_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_pedestrian_stopping_cfg_S(struct TRAC_pedestrian_stopping_cfg_S* p_trac_pedestrian_stopping_cfg,
                                            const u8* p,
                                            u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_walking_pedestrian_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_walking_pedestrian_cfg_S(struct TRAC_walking_pedestrian_cfg_S* p_trac_walking_pedestrian_cfg,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ajd_lane_trgt_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_ajd_lane_trgt_cfg_S(struct TRAC_ajd_lane_trgt_cfg_S* p_trac_ajd_lane_trgt_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_crossing_target_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_crossing_target_S(struct TRAC_crossing_target_S* p_trac_crossing_target,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_gen_intersect_cfg_S(struct TRAC_gen_intersect_cfg_S* p_trac_gen_intersect_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_pred_acc_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_gen_pred_acc_cfg_S(struct TRAC_gen_pred_acc_cfg_S* p_trac_gen_pred_acc_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_giveway_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_giveway_intersect_cfg_S(struct TRAC_giveway_intersect_cfg_S* p_trac_giveway_intersect_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_intersect_cfg_S(struct TRAC_stop_intersect_cfg_S* p_trac_stop_intersect_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_xcross_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_xcross_intersect_cfg_S(struct TRAC_xcross_intersect_cfg_S* p_trac_xcross_intersect_cfg,
                                         const u8* p,
                                         u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_toll_booth_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_toll_booth_cfg_S(struct TRAC_toll_booth_cfg_S* p_trac_toll_booth_cfg,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_roundabouts_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_roundabouts_cfg_S(struct TRAC_roundabouts_cfg_S* p_trac_roundabouts_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_hwe_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_hwe_cfg_S(struct TRAC_hwe_cfg_S* p_trac_hwe_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_cfg_S(struct TRAC_cfg_S* p_trac_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRRU_cfg_S*/
#if (TRRU_W_ENABLE == F_DAS_ON)
void SERL_DecTRRU_cfg_S(struct TRRU_cfg_S* p_trru_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (TRRU_W_ENABLE == F_DAS_ON) */

/*KEY: VEFO_cfg_S*/
#if (VEFO_W_ENABLE == F_DAS_ON)
void SERL_DecVEFO_cfg_S(struct VEFO_cfg_S* p_vefo_cfg,
                        const u8* p,
                        u32* p_pos);
#endif /* #if (VEFO_W_ENABLE == F_DAS_ON) */

/*KEY: CASP_ctrl_var_cfg_S*/
void SERL_DecCASP_ctrl_var_cfg_S(struct CASP_ctrl_var_cfg_S* p_casp_ctrl_var_cfg,
                                 const u8* p,
                                 u32* p_pos);

/*KEY: CASP_acc_var_cfg_S*/
void SERL_DecCASP_acc_var_cfg_S(struct CASP_acc_var_cfg_S* p_casp_acc_var_cfg,
                                const u8* p,
                                u32* p_pos);

/*KEY: CASP_lka_var_cfg_S*/
void SERL_DecCASP_lka_var_cfg_S(struct CASP_lka_var_cfg_S* p_casp_lka_var_cfg,
                                const u8* p,
                                u32* p_pos);

/*KEY: CASP_lcs_var_cfg_S*/
void SERL_DecCASP_lcs_var_cfg_S(struct CASP_lcs_var_cfg_S* p_casp_lcs_var_cfg,
                                const u8* p,
                                u32* p_pos);

/*KEY: CASP_emer_steer_var_cfg_S*/
void SERL_DecCASP_emer_steer_var_cfg_S(struct CASP_emer_steer_var_cfg_S* p_casp_emer_steer_var_cfg,
                                       const u8* p,
                                       u32* p_pos);

/*KEY: CASP_lat_func_var_cfg_S*/
void SERL_DecCASP_lat_func_var_cfg_S(struct CASP_lat_func_var_cfg_S* p_casp_lat_func_var_cfg,
                                     const u8* p,
                                     u32* p_pos);

/*KEY: CASP_func_var_cfg_S*/
void SERL_DecCASP_func_var_cfg_S(struct CASP_func_var_cfg_S* p_casp_func_var_cfg,
                                 const u8* p,
                                 u32* p_pos);

/*KEY: CASP_vehicle_dimensions_S*/
void SERL_DecCASP_vehicle_dimensions_S(struct CASP_vehicle_dimensions_S* p_casp_vehicle_dimensions,
                                       const u8* p,
                                       u32* p_pos);

/*KEY: CASP_vehicle_weights_S*/
void SERL_DecCASP_vehicle_weights_S(struct CASP_vehicle_weights_S* p_casp_vehicle_weights,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: CASP_wheel_cfg_S*/
void SERL_DecCASP_wheel_cfg_S(struct CASP_wheel_cfg_S* p_casp_wheel_cfg,
                              const u8* p,
                              u32* p_pos);

/*KEY: CASP_variant_cfg_S*/
void SERL_DecCASP_variant_cfg_S(struct CASP_variant_cfg_S* p_casp_variant_cfg,
                                const u8* p,
                                u32* p_pos);

/*KEY: DADI_full_cfg_S*/
void SERL_DecDADI_full_cfg_S(struct DADI_full_cfg_S* p_dadi_full_cfg,
                             const u8* p,
                             u32* p_pos);
#ifdef __cplusplus
}
#endif
#endif /* I_SERL_DEC_CFGD_H */
