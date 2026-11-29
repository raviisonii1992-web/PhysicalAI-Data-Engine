
/* PRQA S 5630,5720 EOF */
/* << The descriptive body is derived from the name of a data structure. \
   So its name will follow the data structure name and the length will be longer than \
   the length of the data structure which can have a maximum of 31 bytes >> */

/* PRQA S 2217 EOF */
/* << The size of the code depends on the number of members defined in the cfgd structure and cannot be changed. >> */
#ifndef I_JSON_ENC_CFGD_H
#define I_JSON_ENC_CFGD_H

#include "spoc_jsn_hlp.h"
#include "dstdint.h"
#include "dstdbool.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*KEY: DAPM_vehicle_cfg_S*/
void JSON_EncDAPM_vehicle_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_vehicle_cfg_S* p_dapm_vehicle_cfg );

/*KEY: DAPM_num_sectors_S*/
void JSON_EncDAPM_num_sectors_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_num_sectors_S* p_dapm_num_sectors );

/*KEY: DAPM_us_num_sensors_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void JSON_EncDAPM_us_num_sensors_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_us_num_sensors_S* p_dapm_us_num_sensors );
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_us_sensor_S*/
void JSON_EncDAPM_us_sensor_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct DAPM_us_sensor_S* p_dapm_us_sensor );

/*KEY: DAPM_us_sensor_cfg_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void JSON_EncDAPM_us_sensor_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_us_sensor_cfg_S* p_dapm_us_sensor_cfg );
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_distances_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_distances_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_distances_cfg_S* p_dapm_distances_cfg );
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_sensor_src_filter_S*/
void JSON_EncDAPM_sensor_src_filter_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DAPM_sensor_src_filter_S* p_dapm_sensor_src_filter );

/*KEY: DAPM_reserved_S*/
void JSON_EncDAPM_reserved_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_reserved_S* p_dapm_reserved );

/*KEY: DAPM_path_follow_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void JSON_EncDAPM_path_follow_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_path_follow_cfg_S* p_dapm_path_follow_cfg );
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_sensor_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_sensor_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_ddp_sensor_S* p_dapm_ddp_sensor );
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_door_hinge_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_door_hinge_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_ddp_door_hinge_S* p_dapm_ddp_door_hinge );
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_distances_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_distances_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DAPM_ddp_distances_cfg_S* p_dapm_ddp_distances_cfg );
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Config_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
void JSON_EncUSV_Config_S( u8 *p,
                           struct SPOC_jsn_help_info_S* p_fill_info,
                           const bool_T is_array_but_not_first_member,
                           const struct USV_Config_S* p_usv_config );
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)) */

/*KEY: DAPM_door_sensor_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_door_sensor_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_door_sensor_S* p_dapm_door_sensor );
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_us_sensor_door_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_us_sensor_door_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_us_sensor_door_cfg_S* p_dapm_us_sensor_door_cfg );
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: USV_door_Config_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncUSV_door_Config_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct USV_door_Config_S* p_usv_door_config );
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_door_distances_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_door_distances_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_door_distances_cfg_S* p_dapm_door_distances_cfg );
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_sens_mapping_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
void JSON_EncDAPM_sens_mapping_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_sens_mapping_S* p_dapm_sens_mapping );
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON)) */

/*KEY: DAPM_door_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_door_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_door_cfg_S* p_dapm_door_cfg );
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Bsd_Config_S*/
void JSON_EncUSV_Bsd_Config_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct USV_Bsd_Config_S* p_usv_bsd_config );

/*KEY: DAPM_dapm_cfg_S*/
void JSON_EncDAPM_dapm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dapm_cfg_S* p_dapm_dapm_cfg );

/*KEY: DAPM_sect_acoustical_cfg_S*/
void JSON_EncDAPM_sect_acoustical_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_sect_acoustical_cfg_S* p_dapm_sect_acoustical_cfg );

/*KEY: DAPM_sect_graphical_cfg_S*/
void JSON_EncDAPM_sect_graphical_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_sect_graphical_cfg_S* p_dapm_sect_graphical_cfg );

/*KEY: DAPM_sect_trend_cfg_S*/
void JSON_EncDAPM_sect_trend_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_sect_trend_cfg_S* p_dapm_sect_trend_cfg );

