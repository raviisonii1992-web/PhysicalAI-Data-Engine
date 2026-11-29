
/* PRQA S 5630,777,5720,5721,5630 EOF */
/* << The descriptive body is derived from the name of a data structure. \
   So its name will follow the data structure name and the length will be longer than \
   the length of the data structure which can have a maximum of 31 bytes >> */

/* PRQA S 781 EOF */
/* << Both variables can clearly be distinguished. Compiler will throw an error if both are mixed. >> */

/* PRQA S 5910 EOF */
/* << All arguments are necessary for the functions to work. \
   It does not make sense to pack the data into a structure and pass a pointer to the structure. >> */

/* PRQA S 5900,5565,5560,2217 EOF */
/* << The size of the code depends on the number of members defined in the cfgd structure and cannot be changed. >> */

/* PRQA S 3673 EOF */
/* << QAC is incorrect. QAC does not check if the value pointed is modified in a function call \
   inside the current function. >> */

/* PRQA S 3344 EOF */
/* << The if condition is unambiguous in the C standard. Any value other than 0 is interpretted as TRUE. >> */

#include "dstdint.h"
#include "dstdbool.h"
#include "tmp_pdf.h"
#include "serl_dec_cfgd.h"
#include "serl_dstd.h"

/*KEY: DAPM_vehicle_cfg_S*/
void SERL_DecDAPM_vehicle_cfg_S(struct DAPM_vehicle_cfg_S* p_dapm_vehicle_cfg,
                                const u8* p,
                                u32* p_pos)
{

    p_dapm_vehicle_cfg->fw_ang_velocity_standstill = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->fw_ang_velocity_driving = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->fw_ang_acceleration_standstill = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->fw_ang_acceleration_driving = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->bw_ang_velocity = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->bw_ang_acceleration = Decode_si16(p, p_pos);
    p_dapm_vehicle_cfg->length_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->width_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->wheel_base_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->track_width_rear_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->front_axle_to_front_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->outline_dist_front_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->outline_dist_front_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->outline_dist_rear_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->outline_dist_rear_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->max_wheel_angle_front_u16f = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->max_wheel_angle_rear_u16f = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->default_wheel_circ_front_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->default_wheel_circ_rear_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->mirror_base_pt_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->mirror_size_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->mirror_size_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->vehicle_contour_angle_rear_u16f = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->driver_side = Decode_u8(p, p_pos);
    p_dapm_vehicle_cfg->front_side_corner_dist_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->front_bumper_corner_dist_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->rear_side_corner_dist_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->rear_bumper_corner_dist_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->rear_out_part_mid_point_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->rear_out_part_size_y_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->rear_out_part_size_x_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->tire_width_mm = Decode_u16(p, p_pos);
    p_dapm_vehicle_cfg->dist_pillar_b_to_rear_axle_cm = Decode_u16(p, p_pos);
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->height_cabin_mm = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->height_trunk_mm = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->rear_axle_to_bonnet_mm = Decode_si16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->rear_axle_to_trunk_mm = Decode_si16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->height_bonnet_mm = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->rear_axle_to_cabin_front_mm = Decode_si16(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
    p_dapm_vehicle_cfg->rear_axle_to_cabin_rear_mm = Decode_si16(p, p_pos);
#endif
}

/*KEY: DAPM_num_sectors_S*/
void SERL_DecDAPM_num_sectors_S(struct DAPM_num_sectors_S* p_dapm_num_sectors,
                                const u8* p,
                                u32* p_pos)
{

    p_dapm_num_sectors->num_sectors_front = Decode_u8(p, p_pos);
    p_dapm_num_sectors->num_sectors_rear = Decode_u8(p, p_pos);
    p_dapm_num_sectors->num_sectors_side = Decode_u8(p, p_pos);
    p_dapm_num_sectors->reserved = Decode_u8(p, p_pos);
}

/*KEY: DAPM_us_num_sensors_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void SERL_DecDAPM_us_num_sensors_S(struct DAPM_us_num_sensors_S* p_dapm_us_num_sensors,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_us_num_sensors->num_sensors_front = Decode_u8(p, p_pos);
    p_dapm_us_num_sensors->num_sensors_rear = Decode_u8(p, p_pos);
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
    p_dapm_us_num_sensors->num_sensors_door = Decode_u8(p, p_pos);
#endif
}
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_us_sensor_S*/
void SERL_DecDAPM_us_sensor_S(struct DAPM_us_sensor_S* p_dapm_us_sensor,
                              const u8* p,
                              u32* p_pos)
{

    p_dapm_us_sensor->pose_p_x_mm = Decode_si16(p, p_pos);
    p_dapm_us_sensor->pose_p_y_mm = Decode_si16(p, p_pos);
    p_dapm_us_sensor->ang_u16f = Decode_u16(p, p_pos);
    p_dapm_us_sensor->height_cm = Decode_u8(p, p_pos);
    p_dapm_us_sensor->type = Decode_u8(p, p_pos);
    p_dapm_us_sensor->ang_gamma_u16f = Decode_u16(p, p_pos);
    p_dapm_us_sensor->ang_beta_u16f = Decode_u16(p, p_pos);
}

/*KEY: DAPM_us_sensor_cfg_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void SERL_DecDAPM_us_sensor_cfg_S(struct DAPM_us_sensor_cfg_S* p_dapm_us_sensor_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            SERL_DecDAPM_us_sensor_S(&p_dapm_us_sensor_cfg->sensor_cfg[i], p, p_pos);
        }
    }
}
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_distances_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_distances_cfg_S(struct DAPM_distances_cfg_S* p_dapm_distances_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    p_dapm_distances_cfg->dist_rss = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_rso = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_rio = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_rii = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_fss = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_fso = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_fio = Decode_u8(p, p_pos);
    p_dapm_distances_cfg->dist_fii = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_sensor_src_filter_S*/
void SERL_DecDAPM_sensor_src_filter_S(struct DAPM_sensor_src_filter_S* p_dapm_sensor_src_filter,
                                      const u8* p,
                                      u32* p_pos)
{

    p_dapm_sensor_src_filter->min_sources = Decode_u8(p, p_pos);
#if (F_DAS_MAP_STA_ULS_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->is_uls_relevant = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)
    p_dapm_sensor_src_filter->is_cam_3dod_relevant = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->is_cam_pd_relevant = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->is_radar_relevant = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_STA_LIDAR_FEAT_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->is_scala_relevant = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
    p_dapm_sensor_src_filter->is_cam_cnn_curb_relevant = Decode_u8(p, p_pos);
#endif
    p_dapm_sensor_src_filter->min_conf_uls_fusion = Decode_u8(p, p_pos);
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)
    p_dapm_sensor_src_filter->min_conf_cam_static = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->min_conf_cam_dyn = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_dapm_sensor_src_filter->min_conf_cam_pd = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
    p_dapm_sensor_src_filter->min_confidence_cam_cnn_curbs = Decode_u8(p, p_pos);
#endif
}

/*KEY: DAPM_reserved_S*/
void SERL_DecDAPM_reserved_S(struct DAPM_reserved_S* p_dapm_reserved,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_reserved->si16_1 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_2 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_3 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_4 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_5 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_6 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_7 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_8 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_9 = Decode_si16(p, p_pos);
    p_dapm_reserved->si16_10 = Decode_si16(p, p_pos);
    p_dapm_reserved->u16_1 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_2 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_3 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_4 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_5 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_6 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_7 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_8 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_9 = Decode_u16(p, p_pos);
    p_dapm_reserved->u16_10 = Decode_u16(p, p_pos);
    p_dapm_reserved->u8_1 = Decode_u8(p, p_pos);
    p_dapm_reserved->u8_2 = Decode_u8(p, p_pos);
    p_dapm_reserved->u8_3 = Decode_u8(p, p_pos);
    p_dapm_reserved->u8_4 = Decode_u8(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_reserved->sensor_src_filter_1, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_reserved->sensor_src_filter_2, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_reserved->sensor_src_filter_3, p, p_pos);
    {
        u16 i;
        for(i=0; i < 30; i++)
        {
            p_dapm_reserved->temp_buffer[i] = Decode_u8(p, p_pos);
        }
    }
}

/*KEY: DAPM_path_follow_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void SERL_DecDAPM_path_follow_cfg_S(struct DAPM_path_follow_cfg_S* p_dapm_path_follow_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_path_follow_cfg->max_rec_speed_p4uhome_kph = Decode_u8(p, p_pos);
#endif
    p_dapm_path_follow_cfg->bda_max_rec_speed_kph = Decode_u8(p, p_pos);
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_path_follow_cfg->p4u_home_rec_direction = Decode_si8(p, p_pos);
#endif
    p_dapm_path_follow_cfg->bda_rec_direction = Decode_si8(p, p_pos);
    p_dapm_path_follow_cfg->bda_deletion_max_ang_dev_u16f = Decode_u16(p, p_pos);
    p_dapm_path_follow_cfg->bda_deletion_max_lat_dev_mm = Decode_u16(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_path_follow_cfg->sensor_src_filter_bda_v1, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_path_follow_cfg->sensor_src_filter_bda_v2, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_path_follow_cfg->sensor_src_filter_p4uh, p, p_pos);
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_path_follow_cfg->p4uh_dist_to_target_Trigger_regular_finish_cm = Decode_u16(p, p_pos);
#endif
    p_dapm_path_follow_cfg->bda_dist_to_target_Trigger_regular_finish_cm = Decode_u16(p, p_pos);
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_path_follow_cfg->p4uh_angle_to_target_Trigger_regular_finish = Decode_u8(p, p_pos);
#endif
    p_dapm_path_follow_cfg->bda_angle_to_target_Trigger_regular_finish = Decode_u8(p, p_pos);
    p_dapm_path_follow_cfg->bda_deletion_extd_max_lat_dev_mm = Decode_u16(p, p_pos);
    p_dapm_path_follow_cfg->bda_deletion_extd_max_ang_dev_u16f = Decode_u16(p, p_pos);
    p_dapm_path_follow_cfg->max_driving_offer_speed_tp4u_10thkph = Decode_u8(p, p_pos);
    p_dapm_path_follow_cfg->enable_path_offer_mode_tp4u = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_sensor_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_sensor_S(struct DAPM_ddp_sensor_S* p_dapm_ddp_sensor,
                               const u8* p,
                               u32* p_pos)
{

    p_dapm_ddp_sensor->pose_p_x_mm = Decode_si16(p, p_pos);
    p_dapm_ddp_sensor->pose_p_y_mm = Decode_si16(p, p_pos);
    p_dapm_ddp_sensor->ang_u16f = Decode_u16(p, p_pos);
    p_dapm_ddp_sensor->height_cm = Decode_u8(p, p_pos);
    p_dapm_ddp_sensor->type = Decode_u8(p, p_pos);
    p_dapm_ddp_sensor->mount_type = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_door_hinge_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_door_hinge_S(struct DAPM_ddp_door_hinge_S* p_dapm_ddp_door_hinge,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_ddp_door_hinge->door_hinge_p_x_mm = Decode_si16(p, p_pos);
    p_dapm_ddp_door_hinge->door_hinge_p_y_mm = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_distances_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_ddp_distances_cfg_S(struct DAPM_ddp_distances_cfg_S* p_dapm_ddp_distances_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_dapm_ddp_distances_cfg->dist_rdsm = Decode_u8(p, p_pos);
    p_dapm_ddp_distances_cfg->dist_rdmi = Decode_u8(p, p_pos);
    p_dapm_ddp_distances_cfg->dist_rdif = Decode_u8(p, p_pos);
    p_dapm_ddp_distances_cfg->dist_fdsm = Decode_u8(p, p_pos);
    p_dapm_ddp_distances_cfg->dist_fdmi = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Config_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
void SERL_DecUSV_Config_S(struct USV_Config_S* p_usv_config,
                          const u8* p,
                          u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 1500; i++)
        {
            p_usv_config->usv_gnd_cfg_bytearray[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)) */

/*KEY: DAPM_door_sensor_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_door_sensor_S(struct DAPM_door_sensor_S* p_dapm_door_sensor,
                                const u8* p,
                                u32* p_pos)
{

    p_dapm_door_sensor->pose_p_x_mm = Decode_si16(p, p_pos);
    p_dapm_door_sensor->pose_p_y_mm = Decode_si16(p, p_pos);
    p_dapm_door_sensor->ang_u16f = Decode_u16(p, p_pos);
    p_dapm_door_sensor->height_cm = Decode_u8(p, p_pos);
    p_dapm_door_sensor->type = Decode_u8(p, p_pos);
    p_dapm_door_sensor->mount_type = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_us_sensor_door_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_us_sensor_door_cfg_S(struct DAPM_us_sensor_door_cfg_S* p_dapm_us_sensor_door_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            SERL_DecDAPM_door_sensor_S(&p_dapm_us_sensor_door_cfg->sensor_left_cfg[i], p, p_pos);
        }
    }
#endif
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: USV_door_Config_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecUSV_door_Config_S(struct USV_door_Config_S* p_usv_door_config,
                               const u8* p,
                               u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 1500; i++)
        {
            p_usv_door_config->usv_door_gnd_cfg_bytearray[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_door_distances_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void SERL_DecDAPM_door_distances_cfg_S(struct DAPM_door_distances_cfg_S* p_dapm_door_distances_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_dapm_door_distances_cfg->dist_Rrear = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_rerm = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_rmrc = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_rcfc = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_fcfm = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_fmfe = Decode_u8(p, p_pos);
    p_dapm_door_distances_cfg->dist_Ffront = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_sens_mapping_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
void SERL_DecDAPM_sens_mapping_S(struct DAPM_sens_mapping_S* p_dapm_sens_mapping,
                                 const u8* p,
                                 u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_dapm_sens_mapping->front_sens_map[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_dapm_sens_mapping->rear_sens_map[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON)) */

/*KEY: DAPM_door_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void SERL_DecDAPM_door_cfg_S(struct DAPM_door_cfg_S* p_dapm_door_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_door_cfg->door_fr_lft_R_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_fr_lft_R_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_fr_lft_C_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_fr_lft_C_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_fr_lft_RO_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_fr_lft_RO_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_R_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_R_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_C_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_C_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_RO_x = Decode_si16(p, p_pos);
    p_dapm_door_cfg->door_re_lft_RO_y = Decode_si16(p, p_pos);
    p_dapm_door_cfg->search_box_tolerance_mm = Decode_si16(p, p_pos);
    p_dapm_door_cfg->obstacle_door_safe_mm = Decode_u16(p, p_pos);
    p_dapm_door_cfg->door_length_safe_mm = Decode_u16(p, p_pos);
    p_dapm_door_cfg->max_door_opening_ang_degrees = Decode_u16(p, p_pos);
    p_dapm_door_cfg->num_doors = Decode_u8(p, p_pos);
    p_dapm_door_cfg->obstacle_time_hysteresis_ms = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Bsd_Config_S*/
