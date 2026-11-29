
/* PRQA S 5630,5720 EOF */
/* << The descriptive body is derived from the name of a data structure. \
   So its name will follow the data structure name and the length will be longer than \
   the length of the data structure which can have a maximum of 31 bytes >> */

/* PRQA S 2217 EOF */
/* << The size of the code depends on the number of members defined in the cfgd structure and cannot be changed. >> */
#ifndef I_JSON_ENC_CFGD_ADSP_H
#define I_JSON_ENC_CFGD_ADSP_H

#include "spoc_jsn_hlp.h"
#include "dstdint.h"
#include "dstdbool.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*KEY: ACCF_cfg_S*/
#if (ACCF_W_ENABLE == F_DAS_ON)
void JSON_EncACCF_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ACCF_cfg_S* p_accf_cfg );
#endif /* #if (ACCF_W_ENABLE == F_DAS_ON) */

/*KEY: ALCD_cfg_S*/
#if (ALCD_W_ENABLE == F_DAS_ON)
void JSON_EncALCD_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ALCD_cfg_S* p_alcd_cfg );
#endif /* #if (ALCD_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_speed_thresh_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lcs_speed_thresh_cfg_S* p_alfu_lcs_speed_thresh_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_lane_recog_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_lane_recog_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lcs_lane_recog_cfg_S* p_alfu_lcs_lane_recog_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_handsoff_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_handsoff_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lcs_handsoff_cfg_S* p_alfu_lcs_handsoff_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_steering_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_steering_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lcs_steering_cfg_S* p_alfu_lcs_steering_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_preproc_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_preproc_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ALFU_lcs_preproc_cfg_S* p_alfu_lcs_preproc_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_lcs_cfg_S* p_alfu_lcs_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_steering_torque_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_steering_torque_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct ALFU_lka_steering_torque_cfg_S* p_alfu_lka_steering_torque_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_driver_operation_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_driver_operation_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct ALFU_lka_driver_operation_cfg_S* p_alfu_lka_driver_operation_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_operation_time_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_operation_time_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct ALFU_lka_operation_time_cfg_S* p_alfu_lka_operation_time_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_speed_ranges_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_speed_ranges_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lka_speed_ranges_cfg_S* p_alfu_lka_speed_ranges_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_vehicle_status_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_vehicle_status_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct ALFU_lka_vehicle_status_cfg_S* p_alfu_lka_vehicle_status_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_lane_width_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_lane_width_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_lane_width_cfg_S* p_alfu_lka_lane_width_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_host_in_lane_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_host_in_lane_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lka_host_in_lane_cfg_S* p_alfu_lka_host_in_lane_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_environment_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_environment_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ALFU_lka_environment_cfg_S* p_alfu_lka_environment_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_thresholds_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_thresholds_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_thresholds_cfg_S* p_alfu_lka_thresholds_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_ldw_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_ldw_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct ALFU_lka_ldw_cfg_S* p_alfu_lka_ldw_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_critical_modes_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_critical_modes_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_critical_modes_S* p_alfu_lka_critical_modes );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_dms_safety_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_dms_safety_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_dms_safety_cfg_S* p_alfu_lka_dms_safety_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_assistance_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_assistance_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_assistance_cfg_S* p_alfu_lka_assistance_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_eshil_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_eshil_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct ALFU_lka_eshil_cfg_S* p_alfu_lka_eshil_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_maneuver_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_maneuver_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lka_maneuver_cfg_S* p_alfu_lka_maneuver_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_lka_cfg_S* p_alfu_lka_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_slca_speed_thresh_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct ALFU_slca_speed_thresh_cfg_S* p_alfu_slca_speed_thresh_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_slca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct ALFU_slca_cfg_S* p_alfu_slca_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_arb_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_arb_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_arb_cfg_S* p_alfu_arb_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_hmi_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_hmi_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_hmi_cfg_S* p_alfu_hmi_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_gen_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_gen_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_gen_cfg_S* p_alfu_gen_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ALFU_cfg_S* p_alfu_cfg );
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_speed_limit_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_speed_limit_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DIVA_speed_limit_cfg_S* p_diva_speed_limit_cfg );
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_speed_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_set_speed_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DIVA_set_speed_cfg_S* p_diva_set_speed_cfg );
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_dist_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_set_dist_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DIVA_set_dist_cfg_S* p_diva_set_dist_cfg );
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct DIVA_cfg_S* p_diva_cfg );
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_pre_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_pre_overtake_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DRSM_pre_overtake_cfg_S* p_drsm_pre_overtake_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_post_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_post_overtake_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DRSM_post_overtake_cfg_S* p_drsm_post_overtake_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_oncoming_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_oncoming_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DRSM_oncoming_cfg_S* p_drsm_oncoming_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_highway_entry_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_highway_entry_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DRSM_highway_entry_cfg_S* p_drsm_highway_entry_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_shil_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_shil_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DRSM_shil_cfg_S* p_drsm_shil_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_dms_fault_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_dms_fault_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DRSM_dms_fault_cfg_S* p_drsm_dms_fault_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct DRSM_cfg_S* p_drsm_cfg );
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_headon_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void JSON_EncEFUL_headon_cfg_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct EFUL_headon_cfg_S* p_eful_headon_cfg );
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void JSON_EncEFUL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EFUL_cfg_S* p_eful_cfg );
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_low_control_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_low_control_config_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct EGOW_low_control_config_S* p_egow_low_control_config );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_design_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_design_cfg_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct EGOW_design_cfg_S* p_egow_design_cfg );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_in_out_range_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_in_out_range_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct EGOW_in_out_range_cfg_S* p_egow_in_out_range_cfg );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_driving_straight_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_driving_straight_config_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct EGOW_driving_straight_config_S* p_egow_driving_straight_config );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_yaw_rate_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_yaw_rate_config_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct EGOW_yaw_rate_config_S* p_egow_yaw_rate_config );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EGOW_cfg_S* p_egow_cfg );
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGPR_cfg_S*/
#if (EGPR_W_ENABLE == F_DAS_ON)
void JSON_EncEGPR_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EGPR_cfg_S* p_egpr_cfg );
#endif /* #if (EGPR_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_pli_range_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void JSON_EncELCH_pli_range_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct ELCH_pli_range_S* p_elch_pli_range );
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_cfg_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void JSON_EncELCH_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ELCH_cfg_S* p_elch_cfg );
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_common_lateral_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_common_lateral_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ELMO02_common_lateral_cfg_S* p_elmo02_common_lateral_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_lcs_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_lcs_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_lcs_specific_cfg_S* p_elmo02_lcs_specific_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_elk_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_elk_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_elk_specific_cfg_S* p_elmo02_elk_specific_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_acc_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_acc_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_acc_specific_cfg_S* p_elmo02_acc_specific_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_slca_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_slca_specific_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ELMO02_slca_specific_cfg_S* p_elmo02_slca_specific_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_ess_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_ess_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_ess_specific_cfg_S* p_elmo02_ess_specific_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_cfg_S( u8 *p,
                           struct SPOC_jsn_help_info_S* p_fill_info,
                           const bool_T is_array_but_not_first_member,
                           const struct ELMO02_cfg_S* p_elmo02_cfg );
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_lat_preparation_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void JSON_EncESAB_lat_preparation_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ESAB_lat_preparation_cfg_S* p_esab_lat_preparation_cfg );
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void JSON_EncESAB_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ESAB_cfg_S* p_esab_cfg );
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESPL_cfg_S*/
#if (ESPL_W_ENABLE == F_DAS_ON)
void JSON_EncESPL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ESPL_cfg_S* p_espl_cfg );
#endif /* #if (ESPL_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_acc_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_acc_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct FUSA_acc_cfg_S* p_fusa_acc_cfg );
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_handsoff_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_lcs_handsoff_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct FUSA_lcs_handsoff_cfg_S* p_fusa_lcs_handsoff_cfg );
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_lcs_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct FUSA_lcs_cfg_S* p_fusa_lcs_cfg );
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_data_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_cfg_data_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct FUSA_cfg_data_S* p_fusa_cfg_data );
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct FUSA_cfg_S* p_fusa_cfg );
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_low_control_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_low_control_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct HODL_low_control_cfg_S* p_hodl_low_control_cfg );
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_online_calib_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_online_calib_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct HODL_online_calib_cfg_S* p_hodl_online_calib_cfg );
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct HODL_cfg_S* p_hodl_cfg );
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODN_cfg_S*/
#if (HODN_W_ENABLE == F_DAS_ON)
void JSON_EncHODN_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct HODN_cfg_S* p_hodn_cfg );
#endif /* #if (HODN_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_curv_plan_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_curv_plan_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct LAAP_curv_plan_cfg_S* p_laap_curv_plan_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lcs_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_lcs_specific_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LAAP_lcs_specific_cfg_S* p_laap_lcs_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lka_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_lka_specific_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LAAP_lka_specific_cfg_S* p_laap_lka_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_shil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_shil_specific_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LAAP_shil_specific_cfg_S* p_laap_shil_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_slca_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_slca_specific_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LAAP_slca_specific_cfg_S* p_laap_slca_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_dshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_dshil_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LAAP_dshil_specific_cfg_S* p_laap_dshil_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_eshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_eshil_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LAAP_eshil_specific_cfg_S* p_laap_eshil_specific_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LAAP_cfg_S* p_laap_cfg );
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_core_parameters_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_core_parameters_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct LACT_core_parameters_S* p_lact_core_parameters );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_llc_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_llc_config_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct LACT_llc_config_S* p_lact_llc_config );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_rate_limiter_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_rate_limiter_config_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct LACT_rate_limiter_config_S* p_lact_rate_limiter_config );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_curv_based_limit_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_curv_based_limit_config_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct LACT_curv_based_limit_config_S* p_lact_curv_based_limit_config );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_adv_ramp_up_freeze_cfg_S*/
void JSON_EncLACT_adv_ramp_up_freeze_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct LACT_adv_ramp_up_freeze_cfg_S* p_lact_adv_ramp_up_freeze_cfg );