/*KEY: DAPM_sect_tube_cfg_S*/
void JSON_EncDAPM_sect_tube_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_sect_tube_cfg_S* p_dapm_sect_tube_cfg );

/*KEY: DAPM_sect_shift_cfg_S*/
void JSON_EncDAPM_sect_shift_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_sect_shift_cfg_S* p_dapm_sect_shift_cfg );

/*KEY: DAPM_sect_cfg_S*/
void JSON_EncDAPM_sect_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sect_cfg_S* p_dapm_sect_cfg );

/*KEY: DAPM_sect_hysteresis_cfg_S*/
void JSON_EncDAPM_sect_hysteresis_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_sect_hysteresis_cfg_S* p_dapm_sect_hysteresis_cfg );

/*KEY: DAPM_sect_point_S*/
void JSON_EncDAPM_sect_point_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_sect_point_S* p_dapm_sect_point );

/*KEY: DAPM_sect_layout_cfg_S*/
void JSON_EncDAPM_sect_layout_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_sect_layout_cfg_S* p_dapm_sect_layout_cfg );

/*KEY: DAPM_vdim_cfg_S*/
#if (F_DAS_SECTOR_1 == F_DAS_ON)
void JSON_EncDAPM_vdim_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vdim_cfg_S* p_dapm_vdim_cfg );
#endif /* #if (F_DAS_SECTOR_1 == F_DAS_ON) */

/*KEY: DAPM_dsfe_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void JSON_EncDAPM_dsfe_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dsfe_cfg_S* p_dapm_dsfe_cfg );
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_sai_nse_det_cfg_S*/
void JSON_EncDAPM_sai_nse_det_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_sai_nse_det_cfg_S* p_dapm_sai_nse_det_cfg );

/*KEY: DAPM_sai_cfg_S*/
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
void JSON_EncDAPM_sai_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_sai_cfg_S* p_dapm_sai_cfg );
#endif /* #if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON) */

/*KEY: DAPM_ULFC_sgw_blend_out_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
void JSON_EncDAPM_ULFC_sgw_blend_out_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct DAPM_ULFC_sgw_blend_out_cfg_S* p_dapm_ulfc_sgw_blend_out_cfg );
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)) */

/*KEY: DAPM_ULFC_blend_out_S*/
void JSON_EncDAPM_ULFC_blend_out_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_ULFC_blend_out_S* p_dapm_ulfc_blend_out );

/*KEY: DAPM_bsda_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void JSON_EncDAPM_bsda_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsda_cfg_S* p_dapm_bsda_cfg );
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_USFC_ice_mud_cfg_S*/
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
void JSON_EncDAPM_USFC_ice_mud_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_USFC_ice_mud_cfg_S* p_dapm_usfc_ice_mud_cfg );
#endif /* #if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) */

/*KEY: DAPM_USFC_misalignment_cfg_S*/
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
void JSON_EncDAPM_USFC_misalignment_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_USFC_misalignment_cfg_S* p_dapm_usfc_misalignment_cfg );
#endif /* #if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON) */

/*KEY: DAPM_ulfm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_ulfm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ulfm_cfg_S* p_dapm_ulfm_cfg );
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_bsd_lps_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void JSON_EncDAPM_bsd_lps_offset( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_bsd_lps_offset* p_dapm_bsd_lps_offset );
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_bsd_lpe_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void JSON_EncDAPM_bsd_lpe_offset( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_bsd_lpe_offset* p_dapm_bsd_lpe_offset );
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_thresholds_S*/
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
void JSON_EncDAPM_thresholds_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_thresholds_S* p_dapm_thresholds );
#endif /* #if (F_DAS_ULSD_AK_1 == F_DAS_ON) */

/*KEY: DAPM_hp_thresholds_S*/
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
void JSON_EncDAPM_hp_thresholds_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_hp_thresholds_S* p_dapm_hp_thresholds );
#endif /* #if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON) */

/*KEY: DAPM_temperature_hyst_S*/
void JSON_EncDAPM_temperature_hyst_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_temperature_hyst_S* p_dapm_temperature_hyst );

