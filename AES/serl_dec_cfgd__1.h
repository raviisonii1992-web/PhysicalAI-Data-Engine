
/* PRQA S 5630,5720 EOF */
/* << The descriptive body is derived from the name of a data structure. \
   So its name will follow the data structure name and the length will be longer than \
   the length of the data structure which can have a maximum of 31 bytes >> */

/* PRQA S 2217 EOF */
/* << The size of the code depends on the number of members defined in the cfgd structure and cannot be changed. >> */
#ifndef I_SERL_DEC_CFGD_H
#define I_SERL_DEC_CFGD_H

#include "dstdint.h"
#include "dapm_cfg.h"

#ifdef __cplusplus
extern "C"
{
#endif

/*KEY: DAPM_vehicle_cfg_S*/
void SERL_DecDAPM_vehicle_cfg_S(struct DAPM_vehicle_cfg_S* p_dapm_vehicle_cfg,
                                const u8* p,
                                u32* p_pos);

/*KEY: DAPM_num_sectors_S*/
void SERL_DecDAPM_num_sectors_S(struct DAPM_num_sectors_S* p_dapm_num_sectors,
                                const u8* p,
                                u32* p_pos);

/*KEY: DAPM_us_num_sensors_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void SERL_DecDAPM_us_num_sensors_S(struct DAPM_us_num_sensors_S* p_dapm_us_num_sensors,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_us_sensor_S*/
void SERL_DecDAPM_us_sensor_S(struct DAPM_us_sensor_S* p_dapm_us_sensor,
                              const u8* p,
                              u32* p_pos);

/*KEY: DAPM_us_sensor_cfg_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void SERL_DecDAPM_us_sensor_cfg_S(struct DAPM_us_sensor_cfg_S* p_dapm_us_sensor_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_distances_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_distances_cfg_S(struct DAPM_distances_cfg_S* p_dapm_distances_cfg,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_sensor_src_filter_S*/
void SERL_DecDAPM_sensor_src_filter_S(struct DAPM_sensor_src_filter_S* p_dapm_sensor_src_filter,
                                      const u8* p,
                                      u32* p_pos);

/*KEY: DAPM_reserved_S*/
void SERL_DecDAPM_reserved_S(struct DAPM_reserved_S* p_dapm_reserved,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_path_follow_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void SERL_DecDAPM_path_follow_cfg_S(struct DAPM_path_follow_cfg_S* p_dapm_path_follow_cfg,
                                    const u8* p,
                                    u32* p_pos);
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_sensor_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_sensor_S(struct DAPM_ddp_sensor_S* p_dapm_ddp_sensor,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_door_hinge_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_door_hinge_S(struct DAPM_ddp_door_hinge_S* p_dapm_ddp_door_hinge,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_distances_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_distances_cfg_S(struct DAPM_ddp_distances_cfg_S* p_dapm_ddp_distances_cfg,
                                      const u8* p,
                                      u32* p_pos);
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Config_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
void SERL_DecUSV_Config_S(struct USV_Config_S* p_usv_config,
                          const u8* p,
                          u32* p_pos);
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)) */

/*KEY: DAPM_door_sensor_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_door_sensor_S(struct DAPM_door_sensor_S* p_dapm_door_sensor,
                                const u8* p,
                                u32* p_pos);
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_us_sensor_door_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_us_sensor_door_cfg_S(struct DAPM_us_sensor_door_cfg_S* p_dapm_us_sensor_door_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: USV_door_Config_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecUSV_door_Config_S(struct USV_door_Config_S* p_usv_door_config,
                               const u8* p,
                               u32* p_pos);
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_door_distances_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_door_distances_cfg_S(struct DAPM_door_distances_cfg_S* p_dapm_door_distances_cfg,
                                       const u8* p,
                                       u32* p_pos);
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_sens_mapping_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
void SERL_DecDAPM_sens_mapping_S(struct DAPM_sens_mapping_S* p_dapm_sens_mapping,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON)) */

/*KEY: DAPM_door_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_door_cfg_S(struct DAPM_door_cfg_S* p_dapm_door_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Bsd_Config_S*/
void SERL_DecUSV_Bsd_Config_S(struct USV_Bsd_Config_S* p_usv_bsd_config,
                              const u8* p,
                              u32* p_pos);

/*KEY: DAPM_dapm_cfg_S*/
void SERL_DecDAPM_dapm_cfg_S(struct DAPM_dapm_cfg_S* p_dapm_dapm_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_sect_acoustical_cfg_S*/
void SERL_DecDAPM_sect_acoustical_cfg_S(struct DAPM_sect_acoustical_cfg_S* p_dapm_sect_acoustical_cfg,
                                        const u8* p,
                                        u32* p_pos);

/*KEY: DAPM_sect_graphical_cfg_S*/
void SERL_DecDAPM_sect_graphical_cfg_S(struct DAPM_sect_graphical_cfg_S* p_dapm_sect_graphical_cfg,
                                       const u8* p,
                                       u32* p_pos);

/*KEY: DAPM_sect_trend_cfg_S*/
void SERL_DecDAPM_sect_trend_cfg_S(struct DAPM_sect_trend_cfg_S* p_dapm_sect_trend_cfg,
                                   const u8* p,
                                   u32* p_pos);

/*KEY: DAPM_sect_tube_cfg_S*/
void SERL_DecDAPM_sect_tube_cfg_S(struct DAPM_sect_tube_cfg_S* p_dapm_sect_tube_cfg,
                                  const u8* p,
                                  u32* p_pos);

/*KEY: DAPM_sect_shift_cfg_S*/
void SERL_DecDAPM_sect_shift_cfg_S(struct DAPM_sect_shift_cfg_S* p_dapm_sect_shift_cfg,
                                   const u8* p,
                                   u32* p_pos);

/*KEY: DAPM_sect_cfg_S*/
void SERL_DecDAPM_sect_cfg_S(struct DAPM_sect_cfg_S* p_dapm_sect_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_sect_hysteresis_cfg_S*/
void SERL_DecDAPM_sect_hysteresis_cfg_S(struct DAPM_sect_hysteresis_cfg_S* p_dapm_sect_hysteresis_cfg,
                                        const u8* p,
                                        u32* p_pos);

/*KEY: DAPM_sect_point_S*/
void SERL_DecDAPM_sect_point_S(struct DAPM_sect_point_S* p_dapm_sect_point,
                               const u8* p,
                               u32* p_pos);

/*KEY: DAPM_sect_layout_cfg_S*/
void SERL_DecDAPM_sect_layout_cfg_S(struct DAPM_sect_layout_cfg_S* p_dapm_sect_layout_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_vdim_cfg_S*/
#if (F_DAS_SECTOR_1 == F_DAS_ON)
void SERL_DecDAPM_vdim_cfg_S(struct DAPM_vdim_cfg_S* p_dapm_vdim_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SECTOR_1 == F_DAS_ON) */

/*KEY: DAPM_dsfe_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void SERL_DecDAPM_dsfe_cfg_S(struct DAPM_dsfe_cfg_S* p_dapm_dsfe_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_sai_nse_det_cfg_S*/
void SERL_DecDAPM_sai_nse_det_cfg_S(struct DAPM_sai_nse_det_cfg_S* p_dapm_sai_nse_det_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_sai_cfg_S*/
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
void SERL_DecDAPM_sai_cfg_S(struct DAPM_sai_cfg_S* p_dapm_sai_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON) */

/*KEY: DAPM_ULFC_sgw_blend_out_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
void SERL_DecDAPM_ULFC_sgw_blend_out_cfg_S(struct DAPM_ULFC_sgw_blend_out_cfg_S* p_dapm_ulfc_sgw_blend_out_cfg,
                                           const u8* p,
                                           u32* p_pos);
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)) */

/*KEY: DAPM_ULFC_blend_out_S*/
void SERL_DecDAPM_ULFC_blend_out_S(struct DAPM_ULFC_blend_out_S* p_dapm_ulfc_blend_out,
                                   const u8* p,
                                   u32* p_pos);

/*KEY: DAPM_bsda_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void SERL_DecDAPM_bsda_cfg_S(struct DAPM_bsda_cfg_S* p_dapm_bsda_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_USFC_ice_mud_cfg_S*/
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
void SERL_DecDAPM_USFC_ice_mud_cfg_S(struct DAPM_USFC_ice_mud_cfg_S* p_dapm_usfc_ice_mud_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) */

/*KEY: DAPM_USFC_misalignment_cfg_S*/
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
void SERL_DecDAPM_USFC_misalignment_cfg_S(struct DAPM_USFC_misalignment_cfg_S* p_dapm_usfc_misalignment_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON) */

/*KEY: DAPM_ulfm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_ulfm_cfg_S(struct DAPM_ulfm_cfg_S* p_dapm_ulfm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_bsd_lps_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void SERL_DecDAPM_bsd_lps_offset(struct DAPM_bsd_lps_offset* p_dapm_bsd_lps_offset,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_bsd_lpe_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void SERL_DecDAPM_bsd_lpe_offset(struct DAPM_bsd_lpe_offset* p_dapm_bsd_lpe_offset,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_thresholds_S*/
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
void SERL_DecDAPM_thresholds_S(struct DAPM_thresholds_S* p_dapm_thresholds,
                               const u8* p,
                               u32* p_pos);
#endif /* #if (F_DAS_ULSD_AK_1 == F_DAS_ON) */

/*KEY: DAPM_hp_thresholds_S*/
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
void SERL_DecDAPM_hp_thresholds_S(struct DAPM_hp_thresholds_S* p_dapm_hp_thresholds,
                                  const u8* p,
                                  u32* p_pos);
#endif /* #if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON) */

/*KEY: DAPM_temperature_hyst_S*/
void SERL_DecDAPM_temperature_hyst_S(struct DAPM_temperature_hyst_S* p_dapm_temperature_hyst,
                                     const u8* p,
                                     u32* p_pos);

/*KEY: DAPM_speed_hyst_360_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
void SERL_DecDAPM_speed_hyst_360_S(struct DAPM_speed_hyst_360_S* p_dapm_speed_hyst_360,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON) */

/*KEY: DAPM_speed_hyst_fms_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
void SERL_DecDAPM_speed_hyst_fms_S(struct DAPM_speed_hyst_fms_S* p_dapm_speed_hyst_fms,
                                   const u8* p,
                                   u32* p_pos);
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON) */

/*KEY: DAPM_ulsm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_ulsm_cfg_S(struct DAPM_ulsm_cfg_S* p_dapm_ulsm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_fusl_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_fusl_cfg_S(struct DAPM_fusl_cfg_S* p_dapm_fusl_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_loha_to_maze_cfg_S*/
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
void SERL_DecDAPM_loha_to_maze_cfg_S(struct DAPM_loha_to_maze_cfg_S* p_dapm_loha_to_maze_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON) */

/*KEY: DAPM_objm_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_objm_cfg_S(struct DAPM_objm_cfg_S* p_dapm_objm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_drdi_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_drdi_cfg_S(struct DAPM_drdi_cfg_S* p_dapm_drdi_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_cast_cfg_S*/
void SERL_DecDAPM_cast_cfg_S(struct DAPM_cast_cfg_S* p_dapm_cast_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_swof_cfg_S*/
#if (F_DAS_SWOF_1 == F_DAS_ON)
void SERL_DecDAPM_swof_cfg_S(struct DAPM_swof_cfg_S* p_dapm_swof_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SWOF_1 == F_DAS_ON) */

/*KEY: DAPM_wcca_cfg_ratio_left_right_x1_S*/
void SERL_DecDAPM_wcca_cfg_ratio_left_right_x1_S(struct DAPM_wcca_cfg_ratio_left_right_x1_S* p_dapm_wcca_cfg_ratio_left_right_x1,
                                                 const u8* p,
                                                 u32* p_pos);

/*KEY: DAPM_wcca_cfg_abs_circum_x2_S*/
void SERL_DecDAPM_wcca_cfg_abs_circum_x2_S(struct DAPM_wcca_cfg_abs_circum_x2_S* p_dapm_wcca_cfg_abs_circum_x2,
                                           const u8* p,
                                           u32* p_pos);

/*KEY: DAPM_wcca_cfg_avrg_calc_S*/
void SERL_DecDAPM_wcca_cfg_avrg_calc_S(struct DAPM_wcca_cfg_avrg_calc_S* p_dapm_wcca_cfg_avrg_calc,
                                       const u8* p,
                                       u32* p_pos);

/*KEY: DAPM_wcca_cfg_S*/
#if (F_DAS_WCCA_1 == F_DAS_ON)
void SERL_DecDAPM_wcca_cfg_S(struct DAPM_wcca_cfg_S* p_dapm_wcca_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_WCCA_1 == F_DAS_ON) */

/*KEY: DAPM_ooca_cfg_S*/
void SERL_DecDAPM_ooca_cfg_S(struct DAPM_ooca_cfg_S* p_dapm_ooca_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_odoc_adjustment_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_adjustment_cfg_S(struct DAPM_odoc_adjustment_cfg_S* p_dapm_odoc_adjustment_cfg,
                                        const u8* p,
                                        u32* p_pos);
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_int_veh_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_int_veh_cfg_S(struct DAPM_odoc_int_veh_cfg_S* p_dapm_odoc_int_veh_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_ext_veh_pos_cfg_S*/
void SERL_DecDAPM_odoc_ext_veh_pos_cfg_S(struct DAPM_odoc_ext_veh_pos_cfg_S* p_dapm_odoc_ext_veh_pos_cfg,
                                         const u8* p,
                                         u32* p_pos);

/*KEY: DAPM_odoc_ext_veh_cfg_S*/
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_ext_veh_cfg_S(struct DAPM_odoc_ext_veh_cfg_S* p_dapm_odoc_ext_veh_cfg,
                                     const u8* p,
                                     u32* p_pos);
#endif /* #if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odom_cfg_S*/
void SERL_DecDAPM_odom_cfg_S(struct DAPM_odom_cfg_S* p_dapm_odom_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_sime_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_sime_cfg_S(struct DAPM_sime_cfg_S* p_dapm_sime_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sdet_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_sdet_cfg_S(struct DAPM_sdet_cfg_S* p_dapm_sdet_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_srem_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_srem_cfg_S(struct DAPM_srem_cfg_S* p_dapm_srem_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sout_cfg_S*/
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
void SERL_DecDAPM_sout_cfg_S(struct DAPM_sout_cfg_S* p_dapm_sout_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_para_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_aligned_para_cfg_S(struct DAPM_past_aligned_para_cfg_S* p_dapm_past_aligned_para_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_perp_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_aligned_perp_cfg_S(struct DAPM_past_aligned_perp_cfg_S* p_dapm_past_aligned_perp_cfg,
                                          const u8* p,
                                          u32* p_pos);
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_cfg_S(struct DAPM_past_cfg_S* p_dapm_past_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_psma_cfg_s*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_psma_cfg_s(struct DAPM_psma_cfg_s* p_dapm_psma_cfg_s,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_coni_cfg_S*/
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
void SERL_DecDAPM_coni_cfg_S(struct DAPM_coni_cfg_S* p_dapm_coni_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON) */

/*KEY: DAPM_film_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_film_cfg_S(struct DAPM_film_cfg_S* p_dapm_film_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_pipo_cfg_S*/
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
void SERL_DecDAPM_pipo_cfg_S(struct DAPM_pipo_cfg_S* p_dapm_pipo_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_paco_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_paco_cfg_S(struct DAPM_paco_cfg_S* p_dapm_paco_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_paco_ext_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_paco_ext_cfg_S(struct DAPM_paco_ext_cfg_S* p_dapm_paco_ext_cfg,
                                 const u8* p,
                                 u32* p_pos);
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_strf_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_strf_cfg_S(struct DAPM_strf_cfg_S* p_dapm_strf_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_torc_config_S*/
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_torc_config_S(struct DAPM_torc_config_S* p_dapm_torc_config,
                                const u8* p,
                                u32* p_pos);
#endif /* # if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_tipo_cfg_S*/
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
void SERL_DecDAPM_tipo_cfg_S(struct DAPM_tipo_cfg_S* p_dapm_tipo_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_velc_cfg_S*/
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
void SERL_DecDAPM_velc_cfg_S(struct DAPM_velc_cfg_S* p_dapm_velc_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) */

/*KEY: DAPM_vpex_cfg_S*/
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
void SERL_DecDAPM_vpex_cfg_S(struct DAPM_vpex_cfg_S* p_dapm_vpex_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) */

/*KEY: DAPM_vhac_cfg_S*/
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
void SERL_DecDAPM_vhac_cfg_S(struct DAPM_vhac_cfg_S* p_dapm_vhac_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON) */

/*KEY: DAPM_vctm_cfg_S*/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_vctm_cfg_S(struct DAPM_vctm_cfg_S* p_dapm_vctm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mpab_cfg_S*/
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
void SERL_DecDAPM_mpab_cfg_S(struct DAPM_mpab_cfg_S* p_dapm_mpab_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON) */

/*KEY: DAPM_mpeb_cfg_S*/
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
void SERL_DecDAPM_mpeb_cfg_S(struct DAPM_mpeb_cfg_S* p_dapm_mpeb_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) */

/*KEY: DAPM_mpef_cfg_S*/
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
void SERL_DecDAPM_mpef_cfg_S(struct DAPM_mpef_cfg_S* p_dapm_mpef_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON) */

/*KEY: DAPM_moaf_cfg_S*/
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
void SERL_DecDAPM_moaf_cfg_S(struct DAPM_moaf_cfg_S* p_dapm_moaf_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) */

/*KEY: DAPM_moeb_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
void SERL_DecDAPM_moeb_cfg_S(struct DAPM_moeb_cfg_S* p_dapm_moeb_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) */

/*KEY: DAPM_moef_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
void SERL_DecDAPM_moef_cfg_S(struct DAPM_moef_cfg_S* p_dapm_moef_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON) */

/*KEY: DAPM_safety_dist_cfg_S*/
void SERL_DecDAPM_safety_dist_cfg_S(struct DAPM_safety_dist_cfg_S* p_dapm_safety_dist_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_mopm_intern_cfg_S*/
void SERL_DecDAPM_mopm_intern_cfg_S(struct DAPM_mopm_intern_cfg_S* p_dapm_mopm_intern_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_mopm_cfg_S*/
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_mopm_cfg_S(struct DAPM_mopm_cfg_S* p_dapm_mopm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mexp_cfg_S*/
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void SERL_DecDAPM_mexp_cfg_S(struct DAPM_mexp_cfg_S* p_dapm_mexp_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

/*KEY: DAPM_thas_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void SERL_DecDAPM_thas_cfg_S(struct DAPM_thas_cfg_S* p_dapm_thas_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_colm_intern_cfg_S*/
void SERL_DecDAPM_colm_intern_cfg_S(struct DAPM_colm_intern_cfg_S* p_dapm_colm_intern_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_pflw_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void SERL_DecDAPM_pflw_cfg_S(struct DAPM_pflw_cfg_S* p_dapm_pflw_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ascp_cfg_S*/
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
void SERL_DecDAPM_ascp_cfg_S(struct DAPM_ascp_cfg_S* p_dapm_ascp_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

/*KEY: DAPM_colm_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void SERL_DecDAPM_colm_cfg_S(struct DAPM_colm_cfg_S* p_dapm_colm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_gmpm_cfg_S*/
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
void SERL_DecDAPM_gmpm_cfg_S(struct DAPM_gmpm_cfg_S* p_dapm_gmpm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

/*KEY: DAPM_iebm_cfg_S*/
void SERL_DecDAPM_iebm_cfg_S(struct DAPM_iebm_cfg_S* p_dapm_iebm_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_tanm_master_cfg_S*/
void SERL_DecDAPM_tanm_master_cfg_S(struct DAPM_tanm_master_cfg_S* p_dapm_tanm_master_cfg,
                                    const u8* p,
                                    u32* p_pos);

/*KEY: DAPM_hest_cfg_S*/
void SERL_DecDAPM_hest_cfg_S(struct DAPM_hest_cfg_S* p_dapm_hest_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_TANM_cfg_S*/
void SERL_DecDAPM_TANM_cfg_S(struct DAPM_TANM_cfg_S* p_dapm_tanm_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_bsde_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void SERL_DecDAPM_bsde_cfg_S(struct DAPM_bsde_cfg_S* p_dapm_bsde_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_dsfm_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void SERL_DecDAPM_dsfm_cfg_S(struct DAPM_dsfm_cfg_S* p_dapm_dsfm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_colt_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void SERL_DecDAPM_colt_cfg_S(struct DAPM_colt_cfg_S* p_dapm_colt_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_ebpl_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void SERL_DecDAPM_ebpl_cfg_S(struct DAPM_ebpl_cfg_S* p_dapm_ebpl_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_rcwm_cfg_S*/
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
void SERL_DecDAPM_rcwm_cfg_S(struct DAPM_rcwm_cfg_S* p_dapm_rcwm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CAFS_RCWA_1 == F_DAS_ON) */

/*KEY: DAPM_fcta_cfg_S*/
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
void SERL_DecDAPM_fcta_cfg_S(struct DAPM_fcta_cfg_S* p_dapm_fcta_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

/*KEY: DAPM_rcta_cfg_S*/
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
void SERL_DecDAPM_rcta_cfg_S(struct DAPM_rcta_cfg_S* p_dapm_rcta_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

/*KEY: DAPM_cvw_cfg_S*/
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
void SERL_DecDAPM_cvw_cfg_S(struct DAPM_cvw_cfg_S* p_dapm_cvw_cfg,
                            const u8* p,
                            u32* p_pos);
#endif /* #if (F_DAS_CAFS_LCAS_1 == F_DAS_ON) */

/*KEY: DAPM_dows_cfg_S*/
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
void SERL_DecDAPM_dows_cfg_S(struct DAPM_dows_cfg_S* p_dapm_dows_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

/*KEY: DAPM_bsd_cfg_S*/
void SERL_DecDAPM_bsd_cfg_S(struct DAPM_bsd_cfg_S* p_dapm_bsd_cfg,
                            const u8* p,
                            u32* p_pos);

/*KEY: DAPM_mois_cfg_S*/
void SERL_DecDAPM_mois_cfg_S(struct DAPM_mois_cfg_S* p_dapm_mois_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_bsis_cfg_S*/
void SERL_DecDAPM_bsis_cfg_S(struct DAPM_bsis_cfg_S* p_dapm_bsis_cfg,
                             const u8* p,
                             u32* p_pos);

/*KEY: DAPM_cafm_cfg_S*/
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_cafm_cfg_S(struct DAPM_cafm_cfg_S* p_dapm_cafm_cfg,
                             const u8* p,
                             u32* p_pos);
#endif /* #if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_config_S*/
void SERL_DecDAPM_config_S(struct DAPM_config_S* p_dapm_config,
                           const u8* p,
                           u32* p_pos);
#ifdef __cplusplus
}
#endif
#endif /* I_SERL_DEC_CFGD_H */