/*KEY: LACT_dtorq_based_ratio_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_dtorq_based_ratio_config_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct LACT_dtorq_based_ratio_config_S* p_lact_dtorq_based_ratio_config );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_usg_estimator_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_usg_estimator_config_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LACT_usg_estimator_config_S* p_lact_usg_estimator_config );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_dtorq_pos_err_lim_S*/
void JSON_EncLACT_dtorq_pos_err_lim_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LACT_dtorq_pos_err_lim_S* p_lact_dtorq_pos_err_lim );

/*KEY: LACT_cfg_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LACT_cfg_S* p_lact_cfg );
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dist_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_dist_ctrl_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_dist_ctrl_S* p_loct_dist_ctrl );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_vel_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_vel_ctrl_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct LOCT_vel_ctrl_S* p_loct_vel_ctrl );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_acct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_acct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_acct_config_S* p_loct_acct_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_curve_ctrl_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct LOCT_curve_ctrl_S* p_loct_curve_ctrl );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_crct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_crct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_crct_config_S* p_loct_crct_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_lsbg_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_lsbg_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_lsbg_config_S* p_loct_lsbg_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_lim_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_curve_lim_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_curve_lim_S* p_loct_curve_lim );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_sfct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_sfct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_sfct_config_S* p_loct_sfct_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_shared_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_shared_config_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct LOCT_shared_config_S* p_loct_shared_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trfl_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trfl_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_trfl_config_S* p_loct_trfl_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trapezoid_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trapezoid_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_trapezoid_S* p_loct_trapezoid );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_activation_logic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_activation_logic_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LOCT_activation_logic_S* p_loct_activation_logic );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_desired_stop_dist_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_desired_stop_dist_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LOCT_desired_stop_dist_S* p_loct_desired_stop_dist );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_tuning_factors_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_tuning_factors_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct LOCT_tuning_factors_S* p_loct_tuning_factors );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dive_in_control_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_dive_in_control_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct LOCT_dive_in_control_S* p_loct_dive_in_control );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_generic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trpz_generic_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOCT_trpz_generic_S* p_loct_trpz_generic );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trpz_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_trpz_config_S* p_loct_trpz_config );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_cfg_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOCT_cfg_S* p_loct_cfg );
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOTQ_cfg_S*/
#if (LOTQ_W_ENABLE == F_DAS_ON)
void JSON_EncLOTQ_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOTQ_cfg_S* p_lotq_cfg );
#endif /* #if (LOTQ_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_crossing_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_crossing_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOTR_crossing_cfg_S* p_lotr_crossing_cfg );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_lock_on_off_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_lock_on_off_range_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LOTR_lock_on_off_range_S* p_lotr_lock_on_off_range );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ego_path_conf_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_ego_path_conf_range_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct LOTR_ego_path_conf_range_S* p_lotr_ego_path_conf_range );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sncipv_lock_on_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_sncipv_lock_on_range_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_sncipv_lock_on_range_S* p_lotr_sncipv_lock_on_range );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_sncipv_obj_config_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_path_sncipv_obj_config_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct LOTR_path_sncipv_obj_config_S* p_lotr_path_sncipv_obj_config );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_based_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_radius_based_range_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LOTR_radius_based_range_S* p_lotr_radius_based_range );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_reachability_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_reachability_range_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LOTR_reachability_range_S* p_lotr_reachability_range );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_ahead_estimation_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_radius_ahead_estimation_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct LOTR_radius_ahead_estimation_S* p_lotr_radius_ahead_estimation );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_target_in_safety_distance_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_target_in_safety_distance_S( u8 *p,
                                               struct SPOC_jsn_help_info_S* p_fill_info,
                                               const bool_T is_array_but_not_first_member,
                                               const struct LOTR_target_in_safety_distance_S* p_lotr_target_in_safety_distance );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_ncipv_static_obj_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_path_ncipv_static_obj_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct LOTR_path_ncipv_static_obj_S* p_lotr_path_ncipv_static_obj );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ghost_filter_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_ghost_filter_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LOTR_ghost_filter_cfg_S* p_lotr_ghost_filter_cfg );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_pedestrian_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_pedestrian_selection_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_pedestrian_selection_S* p_lotr_pedestrian_selection );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sobj_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_sobj_selection_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct LOTR_sobj_selection_S* p_lotr_sobj_selection );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_multi_trgt_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_multi_trgt_selection_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_multi_trgt_selection_S* p_lotr_multi_trgt_selection );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_no_free_path_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_no_free_path_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOTR_no_free_path_S* p_lotr_no_free_path );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOTR_cfg_S* p_lotr_cfg );
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: MADE_cfg_S*/
#if (MADE_W_ENABLE == F_DAS_ON)
void JSON_EncMADE_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct MADE_cfg_S* p_made_cfg );
#endif /* #if (MADE_W_ENABLE == F_DAS_ON) */