/*KEY: DAPM_speed_hyst_360_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
void JSON_EncDAPM_speed_hyst_360_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_speed_hyst_360_S* p_dapm_speed_hyst_360 );
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON) */

/*KEY: DAPM_speed_hyst_fms_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
void JSON_EncDAPM_speed_hyst_fms_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_speed_hyst_fms_S* p_dapm_speed_hyst_fms );
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON) */

/*KEY: DAPM_ulsm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_ulsm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ulsm_cfg_S* p_dapm_ulsm_cfg );
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_fusl_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_fusl_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_fusl_cfg_S* p_dapm_fusl_cfg );
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_loha_to_maze_cfg_S*/
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
void JSON_EncDAPM_loha_to_maze_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_loha_to_maze_cfg_S* p_dapm_loha_to_maze_cfg );
#endif /* #if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON) */

/*KEY: DAPM_objm_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_objm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_objm_cfg_S* p_dapm_objm_cfg );
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_drdi_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_drdi_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_drdi_cfg_S* p_dapm_drdi_cfg );
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_cast_cfg_S*/
void JSON_EncDAPM_cast_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_cast_cfg_S* p_dapm_cast_cfg );

/*KEY: DAPM_swof_cfg_S*/
#if (F_DAS_SWOF_1 == F_DAS_ON)
void JSON_EncDAPM_swof_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_swof_cfg_S* p_dapm_swof_cfg );
#endif /* #if (F_DAS_SWOF_1 == F_DAS_ON) */

/*KEY: DAPM_wcca_cfg_ratio_left_right_x1_S*/
void JSON_EncDAPM_wcca_cfg_ratio_left_right_x1_S( u8 *p,
                                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                                  const bool_T is_array_but_not_first_member,
                                                  const struct DAPM_wcca_cfg_ratio_left_right_x1_S* p_dapm_wcca_cfg_ratio_left_right_x1 );

/*KEY: DAPM_wcca_cfg_abs_circum_x2_S*/
void JSON_EncDAPM_wcca_cfg_abs_circum_x2_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct DAPM_wcca_cfg_abs_circum_x2_S* p_dapm_wcca_cfg_abs_circum_x2 );

/*KEY: DAPM_wcca_cfg_avrg_calc_S*/
void JSON_EncDAPM_wcca_cfg_avrg_calc_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_wcca_cfg_avrg_calc_S* p_dapm_wcca_cfg_avrg_calc );

/*KEY: DAPM_wcca_cfg_S*/
#if (F_DAS_WCCA_1 == F_DAS_ON)
void JSON_EncDAPM_wcca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_wcca_cfg_S* p_dapm_wcca_cfg );
#endif /* #if (F_DAS_WCCA_1 == F_DAS_ON) */

/*KEY: DAPM_ooca_cfg_S*/
void JSON_EncDAPM_ooca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ooca_cfg_S* p_dapm_ooca_cfg );

/*KEY: DAPM_odoc_adjustment_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_adjustment_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_odoc_adjustment_cfg_S* p_dapm_odoc_adjustment_cfg );
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_int_veh_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_int_veh_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_odoc_int_veh_cfg_S* p_dapm_odoc_int_veh_cfg );
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_ext_veh_pos_cfg_S*/
void JSON_EncDAPM_odoc_ext_veh_pos_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct DAPM_odoc_ext_veh_pos_cfg_S* p_dapm_odoc_ext_veh_pos_cfg );

/*KEY: DAPM_odoc_ext_veh_cfg_S*/
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_ext_veh_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_odoc_ext_veh_cfg_S* p_dapm_odoc_ext_veh_cfg );
#endif /* #if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odom_cfg_S*/
void JSON_EncDAPM_odom_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_odom_cfg_S* p_dapm_odom_cfg );

/*KEY: DAPM_sime_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_sime_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sime_cfg_S* p_dapm_sime_cfg );
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sdet_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_sdet_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sdet_cfg_S* p_dapm_sdet_cfg );
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_srem_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_srem_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_srem_cfg_S* p_dapm_srem_cfg );
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sout_cfg_S*/
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
void JSON_EncDAPM_sout_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sout_cfg_S* p_dapm_sout_cfg );
#endif /* #if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_para_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_aligned_para_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_past_aligned_para_cfg_S* p_dapm_past_aligned_para_cfg );
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_perp_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_aligned_perp_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_past_aligned_perp_cfg_S* p_dapm_past_aligned_perp_cfg );
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_past_cfg_S* p_dapm_past_cfg );
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_psma_cfg_s*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_psma_cfg_s( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_psma_cfg_s* p_dapm_psma_cfg_s );
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_coni_cfg_S*/
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
void JSON_EncDAPM_coni_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_coni_cfg_S* p_dapm_coni_cfg );
#endif /* #if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON) */

