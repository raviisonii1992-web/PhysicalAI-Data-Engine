/*----------------------------------------------------------
* Do not change it the file is automatically Generated !!!
*----------------------------------------------------------*/
#ifndef _DAPM_CFG_GEN_H
#define _DAPM_CFG_GEN_H
		  struct DAPM_vehicle_cfg_S {
			 si16 fw_ang_velocity_standstill ;/* minValue=1820 maxValue=10920*/  
			 si16 fw_ang_velocity_driving ;/* minValue=3640 maxValue=10920*/  
			 si16 fw_ang_acceleration_standstill ;/* minValue=11375 maxValue=32767*/  
			 si16 fw_ang_acceleration_driving ;/* minValue=11375 maxValue=32767*/  
			 si16 bw_ang_velocity ;/* minValue=0 maxValue=32767*/  
			 si16 bw_ang_acceleration ;/* minValue=0 maxValue=32767*/  
			 u16 length_mm ;/* minValue=0 maxValue=65535*/  
			 u16 width_mm ;/* minValue=0 maxValue=65535*/  
			 u16 wheel_base_mm ;/* minValue=0 maxValue=65535*/  
			 u16 track_width_rear_mm ;/* minValue=0 maxValue=65535*/  
			 u16 front_axle_to_front_mm ;/* minValue=0 maxValue=65535*/  
			 u16 outline_dist_front_x_mm ;/* minValue=0 maxValue=65535*/  
			 u16 outline_dist_front_y_mm ;/* minValue=0 maxValue=65535*/  
			 u16 outline_dist_rear_x_mm ;/* minValue=0 maxValue=65535*/  
			 u16 outline_dist_rear_y_mm ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_angle_front_u16f ;/* minValue=4550 maxValue=8190*/  
			 u16 max_wheel_angle_rear_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 default_wheel_circ_front_mm ;/* minValue=0 maxValue=65535*/  
			 u16 default_wheel_circ_rear_mm ;/* minValue=0 maxValue=65535*/  
			 u16 mirror_base_pt_x_mm ;/* minValue=0 maxValue=32767*/  
			 u16 mirror_size_x_mm ;/* minValue=0 maxValue=65535*/  
			 u16 mirror_size_y_mm ;/* minValue=0 maxValue=65535*/  
			 u16 vehicle_contour_angle_rear_u16f ;/* minValue=0 maxValue=65536*/  
			 u8 driver_side ;/* minValue=1 maxValue=2*/  
			 u16 front_side_corner_dist_x_mm ;/* minValue=0 maxValue=2000*/  
			 u16 front_bumper_corner_dist_y_mm ;/* minValue=0 maxValue=2000*/  
			 u16 rear_side_corner_dist_x_mm ;/* minValue=0 maxValue=2000*/  
			 u16 rear_bumper_corner_dist_y_mm ;/* minValue=0 maxValue=2000*/  
			 u16 rear_out_part_mid_point_y_mm ;/* minValue=0 maxValue=2000*/  
			 u16 rear_out_part_size_y_mm ;/* minValue=0 maxValue=2000*/  
			 u16 rear_out_part_size_x_mm ;/* minValue=0 maxValue=1000*/  
			 u16 tire_width_mm ;/* minValue=0 maxValue=65535*/  
			 u16 dist_pillar_b_to_rear_axle_cm ;/* minValue=0 maxValue=500*/  
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 u16 height_cabin_mm ;/* minValue=0 maxValue=1800*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 u16 height_trunk_mm ;/* minValue=0 maxValue=1800*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 si16 rear_axle_to_bonnet_mm ;/* minValue=0 maxValue=3500*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 si16 rear_axle_to_trunk_mm ;/* minValue=-2000 maxValue=1000*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 u16 height_bonnet_mm ;/* minValue=0 maxValue=1800*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 si16 rear_axle_to_cabin_front_mm ;/* minValue=-32768 maxValue=32767*/ 
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))
			 si16 rear_axle_to_cabin_rear_mm ;/* minValue=-2000 maxValue=1000*/ 
#endif
		 };  
		  struct DAPM_num_sectors_S {
			 u8 num_sectors_front ;/* minValue=0 maxValue=255*/  
			 u8 num_sectors_rear ;/* minValue=0 maxValue=255*/  
			 u8 num_sectors_side ;/* minValue=0 maxValue=255*/  
			 u8 reserved ;/* minValue=0 maxValue=255*/  
		 };  
#if (F_DAS_ULS_1 == F_DAS_ON)
		 struct DAPM_us_num_sensors_S {
			 u8 num_sensors_front ;/* minValue=0 maxValue=255*/  
			 u8 num_sensors_rear ;/* minValue=0 maxValue=255*/  
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
			 u8 num_sensors_door ;/* minValue=0 maxValue=255*/ 
#endif
		 }; 
#endif
		  struct DAPM_us_sensor_S {
			 si16 pose_p_x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 pose_p_y_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 ang_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 height_cm ;/* minValue=0 maxValue=255*/  
			 u8 type ;/* minValue=0 maxValue=255*/  
			 u16 ang_gamma_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 ang_beta_u16f ;/* minValue=0 maxValue=65535*/  
		 };  
#if (F_DAS_ULS_1 == F_DAS_ON)
		 struct DAPM_us_sensor_cfg_S {
			 struct DAPM_us_sensor_S sensor_cfg[4]; /* array */ 
		 }; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
		 struct DAPM_distances_cfg_S {
			 u8 dist_rss ;/* minValue=0 maxValue=255*/  
			 u8 dist_rso ;/* minValue=0 maxValue=255*/  
			 u8 dist_rio ;/* minValue=0 maxValue=255*/  
			 u8 dist_rii ;/* minValue=0 maxValue=255*/  
			 u8 dist_fss ;/* minValue=0 maxValue=255*/  
			 u8 dist_fso ;/* minValue=0 maxValue=255*/  
			 u8 dist_fio ;/* minValue=0 maxValue=255*/  
			 u8 dist_fii ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
		  struct DAPM_sensor_src_filter_S {
			 u8 min_sources ;/* minValue=0 maxValue=3*/  
#if (F_DAS_MAP_STA_ULS_1 == F_DAS_ON)
			 u8 is_uls_relevant ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)
			 u8 is_cam_3dod_relevant ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
			 u8 is_cam_pd_relevant ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)
			 u8 is_radar_relevant ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_STA_LIDAR_FEAT_1 == F_DAS_ON)
			 u8 is_scala_relevant ;/* minValue=0 maxValue=1*/ 
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
			 u8 is_cam_cnn_curb_relevant ;/* minValue=0 maxValue=1*/ 
#endif
			 u8 min_conf_uls_fusion ;/* minValue=0 maxValue=100*/  
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)
			 u8 min_conf_cam_static ;/* minValue=0 maxValue=100*/ 
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
			 u8 min_conf_cam_dyn ;/* minValue=0 maxValue=100*/ 
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
			 u8 min_conf_cam_pd ;/* minValue=0 maxValue=100*/ 
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
			 u8 min_confidence_cam_cnn_curbs ;/* minValue=0 maxValue=100*/ 
#endif
		 };  
		  struct DAPM_reserved_S {
			 si16 si16_1 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_2 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_3 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_4 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_5 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_6 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_7 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_8 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_9 ;/* minValue=-32768 maxValue=32767*/  
			 si16 si16_10 ;/* minValue=-32768 maxValue=32767*/  
			 u16 u16_1 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_2 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_3 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_4 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_5 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_6 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_7 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_8 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_9 ;/* minValue=0 maxValue=65535*/  
			 u16 u16_10 ;/* minValue=0 maxValue=65535*/  
			 u8 u8_1 ;/* minValue=0 maxValue=255*/  
			 u8 u8_2 ;/* minValue=0 maxValue=255*/  
			 u8 u8_3 ;/* minValue=0 maxValue=255*/  
			 u8 u8_4 ;/* minValue=0 maxValue=255*/  
			 struct DAPM_sensor_src_filter_S sensor_src_filter_1; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter_2; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter_3; 
			 u8 temp_buffer[30]; /* array */ 
		 };  
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
		 struct DAPM_path_follow_cfg_S {
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 max_rec_speed_p4uhome_kph ;/* minValue=0 maxValue=255*/ 
#endif
			 u8 bda_max_rec_speed_kph ;/* minValue=0 maxValue=255*/  
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 si8 p4u_home_rec_direction ;/* minValue=-1 maxValue=1*/ 
#endif
			 si8 bda_rec_direction ;/* minValue=-1 maxValue=1*/  
			 u16 bda_deletion_max_ang_dev_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 bda_deletion_max_lat_dev_mm ;/* minValue=0 maxValue=65535*/  
			 struct DAPM_sensor_src_filter_S sensor_src_filter_bda_v1; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter_bda_v2; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter_p4uh; 
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u16 p4uh_dist_to_target_Trigger_regular_finish_cm ;/* minValue=0 maxValue=300*/ 
#endif
			 u16 bda_dist_to_target_Trigger_regular_finish_cm ;/* minValue=0 maxValue=300*/  
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 p4uh_angle_to_target_Trigger_regular_finish ;/* minValue=0 maxValue=20*/ 
#endif
			 u8 bda_angle_to_target_Trigger_regular_finish ;/* minValue=0 maxValue=20*/  
			 u16 bda_deletion_extd_max_lat_dev_mm ;/* minValue=0 maxValue=1000*/  
			 u16 bda_deletion_extd_max_ang_dev_u16f ;/* minValue=0 maxValue=5460*/  
			 u8 max_driving_offer_speed_tp4u_10thkph ;/* minValue=0 maxValue=100*/  
			 u8 enable_path_offer_mode_tp4u ;/* minValue=0 maxValue=2*/  
		 }; 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
		 struct DAPM_ddp_sensor_S {
			 si16 pose_p_x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 pose_p_y_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 ang_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 height_cm ;/* minValue=0 maxValue=255*/  
			 u8 type ;/* minValue=0 maxValue=255*/  
			 u8 mount_type ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
		 struct DAPM_ddp_door_hinge_S {
			 si16 door_hinge_p_x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_hinge_p_y_mm ;/* minValue=-32768 maxValue=32767*/  
		 }; 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
		 struct DAPM_ddp_distances_cfg_S {
			 u8 dist_rdsm ;/* minValue=0 maxValue=255*/  
			 u8 dist_rdmi ;/* minValue=0 maxValue=255*/  
			 u8 dist_rdif ;/* minValue=0 maxValue=255*/  
			 u8 dist_fdsm ;/* minValue=0 maxValue=255*/  
			 u8 dist_fdmi ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
		 struct USV_Config_S {
			 u8 usv_gnd_cfg_bytearray[1500]; /* array */ 
		 }; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
		 struct DAPM_door_sensor_S {
			 si16 pose_p_x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 pose_p_y_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 ang_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 height_cm ;/* minValue=0 maxValue=255*/  
			 u8 type ;/* minValue=0 maxValue=255*/  
			 u8 mount_type ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
		 struct DAPM_us_sensor_door_cfg_S {
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
			 struct DAPM_door_sensor_S sensor_left_cfg[6]; /* array */ 
#endif
		 }; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
		 struct USV_door_Config_S {
			 u8 usv_door_gnd_cfg_bytearray[1500]; /* array */ 
		 }; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
		 struct DAPM_door_distances_cfg_S {
			 u8 dist_Rrear ;/* minValue=0 maxValue=255*/  
			 u8 dist_rerm ;/* minValue=0 maxValue=255*/  
			 u8 dist_rmrc ;/* minValue=0 maxValue=255*/  
			 u8 dist_rcfc ;/* minValue=0 maxValue=255*/  
			 u8 dist_fcfm ;/* minValue=0 maxValue=255*/  
			 u8 dist_fmfe ;/* minValue=0 maxValue=255*/  
			 u8 dist_Ffront ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
		 struct DAPM_sens_mapping_S {
			 u8 front_sens_map[6]; /* array */ 
			 u8 rear_sens_map[6]; /* array */ 
		 }; 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
		 struct DAPM_door_cfg_S {
			 si16 door_fr_lft_R_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_fr_lft_R_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_fr_lft_C_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_fr_lft_C_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_fr_lft_RO_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_fr_lft_RO_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_R_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_R_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_C_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_C_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_RO_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 door_re_lft_RO_y ;/* minValue=-32768 maxValue=32767*/  
			 si16 search_box_tolerance_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 obstacle_door_safe_mm ;/* minValue=0 maxValue=65535*/  
			 u16 door_length_safe_mm ;/* minValue=0 maxValue=65535*/  
			 u16 max_door_opening_ang_degrees ;/* minValue=0 maxValue=65535*/  
			 u8 num_doors ;/* minValue=0 maxValue=255*/  
			 u16 obstacle_time_hysteresis_ms ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
		  struct USV_Bsd_Config_S {
			 u8 usv_bsd_gnd_cfg_bytearray[400]; /* array */ 
		 };  
		  struct DAPM_dapm_cfg_S {
			 struct DAPM_vehicle_cfg_S vehicle_cfg; 
			 struct DAPM_num_sectors_S num_sectors; 
#if (F_DAS_ULS_1 == F_DAS_ON)
			 struct DAPM_us_num_sensors_S us_num_sensors; 
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
			 struct DAPM_us_sensor_cfg_S sensor_group_cfg[2]; /* array */ 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
			 struct DAPM_distances_cfg_S distances_cfg; 
#endif
			 struct DAPM_reserved_S reserved; 
			 u16 wheel_ang_front_fw_tbl_u16f[16]; /* array */ 
			 u16 wheel_ang_front_bw_tbl_u16f[16]; /* array */ 
			 si16 steer_in_out_front_tbl[16]; /* array */ 
			 u16 clear_dist_mm ;/* minValue=0 maxValue=65535*/  
			 u8 errt_error_level_thresh ;/* minValue=0 maxValue=255*/  
			 u8 max_dist_against_gear_cm ;/* minValue=0 maxValue=255*/  
			 u8 max_dr_dist_at_act_cm ;/* minValue=0 maxValue=255*/  
			 u8 bumper_hitch_distance_cm ;/* minValue=0 maxValue=255*/  
			 u8 trailer_dis_rear_side_sensors ;/* minValue=0 maxValue=255*/  
			 u8 global_timer_offset_start_ms ;/* minValue=0 maxValue=255*/  
			 u8 max_v_front_slot_valid_10thkmh ;/* minValue=0 maxValue=100*/  
			 u8 max_way_behind_hint_dm ;/* minValue=1 maxValue=70*/  
			 u8 standstill_reset_time_1s ;/* minValue=0 maxValue=255*/  
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
			 u8 lot_ctrl_mode_freedrive ;/* minValue=0 maxValue=1*/ 
#endif
			 u8 vct_cycle_time ;/* minValue=10 maxValue=40*/  
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
			 u8 odom_mode ;/* minValue=0 maxValue=255*/ 
#endif
			 u16 perp_min_dist_curb_frnt_rear_mm ;/* minValue=0 maxValue=65535*/  
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 struct DAPM_path_follow_cfg_S path_follow_cfg; 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
			 struct DAPM_ddp_sensor_S sensor_ddp_cfg[8]; /* array */ 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
			 struct DAPM_ddp_door_hinge_S door_ddp_cfg[4]; /* array */ 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
			 struct DAPM_ddp_distances_cfg_S distances_ddp_cfg; 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 lot_ctrl_mode_parking ;/* minValue=0 maxValue=3*/ 
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 u8 lot_ctrl_mode_path_follow ;/* minValue=0 maxValue=3*/ 
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
			 u8 lot_ctrl_mode_exploration ;/* minValue=0 maxValue=3*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 u8 lot_ctrl_mode_trailer_assist ;/* minValue=0 maxValue=3*/ 
#endif
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
			 u8 slam_source ;/* minValue=0 maxValue=255*/ 
#endif
			 u16 mpef_max_dist_to_opp_side_mm ;/* minValue=3000 maxValue=15000*/  
			 u16 mpeb_max_dist_to_opp_side_mm ;/* minValue=3000 maxValue=10000*/  
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
			 struct USV_Config_S sgf_gnd_param; 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u32 max_dist_no_loc_p4uh_rec_mm ;/* minValue=0 maxValue=4294967295*/ 
#endif
#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
			 u8 replay_dist_without_loc_m ;/* minValue=0 maxValue=100*/ 
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 u8 max_dist_bda_odom_m ;/* minValue=0 maxValue=200*/ 
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))
			 u16 obj_vel_constr_dist_cm ;/* minValue=20 maxValue=200*/ 
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))
			 u16 obj_vel_constr_speed_10thkph ;/* minValue=1 maxValue=100*/ 
#endif
			 u16 front_angle_forecast_ms ;/* minValue=0 maxValue=500*/  
			 u16 rear_angle_forecast_ms ;/* minValue=0 maxValue=1000*/  
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 si16 perp_min_slot_length_big_slot_mm ;/* minValue=0 maxValue=6000*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 auto_gear_change_bef_PONR_abort ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
			 si16 lot_ctrl_forecast_time_ms ;/* minValue=0 maxValue=1000*/ 
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
			 si16 v_max_dv_ds_100th ;/* minValue=1 maxValue=10000*/ 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 u16 max_wheel_ang_ctrl_lag_u16f ;/* minValue=910 maxValue=16383*/ 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 si16 para_max_line_mark_length_mm ;/* minValue=1000 maxValue=4000*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 enable_rear_axis_steering_park ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 u8 enable_rear_axis_steering_tang ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u16 max_dist_p4uh_rec_m ;/* minValue=20 maxValue=2000*/ 
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
			 u8 v_target_tol_perc ;/* minValue=0 maxValue=50*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 lot_ctrl_mode_p4uh ;/* minValue=0 maxValue=3*/ 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 si16 offset_slot_pillar_uls_mm ;/* minValue=-100 maxValue=300*/ 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 u8 is_offset_slot_pillar_active ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 parallel_prefer_park_off_curb ;/* minValue=0 maxValue=1*/ 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 u16 offset_front_rear_slot_mm ;/* minValue=0 maxValue=300*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 perp_prefer_align_large_slot ;/* minValue=0 maxValue=2*/ 
#endif
			 u8 enable_kool ;/* minValue=0 maxValue=7*/  
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)))
			 u16 max_dist_bda_slam_m ;/* minValue=20 maxValue=2000*/ 
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 u16 safety_distance_p4uh_mm ;/* minValue=0 maxValue=1000*/ 
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 u16 safety_distance_bda_mm ;/* minValue=0 maxValue=1000*/ 
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
			 u8 prohibit_opp_plan_to_path ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 allow_slot_obj_short_sml_depth ;/* minValue=0 maxValue=1*/ 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
			 u8 ambient_air_temp_negative_error ;/* minValue=0 maxValue=15*/ 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
			 u8 ambient_air_temp_positive_error ;/* minValue=0 maxValue=15*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 pin_path_blckd_timeout_s ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 pin_ponr_path_blckd_timeout_s ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 pout_path_blckd_timeout_s ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 allow_front_over_curb ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 allow_rear_over_curb ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u8 allow_wheel_on_curb ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
			 u16 reachable_hitch_angle_abort_distance_mm ;/* minValue=500 maxValue=20000*/ 
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
			 u16 reachable_hitch_angle_abort_threshold_u16f ;/* minValue=182 maxValue=16380*/ 
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
			 u16 rws_bp_ha_u16f[4]; /* array */ 
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
			 u16 rws_error_thresh_u16f ;/* minValue=0 maxValue=3640*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 init_cov_hitch_angle ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 init_cov_effwb ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 init_cov_offset ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 process_cov_hitch_angle ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 process_cov_effwb ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 process_cov_offset ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 cov_threshold_effwb ;/* minValue=-1000 maxValue=1000*/ 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 si16 cov_threshold_offset ;/* minValue=-1000 maxValue=1000*/ 