/*KEY: OBEN_cfg_S*/
#if (OBEN_W_ENABLE == F_DAS_ON)
void JSON_EncOBEN_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct OBEN_cfg_S* p_oben_cfg );
#endif /* #if (OBEN_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_eshil_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct ONCD_eshil_cfg_S* p_oncd_eshil_cfg );
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_ca_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_ca_eshil_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct ONCD_ca_eshil_cfg_S* p_oncd_ca_eshil_cfg );
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ONCD_cfg_S* p_oncd_cfg );
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: RLES_cfg_S*/
#if (RLES_W_ENABLE == F_DAS_ON)
void JSON_EncRLES_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct RLES_cfg_S* p_rles_cfg );
#endif /* #if (RLES_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_splitting_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_splitting_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ROMO_lane_splitting_cfg_S* p_romo_lane_splitting_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_reconstruct_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_reconstruct_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_reconstruct_cfg_S* p_romo_lane_reconstruct_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_extrapolate_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_extrapolate_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_extrapolate_cfg_S* p_romo_lane_extrapolate_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_width_check_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_width_check_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_width_check_cfg_S* p_romo_lane_width_check_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwe_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_hwe_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ROMO_hwe_cfg_S* p_romo_hwe_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_Invalidation_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_Invalidation_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ROMO_Invalidation_cfg_S* p_romo_invalidation_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_road_events_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_road_events_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ROMO_road_events_cfg_S* p_romo_road_events_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwn_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_hwn_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ROMO_hwn_cfg_S* p_romo_hwn_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ROMO_cfg_S* p_romo_cfg );
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_proposal_eff_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_lc_proposal_eff_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ROPL_lc_proposal_eff_cfg_S* p_ropl_lc_proposal_eff_cfg );
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_req_check_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_lc_req_check_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ROPL_lc_req_check_cfg_S* p_ropl_lc_req_check_cfg );
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_traffic_fac_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_traffic_fac_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ROPL_traffic_fac_cfg_S* p_ropl_traffic_fac_cfg );
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ROPL_cfg_S* p_ropl_cfg );
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_general_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_general_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct SHIL_general_cfg_S* p_shil_general_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_boundary_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_boundary_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct SHIL_shift_for_boundary_cfg_S* p_shil_shift_for_boundary_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_vehicle_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_vehicle_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct SHIL_shift_for_vehicle_cfg_S* p_shil_shift_for_vehicle_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_obstacles_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_obstacles_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct SHIL_shift_for_obstacles_cfg_S* p_shil_shift_for_obstacles_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_wide_rd_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_wide_rd_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct SHIL_shift_wide_rd_cfg_S* p_shil_shift_wide_rd_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct SHIL_cfg_S* p_shil_cfg );
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pre_boost_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_pre_boost_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_pre_boost_cfg_S* p_trac_pre_boost_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_in_dist_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_speed_in_dist_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_speed_in_dist_cfg_S* p_trac_speed_in_dist_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_lim_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_speed_lim_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_speed_lim_cfg_S* p_trac_speed_lim_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_set_speed_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_set_speed_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_set_speed_cfg_S* p_trac_set_speed_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_curve_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_curve_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct TRAC_curve_cfg_S* p_trac_curve_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_gen_act_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct TRAC_stop_gen_act_cfg_S* p_trac_stop_gen_act_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_behavior_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_gen_behavior_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct TRAC_stop_gen_behavior_cfg_S* p_trac_stop_gen_behavior_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_act_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct TRAC_stop_no_stat_trg_act_cfg_S* p_trac_stop_no_stat_trg_act_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_bhr_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_bhr_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct TRAC_stop_no_stat_trg_bhr_cfg_S* p_trac_stop_no_stat_trg_bhr_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_deact_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_deact_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct TRAC_stop_no_stat_trg_deact_S* p_trac_stop_no_stat_trg_deact );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stopping_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct TRAC_stopping_cfg_S* p_trac_stopping_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_veh_plan_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_veh_plan_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct TRAC_veh_plan_S* p_trac_veh_plan );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ext_request_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_ext_request_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct TRAC_ext_request_S* p_trac_ext_request );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_undertake_prev_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_undertake_prev_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct TRAC_undertake_prev_S* p_trac_undertake_prev );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_constr_area_obj_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_constr_area_obj_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct TRAC_constr_area_obj_cfg_S* p_trac_constr_area_obj_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pedestrian_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_pedestrian_stopping_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct TRAC_pedestrian_stopping_cfg_S* p_trac_pedestrian_stopping_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_walking_pedestrian_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_walking_pedestrian_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct TRAC_walking_pedestrian_cfg_S* p_trac_walking_pedestrian_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ajd_lane_trgt_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_ajd_lane_trgt_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_ajd_lane_trgt_cfg_S* p_trac_ajd_lane_trgt_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_crossing_target_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_crossing_target_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct TRAC_crossing_target_S* p_trac_crossing_target );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_gen_intersect_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_gen_intersect_cfg_S* p_trac_gen_intersect_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_pred_acc_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_gen_pred_acc_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct TRAC_gen_pred_acc_cfg_S* p_trac_gen_pred_acc_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_giveway_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_giveway_intersect_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct TRAC_giveway_intersect_cfg_S* p_trac_giveway_intersect_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_intersect_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct TRAC_stop_intersect_cfg_S* p_trac_stop_intersect_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_xcross_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_xcross_intersect_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct TRAC_xcross_intersect_cfg_S* p_trac_xcross_intersect_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_toll_booth_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_toll_booth_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct TRAC_toll_booth_cfg_S* p_trac_toll_booth_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_roundabouts_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_roundabouts_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct TRAC_roundabouts_cfg_S* p_trac_roundabouts_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_hwe_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_hwe_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct TRAC_hwe_cfg_S* p_trac_hwe_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct TRAC_cfg_S* p_trac_cfg );
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRRU_cfg_S*/
#if (TRRU_W_ENABLE == F_DAS_ON)
void JSON_EncTRRU_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct TRRU_cfg_S* p_trru_cfg );
#endif /* #if (TRRU_W_ENABLE == F_DAS_ON) */