void SERL_DecUSV_Bsd_Config_S(struct USV_Bsd_Config_S* p_usv_bsd_config,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 400; i++)
        {
            p_usv_bsd_config->usv_bsd_gnd_cfg_bytearray[i] = Decode_u8(p, p_pos);
        }
    }
}

/*KEY: DAPM_dapm_cfg_S*/
void SERL_DecDAPM_dapm_cfg_S(struct DAPM_dapm_cfg_S* p_dapm_dapm_cfg,
                             const u8* p,
                             u32* p_pos)
{

    SERL_DecDAPM_vehicle_cfg_S(&p_dapm_dapm_cfg->vehicle_cfg, p, p_pos);
    SERL_DecDAPM_num_sectors_S(&p_dapm_dapm_cfg->num_sectors, p, p_pos);
#if (F_DAS_ULS_1 == F_DAS_ON)
    SERL_DecDAPM_us_num_sensors_S(&p_dapm_dapm_cfg->us_num_sensors, p, p_pos);
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            SERL_DecDAPM_us_sensor_cfg_S(&p_dapm_dapm_cfg->sensor_group_cfg[i], p, p_pos);
        }
    }
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
    SERL_DecDAPM_distances_cfg_S(&p_dapm_dapm_cfg->distances_cfg, p, p_pos);
#endif
    SERL_DecDAPM_reserved_S(&p_dapm_dapm_cfg->reserved, p, p_pos);
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_dapm_cfg->wheel_ang_front_fw_tbl_u16f[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_dapm_cfg->wheel_ang_front_bw_tbl_u16f[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_dapm_cfg->steer_in_out_front_tbl[i] = Decode_si16(p, p_pos);
        }
    }
    p_dapm_dapm_cfg->clear_dist_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->errt_error_level_thresh = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_dist_against_gear_cm = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_dr_dist_at_act_cm = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->bumper_hitch_distance_cm = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->trailer_dis_rear_side_sensors = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->global_timer_offset_start_ms = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_v_front_slot_valid_10thkmh = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_way_behind_hint_dm = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->standstill_reset_time_1s = Decode_u8(p, p_pos);
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_freedrive = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->vct_cycle_time = Decode_u8(p, p_pos);
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_dapm_dapm_cfg->odom_mode = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->perp_min_dist_curb_frnt_rear_mm = Decode_u16(p, p_pos);
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    SERL_DecDAPM_path_follow_cfg_S(&p_dapm_dapm_cfg->path_follow_cfg, p, p_pos);
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            SERL_DecDAPM_ddp_sensor_S(&p_dapm_dapm_cfg->sensor_ddp_cfg[i], p, p_pos);
        }
    }
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            SERL_DecDAPM_ddp_door_hinge_S(&p_dapm_dapm_cfg->door_ddp_cfg[i], p, p_pos);
        }
    }
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
    SERL_DecDAPM_ddp_distances_cfg_S(&p_dapm_dapm_cfg->distances_ddp_cfg, p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_parking = Decode_u8(p, p_pos);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_path_follow = Decode_u8(p, p_pos);
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_exploration = Decode_u8(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_trailer_assist = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->slam_source = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->mpef_max_dist_to_opp_side_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->mpeb_max_dist_to_opp_side_mm = Decode_u16(p, p_pos);
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
    SERL_DecUSV_Config_S(&p_dapm_dapm_cfg->sgf_gnd_param, p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->max_dist_no_loc_p4uh_rec_mm = Decode_u32(p, p_pos);
#endif
#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
    p_dapm_dapm_cfg->replay_dist_without_loc_m = Decode_u8(p, p_pos);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->max_dist_bda_odom_m = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))
    p_dapm_dapm_cfg->obj_vel_constr_dist_cm = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))
    p_dapm_dapm_cfg->obj_vel_constr_speed_10thkph = Decode_u16(p, p_pos);