/*KEY: DAPM_film_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_film_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_film_cfg_S* p_dapm_film_cfg );
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_pipo_cfg_S*/
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
void JSON_EncDAPM_pipo_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_pipo_cfg_S* p_dapm_pipo_cfg );
#endif /* #if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_paco_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_paco_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_paco_cfg_S* p_dapm_paco_cfg );
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_paco_ext_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_paco_ext_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_paco_ext_cfg_S* p_dapm_paco_ext_cfg );
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_strf_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_strf_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_strf_cfg_S* p_dapm_strf_cfg );
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_torc_config_S*/
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_torc_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_torc_config_S* p_dapm_torc_config );
#endif /* # if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_tipo_cfg_S*/
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
void JSON_EncDAPM_tipo_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_tipo_cfg_S* p_dapm_tipo_cfg );
#endif /* #if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_velc_cfg_S*/
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
void JSON_EncDAPM_velc_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_velc_cfg_S* p_dapm_velc_cfg );
#endif /* #if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) */

/*KEY: DAPM_vpex_cfg_S*/
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
void JSON_EncDAPM_vpex_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vpex_cfg_S* p_dapm_vpex_cfg );
#endif /* #if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) */

/*KEY: DAPM_vhac_cfg_S*/
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
void JSON_EncDAPM_vhac_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vhac_cfg_S* p_dapm_vhac_cfg );
#endif /* #if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON) */

/*KEY: DAPM_vctm_cfg_S*/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_vctm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vctm_cfg_S* p_dapm_vctm_cfg );
#endif /* #if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mpab_cfg_S*/
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
void JSON_EncDAPM_mpab_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpab_cfg_S* p_dapm_mpab_cfg );
#endif /* #if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON) */

/*KEY: DAPM_mpeb_cfg_S*/
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
void JSON_EncDAPM_mpeb_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpeb_cfg_S* p_dapm_mpeb_cfg );
#endif /* #if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) */

/*KEY: DAPM_mpef_cfg_S*/
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
void JSON_EncDAPM_mpef_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpef_cfg_S* p_dapm_mpef_cfg );
#endif /* #if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON) */

/*KEY: DAPM_moaf_cfg_S*/
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
void JSON_EncDAPM_moaf_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moaf_cfg_S* p_dapm_moaf_cfg );
#endif /* #if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) */

/*KEY: DAPM_moeb_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
void JSON_EncDAPM_moeb_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moeb_cfg_S* p_dapm_moeb_cfg );
#endif /* #if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) */

/*KEY: DAPM_moef_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
void JSON_EncDAPM_moef_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moef_cfg_S* p_dapm_moef_cfg );
#endif /* #if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON) */

/*KEY: DAPM_safety_dist_cfg_S*/
void JSON_EncDAPM_safety_dist_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_safety_dist_cfg_S* p_dapm_safety_dist_cfg );

/*KEY: DAPM_mopm_intern_cfg_S*/
void JSON_EncDAPM_mopm_intern_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_mopm_intern_cfg_S* p_dapm_mopm_intern_cfg );

/*KEY: DAPM_mopm_cfg_S*/
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_mopm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mopm_cfg_S* p_dapm_mopm_cfg );
#endif /* #if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mexp_cfg_S*/
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void JSON_EncDAPM_mexp_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mexp_cfg_S* p_dapm_mexp_cfg );
#endif /* #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

/*KEY: DAPM_thas_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void JSON_EncDAPM_thas_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_thas_cfg_S* p_dapm_thas_cfg );
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_colm_intern_cfg_S*/
void JSON_EncDAPM_colm_intern_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_colm_intern_cfg_S* p_dapm_colm_intern_cfg );