/*KEY: VEFO_cfg_S*/
#if (VEFO_W_ENABLE == F_DAS_ON)
void JSON_EncVEFO_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct VEFO_cfg_S* p_vefo_cfg );
#endif /* #if (VEFO_W_ENABLE == F_DAS_ON) */

/*KEY: CASP_ctrl_var_cfg_S*/
void JSON_EncCASP_ctrl_var_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct CASP_ctrl_var_cfg_S* p_casp_ctrl_var_cfg );

/*KEY: CASP_acc_var_cfg_S*/
void JSON_EncCASP_acc_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_acc_var_cfg_S* p_casp_acc_var_cfg );

/*KEY: CASP_lka_var_cfg_S*/
void JSON_EncCASP_lka_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_lka_var_cfg_S* p_casp_lka_var_cfg );

/*KEY: CASP_lcs_var_cfg_S*/
void JSON_EncCASP_lcs_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_lcs_var_cfg_S* p_casp_lcs_var_cfg );

/*KEY: CASP_emer_steer_var_cfg_S*/
void JSON_EncCASP_emer_steer_var_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct CASP_emer_steer_var_cfg_S* p_casp_emer_steer_var_cfg );

/*KEY: CASP_lat_func_var_cfg_S*/
void JSON_EncCASP_lat_func_var_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct CASP_lat_func_var_cfg_S* p_casp_lat_func_var_cfg );