#endif
    p_dapm_dapm_cfg->front_angle_forecast_ms = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->rear_angle_forecast_ms = Decode_u16(p, p_pos);
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->perp_min_slot_length_big_slot_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->auto_gear_change_bef_PONR_abort = Decode_u8(p, p_pos);
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_forecast_time_ms = Decode_si16(p, p_pos);
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->v_max_dv_ds_100th = Decode_si16(p, p_pos);
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->max_wheel_ang_ctrl_lag_u16f = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    p_dapm_dapm_cfg->para_max_line_mark_length_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_rear_axis_steering_park = Decode_u8(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_rear_axis_steering_tang = Decode_u8(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->max_dist_p4uh_rec_m = Decode_u16(p, p_pos);
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    p_dapm_dapm_cfg->v_target_tol_perc = Decode_u8(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_ctrl_mode_p4uh = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    p_dapm_dapm_cfg->offset_slot_pillar_uls_mm = Decode_si16(p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    p_dapm_dapm_cfg->is_offset_slot_pillar_active = Decode_u8(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->parallel_prefer_park_off_curb = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    p_dapm_dapm_cfg->offset_front_rear_slot_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->perp_prefer_align_large_slot = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->enable_kool = Decode_u8(p, p_pos);
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)))
    p_dapm_dapm_cfg->max_dist_bda_slam_m = Decode_u16(p, p_pos);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->safety_distance_p4uh_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->safety_distance_bda_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    p_dapm_dapm_cfg->prohibit_opp_plan_to_path = Decode_u8(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->allow_slot_obj_short_sml_depth = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
    p_dapm_dapm_cfg->ambient_air_temp_negative_error = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
    p_dapm_dapm_cfg->ambient_air_temp_positive_error = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->pin_path_blckd_timeout_s = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->pin_ponr_path_blckd_timeout_s = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->pout_path_blckd_timeout_s = Decode_u8(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->allow_front_over_curb = Decode_u8(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->allow_rear_over_curb = Decode_u8(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->allow_wheel_on_curb = Decode_u8(p, p_pos);
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
    p_dapm_dapm_cfg->reachable_hitch_angle_abort_distance_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
    p_dapm_dapm_cfg->reachable_hitch_angle_abort_threshold_u16f = Decode_u16(p, p_pos);
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_dapm_dapm_cfg->rws_bp_ha_u16f[i] = Decode_u16(p, p_pos);
        }
    }
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
    p_dapm_dapm_cfg->rws_error_thresh_u16f = Decode_u16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->init_cov_hitch_angle = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->init_cov_effwb = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->init_cov_offset = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->process_cov_hitch_angle = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->process_cov_effwb = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->process_cov_offset = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->cov_threshold_effwb = Decode_si16(p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->cov_threshold_offset = Decode_si16(p, p_pos);
#endif
    p_dapm_dapm_cfg->del_submrg_pnts_stndstl = Decode_u8(p, p_pos);
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
    p_dapm_dapm_cfg->Hum_max_ope = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
    p_dapm_dapm_cfg->Hum_min_ope = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
    SERL_DecDAPM_us_sensor_door_cfg_S(&p_dapm_dapm_cfg->sensor_door_cfg, p, p_pos);
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
    SERL_DecUSV_door_Config_S(&p_dapm_dapm_cfg->sgf_door_gnd_param, p, p_pos);
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
    SERL_DecDAPM_door_distances_cfg_S(&p_dapm_dapm_cfg->distances_door_cfg, p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->perp_reduced_target_vel_10th_kph = Decode_u8(p, p_pos);
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
    p_dapm_dapm_cfg->decel_abort_mm_s2 = Decode_u16(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_light_cond_filt_p4uh = Decode_u8(p, p_pos);
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
    p_dapm_dapm_cfg->pos_acc_ffwd_multip_100th = Decode_u8(p, p_pos);
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
    p_dapm_dapm_cfg->neg_acc_ffwd_multip_100th = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_dapm_dapm_cfg->odom_timestamp_correction_offset_2us = Decode_u16(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->dist_goal_over_roadmark_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->dts_low_dist_debounce_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_dapm_dapm_cfg->perp_max_slotlen_align_start_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
    p_dapm_dapm_cfg->max_abs_dec_em_brk_mm_s2 = Decode_u16(p, p_pos);
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->lot_tol_to_stop_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_dapm_dapm_cfg->perp_reduced_target_vel_dist_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    p_dapm_dapm_cfg->par_slot_ang_cor_ext_odo_u16f = Decode_u16(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->p4uh_driv_dist_max_steer_m = Decode_u8(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->p4uh_tight_area_lat_tol_cm = Decode_u8(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_dapm_cfg->braking_driving_direction = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_movement_blockage_abort = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))
    p_dapm_dapm_cfg->min_long_safety_dist_to_ped_cm = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))
    p_dapm_dapm_cfg->min_side_safety_dist_to_ped_cm = Decode_u8(p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
    SERL_DecDAPM_sens_mapping_S(&p_dapm_dapm_cfg->dapm_sens_map, p, p_pos);
#endif
    p_dapm_dapm_cfg->reduced_safety_mirror_folding_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->max_dist_all_tp4u_rec_m = Decode_u16(p, p_pos);
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->rear_axle_steering_coded_bda = Decode_u8(p, p_pos);
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_dapm_dapm_cfg->rear_axle_steering_coded_tp4u = Decode_u8(p, p_pos);
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
    SERL_DecDAPM_door_cfg_S(&p_dapm_dapm_cfg->door_cfg, p, p_pos);
#endif
#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    p_dapm_dapm_cfg->safety_dist_hanging_threshold_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_curb_visu = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_wheel_stopper_visu = Decode_u8(p, p_pos);
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_undef_obj_visu = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->wheel_arc_max_warning_distance = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->wheel_max_warning_angle = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->wheel_parallel_max_warning_distance = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->wheel_critical_distance = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->wheel_tube_safety = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->curb_memory_offset = Decode_u8(p, p_pos);
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->deb_sta_obj_disappear_ms = Decode_u32(p, p_pos);
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->deb_dyn_obj_disappear_ms = Decode_u16(p, p_pos);
#endif
    p_dapm_dapm_cfg->max_replay_speed_kph_PFLW = Decode_u8(p, p_pos);
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->sensor_source_filter = Decode_u8(p, p_pos);
#endif
    p_dapm_dapm_cfg->tp4u_obstacle_avoidance_coded = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_dist_to_stroke_mm = Decode_u16(p, p_pos);
#if (F_DAS_ULSD_BSD_3 == F_DAS_ON)
    SERL_DecUSV_Bsd_Config_S(&p_dapm_dapm_cfg->sgf_bsd_gnd_param, p, p_pos);
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_dapm_dapm_cfg->move_off_velocity_mm_s[i] = Decode_u16(p, p_pos);
        }
    }
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    p_dapm_dapm_cfg->max_deb_sta_obj_occluded_ms = Decode_u32(p, p_pos);
#endif
    p_dapm_dapm_cfg->max_replay_speed_kph_BDA = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_y_underbody_suppress_dist_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->cut_hmi_path_at_coll = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->early_gear_change_tol_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->min_dist_wheel_wheelstopper_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->suppress_offer_goal_dist_mm = Decode_u16(p, p_pos);
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
    p_dapm_dapm_cfg->enable_wp_visu_rear_axle_ref = Decode_u8(p, p_pos);
#endif
# if (F_DAS_PARK_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)
    p_dapm_dapm_cfg->obj_vel_constr_radius_mm = Decode_u16(p, p_pos);
#endif
    p_dapm_dapm_cfg->enable_path_connection_tp4u = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->tol_dist_path_connect_tp4u_mm = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->tol_angle_path_connect_tp4u_u16f = Decode_u16(p, p_pos);
    p_dapm_dapm_cfg->trailer_recognition_mode = Decode_u8(p, p_pos);
    p_dapm_dapm_cfg->max_curve_replay_speed_10th_kph = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_acoustical_cfg_S*/
void SERL_DecDAPM_sect_acoustical_cfg_S(struct DAPM_sect_acoustical_cfg_S* p_dapm_sect_acoustical_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_dapm_sect_acoustical_cfg->acoustical_border_pos_x_mm = Decode_si16(p, p_pos);
    p_dapm_sect_acoustical_cfg->acoustical_border_dist_front_mm = Decode_si16(p, p_pos);
    p_dapm_sect_acoustical_cfg->acoustical_border_dist_rear_mm = Decode_si16(p, p_pos);
    p_dapm_sect_acoustical_cfg->acoustical_mapping = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->acoustical_warn_strategy = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->force_continuous_tone = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->weak_ct_speaker_ctrl_value = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->suppress_tone_vs_wd_in_ss = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->is_dt_sync_req = Decode_u8(p, p_pos);
    p_dapm_sect_acoustical_cfg->reserve1 = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_graphical_cfg_S*/
void SERL_DecDAPM_sect_graphical_cfg_S(struct DAPM_sect_graphical_cfg_S* p_dapm_sect_graphical_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_dapm_sect_graphical_cfg->graphical_warn_strategy = Decode_u8(p, p_pos);
    p_dapm_sect_graphical_cfg->min_length_long_high_obj_cm = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_trend_cfg_S*/
void SERL_DecDAPM_sect_trend_cfg_S(struct DAPM_sect_trend_cfg_S* p_dapm_sect_trend_cfg,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_sect_trend_cfg->it_trend_strategy_front = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->ct_trend_strategy_front = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->it_trend_strategy_rear = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->ct_trend_strategy_rear = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->it_trend_strategy_left = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->ct_trend_strategy_left = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->it_trend_strategy_right = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->ct_trend_strategy_right = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->it_trend_strategy_vs_wd = Decode_u8(p, p_pos);
    p_dapm_sect_trend_cfg->ct_trend_strategy_vs_wd = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_tube_cfg_S*/
void SERL_DecDAPM_sect_tube_cfg_S(struct DAPM_sect_tube_cfg_S* p_dapm_sect_tube_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    p_dapm_sect_tube_cfg->tube_safety_dist_cm = Decode_u8(p, p_pos);
    p_dapm_sect_tube_cfg->tube_type = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_shift_cfg_S*/
void SERL_DecDAPM_sect_shift_cfg_S(struct DAPM_sect_shift_cfg_S* p_dapm_sect_shift_cfg,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_sect_shift_cfg->p0_shift_cm = Decode_u8(p, p_pos);
    p_dapm_sect_shift_cfg->p1_shift_cm = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_cfg_S*/
void SERL_DecDAPM_sect_cfg_S(struct DAPM_sect_cfg_S* p_dapm_sect_cfg,
                             const u8* p,
                             u32* p_pos)
{

    SERL_DecDAPM_sect_acoustical_cfg_S(&p_dapm_sect_cfg->sect_acoustical_cfg, p, p_pos);
    SERL_DecDAPM_sect_graphical_cfg_S(&p_dapm_sect_cfg->sect_graphical_cfg, p, p_pos);
    SERL_DecDAPM_sect_trend_cfg_S(&p_dapm_sect_cfg->sect_trend_cfg, p, p_pos);
    SERL_DecDAPM_sect_tube_cfg_S(&p_dapm_sect_cfg->sect_tube_cfg, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_sect_cfg->sensor_src_filter, p, p_pos);
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            SERL_DecDAPM_sect_shift_cfg_S(&p_dapm_sect_cfg->sect_rear_sector_shift[i], p, p_pos);
        }
    }
    p_dapm_sect_cfg->deact_speed_hyst_100thkph = Decode_u16(p, p_pos);
    p_dapm_sect_cfg->is_curb_suppr_front_rear_active = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->is_curb_suppr_side_active = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->high_velo_ops_mode = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->min_high_velo_ops_kmh = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->num_sect_trailer_hitch_span = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->dist_to_warn_in_contour_cm = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->activate_front_on_active_only = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->sync_scan_to_warn = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->use_spatial_alloc_on_start = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->use_max_ct_for_min_lsp = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->use_sync_to_scan_in_ss_only = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->use_steerable_rear_axle = Decode_u8(p, p_pos);
    p_dapm_sect_cfg->enable_wall_detection = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_hysteresis_cfg_S*/
void SERL_DecDAPM_sect_hysteresis_cfg_S(struct DAPM_sect_hysteresis_cfg_S* p_dapm_sect_hysteresis_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_dapm_sect_hysteresis_cfg->hyst_dist_time_a_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_dist_time_d_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_dist_ss_time_a_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_dist_ss_time_d_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_obj_time_entry_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_obj_time_exit_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_time_entry_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_time_exit_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_obj_ss_time_entry_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_obj_ss_time_exit_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_ss_time_entry_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_ss_time_exit_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->hyst_obj_time_fast_steer_ms = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->min_v_wa_fast_hyst_u16fs = Decode_u16(p, p_pos);
    p_dapm_sect_hysteresis_cfg->sect_hyst_dist_cm = Decode_u8(p, p_pos);
    p_dapm_sect_hysteresis_cfg->adj_sect_hyst_inac_cm = Decode_u8(p, p_pos);
    p_dapm_sect_hysteresis_cfg->adj_sect_hyst_ac_cm = Decode_u8(p, p_pos);
}

/*KEY: DAPM_sect_point_S*/
void SERL_DecDAPM_sect_point_S(struct DAPM_sect_point_S* p_dapm_sect_point,
                               const u8* p,
                               u32* p_pos)
{

    p_dapm_sect_point->x_mm = Decode_si16(p, p_pos);
    p_dapm_sect_point->y_mm = Decode_si16(p, p_pos);
    p_dapm_sect_point->angle_u16f = Decode_u16(p, p_pos);
}

/*KEY: DAPM_sect_layout_cfg_S*/
void SERL_DecDAPM_sect_layout_cfg_S(struct DAPM_sect_layout_cfg_S* p_dapm_sect_layout_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 17; i++)
        {
            SERL_DecDAPM_sect_point_S(&p_dapm_sect_layout_cfg->sector_points[i], p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_active_cfg[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_type_cfg[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_p0_depth_cm_cfg[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_p1_depth_cm_cfg[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_ct_border_cm_cfg[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_dapm_sect_layout_cfg->sector_it_border_cm_cfg[i] = Decode_u8(p, p_pos);
        }
    }
}

/*KEY: DAPM_vdim_cfg_S*/
#if (F_DAS_SECTOR_1 == F_DAS_ON)
void SERL_DecDAPM_vdim_cfg_S(struct DAPM_vdim_cfg_S* p_dapm_vdim_cfg,
                             const u8* p,
                             u32* p_pos)
{

    SERL_DecDAPM_sect_cfg_S(&p_dapm_vdim_cfg->sect_cfg, p, p_pos);
    SERL_DecDAPM_sect_hysteresis_cfg_S(&p_dapm_vdim_cfg->sect_hysteresis_cfg, p, p_pos);
    SERL_DecDAPM_sect_layout_cfg_S(&p_dapm_vdim_cfg->sect_layout_cfg, p, p_pos);
    p_dapm_vdim_cfg->edgcov_min_wa_u16 = Decode_u16(p, p_pos);
    p_dapm_vdim_cfg->edgcov_enable = Decode_u8(p, p_pos);
    p_dapm_vdim_cfg->edgcov_max_warning_dist_cm = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SECTOR_1 == F_DAS_ON) */

/*KEY: DAPM_dsfe_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void SERL_DecDAPM_dsfe_cfg_S(struct DAPM_dsfe_cfg_S* p_dapm_dsfe_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_dsfe_cfg->rel_velocity_slope = Decode_si16(p, p_pos);
    p_dapm_dsfe_cfg->stagnation_delay_ms = Decode_u16(p, p_pos);
    p_dapm_dsfe_cfg->delay_time_factor = Decode_u16(p, p_pos);
    p_dapm_dsfe_cfg->act_speed_wind_nse_flt_100kph = Decode_u16(p, p_pos);
    p_dapm_dsfe_cfg->noise_high_thresh = Decode_si16(p, p_pos);
    p_dapm_dsfe_cfg->noise_low_thresh = Decode_si16(p, p_pos);
    p_dapm_dsfe_cfg->act_speed_enh_offset_100th_kph = Decode_u16(p, p_pos);
    p_dapm_dsfe_cfg->offset_margin_mm = Decode_u16(p, p_pos);
}
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_sai_nse_det_cfg_S*/
void SERL_DecDAPM_sai_nse_det_cfg_S(struct DAPM_sai_nse_det_cfg_S* p_dapm_sai_nse_det_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_dapm_sai_nse_det_cfg->noise_integration_constant_low = Decode_u32(p, p_pos);
    p_dapm_sai_nse_det_cfg->noise_integration_constant_high = Decode_u32(p, p_pos);
    p_dapm_sai_nse_det_cfg->noise_std_thresh = Decode_u16(p, p_pos);
    p_dapm_sai_nse_det_cfg->noise_high_thresh = Decode_u16(p, p_pos);
    p_dapm_sai_nse_det_cfg->min_spd_nse_est_upd_100th_kph = Decode_u16(p, p_pos);
}

/*KEY: DAPM_sai_cfg_S*/
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
void SERL_DecDAPM_sai_cfg_S(struct DAPM_sai_cfg_S* p_dapm_sai_cfg,
                            const u8* p,
                            u32* p_pos)
{

    SERL_DecDAPM_sai_nse_det_cfg_S(&p_dapm_sai_cfg->noise_det_cfg, p, p_pos);
    p_dapm_sai_cfg->t_tune_blocking_fov_ms = Decode_si16(p, p_pos);
    p_dapm_sai_cfg->t_tune_uc_det_fov_ms = Decode_si16(p, p_pos);
    p_dapm_sai_cfg->warn_hold_time_ms = Decode_u16(p, p_pos);
    p_dapm_sai_cfg->max_rel_speed_to_warn_100th_kph = Decode_u16(p, p_pos);
    p_dapm_sai_cfg->min_speed_uc_det_100th_kph = Decode_u16(p, p_pos);
    p_dapm_sai_cfg->min_rel_speed_pfr_100th_kph = Decode_u16(p, p_pos);
    p_dapm_sai_cfg->max_dist_considered_mm = Decode_u16(p, p_pos);
    p_dapm_sai_cfg->both_sides_quiet_logic = Decode_u8(p, p_pos);
    p_dapm_sai_cfg->reserved = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON) */

/*KEY: DAPM_ULFC_sgw_blend_out_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
void SERL_DecDAPM_ULFC_sgw_blend_out_cfg_S(struct DAPM_ULFC_sgw_blend_out_cfg_S* p_dapm_ulfc_sgw_blend_out_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

    p_dapm_ulfc_sgw_blend_out_cfg->phys_sens_id_rx = Decode_u8(p, p_pos);
    p_dapm_ulfc_sgw_blend_out_cfg->phys_sens_id_tx = Decode_u8(p, p_pos);
    p_dapm_ulfc_sgw_blend_out_cfg->distance_min_cm = Decode_u8(p, p_pos);
    p_dapm_ulfc_sgw_blend_out_cfg->distance_max_cm = Decode_u8(p, p_pos);
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
    p_dapm_ulfc_sgw_blend_out_cfg->is_symmetric = Decode_u8(p, p_pos);
#endif
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)) */

/*KEY: DAPM_ULFC_blend_out_S*/
void SERL_DecDAPM_ULFC_blend_out_S(struct DAPM_ULFC_blend_out_S* p_dapm_ulfc_blend_out,
                                   const u8* p,
                                   u32* p_pos)
{

#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            SERL_DecDAPM_ULFC_sgw_blend_out_cfg_S(&p_dapm_ulfc_blend_out->sgw_blend_out_cfg[i], p, p_pos);
        }
    }
#endif
    p_dapm_ulfc_blend_out->trailer_hitch_min_dist_cm = Decode_u8(p, p_pos);
    p_dapm_ulfc_blend_out->trailer_hitch_max_dist_cm = Decode_u8(p, p_pos);
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    p_dapm_ulfc_blend_out->min_wheel_dist_cm = Decode_u8(p, p_pos);
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    p_dapm_ulfc_blend_out->max_wheel_dist_cm = Decode_u8(p, p_pos);
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    p_dapm_ulfc_blend_out->min_blindout_stangle_deg = Decode_u8(p, p_pos);
#endif
#if (F_DAS_ULFX_3_BIN0_TRACKING_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_dapm_ulfc_blend_out->disable_bin0_trck_phy_sens_mask[i] = Decode_u16(p, p_pos);
        }
    }
#endif
}

/*KEY: DAPM_bsda_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void SERL_DecDAPM_bsda_cfg_S(struct DAPM_bsda_cfg_S* p_dapm_bsda_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_bsda_cfg->alarm_indication_hyst_ms = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->deact_speed_hyst_100thkph = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->filter_wheel_angle = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->filter_wheel_angle_hyst = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->filter_deact_speed_100thkph = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->filter_deact_spd_hyst_100thkph = Decode_u16(p, p_pos);
    p_dapm_bsda_cfg->min_speed_active_kmh = Decode_u8(p, p_pos);
    p_dapm_bsda_cfg->max_speed_active_kmh = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_USFC_ice_mud_cfg_S*/
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
void SERL_DecDAPM_USFC_ice_mud_cfg_S(struct DAPM_USFC_ice_mud_cfg_S* p_dapm_usfc_ice_mud_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_dapm_usfc_ice_mud_cfg->imd_reset_lower_range_10th_khz = Decode_u8(p, p_pos);
    p_dapm_usfc_ice_mud_cfg->imd_reset_upper_range_10th_khz = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) */

/*KEY: DAPM_USFC_misalignment_cfg_S*/
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
void SERL_DecDAPM_USFC_misalignment_cfg_S(struct DAPM_USFC_misalignment_cfg_S* p_dapm_usfc_misalignment_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    p_dapm_usfc_misalignment_cfg->front_del_alpha_lower_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->front_beta_upper_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->front_del_alpha_upper_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->front_beta_lower_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->rear_del_alpha_upper_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->rear_del_alpha_lower_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->rear_beta_upper_th = Decode_u16(p, p_pos);
    p_dapm_usfc_misalignment_cfg->rear_beta_lower_th = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON) */

/*KEY: DAPM_ulfm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_ulfm_cfg_S(struct DAPM_ulfm_cfg_S* p_dapm_ulfm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
    SERL_DecDAPM_dsfe_cfg_S(&p_dapm_ulfm_cfg->dsfe_cfg, p, p_pos);
#endif
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
    SERL_DecDAPM_sai_cfg_S(&p_dapm_ulfm_cfg->sai_cfg, p, p_pos);
#endif
    SERL_DecDAPM_ULFC_blend_out_S(&p_dapm_ulfm_cfg->ulfc_blend_out, p, p_pos);
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
    SERL_DecDAPM_bsda_cfg_S(&p_dapm_ulfm_cfg->bsda_cfg, p, p_pos);
#endif
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
    SERL_DecDAPM_USFC_ice_mud_cfg_S(&p_dapm_ulfm_cfg->kurc_ice_mud, p, p_pos);
#endif
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
    SERL_DecDAPM_USFC_misalignment_cfg_S(&p_dapm_ulfm_cfg->misa_cfg, p, p_pos);
#endif
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_bsd_lps_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void SERL_DecDAPM_bsd_lps_offset(struct DAPM_bsd_lps_offset* p_dapm_bsd_lps_offset,
                                 const u8* p,
                                 u32* p_pos)
{

    p_dapm_bsd_lps_offset->temp_1 = Decode_si16(p, p_pos);
    p_dapm_bsd_lps_offset->temp_2 = Decode_si16(p, p_pos);
    p_dapm_bsd_lps_offset->temp_3 = Decode_si16(p, p_pos);
    p_dapm_bsd_lps_offset->temp_4 = Decode_si16(p, p_pos);
    p_dapm_bsd_lps_offset->temp_5 = Decode_si16(p, p_pos);
}
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_bsd_lpe_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void SERL_DecDAPM_bsd_lpe_offset(struct DAPM_bsd_lpe_offset* p_dapm_bsd_lpe_offset,
                                 const u8* p,
                                 u32* p_pos)
{

    p_dapm_bsd_lpe_offset->temp_1 = Decode_si16(p, p_pos);
    p_dapm_bsd_lpe_offset->temp_2 = Decode_si16(p, p_pos);
    p_dapm_bsd_lpe_offset->temp_3 = Decode_si16(p, p_pos);
    p_dapm_bsd_lpe_offset->temp_4 = Decode_si16(p, p_pos);
    p_dapm_bsd_lpe_offset->temp_5 = Decode_si16(p, p_pos);
}
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_thresholds_S*/
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
void SERL_DecDAPM_thresholds_S(struct DAPM_thresholds_S* p_dapm_thresholds,
                               const u8* p,
                               u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_side_psm_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_side_psm_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_side_psm_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_side_psm_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_side_psm_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_inner_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_inner_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_inner_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_inner_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_inner_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_psm_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_psm_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_psm_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_psm_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_psm_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_outer_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_outer_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_outer_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_outer_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_outer_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_inner_upa_t1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_inner_upa_t2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_inner_upa_t3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_inner_upa_t4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_inner_upa_t5[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_bsd_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_bsd_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_bsd_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_bsd_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->front_side_bsd_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_bsd_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_bsd_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_bsd_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_bsd_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_thresholds->rear_outer_bsd_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lps_offset(&p_dapm_thresholds->front_side_lps_low_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lps_offset(&p_dapm_thresholds->front_side_lps_high_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lpe_offset(&p_dapm_thresholds->front_side_lpe_low_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lpe_offset(&p_dapm_thresholds->front_side_lpe_high_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lps_offset(&p_dapm_thresholds->rear_outer_lps_low_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lps_offset(&p_dapm_thresholds->rear_outer_lps_high_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lpe_offset(&p_dapm_thresholds->rear_outer_lpe_low_speed, p, p_pos);
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
    SERL_DecDAPM_bsd_lpe_offset(&p_dapm_thresholds->rear_outer_lpe_high_speed, p, p_pos);
#endif
}
#endif /* #if (F_DAS_ULSD_AK_1 == F_DAS_ON) */

/*KEY: DAPM_hp_thresholds_S*/
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
void SERL_DecDAPM_hp_thresholds_S(struct DAPM_hp_thresholds_S* p_dapm_hp_thresholds,
                                  const u8* p,
                                  u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_psm_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_psm_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_psm_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_psm_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_psm_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_psm_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_psm_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_psm_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_psm_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_psm_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_upa_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_upa_hp_t2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_upa_hp_t3[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_upa_hp_t4[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_upa_hp_t5[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_side_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_outer_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->rear_inner_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_side_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_outer_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_dapm_hp_thresholds->front_inner_bsd_hp_t1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
}
#endif /* #if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON) */

/*KEY: DAPM_temperature_hyst_S*/
void SERL_DecDAPM_temperature_hyst_S(struct DAPM_temperature_hyst_S* p_dapm_temperature_hyst,
                                     const u8* p,
                                     u32* p_pos)
{

    p_dapm_temperature_hyst->threshold_1 = Decode_si8(p, p_pos);
    p_dapm_temperature_hyst->threshold_2 = Decode_si8(p, p_pos);
    p_dapm_temperature_hyst->threshold_3 = Decode_si8(p, p_pos);
    p_dapm_temperature_hyst->threshold_4 = Decode_si8(p, p_pos);
    p_dapm_temperature_hyst->hysteresis = Decode_u8(p, p_pos);
}

/*KEY: DAPM_speed_hyst_360_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
void SERL_DecDAPM_speed_hyst_360_S(struct DAPM_speed_hyst_360_S* p_dapm_speed_hyst_360,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_speed_hyst_360->slow_to_fast_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_360->fast_to_psm_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_360->psm_to_full_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_360->full_to_psm_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_360->psm_to_fast_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_360->fast_to_slow_kmh = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON) */

/*KEY: DAPM_speed_hyst_fms_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
void SERL_DecDAPM_speed_hyst_fms_S(struct DAPM_speed_hyst_fms_S* p_dapm_speed_hyst_fms,
                                   const u8* p,
                                   u32* p_pos)
{

    p_dapm_speed_hyst_fms->slow_to_fast_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_fms->fast_to_full_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_fms->full_to_fast_kmh = Decode_u8(p, p_pos);
    p_dapm_speed_hyst_fms->fast_to_slow_kmh = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON) */

/*KEY: DAPM_ulsm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void SERL_DecDAPM_ulsm_cfg_S(struct DAPM_ulsm_cfg_S* p_dapm_ulsm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
    SERL_DecDAPM_thresholds_S(&p_dapm_ulsm_cfg->thresholds_cfg, p, p_pos);
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
    SERL_DecDAPM_hp_thresholds_S(&p_dapm_ulsm_cfg->thresholds_hp_cfg, p, p_pos);
#endif
    SERL_DecDAPM_temperature_hyst_S(&p_dapm_ulsm_cfg->temp_hyst_cfg, p, p_pos);
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
    SERL_DecDAPM_speed_hyst_360_S(&p_dapm_ulsm_cfg->speed_hyst_360_cfg, p, p_pos);
#endif
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
    SERL_DecDAPM_speed_hyst_fms_S(&p_dapm_ulsm_cfg->speed_hyst_fms_cfg, p, p_pos);
#endif
    p_dapm_ulsm_cfg->thr_subtract_value = Decode_u8(p, p_pos);
    p_dapm_ulsm_cfg->lowering_limit = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_fusl_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_fusl_cfg_S(struct DAPM_fusl_cfg_S* p_dapm_fusl_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_fusl_cfg->submerging_zone_front_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submerging_zone_rear_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submerging_zone_sides_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submerging_zone_corner_front_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submerging_zone_corner_rear_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submerging_tracing_threshold_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->guard_zone_under_vehicle_cm = Decode_u8(p, p_pos);
    p_dapm_fusl_cfg->submering_corner_zone_offset_y_front_cm = Decode_si8(p, p_pos);
    p_dapm_fusl_cfg->submering_corner_zone_offset_y_rear_cm = Decode_si8(p, p_pos);
}
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_loha_to_maze_cfg_S*/
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
void SERL_DecDAPM_loha_to_maze_cfg_S(struct DAPM_loha_to_maze_cfg_S* p_dapm_loha_to_maze_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_dapm_loha_to_maze_cfg->visibility_bm = Decode_u32(p, p_pos);
}
#endif /* #if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON) */

/*KEY: DAPM_objm_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_objm_cfg_S(struct DAPM_objm_cfg_S* p_dapm_objm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    SERL_DecDAPM_fusl_cfg_S(&p_dapm_objm_cfg->fusl_cfg, p, p_pos);
#endif
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
    SERL_DecDAPM_loha_to_maze_cfg_S(&p_dapm_objm_cfg->lom_to_maze_cfg, p, p_pos);
#endif
}
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_drdi_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_drdi_cfg_S(struct DAPM_drdi_cfg_S* p_dapm_drdi_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_drdi_cfg->wheel_cnt_for_sure = Decode_u8(p, p_pos);
    p_dapm_drdi_cfg->reserve1 = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_cast_cfg_S*/
void SERL_DecDAPM_cast_cfg_S(struct DAPM_cast_cfg_S* p_dapm_cast_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_cast_cfg->fast_standstill_time_ms = Decode_u16(p, p_pos);
    p_dapm_cast_cfg->slow_standstill_time_ms = Decode_u16(p, p_pos);
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    p_dapm_cast_cfg->nb_pulses_release_fast_standstill = Decode_u8(p, p_pos);
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    p_dapm_cast_cfg->nb_pulses_release_slow_standstill = Decode_u8(p, p_pos);
#endif
    p_dapm_cast_cfg->cycle_time_ms = Decode_u16(p, p_pos);
}

/*KEY: DAPM_swof_cfg_S*/
#if (F_DAS_SWOF_1 == F_DAS_ON)
void SERL_DecDAPM_swof_cfg_S(struct DAPM_swof_cfg_S* p_dapm_swof_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_swof_cfg->max_steer_moment_10th_nm = Decode_u16(p, p_pos);
    p_dapm_swof_cfg->max_wheel_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_swof_cfg->max_wheel_angle_vel_u16f_s = Decode_u16(p, p_pos);
    p_dapm_swof_cfg->max_wheel_angle_offset_u16f = Decode_u16(p, p_pos);
    p_dapm_swof_cfg->min_delta_offset_to_store_u16f = Decode_u16(p, p_pos);
    p_dapm_swof_cfg->min_veh_speed_kmh = Decode_u8(p, p_pos);
    p_dapm_swof_cfg->min_veh_speed_to_store_kmh = Decode_u8(p, p_pos);
    p_dapm_swof_cfg->max_veh_speed_to_store_kmh = Decode_u8(p, p_pos);
    p_dapm_swof_cfg->reserve1 = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SWOF_1 == F_DAS_ON) */

/*KEY: DAPM_wcca_cfg_ratio_left_right_x1_S*/
void SERL_DecDAPM_wcca_cfg_ratio_left_right_x1_S(struct DAPM_wcca_cfg_ratio_left_right_x1_S* p_dapm_wcca_cfg_ratio_left_right_x1,
                                                 const u8* p,
                                                 u32* p_pos)
{

    p_dapm_wcca_cfg_ratio_left_right_x1->min_value = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->max_value = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->min_driven_way_m = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->max_yaw_rate_grad = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->max_wheel_angle_grad = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->min_speed_kmh = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_ratio_left_right_x1->max_speed_kmh = Decode_u8(p, p_pos);
}

/*KEY: DAPM_wcca_cfg_abs_circum_x2_S*/
void SERL_DecDAPM_wcca_cfg_abs_circum_x2_S(struct DAPM_wcca_cfg_abs_circum_x2_S* p_dapm_wcca_cfg_abs_circum_x2,
                                           const u8* p,
                                           u32* p_pos)
{

    p_dapm_wcca_cfg_abs_circum_x2->min_value = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->max_value = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->min_yaw_rate_grad = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->max_yaw_rate_grad = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->min_calc_steps = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->max_force_100th_m_rad_s_2 = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->max_delta_speed_100th_m_s = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->speed_factor = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->min_speed_kmh = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->max_speed_kmh = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_abs_circum_x2->min_bins = Decode_u8(p, p_pos);
}

/*KEY: DAPM_wcca_cfg_avrg_calc_S*/
void SERL_DecDAPM_wcca_cfg_avrg_calc_S(struct DAPM_wcca_cfg_avrg_calc_S* p_dapm_wcca_cfg_avrg_calc,
                                       const u8* p,
                                       u32* p_pos)
{

    p_dapm_wcca_cfg_avrg_calc->req_diff_reset_mm = Decode_u16(p, p_pos);
    p_dapm_wcca_cfg_avrg_calc->cnt_wheel_circum_min = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_avrg_calc->cnt_wheel_circum_max = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_avrg_calc->safety_10thpercent = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_avrg_calc->min_wheel_circum_deviation_mm = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg_avrg_calc->req_cnt_reset = Decode_u8(p, p_pos);
}

/*KEY: DAPM_wcca_cfg_S*/
#if (F_DAS_WCCA_1 == F_DAS_ON)
void SERL_DecDAPM_wcca_cfg_S(struct DAPM_wcca_cfg_S* p_dapm_wcca_cfg,
                             const u8* p,
                             u32* p_pos)
{

    SERL_DecDAPM_wcca_cfg_ratio_left_right_x1_S(&p_dapm_wcca_cfg->cfg_x1, p, p_pos);
    SERL_DecDAPM_wcca_cfg_abs_circum_x2_S(&p_dapm_wcca_cfg->cfg_x2, p, p_pos);
    SERL_DecDAPM_wcca_cfg_avrg_calc_S(&p_dapm_wcca_cfg->cfg_avg, p, p_pos);
    p_dapm_wcca_cfg->track_width_offset_mm = Decode_si16(p, p_pos);
    p_dapm_wcca_cfg->enable_avg_calc = Decode_u8(p, p_pos);
    p_dapm_wcca_cfg->calc_weight = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_WCCA_1 == F_DAS_ON) */

/*KEY: DAPM_ooca_cfg_S*/
void SERL_DecDAPM_ooca_cfg_S(struct DAPM_ooca_cfg_S* p_dapm_ooca_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_SWOF_1 == F_DAS_ON)
    SERL_DecDAPM_swof_cfg_S(&p_dapm_ooca_cfg->swof_cfg, p, p_pos);
#endif
#if (F_DAS_WCCA_1 == F_DAS_ON)
    SERL_DecDAPM_wcca_cfg_S(&p_dapm_ooca_cfg->wcca_cfg, p, p_pos);
#endif
    p_dapm_ooca_cfg->ooca_estimation_mode = Decode_u8(p, p_pos);
    p_dapm_ooca_cfg->reserve1 = Decode_u8(p, p_pos);
}

/*KEY: DAPM_odoc_adjustment_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_adjustment_cfg_S(struct DAPM_odoc_adjustment_cfg_S* p_dapm_odoc_adjustment_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_dapm_odoc_adjustment_cfg->max_angle_allowed = Decode_u32(p, p_pos);
    p_dapm_odoc_adjustment_cfg->adj_min_angle_allowed = Decode_u16(p, p_pos);
    p_dapm_odoc_adjustment_cfg->adj_min_velocity_time_ms = Decode_u16(p, p_pos);
    p_dapm_odoc_adjustment_cfg->adj_task_cnt_sample_time_ms = Decode_u16(p, p_pos);
    p_dapm_odoc_adjustment_cfg->adj_max_task_cnt_time_ms = Decode_u16(p, p_pos);
    p_dapm_odoc_adjustment_cfg->adj_min_pulses = Decode_u8(p, p_pos);
    p_dapm_odoc_adjustment_cfg->reserve1 = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_int_veh_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_int_veh_cfg_S(struct DAPM_odoc_int_veh_cfg_S* p_dapm_odoc_int_veh_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_dapm_odoc_int_veh_cfg->odom_max_wheel_pulse_front = Decode_u32(p, p_pos);
    p_dapm_odoc_int_veh_cfg->odom_max_wheel_pulse_rear = Decode_u32(p, p_pos);
    p_dapm_odoc_int_veh_cfg->track_width_offset_rear_mm = Decode_si16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->max_veh_ang_correction_si16f = Decode_si16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->odom_pulses_per_rotation_front = Decode_u16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->odom_pulses_per_rotation_rear = Decode_u16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->min_wheel_circum_mm = Decode_u16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->max_wheel_circum_mm = Decode_u16(p, p_pos);
    p_dapm_odoc_int_veh_cfg->motion_model = Decode_u8(p, p_pos);
    p_dapm_odoc_int_veh_cfg->wheel_angle_delay_ms = Decode_u8(p, p_pos);
    p_dapm_odoc_int_veh_cfg->min_speed_to_use_yawrate_kph = Decode_u8(p, p_pos);
    p_dapm_odoc_int_veh_cfg->max_speed_to_use_mech_odom_kph = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_ext_veh_pos_cfg_S*/
void SERL_DecDAPM_odoc_ext_veh_pos_cfg_S(struct DAPM_odoc_ext_veh_pos_cfg_S* p_dapm_odoc_ext_veh_pos_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_dapm_odoc_ext_veh_pos_cfg->min_val_x_mm = Decode_si32(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->min_val_y_mm = Decode_si32(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->max_val_x_mm = Decode_u32(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->max_val_y_mm = Decode_u32(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->handle_overflow = Decode_u8(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->min_val_z_mm = Decode_si32(p, p_pos);
    p_dapm_odoc_ext_veh_pos_cfg->max_val_z_mm = Decode_u32(p, p_pos);
}

/*KEY: DAPM_odoc_ext_veh_cfg_S*/
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void SERL_DecDAPM_odoc_ext_veh_cfg_S(struct DAPM_odoc_ext_veh_cfg_S* p_dapm_odoc_ext_veh_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    SERL_DecDAPM_odoc_ext_veh_pos_cfg_S(&p_dapm_odoc_ext_veh_cfg->ext_veh_pos_cfg, p, p_pos);
    p_dapm_odoc_ext_veh_cfg->is_dr_dir_available = Decode_u8(p, p_pos);
    p_dapm_odoc_ext_veh_cfg->is_standstill_available = Decode_u8(p, p_pos);
    p_dapm_odoc_ext_veh_cfg->is_warn_dir_available = Decode_u8(p, p_pos);
    p_dapm_odoc_ext_veh_cfg->dist_to_release_slow_stndstl_mm = Decode_u8(p, p_pos);
    p_dapm_odoc_ext_veh_cfg->dist_to_release_fast_stndstl_mm = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odom_cfg_S*/
void SERL_DecDAPM_odom_cfg_S(struct DAPM_odom_cfg_S* p_dapm_odom_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    SERL_DecDAPM_drdi_cfg_S(&p_dapm_odom_cfg->drdi_cfg, p, p_pos);
#endif
    SERL_DecDAPM_cast_cfg_S(&p_dapm_odom_cfg->cast_cfg, p, p_pos);
    SERL_DecDAPM_ooca_cfg_S(&p_dapm_odom_cfg->ooca_cfg, p, p_pos);
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    SERL_DecDAPM_odoc_adjustment_cfg_S(&p_dapm_odom_cfg->adj_cfg, p, p_pos);
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    SERL_DecDAPM_odoc_int_veh_cfg_S(&p_dapm_odom_cfg->int_veh_cfg, p, p_pos);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    SERL_DecDAPM_odoc_ext_veh_cfg_S(&p_dapm_odom_cfg->ext_veh_cfg, p, p_pos);
#endif
}

/*KEY: DAPM_sime_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_sime_cfg_S(struct DAPM_sime_cfg_S* p_dapm_sime_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_sime_cfg->par_min_length_cumulated_cm = Decode_si16(p, p_pos);
    p_dapm_sime_cfg->perp_min_length_cumulated_cm = Decode_si16(p, p_pos);
    p_dapm_sime_cfg->height_cl_dist_x_offset_cm = Decode_si16(p, p_pos);
    p_dapm_sime_cfg->height_cl_dist_x_offset_hd_cm = Decode_si16(p, p_pos);
    p_dapm_sime_cfg->ang_to_detect_perp_parking = Decode_u16(p, p_pos);
    p_dapm_sime_cfg->ang_max_orient_passing_u16f = Decode_u16(p, p_pos);
    p_dapm_sime_cfg->max_sigma_mm = Decode_u16(p, p_pos);
    p_dapm_sime_cfg->is_beside_low_all_feat_curb = Decode_u8(p, p_pos);
    p_dapm_sime_cfg->par_curb_perc_high_points = Decode_u8(p, p_pos);
    p_dapm_sime_cfg->scar_par_filter_depth_offset_mm = Decode_u16(p, p_pos);
    p_dapm_sime_cfg->scar_per_filter_depth_offset_mm = Decode_u16(p, p_pos);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sdet_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_sdet_cfg_S(struct DAPM_sdet_cfg_S* p_dapm_sdet_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_sdet_cfg->virtual_slot_len_offset_perp_cm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->virtual_slot_len_offset_par_cm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->side_search_front_extension_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->front_search_front_extension_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->front_search_side_extension_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->side_passing_distance_max_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->side_allowed_slot_len_max_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->rear_axle_rear_sensor_dist_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->low_to_high_perp_pass_min_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->garage_allowed_slot_len_max_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->curve_detection_delta_ang_u16f = Decode_u16(p, p_pos);
    p_dapm_sdet_cfg->min_pass_radius_virt_slot_mm = Decode_u16(p, p_pos);
    p_dapm_sdet_cfg->curve_detection_distance_dm = Decode_u8(p, p_pos);
    p_dapm_sdet_cfg->side_velocity_slot_det_par_max = Decode_u8(p, p_pos);
    p_dapm_sdet_cfg->side_velocity_slot_det_per_max = Decode_u8(p, p_pos);
    p_dapm_sdet_cfg->side_search_x_ext_par_holslot_mm = Decode_si16(p, p_pos);
    p_dapm_sdet_cfg->side_search_x_ext_per_holslot_mm = Decode_si16(p, p_pos);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_srem_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void SERL_DecDAPM_srem_cfg_S(struct DAPM_srem_cfg_S* p_dapm_srem_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_srem_cfg->boundary_par_max_dist_obj_mm = Decode_si16(p, p_pos);
    p_dapm_srem_cfg->par_os_to_delay_report_slot_mm = Decode_si16(p, p_pos);
    p_dapm_srem_cfg->perp_os_to_delay_report_slot_mm = Decode_si16(p, p_pos);
    p_dapm_srem_cfg->min_len_of_slot_obj_mm = Decode_si16(p, p_pos);
    p_dapm_srem_cfg->max_ang_opp_start_u16f = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->orient_uncertainty_u16f = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->classify_obj_small_max_len_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->seg_len_face_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->end_offset_tiltout_end_dm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->start_offset_tiltout_end_dm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->end_offset_tiltout_start_dm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->start_offset_tiltout_start_dm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->max_y_dist_rem_dm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->offset_slot_start_uls_cm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->offset_slot_end_uls_cm = Decode_si8(p, p_pos);
    p_dapm_srem_cfg->rem_dist_horizontal_dm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->front_sens_clear_dist_cm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->back_sens_clear_dist_cm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->quality_depth_line_mm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->num_pts_lin_depth = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->length_to_reduce_quality_dm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->reduced_quality_depth_line_mm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->max_dx_vseg_dm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->exclude_thresh_corner_dm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->face_uncertainty_cm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->edge_uncertainty_cm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->min_dist_to_contour_cm = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->cons_curb_as_opp_side = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->min_obj_conf_big_rem = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->is_slot_suppressed_on_low_obj = Decode_u8(p, p_pos);
    p_dapm_srem_cfg->classify_max_small_len_side_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->min_depth_search_area_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->scar_par_fil_start_end_off_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->scar_per_fil_start_end_off_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->per_filter_deep_inside_slot_mm = Decode_u16(p, p_pos);
    p_dapm_srem_cfg->detect_inside_HS_first_detect_mm = Decode_u16(p, p_pos);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sout_cfg_S*/
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
void SERL_DecDAPM_sout_cfg_S(struct DAPM_sout_cfg_S* p_dapm_sout_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_sout_cfg->pa_min_length_offset_offer_mm = Decode_si16(p, p_pos);
    p_dapm_sout_cfg->pe_sa_width_mm = Decode_si16(p, p_pos);
    p_dapm_sout_cfg->pe_sa_y_offset_tobj_mm = Decode_u16(p, p_pos);
    p_dapm_sout_cfg->pe_veh_cont_filter_seg_dist_cm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pe_width_offset_cm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pe_min_dist_no_unscanned_dm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->min_dist_opp_dm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pa_offset_slot_extend_cm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pa_max_detect_dist_f_dm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pa_max_detect_dist_r_dm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->pa_max_stable_detect_dist_dm = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->chk_low_height_opp_side = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->is_slot_suppress_oppo_side = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->is_par_slot_oppo_side_unsharp = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->reserve1 = Decode_u8(p, p_pos);
    p_dapm_sout_cfg->parkout_fishbone_restrict_side = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_para_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_aligned_para_cfg_S(struct DAPM_past_aligned_para_cfg_S* p_dapm_past_aligned_para_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    p_dapm_past_aligned_para_cfg->min_slot_length_offset_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_slot_length_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->max_offset_sef_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->max_offset_sef_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_offset_entr_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->max_offset_entr_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->max_offset_entr_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->target_offset_entr_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->dist_pref_object_big_slot_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_dist_wheel_curb_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_dist_wall_driver_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_dist_wall_passenger_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_dist_wall_front_rear_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_dist_objects_with_marks_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->target_offset_entr_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_para_cfg->max_slot_length_mark_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_para_cfg->para_align_percent = Decode_si8(p, p_pos);
    p_dapm_past_aligned_para_cfg->prefer_align_end = Decode_u8(p, p_pos);
    p_dapm_past_aligned_para_cfg->allow_slot_without_start = Decode_u8(p, p_pos);
    p_dapm_past_aligned_para_cfg->allow_slot_without_end = Decode_u8(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_pref_dist_curb_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_para_cfg->min_offset_entr_mark_mm = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_perp_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_aligned_perp_cfg_S(struct DAPM_past_aligned_perp_cfg_S* p_dapm_past_aligned_perp_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    p_dapm_past_aligned_perp_cfg->min_slot_length_offset_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_slot_length_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->max_offset_sef_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->max_offset_sef_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_offset_entr_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->max_offset_entr_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->max_offset_entr_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->target_offset_entr_obj_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->dist_pref_object_big_slot_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_wheel_curb_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_wall_driver_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_wall_passenger_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_objects_with_marks_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->target_offset_entr_mark_mm = Decode_si16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->max_slot_length_mark_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->allow_slot_without_start = Decode_u8(p, p_pos);
    p_dapm_past_aligned_perp_cfg->allow_slot_without_end = Decode_u8(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_wall_rear_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_dist_wall_front_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_pref_dist_curb_mm = Decode_u16(p, p_pos);
    p_dapm_past_aligned_perp_cfg->min_offset_entr_mark_mm = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_past_cfg_S(struct DAPM_past_cfg_S* p_dapm_past_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    SERL_DecDAPM_past_aligned_para_cfg_S(&p_dapm_past_cfg->parallel, p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    SERL_DecDAPM_past_aligned_perp_cfg_S(&p_dapm_past_cfg->perpendicular, p, p_pos);
#endif
    p_dapm_past_cfg->min_dist_flank_park_out_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_max_slot_depth_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_min_length_center_align_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_min_length_auto_align_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_dist_driver_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_dist_passenger_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_max_offset_entr_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_min_dist_driver_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_min_dist_passenger_side_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->gar_min_dist_front_rear_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->para_max_depth_end_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->perp_max_offset_entr_update_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->perp_max_slot_length_obj_mm = Decode_u16(p, p_pos);
    p_dapm_past_cfg->front_max_allowed_slot_len_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->min_length_big_dive_in_slot_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->allow_slot_both_mark_and_obj = Decode_u8(p, p_pos);
    p_dapm_past_cfg->para_allow_slot_only_small_obj = Decode_u8(p, p_pos);
    p_dapm_past_cfg->para_allow_slot_without_big_end = Decode_u8(p, p_pos);
    p_dapm_past_cfg->para_allow_without_side_obj = Decode_u8(p, p_pos);
    p_dapm_past_cfg->gar_allow_center_pos_auto_align = Decode_u8(p, p_pos);
    p_dapm_past_cfg->perp_align_depth = Decode_u8(p, p_pos);
    p_dapm_past_cfg->reserve1 = Decode_u8(p, p_pos);
    p_dapm_past_cfg->peb_min_dist_pillar_mm = Decode_u16(p, p_pos);
    p_dapm_past_cfg->min_dist_long_park_out_mm = Decode_si16(p, p_pos);
    p_dapm_past_cfg->perp_mark_fishbone_relaxed_cond = Decode_u8(p, p_pos);
    p_dapm_past_cfg->pab_min_dist_axle_stopper_mm = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_psma_cfg_s*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_psma_cfg_s(struct DAPM_psma_cfg_s* p_dapm_psma_cfg_s,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_psma_cfg_s->garage_report_range_max_mm = Decode_si16(p, p_pos);
    p_dapm_psma_cfg_s->garage_report_width_max_mm = Decode_si16(p, p_pos);
    p_dapm_psma_cfg_s->max_dist_para_af_sl_end_cm = Decode_u16(p, p_pos);
    p_dapm_psma_cfg_s->max_dist_perp_af_sl_end_cm = Decode_u16(p, p_pos);
    p_dapm_psma_cfg_s->max_delta_veh_angle_perp_u16f = Decode_u16(p, p_pos);
    p_dapm_psma_cfg_s->allow_slots_at_standstill = Decode_u8(p, p_pos);
    p_dapm_psma_cfg_s->allow_slot_objstart_short = Decode_u8(p, p_pos);
    p_dapm_psma_cfg_s->allow_slot_objend_short = Decode_u8(p, p_pos);
    p_dapm_psma_cfg_s->reserve1 = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_coni_cfg_S*/
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
void SERL_DecDAPM_coni_cfg_S(struct DAPM_coni_cfg_S* p_dapm_coni_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_coni_cfg->bbox_slot_type_classification = Decode_u8(p, p_pos);
    p_dapm_coni_cfg->allow_slots_2_non_veh_obj_par = Decode_u8(p, p_pos);
    p_dapm_coni_cfg->allow_slots_2_non_veh_obj_per = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON) */

/*KEY: DAPM_film_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void SERL_DecDAPM_film_cfg_S(struct DAPM_film_cfg_S* p_dapm_film_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    SERL_DecDAPM_sime_cfg_S(&p_dapm_film_cfg->sime_cfg, p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    SERL_DecDAPM_sdet_cfg_S(&p_dapm_film_cfg->sdet_cfg, p, p_pos);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    SERL_DecDAPM_srem_cfg_S(&p_dapm_film_cfg->srem_cfg, p, p_pos);
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    SERL_DecDAPM_sout_cfg_S(&p_dapm_film_cfg->sout_cfg, p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    SERL_DecDAPM_past_cfg_S(&p_dapm_film_cfg->past_cfg, p, p_pos);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    SERL_DecDAPM_psma_cfg_s(&p_dapm_film_cfg->psma_cfg, p, p_pos);
#endif
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
    SERL_DecDAPM_coni_cfg_S(&p_dapm_film_cfg->coni_cfg, p, p_pos);
#endif
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_film_cfg->sensor_src_filter, p, p_pos);
    p_dapm_film_cfg->charging_pad_pos_x_mm = Decode_si16(p, p_pos);
    p_dapm_film_cfg->charging_pad_pos_y_mm = Decode_si16(p, p_pos);
    p_dapm_film_cfg->temp_threshold_low2high = Decode_si8(p, p_pos);
    p_dapm_film_cfg->enable_front_slot_on_laser = Decode_u8(p, p_pos);
    p_dapm_film_cfg->garage_velocity_slot_det_max = Decode_u8(p, p_pos);
    p_dapm_film_cfg->treat_unknown_as_low = Decode_u8(p, p_pos);
    p_dapm_film_cfg->obj_in_slot_restricted_HS_offer = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_pipo_cfg_S*/
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
void SERL_DecDAPM_pipo_cfg_S(struct DAPM_pipo_cfg_S* p_dapm_pipo_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_pipo_cfg->curv2_ipo_width_v1_100th_km = Decode_si16(p, p_pos);
    p_dapm_pipo_cfg->curv2_ipo_width_v2_100th_km = Decode_si16(p, p_pos);
    p_dapm_pipo_cfg->curv2_ipo_width_b1_cm = Decode_u8(p, p_pos);
    p_dapm_pipo_cfg->curv2_ipo_width_b2_cm = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_paco_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_paco_cfg_S(struct DAPM_paco_cfg_S* p_dapm_paco_cfg,
                             const u8* p,
                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_cfg->veh_vel_tbl_100th_kmh[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_cfg->veh_vel_tbl_100th_kmh_bda[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_cfg->pole_tbl[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_cfg->pole_tbl_bda[i] = Decode_si8(p, p_pos);
        }
    }
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_paco_ext_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_paco_ext_cfg_S(struct DAPM_paco_ext_cfg_S* p_dapm_paco_ext_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_ext_cfg->veh_vel_tbl_100th_kmh[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_ext_cfg->veh_vel_tbl_100th_kmh_bda[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_ext_cfg->pole_tbl[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_dapm_paco_ext_cfg->pole_tbl_bda[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_strf_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_strf_cfg_S(struct DAPM_strf_cfg_S* p_dapm_strf_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_strf_cfg->gain_p_1024th_s = Decode_si16(p, p_pos);
    p_dapm_strf_cfg->time_to_reach_target_ms = Decode_si16(p, p_pos);
    p_dapm_strf_cfg->overshoot_wheel_ang_u16f = Decode_u16(p, p_pos);
    p_dapm_strf_cfg->tol_tgt_wheel_ang_u16f = Decode_u16(p, p_pos);
    p_dapm_strf_cfg->tol_tgt_wheel_ang2_u16f = Decode_u16(p, p_pos);
    p_dapm_strf_cfg->cooperative_steering_gain = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_torc_config_S*/
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
void SERL_DecDAPM_torc_config_S(struct DAPM_torc_config_S* p_dapm_torc_config,
                                const u8* p,
                                u32* p_pos)
{

    p_dapm_torc_config->gain_p = Decode_si16(p, p_pos);
    p_dapm_torc_config->gain_i = Decode_si16(p, p_pos);
    p_dapm_torc_config->gain_d = Decode_si16(p, p_pos);
    p_dapm_torc_config->gain_i_standstill = Decode_si16(p, p_pos);
    p_dapm_torc_config->forward_gain_acc = Decode_si16(p, p_pos);
    p_dapm_torc_config->forward_gain_vel = Decode_si16(p, p_pos);
    p_dapm_torc_config->forward_gain_ang = Decode_si16(p, p_pos);
    p_dapm_torc_config->limit_torque_output_100th_nm = Decode_si16(p, p_pos);
    p_dapm_torc_config->limit_torque_change_nm_s = Decode_si16(p, p_pos);
    p_dapm_torc_config->filt_fac_d_gain_1000th = Decode_u16(p, p_pos);
    p_dapm_torc_config->filt_fac_forward_acc_1000th = Decode_u16(p, p_pos);
    p_dapm_torc_config->filt_fac_forward_vel_1000th = Decode_u16(p, p_pos);
    p_dapm_torc_config->torque_scal_fac = Decode_u16(p, p_pos);
    p_dapm_torc_config->torque_finish_rate_100th_nm_s = Decode_u16(p, p_pos);
    p_dapm_torc_config->i_part_standstill_release_dist_mm = Decode_u16(p, p_pos);
    p_dapm_torc_config->tol_wa_standstill_perc = Decode_u8(p, p_pos);
}
#endif /* # if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_tipo_cfg_S*/
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
void SERL_DecDAPM_tipo_cfg_S(struct DAPM_tipo_cfg_S* p_dapm_tipo_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_tipo_cfg->forecast_ms = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_velc_cfg_S*/
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
void SERL_DecDAPM_velc_cfg_S(struct DAPM_velc_cfg_S* p_dapm_velc_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_velc_cfg->max_acc_mm_s2 = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->vel_ctrl_gain_i = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->vel_ctrl_gain_d = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->pos_ctrl_gain_p = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->vdyn_type = Decode_u8(p, p_pos);
    p_dapm_velc_cfg->reserve1 = Decode_u8(p, p_pos);
    p_dapm_velc_cfg->max_pos_dev_mm = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->max_i_acc_part_mm_s2 = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->vel_ctrl_high_gain_p = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->vel_ctrl_low_gain_p = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->filter_fac_vel_d_1000th = Decode_si16(p, p_pos);
    p_dapm_velc_cfg->filter_fac_pos_1000th = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) */

/*KEY: DAPM_vpex_cfg_S*/
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
void SERL_DecDAPM_vpex_cfg_S(struct DAPM_vpex_cfg_S* p_dapm_vpex_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_vpex_cfg->j_max_mm_s3 = Decode_u16(p, p_pos);
    p_dapm_vpex_cfg->remain_dist_act_distance_mm = Decode_u16(p, p_pos);
    p_dapm_vpex_cfg->min_standstill_time_100th_s = Decode_u8(p, p_pos);
    p_dapm_vpex_cfg->a_hold_veh_mms2 = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) */

/*KEY: DAPM_vhac_cfg_S*/
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
void SERL_DecDAPM_vhac_cfg_S(struct DAPM_vhac_cfg_S* p_dapm_vhac_cfg,
                             const u8* p,
                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_dapm_vhac_cfg->vel_table_100th_km_h_u16[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_dapm_vhac_cfg->gain_table_1000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_dapm_vhac_cfg->gain_table_tra_1000th[i] = Decode_u16(p, p_pos);
        }
    }
}
#endif /* #if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON) */

/*KEY: DAPM_vctm_cfg_S*/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_vctm_cfg_S(struct DAPM_vctm_cfg_S* p_dapm_vctm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
    SERL_DecDAPM_pipo_cfg_S(&p_dapm_vctm_cfg->pipo_cfg, p, p_pos);
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    SERL_DecDAPM_paco_cfg_S(&p_dapm_vctm_cfg->paco_cfg, p, p_pos);
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    SERL_DecDAPM_paco_ext_cfg_S(&p_dapm_vctm_cfg->paco_ext_cfg, p, p_pos);
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    SERL_DecDAPM_strf_cfg_S(&p_dapm_vctm_cfg->strf_cfg, p, p_pos);
#endif
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
    SERL_DecDAPM_torc_config_S(&p_dapm_vctm_cfg->torc_cfg, p, p_pos);
#endif
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
    SERL_DecDAPM_tipo_cfg_S(&p_dapm_vctm_cfg->tipo_cfg, p, p_pos);
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
    SERL_DecDAPM_velc_cfg_S(&p_dapm_vctm_cfg->velc_cfg, p, p_pos);
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    SERL_DecDAPM_vpex_cfg_S(&p_dapm_vctm_cfg->vpex_cfg, p, p_pos);
#endif
    p_dapm_vctm_cfg->max_wa_diff_for_acc_u16f = Decode_u16(p, p_pos);
    p_dapm_vctm_cfg->max_pos_ctrl_lag_mm = Decode_u16(p, p_pos);
    p_dapm_vctm_cfg->forecast_time_ms = Decode_u16(p, p_pos);
    p_dapm_vctm_cfg->debounce_steer_torque_100_ms = Decode_u8(p, p_pos);
    p_dapm_vctm_cfg->max_steering_torque_10th_nm = Decode_u8(p, p_pos);
    p_dapm_vctm_cfg->max_ang_ctrl_lag_u16f = Decode_u16(p, p_pos);
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
    SERL_DecDAPM_vhac_cfg_S(&p_dapm_vctm_cfg->vhac_cfg, p, p_pos);
#endif
    p_dapm_vctm_cfg->max_lateral_acc_mm_s2 = Decode_u16(p, p_pos);
#if ((F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON))
    p_dapm_vctm_cfg->a_max_mm_s2 = Decode_u16(p, p_pos);
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_dapm_vctm_cfg->move_off_acceleration_mm_s2[i] = Decode_u16(p, p_pos);
        }
    }
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_dapm_vctm_cfg->percentages_of_angular_vel_tbl1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_dapm_vctm_cfg->percentages_of_angular_acc_tbl1[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_dapm_vctm_cfg->percentages_of_angular_vel_tbl2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_dapm_vctm_cfg->percentages_of_angular_acc_tbl2[i] = Decode_u8(p, p_pos);
        }
    }
#endif
    p_dapm_vctm_cfg->enable_iso8855_conversion = Decode_u8(p, p_pos);
    p_dapm_vctm_cfg->steering_vel_constr_safety_factor = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mpab_cfg_S*/
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
void SERL_DecDAPM_mpab_cfg_S(struct DAPM_mpab_cfg_S* p_dapm_mpab_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_mpab_cfg->theta_pos_ok_min_u16f = Decode_u16(p, p_pos);
    p_dapm_mpab_cfg->theta_pos_ok_max_u16f = Decode_u16(p, p_pos);
    p_dapm_mpab_cfg->corner_pt_offset_min_x = Decode_si16(p, p_pos);
    p_dapm_mpab_cfg->corner_pt_offset_max_x = Decode_si16(p, p_pos);
    p_dapm_mpab_cfg->slot_length_offset_min = Decode_si16(p, p_pos);
    p_dapm_mpab_cfg->slot_length_offset_max = Decode_si16(p, p_pos);
    p_dapm_mpab_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_mpab_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->offset_goal_to_virt_curb_cm = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->par_max_step_length_align_cm = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->reserve1 = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->tolerance_y_extended_mm = Decode_u16(p, p_pos);
    p_dapm_mpab_cfg->percent_rad_mm_steps = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->percent_rad_1_step = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->enable_early_pos_ok_strategy = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->enable_4_short_moves_curb_corr = Decode_u8(p, p_pos);
    p_dapm_mpab_cfg->offset_object_start_mm = Decode_si16(p, p_pos);
    p_dapm_mpab_cfg->offset_object_end_mm = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON) */

/*KEY: DAPM_mpeb_cfg_S*/
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
void SERL_DecDAPM_mpeb_cfg_S(struct DAPM_mpeb_cfg_S* p_dapm_mpeb_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_mpeb_cfg->offset_goal_cm = Decode_si16(p, p_pos);
    p_dapm_mpeb_cfg->min_dist_cc_cm = Decode_si16(p, p_pos);
    p_dapm_mpeb_cfg->gate_dist_for_min_radius_cm = Decode_si16(p, p_pos);
    p_dapm_mpeb_cfg->max_dist_scs_cm = Decode_si16(p, p_pos);
    p_dapm_mpeb_cfg->gate_ang_for_min_radius_u16f = Decode_u16(p, p_pos);
    p_dapm_mpeb_cfg->shift_dist_mm = Decode_u16(p, p_pos);
    p_dapm_mpeb_cfg->min_dist_opp_side_mm = Decode_u16(p, p_pos);
    p_dapm_mpeb_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_mpeb_cfg->ext_dist_fwd_step_mm = Decode_u16(p, p_pos);
    p_dapm_mpeb_cfg->goal_shift_while_planning_mm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->percent_min_radius = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->slot_end_corner_safety_x_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->slot_end_corner_safety_y_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->max_dist_obj_goal_reached_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->tol_dist_obj_goal_reached_cm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->max_dive_in_dist_dm = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->enable_early_pos_ok = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->max_num_steps_std_pos_ok = Decode_u8(p, p_pos);
    p_dapm_mpeb_cfg->peb_max_dist_init_step_fwd_mm = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) */

/*KEY: DAPM_mpef_cfg_S*/
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
void SERL_DecDAPM_mpef_cfg_S(struct DAPM_mpef_cfg_S* p_dapm_mpef_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_mpef_cfg->offset_goal_cm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->min_dist_cc_cm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->gate_dist_for_min_radius_cm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->max_dist_scs_cm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->min_out_dist_to_street_mm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->max_out_dist_to_street_mm = Decode_si16(p, p_pos);
    p_dapm_mpef_cfg->gate_ang_for_min_radius_u16f = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->dist_slot_start_to_path_end_mm = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->min_delta_angle_dirigent_u16f = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->min_delta_angle_for_c_end_u16f = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->min_delta_angle_last_arc_u16f = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->min_dist_to_constraint_mm = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->safety_slot_end_big_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->safety_slot_end_small_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->percent_min_radius = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->safety_dist_lane_end_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->small_steering_reserve_percent = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->max_ds_to_ideal_path_pos_ok_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->max_step_number_for_posok = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->max_dist_obj_goal_reached_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->tol_dist_obj_goal_reached_cm = Decode_u8(p, p_pos);
    p_dapm_mpef_cfg->max_dive_in_dist_fw_mm = Decode_u16(p, p_pos);
    p_dapm_mpef_cfg->dist_hold_posok_goal_line_mm = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON) */

/*KEY: DAPM_moaf_cfg_S*/
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
void SERL_DecDAPM_moaf_cfg_S(struct DAPM_moaf_cfg_S* p_dapm_moaf_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_moaf_cfg->max_vehicle_orientation_u16f = Decode_u16(p, p_pos);
    p_dapm_moaf_cfg->tgt_wa_to_deactivate_u16f = Decode_u16(p, p_pos);
    p_dapm_moaf_cfg->off_cp_bwd_mv_fwd_hint_mm = Decode_u16(p, p_pos);
    p_dapm_moaf_cfg->safety_dist_to_finish_mm = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_dapm_moaf_cfg->fwd_move_delta_theta_tbl_u16f[i] = Decode_u16(p, p_pos);
        }
    }
    p_dapm_moaf_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_moaf_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_moaf_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_dapm_moaf_cfg->fwd_move_radius_tbl_pct[i] = Decode_u8(p, p_pos);
        }
    }
    p_dapm_moaf_cfg->min_dist_scene_cm = Decode_u8(p, p_pos);
    p_dapm_moaf_cfg->enable_steer_1st_step_back = Decode_u8(p, p_pos);
    p_dapm_moaf_cfg->assumed_dist_to_curb_cm = Decode_u8(p, p_pos);
    p_dapm_moaf_cfg->min_move_radius_pct = Decode_u8(p, p_pos);
    p_dapm_moaf_cfg->min_dist_deac_unpark_par = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) */

/*KEY: DAPM_moeb_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
void SERL_DecDAPM_moeb_cfg_S(struct DAPM_moeb_cfg_S* p_dapm_moeb_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_moeb_cfg->limit_distance_x_mm = Decode_u16(p, p_pos);
    p_dapm_moeb_cfg->limit_distance_y_mm = Decode_u16(p, p_pos);
    p_dapm_moeb_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_moeb_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_moeb_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    p_dapm_moeb_cfg->percent_min_radius = Decode_u8(p, p_pos);
    p_dapm_moeb_cfg->street_line_coll_safety_cm = Decode_u8(p, p_pos);
    p_dapm_moeb_cfg->pct_min_radius_final = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) */

/*KEY: DAPM_moef_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
void SERL_DecDAPM_moef_cfg_S(struct DAPM_moef_cfg_S* p_dapm_moef_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_moef_cfg->limit_distance_x_mm = Decode_u16(p, p_pos);
    p_dapm_moef_cfg->limit_distance_y_mm = Decode_u16(p, p_pos);
    p_dapm_moef_cfg->min_ang_deactivation = Decode_u16(p, p_pos);
    p_dapm_moef_cfg->tolerance_angle_u16f = Decode_u16(p, p_pos);
    p_dapm_moef_cfg->tolerance_x_cm = Decode_u8(p, p_pos);
    p_dapm_moef_cfg->tolerance_y_cm = Decode_u8(p, p_pos);
    p_dapm_moef_cfg->percent_min_radius = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON) */

/*KEY: DAPM_safety_dist_cfg_S*/
void SERL_DecDAPM_safety_dist_cfg_S(struct DAPM_safety_dist_cfg_S* p_dapm_safety_dist_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_dapm_safety_dist_cfg->add_length_short_slot_mm = Decode_u16(p, p_pos);
    p_dapm_safety_dist_cfg->add_width_short_slot_mm = Decode_u16(p, p_pos);
    p_dapm_safety_dist_cfg->reduce_upa_collision_area_cm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->vehicle_safety_side_cm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->vehicle_safety_rear_front_cm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->min_vehicle_safety_cm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->safety_contour_rear_mm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->safety_contour_front_mm = Decode_u8(p, p_pos);
    p_dapm_safety_dist_cfg->vehicle_safety_side_whl_par_mm = Decode_u16(p, p_pos);
    p_dapm_safety_dist_cfg->vehicle_safety_side_whl_per_mm = Decode_u16(p, p_pos);
}

/*KEY: DAPM_mopm_intern_cfg_S*/
void SERL_DecDAPM_mopm_intern_cfg_S(struct DAPM_mopm_intern_cfg_S* p_dapm_mopm_intern_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_mopm_intern_cfg->sensor_src_filter, p, p_pos);
    p_dapm_mopm_intern_cfg->per_max_delta_goal_veh_u16f = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->min_dist_opp_object_mm = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->max_steering_at_standstill = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->max_dth_park_out_mm = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->delta_target_ang_u16 = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->min_dist_to_hint_mm = Decode_si16(p, p_pos);
    p_dapm_mopm_intern_cfg->optimal_dist_to_hint_mm = Decode_si16(p, p_pos);
    p_dapm_mopm_intern_cfg->delta_target_longi_mm = Decode_si16(p, p_pos);
    p_dapm_mopm_intern_cfg->target_dist_offset_longi_mm = Decode_si16(p, p_pos);
    p_dapm_mopm_intern_cfg->delta_target_lat_mm = Decode_si16(p, p_pos);
    p_dapm_mopm_intern_cfg->offset_coll_hysteresis_mm = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->is_pmo_finish_at_standstill = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->ponr_perp_x_offset_cm = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->moaf_max_num_steps = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->moeb_max_num_steps = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->moef_max_num_steps = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->mpab_max_num_steps = Decode_u8(p, p_pos);
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
    p_dapm_mopm_intern_cfg->mpeb_max_num_steps = Decode_u8(p, p_pos);
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
    p_dapm_mopm_intern_cfg->mpef_max_num_steps = Decode_u8(p, p_pos);
#endif
    p_dapm_mopm_intern_cfg->max_vel_parking_10th_kph = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->enable_path_blocked_abort_pmi = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->enable_path_blocked_abort_pmo = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->reserve1 = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->min_unsharp_feats_conf = Decode_u8(p, p_pos);
    p_dapm_mopm_intern_cfg->dist_to_contour_near_cm = Decode_u8(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_mopm_intern_cfg->sensor_src_filter_near_range, p, p_pos);
    p_dapm_mopm_intern_cfg->stop_dist_unknown_object_mm = Decode_u16(p, p_pos);
    p_dapm_mopm_intern_cfg->max_driving_offer_speed_10thkph = Decode_u16(p, p_pos);
}

/*KEY: DAPM_mopm_cfg_S*/
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_mopm_cfg_S(struct DAPM_mopm_cfg_S* p_dapm_mopm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
    SERL_DecDAPM_mpab_cfg_S(&p_dapm_mopm_cfg->mpab_cfg, p, p_pos);
#endif
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
    SERL_DecDAPM_mpeb_cfg_S(&p_dapm_mopm_cfg->mpeb_cfg, p, p_pos);
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
    SERL_DecDAPM_mpef_cfg_S(&p_dapm_mopm_cfg->mpef_cfg, p, p_pos);
#endif
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
    SERL_DecDAPM_moaf_cfg_S(&p_dapm_mopm_cfg->moaf_cfg, p, p_pos);
#endif
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
    SERL_DecDAPM_moeb_cfg_S(&p_dapm_mopm_cfg->moeb_cfg, p, p_pos);
#endif
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
    SERL_DecDAPM_moef_cfg_S(&p_dapm_mopm_cfg->moef_cfg, p, p_pos);
#endif
    SERL_DecDAPM_safety_dist_cfg_S(&p_dapm_mopm_cfg->safety_dist_cfg, p, p_pos);
    SERL_DecDAPM_mopm_intern_cfg_S(&p_dapm_mopm_cfg->mopm_intern_cfg, p, p_pos);
}
#endif /* #if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mexp_cfg_S*/
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void SERL_DecDAPM_mexp_cfg_S(struct DAPM_mexp_cfg_S* p_dapm_mexp_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_mexp_cfg->min_dist_to_wall_fwd_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->min_dist_to_wall_bwd_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->min_wall_length_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->wall_delta_angle_neg_u16f = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->wall_delta_angle_pos_u16f = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->earliest_dist_obj_to_steer_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->driving_tube_lat_offset_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->vehicle_safety_side_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->vehicle_reduced_safety_side_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->dist_longi_to_object_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->incr_drv_dist_to_steer_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->max_wheel_angle_fwd_u16f = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->min_straight_dist_opposite_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->min_dist_to_wall_on_driver_sid = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->drv_dist_to_activate_exp_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->max_driven_dist_for_exp_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->max_speed_for_exp_10thkph = Decode_u8(p, p_pos);
    p_dapm_mexp_cfg->max_wheel_angle_bwd_u16f = Decode_u16(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_mexp_cfg->sensor_src_filter, p, p_pos);
    p_dapm_mexp_cfg->min_dist_curb_align_fwd_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->min_dist_curb_align_bwd_mm = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->curb_delta_angle_pos_u16f = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->curb_delta_angle_neg_u16f = Decode_u16(p, p_pos);
    p_dapm_mexp_cfg->veh_side_safety_dist_curb_mm = Decode_u16(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_mexp_cfg->collision_check_sensor_src_filter, p, p_pos);
    p_dapm_mexp_cfg->mirror_folding_dependency = Decode_u8(p, p_pos);
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
    p_dapm_mexp_cfg->dyn_obstacle_hysteresis_mm = Decode_u16(p, p_pos);
#endif
}
#endif /* #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

/*KEY: DAPM_thas_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void SERL_DecDAPM_thas_cfg_S(struct DAPM_thas_cfg_S* p_dapm_thas_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->safety_dist_side_addition_mm = Decode_u16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->max_min_det_dist_fw_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->max_min_det_dist_bw_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->offset_min_det_dist_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->min_max_det_dist_center_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->min_max_det_dist_intermediary_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->min_max_det_dist_outer_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->bumper_area_center_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->bumper_area_intermediary_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->min_diff_det_dist_mm = Decode_si16(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->tracking_status = Decode_u8(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_thas_cfg->sensor_src_filter_free_drv_brk_fwd, p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->obst_types_to_be_considered = Decode_u8(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->dyn_obst_types_for_prediction = Decode_u8(p, p_pos);
#endif
    p_dapm_thas_cfg->accept_cam_only_points = Decode_u8(p, p_pos);
    p_dapm_thas_cfg->max_tracked_velocity_10thkph = Decode_u16(p, p_pos);
    p_dapm_thas_cfg->pd_size_for_prediction_cm = Decode_u8(p, p_pos);
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) && (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_thas_cfg->sensor_src_filter_free_drv_dts, p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_dapm_thas_cfg->is_dtc_maintained_after_standstill = Decode_u8(p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_thas_cfg->sensor_src_filter_free_drv_brk_bwd, p, p_pos);
#endif
}
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_colm_intern_cfg_S*/
void SERL_DecDAPM_colm_intern_cfg_S(struct DAPM_colm_intern_cfg_S* p_dapm_colm_intern_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_dapm_colm_intern_cfg->safety_dist_front_rear_mm = Decode_u16(p, p_pos);
    p_dapm_colm_intern_cfg->safety_dist_side_mm = Decode_u16(p, p_pos);
    p_dapm_colm_intern_cfg->safety_distance_mirrors_mm = Decode_u16(p, p_pos);
    p_dapm_colm_intern_cfg->use_mirrors = Decode_u8(p, p_pos);
#if ((F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
    p_dapm_colm_intern_cfg->is_side_braking_enabled = Decode_u8(p, p_pos);
#endif
}

/*KEY: DAPM_pflw_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void SERL_DecDAPM_pflw_cfg_S(struct DAPM_pflw_cfg_S* p_dapm_pflw_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_pflw_cfg->max_contour_deviation_mm = Decode_u32(p, p_pos);
    p_dapm_pflw_cfg->stopping_dist_to_object_mm = Decode_si16(p, p_pos);
    p_dapm_pflw_cfg->path_blocked_time_out_ms = Decode_u32(p, p_pos);
}
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ascp_cfg_S*/
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
void SERL_DecDAPM_ascp_cfg_S(struct DAPM_ascp_cfg_S* p_dapm_ascp_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_ascp_cfg->max_speed_kmh = Decode_u8(p, p_pos);
    p_dapm_ascp_cfg->dist_lat_to_object_steer_resistance_cm = Decode_u8(p, p_pos);
    p_dapm_ascp_cfg->dist_lat_to_object_steer_recommendation_cm = Decode_u8(p, p_pos);
    p_dapm_ascp_cfg->search_area_longitudinal_dist_max_dm = Decode_u8(p, p_pos);
    p_dapm_ascp_cfg->vehicle_turning_radius_min_dm = Decode_u8(p, p_pos);
    p_dapm_ascp_cfg->search_area_interv_longitudinal_dist_max_dm = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

/*KEY: DAPM_colm_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void SERL_DecDAPM_colm_cfg_S(struct DAPM_colm_cfg_S* p_dapm_colm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    SERL_DecDAPM_mexp_cfg_S(&p_dapm_colm_cfg->mexp_cfg, p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    SERL_DecDAPM_thas_cfg_S(&p_dapm_colm_cfg->thas_cfg, p, p_pos);
#endif
    SERL_DecDAPM_colm_intern_cfg_S(&p_dapm_colm_cfg->colm_intern_cfg, p, p_pos);
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    SERL_DecDAPM_pflw_cfg_S(&p_dapm_colm_cfg->pflw_cfg, p, p_pos);
#endif
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
    SERL_DecDAPM_ascp_cfg_S(&p_dapm_colm_cfg->ascp_cfg, p, p_pos);
#endif
}
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_gmpm_cfg_S*/
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
void SERL_DecDAPM_gmpm_cfg_S(struct DAPM_gmpm_cfg_S* p_dapm_gmpm_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_gmpm_cfg->max_dist_to_path_before_replan = Decode_u32(p, p_pos);
    p_dapm_gmpm_cfg->max_ang_dev_before_replan = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->max_dist_plan_to_path_mm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->max_avoid_length_mm = Decode_u32(p, p_pos);
    p_dapm_gmpm_cfg->max_obst_avoid_cont_dev_p4uh_cm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->dist_to_strokes_end_obst_avoid = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->dist_to_obj_close_avoid_cm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->traj_max_lat_opt_curve_mm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->max_obst_avoid_cont_dev_bda_cm = Decode_u16(p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_gmpm_cfg->sensor_src_filter_bda_v2, p, p_pos);
    SERL_DecDAPM_sensor_src_filter_S(&p_dapm_gmpm_cfg->sensor_src_filter_p4uh, p, p_pos);
    p_dapm_gmpm_cfg->max_dir_change_ext_dist_mm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->max_cont_dev_p2p_mm = Decode_u16(p, p_pos);
    p_dapm_gmpm_cfg->enable_optimization_on_target_path = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_dapm_gmpm_cfg->side_safety_offset_p4uh_cm[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_dapm_gmpm_cfg->side_safety_offset_bda_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_dapm_gmpm_cfg->max_proportional_front_angle_u16f = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

/*KEY: DAPM_iebm_cfg_S*/
void SERL_DecDAPM_iebm_cfg_S(struct DAPM_iebm_cfg_S* p_dapm_iebm_cfg,
                             const u8* p,
                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->braking_table_dist_fwd_mm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->braking_table_dist_bwd_mm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->brake_table_speed_fwd_100thkmh[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->brake_table_speed_bwd_100thkmh[i] = Decode_si16(p, p_pos);
        }
    }
    p_dapm_iebm_cfg->max_speed_100thkmh = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->max_acc_for_pred_brak_mms2 = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->time_for_pred_brake_ms = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->time_for_prefill_ms = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->time_to_warnbrake_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->freedrive_braking_table_dist_fwd_mm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->freedrive_braking_table_dist_bwd_mm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->freedrive_brake_table_speed_fwd_100thkmh[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_dapm_iebm_cfg->freedrive_brake_table_speed_bwd_100thkmh[i] = Decode_si16(p, p_pos);
        }
    }
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
    p_dapm_iebm_cfg->min_acc_pedal_ratio_perc = Decode_u8(p, p_pos);
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
    p_dapm_iebm_cfg->min_acc_pedal_vel_ratio_perc_s = Decode_si16(p, p_pos);
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
    p_dapm_iebm_cfg->max_dtc_gas_pedal_inhibition = Decode_si16(p, p_pos);
#endif
    p_dapm_iebm_cfg->system_latency_ms = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->target_offset_mm = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->target_veh_deceleration_mm_s2 = Decode_u16(p, p_pos);
    p_dapm_iebm_cfg->ignore_late_braking = Decode_u8(p, p_pos);
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    p_dapm_iebm_cfg->braking_comfort_abs_j_max_mm_s3 = Decode_u16(p, p_pos);
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    p_dapm_iebm_cfg->braking_comfort_abs_a_max_mm_s2 = Decode_u16(p, p_pos);
#endif
}

/*KEY: DAPM_tanm_master_cfg_S*/
void SERL_DecDAPM_tanm_master_cfg_S(struct DAPM_tanm_master_cfg_S* p_dapm_tanm_master_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_dapm_tanm_master_cfg->v_lim_trailer_assist_10th_kph = Decode_u16(p, p_pos);
    p_dapm_tanm_master_cfg->v_max_trailer_cal_10th_kph = Decode_u16(p, p_pos);
    p_dapm_tanm_master_cfg->hitch_angle_safety_factor = Decode_u8(p, p_pos);
    p_dapm_tanm_master_cfg->suspend_est_abs_fwa_rate_degrees_s = Decode_u8(p, p_pos);
    p_dapm_tanm_master_cfg->hitch_angle_max_hmi = Decode_u8(p, p_pos);
    p_dapm_tanm_master_cfg->hitch_angle_abort_factor = Decode_u8(p, p_pos);
    p_dapm_tanm_master_cfg->target_ang_margin_to_rev_ang_u16f = Decode_u16(p, p_pos);
    p_dapm_tanm_master_cfg->hitch_angle_direct_act_max_deg = Decode_u8(p, p_pos);
}

/*KEY: DAPM_hest_cfg_S*/
void SERL_DecDAPM_hest_cfg_S(struct DAPM_hest_cfg_S* p_dapm_hest_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_hest_cfg->init_trailer_eff_wheelbase_mm = Decode_u16(p, p_pos);
}

/*KEY: DAPM_TANM_cfg_S*/
void SERL_DecDAPM_TANM_cfg_S(struct DAPM_TANM_cfg_S* p_dapm_tanm_cfg,
                             const u8* p,
                             u32* p_pos)
{

    SERL_DecDAPM_tanm_master_cfg_S(&p_dapm_tanm_cfg->tanm_master_cfg, p, p_pos);
    SERL_DecDAPM_hest_cfg_S(&p_dapm_tanm_cfg->hest_cfg, p, p_pos);
}

/*KEY: DAPM_bsde_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void SERL_DecDAPM_bsde_cfg_S(struct DAPM_bsde_cfg_S* p_dapm_bsde_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_bsde_cfg->dsfe_tmpl_reserved = Decode_u8(p, p_pos);
#if (F_DAS_BLIND_SPOT_DET_1 == F_DAS_ON)
    p_dapm_bsde_cfg->stagnation_delay_ms = Decode_u16(p, p_pos);
#endif
}
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_dsfm_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void SERL_DecDAPM_dsfm_cfg_S(struct DAPM_dsfm_cfg_S* p_dapm_dsfm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (F_DAS_BSD_1 == F_DAS_ON)
    SERL_DecDAPM_bsde_cfg_S(&p_dapm_dsfm_cfg->bsde_cfg, p, p_pos);
#endif
}
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_colt_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void SERL_DecDAPM_colt_cfg_S(struct DAPM_colt_cfg_S* p_dapm_colt_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_colt_cfg->max_decel_full_brake_fwd_cmps2 = Decode_u16(p, p_pos);
    p_dapm_colt_cfg->max_decel_full_brake_bwd_cmps2 = Decode_u16(p, p_pos);
    p_dapm_colt_cfg->vaeb_enabled = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_ebpl_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void SERL_DecDAPM_ebpl_cfg_S(struct DAPM_ebpl_cfg_S* p_dapm_ebpl_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_ebpl_cfg->ttc_incr_processing_delay_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw1_late_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw1_std_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw1_early_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw2_late_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw2_std_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_fcw2_early_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->lin_safety_margin_host_speed_start_cmps = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->lin_safety_margin_host_speed_end_cmps = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->ttc_incr_proc_delay_bwd_ms = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->partial_brake_decel_cmps2 = Decode_u16(p, p_pos);
    p_dapm_ebpl_cfg->safety_margin_hs_cm = Decode_u8(p, p_pos);
    p_dapm_ebpl_cfg->safety_margin_ls_cm = Decode_u8(p, p_pos);
    p_dapm_ebpl_cfg->safety_margin_backward_cm = Decode_u8(p, p_pos);
    p_dapm_ebpl_cfg->brake_decel_jerk_dmps3 = Decode_u8(p, p_pos);
    p_dapm_ebpl_cfg->max_braking_for_radar_only_target = Decode_u8(p, p_pos);
}
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_rcwm_cfg_S*/
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
void SERL_DecDAPM_rcwm_cfg_S(struct DAPM_rcwm_cfg_S* p_dapm_rcwm_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_rcwm_cfg->ttc_lvl1_thrs_ms = Decode_u16(p, p_pos);
    p_dapm_rcwm_cfg->ttc_lvl2_thrs_ms = Decode_u16(p, p_pos);
    p_dapm_rcwm_cfg->rel_vel_max_lvl1_thrs_ttc_trans_cmps = Decode_u16(p, p_pos);
    p_dapm_rcwm_cfg->rel_vel_min_lvl1_thrs_ttc_trans_cmps = Decode_u16(p, p_pos);
    p_dapm_rcwm_cfg->rel_vel_cutoff_lvl2_thrs_ttc_trans_cmps = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_CAFS_RCWA_1 == F_DAS_ON) */

/*KEY: DAPM_fcta_cfg_S*/
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
void SERL_DecDAPM_fcta_cfg_S(struct DAPM_fcta_cfg_S* p_dapm_fcta_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_fcta_cfg->ttc_info_alert_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->ttc_warn_alert_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->target_delta_orient_valid_u16f = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->info_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->info_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->info_zone_tte_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->info_zone_tte_mid_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->info_zone_tte_high_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn_zone_tte_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn_zone_tte_mid_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn_zone_tte_high_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn2_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn2_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_low_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_mid_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_high_ms = Decode_u16(p, p_pos);
    p_dapm_fcta_cfg->activation_speed_min_kph = Decode_u8(p, p_pos);
    p_dapm_fcta_cfg->activation_speed_max_kph = Decode_u8(p, p_pos);
    p_dapm_fcta_cfg->distance_behind_bumper_cm = Decode_u8(p, p_pos);
    p_dapm_fcta_cfg->target_speed_max_kph = Decode_u8(p, p_pos);
    p_dapm_fcta_cfg->pd_speed_min_kph = Decode_u8(p, p_pos);
    p_dapm_fcta_cfg->cta_tolerance_angle_deg = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

/*KEY: DAPM_rcta_cfg_S*/
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
void SERL_DecDAPM_rcta_cfg_S(struct DAPM_rcta_cfg_S* p_dapm_rcta_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_rcta_cfg->ttc_info_alert_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->ttc_warn_alert_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->target_delta_orient_valid_u16f = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->ttc_action_alert_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->info_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->info_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->info_zone_tte_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn_zone_tte_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn2_zone_start_dist_cm = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn2_zone_size_time_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->warn2_zone_tte_ms = Decode_u16(p, p_pos);
    p_dapm_rcta_cfg->activation_speed_kph = Decode_u8(p, p_pos);
    p_dapm_rcta_cfg->target_speed_max_kph = Decode_u8(p, p_pos);
    p_dapm_rcta_cfg->distance_behind_bumper_cm = Decode_u8(p, p_pos);
    p_dapm_rcta_cfg->pd_speed_min_kph = Decode_u8(p, p_pos);
    p_dapm_rcta_cfg->cta_tolerance_angle_deg = Decode_u8(p, p_pos);
}
#endif /* #if (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

/*KEY: DAPM_cvw_cfg_S*/
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
void SERL_DecDAPM_cvw_cfg_S(struct DAPM_cvw_cfg_S* p_dapm_cvw_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_dapm_cvw_cfg->ttc_warn_alert_ms = Decode_u16(p, p_pos);
    p_dapm_cvw_cfg->ttc_city_warn_alert_ms = Decode_u16(p, p_pos);
    p_dapm_cvw_cfg->cvw_min_curve_radius_cm = Decode_u16(p, p_pos);
}
#endif /* #if (F_DAS_CAFS_LCAS_1 == F_DAS_ON) */

/*KEY: DAPM_dows_cfg_S*/
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
void SERL_DecDAPM_dows_cfg_S(struct DAPM_dows_cfg_S* p_dapm_dows_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_dows_cfg->ttc_warn_alert_ms = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->target_delta_orient_valid_u16f = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->min_pd_speed_act_cmps = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->target_max_valid_speed_cmps = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->warnzone_max_lat_range_cm = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->warnzone_max_rear_range_cm = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->collisionzone_front_limit_cm = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->max_hyst_lat_range_cm = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->ttc_lvl2_alert_ms = Decode_u16(p, p_pos);
    p_dapm_dows_cfg->min_speed_act_cmps = Decode_si16(p, p_pos);
}
#endif /* #if (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

/*KEY: DAPM_bsd_cfg_S*/
void SERL_DecDAPM_bsd_cfg_S(struct DAPM_bsd_cfg_S* p_dapm_bsd_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_dapm_bsd_cfg->dist_eyellipse_to_rear_axle_cm = Decode_u16(p, p_pos);
    p_dapm_bsd_cfg->warn_zone_lat_max_range_cm = Decode_u16(p, p_pos);
    p_dapm_bsd_cfg->warn_zone_lat_max_hyst_range_cm = Decode_u16(p, p_pos);
    p_dapm_bsd_cfg->min_target_speed_cmps = Decode_u16(p, p_pos);
    p_dapm_bsd_cfg->bsd_min_curve_radius_cm = Decode_u16(p, p_pos);
    p_dapm_bsd_cfg->warn_zone_long_min_hyst_range_cm = Decode_u8(p, p_pos);
    p_dapm_bsd_cfg->warn_zone_lat_min_hyst_range_cm = Decode_u8(p, p_pos);
    p_dapm_bsd_cfg->warn_zone_long_max_hyst_range_cm = Decode_u8(p, p_pos);
    p_dapm_bsd_cfg->rel_vel_threshold_sys_overtake_cmps = Decode_u16(p, p_pos);
}

/*KEY: DAPM_mois_cfg_S*/
void SERL_DecDAPM_mois_cfg_S(struct DAPM_mois_cfg_S* p_dapm_mois_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_mois_cfg->ttc_warning_2_ms = Decode_u16(p, p_pos);
    p_dapm_mois_cfg->ttc_warning_1_ms = Decode_u16(p, p_pos);
    p_dapm_mois_cfg->moving_off_zone_x_max_cm = Decode_u16(p, p_pos);
    p_dapm_mois_cfg->mois_zone_lowspeed_length_cm = Decode_u16(p, p_pos);
    p_dapm_mois_cfg->moving_off_zone_dl_cm = Decode_u8(p, p_pos);
}

/*KEY: DAPM_bsis_cfg_S*/
void SERL_DecDAPM_bsis_cfg_S(struct DAPM_bsis_cfg_S* p_dapm_bsis_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_dapm_bsis_cfg->ttc_cross_3_ms = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->ttc_cross_4_ms = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->ttc_warning_1_ms = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->ttc_warning_2_ms = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone_1_start_delta_dist_cm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone_1_end_delta_dist_cm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone_2_x_min_cm = Decode_u8(p, p_pos);
    p_dapm_bsis_cfg->zone_2_x_max_cm = Decode_u8(p, p_pos);
    p_dapm_bsis_cfg->zone1_width_mm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone3_width_mm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone1_dl_mm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone3_dl_mm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->v_ego_min_kmh = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->v_ego_max_kmh = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->v_target_min_kmh = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->v_target_max_kmh = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->vehicle_category = Decode_u8(p, p_pos);
    p_dapm_bsis_cfg->zone1_x_min_cm = Decode_u16(p, p_pos);
    p_dapm_bsis_cfg->zone1_x_max_cm = Decode_u16(p, p_pos);
}

/*KEY: DAPM_cafm_cfg_S*/
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
void SERL_DecDAPM_cafm_cfg_S(struct DAPM_cafm_cfg_S* p_dapm_cafm_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    SERL_DecDAPM_colt_cfg_S(&p_dapm_cafm_cfg->colt_cfg, p, p_pos);
#endif
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    SERL_DecDAPM_ebpl_cfg_S(&p_dapm_cafm_cfg->ebpl_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    SERL_DecDAPM_rcwm_cfg_S(&p_dapm_cafm_cfg->rcwm_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
    SERL_DecDAPM_fcta_cfg_S(&p_dapm_cafm_cfg->fcta_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
    SERL_DecDAPM_rcta_cfg_S(&p_dapm_cafm_cfg->rcta_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    SERL_DecDAPM_cvw_cfg_S(&p_dapm_cafm_cfg->cvw_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    SERL_DecDAPM_dows_cfg_S(&p_dapm_cafm_cfg->dows_cfg, p, p_pos);
#endif
    SERL_DecDAPM_bsd_cfg_S(&p_dapm_cafm_cfg->bsd_cfg, p, p_pos);
    SERL_DecDAPM_mois_cfg_S(&p_dapm_cafm_cfg->mois_cfg, p, p_pos);
    SERL_DecDAPM_bsis_cfg_S(&p_dapm_cafm_cfg->bsis_cfg, p, p_pos);
}
#endif /* #if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_config_S*/
void SERL_DecDAPM_config_S(struct DAPM_config_S* p_dapm_config,
                           const u8* p,
                           u32* p_pos)
{

    SERL_DecDAPM_dapm_cfg_S(&p_dapm_config->dapm_cfg, p, p_pos);
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    SERL_DecDAPM_vdim_cfg_S(&p_dapm_config->vdim_cfg, p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
    SERL_DecDAPM_ulfm_cfg_S(&p_dapm_config->ulfm_cfg, p, p_pos);
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
    SERL_DecDAPM_ulsm_cfg_S(&p_dapm_config->ulsm_cfg, p, p_pos);
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    SERL_DecDAPM_objm_cfg_S(&p_dapm_config->objm_cfg, p, p_pos);
#endif
    SERL_DecDAPM_odom_cfg_S(&p_dapm_config->odom_cfg, p, p_pos);
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    SERL_DecDAPM_film_cfg_S(&p_dapm_config->film_cfg, p, p_pos);
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    SERL_DecDAPM_vctm_cfg_S(&p_dapm_config->vctm_cfg, p, p_pos);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    SERL_DecDAPM_mopm_cfg_S(&p_dapm_config->mopm_cfg, p, p_pos);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    SERL_DecDAPM_colm_cfg_S(&p_dapm_config->colm_cfg, p, p_pos);
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    SERL_DecDAPM_gmpm_cfg_S(&p_dapm_config->gmpm_cfg, p, p_pos);
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    SERL_DecDAPM_iebm_cfg_S(&p_dapm_config->iebm_cfg, p, p_pos);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    SERL_DecDAPM_TANM_cfg_S(&p_dapm_config->tanm_cfg, p, p_pos);
#endif
#if (F_DAS_BSD_1 == F_DAS_ON)
    SERL_DecDAPM_dsfm_cfg_S(&p_dapm_config->dsfm_cfg, p, p_pos);
#endif
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    SERL_DecDAPM_cafm_cfg_S(&p_dapm_config->cafm_cfg, p, p_pos);
#endif
}