#endif
			 u8 del_submrg_pnts_stndstl ;/* minValue=0 maxValue=1*/  
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
			 u8 Hum_max_ope ;/* minValue=0 maxValue=100*/ 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))
			 u8 Hum_min_ope ;/* minValue=0 maxValue=100*/ 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
			 struct DAPM_us_sensor_door_cfg_S sensor_door_cfg; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
			 struct USV_door_Config_S sgf_door_gnd_param; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
			 struct DAPM_door_distances_cfg_S distances_door_cfg; 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u8 perp_reduced_target_vel_10th_kph ;/* minValue=0 maxValue=100*/ 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
			 u16 decel_abort_mm_s2 ;/* minValue=500 maxValue=12000*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 enable_light_cond_filt_p4uh ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
			 u8 pos_acc_ffwd_multip_100th ;/* minValue=0 maxValue=200*/ 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
			 u8 neg_acc_ffwd_multip_100th ;/* minValue=0 maxValue=200*/ 
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
			 u16 odom_timestamp_correction_offset_2us ;/* minValue=0 maxValue=65535*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 si16 dist_goal_over_roadmark_mm ;/* minValue=-100 maxValue=2000*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u16 dts_low_dist_debounce_mm ;/* minValue=0 maxValue=500*/ 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 u16 perp_max_slotlen_align_start_mm ;/* minValue=3000 maxValue=12000*/ 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
			 u16 max_abs_dec_em_brk_mm_s2 ;/* minValue=0 maxValue=65535*/ 
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
			 si16 lot_tol_to_stop_mm ;/* minValue=0 maxValue=1000*/ 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 u16 perp_reduced_target_vel_dist_mm ;/* minValue=0 maxValue=5000*/ 
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
			 u16 par_slot_ang_cor_ext_odo_u16f ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 p4uh_driv_dist_max_steer_m ;/* minValue=0 maxValue=30*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 p4uh_tight_area_lat_tol_cm ;/* minValue=0 maxValue=100*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u8 braking_driving_direction ;/* minValue=0 maxValue=3*/ 
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
			 u8 enable_movement_blockage_abort ;/* minValue=0 maxValue=1*/ 
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))
			 u8 min_long_safety_dist_to_ped_cm ;/* minValue=0 maxValue=200*/ 
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))
			 u8 min_side_safety_dist_to_ped_cm ;/* minValue=0 maxValue=70*/ 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
			 struct DAPM_sens_mapping_S dapm_sens_map; 
#endif
			 u16 reduced_safety_mirror_folding_mm ;/* minValue=0 maxValue=500*/  
			 u16 max_dist_all_tp4u_rec_m ;/* minValue=0 maxValue=65535*/  
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 u8 rear_axle_steering_coded_bda ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
			 u8 rear_axle_steering_coded_tp4u ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)
			 struct DAPM_door_cfg_S door_cfg; 
#endif
#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
			 u16 safety_dist_hanging_threshold_mm ;/* minValue=0 maxValue=2000*/ 
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u8 enable_curb_visu ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u8 enable_wheel_stopper_visu ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u8 enable_undef_obj_visu ;/* minValue=0 maxValue=1*/ 
#endif
			 u8 wheel_arc_max_warning_distance ;/* minValue=0 maxValue=255*/  
			 u8 wheel_max_warning_angle ;/* minValue=0 maxValue=90*/  
			 u8 wheel_parallel_max_warning_distance ;/* minValue=0 maxValue=60*/  
			 u8 wheel_critical_distance ;/* minValue=0 maxValue=35*/  
			 u8 wheel_tube_safety ;/* minValue=0 maxValue=30*/  
			 u8 curb_memory_offset ;/* minValue=0 maxValue=255*/  
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u32 deb_sta_obj_disappear_ms ;/* minValue=0 maxValue=200000*/ 
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u16 deb_dyn_obj_disappear_ms ;/* minValue=0 maxValue=10000*/ 
#endif
			 u8 max_replay_speed_kph_PFLW ;/* minValue=10 maxValue=20*/  
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u8 sensor_source_filter ;/* minValue=0 maxValue=1*/ 
#endif
			 u8 tp4u_obstacle_avoidance_coded ;/* minValue=0 maxValue=1*/  
			 u16 max_dist_to_stroke_mm ;/* minValue=0 maxValue=4000*/  
#if (F_DAS_ULSD_BSD_3 == F_DAS_ON)
			 struct USV_Bsd_Config_S sgf_bsd_gnd_param; 
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))
			 u16 move_off_velocity_mm_s[2]; /* array */ 
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
			 u32 max_deb_sta_obj_occluded_ms ;/* minValue=0 maxValue=200000*/ 
#endif
			 u8 max_replay_speed_kph_BDA ;/* minValue=3 maxValue=10*/  
			 u16 max_y_underbody_suppress_dist_mm ;/* minValue=0 maxValue=2000*/  
			 u8 cut_hmi_path_at_coll ;/* minValue=0 maxValue=1*/  
			 u16 early_gear_change_tol_mm ;/* minValue=0 maxValue=400*/  
			 u16 min_dist_wheel_wheelstopper_mm ;/* minValue=0 maxValue=1500*/  
			 u16 suppress_offer_goal_dist_mm ;/* minValue=0 maxValue=10000*/  
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
			 u8 enable_wp_visu_rear_axle_ref ;/* minValue=0 maxValue=1*/ 
#endif
# if (F_DAS_PARK_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)
			 u16 obj_vel_constr_radius_mm ;/* minValue=0 maxValue=30000*/ 