/*KEY: CASP_func_var_cfg_S*/
void JSON_EncCASP_func_var_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct CASP_func_var_cfg_S* p_casp_func_var_cfg );

/*KEY: CASP_vehicle_dimensions_S*/
void JSON_EncCASP_vehicle_dimensions_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct CASP_vehicle_dimensions_S* p_casp_vehicle_dimensions );

/*KEY: CASP_vehicle_weights_S*/
void JSON_EncCASP_vehicle_weights_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct CASP_vehicle_weights_S* p_casp_vehicle_weights );

/*KEY: CASP_wheel_cfg_S*/
void JSON_EncCASP_wheel_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct CASP_wheel_cfg_S* p_casp_wheel_cfg );

/*KEY: CASP_variant_cfg_S*/
void JSON_EncCASP_variant_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_variant_cfg_S* p_casp_variant_cfg );

/*KEY: DADI_full_cfg_S*/
void JSON_EncDADI_full_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DADI_full_cfg_S* p_dadi_full_cfg );


void JSON_EncInPartsDADI_full_cfg_S(
    u8* const p,
    u8* const p_curr_struct_num,
    u16* const p_curr_struct_curr_chunk_id,
    bool_T* const p_is_complete,
    u16 *p_filled_chunk_size,
    struct SPOC_jsn_help_info_S* p_fill_info,
    const struct DADI_full_cfg_S* p_dapm_cfg);

#ifdef __cplusplus
}
#endif
#endif /* I_JSON_ENC_CFGD_ADSP_H */