/*KEY: DAPM_pflw_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void JSON_EncDAPM_pflw_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_pflw_cfg_S* p_dapm_pflw_cfg );
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ascp_cfg_S*/
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
void JSON_EncDAPM_ascp_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ascp_cfg_S* p_dapm_ascp_cfg );
#endif /* #if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

/*KEY: DAPM_colm_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void JSON_EncDAPM_colm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_colm_cfg_S* p_dapm_colm_cfg );
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_gmpm_cfg_S*/
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
void JSON_EncDAPM_gmpm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_gmpm_cfg_S* p_dapm_gmpm_cfg );
#endif /* #if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

/*KEY: DAPM_iebm_cfg_S*/
void JSON_EncDAPM_iebm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_iebm_cfg_S* p_dapm_iebm_cfg );

/*KEY: DAPM_tanm_master_cfg_S*/
void JSON_EncDAPM_tanm_master_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_tanm_master_cfg_S* p_dapm_tanm_master_cfg );

/*KEY: DAPM_hest_cfg_S*/
void JSON_EncDAPM_hest_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_hest_cfg_S* p_dapm_hest_cfg );

/*KEY: DAPM_TANM_cfg_S*/
void JSON_EncDAPM_TANM_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_TANM_cfg_S* p_dapm_tanm_cfg );

/*KEY: DAPM_bsde_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void JSON_EncDAPM_bsde_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsde_cfg_S* p_dapm_bsde_cfg );
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_dsfm_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void JSON_EncDAPM_dsfm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dsfm_cfg_S* p_dapm_dsfm_cfg );
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_colt_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void JSON_EncDAPM_colt_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_colt_cfg_S* p_dapm_colt_cfg );
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_ebpl_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void JSON_EncDAPM_ebpl_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ebpl_cfg_S* p_dapm_ebpl_cfg );
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_rcwm_cfg_S*/
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
void JSON_EncDAPM_rcwm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_rcwm_cfg_S* p_dapm_rcwm_cfg );
#endif /* #if (F_DAS_CAFS_RCWA_1 == F_DAS_ON) */

/*KEY: DAPM_fcta_cfg_S*/
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
void JSON_EncDAPM_fcta_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_fcta_cfg_S* p_dapm_fcta_cfg );
#endif /* #if (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

/*KEY: DAPM_rcta_cfg_S*/
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
void JSON_EncDAPM_rcta_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_rcta_cfg_S* p_dapm_rcta_cfg );
#endif /* #if (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

/*KEY: DAPM_cvw_cfg_S*/
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
void JSON_EncDAPM_cvw_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_cvw_cfg_S* p_dapm_cvw_cfg );
#endif /* #if (F_DAS_CAFS_LCAS_1 == F_DAS_ON) */

/*KEY: DAPM_dows_cfg_S*/
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
void JSON_EncDAPM_dows_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dows_cfg_S* p_dapm_dows_cfg );
#endif /* #if (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

/*KEY: DAPM_bsd_cfg_S*/
void JSON_EncDAPM_bsd_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_bsd_cfg_S* p_dapm_bsd_cfg );

/*KEY: DAPM_mois_cfg_S*/
void JSON_EncDAPM_mois_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mois_cfg_S* p_dapm_mois_cfg );

/*KEY: DAPM_bsis_cfg_S*/
void JSON_EncDAPM_bsis_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsis_cfg_S* p_dapm_bsis_cfg );

/*KEY: DAPM_cafm_cfg_S*/
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_cafm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_cafm_cfg_S* p_dapm_cafm_cfg );
#endif /* #if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_config_S*/
void JSON_EncDAPM_config_S( u8 *p,
                            struct SPOC_jsn_help_info_S* p_fill_info,
                            const bool_T is_array_but_not_first_member,
                            const struct DAPM_config_S* p_dapm_config );


void JSON_EncInPartsDAPM_config_S(
    u8* const p,
    u8* const p_curr_struct_num,
    u16* const p_curr_struct_curr_chunk_id,
    bool_T* const p_is_complete,
    u16 *p_filled_chunk_size,
    struct SPOC_jsn_help_info_S* p_fill_info,
    const struct DAPM_config_S* p_dapm_cfg);

#ifdef __cplusplus
}
#endif
#endif /* I_JSON_ENC_CFGD_H */