#endif
			 u8 enable_path_connection_tp4u ;/* minValue=0 maxValue=1*/  
			 u16 tol_dist_path_connect_tp4u_mm ;/* minValue=0 maxValue=10000*/  
			 u16 tol_angle_path_connect_tp4u_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 trailer_recognition_mode ;/* minValue=0 maxValue=3*/  
			 u8 max_curve_replay_speed_10th_kph ;/* minValue=20 maxValue=100*/  
		 };  
		  struct DAPM_sect_acoustical_cfg_S {
			 si16 acoustical_border_pos_x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 acoustical_border_dist_front_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 acoustical_border_dist_rear_mm ;/* minValue=-32768 maxValue=32767*/  
			 u8 acoustical_mapping ;/* minValue=0 maxValue=255*/  
			 u8 acoustical_warn_strategy ;/* minValue=0 maxValue=255*/  
			 u8 force_continuous_tone ;/* minValue=0 maxValue=255*/  
			 u8 weak_ct_speaker_ctrl_value ;/* minValue=0 maxValue=255*/  
			 u8 suppress_tone_vs_wd_in_ss ;/* minValue=0 maxValue=255*/  
			 u8 is_dt_sync_req ;/* minValue=0 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_sect_graphical_cfg_S {
			 u8 graphical_warn_strategy ;/* minValue=0 maxValue=255*/  
			 u8 min_length_long_high_obj_cm ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_sect_trend_cfg_S {
			 u8 it_trend_strategy_front ;/* minValue=0 maxValue=255*/  
			 u8 ct_trend_strategy_front ;/* minValue=0 maxValue=255*/  
			 u8 it_trend_strategy_rear ;/* minValue=0 maxValue=255*/  
			 u8 ct_trend_strategy_rear ;/* minValue=0 maxValue=255*/  
			 u8 it_trend_strategy_left ;/* minValue=0 maxValue=255*/  
			 u8 ct_trend_strategy_left ;/* minValue=0 maxValue=255*/  
			 u8 it_trend_strategy_right ;/* minValue=0 maxValue=255*/  
			 u8 ct_trend_strategy_right ;/* minValue=0 maxValue=255*/  
			 u8 it_trend_strategy_vs_wd ;/* minValue=0 maxValue=255*/  
			 u8 ct_trend_strategy_vs_wd ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_sect_tube_cfg_S {
			 u8 tube_safety_dist_cm ;/* minValue=0 maxValue=255*/  
			 u8 tube_type ;/* minValue=0 maxValue=1*/  
		 };  
		  struct DAPM_sect_shift_cfg_S {
			 u8 p0_shift_cm ;/* minValue=0 maxValue=255*/  
			 u8 p1_shift_cm ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_sect_cfg_S {
			 struct DAPM_sect_acoustical_cfg_S sect_acoustical_cfg; 
			 struct DAPM_sect_graphical_cfg_S sect_graphical_cfg; 
			 struct DAPM_sect_trend_cfg_S sect_trend_cfg; 
			 struct DAPM_sect_tube_cfg_S sect_tube_cfg; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter; 
			 struct DAPM_sect_shift_cfg_S sect_rear_sector_shift[8]; /* array */ 
			 u16 deact_speed_hyst_100thkph ;/* minValue=0 maxValue=65535*/  
			 u8 is_curb_suppr_front_rear_active ;/* minValue=0 maxValue=255*/  
			 u8 is_curb_suppr_side_active ;/* minValue=0 maxValue=255*/  
			 u8 high_velo_ops_mode ;/* minValue=0 maxValue=255*/  
			 u8 min_high_velo_ops_kmh ;/* minValue=0 maxValue=255*/  
			 u8 num_sect_trailer_hitch_span ;/* minValue=0 maxValue=1*/  
			 u8 dist_to_warn_in_contour_cm ;/* minValue=0 maxValue=50*/  
			 u8 activate_front_on_active_only ;/* minValue=0 maxValue=2*/  
			 u8 sync_scan_to_warn ;/* minValue=0 maxValue=1*/  
			 u8 use_spatial_alloc_on_start ;/* minValue=0 maxValue=1*/  
			 u8 use_max_ct_for_min_lsp ;/* minValue=0 maxValue=1*/  
			 u8 use_sync_to_scan_in_ss_only ;/* minValue=0 maxValue=1*/  
			 u8 use_steerable_rear_axle ;/* minValue=0 maxValue=1*/  
			 u8 enable_wall_detection ;/* minValue=0 maxValue=1*/  
		 };  
		  struct DAPM_sect_hysteresis_cfg_S {
			 u16 hyst_dist_time_a_ms ;/* minValue=0 maxValue=1000*/  
			 u16 hyst_dist_time_d_ms ;/* minValue=0 maxValue=1000*/  
			 u16 hyst_dist_ss_time_a_ms ;/* minValue=0 maxValue=3000*/  
			 u16 hyst_dist_ss_time_d_ms ;/* minValue=0 maxValue=3000*/  
			 u16 hyst_obj_time_entry_ms ;/* minValue=0 maxValue=1000*/  
			 u16 hyst_obj_time_exit_ms ;/* minValue=0 maxValue=1000*/  
			 u16 hyst_ushrp_obj_time_entry_ms ;/* minValue=0 maxValue=65535*/  
			 u16 hyst_ushrp_obj_time_exit_ms ;/* minValue=0 maxValue=65535*/  
			 u16 hyst_obj_ss_time_entry_ms ;/* minValue=0 maxValue=3000*/  
			 u16 hyst_obj_ss_time_exit_ms ;/* minValue=0 maxValue=3000*/  
			 u16 hyst_ushrp_obj_ss_time_entry_ms ;/* minValue=0 maxValue=65535*/  
			 u16 hyst_ushrp_obj_ss_time_exit_ms ;/* minValue=0 maxValue=65535*/  
			 u16 hyst_obj_time_fast_steer_ms ;/* minValue=0 maxValue=1000*/  
			 u16 min_v_wa_fast_hyst_u16fs ;/* minValue=0 maxValue=1000*/  
			 u8 sect_hyst_dist_cm ;/* minValue=0 maxValue=20*/  
			 u8 adj_sect_hyst_inac_cm ;/* minValue=0 maxValue=20*/  
			 u8 adj_sect_hyst_ac_cm ;/* minValue=0 maxValue=20*/  
		 };  
		  struct DAPM_sect_point_S {
			 si16 x_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 y_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 angle_u16f ;/* minValue=0 maxValue=65535*/  
		 };  
		  struct DAPM_sect_layout_cfg_S {
			 struct DAPM_sect_point_S sector_points[17]; /* array */ 
			 u8 sector_active_cfg[16]; /* array */ 
			 u8 sector_type_cfg[16]; /* array */ 
			 u16 sector_p0_depth_cm_cfg[16]; /* array */ 
			 u16 sector_p1_depth_cm_cfg[16]; /* array */ 
			 u8 sector_ct_border_cm_cfg[16]; /* array */ 
			 u8 sector_it_border_cm_cfg[16]; /* array */ 
		 };  
#if (F_DAS_SECTOR_1 == F_DAS_ON)
		 struct DAPM_vdim_cfg_S {
			 struct DAPM_sect_cfg_S sect_cfg; 
			 struct DAPM_sect_hysteresis_cfg_S sect_hysteresis_cfg; 
			 struct DAPM_sect_layout_cfg_S sect_layout_cfg; 
			 u16 edgcov_min_wa_u16 ;/* minValue=0 maxValue=65535*/  
			 u8 edgcov_enable ;/* minValue=0 maxValue=255*/  
			 u8 edgcov_max_warning_dist_cm ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || \
	     (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
		 struct DAPM_dsfe_cfg_S {
			 si16 rel_velocity_slope ;/* minValue=-32768 maxValue=32767*/  
			 u16 stagnation_delay_ms ;/* minValue=0 maxValue=65535*/  
			 u16 delay_time_factor ;/* minValue=0 maxValue=65535*/  
			 u16 act_speed_wind_nse_flt_100kph ;/* minValue=0 maxValue=65535*/  
			 si16 noise_high_thresh ;/* minValue=-32768 maxValue=32767*/  
			 si16 noise_low_thresh ;/* minValue=-32768 maxValue=32767*/  
			 u16 act_speed_enh_offset_100th_kph ;/* minValue=0 maxValue=65535*/  
			 u16 offset_margin_mm ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
		  struct DAPM_sai_nse_det_cfg_S {
			 u32 noise_integration_constant_low ;/* minValue=0 maxValue=4294967295*/  
			 u32 noise_integration_constant_high ;/* minValue=0 maxValue=4294967295*/  
			 u16 noise_std_thresh ;/* minValue=0 maxValue=65535*/  
			 u16 noise_high_thresh ;/* minValue=0 maxValue=65535*/  
			 u16 min_spd_nse_est_upd_100th_kph ;/* minValue=0 maxValue=65535*/  
		 };  
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
		 struct DAPM_sai_cfg_S {
			 struct DAPM_sai_nse_det_cfg_S noise_det_cfg; 
			 si16 t_tune_blocking_fov_ms ;/* minValue=-32768 maxValue=32767*/  
			 si16 t_tune_uc_det_fov_ms ;/* minValue=-32768 maxValue=32767*/  
			 u16 warn_hold_time_ms ;/* minValue=0 maxValue=65535*/  
			 u16 max_rel_speed_to_warn_100th_kph ;/* minValue=0 maxValue=65535*/  
			 u16 min_speed_uc_det_100th_kph ;/* minValue=0 maxValue=65535*/  
			 u16 min_rel_speed_pfr_100th_kph ;/* minValue=0 maxValue=65535*/  
			 u16 max_dist_considered_mm ;/* minValue=0 maxValue=65535*/  
			 u8 both_sides_quiet_logic ;/* minValue=0 maxValue=255*/  
			 u8 reserved ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
		 struct DAPM_ULFC_sgw_blend_out_cfg_S {
			 u8 phys_sens_id_rx ;/* minValue=0 maxValue=255*/  
			 u8 phys_sens_id_tx ;/* minValue=0 maxValue=255*/  
			 u8 distance_min_cm ;/* minValue=0 maxValue=255*/  
			 u8 distance_max_cm ;/* minValue=0 maxValue=255*/  
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
			 u8 is_symmetric ;/* minValue=0 maxValue=1*/ 
#endif
		 }; 
#endif
		  struct DAPM_ULFC_blend_out_S {
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
			 struct DAPM_ULFC_sgw_blend_out_cfg_S sgw_blend_out_cfg[4]; /* array */ 
#endif
			 u8 trailer_hitch_min_dist_cm ;/* minValue=0 maxValue=255*/  
			 u8 trailer_hitch_max_dist_cm ;/* minValue=0 maxValue=255*/  
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
			 u8 min_wheel_dist_cm ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
			 u8 max_wheel_dist_cm ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
			 u8 min_blindout_stangle_deg ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_ULFX_3_BIN0_TRACKING_1 == F_DAS_ON)
			 u16 disable_bin0_trck_phy_sens_mask[2]; /* array */ 
#endif
		 };  
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
		 struct DAPM_bsda_cfg_S {
			 u16 alarm_indication_hyst_ms ;/* minValue=0 maxValue=65535*/  
			 u16 deact_speed_hyst_100thkph ;/* minValue=0 maxValue=65535*/  
			 u16 filter_wheel_angle ;/* minValue=0 maxValue=65535*/  
			 u16 filter_wheel_angle_hyst ;/* minValue=0 maxValue=65535*/  
			 u16 filter_deact_speed_100thkph ;/* minValue=0 maxValue=25000*/  
			 u16 filter_deact_spd_hyst_100thkph ;/* minValue=0 maxValue=65535*/  
			 u8 min_speed_active_kmh ;/* minValue=0 maxValue=255*/  
			 u8 max_speed_active_kmh ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
		 struct DAPM_USFC_ice_mud_cfg_S {
			 u8 imd_reset_lower_range_10th_khz ;/* minValue=0 maxValue=20*/  
			 u8 imd_reset_upper_range_10th_khz ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
		 struct DAPM_USFC_misalignment_cfg_S {
			 u16 front_del_alpha_lower_th ;/* minValue=0 maxValue=65535*/  
			 u16 front_beta_upper_th ;/* minValue=0 maxValue=65535*/  
			 u16 front_del_alpha_upper_th ;/* minValue=0 maxValue=65535*/  
			 u16 front_beta_lower_th ;/* minValue=0 maxValue=65535*/  
			 u16 rear_del_alpha_upper_th ;/* minValue=0 maxValue=65535*/  
			 u16 rear_del_alpha_lower_th ;/* minValue=0 maxValue=65535*/  
			 u16 rear_beta_upper_th ;/* minValue=0 maxValue=65535*/  
			 u16 rear_beta_lower_th ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
		 struct DAPM_ulfm_cfg_S {
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || \
			     (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
			 struct DAPM_dsfe_cfg_S dsfe_cfg; 
#endif
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
			 struct DAPM_sai_cfg_S sai_cfg; 
#endif
			 struct DAPM_ULFC_blend_out_S ulfc_blend_out; 
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
			 struct DAPM_bsda_cfg_S bsda_cfg; 
#endif
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
			 struct DAPM_USFC_ice_mud_cfg_S kurc_ice_mud; 
#endif
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
			 struct DAPM_USFC_misalignment_cfg_S misa_cfg; 
#endif
		 }; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
		 struct DAPM_bsd_lps_offset {
			 si16 temp_1 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_2 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_3 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_4 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_5 ;/* minValue=-32768 maxValue=32767*/  
		 }; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
		 struct DAPM_bsd_lpe_offset {
			 si16 temp_1 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_2 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_3 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_4 ;/* minValue=-32768 maxValue=32767*/  
			 si16 temp_5 ;/* minValue=-32768 maxValue=32767*/  
		 }; 
#endif
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
		 struct DAPM_thresholds_S {
			 u8 rear_side_psm_upa_t1[8]; /* array */ 
			 u8 rear_side_psm_upa_t2[8]; /* array */ 
			 u8 rear_side_psm_upa_t3[8]; /* array */ 
			 u8 rear_side_psm_upa_t4[8]; /* array */ 
			 u8 rear_side_psm_upa_t5[8]; /* array */ 
			 u8 rear_outer_upa_t1[8]; /* array */ 
			 u8 rear_outer_upa_t2[8]; /* array */ 
			 u8 rear_outer_upa_t3[8]; /* array */ 
			 u8 rear_outer_upa_t4[8]; /* array */ 
			 u8 rear_outer_upa_t5[8]; /* array */ 
			 u8 rear_inner_upa_t1[8]; /* array */ 
			 u8 rear_inner_upa_t2[8]; /* array */ 
			 u8 rear_inner_upa_t3[8]; /* array */ 
			 u8 rear_inner_upa_t4[8]; /* array */ 
			 u8 rear_inner_upa_t5[8]; /* array */ 
			 u8 front_side_psm_upa_t1[8]; /* array */ 
			 u8 front_side_psm_upa_t2[8]; /* array */ 
			 u8 front_side_psm_upa_t3[8]; /* array */ 
			 u8 front_side_psm_upa_t4[8]; /* array */ 
			 u8 front_side_psm_upa_t5[8]; /* array */ 
			 u8 front_outer_upa_t1[8]; /* array */ 
			 u8 front_outer_upa_t2[8]; /* array */ 
			 u8 front_outer_upa_t3[8]; /* array */ 
			 u8 front_outer_upa_t4[8]; /* array */ 
			 u8 front_outer_upa_t5[8]; /* array */ 
			 u8 front_inner_upa_t1[8]; /* array */ 
			 u8 front_inner_upa_t2[8]; /* array */ 
			 u8 front_inner_upa_t3[8]; /* array */ 
			 u8 front_inner_upa_t4[8]; /* array */ 
			 u8 front_inner_upa_t5[8]; /* array */ 
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 front_side_bsd_t1[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 front_side_bsd_t2[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 front_side_bsd_t3[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 front_side_bsd_t4[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 front_side_bsd_t5[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 rear_outer_bsd_t1[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 rear_outer_bsd_t2[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 rear_outer_bsd_t3[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 rear_outer_bsd_t4[8]; /* array */ 
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)
			 u8 rear_outer_bsd_t5[8]; /* array */ 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lps_offset front_side_lps_low_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lps_offset front_side_lps_high_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lpe_offset front_side_lpe_low_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lpe_offset front_side_lpe_high_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lps_offset rear_outer_lps_low_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lps_offset rear_outer_lps_high_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lpe_offset rear_outer_lpe_low_speed; 
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
			 struct DAPM_bsd_lpe_offset rear_outer_lpe_high_speed; 
#endif
		 }; 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
		 struct DAPM_hp_thresholds_S {
			 u8 rear_side_psm_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_side_psm_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_side_psm_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_side_psm_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_side_psm_upa_hp_t5[13]; /* array */ 
#endif
			 u8 rear_outer_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_outer_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_outer_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_outer_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_outer_upa_hp_t5[13]; /* array */ 
#endif
			 u8 rear_inner_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_inner_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_inner_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_inner_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 rear_inner_upa_hp_t5[13]; /* array */ 
#endif
			 u8 front_side_psm_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_side_psm_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_side_psm_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_side_psm_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_side_psm_upa_hp_t5[13]; /* array */ 
#endif
			 u8 front_outer_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_outer_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_outer_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_outer_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_outer_upa_hp_t5[13]; /* array */ 
#endif
			 u8 front_inner_upa_hp_t1[13]; /* array */ 
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_inner_upa_hp_t2[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_inner_upa_hp_t3[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_inner_upa_hp_t4[13]; /* array */ 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)
			 u8 front_inner_upa_hp_t5[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 rear_side_bsd_hp_t1[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 rear_outer_bsd_hp_t1[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 rear_inner_bsd_hp_t1[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 front_side_bsd_hp_t1[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 front_outer_bsd_hp_t1[13]; /* array */ 
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))
			 u8 front_inner_bsd_hp_t1[13]; /* array */ 
#endif
		 }; 
#endif
		  struct DAPM_temperature_hyst_S {
			 si8 threshold_1 ;/* minValue=-128 maxValue=127*/  
			 si8 threshold_2 ;/* minValue=-128 maxValue=127*/  
			 si8 threshold_3 ;/* minValue=-128 maxValue=127*/  
			 si8 threshold_4 ;/* minValue=-128 maxValue=127*/  
			 u8 hysteresis ;/* minValue=0 maxValue=255*/  
		 };  
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
		 struct DAPM_speed_hyst_360_S {
			 u8 slow_to_fast_kmh ;/* minValue=0 maxValue=255*/  
			 u8 fast_to_psm_kmh ;/* minValue=0 maxValue=255*/  
			 u8 psm_to_full_kmh ;/* minValue=0 maxValue=255*/  
			 u8 full_to_psm_kmh ;/* minValue=0 maxValue=255*/  
			 u8 psm_to_fast_kmh ;/* minValue=0 maxValue=255*/  
			 u8 fast_to_slow_kmh ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
		 struct DAPM_speed_hyst_fms_S {
			 u8 slow_to_fast_kmh ;/* minValue=0 maxValue=255*/  
			 u8 fast_to_full_kmh ;/* minValue=0 maxValue=255*/  
			 u8 full_to_fast_kmh ;/* minValue=0 maxValue=255*/  
			 u8 fast_to_slow_kmh ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
		 struct DAPM_ulsm_cfg_S {
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
			 struct DAPM_thresholds_S thresholds_cfg; 
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
			 struct DAPM_hp_thresholds_S thresholds_hp_cfg; 
#endif
			 struct DAPM_temperature_hyst_S temp_hyst_cfg; 
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
			 struct DAPM_speed_hyst_360_S speed_hyst_360_cfg; 
#endif
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
			 struct DAPM_speed_hyst_fms_S speed_hyst_fms_cfg; 
#endif
			 u8 thr_subtract_value ;/* minValue=0 maxValue=31*/  
			 u8 lowering_limit ;/* minValue=0 maxValue=31*/  
		 }; 
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
		 struct DAPM_fusl_cfg_S {
			 u8 submerging_zone_front_cm ;/* minValue=0 maxValue=255*/  
			 u8 submerging_zone_rear_cm ;/* minValue=0 maxValue=255*/  
			 u8 submerging_zone_sides_cm ;/* minValue=0 maxValue=255*/  
			 u8 submerging_zone_corner_front_cm ;/* minValue=0 maxValue=255*/  
			 u8 submerging_zone_corner_rear_cm ;/* minValue=0 maxValue=255*/  
			 u8 submerging_tracing_threshold_cm ;/* minValue=0 maxValue=255*/  
			 u8 guard_zone_under_vehicle_cm ;/* minValue=0 maxValue=255*/  
			 si8 submering_corner_zone_offset_y_front_cm ;/* minValue=-100 maxValue=100*/  
			 si8 submering_corner_zone_offset_y_rear_cm ;/* minValue=-100 maxValue=100*/  
		 }; 
#endif
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
		 struct DAPM_loha_to_maze_cfg_S {
			 u32 visibility_bm ;/* minValue=0 maxValue=4294967295*/  
		 }; 
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
		 struct DAPM_objm_cfg_S {
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
			 struct DAPM_fusl_cfg_S fusl_cfg; 
#endif
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
			 struct DAPM_loha_to_maze_cfg_S lom_to_maze_cfg; 
#endif
		 }; 
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
		 struct DAPM_drdi_cfg_S {
			 u8 wheel_cnt_for_sure ;/* minValue=0 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
		  struct DAPM_cast_cfg_S {
			 u16 fast_standstill_time_ms ;/* minValue=0 maxValue=65535*/  
			 u16 slow_standstill_time_ms ;/* minValue=0 maxValue=65535*/  
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
			 u8 nb_pulses_release_fast_standstill ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
			 u8 nb_pulses_release_slow_standstill ;/* minValue=0 maxValue=255*/ 
#endif
			 u16 cycle_time_ms ;/* minValue=0 maxValue=65535*/  
		 };  
#if (F_DAS_SWOF_1 == F_DAS_ON)
		 struct DAPM_swof_cfg_S {
			 u16 max_steer_moment_10th_nm ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_angle_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_angle_vel_u16f_s ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_angle_offset_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 min_delta_offset_to_store_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 min_veh_speed_kmh ;/* minValue=0 maxValue=255*/  
			 u8 min_veh_speed_to_store_kmh ;/* minValue=0 maxValue=255*/  
			 u8 max_veh_speed_to_store_kmh ;/* minValue=0 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
		  struct DAPM_wcca_cfg_ratio_left_right_x1_S {
			 u16 min_value ;/* minValue=0 maxValue=65535*/  
			 u16 max_value ;/* minValue=0 maxValue=65535*/  
			 u16 min_driven_way_m ;/* minValue=0 maxValue=65535*/  
			 u16 max_yaw_rate_grad ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_angle_grad ;/* minValue=0 maxValue=65535*/  
			 u8 min_speed_kmh ;/* minValue=0 maxValue=255*/  
			 u8 max_speed_kmh ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_wcca_cfg_abs_circum_x2_S {
			 u16 min_value ;/* minValue=0 maxValue=65535*/  
			 u16 max_value ;/* minValue=0 maxValue=65535*/  
			 u16 min_yaw_rate_grad ;/* minValue=0 maxValue=65535*/  
			 u16 max_yaw_rate_grad ;/* minValue=0 maxValue=65535*/  
			 u16 min_calc_steps ;/* minValue=0 maxValue=65535*/  
			 u16 max_force_100th_m_rad_s_2 ;/* minValue=0 maxValue=65535*/  
			 u16 max_delta_speed_100th_m_s ;/* minValue=0 maxValue=65535*/  
			 u16 speed_factor ;/* minValue=0 maxValue=65535*/  
			 u8 min_speed_kmh ;/* minValue=0 maxValue=255*/  
			 u8 max_speed_kmh ;/* minValue=0 maxValue=255*/  
			 u8 min_bins ;/* minValue=0 maxValue=255*/  
		 };  
		  struct DAPM_wcca_cfg_avrg_calc_S {
			 u16 req_diff_reset_mm ;/* minValue=0 maxValue=65535*/  
			 u8 cnt_wheel_circum_min ;/* minValue=0 maxValue=255*/  
			 u8 cnt_wheel_circum_max ;/* minValue=0 maxValue=255*/  
			 u8 safety_10thpercent ;/* minValue=0 maxValue=255*/  
			 u8 min_wheel_circum_deviation_mm ;/* minValue=0 maxValue=255*/  
			 u8 req_cnt_reset ;/* minValue=0 maxValue=255*/  
		 };  
#if (F_DAS_WCCA_1 == F_DAS_ON)
		 struct DAPM_wcca_cfg_S {
			 struct DAPM_wcca_cfg_ratio_left_right_x1_S cfg_x1; 
			 struct DAPM_wcca_cfg_abs_circum_x2_S cfg_x2; 
			 struct DAPM_wcca_cfg_avrg_calc_S cfg_avg; 
			 si16 track_width_offset_mm ;/* minValue=-32768 maxValue=32767*/  
			 u8 enable_avg_calc ;/* minValue=0 maxValue=1*/  
			 u8 calc_weight ;/* minValue=0 maxValue=1*/  
		 }; 
#endif
		  struct DAPM_ooca_cfg_S {
#if (F_DAS_SWOF_1 == F_DAS_ON)
			 struct DAPM_swof_cfg_S swof_cfg; 
#endif
#if (F_DAS_WCCA_1 == F_DAS_ON)
			 struct DAPM_wcca_cfg_S wcca_cfg; 
#endif
			 u8 ooca_estimation_mode ;/* minValue=0 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 };  
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
		 struct DAPM_odoc_adjustment_cfg_S {
			 u32 max_angle_allowed ;/* minValue=0 maxValue=4294967295*/  
			 u16 adj_min_angle_allowed ;/* minValue=0 maxValue=65535*/  
			 u16 adj_min_velocity_time_ms ;/* minValue=0 maxValue=65535*/  
			 u16 adj_task_cnt_sample_time_ms ;/* minValue=0 maxValue=65535*/  
			 u16 adj_max_task_cnt_time_ms ;/* minValue=0 maxValue=65535*/  
			 u8 adj_min_pulses ;/* minValue=0 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
		 struct DAPM_odoc_int_veh_cfg_S {
			 u32 odom_max_wheel_pulse_front ;/* minValue=0 maxValue=4294967295*/  
			 u32 odom_max_wheel_pulse_rear ;/* minValue=0 maxValue=4294967295*/  
			 si16 track_width_offset_rear_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 max_veh_ang_correction_si16f ;/* minValue=-32768 maxValue=32767*/  
			 u16 odom_pulses_per_rotation_front ;/* minValue=0 maxValue=65535*/  
			 u16 odom_pulses_per_rotation_rear ;/* minValue=0 maxValue=65535*/  
			 u16 min_wheel_circum_mm ;/* minValue=0 maxValue=65535*/  
			 u16 max_wheel_circum_mm ;/* minValue=0 maxValue=65535*/  
			 u8 motion_model ;/* minValue=0 maxValue=255*/  
			 u8 wheel_angle_delay_ms ;/* minValue=0 maxValue=255*/  
			 u8 min_speed_to_use_yawrate_kph ;/* minValue=0 maxValue=255*/  
			 u8 max_speed_to_use_mech_odom_kph ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
		  struct DAPM_odoc_ext_veh_pos_cfg_S {
			 si32 min_val_x_mm ;/* minValue=-2147483648 maxValue=2147483647*/  
			 si32 min_val_y_mm ;/* minValue=-2147483648 maxValue=2147483647*/  
			 u32 max_val_x_mm ;/* minValue=0 maxValue=4294967295*/  
			 u32 max_val_y_mm ;/* minValue=0 maxValue=4294967295*/  
			 u8 handle_overflow ;/* minValue=0 maxValue=255*/  
			 si32 min_val_z_mm ;/* minValue=-2147483648 maxValue=2147483647*/  
			 u32 max_val_z_mm ;/* minValue=0 maxValue=4294967295*/  
		 };  
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
		 struct DAPM_odoc_ext_veh_cfg_S {
			 struct DAPM_odoc_ext_veh_pos_cfg_S ext_veh_pos_cfg; 
			 u8 is_dr_dir_available ;/* minValue=0 maxValue=255*/  
			 u8 is_standstill_available ;/* minValue=0 maxValue=255*/  
			 u8 is_warn_dir_available ;/* minValue=0 maxValue=255*/  
			 u8 dist_to_release_slow_stndstl_mm ;/* minValue=0 maxValue=255*/  
			 u8 dist_to_release_fast_stndstl_mm ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
		  struct DAPM_odom_cfg_S {
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
			 struct DAPM_drdi_cfg_S drdi_cfg; 
#endif
			 struct DAPM_cast_cfg_S cast_cfg; 
			 struct DAPM_ooca_cfg_S ooca_cfg; 
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
			 struct DAPM_odoc_adjustment_cfg_S adj_cfg; 
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
			 struct DAPM_odoc_int_veh_cfg_S int_veh_cfg; 
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
			 struct DAPM_odoc_ext_veh_cfg_S ext_veh_cfg; 
#endif
		 };  
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
		 struct DAPM_sime_cfg_S {
			 si16 par_min_length_cumulated_cm ;/* minValue=10 maxValue=2000*/  
			 si16 perp_min_length_cumulated_cm ;/* minValue=10 maxValue=2000*/  
			 si16 height_cl_dist_x_offset_cm ;/* minValue=-32000 maxValue=32000*/  
			 si16 height_cl_dist_x_offset_hd_cm ;/* minValue=0 maxValue=600*/  
			 u16 ang_to_detect_perp_parking ;/* minValue=0 maxValue=16384*/  
			 u16 ang_max_orient_passing_u16f ;/* minValue=0 maxValue=65000*/  
			 u16 max_sigma_mm ;/* minValue=0 maxValue=65000*/  
			 u8 is_beside_low_all_feat_curb ;/* minValue=0 maxValue=1*/  
			 u8 par_curb_perc_high_points ;/* minValue=1 maxValue=100*/  
			 u16 scar_par_filter_depth_offset_mm ;/* minValue=0 maxValue=1500*/  
			 u16 scar_per_filter_depth_offset_mm ;/* minValue=0 maxValue=1500*/  
		 }; 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
		 struct DAPM_sdet_cfg_S {
			 si16 virtual_slot_len_offset_perp_cm ;/* minValue=30 maxValue=400*/  
			 si16 virtual_slot_len_offset_par_cm ;/* minValue=60 maxValue=800*/  
			 si16 side_search_front_extension_mm ;/* minValue=-10000 maxValue=10000*/  
			 si16 front_search_front_extension_mm ;/* minValue=100 maxValue=3000*/  
			 si16 front_search_side_extension_mm ;/* minValue=100 maxValue=3000*/  
			 si16 side_passing_distance_max_mm ;/* minValue=100 maxValue=4000*/  
			 si16 side_allowed_slot_len_max_mm ;/* minValue=0 maxValue=15000*/  
			 si16 rear_axle_rear_sensor_dist_mm ;/* minValue=50 maxValue=2000*/  
			 si16 low_to_high_perp_pass_min_mm ;/* minValue=1000 maxValue=32767*/  
			 si16 garage_allowed_slot_len_max_mm ;/* minValue=2000 maxValue=8000*/  
			 u16 curve_detection_delta_ang_u16f ;/* minValue=2730 maxValue=8190*/  
			 u16 min_pass_radius_virt_slot_mm ;/* minValue=0 maxValue=65535*/  
			 u8 curve_detection_distance_dm ;/* minValue=30 maxValue=80*/  
			 u8 side_velocity_slot_det_par_max ;/* minValue=0 maxValue=40*/  
			 u8 side_velocity_slot_det_per_max ;/* minValue=0 maxValue=40*/  
			 si16 side_search_x_ext_par_holslot_mm ;/* minValue=-6000 maxValue=6000*/  
			 si16 side_search_x_ext_per_holslot_mm ;/* minValue=-6000 maxValue=6000*/  
		 }; 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
		 struct DAPM_srem_cfg_S {
			 si16 boundary_par_max_dist_obj_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 par_os_to_delay_report_slot_mm ;/* minValue=0 maxValue=2000*/  
			 si16 perp_os_to_delay_report_slot_mm ;/* minValue=0 maxValue=2000*/  
			 si16 min_len_of_slot_obj_mm ;/* minValue=100 maxValue=2000*/  
			 u16 max_ang_opp_start_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 orient_uncertainty_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 classify_obj_small_max_len_mm ;/* minValue=0 maxValue=7000*/  
			 u16 seg_len_face_mm ;/* minValue=0 maxValue=5000*/  
			 si8 end_offset_tiltout_end_dm ;/* minValue=-128 maxValue=127*/  
			 si8 start_offset_tiltout_end_dm ;/* minValue=-128 maxValue=127*/  
			 si8 end_offset_tiltout_start_dm ;/* minValue=-128 maxValue=127*/  
			 si8 start_offset_tiltout_start_dm ;/* minValue=-128 maxValue=127*/  
			 si8 max_y_dist_rem_dm ;/* minValue=-128 maxValue=127*/  
			 si8 offset_slot_start_uls_cm ;/* minValue=-128 maxValue=127*/  
			 si8 offset_slot_end_uls_cm ;/* minValue=-128 maxValue=127*/  
			 u8 rem_dist_horizontal_dm ;/* minValue=0 maxValue=255*/  
			 u8 front_sens_clear_dist_cm ;/* minValue=0 maxValue=255*/  
			 u8 back_sens_clear_dist_cm ;/* minValue=0 maxValue=255*/  
			 u8 quality_depth_line_mm ;/* minValue=0 maxValue=255*/  
			 u8 num_pts_lin_depth ;/* minValue=0 maxValue=255*/  
			 u8 length_to_reduce_quality_dm ;/* minValue=0 maxValue=255*/  
			 u8 reduced_quality_depth_line_mm ;/* minValue=0 maxValue=255*/  
			 u8 max_dx_vseg_dm ;/* minValue=0 maxValue=255*/  
			 u8 exclude_thresh_corner_dm ;/* minValue=0 maxValue=255*/  
			 u8 face_uncertainty_cm ;/* minValue=0 maxValue=255*/  
			 u8 edge_uncertainty_cm ;/* minValue=0 maxValue=255*/  
			 u8 min_dist_to_contour_cm ;/* minValue=0 maxValue=255*/  
			 u8 cons_curb_as_opp_side ;/* minValue=0 maxValue=255*/  
			 u8 min_obj_conf_big_rem ;/* minValue=0 maxValue=255*/  
			 u8 is_slot_suppressed_on_low_obj ;/* minValue=0 maxValue=1*/  
			 u16 classify_max_small_len_side_mm ;/* minValue=0 maxValue=3000*/  
			 u16 min_depth_search_area_mm ;/* minValue=0 maxValue=5000*/  
			 u16 scar_par_fil_start_end_off_mm ;/* minValue=0 maxValue=1500*/  
			 u16 scar_per_fil_start_end_off_mm ;/* minValue=0 maxValue=1500*/  
			 u16 per_filter_deep_inside_slot_mm ;/* minValue=100 maxValue=5000*/  
			 u16 detect_inside_HS_first_detect_mm ;/* minValue=100 maxValue=5000*/  
		 }; 
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
		 struct DAPM_sout_cfg_S {
			 si16 pa_min_length_offset_offer_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 pe_sa_width_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 pe_sa_y_offset_tobj_mm ;/* minValue=0 maxValue=65535*/  
			 u8 pe_veh_cont_filter_seg_dist_cm ;/* minValue=0 maxValue=255*/  
			 u8 pe_width_offset_cm ;/* minValue=0 maxValue=255*/  
			 u8 pe_min_dist_no_unscanned_dm ;/* minValue=0 maxValue=255*/  
			 u8 min_dist_opp_dm ;/* minValue=0 maxValue=255*/  
			 u8 pa_offset_slot_extend_cm ;/* minValue=0 maxValue=255*/  
			 u8 pa_max_detect_dist_f_dm ;/* minValue=0 maxValue=255*/  
			 u8 pa_max_detect_dist_r_dm ;/* minValue=0 maxValue=255*/  
			 u8 pa_max_stable_detect_dist_dm ;/* minValue=0 maxValue=255*/  
			 u8 chk_low_height_opp_side ;/* minValue=0 maxValue=255*/  
			 u8 is_slot_suppress_oppo_side ;/* minValue=0 maxValue=255*/  
			 u8 is_par_slot_oppo_side_unsharp ;/* minValue=0 maxValue=1*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
			 u8 parkout_fishbone_restrict_side ;/* minValue=0 maxValue=1*/  
		 }; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
		 struct DAPM_past_aligned_para_cfg_S {
			 si16 min_slot_length_offset_obj_mm ;/* minValue=0 maxValue=4000*/  
			 si16 min_slot_length_mark_mm ;/* minValue=3000 maxValue=6000*/  
			 si16 max_offset_sef_obj_mm ;/* minValue=0 maxValue=4000*/  
			 si16 max_offset_sef_mark_mm ;/* minValue=0 maxValue=4000*/  
			 si16 min_offset_entr_mm ;/* minValue=-2000 maxValue=500*/  
			 si16 max_offset_entr_obj_mm ;/* minValue=-500 maxValue=2000*/  
			 si16 max_offset_entr_mark_mm ;/* minValue=0 maxValue=1000*/  
			 si16 target_offset_entr_obj_mm ;/* minValue=-1000 maxValue=1000*/  
			 si16 dist_pref_object_big_slot_mm ;/* minValue=200 maxValue=2550*/  
			 si16 min_dist_wheel_curb_mm ;/* minValue=0 maxValue=600*/  
			 si16 min_dist_wall_driver_side_mm ;/* minValue=0 maxValue=2000*/  
			 si16 min_dist_wall_passenger_side_mm ;/* minValue=0 maxValue=2000*/  
			 si16 min_dist_wall_front_rear_mm ;/* minValue=200 maxValue=2550*/  
			 si16 min_dist_objects_with_marks_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 target_offset_entr_mark_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 max_slot_length_mark_mm ;/* minValue=4000 maxValue=12000*/  
			 si8 para_align_percent ;/* minValue=0 maxValue=100*/  
			 u8 prefer_align_end ;/* minValue=0 maxValue=1*/  
			 u8 allow_slot_without_start ;/* minValue=0 maxValue=1*/  
			 u8 allow_slot_without_end ;/* minValue=0 maxValue=1*/  
			 u16 min_pref_dist_curb_mm ;/* minValue=200 maxValue=800*/  
			 si16 min_offset_entr_mark_mm ;/* minValue=-2000 maxValue=500*/  
		 }; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
		 struct DAPM_past_aligned_perp_cfg_S {
			 si16 min_slot_length_offset_obj_mm ;/* minValue=0 maxValue=4000*/  
			 si16 min_slot_length_mark_mm ;/* minValue=1800 maxValue=4000*/  
			 si16 max_offset_sef_obj_mm ;/* minValue=0 maxValue=4000*/  
			 si16 max_offset_sef_mark_mm ;/* minValue=0 maxValue=4000*/  
			 si16 min_offset_entr_mm ;/* minValue=-3000 maxValue=500*/  
			 si16 max_offset_entr_obj_mm ;/* minValue=-500 maxValue=2550*/  
			 si16 max_offset_entr_mark_mm ;/* minValue=0 maxValue=2550*/  
			 si16 target_offset_entr_obj_mm ;/* minValue=-1000 maxValue=1000*/  
			 si16 dist_pref_object_big_slot_mm ;/* minValue=400 maxValue=2000*/  
			 si16 min_dist_wheel_curb_mm ;/* minValue=0 maxValue=800*/  
			 si16 min_dist_wall_driver_side_mm ;/* minValue=0 maxValue=2000*/  
			 si16 min_dist_wall_passenger_side_mm ;/* minValue=0 maxValue=2000*/  
			 si16 min_dist_objects_with_marks_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 target_offset_entr_mark_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 max_slot_length_mark_mm ;/* minValue=3000 maxValue=12000*/  
			 u8 allow_slot_without_start ;/* minValue=0 maxValue=1*/  
			 u8 allow_slot_without_end ;/* minValue=0 maxValue=1*/  
			 u16 min_dist_wall_rear_mm ;/* minValue=0 maxValue=2000*/  
			 u16 min_dist_wall_front_mm ;/* minValue=0 maxValue=2000*/  
			 u16 min_pref_dist_curb_mm ;/* minValue=200 maxValue=800*/  
			 si16 min_offset_entr_mark_mm ;/* minValue=-3000 maxValue=500*/  
		 }; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
		 struct DAPM_past_cfg_S {
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 struct DAPM_past_aligned_para_cfg_S parallel; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 struct DAPM_past_aligned_perp_cfg_S perpendicular; 
#endif
			 si16 min_dist_flank_park_out_mm ;/* minValue=200 maxValue=3000*/  
			 si16 gar_max_slot_depth_mm ;/* minValue=6000 maxValue=10000*/  
			 si16 gar_min_length_center_align_mm ;/* minValue=0 maxValue=8000*/  
			 si16 gar_min_length_auto_align_mm ;/* minValue=0 maxValue=8000*/  
			 si16 gar_dist_driver_side_mm ;/* minValue=100 maxValue=2000*/  
			 si16 gar_dist_passenger_side_mm ;/* minValue=100 maxValue=2000*/  
			 si16 gar_max_offset_entr_mm ;/* minValue=-1000 maxValue=5000*/  
			 si16 gar_min_dist_driver_side_mm ;/* minValue=100 maxValue=1000*/  
			 si16 gar_min_dist_passenger_side_mm ;/* minValue=100 maxValue=1000*/  
			 si16 gar_min_dist_front_rear_mm ;/* minValue=100 maxValue=1000*/  
			 si16 para_max_depth_end_mm ;/* minValue=2000 maxValue=3500*/  
			 si16 perp_max_offset_entr_update_mm ;/* minValue=0 maxValue=5000*/  
			 u16 perp_max_slot_length_obj_mm ;/* minValue=3000 maxValue=15000*/  
			 si16 front_max_allowed_slot_len_mm ;/* minValue=2000 maxValue=8000*/  
			 si16 min_length_big_dive_in_slot_mm ;/* minValue=0 maxValue=6000*/  
			 u8 allow_slot_both_mark_and_obj ;/* minValue=0 maxValue=1*/  
			 u8 para_allow_slot_only_small_obj ;/* minValue=0 maxValue=1*/  
			 u8 para_allow_slot_without_big_end ;/* minValue=0 maxValue=1*/  
			 u8 para_allow_without_side_obj ;/* minValue=0 maxValue=1*/  
			 u8 gar_allow_center_pos_auto_align ;/* minValue=0 maxValue=1*/  
			 u8 perp_align_depth ;/* minValue=0 maxValue=1*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
			 u16 peb_min_dist_pillar_mm ;/* minValue=150 maxValue=1000*/  
			 si16 min_dist_long_park_out_mm ;/* minValue=-5000 maxValue=8000*/  
			 u8 perp_mark_fishbone_relaxed_cond ;/* minValue=0 maxValue=1*/  
			 si16 pab_min_dist_axle_stopper_mm ;/* minValue=0 maxValue=1500*/  
		 }; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
		 struct DAPM_psma_cfg_s {
			 si16 garage_report_range_max_mm ;/* minValue=5000 maxValue=25000*/  
			 si16 garage_report_width_max_mm ;/* minValue=0 maxValue=10000*/  
			 u16 max_dist_para_af_sl_end_cm ;/* minValue=300 maxValue=2600*/  
			 u16 max_dist_perp_af_sl_end_cm ;/* minValue=300 maxValue=2600*/  
			 u16 max_delta_veh_angle_perp_u16f ;/* minValue=0 maxValue=16384*/  
			 u8 allow_slots_at_standstill ;/* minValue=0 maxValue=4*/  
			 u8 allow_slot_objstart_short ;/* minValue=0 maxValue=1*/  
			 u8 allow_slot_objend_short ;/* minValue=0 maxValue=1*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
		 struct DAPM_coni_cfg_S {
			 u8 bbox_slot_type_classification ;/* minValue=0 maxValue=2*/  
			 u8 allow_slots_2_non_veh_obj_par ;/* minValue=0 maxValue=1*/  
			 u8 allow_slots_2_non_veh_obj_per ;/* minValue=0 maxValue=1*/  
		 }; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
		 struct DAPM_film_cfg_S {
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 struct DAPM_sime_cfg_S sime_cfg; 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 struct DAPM_sdet_cfg_S sdet_cfg; 
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
			 struct DAPM_srem_cfg_S srem_cfg; 
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
			 struct DAPM_sout_cfg_S sout_cfg; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 struct DAPM_past_cfg_S past_cfg; 
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 struct DAPM_psma_cfg_s psma_cfg; 
#endif
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
			 struct DAPM_coni_cfg_S coni_cfg; 
#endif
			 struct DAPM_sensor_src_filter_S sensor_src_filter; 
			 si16 charging_pad_pos_x_mm ;/* minValue=-10000 maxValue=10000*/  
			 si16 charging_pad_pos_y_mm ;/* minValue=-10000 maxValue=10000*/  
			 si8 temp_threshold_low2high ;/* minValue=-127 maxValue=50*/  
			 u8 enable_front_slot_on_laser ;/* minValue=0 maxValue=1*/  
			 u8 garage_velocity_slot_det_max ;/* minValue=0 maxValue=20*/  
			 u8 treat_unknown_as_low ;/* minValue=0 maxValue=1*/  
			 u8 obj_in_slot_restricted_HS_offer ;/* minValue=0 maxValue=1*/  
		 }; 
#endif
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
		 struct DAPM_pipo_cfg_S {
			 si16 curv2_ipo_width_v1_100th_km ;/* minValue=0 maxValue=1000*/  
			 si16 curv2_ipo_width_v2_100th_km ;/* minValue=0 maxValue=1000*/  
			 u8 curv2_ipo_width_b1_cm ;/* minValue=0 maxValue=5000*/  
			 u8 curv2_ipo_width_b2_cm ;/* minValue=0 maxValue=5000*/  
		 }; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
		 struct DAPM_paco_cfg_S {
			 si16 veh_vel_tbl_100th_kmh[5]; /* array */ 
			 si16 veh_vel_tbl_100th_kmh_bda[5]; /* array */ 
			 si8 pole_tbl[5]; /* array */ 
			 si8 pole_tbl_bda[5]; /* array */ 
		 }; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
		 struct DAPM_paco_ext_cfg_S {
			 si16 veh_vel_tbl_100th_kmh[5]; /* array */ 
			 si16 veh_vel_tbl_100th_kmh_bda[5]; /* array */ 
			 si16 pole_tbl[5]; /* array */ 
			 si16 pole_tbl_bda[5]; /* array */ 
		 }; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
		 struct DAPM_strf_cfg_S {
			 si16 gain_p_1024th_s ;/* minValue=1000 maxValue=10000*/  
			 si16 time_to_reach_target_ms ;/* minValue=1000 maxValue=30000*/  
			 u16 overshoot_wheel_ang_u16f ;/* minValue=0 maxValue=1000*/  
			 u16 tol_tgt_wheel_ang_u16f ;/* minValue=0 maxValue=910*/  
			 u16 tol_tgt_wheel_ang2_u16f ;/* minValue=0 maxValue=1820*/  
			 u8 cooperative_steering_gain ;/* minValue=0 maxValue=100*/  
		 }; 
#endif
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
		 struct DAPM_torc_config_S {
			 si16 gain_p ;/* minValue=0 maxValue=32767*/  
			 si16 gain_i ;/* minValue=0 maxValue=32767*/  
			 si16 gain_d ;/* minValue=0 maxValue=32767*/  
			 si16 gain_i_standstill ;/* minValue=0 maxValue=32767*/  
			 si16 forward_gain_acc ;/* minValue=0 maxValue=32767*/  
			 si16 forward_gain_vel ;/* minValue=0 maxValue=32767*/  
			 si16 forward_gain_ang ;/* minValue=0 maxValue=32767*/  
			 si16 limit_torque_output_100th_nm ;/* minValue=-32768 maxValue=32767*/  
			 si16 limit_torque_change_nm_s ;/* minValue=-32768 maxValue=32767*/  
			 u16 filt_fac_d_gain_1000th ;/* minValue=0 maxValue=1000*/  
			 u16 filt_fac_forward_acc_1000th ;/* minValue=0 maxValue=1000*/  
			 u16 filt_fac_forward_vel_1000th ;/* minValue=0 maxValue=1000*/  
			 u16 torque_scal_fac ;/* minValue=0 maxValue=65535*/  
			 u16 torque_finish_rate_100th_nm_s ;/* minValue=100 maxValue=65535*/  
			 u16 i_part_standstill_release_dist_mm ;/* minValue=0 maxValue=32767*/  
			 u8 tol_wa_standstill_perc ;/* minValue=0 maxValue=100*/  
		 }; 
#endif
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
		 struct DAPM_tipo_cfg_S {
			 u16 forecast_ms ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
		 struct DAPM_velc_cfg_S {
			 si16 max_acc_mm_s2 ;/* minValue=1 maxValue=10000*/  
			 si16 vel_ctrl_gain_i ;/* minValue=0 maxValue=32767*/  
			 si16 vel_ctrl_gain_d ;/* minValue=0 maxValue=32767*/  
			 si16 pos_ctrl_gain_p ;/* minValue=0 maxValue=32767*/  
			 u8 vdyn_type ;/* minValue=0 maxValue=2*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
			 si16 max_pos_dev_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 max_i_acc_part_mm_s2 ;/* minValue=-32768 maxValue=32767*/  
			 si16 vel_ctrl_high_gain_p ;/* minValue=-32768 maxValue=32767*/  
			 si16 vel_ctrl_low_gain_p ;/* minValue=-32768 maxValue=32767*/  
			 si16 filter_fac_vel_d_1000th ;/* minValue=-32768 maxValue=32767*/  
			 si16 filter_fac_pos_1000th ;/* minValue=-32768 maxValue=32767*/  
		 }; 
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
		 struct DAPM_vpex_cfg_S {
			 u16 j_max_mm_s3 ;/* minValue=0 maxValue=1000*/  
			 u16 remain_dist_act_distance_mm ;/* minValue=0 maxValue=65535*/  
			 u8 min_standstill_time_100th_s ;/* minValue=0 maxValue=255*/  
			 si16 a_hold_veh_mms2 ;/* minValue=-32768 maxValue=32767*/  
		 }; 
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
		 struct DAPM_vhac_cfg_S {
			 u16 vel_table_100th_km_h_u16[4]; /* array */ 
			 u16 gain_table_1000th[4]; /* array */ 
			 u16 gain_table_tra_1000th[4]; /* array */ 
		 }; 
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
		 struct DAPM_vctm_cfg_S {
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
			 struct DAPM_pipo_cfg_S pipo_cfg; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 struct DAPM_paco_cfg_S paco_cfg; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 struct DAPM_paco_ext_cfg_S paco_ext_cfg; 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 struct DAPM_strf_cfg_S strf_cfg; 
#endif
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
			 struct DAPM_torc_config_S torc_cfg; 
#endif
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
			 struct DAPM_tipo_cfg_S tipo_cfg; 
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
			 struct DAPM_velc_cfg_S velc_cfg; 
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
			 struct DAPM_vpex_cfg_S vpex_cfg; 
#endif
			 u16 max_wa_diff_for_acc_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 max_pos_ctrl_lag_mm ;/* minValue=0 maxValue=65535*/  
			 u16 forecast_time_ms ;/* minValue=0 maxValue=1000*/  
			 u8 debounce_steer_torque_100_ms ;/* minValue=0 maxValue=10*/  
			 u8 max_steering_torque_10th_nm ;/* minValue=0 maxValue=255*/  
			 u16 max_ang_ctrl_lag_u16f ;/* minValue=0 maxValue=65535*/  
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
			 struct DAPM_vhac_cfg_S vhac_cfg; 
#endif
			 u16 max_lateral_acc_mm_s2 ;/* minValue=0 maxValue=10000*/  
#if ((F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON))
			 u16 a_max_mm_s2 ;/* minValue=0 maxValue=1000*/ 
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))
			 u16 move_off_acceleration_mm_s2[2]; /* array */ 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 u8 percentages_of_angular_vel_tbl1[10]; /* array */ 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 u8 percentages_of_angular_acc_tbl1[10]; /* array */ 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 u8 percentages_of_angular_vel_tbl2[10]; /* array */ 
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
			 u8 percentages_of_angular_acc_tbl2[10]; /* array */ 
#endif
			 u8 enable_iso8855_conversion ;/* minValue=0 maxValue=1*/  
			 u8 steering_vel_constr_safety_factor ;/* minValue=0 maxValue=100*/  
		 }; 
#endif
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
		 struct DAPM_mpab_cfg_S {
			 u16 theta_pos_ok_min_u16f ;/* minValue=57344 maxValue=65535*/  
			 u16 theta_pos_ok_max_u16f ;/* minValue=0 maxValue=8192*/  
			 si16 corner_pt_offset_min_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 corner_pt_offset_max_x ;/* minValue=-32768 maxValue=32767*/  
			 si16 slot_length_offset_min ;/* minValue=-32768 maxValue=32767*/  
			 si16 slot_length_offset_max ;/* minValue=-32768 maxValue=32767*/  
			 u16 tolerance_angle_u16f ;/* minValue=1 maxValue=1820*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=100*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=50*/  
			 u8 offset_goal_to_virt_curb_cm ;/* minValue=0 maxValue=50*/  
			 u8 par_max_step_length_align_cm ;/* minValue=1 maxValue=255*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
			 u16 tolerance_y_extended_mm ;/* minValue=0 maxValue=65535*/  
			 u8 percent_rad_mm_steps ;/* minValue=0 maxValue=255*/  
			 u8 percent_rad_1_step ;/* minValue=0 maxValue=255*/  
			 u8 enable_early_pos_ok_strategy ;/* minValue=0 maxValue=1*/  
			 u8 enable_4_short_moves_curb_corr ;/* minValue=0 maxValue=1*/  
			 si16 offset_object_start_mm ;/* minValue=-500 maxValue=500*/  
			 si16 offset_object_end_mm ;/* minValue=-500 maxValue=500*/  
		 }; 
#endif
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
		 struct DAPM_mpeb_cfg_S {
			 si16 offset_goal_cm ;/* minValue=0 maxValue=255*/  
			 si16 min_dist_cc_cm ;/* minValue=0 maxValue=255*/  
			 si16 gate_dist_for_min_radius_cm ;/* minValue=1 maxValue=255*/  
			 si16 max_dist_scs_cm ;/* minValue=1 maxValue=255*/  
			 u16 gate_ang_for_min_radius_u16f ;/* minValue=1 maxValue=16380*/  
			 u16 shift_dist_mm ;/* minValue=0 maxValue=10000*/  
			 u16 min_dist_opp_side_mm ;/* minValue=0 maxValue=5000*/  
			 u16 tolerance_angle_u16f ;/* minValue=91 maxValue=1820*/  
			 u16 ext_dist_fwd_step_mm ;/* minValue=0 maxValue=65535*/  
			 u8 goal_shift_while_planning_mm ;/* minValue=0 maxValue=32767*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=100*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=50*/  
			 u8 percent_min_radius ;/* minValue=0 maxValue=100*/  
			 u8 slot_end_corner_safety_x_cm ;/* minValue=0 maxValue=90*/  
			 u8 slot_end_corner_safety_y_cm ;/* minValue=0 maxValue=90*/  
			 u8 max_dist_obj_goal_reached_cm ;/* minValue=0 maxValue=255*/  
			 u8 tol_dist_obj_goal_reached_cm ;/* minValue=1 maxValue=50*/  
			 u8 max_dive_in_dist_dm ;/* minValue=1 maxValue=70*/  
			 u8 enable_early_pos_ok ;/* minValue=0 maxValue=1*/  
			 u8 max_num_steps_std_pos_ok ;/* minValue=0 maxValue=255*/  
			 u16 peb_max_dist_init_step_fwd_mm ;/* minValue=0 maxValue=10000*/  
		 }; 
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
		 struct DAPM_mpef_cfg_S {
			 si16 offset_goal_cm ;/* minValue=10 maxValue=255*/  
			 si16 min_dist_cc_cm ;/* minValue=10 maxValue=255*/  
			 si16 gate_dist_for_min_radius_cm ;/* minValue=0 maxValue=0*/  
			 si16 max_dist_scs_cm ;/* minValue=0 maxValue=5000*/  
			 si16 min_out_dist_to_street_mm ;/* minValue=-5000 maxValue=5000*/  
			 si16 max_out_dist_to_street_mm ;/* minValue=-5000 maxValue=5000*/  
			 u16 gate_ang_for_min_radius_u16f ;/* minValue=16384 maxValue=16384*/  
			 u16 dist_slot_start_to_path_end_mm ;/* minValue=2000 maxValue=7000*/  
			 u16 min_delta_angle_dirigent_u16f ;/* minValue=0 maxValue=16384*/  
			 u16 min_delta_angle_for_c_end_u16f ;/* minValue=0 maxValue=16384*/  
			 u16 min_delta_angle_last_arc_u16f ;/* minValue=0 maxValue=16384*/  
			 u16 tolerance_angle_u16f ;/* minValue=91 maxValue=1820*/  
			 u16 min_dist_to_constraint_mm ;/* minValue=0 maxValue=500*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=100*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=50*/  
			 u8 safety_slot_end_big_cm ;/* minValue=0 maxValue=50*/  
			 u8 safety_slot_end_small_cm ;/* minValue=0 maxValue=50*/  
			 u8 percent_min_radius ;/* minValue=0 maxValue=100*/  
			 u8 safety_dist_lane_end_cm ;/* minValue=0 maxValue=100*/  
			 u8 small_steering_reserve_percent ;/* minValue=0 maxValue=100*/  
			 u8 max_ds_to_ideal_path_pos_ok_cm ;/* minValue=0 maxValue=255*/  
			 u8 max_step_number_for_posok ;/* minValue=4 maxValue=10*/  
			 u8 max_dist_obj_goal_reached_cm ;/* minValue=0 maxValue=255*/  
			 u8 tol_dist_obj_goal_reached_cm ;/* minValue=1 maxValue=50*/  
			 u16 max_dive_in_dist_fw_mm ;/* minValue=0 maxValue=65535*/  
			 u16 dist_hold_posok_goal_line_mm ;/* minValue=0 maxValue=5000*/  
		 }; 
#endif
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
		 struct DAPM_moaf_cfg_S {
			 u16 max_vehicle_orientation_u16f ;/* minValue=182 maxValue=16380*/  
			 u16 tgt_wa_to_deactivate_u16f ;/* minValue=0 maxValue=32767*/  
			 u16 off_cp_bwd_mv_fwd_hint_mm ;/* minValue=0 maxValue=1000*/  
			 u16 safety_dist_to_finish_mm ;/* minValue=0 maxValue=1000*/  
			 u16 fwd_move_delta_theta_tbl_u16f[3]; /* array */ 
			 u16 tolerance_angle_u16f ;/* minValue=91 maxValue=3640*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=255*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=255*/  
			 u8 fwd_move_radius_tbl_pct[3]; /* array */ 
			 u8 min_dist_scene_cm ;/* minValue=5 maxValue=100*/  
			 u8 enable_steer_1st_step_back ;/* minValue=0 maxValue=1*/  
			 u8 assumed_dist_to_curb_cm ;/* minValue=0 maxValue=50*/  
			 u8 min_move_radius_pct ;/* minValue=1 maxValue=100*/  
			 u8 min_dist_deac_unpark_par ;/* minValue=0 maxValue=25*/  
		 }; 
#endif
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
		 struct DAPM_moeb_cfg_S {
			 u16 limit_distance_x_mm ;/* minValue=1 maxValue=15000*/  
			 u16 limit_distance_y_mm ;/* minValue=1 maxValue=10000*/  
			 u16 tolerance_angle_u16f ;/* minValue=91 maxValue=3640*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=255*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=255*/  
			 u8 percent_min_radius ;/* minValue=0 maxValue=50*/  
			 u8 street_line_coll_safety_cm ;/* minValue=0 maxValue=100*/  
			 u8 pct_min_radius_final ;/* minValue=0 maxValue=100*/  
		 }; 
#endif
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
		 struct DAPM_moef_cfg_S {
			 u16 limit_distance_x_mm ;/* minValue=1 maxValue=15000*/  
			 u16 limit_distance_y_mm ;/* minValue=1 maxValue=10000*/  
			 u16 min_ang_deactivation ;/* minValue=0 maxValue=65535*/  
			 u16 tolerance_angle_u16f ;/* minValue=91 maxValue=3640*/  
			 u8 tolerance_x_cm ;/* minValue=1 maxValue=255*/  
			 u8 tolerance_y_cm ;/* minValue=1 maxValue=255*/  
			 u8 percent_min_radius ;/* minValue=0 maxValue=50*/  
		 }; 
#endif
		  struct DAPM_safety_dist_cfg_S {
			 u16 add_length_short_slot_mm ;/* minValue=0 maxValue=12000*/  
			 u16 add_width_short_slot_mm ;/* minValue=0 maxValue=12000*/  
			 u8 reduce_upa_collision_area_cm ;/* minValue=0 maxValue=30*/  
			 u8 vehicle_safety_side_cm ;/* minValue=20 maxValue=50*/  
			 u8 vehicle_safety_rear_front_cm ;/* minValue=20 maxValue=50*/  
			 u8 min_vehicle_safety_cm ;/* minValue=20 maxValue=20*/  
			 u8 safety_contour_rear_mm ;/* minValue=0 maxValue=255*/  
			 u8 safety_contour_front_mm ;/* minValue=0 maxValue=255*/  
			 u16 vehicle_safety_side_whl_par_mm ;/* minValue=0 maxValue=300*/  
			 u16 vehicle_safety_side_whl_per_mm ;/* minValue=0 maxValue=300*/  
		 };  
		  struct DAPM_mopm_intern_cfg_S {
			 struct DAPM_sensor_src_filter_S sensor_src_filter; 
			 u16 per_max_delta_goal_veh_u16f ;/* minValue=0 maxValue=32760*/  
			 u16 min_dist_opp_object_mm ;/* minValue=0 maxValue=6000*/  
			 u16 max_steering_at_standstill ;/* minValue=0 maxValue=65535*/  
			 u16 max_dth_park_out_mm ;/* minValue=0 maxValue=65535*/  
			 u16 delta_target_ang_u16 ;/* minValue=0 maxValue=65535*/  
			 si16 min_dist_to_hint_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 optimal_dist_to_hint_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 delta_target_longi_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 target_dist_offset_longi_mm ;/* minValue=-32768 maxValue=32767*/  
			 si16 delta_target_lat_mm ;/* minValue=-32768 maxValue=32767*/  
			 u16 offset_coll_hysteresis_mm ;/* minValue=0 maxValue=65535*/  
			 u8 is_pmo_finish_at_standstill ;/* minValue=0 maxValue=1*/  
			 u8 ponr_perp_x_offset_cm ;/* minValue=0 maxValue=255*/  
			 u8 moaf_max_num_steps ;/* minValue=0 maxValue=255*/  
			 u8 moeb_max_num_steps ;/* minValue=0 maxValue=255*/  
			 u8 moef_max_num_steps ;/* minValue=0 maxValue=255*/  
			 u8 mpab_max_num_steps ;/* minValue=0 maxValue=255*/  
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
			 u8 mpeb_max_num_steps ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
			 u8 mpef_max_num_steps ;/* minValue=0 maxValue=255*/ 
#endif
			 u8 max_vel_parking_10th_kph ;/* minValue=0 maxValue=255*/  
			 u8 enable_path_blocked_abort_pmi ;/* minValue=0 maxValue=1*/  
			 u8 enable_path_blocked_abort_pmo ;/* minValue=0 maxValue=1*/  
			 u8 reserve1 ;/* minValue=0 maxValue=255*/  
			 u8 min_unsharp_feats_conf ;/* minValue=0 maxValue=100*/  
			 u8 dist_to_contour_near_cm ;/* minValue=0 maxValue=255*/  
			 struct DAPM_sensor_src_filter_S sensor_src_filter_near_range; 
			 u16 stop_dist_unknown_object_mm ;/* minValue=0 maxValue=2000*/  
			 u16 max_driving_offer_speed_10thkph ;/* minValue=0 maxValue=10*/  
		 };  
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
		 struct DAPM_mopm_cfg_S {
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
			 struct DAPM_mpab_cfg_S mpab_cfg; 
#endif
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
			 struct DAPM_mpeb_cfg_S mpeb_cfg; 
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
			 struct DAPM_mpef_cfg_S mpef_cfg; 
#endif
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
			 struct DAPM_moaf_cfg_S moaf_cfg; 
#endif
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
			 struct DAPM_moeb_cfg_S moeb_cfg; 
#endif
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
			 struct DAPM_moef_cfg_S moef_cfg; 
#endif
			 struct DAPM_safety_dist_cfg_S safety_dist_cfg; 
			 struct DAPM_mopm_intern_cfg_S mopm_intern_cfg; 
		 }; 
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
		 struct DAPM_mexp_cfg_S {
			 u16 min_dist_to_wall_fwd_mm ;/* minValue=0 maxValue=5000*/  
			 u16 min_dist_to_wall_bwd_mm ;/* minValue=0 maxValue=5000*/  
			 u16 min_wall_length_mm ;/* minValue=500 maxValue=5000*/  
			 u16 wall_delta_angle_neg_u16f ;/* minValue=0 maxValue=16383*/  
			 u16 wall_delta_angle_pos_u16f ;/* minValue=0 maxValue=16383*/  
			 u16 earliest_dist_obj_to_steer_mm ;/* minValue=500 maxValue=10000*/  
			 u16 driving_tube_lat_offset_mm ;/* minValue=0 maxValue=2000*/  
			 u16 vehicle_safety_side_mm ;/* minValue=50 maxValue=2000*/  
			 u16 vehicle_reduced_safety_side_mm ;/* minValue=50 maxValue=2000*/  
			 u16 dist_longi_to_object_mm ;/* minValue=50 maxValue=2000*/  
			 u16 incr_drv_dist_to_steer_mm ;/* minValue=0 maxValue=8000*/  
			 u16 max_wheel_angle_fwd_u16f ;/* minValue=0 maxValue=16383*/  
			 u16 min_straight_dist_opposite_mm ;/* minValue=0 maxValue=8000*/  
			 u16 min_dist_to_wall_on_driver_sid ;/* minValue=0 maxValue=2000*/  
			 u16 drv_dist_to_activate_exp_mm ;/* minValue=0 maxValue=10000*/  
			 u16 max_driven_dist_for_exp_mm ;/* minValue=0 maxValue=30000*/  
			 u8 max_speed_for_exp_10thkph ;/* minValue=0 maxValue=100*/  
			 u16 max_wheel_angle_bwd_u16f ;/* minValue=0 maxValue=16383*/  
			 struct DAPM_sensor_src_filter_S sensor_src_filter; 
			 u16 min_dist_curb_align_fwd_mm ;/* minValue=0 maxValue=5000*/  
			 u16 min_dist_curb_align_bwd_mm ;/* minValue=0 maxValue=5000*/  
			 u16 curb_delta_angle_pos_u16f ;/* minValue=0 maxValue=16383*/  
			 u16 curb_delta_angle_neg_u16f ;/* minValue=0 maxValue=16383*/  
			 u16 veh_side_safety_dist_curb_mm ;/* minValue=0 maxValue=2000*/  
			 struct DAPM_sensor_src_filter_S collision_check_sensor_src_filter; 
			 u8 mirror_folding_dependency ;/* minValue=0 maxValue=1*/  
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
			 u16 dyn_obstacle_hysteresis_mm ;/* minValue=0 maxValue=500*/ 
#endif
		 }; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
		 struct DAPM_thas_cfg_S {
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u16 safety_dist_side_addition_mm ;/* minValue=0 maxValue=1000*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 max_min_det_dist_fw_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 max_min_det_dist_bw_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 offset_min_det_dist_mm ;/* minValue=0 maxValue=3000*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 min_max_det_dist_center_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 min_max_det_dist_intermediary_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 min_max_det_dist_outer_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 bumper_area_center_mm ;/* minValue=0 maxValue=3000*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 bumper_area_intermediary_mm ;/* minValue=0 maxValue=3000*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 si16 min_diff_det_dist_mm ;/* minValue=0 maxValue=32767*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u8 tracking_status ;/* minValue=0 maxValue=2*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 struct DAPM_sensor_src_filter_S sensor_src_filter_free_drv_brk_fwd; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u8 obst_types_to_be_considered ;/* minValue=1 maxValue=7*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u8 dyn_obst_types_for_prediction ;/* minValue=0 maxValue=3*/ 
#endif
			 u8 accept_cam_only_points ;/* minValue=0 maxValue=1*/  
			 u16 max_tracked_velocity_10thkph ;/* minValue=0 maxValue=60*/  
			 u8 pd_size_for_prediction_cm ;/* minValue=0 maxValue=30*/  
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) && (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
			 struct DAPM_sensor_src_filter_S sensor_src_filter_free_drv_dts; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 u8 is_dtc_maintained_after_standstill ;/* minValue=0 maxValue=1*/ 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 struct DAPM_sensor_src_filter_S sensor_src_filter_free_drv_brk_bwd; 
#endif
		 }; 
#endif
		  struct DAPM_colm_intern_cfg_S {
			 u16 safety_dist_front_rear_mm ;/* minValue=0 maxValue=65535*/  
			 u16 safety_dist_side_mm ;/* minValue=0 maxValue=65535*/  
			 u16 safety_distance_mirrors_mm ;/* minValue=0 maxValue=65535*/  
			 u8 use_mirrors ;/* minValue=0 maxValue=1*/  
#if ((F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
			 u8 is_side_braking_enabled ;/* minValue=0 maxValue=1*/ 
#endif
		 };  
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
		 struct DAPM_pflw_cfg_S {
			 u32 max_contour_deviation_mm ;/* minValue=0 maxValue=4294967295*/  
			 si16 stopping_dist_to_object_mm ;/* minValue=-32768 maxValue=32767*/  
			 u32 path_blocked_time_out_ms ;/* minValue=0 maxValue=4294967295*/  
		 }; 
#endif
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
		 struct DAPM_ascp_cfg_S {
			 u8 max_speed_kmh ;/* minValue=0 maxValue=255*/  
			 u8 dist_lat_to_object_steer_resistance_cm ;/* minValue=0 maxValue=255*/  
			 u8 dist_lat_to_object_steer_recommendation_cm ;/* minValue=0 maxValue=255*/  
			 u8 search_area_longitudinal_dist_max_dm ;/* minValue=0 maxValue=255*/  
			 u8 vehicle_turning_radius_min_dm ;/* minValue=0 maxValue=255*/  
			 u8 search_area_interv_longitudinal_dist_max_dm ;/* minValue=40 maxValue=255*/  
		 }; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
		 struct DAPM_colm_cfg_S {
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
			 struct DAPM_mexp_cfg_S mexp_cfg; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 struct DAPM_thas_cfg_S thas_cfg; 
#endif
			 struct DAPM_colm_intern_cfg_S colm_intern_cfg; 
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
			 struct DAPM_pflw_cfg_S pflw_cfg; 
#endif
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
			 struct DAPM_ascp_cfg_S ascp_cfg; 
#endif
		 }; 
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
		 struct DAPM_gmpm_cfg_S {
			 u32 max_dist_to_path_before_replan ;/* minValue=0 maxValue=4294967295*/  
			 u16 max_ang_dev_before_replan ;/* minValue=0 maxValue=65535*/  
			 u16 max_dist_plan_to_path_mm ;/* minValue=0 maxValue=20000*/  
			 u32 max_avoid_length_mm ;/* minValue=0 maxValue=4294967295*/  
			 u16 max_obst_avoid_cont_dev_p4uh_cm ;/* minValue=0 maxValue=300*/  
			 u16 dist_to_strokes_end_obst_avoid ;/* minValue=0 maxValue=150*/  
			 u16 dist_to_obj_close_avoid_cm ;/* minValue=0 maxValue=150*/  
			 u16 traj_max_lat_opt_curve_mm ;/* minValue=0 maxValue=1000*/  
			 u16 max_obst_avoid_cont_dev_bda_cm ;/* minValue=0 maxValue=300*/  
			 struct DAPM_sensor_src_filter_S sensor_src_filter_bda_v2; 
			 struct DAPM_sensor_src_filter_S sensor_src_filter_p4uh; 
			 u16 max_dir_change_ext_dist_mm ;/* minValue=0 maxValue=500*/  
			 u16 max_cont_dev_p2p_mm ;/* minValue=0 maxValue=10000*/  
			 u8 enable_optimization_on_target_path ;/* minValue=0 maxValue=1*/  
			 u8 side_safety_offset_p4uh_cm[3]; /* array */ 
			 u8 side_safety_offset_bda_cm[3]; /* array */ 
			 u16 max_proportional_front_angle_u16f ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
		  struct DAPM_iebm_cfg_S {
			 si16 braking_table_dist_fwd_mm[8]; /* array */ 
			 si16 braking_table_dist_bwd_mm[8]; /* array */ 
			 si16 brake_table_speed_fwd_100thkmh[8]; /* array */ 
			 si16 brake_table_speed_bwd_100thkmh[8]; /* array */ 
			 u16 max_speed_100thkmh ;/* minValue=0 maxValue=3000*/  
			 u16 max_acc_for_pred_brak_mms2 ;/* minValue=0 maxValue=5000*/  
			 u16 time_for_pred_brake_ms ;/* minValue=0 maxValue=1000*/  
			 u16 time_for_prefill_ms ;/* minValue=0 maxValue=1000*/  
			 u16 time_to_warnbrake_ms ;/* minValue=0 maxValue=65535*/  
			 si16 freedrive_braking_table_dist_fwd_mm[8]; /* array */ 
			 si16 freedrive_braking_table_dist_bwd_mm[8]; /* array */ 
			 si16 freedrive_brake_table_speed_fwd_100thkmh[8]; /* array */ 
			 si16 freedrive_brake_table_speed_bwd_100thkmh[8]; /* array */ 
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
			 u8 min_acc_pedal_ratio_perc ;/* minValue=0 maxValue=255*/ 
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
			 si16 min_acc_pedal_vel_ratio_perc_s ;/* minValue=-32768 maxValue=32767*/ 
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
			 si16 max_dtc_gas_pedal_inhibition ;/* minValue=-32768 maxValue=32767*/ 
#endif
			 u16 system_latency_ms ;/* minValue=0 maxValue=2000*/  
			 u16 target_offset_mm ;/* minValue=0 maxValue=1000*/  
			 u16 target_veh_deceleration_mm_s2 ;/* minValue=0 maxValue=10000*/  
			 u8 ignore_late_braking ;/* minValue=0 maxValue=1*/  
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
			 u16 braking_comfort_abs_j_max_mm_s3 ;/* minValue=0 maxValue=5000*/ 
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
			 u16 braking_comfort_abs_a_max_mm_s2 ;/* minValue=0 maxValue=10000*/ 
#endif
		 };  
		  struct DAPM_tanm_master_cfg_S {
			 u16 v_lim_trailer_assist_10th_kph ;/* minValue=10 maxValue=100*/  
			 u16 v_max_trailer_cal_10th_kph ;/* minValue=100 maxValue=500*/  
			 u8 hitch_angle_safety_factor ;/* minValue=50 maxValue=99*/  
			 u8 suspend_est_abs_fwa_rate_degrees_s ;/* minValue=10 maxValue=60*/  
			 u8 hitch_angle_max_hmi ;/* minValue=30 maxValue=90*/  
			 u8 hitch_angle_abort_factor ;/* minValue=50 maxValue=100*/  
			 u16 target_ang_margin_to_rev_ang_u16f ;/* minValue=0 maxValue=65535*/  
			 u8 hitch_angle_direct_act_max_deg ;/* minValue=0 maxValue=50*/  
		 };  
		  struct DAPM_hest_cfg_S {
			 u16 init_trailer_eff_wheelbase_mm ;/* minValue=500 maxValue=2000*/  
		 };  
		  struct DAPM_TANM_cfg_S {
			 struct DAPM_tanm_master_cfg_S tanm_master_cfg; 
			 struct DAPM_hest_cfg_S hest_cfg; 
		 };  
#if (F_DAS_BSD_1 == F_DAS_ON)
		 struct DAPM_bsde_cfg_S {
			 u8 dsfe_tmpl_reserved ;/* minValue=0 maxValue=255*/  
#if (F_DAS_BLIND_SPOT_DET_1 == F_DAS_ON)
			 u16 stagnation_delay_ms ;/* minValue=0 maxValue=5000*/ 
#endif
		 }; 
#endif
#if (F_DAS_BSD_1 == F_DAS_ON)
		 struct DAPM_dsfm_cfg_S {
#if (F_DAS_BSD_1 == F_DAS_ON)
			 struct DAPM_bsde_cfg_S bsde_cfg; 
#endif
		 }; 
#endif
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
		 struct DAPM_colt_cfg_S {
			 u16 max_decel_full_brake_fwd_cmps2 ;/* minValue=500 maxValue=1200*/  
			 u16 max_decel_full_brake_bwd_cmps2 ;/* minValue=500 maxValue=1200*/  
			 u8 vaeb_enabled ;/* minValue=0 maxValue=1*/  
		 }; 
#endif
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
		 struct DAPM_ebpl_cfg_S {
			 u16 ttc_incr_processing_delay_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw1_late_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw1_std_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw1_early_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw2_late_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw2_std_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_fcw2_early_ms ;/* minValue=0 maxValue=65535*/  
			 u16 lin_safety_margin_host_speed_start_cmps ;/* minValue=0 maxValue=65535*/  
			 u16 lin_safety_margin_host_speed_end_cmps ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_incr_proc_delay_bwd_ms ;/* minValue=0 maxValue=65535*/  
			 u16 partial_brake_decel_cmps2 ;/* minValue=0 maxValue=65535*/  
			 u8 safety_margin_hs_cm ;/* minValue=0 maxValue=255*/  
			 u8 safety_margin_ls_cm ;/* minValue=0 maxValue=255*/  
			 u8 safety_margin_backward_cm ;/* minValue=0 maxValue=255*/  
			 u8 brake_decel_jerk_dmps3 ;/* minValue=0 maxValue=255*/  
			 u8 max_braking_for_radar_only_target ;/* minValue=0 maxValue=4*/  
		 }; 
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
		 struct DAPM_rcwm_cfg_S {
			 u16 ttc_lvl1_thrs_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_lvl2_thrs_ms ;/* minValue=0 maxValue=65535*/  
			 u16 rel_vel_max_lvl1_thrs_ttc_trans_cmps ;/* minValue=0 maxValue=65535*/  
			 u16 rel_vel_min_lvl1_thrs_ttc_trans_cmps ;/* minValue=0 maxValue=65535*/  
			 u16 rel_vel_cutoff_lvl2_thrs_ttc_trans_cmps ;/* minValue=0 maxValue=65535*/  
		 }; 
#endif
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
		 struct DAPM_fcta_cfg_S {
			 u16 ttc_info_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_warn_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 target_delta_orient_valid_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 info_zone_start_dist_cm ;/* minValue=200 maxValue=1000*/  
			 u16 info_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 info_zone_tte_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 info_zone_tte_mid_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 info_zone_tte_high_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn_zone_start_dist_cm ;/* minValue=50 maxValue=1000*/  
			 u16 warn_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn_zone_tte_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn_zone_tte_mid_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn_zone_tte_high_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn2_zone_start_dist_cm ;/* minValue=0 maxValue=1000*/  
			 u16 warn2_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn2_zone_sens_levels_tte_low_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn2_zone_sens_levels_tte_mid_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn2_zone_sens_levels_tte_high_ms ;/* minValue=0 maxValue=5000*/  
			 u8 activation_speed_min_kph ;/* minValue=1 maxValue=50*/  
			 u8 activation_speed_max_kph ;/* minValue=1 maxValue=50*/  
			 u8 distance_behind_bumper_cm ;/* minValue=0 maxValue=200*/  
			 u8 target_speed_max_kph ;/* minValue=5 maxValue=255*/  
			 u8 pd_speed_min_kph ;/* minValue=1 maxValue=255*/  
			 u8 cta_tolerance_angle_deg ;/* minValue=5 maxValue=50*/  
		 }; 
#endif
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
		 struct DAPM_rcta_cfg_S {
			 u16 ttc_info_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_warn_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 target_delta_orient_valid_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_action_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 info_zone_start_dist_cm ;/* minValue=200 maxValue=1000*/  
			 u16 info_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 info_zone_tte_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn_zone_start_dist_cm ;/* minValue=50 maxValue=1000*/  
			 u16 warn_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn_zone_tte_ms ;/* minValue=1000 maxValue=5000*/  
			 u16 warn2_zone_start_dist_cm ;/* minValue=0 maxValue=1000*/  
			 u16 warn2_zone_size_time_ms ;/* minValue=0 maxValue=5000*/  
			 u16 warn2_zone_tte_ms ;/* minValue=0 maxValue=5000*/  
			 u8 activation_speed_kph ;/* minValue=1 maxValue=50*/  
			 u8 target_speed_max_kph ;/* minValue=5 maxValue=255*/  
			 u8 distance_behind_bumper_cm ;/* minValue=0 maxValue=200*/  
			 u8 pd_speed_min_kph ;/* minValue=1 maxValue=255*/  
			 u8 cta_tolerance_angle_deg ;/* minValue=5 maxValue=50*/  
		 }; 
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
		 struct DAPM_cvw_cfg_S {
			 u16 ttc_warn_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 ttc_city_warn_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 cvw_min_curve_radius_cm ;/* minValue=5000 maxValue=65535*/  
		 }; 
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
		 struct DAPM_dows_cfg_S {
			 u16 ttc_warn_alert_ms ;/* minValue=0 maxValue=65535*/  
			 u16 target_delta_orient_valid_u16f ;/* minValue=0 maxValue=65535*/  
			 u16 min_pd_speed_act_cmps ;/* minValue=0 maxValue=2000*/  
			 u16 target_max_valid_speed_cmps ;/* minValue=0 maxValue=5555*/  
			 u16 warnzone_max_lat_range_cm ;/* minValue=0 maxValue=500*/  
			 u16 warnzone_max_rear_range_cm ;/* minValue=0 maxValue=10000*/  
			 u16 collisionzone_front_limit_cm ;/* minValue=0 maxValue=1000*/  
			 u16 max_hyst_lat_range_cm ;/* minValue=0 maxValue=1000*/  
			 u16 ttc_lvl2_alert_ms ;/* minValue=2300 maxValue=65535*/  
			 si16 min_speed_act_cmps ;/* minValue=0 maxValue=2000*/  
		 }; 
#endif
		  struct DAPM_bsd_cfg_S {
			 u16 dist_eyellipse_to_rear_axle_cm ;/* minValue=0 maxValue=500*/  
			 u16 warn_zone_lat_max_range_cm ;/* minValue=0 maxValue=600*/  
			 u16 warn_zone_lat_max_hyst_range_cm ;/* minValue=0 maxValue=500*/  
			 u16 min_target_speed_cmps ;/* minValue=0 maxValue=555*/  
			 u16 bsd_min_curve_radius_cm ;/* minValue=5000 maxValue=65535*/  
			 u8 warn_zone_long_min_hyst_range_cm ;/* minValue=0 maxValue=255*/  
			 u8 warn_zone_lat_min_hyst_range_cm ;/* minValue=0 maxValue=255*/  
			 u8 warn_zone_long_max_hyst_range_cm ;/* minValue=0 maxValue=255*/  
			 u16 rel_vel_threshold_sys_overtake_cmps ;/* minValue=138 maxValue=1111*/  
		 };  
		  struct DAPM_mois_cfg_S {
			 u16 ttc_warning_2_ms ;/* minValue=1400 maxValue=3400*/  
			 u16 ttc_warning_1_ms ;/* minValue=1400 maxValue=3400*/  
			 u16 moving_off_zone_x_max_cm ;/* minValue=370 maxValue=420*/  
			 u16 mois_zone_lowspeed_length_cm ;/* minValue=290 maxValue=340*/  
			 u8 moving_off_zone_dl_cm ;/* minValue=50 maxValue=100*/  
		 };  
		  struct DAPM_bsis_cfg_S {
			 u16 ttc_cross_3_ms ;/* minValue=1400 maxValue=3400*/  
			 u16 ttc_cross_4_ms ;/* minValue=1400 maxValue=2100*/  
			 u16 ttc_warning_1_ms ;/* minValue=1400 maxValue=2100*/  
			 u16 ttc_warning_2_ms ;/* minValue=1400 maxValue=3400*/  
			 u16 zone_1_start_delta_dist_cm ;/* minValue=0 maxValue=65535*/  
			 u16 zone_1_end_delta_dist_cm ;/* minValue=0 maxValue=800*/  
			 u8 zone_2_x_min_cm ;/* minValue=65 maxValue=110*/  
			 u8 zone_2_x_max_cm ;/* minValue=65 maxValue=110*/  
			 u16 zone1_width_mm ;/* minValue=2100 maxValue=3600*/  
			 u16 zone3_width_mm ;/* minValue=2100 maxValue=3600*/  
			 u16 zone1_dl_mm ;/* minValue=250 maxValue=1000*/  
			 u16 zone3_dl_mm ;/* minValue=250 maxValue=1000*/  
			 u16 v_ego_min_kmh ;/* minValue=0 maxValue=0*/  
			 u16 v_ego_max_kmh ;/* minValue=0 maxValue=100*/  
			 u16 v_target_min_kmh ;/* minValue=2 maxValue=5*/  
			 u16 v_target_max_kmh ;/* minValue=20 maxValue=25*/  
			 u8 vehicle_category ;/* minValue=0 maxValue=5*/  
			 u16 zone1_x_min_cm ;/* minValue=500 maxValue=3500*/  
			 u16 zone1_x_max_cm ;/* minValue=700 maxValue=800*/  
		 };  
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
		 struct DAPM_cafm_cfg_S {
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
			 struct DAPM_colt_cfg_S colt_cfg; 
#endif
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
			 struct DAPM_ebpl_cfg_S ebpl_cfg; 
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
			 struct DAPM_rcwm_cfg_S rcwm_cfg; 
#endif
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
			 struct DAPM_fcta_cfg_S fcta_cfg; 
#endif
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
			 struct DAPM_rcta_cfg_S rcta_cfg; 
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
			 struct DAPM_cvw_cfg_S cvw_cfg; 
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
			 struct DAPM_dows_cfg_S dows_cfg; 
#endif
			 struct DAPM_bsd_cfg_S bsd_cfg; 
			 struct DAPM_mois_cfg_S mois_cfg; 
			 struct DAPM_bsis_cfg_S bsis_cfg; 
		 }; 
#endif
		  struct DAPM_config_S {
			 struct DAPM_dapm_cfg_S dapm_cfg; 
#if (F_DAS_SECTOR_1 == F_DAS_ON)
			 struct DAPM_vdim_cfg_S vdim_cfg; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
			 struct DAPM_ulfm_cfg_S ulfm_cfg; 
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
			 struct DAPM_ulsm_cfg_S ulsm_cfg; 
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
			 struct DAPM_objm_cfg_S objm_cfg; 
#endif
			 struct DAPM_odom_cfg_S odom_cfg; 
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
			 struct DAPM_film_cfg_S film_cfg; 
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
			 struct DAPM_vctm_cfg_S vctm_cfg; 
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
			 struct DAPM_mopm_cfg_S mopm_cfg; 
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
			 struct DAPM_colm_cfg_S colm_cfg; 
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
			 struct DAPM_gmpm_cfg_S gmpm_cfg; 
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
			 struct DAPM_iebm_cfg_S iebm_cfg; 
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
			 struct DAPM_TANM_cfg_S tanm_cfg; 
#endif
#if (F_DAS_BSD_1 == F_DAS_ON)
			 struct DAPM_dsfm_cfg_S dsfm_cfg; 
#endif
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
			 struct DAPM_cafm_cfg_S cafm_cfg; 
#endif
		 };  
#endif
