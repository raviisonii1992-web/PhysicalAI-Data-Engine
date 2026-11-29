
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
#include "dapm_cfg.h"
#include "spoc_jsn_hlp.h"
#include "json_enc_cfgd.h"

/*KEY: DAPM_vehicle_cfg_S*/
void JSON_EncDAPM_vehicle_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_vehicle_cfg_S* p_dapm_vehicle_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"fw_ang_velocity_standstill\"", 26 + 2,
                                p_dapm_vehicle_cfg->fw_ang_velocity_standstill );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"fw_ang_velocity_driving\"", 23 + 2,
                                p_dapm_vehicle_cfg->fw_ang_velocity_driving );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"fw_ang_acceleration_standstill\"", 30 + 2,
                                p_dapm_vehicle_cfg->fw_ang_acceleration_standstill );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"fw_ang_acceleration_driving\"", 27 + 2,
                                p_dapm_vehicle_cfg->fw_ang_acceleration_driving );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"bw_ang_velocity\"", 15 + 2,
                                p_dapm_vehicle_cfg->bw_ang_velocity );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"bw_ang_acceleration\"", 19 + 2,
                                p_dapm_vehicle_cfg->bw_ang_acceleration );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"length_mm\"", 9 + 2,
                               p_dapm_vehicle_cfg->length_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"width_mm\"", 8 + 2,
                               p_dapm_vehicle_cfg->width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wheel_base_mm\"", 13 + 2,
                               p_dapm_vehicle_cfg->wheel_base_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"track_width_rear_mm\"", 19 + 2,
                               p_dapm_vehicle_cfg->track_width_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_axle_to_front_mm\"", 22 + 2,
                               p_dapm_vehicle_cfg->front_axle_to_front_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outline_dist_front_x_mm\"", 23 + 2,
                               p_dapm_vehicle_cfg->outline_dist_front_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outline_dist_front_y_mm\"", 23 + 2,
                               p_dapm_vehicle_cfg->outline_dist_front_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outline_dist_rear_x_mm\"", 22 + 2,
                               p_dapm_vehicle_cfg->outline_dist_rear_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outline_dist_rear_y_mm\"", 22 + 2,
                               p_dapm_vehicle_cfg->outline_dist_rear_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_front_u16f\"", 26 + 2,
                               p_dapm_vehicle_cfg->max_wheel_angle_front_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_rear_u16f\"", 25 + 2,
                               p_dapm_vehicle_cfg->max_wheel_angle_rear_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"default_wheel_circ_front_mm\"", 27 + 2,
                               p_dapm_vehicle_cfg->default_wheel_circ_front_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"default_wheel_circ_rear_mm\"", 26 + 2,
                               p_dapm_vehicle_cfg->default_wheel_circ_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mirror_base_pt_x_mm\"", 19 + 2,
                               p_dapm_vehicle_cfg->mirror_base_pt_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mirror_size_x_mm\"", 16 + 2,
                               p_dapm_vehicle_cfg->mirror_size_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mirror_size_y_mm\"", 16 + 2,
                               p_dapm_vehicle_cfg->mirror_size_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_contour_angle_rear_u16f\"", 31 + 2,
                               p_dapm_vehicle_cfg->vehicle_contour_angle_rear_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"driver_side\"", 11 + 2,
                              p_dapm_vehicle_cfg->driver_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_side_corner_dist_x_mm\"", 27 + 2,
                               p_dapm_vehicle_cfg->front_side_corner_dist_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_bumper_corner_dist_y_mm\"", 29 + 2,
                               p_dapm_vehicle_cfg->front_bumper_corner_dist_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_side_corner_dist_x_mm\"", 26 + 2,
                               p_dapm_vehicle_cfg->rear_side_corner_dist_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_bumper_corner_dist_y_mm\"", 28 + 2,
                               p_dapm_vehicle_cfg->rear_bumper_corner_dist_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_out_part_mid_point_y_mm\"", 28 + 2,
                               p_dapm_vehicle_cfg->rear_out_part_mid_point_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_out_part_size_y_mm\"", 23 + 2,
                               p_dapm_vehicle_cfg->rear_out_part_size_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_out_part_size_x_mm\"", 23 + 2,
                               p_dapm_vehicle_cfg->rear_out_part_size_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tire_width_mm\"", 13 + 2,
                               p_dapm_vehicle_cfg->tire_width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_pillar_b_to_rear_axle_cm\"", 29 + 2,
                               p_dapm_vehicle_cfg->dist_pillar_b_to_rear_axle_cm );
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"height_cabin_mm\"", 15 + 2,
                               p_dapm_vehicle_cfg->height_cabin_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"height_trunk_mm\"", 15 + 2,
                               p_dapm_vehicle_cfg->height_trunk_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rear_axle_to_bonnet_mm\"", 22 + 2,
                                p_dapm_vehicle_cfg->rear_axle_to_bonnet_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rear_axle_to_trunk_mm\"", 21 + 2,
                                p_dapm_vehicle_cfg->rear_axle_to_trunk_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"height_bonnet_mm\"", 16 + 2,
                               p_dapm_vehicle_cfg->height_bonnet_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rear_axle_to_cabin_front_mm\"", 27 + 2,
                                p_dapm_vehicle_cfg->rear_axle_to_cabin_front_mm );
#endif
#if ((F_DAS_MAP_STA_NFORM_2 == F_DAS_ON) && ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rear_axle_to_cabin_rear_mm\"", 26 + 2,
                                p_dapm_vehicle_cfg->rear_axle_to_cabin_rear_mm );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_num_sectors_S*/
void JSON_EncDAPM_num_sectors_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_num_sectors_S* p_dapm_num_sectors )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sectors_front\"", 17 + 2,
                              p_dapm_num_sectors->num_sectors_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sectors_rear\"", 16 + 2,
                              p_dapm_num_sectors->num_sectors_rear );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sectors_side\"", 16 + 2,
                              p_dapm_num_sectors->num_sectors_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved\"", 8 + 2,
                              p_dapm_num_sectors->reserved );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_us_num_sensors_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void JSON_EncDAPM_us_num_sensors_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_us_num_sensors_S* p_dapm_us_num_sensors )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sensors_front\"", 17 + 2,
                              p_dapm_us_num_sensors->num_sensors_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sensors_rear\"", 16 + 2,
                              p_dapm_us_num_sensors->num_sensors_rear );
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sensors_door\"", 16 + 2,
                              p_dapm_us_num_sensors->num_sensors_door );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_us_sensor_S*/
void JSON_EncDAPM_us_sensor_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct DAPM_us_sensor_S* p_dapm_us_sensor )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_x_mm\"", 11 + 2,
                                p_dapm_us_sensor->pose_p_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_y_mm\"", 11 + 2,
                                p_dapm_us_sensor->pose_p_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_u16f\"", 8 + 2,
                               p_dapm_us_sensor->ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"height_cm\"", 9 + 2,
                              p_dapm_us_sensor->height_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"type\"", 4 + 2,
                              p_dapm_us_sensor->type );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_gamma_u16f\"", 14 + 2,
                               p_dapm_us_sensor->ang_gamma_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_beta_u16f\"", 13 + 2,
                               p_dapm_us_sensor->ang_beta_u16f );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_us_sensor_cfg_S*/
#if (F_DAS_ULS_1 == F_DAS_ON)
void JSON_EncDAPM_us_sensor_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_us_sensor_cfg_S* p_dapm_us_sensor_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sensor_cfg\"", 10 + 2);

        for(i=0; i < 4; i++)
        {
            JSON_EncDAPM_us_sensor_S( p, p_fill_info, (i != 0),
                                      &p_dapm_us_sensor_cfg->sensor_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULS_1 == F_DAS_ON) */

/*KEY: DAPM_distances_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_distances_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_distances_cfg_S* p_dapm_distances_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rss\"", 8 + 2,
                              p_dapm_distances_cfg->dist_rss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rso\"", 8 + 2,
                              p_dapm_distances_cfg->dist_rso );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rio\"", 8 + 2,
                              p_dapm_distances_cfg->dist_rio );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rii\"", 8 + 2,
                              p_dapm_distances_cfg->dist_rii );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fss\"", 8 + 2,
                              p_dapm_distances_cfg->dist_fss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fso\"", 8 + 2,
                              p_dapm_distances_cfg->dist_fso );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fio\"", 8 + 2,
                              p_dapm_distances_cfg->dist_fio );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fii\"", 8 + 2,
                              p_dapm_distances_cfg->dist_fii );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_sensor_src_filter_S*/
void JSON_EncDAPM_sensor_src_filter_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DAPM_sensor_src_filter_S* p_dapm_sensor_src_filter )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sources\"", 11 + 2,
                              p_dapm_sensor_src_filter->min_sources );
#if (F_DAS_MAP_STA_ULS_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_uls_relevant\"", 15 + 2,
                              p_dapm_sensor_src_filter->is_uls_relevant );
#endif
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_cam_3dod_relevant\"", 20 + 2,
                              p_dapm_sensor_src_filter->is_cam_3dod_relevant );
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_cam_pd_relevant\"", 18 + 2,
                              p_dapm_sensor_src_filter->is_cam_pd_relevant );
#endif
#if (F_DAS_MAP_STA_RADAR_FEAT_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_radar_relevant\"", 17 + 2,
                              p_dapm_sensor_src_filter->is_radar_relevant );
#endif
#if (F_DAS_MAP_STA_LIDAR_FEAT_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_scala_relevant\"", 17 + 2,
                              p_dapm_sensor_src_filter->is_scala_relevant );
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_cam_cnn_curb_relevant\"", 24 + 2,
                              p_dapm_sensor_src_filter->is_cam_cnn_curb_relevant );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_conf_uls_fusion\"", 19 + 2,
                              p_dapm_sensor_src_filter->min_conf_uls_fusion );
#if (F_DAS_MAP_STA_NFORM_1  == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_conf_cam_static\"", 19 + 2,
                              p_dapm_sensor_src_filter->min_conf_cam_static );
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_conf_cam_dyn\"", 16 + 2,
                              p_dapm_sensor_src_filter->min_conf_cam_dyn );
#endif
#if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_conf_cam_pd\"", 15 + 2,
                              p_dapm_sensor_src_filter->min_conf_cam_pd );
#endif
#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_confidence_cam_cnn_curbs\"", 28 + 2,
                              p_dapm_sensor_src_filter->min_confidence_cam_cnn_curbs );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_reserved_S*/
void JSON_EncDAPM_reserved_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_reserved_S* p_dapm_reserved )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_1\"", 6 + 2,
                                p_dapm_reserved->si16_1 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_2\"", 6 + 2,
                                p_dapm_reserved->si16_2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_3\"", 6 + 2,
                                p_dapm_reserved->si16_3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_4\"", 6 + 2,
                                p_dapm_reserved->si16_4 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_5\"", 6 + 2,
                                p_dapm_reserved->si16_5 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_6\"", 6 + 2,
                                p_dapm_reserved->si16_6 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_7\"", 6 + 2,
                                p_dapm_reserved->si16_7 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_8\"", 6 + 2,
                                p_dapm_reserved->si16_8 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_9\"", 6 + 2,
                                p_dapm_reserved->si16_9 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"si16_10\"", 7 + 2,
                                p_dapm_reserved->si16_10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_1\"", 5 + 2,
                               p_dapm_reserved->u16_1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_2\"", 5 + 2,
                               p_dapm_reserved->u16_2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_3\"", 5 + 2,
                               p_dapm_reserved->u16_3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_4\"", 5 + 2,
                               p_dapm_reserved->u16_4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_5\"", 5 + 2,
                               p_dapm_reserved->u16_5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_6\"", 5 + 2,
                               p_dapm_reserved->u16_6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_7\"", 5 + 2,
                               p_dapm_reserved->u16_7 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_8\"", 5 + 2,
                               p_dapm_reserved->u16_8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_9\"", 5 + 2,
                               p_dapm_reserved->u16_9 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"u16_10\"", 6 + 2,
                               p_dapm_reserved->u16_10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"u8_1\"", 4 + 2,
                              p_dapm_reserved->u8_1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"u8_2\"", 4 + 2,
                              p_dapm_reserved->u8_2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"u8_3\"", 4 + 2,
                              p_dapm_reserved->u8_3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"u8_4\"", 4 + 2,
                              p_dapm_reserved->u8_4 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_1\"", 19 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_reserved->sensor_src_filter_1 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_2\"", 19 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_reserved->sensor_src_filter_2 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_3\"", 19 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_reserved->sensor_src_filter_3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"temp_buffer\"", 11 + 2,
                                   &p_dapm_reserved->temp_buffer[0],
                                   30 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_path_follow_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void JSON_EncDAPM_path_follow_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_path_follow_cfg_S* p_dapm_path_follow_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_rec_speed_p4uhome_kph\"", 25 + 2,
                              p_dapm_path_follow_cfg->max_rec_speed_p4uhome_kph );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bda_max_rec_speed_kph\"", 21 + 2,
                              p_dapm_path_follow_cfg->bda_max_rec_speed_kph );
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"p4u_home_rec_direction\"", 22 + 2,
                               p_dapm_path_follow_cfg->p4u_home_rec_direction );
#endif

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"bda_rec_direction\"", 17 + 2,
                               p_dapm_path_follow_cfg->bda_rec_direction );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bda_deletion_max_ang_dev_u16f\"", 29 + 2,
                               p_dapm_path_follow_cfg->bda_deletion_max_ang_dev_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bda_deletion_max_lat_dev_mm\"", 27 + 2,
                               p_dapm_path_follow_cfg->bda_deletion_max_lat_dev_mm );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_bda_v1\"", 24 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_path_follow_cfg->sensor_src_filter_bda_v1 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_bda_v2\"", 24 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_path_follow_cfg->sensor_src_filter_bda_v2 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_p4uh\"", 22 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_path_follow_cfg->sensor_src_filter_p4uh );
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"p4uh_dist_to_target_Trigger_regular_finish_cm\"", 45 + 2,
                               p_dapm_path_follow_cfg->p4uh_dist_to_target_Trigger_regular_finish_cm );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bda_dist_to_target_Trigger_regular_finish_cm\"", 44 + 2,
                               p_dapm_path_follow_cfg->bda_dist_to_target_Trigger_regular_finish_cm );
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"p4uh_angle_to_target_Trigger_regular_finish\"", 43 + 2,
                              p_dapm_path_follow_cfg->p4uh_angle_to_target_Trigger_regular_finish );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bda_angle_to_target_Trigger_regular_finish\"", 42 + 2,
                              p_dapm_path_follow_cfg->bda_angle_to_target_Trigger_regular_finish );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bda_deletion_extd_max_lat_dev_mm\"", 32 + 2,
                               p_dapm_path_follow_cfg->bda_deletion_extd_max_lat_dev_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bda_deletion_extd_max_ang_dev_u16f\"", 34 + 2,
                               p_dapm_path_follow_cfg->bda_deletion_extd_max_ang_dev_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_driving_offer_speed_tp4u_10thkph\"", 36 + 2,
                              p_dapm_path_follow_cfg->max_driving_offer_speed_tp4u_10thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_path_offer_mode_tp4u\"", 27 + 2,
                              p_dapm_path_follow_cfg->enable_path_offer_mode_tp4u );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_sensor_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_sensor_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_ddp_sensor_S* p_dapm_ddp_sensor )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_x_mm\"", 11 + 2,
                                p_dapm_ddp_sensor->pose_p_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_y_mm\"", 11 + 2,
                                p_dapm_ddp_sensor->pose_p_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_u16f\"", 8 + 2,
                               p_dapm_ddp_sensor->ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"height_cm\"", 9 + 2,
                              p_dapm_ddp_sensor->height_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"type\"", 4 + 2,
                              p_dapm_ddp_sensor->type );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mount_type\"", 10 + 2,
                              p_dapm_ddp_sensor->mount_type );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_door_hinge_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_door_hinge_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_ddp_door_hinge_S* p_dapm_ddp_door_hinge )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_hinge_p_x_mm\"", 17 + 2,
                                p_dapm_ddp_door_hinge->door_hinge_p_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_hinge_p_y_mm\"", 17 + 2,
                                p_dapm_ddp_door_hinge->door_hinge_p_y_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: DAPM_ddp_distances_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_ddp_distances_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DAPM_ddp_distances_cfg_S* p_dapm_ddp_distances_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rdsm\"", 9 + 2,
                              p_dapm_ddp_distances_cfg->dist_rdsm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rdmi\"", 9 + 2,
                              p_dapm_ddp_distances_cfg->dist_rdmi );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rdif\"", 9 + 2,
                              p_dapm_ddp_distances_cfg->dist_rdif );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fdsm\"", 9 + 2,
                              p_dapm_ddp_distances_cfg->dist_fdsm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fdmi\"", 9 + 2,
                              p_dapm_ddp_distances_cfg->dist_fdmi );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Config_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))
void JSON_EncUSV_Config_S( u8 *p,
                           struct SPOC_jsn_help_info_S* p_fill_info,
                           const bool_T is_array_but_not_first_member,
                           const struct USV_Config_S* p_usv_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"usv_gnd_cfg_bytearray\"", 21 + 2,
                                   &p_usv_config->usv_gnd_cfg_bytearray[0],
                                   1500 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)) */

/*KEY: DAPM_door_sensor_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_door_sensor_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_door_sensor_S* p_dapm_door_sensor )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_x_mm\"", 11 + 2,
                                p_dapm_door_sensor->pose_p_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pose_p_y_mm\"", 11 + 2,
                                p_dapm_door_sensor->pose_p_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_u16f\"", 8 + 2,
                               p_dapm_door_sensor->ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"height_cm\"", 9 + 2,
                              p_dapm_door_sensor->height_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"type\"", 4 + 2,
                              p_dapm_door_sensor->type );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mount_type\"", 10 + 2,
                              p_dapm_door_sensor->mount_type );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_us_sensor_door_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_us_sensor_door_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_us_sensor_door_cfg_S* p_dapm_us_sensor_door_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sensor_left_cfg\"", 15 + 2);

        for(i=0; i < 6; i++)
        {
            JSON_EncDAPM_door_sensor_S( p, p_fill_info, (i != 0),
                                        &p_dapm_us_sensor_door_cfg->sensor_left_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: USV_door_Config_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncUSV_door_Config_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct USV_door_Config_S* p_usv_door_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"usv_door_gnd_cfg_bytearray\"", 26 + 2,
                                   &p_usv_door_config->usv_door_gnd_cfg_bytearray[0],
                                   1500 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_door_distances_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))
void JSON_EncDAPM_door_distances_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_door_distances_cfg_S* p_dapm_door_distances_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_Rrear\"", 10 + 2,
                              p_dapm_door_distances_cfg->dist_Rrear );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rerm\"", 9 + 2,
                              p_dapm_door_distances_cfg->dist_rerm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rmrc\"", 9 + 2,
                              p_dapm_door_distances_cfg->dist_rmrc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_rcfc\"", 9 + 2,
                              p_dapm_door_distances_cfg->dist_rcfc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fcfm\"", 9 + 2,
                              p_dapm_door_distances_cfg->dist_fcfm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_fmfe\"", 9 + 2,
                              p_dapm_door_distances_cfg->dist_fmfe );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_Ffront\"", 11 + 2,
                              p_dapm_door_distances_cfg->dist_Ffront );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6)) */

/*KEY: DAPM_sens_mapping_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))
void JSON_EncDAPM_sens_mapping_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_sens_mapping_S* p_dapm_sens_mapping )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_sens_map\"", 14 + 2,
                                   &p_dapm_sens_mapping->front_sens_map[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_sens_map\"", 13 + 2,
                                   &p_dapm_sens_mapping->rear_sens_map[0],
                                   6 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON)) */

/*KEY: DAPM_door_cfg_S*/
#if (F_DAS_DDP_1 == F_DAS_ON)
void JSON_EncDAPM_door_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_door_cfg_S* p_dapm_door_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_R_x\"", 15 + 2,
                                p_dapm_door_cfg->door_fr_lft_R_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_R_y\"", 15 + 2,
                                p_dapm_door_cfg->door_fr_lft_R_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_C_x\"", 15 + 2,
                                p_dapm_door_cfg->door_fr_lft_C_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_C_y\"", 15 + 2,
                                p_dapm_door_cfg->door_fr_lft_C_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_RO_x\"", 16 + 2,
                                p_dapm_door_cfg->door_fr_lft_RO_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_fr_lft_RO_y\"", 16 + 2,
                                p_dapm_door_cfg->door_fr_lft_RO_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_R_x\"", 15 + 2,
                                p_dapm_door_cfg->door_re_lft_R_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_R_y\"", 15 + 2,
                                p_dapm_door_cfg->door_re_lft_R_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_C_x\"", 15 + 2,
                                p_dapm_door_cfg->door_re_lft_C_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_C_y\"", 15 + 2,
                                p_dapm_door_cfg->door_re_lft_C_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_RO_x\"", 16 + 2,
                                p_dapm_door_cfg->door_re_lft_RO_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"door_re_lft_RO_y\"", 16 + 2,
                                p_dapm_door_cfg->door_re_lft_RO_y );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"search_box_tolerance_mm\"", 23 + 2,
                                p_dapm_door_cfg->search_box_tolerance_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obstacle_door_safe_mm\"", 21 + 2,
                               p_dapm_door_cfg->obstacle_door_safe_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"door_length_safe_mm\"", 19 + 2,
                               p_dapm_door_cfg->door_length_safe_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_door_opening_ang_degrees\"", 28 + 2,
                               p_dapm_door_cfg->max_door_opening_ang_degrees );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_doors\"", 9 + 2,
                              p_dapm_door_cfg->num_doors );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obstacle_time_hysteresis_ms\"", 27 + 2,
                               p_dapm_door_cfg->obstacle_time_hysteresis_ms );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_DDP_1 == F_DAS_ON) */

/*KEY: USV_Bsd_Config_S*/
void JSON_EncUSV_Bsd_Config_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct USV_Bsd_Config_S* p_usv_bsd_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"usv_bsd_gnd_cfg_bytearray\"", 25 + 2,
                                   &p_usv_bsd_config->usv_bsd_gnd_cfg_bytearray[0],
                                   400 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_dapm_cfg_S*/
void JSON_EncDAPM_dapm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dapm_cfg_S* p_dapm_dapm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vehicle_cfg\"", 11 + 2);

    JSON_EncDAPM_vehicle_cfg_S( p, p_fill_info, FALSE,
                                &p_dapm_dapm_cfg->vehicle_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"num_sectors\"", 11 + 2);

    JSON_EncDAPM_num_sectors_S( p, p_fill_info, FALSE,
                                &p_dapm_dapm_cfg->num_sectors );
#if (F_DAS_ULS_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"us_num_sensors\"", 14 + 2);

    JSON_EncDAPM_us_num_sensors_S( p, p_fill_info, FALSE,
                                   &p_dapm_dapm_cfg->us_num_sensors );
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sensor_group_cfg\"", 16 + 2);

        for(i=0; i < 2; i++)
        {
            JSON_EncDAPM_us_sensor_cfg_S( p, p_fill_info, (i != 0),
                                          &p_dapm_dapm_cfg->sensor_group_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"distances_cfg\"", 13 + 2);

    JSON_EncDAPM_distances_cfg_S( p, p_fill_info, FALSE,
                                  &p_dapm_dapm_cfg->distances_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"reserved\"", 8 + 2);

    JSON_EncDAPM_reserved_S( p, p_fill_info, FALSE,
                             &p_dapm_dapm_cfg->reserved );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"wheel_ang_front_fw_tbl_u16f\"", 27 + 2,
                                    &p_dapm_dapm_cfg->wheel_ang_front_fw_tbl_u16f[0],
                                    16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"wheel_ang_front_bw_tbl_u16f\"", 27 + 2,
                                    &p_dapm_dapm_cfg->wheel_ang_front_bw_tbl_u16f[0],
                                    16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"steer_in_out_front_tbl\"", 22 + 2,
                                     &p_dapm_dapm_cfg->steer_in_out_front_tbl[0],
                                     16 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"clear_dist_mm\"", 13 + 2,
                               p_dapm_dapm_cfg->clear_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"errt_error_level_thresh\"", 23 + 2,
                              p_dapm_dapm_cfg->errt_error_level_thresh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_against_gear_cm\"", 24 + 2,
                              p_dapm_dapm_cfg->max_dist_against_gear_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dr_dist_at_act_cm\"", 21 + 2,
                              p_dapm_dapm_cfg->max_dr_dist_at_act_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bumper_hitch_distance_cm\"", 24 + 2,
                              p_dapm_dapm_cfg->bumper_hitch_distance_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trailer_dis_rear_side_sensors\"", 29 + 2,
                              p_dapm_dapm_cfg->trailer_dis_rear_side_sensors );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"global_timer_offset_start_ms\"", 28 + 2,
                              p_dapm_dapm_cfg->global_timer_offset_start_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_v_front_slot_valid_10thkmh\"", 30 + 2,
                              p_dapm_dapm_cfg->max_v_front_slot_valid_10thkmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_way_behind_hint_dm\"", 22 + 2,
                              p_dapm_dapm_cfg->max_way_behind_hint_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"standstill_reset_time_1s\"", 24 + 2,
                              p_dapm_dapm_cfg->standstill_reset_time_1s );
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_freedrive\"", 23 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_freedrive );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vct_cycle_time\"", 14 + 2,
                              p_dapm_dapm_cfg->vct_cycle_time );
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"odom_mode\"", 9 + 2,
                              p_dapm_dapm_cfg->odom_mode );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"perp_min_dist_curb_frnt_rear_mm\"", 31 + 2,
                               p_dapm_dapm_cfg->perp_min_dist_curb_frnt_rear_mm );
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"path_follow_cfg\"", 15 + 2);

    JSON_EncDAPM_path_follow_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_dapm_cfg->path_follow_cfg );
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sensor_ddp_cfg\"", 14 + 2);

        for(i=0; i < 8; i++)
        {
            JSON_EncDAPM_ddp_sensor_S( p, p_fill_info, (i != 0),
                                       &p_dapm_dapm_cfg->sensor_ddp_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"door_ddp_cfg\"", 12 + 2);

        for(i=0; i < 4; i++)
        {
            JSON_EncDAPM_ddp_door_hinge_S( p, p_fill_info, (i != 0),
                                           &p_dapm_dapm_cfg->door_ddp_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"distances_ddp_cfg\"", 17 + 2);

    JSON_EncDAPM_ddp_distances_cfg_S( p, p_fill_info, FALSE,
                                      &p_dapm_dapm_cfg->distances_ddp_cfg );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_parking\"", 21 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_parking );
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_path_follow\"", 25 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_path_follow );
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_exploration\"", 25 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_exploration );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_trailer_assist\"", 28 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_trailer_assist );
#endif
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"slam_source\"", 11 + 2,
                              p_dapm_dapm_cfg->slam_source );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mpef_max_dist_to_opp_side_mm\"", 28 + 2,
                               p_dapm_dapm_cfg->mpef_max_dist_to_opp_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mpeb_max_dist_to_opp_side_mm\"", 28 + 2,
                               p_dapm_dapm_cfg->mpeb_max_dist_to_opp_side_mm );
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sgf_gnd_param\"", 13 + 2);

    JSON_EncUSV_Config_S( p, p_fill_info, FALSE,
                          &p_dapm_dapm_cfg->sgf_gnd_param );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_dist_no_loc_p4uh_rec_mm\"", 27 + 2,
                               p_dapm_dapm_cfg->max_dist_no_loc_p4uh_rec_mm );
#endif
#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"replay_dist_without_loc_m\"", 25 + 2,
                              p_dapm_dapm_cfg->replay_dist_without_loc_m );
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_bda_odom_m\"", 19 + 2,
                              p_dapm_dapm_cfg->max_dist_bda_odom_m );
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obj_vel_constr_dist_cm\"", 22 + 2,
                               p_dapm_dapm_cfg->obj_vel_constr_dist_cm );
#endif
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)  || (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obj_vel_constr_speed_10thkph\"", 28 + 2,
                               p_dapm_dapm_cfg->obj_vel_constr_speed_10thkph );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_angle_forecast_ms\"", 23 + 2,
                               p_dapm_dapm_cfg->front_angle_forecast_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_angle_forecast_ms\"", 22 + 2,
                               p_dapm_dapm_cfg->rear_angle_forecast_ms );
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"perp_min_slot_length_big_slot_mm\"", 32 + 2,
                                p_dapm_dapm_cfg->perp_min_slot_length_big_slot_mm );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"auto_gear_change_bef_PONR_abort\"", 31 + 2,
                              p_dapm_dapm_cfg->auto_gear_change_bef_PONR_abort );
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lot_ctrl_forecast_time_ms\"", 25 + 2,
                                p_dapm_dapm_cfg->lot_ctrl_forecast_time_ms );
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"v_max_dv_ds_100th\"", 17 + 2,
                                p_dapm_dapm_cfg->v_max_dv_ds_100th );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_ang_ctrl_lag_u16f\"", 27 + 2,
                               p_dapm_dapm_cfg->max_wheel_ang_ctrl_lag_u16f );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"para_max_line_mark_length_mm\"", 28 + 2,
                                p_dapm_dapm_cfg->para_max_line_mark_length_mm );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_rear_axis_steering_park\"", 30 + 2,
                              p_dapm_dapm_cfg->enable_rear_axis_steering_park );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_rear_axis_steering_tang\"", 30 + 2,
                              p_dapm_dapm_cfg->enable_rear_axis_steering_tang );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_p4uh_rec_m\"", 19 + 2,
                               p_dapm_dapm_cfg->max_dist_p4uh_rec_m );
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"v_target_tol_perc\"", 17 + 2,
                              p_dapm_dapm_cfg->v_target_tol_perc );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lot_ctrl_mode_p4uh\"", 18 + 2,
                              p_dapm_dapm_cfg->lot_ctrl_mode_p4uh );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_slot_pillar_uls_mm\"", 25 + 2,
                                p_dapm_dapm_cfg->offset_slot_pillar_uls_mm );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_offset_slot_pillar_active\"", 28 + 2,
                              p_dapm_dapm_cfg->is_offset_slot_pillar_active );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"parallel_prefer_park_off_curb\"", 29 + 2,
                              p_dapm_dapm_cfg->parallel_prefer_park_off_curb );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"offset_front_rear_slot_mm\"", 25 + 2,
                               p_dapm_dapm_cfg->offset_front_rear_slot_mm );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perp_prefer_align_large_slot\"", 28 + 2,
                              p_dapm_dapm_cfg->perp_prefer_align_large_slot );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_kool\"", 11 + 2,
                              p_dapm_dapm_cfg->enable_kool );
#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_bda_slam_m\"", 19 + 2,
                               p_dapm_dapm_cfg->max_dist_bda_slam_m );
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_distance_p4uh_mm\"", 23 + 2,
                               p_dapm_dapm_cfg->safety_distance_p4uh_mm );
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_distance_bda_mm\"", 22 + 2,
                               p_dapm_dapm_cfg->safety_distance_bda_mm );
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prohibit_opp_plan_to_path\"", 25 + 2,
                              p_dapm_dapm_cfg->prohibit_opp_plan_to_path );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_obj_short_sml_depth\"", 30 + 2,
                              p_dapm_dapm_cfg->allow_slot_obj_short_sml_depth );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ambient_air_temp_negative_error\"", 31 + 2,
                              p_dapm_dapm_cfg->ambient_air_temp_negative_error );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ambient_air_temp_positive_error\"", 31 + 2,
                              p_dapm_dapm_cfg->ambient_air_temp_positive_error );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pin_path_blckd_timeout_s\"", 24 + 2,
                              p_dapm_dapm_cfg->pin_path_blckd_timeout_s );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pin_ponr_path_blckd_timeout_s\"", 29 + 2,
                              p_dapm_dapm_cfg->pin_ponr_path_blckd_timeout_s );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pout_path_blckd_timeout_s\"", 25 + 2,
                              p_dapm_dapm_cfg->pout_path_blckd_timeout_s );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_front_over_curb\"", 21 + 2,
                              p_dapm_dapm_cfg->allow_front_over_curb );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_rear_over_curb\"", 20 + 2,
                              p_dapm_dapm_cfg->allow_rear_over_curb );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_wheel_on_curb\"", 19 + 2,
                              p_dapm_dapm_cfg->allow_wheel_on_curb );
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reachable_hitch_angle_abort_distance_mm\"", 39 + 2,
                               p_dapm_dapm_cfg->reachable_hitch_angle_abort_distance_mm );
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reachable_hitch_angle_abort_threshold_u16f\"", 42 + 2,
                               p_dapm_dapm_cfg->reachable_hitch_angle_abort_threshold_u16f );
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"rws_bp_ha_u16f\"", 14 + 2,
                                    &p_dapm_dapm_cfg->rws_bp_ha_u16f[0],
                                    4 );
#endif
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rws_error_thresh_u16f\"", 21 + 2,
                               p_dapm_dapm_cfg->rws_error_thresh_u16f );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"init_cov_hitch_angle\"", 20 + 2,
                                p_dapm_dapm_cfg->init_cov_hitch_angle );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"init_cov_effwb\"", 14 + 2,
                                p_dapm_dapm_cfg->init_cov_effwb );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"init_cov_offset\"", 15 + 2,
                                p_dapm_dapm_cfg->init_cov_offset );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"process_cov_hitch_angle\"", 23 + 2,
                                p_dapm_dapm_cfg->process_cov_hitch_angle );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"process_cov_effwb\"", 17 + 2,
                                p_dapm_dapm_cfg->process_cov_effwb );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"process_cov_offset\"", 18 + 2,
                                p_dapm_dapm_cfg->process_cov_offset );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"cov_threshold_effwb\"", 19 + 2,
                                p_dapm_dapm_cfg->cov_threshold_effwb );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"cov_threshold_offset\"", 20 + 2,
                                p_dapm_dapm_cfg->cov_threshold_offset );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"del_submrg_pnts_stndstl\"", 23 + 2,
                              p_dapm_dapm_cfg->del_submrg_pnts_stndstl );
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"Hum_max_ope\"", 11 + 2,
                              p_dapm_dapm_cfg->Hum_max_ope );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"Hum_min_ope\"", 11 + 2,
                              p_dapm_dapm_cfg->Hum_min_ope );
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_door_cfg\"", 15 + 2);

    JSON_EncDAPM_us_sensor_door_cfg_S( p, p_fill_info, FALSE,
                                       &p_dapm_dapm_cfg->sensor_door_cfg );
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sgf_door_gnd_param\"", 18 + 2);

    JSON_EncUSV_door_Config_S( p, p_fill_info, FALSE,
                               &p_dapm_dapm_cfg->sgf_door_gnd_param );
#endif
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) && (A_DAS_ULS_SENS_CFG == F_DAS_ULS_SENS_CFG_6_6_6_6))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"distances_door_cfg\"", 18 + 2);

    JSON_EncDAPM_door_distances_cfg_S( p, p_fill_info, FALSE,
                                       &p_dapm_dapm_cfg->distances_door_cfg );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perp_reduced_target_vel_10th_kph\"", 32 + 2,
                              p_dapm_dapm_cfg->perp_reduced_target_vel_10th_kph );
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_abort_mm_s2\"", 17 + 2,
                               p_dapm_dapm_cfg->decel_abort_mm_s2 );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_light_cond_filt_p4uh\"", 27 + 2,
                              p_dapm_dapm_cfg->enable_light_cond_filt_p4uh );
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pos_acc_ffwd_multip_100th\"", 25 + 2,
                              p_dapm_dapm_cfg->pos_acc_ffwd_multip_100th );
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"neg_acc_ffwd_multip_100th\"", 25 + 2,
                              p_dapm_dapm_cfg->neg_acc_ffwd_multip_100th );
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"odom_timestamp_correction_offset_2us\"", 36 + 2,
                               p_dapm_dapm_cfg->odom_timestamp_correction_offset_2us );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"dist_goal_over_roadmark_mm\"", 26 + 2,
                                p_dapm_dapm_cfg->dist_goal_over_roadmark_mm );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dts_low_dist_debounce_mm\"", 24 + 2,
                               p_dapm_dapm_cfg->dts_low_dist_debounce_mm );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"perp_max_slotlen_align_start_mm\"", 31 + 2,
                               p_dapm_dapm_cfg->perp_max_slotlen_align_start_mm );
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_abs_dec_em_brk_mm_s2\"", 24 + 2,
                               p_dapm_dapm_cfg->max_abs_dec_em_brk_mm_s2 );
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lot_tol_to_stop_mm\"", 18 + 2,
                                p_dapm_dapm_cfg->lot_tol_to_stop_mm );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"perp_reduced_target_vel_dist_mm\"", 31 + 2,
                               p_dapm_dapm_cfg->perp_reduced_target_vel_dist_mm );
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"par_slot_ang_cor_ext_odo_u16f\"", 29 + 2,
                               p_dapm_dapm_cfg->par_slot_ang_cor_ext_odo_u16f );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"p4uh_driv_dist_max_steer_m\"", 26 + 2,
                              p_dapm_dapm_cfg->p4uh_driv_dist_max_steer_m );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"p4uh_tight_area_lat_tol_cm\"", 26 + 2,
                              p_dapm_dapm_cfg->p4uh_tight_area_lat_tol_cm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"braking_driving_direction\"", 25 + 2,
                              p_dapm_dapm_cfg->braking_driving_direction );
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_movement_blockage_abort\"", 30 + 2,
                              p_dapm_dapm_cfg->enable_movement_blockage_abort );
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_long_safety_dist_to_ped_cm\"", 30 + 2,
                              p_dapm_dapm_cfg->min_long_safety_dist_to_ped_cm );
#endif
#if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_side_safety_dist_to_ped_cm\"", 30 + 2,
                              p_dapm_dapm_cfg->min_side_safety_dist_to_ped_cm );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_USV_POWER_CLASS_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dapm_sens_map\"", 13 + 2);

    JSON_EncDAPM_sens_mapping_S( p, p_fill_info, FALSE,
                                 &p_dapm_dapm_cfg->dapm_sens_map );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reduced_safety_mirror_folding_mm\"", 32 + 2,
                               p_dapm_dapm_cfg->reduced_safety_mirror_folding_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_all_tp4u_rec_m\"", 23 + 2,
                               p_dapm_dapm_cfg->max_dist_all_tp4u_rec_m );
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rear_axle_steering_coded_bda\"", 28 + 2,
                              p_dapm_dapm_cfg->rear_axle_steering_coded_bda );
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rear_axle_steering_coded_tp4u\"", 29 + 2,
                              p_dapm_dapm_cfg->rear_axle_steering_coded_tp4u );
#endif
#if (F_DAS_DDP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"door_cfg\"", 8 + 2);

    JSON_EncDAPM_door_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_dapm_cfg->door_cfg );
#endif
#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_dist_hanging_threshold_mm\"", 32 + 2,
                               p_dapm_dapm_cfg->safety_dist_hanging_threshold_mm );
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_curb_visu\"", 16 + 2,
                              p_dapm_dapm_cfg->enable_curb_visu );
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_wheel_stopper_visu\"", 25 + 2,
                              p_dapm_dapm_cfg->enable_wheel_stopper_visu );
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_undef_obj_visu\"", 21 + 2,
                              p_dapm_dapm_cfg->enable_undef_obj_visu );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_arc_max_warning_distance\"", 30 + 2,
                              p_dapm_dapm_cfg->wheel_arc_max_warning_distance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_max_warning_angle\"", 23 + 2,
                              p_dapm_dapm_cfg->wheel_max_warning_angle );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_parallel_max_warning_distance\"", 35 + 2,
                              p_dapm_dapm_cfg->wheel_parallel_max_warning_distance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_critical_distance\"", 23 + 2,
                              p_dapm_dapm_cfg->wheel_critical_distance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_tube_safety\"", 17 + 2,
                              p_dapm_dapm_cfg->wheel_tube_safety );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"curb_memory_offset\"", 18 + 2,
                              p_dapm_dapm_cfg->curb_memory_offset );
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"deb_sta_obj_disappear_ms\"", 24 + 2,
                               p_dapm_dapm_cfg->deb_sta_obj_disappear_ms );
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"deb_dyn_obj_disappear_ms\"", 24 + 2,
                               p_dapm_dapm_cfg->deb_dyn_obj_disappear_ms );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_replay_speed_kph_PFLW\"", 25 + 2,
                              p_dapm_dapm_cfg->max_replay_speed_kph_PFLW );
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sensor_source_filter\"", 20 + 2,
                              p_dapm_dapm_cfg->sensor_source_filter );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tp4u_obstacle_avoidance_coded\"", 29 + 2,
                              p_dapm_dapm_cfg->tp4u_obstacle_avoidance_coded );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_to_stroke_mm\"", 21 + 2,
                               p_dapm_dapm_cfg->max_dist_to_stroke_mm );
#if (F_DAS_ULSD_BSD_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sgf_bsd_gnd_param\"", 17 + 2);

    JSON_EncUSV_Bsd_Config_S( p, p_fill_info, FALSE,
                              &p_dapm_dapm_cfg->sgf_bsd_gnd_param );
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"move_off_velocity_mm_s\"", 22 + 2,
                                    &p_dapm_dapm_cfg->move_off_velocity_mm_s[0],
                                    2 );
#endif
#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_deb_sta_obj_occluded_ms\"", 27 + 2,
                               p_dapm_dapm_cfg->max_deb_sta_obj_occluded_ms );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_replay_speed_kph_BDA\"", 24 + 2,
                              p_dapm_dapm_cfg->max_replay_speed_kph_BDA );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_y_underbody_suppress_dist_mm\"", 32 + 2,
                               p_dapm_dapm_cfg->max_y_underbody_suppress_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cut_hmi_path_at_coll\"", 20 + 2,
                              p_dapm_dapm_cfg->cut_hmi_path_at_coll );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"early_gear_change_tol_mm\"", 24 + 2,
                               p_dapm_dapm_cfg->early_gear_change_tol_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_wheel_wheelstopper_mm\"", 30 + 2,
                               p_dapm_dapm_cfg->min_dist_wheel_wheelstopper_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"suppress_offer_goal_dist_mm\"", 27 + 2,
                               p_dapm_dapm_cfg->suppress_offer_goal_dist_mm );
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_wp_visu_rear_axle_ref\"", 28 + 2,
                              p_dapm_dapm_cfg->enable_wp_visu_rear_axle_ref );
#endif
# if (F_DAS_PARK_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obj_vel_constr_radius_mm\"", 24 + 2,
                               p_dapm_dapm_cfg->obj_vel_constr_radius_mm );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_path_connection_tp4u\"", 27 + 2,
                              p_dapm_dapm_cfg->enable_path_connection_tp4u );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tol_dist_path_connect_tp4u_mm\"", 29 + 2,
                               p_dapm_dapm_cfg->tol_dist_path_connect_tp4u_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tol_angle_path_connect_tp4u_u16f\"", 32 + 2,
                               p_dapm_dapm_cfg->tol_angle_path_connect_tp4u_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trailer_recognition_mode\"", 24 + 2,
                              p_dapm_dapm_cfg->trailer_recognition_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_curve_replay_speed_10th_kph\"", 31 + 2,
                              p_dapm_dapm_cfg->max_curve_replay_speed_10th_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_acoustical_cfg_S*/
void JSON_EncDAPM_sect_acoustical_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_sect_acoustical_cfg_S* p_dapm_sect_acoustical_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"acoustical_border_pos_x_mm\"", 26 + 2,
                                p_dapm_sect_acoustical_cfg->acoustical_border_pos_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"acoustical_border_dist_front_mm\"", 31 + 2,
                                p_dapm_sect_acoustical_cfg->acoustical_border_dist_front_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"acoustical_border_dist_rear_mm\"", 30 + 2,
                                p_dapm_sect_acoustical_cfg->acoustical_border_dist_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"acoustical_mapping\"", 18 + 2,
                              p_dapm_sect_acoustical_cfg->acoustical_mapping );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"acoustical_warn_strategy\"", 24 + 2,
                              p_dapm_sect_acoustical_cfg->acoustical_warn_strategy );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"force_continuous_tone\"", 21 + 2,
                              p_dapm_sect_acoustical_cfg->force_continuous_tone );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"weak_ct_speaker_ctrl_value\"", 26 + 2,
                              p_dapm_sect_acoustical_cfg->weak_ct_speaker_ctrl_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"suppress_tone_vs_wd_in_ss\"", 25 + 2,
                              p_dapm_sect_acoustical_cfg->suppress_tone_vs_wd_in_ss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_dt_sync_req\"", 14 + 2,
                              p_dapm_sect_acoustical_cfg->is_dt_sync_req );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_sect_acoustical_cfg->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_graphical_cfg_S*/
void JSON_EncDAPM_sect_graphical_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_sect_graphical_cfg_S* p_dapm_sect_graphical_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"graphical_warn_strategy\"", 23 + 2,
                              p_dapm_sect_graphical_cfg->graphical_warn_strategy );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_length_long_high_obj_cm\"", 27 + 2,
                              p_dapm_sect_graphical_cfg->min_length_long_high_obj_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_trend_cfg_S*/
void JSON_EncDAPM_sect_trend_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_sect_trend_cfg_S* p_dapm_sect_trend_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"it_trend_strategy_front\"", 23 + 2,
                              p_dapm_sect_trend_cfg->it_trend_strategy_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ct_trend_strategy_front\"", 23 + 2,
                              p_dapm_sect_trend_cfg->ct_trend_strategy_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"it_trend_strategy_rear\"", 22 + 2,
                              p_dapm_sect_trend_cfg->it_trend_strategy_rear );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ct_trend_strategy_rear\"", 22 + 2,
                              p_dapm_sect_trend_cfg->ct_trend_strategy_rear );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"it_trend_strategy_left\"", 22 + 2,
                              p_dapm_sect_trend_cfg->it_trend_strategy_left );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ct_trend_strategy_left\"", 22 + 2,
                              p_dapm_sect_trend_cfg->ct_trend_strategy_left );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"it_trend_strategy_right\"", 23 + 2,
                              p_dapm_sect_trend_cfg->it_trend_strategy_right );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ct_trend_strategy_right\"", 23 + 2,
                              p_dapm_sect_trend_cfg->ct_trend_strategy_right );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"it_trend_strategy_vs_wd\"", 23 + 2,
                              p_dapm_sect_trend_cfg->it_trend_strategy_vs_wd );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ct_trend_strategy_vs_wd\"", 23 + 2,
                              p_dapm_sect_trend_cfg->ct_trend_strategy_vs_wd );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_tube_cfg_S*/
void JSON_EncDAPM_sect_tube_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_sect_tube_cfg_S* p_dapm_sect_tube_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tube_safety_dist_cm\"", 19 + 2,
                              p_dapm_sect_tube_cfg->tube_safety_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tube_type\"", 9 + 2,
                              p_dapm_sect_tube_cfg->tube_type );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_shift_cfg_S*/
void JSON_EncDAPM_sect_shift_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_sect_shift_cfg_S* p_dapm_sect_shift_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"p0_shift_cm\"", 11 + 2,
                              p_dapm_sect_shift_cfg->p0_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"p1_shift_cm\"", 11 + 2,
                              p_dapm_sect_shift_cfg->p1_shift_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_cfg_S*/
void JSON_EncDAPM_sect_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sect_cfg_S* p_dapm_sect_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_acoustical_cfg\"", 19 + 2);

    JSON_EncDAPM_sect_acoustical_cfg_S( p, p_fill_info, FALSE,
                                        &p_dapm_sect_cfg->sect_acoustical_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_graphical_cfg\"", 18 + 2);

    JSON_EncDAPM_sect_graphical_cfg_S( p, p_fill_info, FALSE,
                                       &p_dapm_sect_cfg->sect_graphical_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_trend_cfg\"", 14 + 2);

    JSON_EncDAPM_sect_trend_cfg_S( p, p_fill_info, FALSE,
                                   &p_dapm_sect_cfg->sect_trend_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_tube_cfg\"", 13 + 2);

    JSON_EncDAPM_sect_tube_cfg_S( p, p_fill_info, FALSE,
                                  &p_dapm_sect_cfg->sect_tube_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter\"", 17 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_sect_cfg->sensor_src_filter );

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sect_rear_sector_shift\"", 22 + 2);

        for(i=0; i < 8; i++)
        {
            JSON_EncDAPM_sect_shift_cfg_S( p, p_fill_info, (i != 0),
                                           &p_dapm_sect_cfg->sect_rear_sector_shift[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"deact_speed_hyst_100thkph\"", 25 + 2,
                               p_dapm_sect_cfg->deact_speed_hyst_100thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_curb_suppr_front_rear_active\"", 31 + 2,
                              p_dapm_sect_cfg->is_curb_suppr_front_rear_active );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_curb_suppr_side_active\"", 25 + 2,
                              p_dapm_sect_cfg->is_curb_suppr_side_active );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"high_velo_ops_mode\"", 18 + 2,
                              p_dapm_sect_cfg->high_velo_ops_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_high_velo_ops_kmh\"", 21 + 2,
                              p_dapm_sect_cfg->min_high_velo_ops_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_sect_trailer_hitch_span\"", 27 + 2,
                              p_dapm_sect_cfg->num_sect_trailer_hitch_span );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_warn_in_contour_cm\"", 26 + 2,
                              p_dapm_sect_cfg->dist_to_warn_in_contour_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"activate_front_on_active_only\"", 29 + 2,
                              p_dapm_sect_cfg->activate_front_on_active_only );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sync_scan_to_warn\"", 17 + 2,
                              p_dapm_sect_cfg->sync_scan_to_warn );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_spatial_alloc_on_start\"", 26 + 2,
                              p_dapm_sect_cfg->use_spatial_alloc_on_start );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_max_ct_for_min_lsp\"", 22 + 2,
                              p_dapm_sect_cfg->use_max_ct_for_min_lsp );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_sync_to_scan_in_ss_only\"", 27 + 2,
                              p_dapm_sect_cfg->use_sync_to_scan_in_ss_only );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_steerable_rear_axle\"", 23 + 2,
                              p_dapm_sect_cfg->use_steerable_rear_axle );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_wall_detection\"", 21 + 2,
                              p_dapm_sect_cfg->enable_wall_detection );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_hysteresis_cfg_S*/
void JSON_EncDAPM_sect_hysteresis_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_sect_hysteresis_cfg_S* p_dapm_sect_hysteresis_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_dist_time_a_ms\"", 19 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_dist_time_a_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_dist_time_d_ms\"", 19 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_dist_time_d_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_dist_ss_time_a_ms\"", 22 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_dist_ss_time_a_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_dist_ss_time_d_ms\"", 22 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_dist_ss_time_d_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_obj_time_entry_ms\"", 22 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_obj_time_entry_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_obj_time_exit_ms\"", 21 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_obj_time_exit_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_ushrp_obj_time_entry_ms\"", 28 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_time_entry_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_ushrp_obj_time_exit_ms\"", 27 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_time_exit_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_obj_ss_time_entry_ms\"", 25 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_obj_ss_time_entry_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_obj_ss_time_exit_ms\"", 24 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_obj_ss_time_exit_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_ushrp_obj_ss_time_entry_ms\"", 31 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_ss_time_entry_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_ushrp_obj_ss_time_exit_ms\"", 30 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_ushrp_obj_ss_time_exit_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hyst_obj_time_fast_steer_ms\"", 27 + 2,
                               p_dapm_sect_hysteresis_cfg->hyst_obj_time_fast_steer_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_v_wa_fast_hyst_u16fs\"", 24 + 2,
                               p_dapm_sect_hysteresis_cfg->min_v_wa_fast_hyst_u16fs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sect_hyst_dist_cm\"", 17 + 2,
                              p_dapm_sect_hysteresis_cfg->sect_hyst_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"adj_sect_hyst_inac_cm\"", 21 + 2,
                              p_dapm_sect_hysteresis_cfg->adj_sect_hyst_inac_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"adj_sect_hyst_ac_cm\"", 19 + 2,
                              p_dapm_sect_hysteresis_cfg->adj_sect_hyst_ac_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_point_S*/
void JSON_EncDAPM_sect_point_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_sect_point_S* p_dapm_sect_point )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"x_mm\"", 4 + 2,
                                p_dapm_sect_point->x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"y_mm\"", 4 + 2,
                                p_dapm_sect_point->y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"angle_u16f\"", 10 + 2,
                               p_dapm_sect_point->angle_u16f );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sect_layout_cfg_S*/
void JSON_EncDAPM_sect_layout_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_sect_layout_cfg_S* p_dapm_sect_layout_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sector_points\"", 13 + 2);

        for(i=0; i < 17; i++)
        {
            JSON_EncDAPM_sect_point_S( p, p_fill_info, (i != 0),
                                       &p_dapm_sect_layout_cfg->sector_points[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"sector_active_cfg\"", 17 + 2,
                                   &p_dapm_sect_layout_cfg->sector_active_cfg[0],
                                   16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"sector_type_cfg\"", 15 + 2,
                                   &p_dapm_sect_layout_cfg->sector_type_cfg[0],
                                   16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"sector_p0_depth_cm_cfg\"", 22 + 2,
                                    &p_dapm_sect_layout_cfg->sector_p0_depth_cm_cfg[0],
                                    16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"sector_p1_depth_cm_cfg\"", 22 + 2,
                                    &p_dapm_sect_layout_cfg->sector_p1_depth_cm_cfg[0],
                                    16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"sector_ct_border_cm_cfg\"", 23 + 2,
                                   &p_dapm_sect_layout_cfg->sector_ct_border_cm_cfg[0],
                                   16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"sector_it_border_cm_cfg\"", 23 + 2,
                                   &p_dapm_sect_layout_cfg->sector_it_border_cm_cfg[0],
                                   16 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_vdim_cfg_S*/
#if (F_DAS_SECTOR_1 == F_DAS_ON)
void JSON_EncDAPM_vdim_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vdim_cfg_S* p_dapm_vdim_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_cfg\"", 8 + 2);

    JSON_EncDAPM_sect_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vdim_cfg->sect_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_hysteresis_cfg\"", 19 + 2);

    JSON_EncDAPM_sect_hysteresis_cfg_S( p, p_fill_info, FALSE,
                                        &p_dapm_vdim_cfg->sect_hysteresis_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sect_layout_cfg\"", 15 + 2);

    JSON_EncDAPM_sect_layout_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_vdim_cfg->sect_layout_cfg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"edgcov_min_wa_u16\"", 17 + 2,
                               p_dapm_vdim_cfg->edgcov_min_wa_u16 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"edgcov_enable\"", 13 + 2,
                              p_dapm_vdim_cfg->edgcov_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"edgcov_max_warning_dist_cm\"", 26 + 2,
                              p_dapm_vdim_cfg->edgcov_max_warning_dist_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SECTOR_1 == F_DAS_ON) */

/*KEY: DAPM_dsfe_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void JSON_EncDAPM_dsfe_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dsfe_cfg_S* p_dapm_dsfe_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rel_velocity_slope\"", 18 + 2,
                                p_dapm_dsfe_cfg->rel_velocity_slope );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stagnation_delay_ms\"", 19 + 2,
                               p_dapm_dsfe_cfg->stagnation_delay_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"delay_time_factor\"", 17 + 2,
                               p_dapm_dsfe_cfg->delay_time_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"act_speed_wind_nse_flt_100kph\"", 29 + 2,
                               p_dapm_dsfe_cfg->act_speed_wind_nse_flt_100kph );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"noise_high_thresh\"", 17 + 2,
                                p_dapm_dsfe_cfg->noise_high_thresh );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"noise_low_thresh\"", 16 + 2,
                                p_dapm_dsfe_cfg->noise_low_thresh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"act_speed_enh_offset_100th_kph\"", 30 + 2,
                               p_dapm_dsfe_cfg->act_speed_enh_offset_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"offset_margin_mm\"", 16 + 2,
                               p_dapm_dsfe_cfg->offset_margin_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_sai_nse_det_cfg_S*/
void JSON_EncDAPM_sai_nse_det_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_sai_nse_det_cfg_S* p_dapm_sai_nse_det_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"noise_integration_constant_low\"", 30 + 2,
                               p_dapm_sai_nse_det_cfg->noise_integration_constant_low );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"noise_integration_constant_high\"", 31 + 2,
                               p_dapm_sai_nse_det_cfg->noise_integration_constant_high );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"noise_std_thresh\"", 16 + 2,
                               p_dapm_sai_nse_det_cfg->noise_std_thresh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"noise_high_thresh\"", 17 + 2,
                               p_dapm_sai_nse_det_cfg->noise_high_thresh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_spd_nse_est_upd_100th_kph\"", 29 + 2,
                               p_dapm_sai_nse_det_cfg->min_spd_nse_est_upd_100th_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sai_cfg_S*/
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)
void JSON_EncDAPM_sai_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_sai_cfg_S* p_dapm_sai_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"noise_det_cfg\"", 13 + 2);

    JSON_EncDAPM_sai_nse_det_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_sai_cfg->noise_det_cfg );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"t_tune_blocking_fov_ms\"", 22 + 2,
                                p_dapm_sai_cfg->t_tune_blocking_fov_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"t_tune_uc_det_fov_ms\"", 20 + 2,
                                p_dapm_sai_cfg->t_tune_uc_det_fov_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_hold_time_ms\"", 17 + 2,
                               p_dapm_sai_cfg->warn_hold_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_rel_speed_to_warn_100th_kph\"", 31 + 2,
                               p_dapm_sai_cfg->max_rel_speed_to_warn_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_speed_uc_det_100th_kph\"", 26 + 2,
                               p_dapm_sai_cfg->min_speed_uc_det_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_rel_speed_pfr_100th_kph\"", 27 + 2,
                               p_dapm_sai_cfg->min_rel_speed_pfr_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_considered_mm\"", 22 + 2,
                               p_dapm_sai_cfg->max_dist_considered_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"both_sides_quiet_logic\"", 22 + 2,
                              p_dapm_sai_cfg->both_sides_quiet_logic );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved\"", 8 + 2,
                              p_dapm_sai_cfg->reserved );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON) */

/*KEY: DAPM_ULFC_sgw_blend_out_cfg_S*/
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))
void JSON_EncDAPM_ULFC_sgw_blend_out_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct DAPM_ULFC_sgw_blend_out_cfg_S* p_dapm_ulfc_sgw_blend_out_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"phys_sens_id_rx\"", 15 + 2,
                              p_dapm_ulfc_sgw_blend_out_cfg->phys_sens_id_rx );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"phys_sens_id_tx\"", 15 + 2,
                              p_dapm_ulfc_sgw_blend_out_cfg->phys_sens_id_tx );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"distance_min_cm\"", 15 + 2,
                              p_dapm_ulfc_sgw_blend_out_cfg->distance_min_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"distance_max_cm\"", 15 + 2,
                              p_dapm_ulfc_sgw_blend_out_cfg->distance_max_cm );
#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_symmetric\"", 12 + 2,
                              p_dapm_ulfc_sgw_blend_out_cfg->is_symmetric );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON)) */

/*KEY: DAPM_ULFC_blend_out_S*/
void JSON_EncDAPM_ULFC_blend_out_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_ULFC_blend_out_S* p_dapm_ulfc_blend_out )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if ((F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON))

    {
        u16 i;
        member_id++;
        SPOC_JsnHlpAddStructArrayHeader(p, p_fill_info, member_id, "\"sgw_blend_out_cfg\"", 17 + 2);

        for(i=0; i < 4; i++)
        {
            JSON_EncDAPM_ULFC_sgw_blend_out_cfg_S( p, p_fill_info, (i != 0),
                                                   &p_dapm_ulfc_blend_out->sgw_blend_out_cfg[i] );

        }
        SPOC_JsnHlpAddStructArrayFooter(p, p_fill_info);

    }
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trailer_hitch_min_dist_cm\"", 25 + 2,
                              p_dapm_ulfc_blend_out->trailer_hitch_min_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trailer_hitch_max_dist_cm\"", 25 + 2,
                              p_dapm_ulfc_blend_out->trailer_hitch_max_dist_cm );
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_wheel_dist_cm\"", 17 + 2,
                              p_dapm_ulfc_blend_out->min_wheel_dist_cm );
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_wheel_dist_cm\"", 17 + 2,
                              p_dapm_ulfc_blend_out->max_wheel_dist_cm );
#endif
#if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_blindout_stangle_deg\"", 24 + 2,
                              p_dapm_ulfc_blend_out->min_blindout_stangle_deg );
#endif
#if (F_DAS_ULFX_3_BIN0_TRACKING_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"disable_bin0_trck_phy_sens_mask\"", 31 + 2,
                                    &p_dapm_ulfc_blend_out->disable_bin0_trck_phy_sens_mask[0],
                                    2 );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_bsda_cfg_S*/
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))
void JSON_EncDAPM_bsda_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsda_cfg_S* p_dapm_bsda_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"alarm_indication_hyst_ms\"", 24 + 2,
                               p_dapm_bsda_cfg->alarm_indication_hyst_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"deact_speed_hyst_100thkph\"", 25 + 2,
                               p_dapm_bsda_cfg->deact_speed_hyst_100thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filter_wheel_angle\"", 18 + 2,
                               p_dapm_bsda_cfg->filter_wheel_angle );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filter_wheel_angle_hyst\"", 23 + 2,
                               p_dapm_bsda_cfg->filter_wheel_angle_hyst );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filter_deact_speed_100thkph\"", 27 + 2,
                               p_dapm_bsda_cfg->filter_deact_speed_100thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filter_deact_spd_hyst_100thkph\"", 30 + 2,
                               p_dapm_bsda_cfg->filter_deact_spd_hyst_100thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_active_kmh\"", 20 + 2,
                              p_dapm_bsda_cfg->min_speed_active_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_active_kmh\"", 20 + 2,
                              p_dapm_bsda_cfg->max_speed_active_kmh );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)) */

/*KEY: DAPM_USFC_ice_mud_cfg_S*/
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)
void JSON_EncDAPM_USFC_ice_mud_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_USFC_ice_mud_cfg_S* p_dapm_usfc_ice_mud_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"imd_reset_lower_range_10th_khz\"", 30 + 2,
                              p_dapm_usfc_ice_mud_cfg->imd_reset_lower_range_10th_khz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"imd_reset_upper_range_10th_khz\"", 30 + 2,
                              p_dapm_usfc_ice_mud_cfg->imd_reset_upper_range_10th_khz );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON) */

/*KEY: DAPM_USFC_misalignment_cfg_S*/
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)
void JSON_EncDAPM_USFC_misalignment_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_USFC_misalignment_cfg_S* p_dapm_usfc_misalignment_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_del_alpha_lower_th\"", 24 + 2,
                               p_dapm_usfc_misalignment_cfg->front_del_alpha_lower_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_beta_upper_th\"", 19 + 2,
                               p_dapm_usfc_misalignment_cfg->front_beta_upper_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_del_alpha_upper_th\"", 24 + 2,
                               p_dapm_usfc_misalignment_cfg->front_del_alpha_upper_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_beta_lower_th\"", 19 + 2,
                               p_dapm_usfc_misalignment_cfg->front_beta_lower_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_del_alpha_upper_th\"", 23 + 2,
                               p_dapm_usfc_misalignment_cfg->rear_del_alpha_upper_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_del_alpha_lower_th\"", 23 + 2,
                               p_dapm_usfc_misalignment_cfg->rear_del_alpha_lower_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_beta_upper_th\"", 18 + 2,
                               p_dapm_usfc_misalignment_cfg->rear_beta_upper_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_beta_lower_th\"", 18 + 2,
                               p_dapm_usfc_misalignment_cfg->rear_beta_lower_th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON) */

/*KEY: DAPM_ulfm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_ulfm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ulfm_cfg_S* p_dapm_ulfm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dsfe_cfg\"", 8 + 2);

    JSON_EncDAPM_dsfe_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_ulfm_cfg->dsfe_cfg );
#endif
#if (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sai_cfg\"", 7 + 2);

    JSON_EncDAPM_sai_cfg_S( p, p_fill_info, FALSE,
                            &p_dapm_ulfm_cfg->sai_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ulfc_blend_out\"", 14 + 2);

    JSON_EncDAPM_ULFC_blend_out_S( p, p_fill_info, FALSE,
                                   &p_dapm_ulfm_cfg->ulfc_blend_out );
#if ((F_DAS_ULFX_BSD_12CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_10CH_1 == F_DAS_ON) || (F_DAS_ULFX_BSD_SIDE_ASSIST_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"bsda_cfg\"", 8 + 2);

    JSON_EncDAPM_bsda_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_ulfm_cfg->bsda_cfg );
#endif
#if (F_DAS_ULS_USV_COMMON_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"kurc_ice_mud\"", 12 + 2);

    JSON_EncDAPM_USFC_ice_mud_cfg_S( p, p_fill_info, FALSE,
                                     &p_dapm_ulfm_cfg->kurc_ice_mud );
#endif
#if (F_DAS_ULS_MISALIGNMENT_DETECTION_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"misa_cfg\"", 8 + 2);

    JSON_EncDAPM_USFC_misalignment_cfg_S( p, p_fill_info, FALSE,
                                          &p_dapm_ulfm_cfg->misa_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_bsd_lps_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void JSON_EncDAPM_bsd_lps_offset( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_bsd_lps_offset* p_dapm_bsd_lps_offset )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_1\"", 6 + 2,
                                p_dapm_bsd_lps_offset->temp_1 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_2\"", 6 + 2,
                                p_dapm_bsd_lps_offset->temp_2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_3\"", 6 + 2,
                                p_dapm_bsd_lps_offset->temp_3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_4\"", 6 + 2,
                                p_dapm_bsd_lps_offset->temp_4 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_5\"", 6 + 2,
                                p_dapm_bsd_lps_offset->temp_5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_bsd_lpe_offset*/
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)
void JSON_EncDAPM_bsd_lpe_offset( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_bsd_lpe_offset* p_dapm_bsd_lpe_offset )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_1\"", 6 + 2,
                                p_dapm_bsd_lpe_offset->temp_1 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_2\"", 6 + 2,
                                p_dapm_bsd_lpe_offset->temp_2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_3\"", 6 + 2,
                                p_dapm_bsd_lpe_offset->temp_3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_4\"", 6 + 2,
                                p_dapm_bsd_lpe_offset->temp_4 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"temp_5\"", 6 + 2,
                                p_dapm_bsd_lpe_offset->temp_5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON) */

/*KEY: DAPM_thresholds_S*/
#if (F_DAS_ULSD_AK_1 == F_DAS_ON)
void JSON_EncDAPM_thresholds_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct DAPM_thresholds_S* p_dapm_thresholds )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_t1\"", 20 + 2,
                                   &p_dapm_thresholds->rear_side_psm_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_t2\"", 20 + 2,
                                   &p_dapm_thresholds->rear_side_psm_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_t3\"", 20 + 2,
                                   &p_dapm_thresholds->rear_side_psm_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_t4\"", 20 + 2,
                                   &p_dapm_thresholds->rear_side_psm_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_t5\"", 20 + 2,
                                   &p_dapm_thresholds->rear_side_psm_upa_t5[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_t1\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_t2\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_t3\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_t4\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_t5\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_upa_t5[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_t1\"", 17 + 2,
                                   &p_dapm_thresholds->rear_inner_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_t2\"", 17 + 2,
                                   &p_dapm_thresholds->rear_inner_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_t3\"", 17 + 2,
                                   &p_dapm_thresholds->rear_inner_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_t4\"", 17 + 2,
                                   &p_dapm_thresholds->rear_inner_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_t5\"", 17 + 2,
                                   &p_dapm_thresholds->rear_inner_upa_t5[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_t1\"", 21 + 2,
                                   &p_dapm_thresholds->front_side_psm_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_t2\"", 21 + 2,
                                   &p_dapm_thresholds->front_side_psm_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_t3\"", 21 + 2,
                                   &p_dapm_thresholds->front_side_psm_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_t4\"", 21 + 2,
                                   &p_dapm_thresholds->front_side_psm_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_t5\"", 21 + 2,
                                   &p_dapm_thresholds->front_side_psm_upa_t5[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_t1\"", 18 + 2,
                                   &p_dapm_thresholds->front_outer_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_t2\"", 18 + 2,
                                   &p_dapm_thresholds->front_outer_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_t3\"", 18 + 2,
                                   &p_dapm_thresholds->front_outer_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_t4\"", 18 + 2,
                                   &p_dapm_thresholds->front_outer_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_t5\"", 18 + 2,
                                   &p_dapm_thresholds->front_outer_upa_t5[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_t1\"", 18 + 2,
                                   &p_dapm_thresholds->front_inner_upa_t1[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_t2\"", 18 + 2,
                                   &p_dapm_thresholds->front_inner_upa_t2[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_t3\"", 18 + 2,
                                   &p_dapm_thresholds->front_inner_upa_t3[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_t4\"", 18 + 2,
                                   &p_dapm_thresholds->front_inner_upa_t4[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_t5\"", 18 + 2,
                                   &p_dapm_thresholds->front_inner_upa_t5[0],
                                   8 );
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_t1\"", 17 + 2,
                                   &p_dapm_thresholds->front_side_bsd_t1[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_t2\"", 17 + 2,
                                   &p_dapm_thresholds->front_side_bsd_t2[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_t3\"", 17 + 2,
                                   &p_dapm_thresholds->front_side_bsd_t3[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_t4\"", 17 + 2,
                                   &p_dapm_thresholds->front_side_bsd_t4[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_t5\"", 17 + 2,
                                   &p_dapm_thresholds->front_side_bsd_t5[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_t1\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_bsd_t1[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_t2\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_bsd_t2[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_t3\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_bsd_t3[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_t4\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_bsd_t4[0],
                                   8 );
#endif
#if (F_DAS_ULSD_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_t5\"", 17 + 2,
                                   &p_dapm_thresholds->rear_outer_bsd_t5[0],
                                   8 );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"front_side_lps_low_speed\"", 24 + 2);

    JSON_EncDAPM_bsd_lps_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->front_side_lps_low_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"front_side_lps_high_speed\"", 25 + 2);

    JSON_EncDAPM_bsd_lps_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->front_side_lps_high_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"front_side_lpe_low_speed\"", 24 + 2);

    JSON_EncDAPM_bsd_lpe_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->front_side_lpe_low_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"front_side_lpe_high_speed\"", 25 + 2);

    JSON_EncDAPM_bsd_lpe_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->front_side_lpe_high_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rear_outer_lps_low_speed\"", 24 + 2);

    JSON_EncDAPM_bsd_lps_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->rear_outer_lps_low_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rear_outer_lps_high_speed\"", 25 + 2);

    JSON_EncDAPM_bsd_lps_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->rear_outer_lps_high_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rear_outer_lpe_low_speed\"", 24 + 2);

    JSON_EncDAPM_bsd_lpe_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->rear_outer_lpe_low_speed );
#endif
#  if (A_DAS_ULSD_AK_SENSIT_ADAPT == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rear_outer_lpe_high_speed\"", 25 + 2);

    JSON_EncDAPM_bsd_lpe_offset( p, p_fill_info, FALSE,
                                 &p_dapm_thresholds->rear_outer_lpe_high_speed );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULSD_AK_1 == F_DAS_ON) */

/*KEY: DAPM_hp_thresholds_S*/
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)
void JSON_EncDAPM_hp_thresholds_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DAPM_hp_thresholds_S* p_dapm_hp_thresholds )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_hp_t1\"", 23 + 2,
                                   &p_dapm_hp_thresholds->rear_side_psm_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_hp_t2\"", 23 + 2,
                                   &p_dapm_hp_thresholds->rear_side_psm_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_hp_t3\"", 23 + 2,
                                   &p_dapm_hp_thresholds->rear_side_psm_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_hp_t4\"", 23 + 2,
                                   &p_dapm_hp_thresholds->rear_side_psm_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_psm_upa_hp_t5\"", 23 + 2,
                                   &p_dapm_hp_thresholds->rear_side_psm_upa_hp_t5[0],
                                   13 );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_hp_t1\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_hp_t2\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_hp_t3\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_hp_t4\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_upa_hp_t5\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_upa_hp_t5[0],
                                   13 );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_hp_t1\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_hp_t2\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_hp_t3\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_hp_t4\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_upa_hp_t5\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_upa_hp_t5[0],
                                   13 );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_hp_t1\"", 24 + 2,
                                   &p_dapm_hp_thresholds->front_side_psm_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_hp_t2\"", 24 + 2,
                                   &p_dapm_hp_thresholds->front_side_psm_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_hp_t3\"", 24 + 2,
                                   &p_dapm_hp_thresholds->front_side_psm_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_hp_t4\"", 24 + 2,
                                   &p_dapm_hp_thresholds->front_side_psm_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_psm_upa_hp_t5\"", 24 + 2,
                                   &p_dapm_hp_thresholds->front_side_psm_upa_hp_t5[0],
                                   13 );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_hp_t1\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_hp_t2\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_hp_t3\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_hp_t4\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_upa_hp_t5\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_upa_hp_t5[0],
                                   13 );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_hp_t1\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_upa_hp_t1[0],
                                   13 );
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_hp_t2\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_upa_hp_t2[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_hp_t3\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_upa_hp_t3[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_hp_t4\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_upa_hp_t4[0],
                                   13 );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_upa_hp_t5\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_upa_hp_t5[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_side_bsd_hp_t1\"", 19 + 2,
                                   &p_dapm_hp_thresholds->rear_side_bsd_hp_t1[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_outer_bsd_hp_t1\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_outer_bsd_hp_t1[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rear_inner_bsd_hp_t1\"", 20 + 2,
                                   &p_dapm_hp_thresholds->rear_inner_bsd_hp_t1[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_side_bsd_hp_t1\"", 20 + 2,
                                   &p_dapm_hp_thresholds->front_side_bsd_hp_t1[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_outer_bsd_hp_t1\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_outer_bsd_hp_t1[0],
                                   13 );
#endif
#if ((F_DAS_ULSD_HP_FL_1== F_DAS_ON) && (F_DAS_ULSD_BSD_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"front_inner_bsd_hp_t1\"", 21 + 2,
                                   &p_dapm_hp_thresholds->front_inner_bsd_hp_t1[0],
                                   13 );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON) */

/*KEY: DAPM_temperature_hyst_S*/
void JSON_EncDAPM_temperature_hyst_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_temperature_hyst_S* p_dapm_temperature_hyst )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"threshold_1\"", 11 + 2,
                               p_dapm_temperature_hyst->threshold_1 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"threshold_2\"", 11 + 2,
                               p_dapm_temperature_hyst->threshold_2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"threshold_3\"", 11 + 2,
                               p_dapm_temperature_hyst->threshold_3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"threshold_4\"", 11 + 2,
                               p_dapm_temperature_hyst->threshold_4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hysteresis\"", 10 + 2,
                              p_dapm_temperature_hyst->hysteresis );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_speed_hyst_360_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)
void JSON_EncDAPM_speed_hyst_360_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_speed_hyst_360_S* p_dapm_speed_hyst_360 )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"slow_to_fast_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_360->slow_to_fast_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fast_to_psm_kmh\"", 15 + 2,
                              p_dapm_speed_hyst_360->fast_to_psm_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"psm_to_full_kmh\"", 15 + 2,
                              p_dapm_speed_hyst_360->psm_to_full_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"full_to_psm_kmh\"", 15 + 2,
                              p_dapm_speed_hyst_360->full_to_psm_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"psm_to_fast_kmh\"", 15 + 2,
                              p_dapm_speed_hyst_360->psm_to_fast_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fast_to_slow_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_360->fast_to_slow_kmh );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON) */

/*KEY: DAPM_speed_hyst_fms_S*/
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)
void JSON_EncDAPM_speed_hyst_fms_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct DAPM_speed_hyst_fms_S* p_dapm_speed_hyst_fms )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"slow_to_fast_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_fms->slow_to_fast_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fast_to_full_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_fms->fast_to_full_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"full_to_fast_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_fms->full_to_fast_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fast_to_slow_kmh\"", 16 + 2,
                              p_dapm_speed_hyst_fms->fast_to_slow_kmh );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON) */

/*KEY: DAPM_ulsm_cfg_S*/
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
void JSON_EncDAPM_ulsm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ulsm_cfg_S* p_dapm_ulsm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_ULSD_AK_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"thresholds_cfg\"", 14 + 2);

    JSON_EncDAPM_thresholds_S( p, p_fill_info, FALSE,
                               &p_dapm_ulsm_cfg->thresholds_cfg );
#endif
#if (F_DAS_ULSD_HP_1 == F_DAS_ON) || (F_DAS_ULSD_HP_FL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"thresholds_hp_cfg\"", 17 + 2);

    JSON_EncDAPM_hp_thresholds_S( p, p_fill_info, FALSE,
                                  &p_dapm_ulsm_cfg->thresholds_hp_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"temp_hyst_cfg\"", 13 + 2);

    JSON_EncDAPM_temperature_hyst_S( p, p_fill_info, FALSE,
                                     &p_dapm_ulsm_cfg->temp_hyst_cfg );
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_hyst_360_cfg\"", 18 + 2);

    JSON_EncDAPM_speed_hyst_360_S( p, p_fill_info, FALSE,
                                   &p_dapm_ulsm_cfg->speed_hyst_360_cfg );
#endif
#if (F_DAS_ULSD_HP_360_SEQUENCES_1 != F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_hyst_fms_cfg\"", 18 + 2);

    JSON_EncDAPM_speed_hyst_fms_S( p, p_fill_info, FALSE,
                                   &p_dapm_ulsm_cfg->speed_hyst_fms_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_subtract_value\"", 18 + 2,
                              p_dapm_ulsm_cfg->thr_subtract_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lowering_limit\"", 14 + 2,
                              p_dapm_ulsm_cfg->lowering_limit );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON)) */

/*KEY: DAPM_fusl_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_fusl_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_fusl_cfg_S* p_dapm_fusl_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_zone_front_cm\"", 24 + 2,
                              p_dapm_fusl_cfg->submerging_zone_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_zone_rear_cm\"", 23 + 2,
                              p_dapm_fusl_cfg->submerging_zone_rear_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_zone_sides_cm\"", 24 + 2,
                              p_dapm_fusl_cfg->submerging_zone_sides_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_zone_corner_front_cm\"", 31 + 2,
                              p_dapm_fusl_cfg->submerging_zone_corner_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_zone_corner_rear_cm\"", 30 + 2,
                              p_dapm_fusl_cfg->submerging_zone_corner_rear_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"submerging_tracing_threshold_cm\"", 31 + 2,
                              p_dapm_fusl_cfg->submerging_tracing_threshold_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"guard_zone_under_vehicle_cm\"", 27 + 2,
                              p_dapm_fusl_cfg->guard_zone_under_vehicle_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"submering_corner_zone_offset_y_front_cm\"", 39 + 2,
                               p_dapm_fusl_cfg->submering_corner_zone_offset_y_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"submering_corner_zone_offset_y_rear_cm\"", 38 + 2,
                               p_dapm_fusl_cfg->submering_corner_zone_offset_y_rear_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_loha_to_maze_cfg_S*/
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
void JSON_EncDAPM_loha_to_maze_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_loha_to_maze_cfg_S* p_dapm_loha_to_maze_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"visibility_bm\"", 13 + 2,
                               p_dapm_loha_to_maze_cfg->visibility_bm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON) */

/*KEY: DAPM_objm_cfg_S*/
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_objm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_objm_cfg_S* p_dapm_objm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"fusl_cfg\"", 8 + 2);

    JSON_EncDAPM_fusl_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_objm_cfg->fusl_cfg );
#endif
#if(F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lom_to_maze_cfg\"", 15 + 2);

    JSON_EncDAPM_loha_to_maze_cfg_S( p, p_fill_info, FALSE,
                                     &p_dapm_objm_cfg->lom_to_maze_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_drdi_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_drdi_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_drdi_cfg_S* p_dapm_drdi_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_cnt_for_sure\"", 18 + 2,
                              p_dapm_drdi_cfg->wheel_cnt_for_sure );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_drdi_cfg->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_cast_cfg_S*/
void JSON_EncDAPM_cast_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_cast_cfg_S* p_dapm_cast_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"fast_standstill_time_ms\"", 23 + 2,
                               p_dapm_cast_cfg->fast_standstill_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"slow_standstill_time_ms\"", 23 + 2,
                               p_dapm_cast_cfg->slow_standstill_time_ms );
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nb_pulses_release_fast_standstill\"", 33 + 2,
                              p_dapm_cast_cfg->nb_pulses_release_fast_standstill );
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nb_pulses_release_slow_standstill\"", 33 + 2,
                              p_dapm_cast_cfg->nb_pulses_release_slow_standstill );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cycle_time_ms\"", 13 + 2,
                               p_dapm_cast_cfg->cycle_time_ms );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_swof_cfg_S*/
#if (F_DAS_SWOF_1 == F_DAS_ON)
void JSON_EncDAPM_swof_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_swof_cfg_S* p_dapm_swof_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_steer_moment_10th_nm\"", 24 + 2,
                               p_dapm_swof_cfg->max_steer_moment_10th_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_u16f\"", 20 + 2,
                               p_dapm_swof_cfg->max_wheel_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_vel_u16f_s\"", 26 + 2,
                               p_dapm_swof_cfg->max_wheel_angle_vel_u16f_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_offset_u16f\"", 27 + 2,
                               p_dapm_swof_cfg->max_wheel_angle_offset_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_delta_offset_to_store_u16f\"", 30 + 2,
                               p_dapm_swof_cfg->min_delta_offset_to_store_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_veh_speed_kmh\"", 17 + 2,
                              p_dapm_swof_cfg->min_veh_speed_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_veh_speed_to_store_kmh\"", 26 + 2,
                              p_dapm_swof_cfg->min_veh_speed_to_store_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_veh_speed_to_store_kmh\"", 26 + 2,
                              p_dapm_swof_cfg->max_veh_speed_to_store_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_swof_cfg->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SWOF_1 == F_DAS_ON) */

/*KEY: DAPM_wcca_cfg_ratio_left_right_x1_S*/
void JSON_EncDAPM_wcca_cfg_ratio_left_right_x1_S( u8 *p,
                                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                                  const bool_T is_array_but_not_first_member,
                                                  const struct DAPM_wcca_cfg_ratio_left_right_x1_S* p_dapm_wcca_cfg_ratio_left_right_x1 )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_value\"", 9 + 2,
                               p_dapm_wcca_cfg_ratio_left_right_x1->min_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_value\"", 9 + 2,
                               p_dapm_wcca_cfg_ratio_left_right_x1->max_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_driven_way_m\"", 16 + 2,
                               p_dapm_wcca_cfg_ratio_left_right_x1->min_driven_way_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_yaw_rate_grad\"", 17 + 2,
                               p_dapm_wcca_cfg_ratio_left_right_x1->max_yaw_rate_grad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_grad\"", 20 + 2,
                               p_dapm_wcca_cfg_ratio_left_right_x1->max_wheel_angle_grad );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_kmh\"", 13 + 2,
                              p_dapm_wcca_cfg_ratio_left_right_x1->min_speed_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_kmh\"", 13 + 2,
                              p_dapm_wcca_cfg_ratio_left_right_x1->max_speed_kmh );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_wcca_cfg_abs_circum_x2_S*/
void JSON_EncDAPM_wcca_cfg_abs_circum_x2_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct DAPM_wcca_cfg_abs_circum_x2_S* p_dapm_wcca_cfg_abs_circum_x2 )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_value\"", 9 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->min_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_value\"", 9 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->max_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_yaw_rate_grad\"", 17 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->min_yaw_rate_grad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_yaw_rate_grad\"", 17 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->max_yaw_rate_grad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_calc_steps\"", 14 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->min_calc_steps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_force_100th_m_rad_s_2\"", 25 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->max_force_100th_m_rad_s_2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_delta_speed_100th_m_s\"", 25 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->max_delta_speed_100th_m_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"speed_factor\"", 12 + 2,
                               p_dapm_wcca_cfg_abs_circum_x2->speed_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_kmh\"", 13 + 2,
                              p_dapm_wcca_cfg_abs_circum_x2->min_speed_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_kmh\"", 13 + 2,
                              p_dapm_wcca_cfg_abs_circum_x2->max_speed_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_bins\"", 8 + 2,
                              p_dapm_wcca_cfg_abs_circum_x2->min_bins );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_wcca_cfg_avrg_calc_S*/
void JSON_EncDAPM_wcca_cfg_avrg_calc_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct DAPM_wcca_cfg_avrg_calc_S* p_dapm_wcca_cfg_avrg_calc )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"req_diff_reset_mm\"", 17 + 2,
                               p_dapm_wcca_cfg_avrg_calc->req_diff_reset_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cnt_wheel_circum_min\"", 20 + 2,
                              p_dapm_wcca_cfg_avrg_calc->cnt_wheel_circum_min );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cnt_wheel_circum_max\"", 20 + 2,
                              p_dapm_wcca_cfg_avrg_calc->cnt_wheel_circum_max );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_10thpercent\"", 18 + 2,
                              p_dapm_wcca_cfg_avrg_calc->safety_10thpercent );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_wheel_circum_deviation_mm\"", 29 + 2,
                              p_dapm_wcca_cfg_avrg_calc->min_wheel_circum_deviation_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"req_cnt_reset\"", 13 + 2,
                              p_dapm_wcca_cfg_avrg_calc->req_cnt_reset );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_wcca_cfg_S*/
#if (F_DAS_WCCA_1 == F_DAS_ON)
void JSON_EncDAPM_wcca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_wcca_cfg_S* p_dapm_wcca_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_x1\"", 6 + 2);

    JSON_EncDAPM_wcca_cfg_ratio_left_right_x1_S( p, p_fill_info, FALSE,
                                                 &p_dapm_wcca_cfg->cfg_x1 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_x2\"", 6 + 2);

    JSON_EncDAPM_wcca_cfg_abs_circum_x2_S( p, p_fill_info, FALSE,
                                           &p_dapm_wcca_cfg->cfg_x2 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_avg\"", 7 + 2);

    JSON_EncDAPM_wcca_cfg_avrg_calc_S( p, p_fill_info, FALSE,
                                       &p_dapm_wcca_cfg->cfg_avg );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"track_width_offset_mm\"", 21 + 2,
                                p_dapm_wcca_cfg->track_width_offset_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_avg_calc\"", 15 + 2,
                              p_dapm_wcca_cfg->enable_avg_calc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"calc_weight\"", 11 + 2,
                              p_dapm_wcca_cfg->calc_weight );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_WCCA_1 == F_DAS_ON) */

/*KEY: DAPM_ooca_cfg_S*/
void JSON_EncDAPM_ooca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ooca_cfg_S* p_dapm_ooca_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_SWOF_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"swof_cfg\"", 8 + 2);

    JSON_EncDAPM_swof_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_ooca_cfg->swof_cfg );
#endif
#if (F_DAS_WCCA_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"wcca_cfg\"", 8 + 2);

    JSON_EncDAPM_wcca_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_ooca_cfg->wcca_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ooca_estimation_mode\"", 20 + 2,
                              p_dapm_ooca_cfg->ooca_estimation_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_ooca_cfg->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_odoc_adjustment_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_adjustment_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct DAPM_odoc_adjustment_cfg_S* p_dapm_odoc_adjustment_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_angle_allowed\"", 17 + 2,
                               p_dapm_odoc_adjustment_cfg->max_angle_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"adj_min_angle_allowed\"", 21 + 2,
                               p_dapm_odoc_adjustment_cfg->adj_min_angle_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"adj_min_velocity_time_ms\"", 24 + 2,
                               p_dapm_odoc_adjustment_cfg->adj_min_velocity_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"adj_task_cnt_sample_time_ms\"", 27 + 2,
                               p_dapm_odoc_adjustment_cfg->adj_task_cnt_sample_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"adj_max_task_cnt_time_ms\"", 24 + 2,
                               p_dapm_odoc_adjustment_cfg->adj_max_task_cnt_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"adj_min_pulses\"", 14 + 2,
                              p_dapm_odoc_adjustment_cfg->adj_min_pulses );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_odoc_adjustment_cfg->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_int_veh_cfg_S*/
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_int_veh_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_odoc_int_veh_cfg_S* p_dapm_odoc_int_veh_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"odom_max_wheel_pulse_front\"", 26 + 2,
                               p_dapm_odoc_int_veh_cfg->odom_max_wheel_pulse_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"odom_max_wheel_pulse_rear\"", 25 + 2,
                               p_dapm_odoc_int_veh_cfg->odom_max_wheel_pulse_rear );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"track_width_offset_rear_mm\"", 26 + 2,
                                p_dapm_odoc_int_veh_cfg->track_width_offset_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_veh_ang_correction_si16f\"", 28 + 2,
                                p_dapm_odoc_int_veh_cfg->max_veh_ang_correction_si16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"odom_pulses_per_rotation_front\"", 30 + 2,
                               p_dapm_odoc_int_veh_cfg->odom_pulses_per_rotation_front );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"odom_pulses_per_rotation_rear\"", 29 + 2,
                               p_dapm_odoc_int_veh_cfg->odom_pulses_per_rotation_rear );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_wheel_circum_mm\"", 19 + 2,
                               p_dapm_odoc_int_veh_cfg->min_wheel_circum_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_circum_mm\"", 19 + 2,
                               p_dapm_odoc_int_veh_cfg->max_wheel_circum_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"motion_model\"", 12 + 2,
                              p_dapm_odoc_int_veh_cfg->motion_model );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wheel_angle_delay_ms\"", 20 + 2,
                              p_dapm_odoc_int_veh_cfg->wheel_angle_delay_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_to_use_yawrate_kph\"", 28 + 2,
                              p_dapm_odoc_int_veh_cfg->min_speed_to_use_yawrate_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_to_use_mech_odom_kph\"", 30 + 2,
                              p_dapm_odoc_int_veh_cfg->max_speed_to_use_mech_odom_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odoc_ext_veh_pos_cfg_S*/
void JSON_EncDAPM_odoc_ext_veh_pos_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct DAPM_odoc_ext_veh_pos_cfg_S* p_dapm_odoc_ext_veh_pos_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi32( p, p_fill_info, member_id, 
                                "\"min_val_x_mm\"", 12 + 2,
                                p_dapm_odoc_ext_veh_pos_cfg->min_val_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi32( p, p_fill_info, member_id, 
                                "\"min_val_y_mm\"", 12 + 2,
                                p_dapm_odoc_ext_veh_pos_cfg->min_val_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_val_x_mm\"", 12 + 2,
                               p_dapm_odoc_ext_veh_pos_cfg->max_val_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_val_y_mm\"", 12 + 2,
                               p_dapm_odoc_ext_veh_pos_cfg->max_val_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"handle_overflow\"", 15 + 2,
                              p_dapm_odoc_ext_veh_pos_cfg->handle_overflow );

    member_id++;
    SPOC_JsnHlpAddToBuffersi32( p, p_fill_info, member_id, 
                                "\"min_val_z_mm\"", 12 + 2,
                                p_dapm_odoc_ext_veh_pos_cfg->min_val_z_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_val_z_mm\"", 12 + 2,
                               p_dapm_odoc_ext_veh_pos_cfg->max_val_z_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_odoc_ext_veh_cfg_S*/
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
void JSON_EncDAPM_odoc_ext_veh_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DAPM_odoc_ext_veh_cfg_S* p_dapm_odoc_ext_veh_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ext_veh_pos_cfg\"", 15 + 2);

    JSON_EncDAPM_odoc_ext_veh_pos_cfg_S( p, p_fill_info, FALSE,
                                         &p_dapm_odoc_ext_veh_cfg->ext_veh_pos_cfg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_dr_dir_available\"", 19 + 2,
                              p_dapm_odoc_ext_veh_cfg->is_dr_dir_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_standstill_available\"", 23 + 2,
                              p_dapm_odoc_ext_veh_cfg->is_standstill_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_warn_dir_available\"", 21 + 2,
                              p_dapm_odoc_ext_veh_cfg->is_warn_dir_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_release_slow_stndstl_mm\"", 31 + 2,
                              p_dapm_odoc_ext_veh_cfg->dist_to_release_slow_stndstl_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_release_fast_stndstl_mm\"", 31 + 2,
                              p_dapm_odoc_ext_veh_cfg->dist_to_release_fast_stndstl_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

/*KEY: DAPM_odom_cfg_S*/
void JSON_EncDAPM_odom_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_odom_cfg_S* p_dapm_odom_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"drdi_cfg\"", 8 + 2);

    JSON_EncDAPM_drdi_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_odom_cfg->drdi_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cast_cfg\"", 8 + 2);

    JSON_EncDAPM_cast_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_odom_cfg->cast_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ooca_cfg\"", 8 + 2);

    JSON_EncDAPM_ooca_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_odom_cfg->ooca_cfg );
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"adj_cfg\"", 7 + 2);

    JSON_EncDAPM_odoc_adjustment_cfg_S( p, p_fill_info, FALSE,
                                        &p_dapm_odom_cfg->adj_cfg );
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"int_veh_cfg\"", 11 + 2);

    JSON_EncDAPM_odoc_int_veh_cfg_S( p, p_fill_info, FALSE,
                                     &p_dapm_odom_cfg->int_veh_cfg );
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ext_veh_cfg\"", 11 + 2);

    JSON_EncDAPM_odoc_ext_veh_cfg_S( p, p_fill_info, FALSE,
                                     &p_dapm_odom_cfg->ext_veh_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_sime_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_sime_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sime_cfg_S* p_dapm_sime_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"par_min_length_cumulated_cm\"", 27 + 2,
                                p_dapm_sime_cfg->par_min_length_cumulated_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"perp_min_length_cumulated_cm\"", 28 + 2,
                                p_dapm_sime_cfg->perp_min_length_cumulated_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"height_cl_dist_x_offset_cm\"", 26 + 2,
                                p_dapm_sime_cfg->height_cl_dist_x_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"height_cl_dist_x_offset_hd_cm\"", 29 + 2,
                                p_dapm_sime_cfg->height_cl_dist_x_offset_hd_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_to_detect_perp_parking\"", 26 + 2,
                               p_dapm_sime_cfg->ang_to_detect_perp_parking );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ang_max_orient_passing_u16f\"", 27 + 2,
                               p_dapm_sime_cfg->ang_max_orient_passing_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_sigma_mm\"", 12 + 2,
                               p_dapm_sime_cfg->max_sigma_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_beside_low_all_feat_curb\"", 27 + 2,
                              p_dapm_sime_cfg->is_beside_low_all_feat_curb );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"par_curb_perc_high_points\"", 25 + 2,
                              p_dapm_sime_cfg->par_curb_perc_high_points );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"scar_par_filter_depth_offset_mm\"", 31 + 2,
                               p_dapm_sime_cfg->scar_par_filter_depth_offset_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"scar_per_filter_depth_offset_mm\"", 31 + 2,
                               p_dapm_sime_cfg->scar_per_filter_depth_offset_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sdet_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_sdet_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sdet_cfg_S* p_dapm_sdet_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"virtual_slot_len_offset_perp_cm\"", 31 + 2,
                                p_dapm_sdet_cfg->virtual_slot_len_offset_perp_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"virtual_slot_len_offset_par_cm\"", 30 + 2,
                                p_dapm_sdet_cfg->virtual_slot_len_offset_par_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"side_search_front_extension_mm\"", 30 + 2,
                                p_dapm_sdet_cfg->side_search_front_extension_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"front_search_front_extension_mm\"", 31 + 2,
                                p_dapm_sdet_cfg->front_search_front_extension_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"front_search_side_extension_mm\"", 30 + 2,
                                p_dapm_sdet_cfg->front_search_side_extension_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"side_passing_distance_max_mm\"", 28 + 2,
                                p_dapm_sdet_cfg->side_passing_distance_max_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"side_allowed_slot_len_max_mm\"", 28 + 2,
                                p_dapm_sdet_cfg->side_allowed_slot_len_max_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rear_axle_rear_sensor_dist_mm\"", 29 + 2,
                                p_dapm_sdet_cfg->rear_axle_rear_sensor_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"low_to_high_perp_pass_min_mm\"", 28 + 2,
                                p_dapm_sdet_cfg->low_to_high_perp_pass_min_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"garage_allowed_slot_len_max_mm\"", 30 + 2,
                                p_dapm_sdet_cfg->garage_allowed_slot_len_max_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"curve_detection_delta_ang_u16f\"", 30 + 2,
                               p_dapm_sdet_cfg->curve_detection_delta_ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_pass_radius_virt_slot_mm\"", 28 + 2,
                               p_dapm_sdet_cfg->min_pass_radius_virt_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"curve_detection_distance_dm\"", 27 + 2,
                              p_dapm_sdet_cfg->curve_detection_distance_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"side_velocity_slot_det_par_max\"", 30 + 2,
                              p_dapm_sdet_cfg->side_velocity_slot_det_par_max );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"side_velocity_slot_det_per_max\"", 30 + 2,
                              p_dapm_sdet_cfg->side_velocity_slot_det_per_max );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"side_search_x_ext_par_holslot_mm\"", 32 + 2,
                                p_dapm_sdet_cfg->side_search_x_ext_par_holslot_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"side_search_x_ext_per_holslot_mm\"", 32 + 2,
                                p_dapm_sdet_cfg->side_search_x_ext_per_holslot_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_srem_cfg_S*/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void JSON_EncDAPM_srem_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_srem_cfg_S* p_dapm_srem_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"boundary_par_max_dist_obj_mm\"", 28 + 2,
                                p_dapm_srem_cfg->boundary_par_max_dist_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"par_os_to_delay_report_slot_mm\"", 30 + 2,
                                p_dapm_srem_cfg->par_os_to_delay_report_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"perp_os_to_delay_report_slot_mm\"", 31 + 2,
                                p_dapm_srem_cfg->perp_os_to_delay_report_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_len_of_slot_obj_mm\"", 22 + 2,
                                p_dapm_srem_cfg->min_len_of_slot_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_ang_opp_start_u16f\"", 22 + 2,
                               p_dapm_srem_cfg->max_ang_opp_start_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"orient_uncertainty_u16f\"", 23 + 2,
                               p_dapm_srem_cfg->orient_uncertainty_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"classify_obj_small_max_len_mm\"", 29 + 2,
                               p_dapm_srem_cfg->classify_obj_small_max_len_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"seg_len_face_mm\"", 15 + 2,
                               p_dapm_srem_cfg->seg_len_face_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"end_offset_tiltout_end_dm\"", 25 + 2,
                               p_dapm_srem_cfg->end_offset_tiltout_end_dm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"start_offset_tiltout_end_dm\"", 27 + 2,
                               p_dapm_srem_cfg->start_offset_tiltout_end_dm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"end_offset_tiltout_start_dm\"", 27 + 2,
                               p_dapm_srem_cfg->end_offset_tiltout_start_dm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"start_offset_tiltout_start_dm\"", 29 + 2,
                               p_dapm_srem_cfg->start_offset_tiltout_start_dm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_y_dist_rem_dm\"", 17 + 2,
                               p_dapm_srem_cfg->max_y_dist_rem_dm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"offset_slot_start_uls_cm\"", 24 + 2,
                               p_dapm_srem_cfg->offset_slot_start_uls_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"offset_slot_end_uls_cm\"", 22 + 2,
                               p_dapm_srem_cfg->offset_slot_end_uls_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rem_dist_horizontal_dm\"", 22 + 2,
                              p_dapm_srem_cfg->rem_dist_horizontal_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"front_sens_clear_dist_cm\"", 24 + 2,
                              p_dapm_srem_cfg->front_sens_clear_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"back_sens_clear_dist_cm\"", 23 + 2,
                              p_dapm_srem_cfg->back_sens_clear_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"quality_depth_line_mm\"", 21 + 2,
                              p_dapm_srem_cfg->quality_depth_line_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_pts_lin_depth\"", 17 + 2,
                              p_dapm_srem_cfg->num_pts_lin_depth );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"length_to_reduce_quality_dm\"", 27 + 2,
                              p_dapm_srem_cfg->length_to_reduce_quality_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reduced_quality_depth_line_mm\"", 29 + 2,
                              p_dapm_srem_cfg->reduced_quality_depth_line_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dx_vseg_dm\"", 14 + 2,
                              p_dapm_srem_cfg->max_dx_vseg_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"exclude_thresh_corner_dm\"", 24 + 2,
                              p_dapm_srem_cfg->exclude_thresh_corner_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"face_uncertainty_cm\"", 19 + 2,
                              p_dapm_srem_cfg->face_uncertainty_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"edge_uncertainty_cm\"", 19 + 2,
                              p_dapm_srem_cfg->edge_uncertainty_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_to_contour_cm\"", 22 + 2,
                              p_dapm_srem_cfg->min_dist_to_contour_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cons_curb_as_opp_side\"", 21 + 2,
                              p_dapm_srem_cfg->cons_curb_as_opp_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_obj_conf_big_rem\"", 20 + 2,
                              p_dapm_srem_cfg->min_obj_conf_big_rem );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_slot_suppressed_on_low_obj\"", 29 + 2,
                              p_dapm_srem_cfg->is_slot_suppressed_on_low_obj );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"classify_max_small_len_side_mm\"", 30 + 2,
                               p_dapm_srem_cfg->classify_max_small_len_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_depth_search_area_mm\"", 24 + 2,
                               p_dapm_srem_cfg->min_depth_search_area_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"scar_par_fil_start_end_off_mm\"", 29 + 2,
                               p_dapm_srem_cfg->scar_par_fil_start_end_off_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"scar_per_fil_start_end_off_mm\"", 29 + 2,
                               p_dapm_srem_cfg->scar_per_fil_start_end_off_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"per_filter_deep_inside_slot_mm\"", 30 + 2,
                               p_dapm_srem_cfg->per_filter_deep_inside_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"detect_inside_HS_first_detect_mm\"", 32 + 2,
                               p_dapm_srem_cfg->detect_inside_HS_first_detect_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

/*KEY: DAPM_sout_cfg_S*/
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
void JSON_EncDAPM_sout_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_sout_cfg_S* p_dapm_sout_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pa_min_length_offset_offer_mm\"", 29 + 2,
                                p_dapm_sout_cfg->pa_min_length_offset_offer_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pe_sa_width_mm\"", 14 + 2,
                                p_dapm_sout_cfg->pe_sa_width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"pe_sa_y_offset_tobj_mm\"", 22 + 2,
                               p_dapm_sout_cfg->pe_sa_y_offset_tobj_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pe_veh_cont_filter_seg_dist_cm\"", 30 + 2,
                              p_dapm_sout_cfg->pe_veh_cont_filter_seg_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pe_width_offset_cm\"", 18 + 2,
                              p_dapm_sout_cfg->pe_width_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pe_min_dist_no_unscanned_dm\"", 27 + 2,
                              p_dapm_sout_cfg->pe_min_dist_no_unscanned_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_opp_dm\"", 15 + 2,
                              p_dapm_sout_cfg->min_dist_opp_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pa_offset_slot_extend_cm\"", 24 + 2,
                              p_dapm_sout_cfg->pa_offset_slot_extend_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pa_max_detect_dist_f_dm\"", 23 + 2,
                              p_dapm_sout_cfg->pa_max_detect_dist_f_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pa_max_detect_dist_r_dm\"", 23 + 2,
                              p_dapm_sout_cfg->pa_max_detect_dist_r_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pa_max_stable_detect_dist_dm\"", 28 + 2,
                              p_dapm_sout_cfg->pa_max_stable_detect_dist_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"chk_low_height_opp_side\"", 23 + 2,
                              p_dapm_sout_cfg->chk_low_height_opp_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_slot_suppress_oppo_side\"", 26 + 2,
                              p_dapm_sout_cfg->is_slot_suppress_oppo_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_par_slot_oppo_side_unsharp\"", 29 + 2,
                              p_dapm_sout_cfg->is_par_slot_oppo_side_unsharp );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_sout_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"parkout_fishbone_restrict_side\"", 30 + 2,
                              p_dapm_sout_cfg->parkout_fishbone_restrict_side );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_para_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_aligned_para_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_past_aligned_para_cfg_S* p_dapm_past_aligned_para_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_slot_length_offset_obj_mm\"", 29 + 2,
                                p_dapm_past_aligned_para_cfg->min_slot_length_offset_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_slot_length_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_para_cfg->min_slot_length_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_sef_obj_mm\"", 21 + 2,
                                p_dapm_past_aligned_para_cfg->max_offset_sef_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_sef_mark_mm\"", 22 + 2,
                                p_dapm_past_aligned_para_cfg->max_offset_sef_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_offset_entr_mm\"", 18 + 2,
                                p_dapm_past_aligned_para_cfg->min_offset_entr_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_entr_obj_mm\"", 22 + 2,
                                p_dapm_past_aligned_para_cfg->max_offset_entr_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_entr_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_para_cfg->max_offset_entr_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_offset_entr_obj_mm\"", 25 + 2,
                                p_dapm_past_aligned_para_cfg->target_offset_entr_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"dist_pref_object_big_slot_mm\"", 28 + 2,
                                p_dapm_past_aligned_para_cfg->dist_pref_object_big_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wheel_curb_mm\"", 22 + 2,
                                p_dapm_past_aligned_para_cfg->min_dist_wheel_curb_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wall_driver_side_mm\"", 28 + 2,
                                p_dapm_past_aligned_para_cfg->min_dist_wall_driver_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wall_passenger_side_mm\"", 31 + 2,
                                p_dapm_past_aligned_para_cfg->min_dist_wall_passenger_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wall_front_rear_mm\"", 27 + 2,
                                p_dapm_past_aligned_para_cfg->min_dist_wall_front_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_objects_with_marks_mm\"", 30 + 2,
                                p_dapm_past_aligned_para_cfg->min_dist_objects_with_marks_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_offset_entr_mark_mm\"", 26 + 2,
                                p_dapm_past_aligned_para_cfg->target_offset_entr_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_slot_length_mark_mm\"", 23 + 2,
                               p_dapm_past_aligned_para_cfg->max_slot_length_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"para_align_percent\"", 18 + 2,
                               p_dapm_past_aligned_para_cfg->para_align_percent );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prefer_align_end\"", 16 + 2,
                              p_dapm_past_aligned_para_cfg->prefer_align_end );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_without_start\"", 24 + 2,
                              p_dapm_past_aligned_para_cfg->allow_slot_without_start );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_without_end\"", 22 + 2,
                              p_dapm_past_aligned_para_cfg->allow_slot_without_end );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_pref_dist_curb_mm\"", 21 + 2,
                               p_dapm_past_aligned_para_cfg->min_pref_dist_curb_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_offset_entr_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_para_cfg->min_offset_entr_mark_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_aligned_perp_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_aligned_perp_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct DAPM_past_aligned_perp_cfg_S* p_dapm_past_aligned_perp_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_slot_length_offset_obj_mm\"", 29 + 2,
                                p_dapm_past_aligned_perp_cfg->min_slot_length_offset_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_slot_length_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_perp_cfg->min_slot_length_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_sef_obj_mm\"", 21 + 2,
                                p_dapm_past_aligned_perp_cfg->max_offset_sef_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_sef_mark_mm\"", 22 + 2,
                                p_dapm_past_aligned_perp_cfg->max_offset_sef_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_offset_entr_mm\"", 18 + 2,
                                p_dapm_past_aligned_perp_cfg->min_offset_entr_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_entr_obj_mm\"", 22 + 2,
                                p_dapm_past_aligned_perp_cfg->max_offset_entr_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_offset_entr_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_perp_cfg->max_offset_entr_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_offset_entr_obj_mm\"", 25 + 2,
                                p_dapm_past_aligned_perp_cfg->target_offset_entr_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"dist_pref_object_big_slot_mm\"", 28 + 2,
                                p_dapm_past_aligned_perp_cfg->dist_pref_object_big_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wheel_curb_mm\"", 22 + 2,
                                p_dapm_past_aligned_perp_cfg->min_dist_wheel_curb_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wall_driver_side_mm\"", 28 + 2,
                                p_dapm_past_aligned_perp_cfg->min_dist_wall_driver_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_wall_passenger_side_mm\"", 31 + 2,
                                p_dapm_past_aligned_perp_cfg->min_dist_wall_passenger_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_objects_with_marks_mm\"", 30 + 2,
                                p_dapm_past_aligned_perp_cfg->min_dist_objects_with_marks_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_offset_entr_mark_mm\"", 26 + 2,
                                p_dapm_past_aligned_perp_cfg->target_offset_entr_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_slot_length_mark_mm\"", 23 + 2,
                               p_dapm_past_aligned_perp_cfg->max_slot_length_mark_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_without_start\"", 24 + 2,
                              p_dapm_past_aligned_perp_cfg->allow_slot_without_start );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_without_end\"", 22 + 2,
                              p_dapm_past_aligned_perp_cfg->allow_slot_without_end );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_wall_rear_mm\"", 21 + 2,
                               p_dapm_past_aligned_perp_cfg->min_dist_wall_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_wall_front_mm\"", 22 + 2,
                               p_dapm_past_aligned_perp_cfg->min_dist_wall_front_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_pref_dist_curb_mm\"", 21 + 2,
                               p_dapm_past_aligned_perp_cfg->min_pref_dist_curb_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_offset_entr_mark_mm\"", 23 + 2,
                                p_dapm_past_aligned_perp_cfg->min_offset_entr_mark_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_past_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_past_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_past_cfg_S* p_dapm_past_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"parallel\"", 8 + 2);

    JSON_EncDAPM_past_aligned_para_cfg_S( p, p_fill_info, FALSE,
                                          &p_dapm_past_cfg->parallel );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"perpendicular\"", 13 + 2);

    JSON_EncDAPM_past_aligned_perp_cfg_S( p, p_fill_info, FALSE,
                                          &p_dapm_past_cfg->perpendicular );
#endif

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_flank_park_out_mm\"", 26 + 2,
                                p_dapm_past_cfg->min_dist_flank_park_out_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_max_slot_depth_mm\"", 21 + 2,
                                p_dapm_past_cfg->gar_max_slot_depth_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_min_length_center_align_mm\"", 30 + 2,
                                p_dapm_past_cfg->gar_min_length_center_align_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_min_length_auto_align_mm\"", 28 + 2,
                                p_dapm_past_cfg->gar_min_length_auto_align_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_dist_driver_side_mm\"", 23 + 2,
                                p_dapm_past_cfg->gar_dist_driver_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_dist_passenger_side_mm\"", 26 + 2,
                                p_dapm_past_cfg->gar_dist_passenger_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_max_offset_entr_mm\"", 22 + 2,
                                p_dapm_past_cfg->gar_max_offset_entr_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_min_dist_driver_side_mm\"", 27 + 2,
                                p_dapm_past_cfg->gar_min_dist_driver_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_min_dist_passenger_side_mm\"", 30 + 2,
                                p_dapm_past_cfg->gar_min_dist_passenger_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gar_min_dist_front_rear_mm\"", 26 + 2,
                                p_dapm_past_cfg->gar_min_dist_front_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"para_max_depth_end_mm\"", 21 + 2,
                                p_dapm_past_cfg->para_max_depth_end_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"perp_max_offset_entr_update_mm\"", 30 + 2,
                                p_dapm_past_cfg->perp_max_offset_entr_update_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"perp_max_slot_length_obj_mm\"", 27 + 2,
                               p_dapm_past_cfg->perp_max_slot_length_obj_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"front_max_allowed_slot_len_mm\"", 29 + 2,
                                p_dapm_past_cfg->front_max_allowed_slot_len_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_length_big_dive_in_slot_mm\"", 30 + 2,
                                p_dapm_past_cfg->min_length_big_dive_in_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_both_mark_and_obj\"", 28 + 2,
                              p_dapm_past_cfg->allow_slot_both_mark_and_obj );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"para_allow_slot_only_small_obj\"", 30 + 2,
                              p_dapm_past_cfg->para_allow_slot_only_small_obj );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"para_allow_slot_without_big_end\"", 31 + 2,
                              p_dapm_past_cfg->para_allow_slot_without_big_end );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"para_allow_without_side_obj\"", 27 + 2,
                              p_dapm_past_cfg->para_allow_without_side_obj );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"gar_allow_center_pos_auto_align\"", 31 + 2,
                              p_dapm_past_cfg->gar_allow_center_pos_auto_align );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perp_align_depth\"", 16 + 2,
                              p_dapm_past_cfg->perp_align_depth );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_past_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"peb_min_dist_pillar_mm\"", 22 + 2,
                               p_dapm_past_cfg->peb_min_dist_pillar_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_long_park_out_mm\"", 25 + 2,
                                p_dapm_past_cfg->min_dist_long_park_out_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perp_mark_fishbone_relaxed_cond\"", 31 + 2,
                              p_dapm_past_cfg->perp_mark_fishbone_relaxed_cond );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pab_min_dist_axle_stopper_mm\"", 28 + 2,
                                p_dapm_past_cfg->pab_min_dist_axle_stopper_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_psma_cfg_s*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_psma_cfg_s( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_psma_cfg_s* p_dapm_psma_cfg_s )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"garage_report_range_max_mm\"", 26 + 2,
                                p_dapm_psma_cfg_s->garage_report_range_max_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"garage_report_width_max_mm\"", 26 + 2,
                                p_dapm_psma_cfg_s->garage_report_width_max_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_para_af_sl_end_cm\"", 26 + 2,
                               p_dapm_psma_cfg_s->max_dist_para_af_sl_end_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_perp_af_sl_end_cm\"", 26 + 2,
                               p_dapm_psma_cfg_s->max_dist_perp_af_sl_end_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_delta_veh_angle_perp_u16f\"", 29 + 2,
                               p_dapm_psma_cfg_s->max_delta_veh_angle_perp_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slots_at_standstill\"", 25 + 2,
                              p_dapm_psma_cfg_s->allow_slots_at_standstill );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_objstart_short\"", 25 + 2,
                              p_dapm_psma_cfg_s->allow_slot_objstart_short );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slot_objend_short\"", 23 + 2,
                              p_dapm_psma_cfg_s->allow_slot_objend_short );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_psma_cfg_s->reserve1 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_coni_cfg_S*/
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
void JSON_EncDAPM_coni_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_coni_cfg_S* p_dapm_coni_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bbox_slot_type_classification\"", 29 + 2,
                              p_dapm_coni_cfg->bbox_slot_type_classification );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slots_2_non_veh_obj_par\"", 29 + 2,
                              p_dapm_coni_cfg->allow_slots_2_non_veh_obj_par );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slots_2_non_veh_obj_per\"", 29 + 2,
                              p_dapm_coni_cfg->allow_slots_2_non_veh_obj_per );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON) */

/*KEY: DAPM_film_cfg_S*/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void JSON_EncDAPM_film_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_film_cfg_S* p_dapm_film_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sime_cfg\"", 8 + 2);

    JSON_EncDAPM_sime_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->sime_cfg );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sdet_cfg\"", 8 + 2);

    JSON_EncDAPM_sdet_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->sdet_cfg );
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"srem_cfg\"", 8 + 2);

    JSON_EncDAPM_srem_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->srem_cfg );
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sout_cfg\"", 8 + 2);

    JSON_EncDAPM_sout_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->sout_cfg );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"past_cfg\"", 8 + 2);

    JSON_EncDAPM_past_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->past_cfg );
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"psma_cfg\"", 8 + 2);

    JSON_EncDAPM_psma_cfg_s( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->psma_cfg );
#endif
#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"coni_cfg\"", 8 + 2);

    JSON_EncDAPM_coni_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_film_cfg->coni_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter\"", 17 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_film_cfg->sensor_src_filter );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"charging_pad_pos_x_mm\"", 21 + 2,
                                p_dapm_film_cfg->charging_pad_pos_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"charging_pad_pos_y_mm\"", 21 + 2,
                                p_dapm_film_cfg->charging_pad_pos_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"temp_threshold_low2high\"", 23 + 2,
                               p_dapm_film_cfg->temp_threshold_low2high );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_front_slot_on_laser\"", 26 + 2,
                              p_dapm_film_cfg->enable_front_slot_on_laser );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"garage_velocity_slot_det_max\"", 28 + 2,
                              p_dapm_film_cfg->garage_velocity_slot_det_max );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"treat_unknown_as_low\"", 20 + 2,
                              p_dapm_film_cfg->treat_unknown_as_low );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_in_slot_restricted_HS_offer\"", 31 + 2,
                              p_dapm_film_cfg->obj_in_slot_restricted_HS_offer );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

/*KEY: DAPM_pipo_cfg_S*/
#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
void JSON_EncDAPM_pipo_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_pipo_cfg_S* p_dapm_pipo_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"curv2_ipo_width_v1_100th_km\"", 27 + 2,
                                p_dapm_pipo_cfg->curv2_ipo_width_v1_100th_km );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"curv2_ipo_width_v2_100th_km\"", 27 + 2,
                                p_dapm_pipo_cfg->curv2_ipo_width_v2_100th_km );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"curv2_ipo_width_b1_cm\"", 21 + 2,
                              p_dapm_pipo_cfg->curv2_ipo_width_b1_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"curv2_ipo_width_b2_cm\"", 21 + 2,
                              p_dapm_pipo_cfg->curv2_ipo_width_b2_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_paco_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_paco_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_paco_cfg_S* p_dapm_paco_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"veh_vel_tbl_100th_kmh\"", 21 + 2,
                                     &p_dapm_paco_cfg->veh_vel_tbl_100th_kmh[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"veh_vel_tbl_100th_kmh_bda\"", 25 + 2,
                                     &p_dapm_paco_cfg->veh_vel_tbl_100th_kmh_bda[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"pole_tbl\"", 8 + 2,
                                    &p_dapm_paco_cfg->pole_tbl[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"pole_tbl_bda\"", 12 + 2,
                                    &p_dapm_paco_cfg->pole_tbl_bda[0],
                                    5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_paco_ext_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_paco_ext_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DAPM_paco_ext_cfg_S* p_dapm_paco_ext_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"veh_vel_tbl_100th_kmh\"", 21 + 2,
                                     &p_dapm_paco_ext_cfg->veh_vel_tbl_100th_kmh[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"veh_vel_tbl_100th_kmh_bda\"", 25 + 2,
                                     &p_dapm_paco_ext_cfg->veh_vel_tbl_100th_kmh_bda[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pole_tbl\"", 8 + 2,
                                     &p_dapm_paco_ext_cfg->pole_tbl[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pole_tbl_bda\"", 12 + 2,
                                     &p_dapm_paco_ext_cfg->pole_tbl_bda[0],
                                     5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_strf_cfg_S*/
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_strf_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_strf_cfg_S* p_dapm_strf_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gain_p_1024th_s\"", 15 + 2,
                                p_dapm_strf_cfg->gain_p_1024th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"time_to_reach_target_ms\"", 23 + 2,
                                p_dapm_strf_cfg->time_to_reach_target_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"overshoot_wheel_ang_u16f\"", 24 + 2,
                               p_dapm_strf_cfg->overshoot_wheel_ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tol_tgt_wheel_ang_u16f\"", 22 + 2,
                               p_dapm_strf_cfg->tol_tgt_wheel_ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tol_tgt_wheel_ang2_u16f\"", 23 + 2,
                               p_dapm_strf_cfg->tol_tgt_wheel_ang2_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cooperative_steering_gain\"", 25 + 2,
                              p_dapm_strf_cfg->cooperative_steering_gain );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_torc_config_S*/
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
void JSON_EncDAPM_torc_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct DAPM_torc_config_S* p_dapm_torc_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gain_p\"", 6 + 2,
                                p_dapm_torc_config->gain_p );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gain_i\"", 6 + 2,
                                p_dapm_torc_config->gain_i );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gain_d\"", 6 + 2,
                                p_dapm_torc_config->gain_d );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gain_i_standstill\"", 17 + 2,
                                p_dapm_torc_config->gain_i_standstill );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"forward_gain_acc\"", 16 + 2,
                                p_dapm_torc_config->forward_gain_acc );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"forward_gain_vel\"", 16 + 2,
                                p_dapm_torc_config->forward_gain_vel );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"forward_gain_ang\"", 16 + 2,
                                p_dapm_torc_config->forward_gain_ang );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"limit_torque_output_100th_nm\"", 28 + 2,
                                p_dapm_torc_config->limit_torque_output_100th_nm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"limit_torque_change_nm_s\"", 24 + 2,
                                p_dapm_torc_config->limit_torque_change_nm_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filt_fac_d_gain_1000th\"", 22 + 2,
                               p_dapm_torc_config->filt_fac_d_gain_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filt_fac_forward_acc_1000th\"", 27 + 2,
                               p_dapm_torc_config->filt_fac_forward_acc_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"filt_fac_forward_vel_1000th\"", 27 + 2,
                               p_dapm_torc_config->filt_fac_forward_vel_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"torque_scal_fac\"", 15 + 2,
                               p_dapm_torc_config->torque_scal_fac );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"torque_finish_rate_100th_nm_s\"", 29 + 2,
                               p_dapm_torc_config->torque_finish_rate_100th_nm_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"i_part_standstill_release_dist_mm\"", 33 + 2,
                               p_dapm_torc_config->i_part_standstill_release_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tol_wa_standstill_perc\"", 22 + 2,
                              p_dapm_torc_config->tol_wa_standstill_perc );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* # if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON) */

/*KEY: DAPM_tipo_cfg_S*/
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
void JSON_EncDAPM_tipo_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_tipo_cfg_S* p_dapm_tipo_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"forecast_ms\"", 11 + 2,
                               p_dapm_tipo_cfg->forecast_ms );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON) */

/*KEY: DAPM_velc_cfg_S*/
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
void JSON_EncDAPM_velc_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_velc_cfg_S* p_dapm_velc_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_acc_mm_s2\"", 13 + 2,
                                p_dapm_velc_cfg->max_acc_mm_s2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vel_ctrl_gain_i\"", 15 + 2,
                                p_dapm_velc_cfg->vel_ctrl_gain_i );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vel_ctrl_gain_d\"", 15 + 2,
                                p_dapm_velc_cfg->vel_ctrl_gain_d );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pos_ctrl_gain_p\"", 15 + 2,
                                p_dapm_velc_cfg->pos_ctrl_gain_p );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vdyn_type\"", 9 + 2,
                              p_dapm_velc_cfg->vdyn_type );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_velc_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_pos_dev_mm\"", 14 + 2,
                                p_dapm_velc_cfg->max_pos_dev_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_i_acc_part_mm_s2\"", 20 + 2,
                                p_dapm_velc_cfg->max_i_acc_part_mm_s2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vel_ctrl_high_gain_p\"", 20 + 2,
                                p_dapm_velc_cfg->vel_ctrl_high_gain_p );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vel_ctrl_low_gain_p\"", 19 + 2,
                                p_dapm_velc_cfg->vel_ctrl_low_gain_p );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"filter_fac_vel_d_1000th\"", 23 + 2,
                                p_dapm_velc_cfg->filter_fac_vel_d_1000th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"filter_fac_pos_1000th\"", 21 + 2,
                                p_dapm_velc_cfg->filter_fac_pos_1000th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) */

/*KEY: DAPM_vpex_cfg_S*/
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
void JSON_EncDAPM_vpex_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vpex_cfg_S* p_dapm_vpex_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"j_max_mm_s3\"", 11 + 2,
                               p_dapm_vpex_cfg->j_max_mm_s3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"remain_dist_act_distance_mm\"", 27 + 2,
                               p_dapm_vpex_cfg->remain_dist_act_distance_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_standstill_time_100th_s\"", 27 + 2,
                              p_dapm_vpex_cfg->min_standstill_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"a_hold_veh_mms2\"", 15 + 2,
                                p_dapm_vpex_cfg->a_hold_veh_mms2 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) */

/*KEY: DAPM_vhac_cfg_S*/
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
void JSON_EncDAPM_vhac_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vhac_cfg_S* p_dapm_vhac_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"vel_table_100th_km_h_u16\"", 24 + 2,
                                    &p_dapm_vhac_cfg->vel_table_100th_km_h_u16[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"gain_table_1000th\"", 17 + 2,
                                    &p_dapm_vhac_cfg->gain_table_1000th[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"gain_table_tra_1000th\"", 21 + 2,
                                    &p_dapm_vhac_cfg->gain_table_tra_1000th[0],
                                    4 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON) */

/*KEY: DAPM_vctm_cfg_S*/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_vctm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_vctm_cfg_S* p_dapm_vctm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pipo_cfg\"", 8 + 2);

    JSON_EncDAPM_pipo_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->pipo_cfg );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"paco_cfg\"", 8 + 2);

    JSON_EncDAPM_paco_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->paco_cfg );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"paco_ext_cfg\"", 12 + 2);

    JSON_EncDAPM_paco_ext_cfg_S( p, p_fill_info, FALSE,
                                 &p_dapm_vctm_cfg->paco_ext_cfg );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"strf_cfg\"", 8 + 2);

    JSON_EncDAPM_strf_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->strf_cfg );
#endif
# if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"torc_cfg\"", 8 + 2);

    JSON_EncDAPM_torc_config_S( p, p_fill_info, FALSE,
                                &p_dapm_vctm_cfg->torc_cfg );
#endif
#if (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"tipo_cfg\"", 8 + 2);

    JSON_EncDAPM_tipo_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->tipo_cfg );
#endif
#if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"velc_cfg\"", 8 + 2);

    JSON_EncDAPM_velc_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->velc_cfg );
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vpex_cfg\"", 8 + 2);

    JSON_EncDAPM_vpex_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->vpex_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wa_diff_for_acc_u16f\"", 24 + 2,
                               p_dapm_vctm_cfg->max_wa_diff_for_acc_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_pos_ctrl_lag_mm\"", 19 + 2,
                               p_dapm_vctm_cfg->max_pos_ctrl_lag_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"forecast_time_ms\"", 16 + 2,
                               p_dapm_vctm_cfg->forecast_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"debounce_steer_torque_100_ms\"", 28 + 2,
                              p_dapm_vctm_cfg->debounce_steer_torque_100_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_steering_torque_10th_nm\"", 27 + 2,
                              p_dapm_vctm_cfg->max_steering_torque_10th_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_ang_ctrl_lag_u16f\"", 21 + 2,
                               p_dapm_vctm_cfg->max_ang_ctrl_lag_u16f );
#if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vhac_cfg\"", 8 + 2);

    JSON_EncDAPM_vhac_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_vctm_cfg->vhac_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_lateral_acc_mm_s2\"", 21 + 2,
                               p_dapm_vctm_cfg->max_lateral_acc_mm_s2 );
#if ((F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"a_max_mm_s2\"", 11 + 2,
                               p_dapm_vctm_cfg->a_max_mm_s2 );
#endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LONGI_PROFILE_2 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"move_off_acceleration_mm_s2\"", 27 + 2,
                                    &p_dapm_vctm_cfg->move_off_acceleration_mm_s2[0],
                                    2 );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"percentages_of_angular_vel_tbl1\"", 31 + 2,
                                   &p_dapm_vctm_cfg->percentages_of_angular_vel_tbl1[0],
                                   10 );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"percentages_of_angular_acc_tbl1\"", 31 + 2,
                                   &p_dapm_vctm_cfg->percentages_of_angular_acc_tbl1[0],
                                   10 );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"percentages_of_angular_vel_tbl2\"", 31 + 2,
                                   &p_dapm_vctm_cfg->percentages_of_angular_vel_tbl2[0],
                                   10 );
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"percentages_of_angular_acc_tbl2\"", 31 + 2,
                                   &p_dapm_vctm_cfg->percentages_of_angular_acc_tbl2[0],
                                   10 );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_iso8855_conversion\"", 25 + 2,
                              p_dapm_vctm_cfg->enable_iso8855_conversion );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steering_vel_constr_safety_factor\"", 33 + 2,
                              p_dapm_vctm_cfg->steering_vel_constr_safety_factor );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mpab_cfg_S*/
#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
void JSON_EncDAPM_mpab_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpab_cfg_S* p_dapm_mpab_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"theta_pos_ok_min_u16f\"", 21 + 2,
                               p_dapm_mpab_cfg->theta_pos_ok_min_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"theta_pos_ok_max_u16f\"", 21 + 2,
                               p_dapm_mpab_cfg->theta_pos_ok_max_u16f );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"corner_pt_offset_min_x\"", 22 + 2,
                                p_dapm_mpab_cfg->corner_pt_offset_min_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"corner_pt_offset_max_x\"", 22 + 2,
                                p_dapm_mpab_cfg->corner_pt_offset_max_x );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"slot_length_offset_min\"", 22 + 2,
                                p_dapm_mpab_cfg->slot_length_offset_min );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"slot_length_offset_max\"", 22 + 2,
                                p_dapm_mpab_cfg->slot_length_offset_max );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_mpab_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_mpab_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_mpab_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offset_goal_to_virt_curb_cm\"", 27 + 2,
                              p_dapm_mpab_cfg->offset_goal_to_virt_curb_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"par_max_step_length_align_cm\"", 28 + 2,
                              p_dapm_mpab_cfg->par_max_step_length_align_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_mpab_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_y_extended_mm\"", 23 + 2,
                               p_dapm_mpab_cfg->tolerance_y_extended_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_rad_mm_steps\"", 20 + 2,
                              p_dapm_mpab_cfg->percent_rad_mm_steps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_rad_1_step\"", 18 + 2,
                              p_dapm_mpab_cfg->percent_rad_1_step );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_early_pos_ok_strategy\"", 28 + 2,
                              p_dapm_mpab_cfg->enable_early_pos_ok_strategy );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_4_short_moves_curb_corr\"", 30 + 2,
                              p_dapm_mpab_cfg->enable_4_short_moves_curb_corr );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_object_start_mm\"", 22 + 2,
                                p_dapm_mpab_cfg->offset_object_start_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_object_end_mm\"", 20 + 2,
                                p_dapm_mpab_cfg->offset_object_end_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON) */

/*KEY: DAPM_mpeb_cfg_S*/
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
void JSON_EncDAPM_mpeb_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpeb_cfg_S* p_dapm_mpeb_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_goal_cm\"", 14 + 2,
                                p_dapm_mpeb_cfg->offset_goal_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_cc_cm\"", 14 + 2,
                                p_dapm_mpeb_cfg->min_dist_cc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gate_dist_for_min_radius_cm\"", 27 + 2,
                                p_dapm_mpeb_cfg->gate_dist_for_min_radius_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_dist_scs_cm\"", 15 + 2,
                                p_dapm_mpeb_cfg->max_dist_scs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"gate_ang_for_min_radius_u16f\"", 28 + 2,
                               p_dapm_mpeb_cfg->gate_ang_for_min_radius_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"shift_dist_mm\"", 13 + 2,
                               p_dapm_mpeb_cfg->shift_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_opp_side_mm\"", 20 + 2,
                               p_dapm_mpeb_cfg->min_dist_opp_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_mpeb_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_dist_fwd_step_mm\"", 20 + 2,
                               p_dapm_mpeb_cfg->ext_dist_fwd_step_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"goal_shift_while_planning_mm\"", 28 + 2,
                              p_dapm_mpeb_cfg->goal_shift_while_planning_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_mpeb_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_mpeb_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_min_radius\"", 18 + 2,
                              p_dapm_mpeb_cfg->percent_min_radius );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"slot_end_corner_safety_x_cm\"", 27 + 2,
                              p_dapm_mpeb_cfg->slot_end_corner_safety_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"slot_end_corner_safety_y_cm\"", 27 + 2,
                              p_dapm_mpeb_cfg->slot_end_corner_safety_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_obj_goal_reached_cm\"", 28 + 2,
                              p_dapm_mpeb_cfg->max_dist_obj_goal_reached_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tol_dist_obj_goal_reached_cm\"", 28 + 2,
                              p_dapm_mpeb_cfg->tol_dist_obj_goal_reached_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dive_in_dist_dm\"", 19 + 2,
                              p_dapm_mpeb_cfg->max_dive_in_dist_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_early_pos_ok\"", 19 + 2,
                              p_dapm_mpeb_cfg->enable_early_pos_ok );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_num_steps_std_pos_ok\"", 24 + 2,
                              p_dapm_mpeb_cfg->max_num_steps_std_pos_ok );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"peb_max_dist_init_step_fwd_mm\"", 29 + 2,
                               p_dapm_mpeb_cfg->peb_max_dist_init_step_fwd_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) */

/*KEY: DAPM_mpef_cfg_S*/
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
void JSON_EncDAPM_mpef_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mpef_cfg_S* p_dapm_mpef_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_goal_cm\"", 14 + 2,
                                p_dapm_mpef_cfg->offset_goal_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_cc_cm\"", 14 + 2,
                                p_dapm_mpef_cfg->min_dist_cc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"gate_dist_for_min_radius_cm\"", 27 + 2,
                                p_dapm_mpef_cfg->gate_dist_for_min_radius_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_dist_scs_cm\"", 15 + 2,
                                p_dapm_mpef_cfg->max_dist_scs_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_out_dist_to_street_mm\"", 25 + 2,
                                p_dapm_mpef_cfg->min_out_dist_to_street_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_out_dist_to_street_mm\"", 25 + 2,
                                p_dapm_mpef_cfg->max_out_dist_to_street_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"gate_ang_for_min_radius_u16f\"", 28 + 2,
                               p_dapm_mpef_cfg->gate_ang_for_min_radius_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_slot_start_to_path_end_mm\"", 30 + 2,
                               p_dapm_mpef_cfg->dist_slot_start_to_path_end_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_delta_angle_dirigent_u16f\"", 29 + 2,
                               p_dapm_mpef_cfg->min_delta_angle_dirigent_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_delta_angle_for_c_end_u16f\"", 30 + 2,
                               p_dapm_mpef_cfg->min_delta_angle_for_c_end_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_delta_angle_last_arc_u16f\"", 29 + 2,
                               p_dapm_mpef_cfg->min_delta_angle_last_arc_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_mpef_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_to_constraint_mm\"", 25 + 2,
                               p_dapm_mpef_cfg->min_dist_to_constraint_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_mpef_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_mpef_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_slot_end_big_cm\"", 22 + 2,
                              p_dapm_mpef_cfg->safety_slot_end_big_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_slot_end_small_cm\"", 24 + 2,
                              p_dapm_mpef_cfg->safety_slot_end_small_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_min_radius\"", 18 + 2,
                              p_dapm_mpef_cfg->percent_min_radius );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_lane_end_cm\"", 23 + 2,
                              p_dapm_mpef_cfg->safety_dist_lane_end_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"small_steering_reserve_percent\"", 30 + 2,
                              p_dapm_mpef_cfg->small_steering_reserve_percent );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_ds_to_ideal_path_pos_ok_cm\"", 30 + 2,
                              p_dapm_mpef_cfg->max_ds_to_ideal_path_pos_ok_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_step_number_for_posok\"", 25 + 2,
                              p_dapm_mpef_cfg->max_step_number_for_posok );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_obj_goal_reached_cm\"", 28 + 2,
                              p_dapm_mpef_cfg->max_dist_obj_goal_reached_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tol_dist_obj_goal_reached_cm\"", 28 + 2,
                              p_dapm_mpef_cfg->tol_dist_obj_goal_reached_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dive_in_dist_fw_mm\"", 22 + 2,
                               p_dapm_mpef_cfg->max_dive_in_dist_fw_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_hold_posok_goal_line_mm\"", 28 + 2,
                               p_dapm_mpef_cfg->dist_hold_posok_goal_line_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON) */

/*KEY: DAPM_moaf_cfg_S*/
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
void JSON_EncDAPM_moaf_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moaf_cfg_S* p_dapm_moaf_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_vehicle_orientation_u16f\"", 28 + 2,
                               p_dapm_moaf_cfg->max_vehicle_orientation_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tgt_wa_to_deactivate_u16f\"", 25 + 2,
                               p_dapm_moaf_cfg->tgt_wa_to_deactivate_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"off_cp_bwd_mv_fwd_hint_mm\"", 25 + 2,
                               p_dapm_moaf_cfg->off_cp_bwd_mv_fwd_hint_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_dist_to_finish_mm\"", 24 + 2,
                               p_dapm_moaf_cfg->safety_dist_to_finish_mm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"fwd_move_delta_theta_tbl_u16f\"", 29 + 2,
                                    &p_dapm_moaf_cfg->fwd_move_delta_theta_tbl_u16f[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_moaf_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_moaf_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_moaf_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fwd_move_radius_tbl_pct\"", 23 + 2,
                                   &p_dapm_moaf_cfg->fwd_move_radius_tbl_pct[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_scene_cm\"", 17 + 2,
                              p_dapm_moaf_cfg->min_dist_scene_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_steer_1st_step_back\"", 26 + 2,
                              p_dapm_moaf_cfg->enable_steer_1st_step_back );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"assumed_dist_to_curb_cm\"", 23 + 2,
                              p_dapm_moaf_cfg->assumed_dist_to_curb_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_move_radius_pct\"", 19 + 2,
                              p_dapm_moaf_cfg->min_move_radius_pct );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_deac_unpark_par\"", 24 + 2,
                              p_dapm_moaf_cfg->min_dist_deac_unpark_par );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) */

/*KEY: DAPM_moeb_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
void JSON_EncDAPM_moeb_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moeb_cfg_S* p_dapm_moeb_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"limit_distance_x_mm\"", 19 + 2,
                               p_dapm_moeb_cfg->limit_distance_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"limit_distance_y_mm\"", 19 + 2,
                               p_dapm_moeb_cfg->limit_distance_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_moeb_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_moeb_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_moeb_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_min_radius\"", 18 + 2,
                              p_dapm_moeb_cfg->percent_min_radius );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"street_line_coll_safety_cm\"", 26 + 2,
                              p_dapm_moeb_cfg->street_line_coll_safety_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pct_min_radius_final\"", 20 + 2,
                              p_dapm_moeb_cfg->pct_min_radius_final );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) */

/*KEY: DAPM_moef_cfg_S*/
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
void JSON_EncDAPM_moef_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_moef_cfg_S* p_dapm_moef_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"limit_distance_x_mm\"", 19 + 2,
                               p_dapm_moef_cfg->limit_distance_x_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"limit_distance_y_mm\"", 19 + 2,
                               p_dapm_moef_cfg->limit_distance_y_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_ang_deactivation\"", 20 + 2,
                               p_dapm_moef_cfg->min_ang_deactivation );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"tolerance_angle_u16f\"", 20 + 2,
                               p_dapm_moef_cfg->tolerance_angle_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_x_cm\"", 14 + 2,
                              p_dapm_moef_cfg->tolerance_x_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tolerance_y_cm\"", 14 + 2,
                              p_dapm_moef_cfg->tolerance_y_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percent_min_radius\"", 18 + 2,
                              p_dapm_moef_cfg->percent_min_radius );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON) */

/*KEY: DAPM_safety_dist_cfg_S*/
void JSON_EncDAPM_safety_dist_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_safety_dist_cfg_S* p_dapm_safety_dist_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"add_length_short_slot_mm\"", 24 + 2,
                               p_dapm_safety_dist_cfg->add_length_short_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"add_width_short_slot_mm\"", 23 + 2,
                               p_dapm_safety_dist_cfg->add_width_short_slot_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reduce_upa_collision_area_cm\"", 28 + 2,
                              p_dapm_safety_dist_cfg->reduce_upa_collision_area_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vehicle_safety_side_cm\"", 22 + 2,
                              p_dapm_safety_dist_cfg->vehicle_safety_side_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vehicle_safety_rear_front_cm\"", 28 + 2,
                              p_dapm_safety_dist_cfg->vehicle_safety_rear_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_vehicle_safety_cm\"", 21 + 2,
                              p_dapm_safety_dist_cfg->min_vehicle_safety_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_contour_rear_mm\"", 22 + 2,
                              p_dapm_safety_dist_cfg->safety_contour_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_contour_front_mm\"", 23 + 2,
                              p_dapm_safety_dist_cfg->safety_contour_front_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_safety_side_whl_par_mm\"", 30 + 2,
                               p_dapm_safety_dist_cfg->vehicle_safety_side_whl_par_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_safety_side_whl_per_mm\"", 30 + 2,
                               p_dapm_safety_dist_cfg->vehicle_safety_side_whl_per_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_mopm_intern_cfg_S*/
void JSON_EncDAPM_mopm_intern_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_mopm_intern_cfg_S* p_dapm_mopm_intern_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter\"", 17 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_mopm_intern_cfg->sensor_src_filter );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"per_max_delta_goal_veh_u16f\"", 27 + 2,
                               p_dapm_mopm_intern_cfg->per_max_delta_goal_veh_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_opp_object_mm\"", 22 + 2,
                               p_dapm_mopm_intern_cfg->min_dist_opp_object_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_steering_at_standstill\"", 26 + 2,
                               p_dapm_mopm_intern_cfg->max_steering_at_standstill );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dth_park_out_mm\"", 19 + 2,
                               p_dapm_mopm_intern_cfg->max_dth_park_out_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"delta_target_ang_u16\"", 20 + 2,
                               p_dapm_mopm_intern_cfg->delta_target_ang_u16 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_dist_to_hint_mm\"", 19 + 2,
                                p_dapm_mopm_intern_cfg->min_dist_to_hint_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"optimal_dist_to_hint_mm\"", 23 + 2,
                                p_dapm_mopm_intern_cfg->optimal_dist_to_hint_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"delta_target_longi_mm\"", 21 + 2,
                                p_dapm_mopm_intern_cfg->delta_target_longi_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_dist_offset_longi_mm\"", 27 + 2,
                                p_dapm_mopm_intern_cfg->target_dist_offset_longi_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"delta_target_lat_mm\"", 19 + 2,
                                p_dapm_mopm_intern_cfg->delta_target_lat_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"offset_coll_hysteresis_mm\"", 25 + 2,
                               p_dapm_mopm_intern_cfg->offset_coll_hysteresis_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_pmo_finish_at_standstill\"", 27 + 2,
                              p_dapm_mopm_intern_cfg->is_pmo_finish_at_standstill );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ponr_perp_x_offset_cm\"", 21 + 2,
                              p_dapm_mopm_intern_cfg->ponr_perp_x_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"moaf_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->moaf_max_num_steps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"moeb_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->moeb_max_num_steps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"moef_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->moef_max_num_steps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mpab_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->mpab_max_num_steps );
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mpeb_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->mpeb_max_num_steps );
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mpef_max_num_steps\"", 18 + 2,
                              p_dapm_mopm_intern_cfg->mpef_max_num_steps );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_vel_parking_10th_kph\"", 24 + 2,
                              p_dapm_mopm_intern_cfg->max_vel_parking_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_path_blocked_abort_pmi\"", 29 + 2,
                              p_dapm_mopm_intern_cfg->enable_path_blocked_abort_pmi );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_path_blocked_abort_pmo\"", 29 + 2,
                              p_dapm_mopm_intern_cfg->enable_path_blocked_abort_pmo );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_dapm_mopm_intern_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_unsharp_feats_conf\"", 22 + 2,
                              p_dapm_mopm_intern_cfg->min_unsharp_feats_conf );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_contour_near_cm\"", 23 + 2,
                              p_dapm_mopm_intern_cfg->dist_to_contour_near_cm );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_near_range\"", 28 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_mopm_intern_cfg->sensor_src_filter_near_range );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_dist_unknown_object_mm\"", 27 + 2,
                               p_dapm_mopm_intern_cfg->stop_dist_unknown_object_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_driving_offer_speed_10thkph\"", 31 + 2,
                               p_dapm_mopm_intern_cfg->max_driving_offer_speed_10thkph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_mopm_cfg_S*/
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_mopm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mopm_cfg_S* p_dapm_mopm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mpab_cfg\"", 8 + 2);

    JSON_EncDAPM_mpab_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->mpab_cfg );
#endif
#if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mpeb_cfg\"", 8 + 2);

    JSON_EncDAPM_mpeb_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->mpeb_cfg );
#endif
#if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mpef_cfg\"", 8 + 2);

    JSON_EncDAPM_mpef_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->mpef_cfg );
#endif
#if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"moaf_cfg\"", 8 + 2);

    JSON_EncDAPM_moaf_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->moaf_cfg );
#endif
#if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"moeb_cfg\"", 8 + 2);

    JSON_EncDAPM_moeb_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->moeb_cfg );
#endif
#if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"moef_cfg\"", 8 + 2);

    JSON_EncDAPM_moef_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_mopm_cfg->moef_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"safety_dist_cfg\"", 15 + 2);

    JSON_EncDAPM_safety_dist_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_mopm_cfg->safety_dist_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mopm_intern_cfg\"", 15 + 2);

    JSON_EncDAPM_mopm_intern_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_mopm_cfg->mopm_intern_cfg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_mexp_cfg_S*/
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void JSON_EncDAPM_mexp_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mexp_cfg_S* p_dapm_mexp_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_to_wall_fwd_mm\"", 23 + 2,
                               p_dapm_mexp_cfg->min_dist_to_wall_fwd_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_to_wall_bwd_mm\"", 23 + 2,
                               p_dapm_mexp_cfg->min_dist_to_wall_bwd_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_wall_length_mm\"", 18 + 2,
                               p_dapm_mexp_cfg->min_wall_length_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wall_delta_angle_neg_u16f\"", 25 + 2,
                               p_dapm_mexp_cfg->wall_delta_angle_neg_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wall_delta_angle_pos_u16f\"", 25 + 2,
                               p_dapm_mexp_cfg->wall_delta_angle_pos_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"earliest_dist_obj_to_steer_mm\"", 29 + 2,
                               p_dapm_mexp_cfg->earliest_dist_obj_to_steer_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"driving_tube_lat_offset_mm\"", 26 + 2,
                               p_dapm_mexp_cfg->driving_tube_lat_offset_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_safety_side_mm\"", 22 + 2,
                               p_dapm_mexp_cfg->vehicle_safety_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_reduced_safety_side_mm\"", 30 + 2,
                               p_dapm_mexp_cfg->vehicle_reduced_safety_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_longi_to_object_mm\"", 23 + 2,
                               p_dapm_mexp_cfg->dist_longi_to_object_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"incr_drv_dist_to_steer_mm\"", 25 + 2,
                               p_dapm_mexp_cfg->incr_drv_dist_to_steer_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_fwd_u16f\"", 24 + 2,
                               p_dapm_mexp_cfg->max_wheel_angle_fwd_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_straight_dist_opposite_mm\"", 29 + 2,
                               p_dapm_mexp_cfg->min_straight_dist_opposite_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_to_wall_on_driver_sid\"", 30 + 2,
                               p_dapm_mexp_cfg->min_dist_to_wall_on_driver_sid );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drv_dist_to_activate_exp_mm\"", 27 + 2,
                               p_dapm_mexp_cfg->drv_dist_to_activate_exp_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_driven_dist_for_exp_mm\"", 26 + 2,
                               p_dapm_mexp_cfg->max_driven_dist_for_exp_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_for_exp_10thkph\"", 25 + 2,
                              p_dapm_mexp_cfg->max_speed_for_exp_10thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_angle_bwd_u16f\"", 24 + 2,
                               p_dapm_mexp_cfg->max_wheel_angle_bwd_u16f );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter\"", 17 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_mexp_cfg->sensor_src_filter );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_curb_align_fwd_mm\"", 26 + 2,
                               p_dapm_mexp_cfg->min_dist_curb_align_fwd_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_dist_curb_align_bwd_mm\"", 26 + 2,
                               p_dapm_mexp_cfg->min_dist_curb_align_bwd_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"curb_delta_angle_pos_u16f\"", 25 + 2,
                               p_dapm_mexp_cfg->curb_delta_angle_pos_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"curb_delta_angle_neg_u16f\"", 25 + 2,
                               p_dapm_mexp_cfg->curb_delta_angle_neg_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"veh_side_safety_dist_curb_mm\"", 28 + 2,
                               p_dapm_mexp_cfg->veh_side_safety_dist_curb_mm );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"collision_check_sensor_src_filter\"", 33 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_mexp_cfg->collision_check_sensor_src_filter );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mirror_folding_dependency\"", 25 + 2,
                              p_dapm_mexp_cfg->mirror_folding_dependency );
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dyn_obstacle_hysteresis_mm\"", 26 + 2,
                               p_dapm_mexp_cfg->dyn_obstacle_hysteresis_mm );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

/*KEY: DAPM_thas_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void JSON_EncDAPM_thas_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_thas_cfg_S* p_dapm_thas_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_dist_side_addition_mm\"", 28 + 2,
                               p_dapm_thas_cfg->safety_dist_side_addition_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_min_det_dist_fw_mm\"", 22 + 2,
                                p_dapm_thas_cfg->max_min_det_dist_fw_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_min_det_dist_bw_mm\"", 22 + 2,
                                p_dapm_thas_cfg->max_min_det_dist_bw_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"offset_min_det_dist_mm\"", 22 + 2,
                                p_dapm_thas_cfg->offset_min_det_dist_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_max_det_dist_center_mm\"", 26 + 2,
                                p_dapm_thas_cfg->min_max_det_dist_center_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_max_det_dist_intermediary_mm\"", 32 + 2,
                                p_dapm_thas_cfg->min_max_det_dist_intermediary_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_max_det_dist_outer_mm\"", 25 + 2,
                                p_dapm_thas_cfg->min_max_det_dist_outer_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"bumper_area_center_mm\"", 21 + 2,
                                p_dapm_thas_cfg->bumper_area_center_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"bumper_area_intermediary_mm\"", 27 + 2,
                                p_dapm_thas_cfg->bumper_area_intermediary_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_diff_det_dist_mm\"", 20 + 2,
                                p_dapm_thas_cfg->min_diff_det_dist_mm );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tracking_status\"", 15 + 2,
                              p_dapm_thas_cfg->tracking_status );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_free_drv_brk_fwd\"", 34 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_thas_cfg->sensor_src_filter_free_drv_brk_fwd );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obst_types_to_be_considered\"", 27 + 2,
                              p_dapm_thas_cfg->obst_types_to_be_considered );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dyn_obst_types_for_prediction\"", 29 + 2,
                              p_dapm_thas_cfg->dyn_obst_types_for_prediction );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accept_cam_only_points\"", 22 + 2,
                              p_dapm_thas_cfg->accept_cam_only_points );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_tracked_velocity_10thkph\"", 28 + 2,
                               p_dapm_thas_cfg->max_tracked_velocity_10thkph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_size_for_prediction_cm\"", 25 + 2,
                              p_dapm_thas_cfg->pd_size_for_prediction_cm );
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) && (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_free_drv_dts\"", 30 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_thas_cfg->sensor_src_filter_free_drv_dts );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_dtc_maintained_after_standstill\"", 34 + 2,
                              p_dapm_thas_cfg->is_dtc_maintained_after_standstill );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_free_drv_brk_bwd\"", 34 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_thas_cfg->sensor_src_filter_free_drv_brk_bwd );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_colm_intern_cfg_S*/
void JSON_EncDAPM_colm_intern_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_colm_intern_cfg_S* p_dapm_colm_intern_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_dist_front_rear_mm\"", 25 + 2,
                               p_dapm_colm_intern_cfg->safety_dist_front_rear_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_dist_side_mm\"", 19 + 2,
                               p_dapm_colm_intern_cfg->safety_dist_side_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safety_distance_mirrors_mm\"", 26 + 2,
                               p_dapm_colm_intern_cfg->safety_distance_mirrors_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_mirrors\"", 11 + 2,
                              p_dapm_colm_intern_cfg->use_mirrors );
#if ((F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_side_braking_enabled\"", 23 + 2,
                              p_dapm_colm_intern_cfg->is_side_braking_enabled );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_pflw_cfg_S*/
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void JSON_EncDAPM_pflw_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_pflw_cfg_S* p_dapm_pflw_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_contour_deviation_mm\"", 24 + 2,
                               p_dapm_pflw_cfg->max_contour_deviation_mm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"stopping_dist_to_object_mm\"", 26 + 2,
                                p_dapm_pflw_cfg->stopping_dist_to_object_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"path_blocked_time_out_ms\"", 24 + 2,
                               p_dapm_pflw_cfg->path_blocked_time_out_ms );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/*KEY: DAPM_ascp_cfg_S*/
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
void JSON_EncDAPM_ascp_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ascp_cfg_S* p_dapm_ascp_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_kmh\"", 13 + 2,
                              p_dapm_ascp_cfg->max_speed_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_lat_to_object_steer_resistance_cm\"", 38 + 2,
                              p_dapm_ascp_cfg->dist_lat_to_object_steer_resistance_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_lat_to_object_steer_recommendation_cm\"", 42 + 2,
                              p_dapm_ascp_cfg->dist_lat_to_object_steer_recommendation_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"search_area_longitudinal_dist_max_dm\"", 36 + 2,
                              p_dapm_ascp_cfg->search_area_longitudinal_dist_max_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vehicle_turning_radius_min_dm\"", 29 + 2,
                              p_dapm_ascp_cfg->vehicle_turning_radius_min_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"search_area_interv_longitudinal_dist_max_dm\"", 43 + 2,
                              p_dapm_ascp_cfg->search_area_interv_longitudinal_dist_max_dm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

/*KEY: DAPM_colm_cfg_S*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void JSON_EncDAPM_colm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_colm_cfg_S* p_dapm_colm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mexp_cfg\"", 8 + 2);

    JSON_EncDAPM_mexp_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_colm_cfg->mexp_cfg );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"thas_cfg\"", 8 + 2);

    JSON_EncDAPM_thas_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_colm_cfg->thas_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"colm_intern_cfg\"", 15 + 2);

    JSON_EncDAPM_colm_intern_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_colm_cfg->colm_intern_cfg );
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pflw_cfg\"", 8 + 2);

    JSON_EncDAPM_pflw_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_colm_cfg->pflw_cfg );
#endif
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ascp_cfg\"", 8 + 2);

    JSON_EncDAPM_ascp_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_colm_cfg->ascp_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

/*KEY: DAPM_gmpm_cfg_S*/
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
void JSON_EncDAPM_gmpm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_gmpm_cfg_S* p_dapm_gmpm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_dist_to_path_before_replan\"", 30 + 2,
                               p_dapm_gmpm_cfg->max_dist_to_path_before_replan );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_ang_dev_before_replan\"", 25 + 2,
                               p_dapm_gmpm_cfg->max_ang_dev_before_replan );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_plan_to_path_mm\"", 24 + 2,
                               p_dapm_gmpm_cfg->max_dist_plan_to_path_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_avoid_length_mm\"", 19 + 2,
                               p_dapm_gmpm_cfg->max_avoid_length_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_obst_avoid_cont_dev_p4uh_cm\"", 31 + 2,
                               p_dapm_gmpm_cfg->max_obst_avoid_cont_dev_p4uh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_to_strokes_end_obst_avoid\"", 30 + 2,
                               p_dapm_gmpm_cfg->dist_to_strokes_end_obst_avoid );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_to_obj_close_avoid_cm\"", 26 + 2,
                               p_dapm_gmpm_cfg->dist_to_obj_close_avoid_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"traj_max_lat_opt_curve_mm\"", 25 + 2,
                               p_dapm_gmpm_cfg->traj_max_lat_opt_curve_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_obst_avoid_cont_dev_bda_cm\"", 30 + 2,
                               p_dapm_gmpm_cfg->max_obst_avoid_cont_dev_bda_cm );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_bda_v2\"", 24 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_gmpm_cfg->sensor_src_filter_bda_v2 );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sensor_src_filter_p4uh\"", 22 + 2);

    JSON_EncDAPM_sensor_src_filter_S( p, p_fill_info, FALSE,
                                      &p_dapm_gmpm_cfg->sensor_src_filter_p4uh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dir_change_ext_dist_mm\"", 26 + 2,
                               p_dapm_gmpm_cfg->max_dir_change_ext_dist_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_cont_dev_p2p_mm\"", 19 + 2,
                               p_dapm_gmpm_cfg->max_cont_dev_p2p_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_optimization_on_target_path\"", 34 + 2,
                              p_dapm_gmpm_cfg->enable_optimization_on_target_path );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"side_safety_offset_p4uh_cm\"", 26 + 2,
                                   &p_dapm_gmpm_cfg->side_safety_offset_p4uh_cm[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"side_safety_offset_bda_cm\"", 25 + 2,
                                   &p_dapm_gmpm_cfg->side_safety_offset_bda_cm[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_proportional_front_angle_u16f\"", 33 + 2,
                               p_dapm_gmpm_cfg->max_proportional_front_angle_u16f );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

/*KEY: DAPM_iebm_cfg_S*/
void JSON_EncDAPM_iebm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_iebm_cfg_S* p_dapm_iebm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"braking_table_dist_fwd_mm\"", 25 + 2,
                                     &p_dapm_iebm_cfg->braking_table_dist_fwd_mm[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"braking_table_dist_bwd_mm\"", 25 + 2,
                                     &p_dapm_iebm_cfg->braking_table_dist_bwd_mm[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"brake_table_speed_fwd_100thkmh\"", 30 + 2,
                                     &p_dapm_iebm_cfg->brake_table_speed_fwd_100thkmh[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"brake_table_speed_bwd_100thkmh\"", 30 + 2,
                                     &p_dapm_iebm_cfg->brake_table_speed_bwd_100thkmh[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_speed_100thkmh\"", 18 + 2,
                               p_dapm_iebm_cfg->max_speed_100thkmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_acc_for_pred_brak_mms2\"", 26 + 2,
                               p_dapm_iebm_cfg->max_acc_for_pred_brak_mms2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_for_pred_brake_ms\"", 22 + 2,
                               p_dapm_iebm_cfg->time_for_pred_brake_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_for_prefill_ms\"", 19 + 2,
                               p_dapm_iebm_cfg->time_for_prefill_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_to_warnbrake_ms\"", 20 + 2,
                               p_dapm_iebm_cfg->time_to_warnbrake_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"freedrive_braking_table_dist_fwd_mm\"", 35 + 2,
                                     &p_dapm_iebm_cfg->freedrive_braking_table_dist_fwd_mm[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"freedrive_braking_table_dist_bwd_mm\"", 35 + 2,
                                     &p_dapm_iebm_cfg->freedrive_braking_table_dist_bwd_mm[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"freedrive_brake_table_speed_fwd_100thkmh\"", 40 + 2,
                                     &p_dapm_iebm_cfg->freedrive_brake_table_speed_fwd_100thkmh[0],
                                     8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"freedrive_brake_table_speed_bwd_100thkmh\"", 40 + 2,
                                     &p_dapm_iebm_cfg->freedrive_brake_table_speed_bwd_100thkmh[0],
                                     8 );
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_acc_pedal_ratio_perc\"", 24 + 2,
                              p_dapm_iebm_cfg->min_acc_pedal_ratio_perc );
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_acc_pedal_vel_ratio_perc_s\"", 30 + 2,
                                p_dapm_iebm_cfg->min_acc_pedal_vel_ratio_perc_s );
#endif
#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_dtc_gas_pedal_inhibition\"", 28 + 2,
                                p_dapm_iebm_cfg->max_dtc_gas_pedal_inhibition );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"system_latency_ms\"", 17 + 2,
                               p_dapm_iebm_cfg->system_latency_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_offset_mm\"", 16 + 2,
                               p_dapm_iebm_cfg->target_offset_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_veh_deceleration_mm_s2\"", 29 + 2,
                               p_dapm_iebm_cfg->target_veh_deceleration_mm_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ignore_late_braking\"", 19 + 2,
                              p_dapm_iebm_cfg->ignore_late_braking );
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"braking_comfort_abs_j_max_mm_s3\"", 31 + 2,
                               p_dapm_iebm_cfg->braking_comfort_abs_j_max_mm_s3 );
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"braking_comfort_abs_a_max_mm_s2\"", 31 + 2,
                               p_dapm_iebm_cfg->braking_comfort_abs_a_max_mm_s2 );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_tanm_master_cfg_S*/
void JSON_EncDAPM_tanm_master_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DAPM_tanm_master_cfg_S* p_dapm_tanm_master_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_lim_trailer_assist_10th_kph\"", 29 + 2,
                               p_dapm_tanm_master_cfg->v_lim_trailer_assist_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_max_trailer_cal_10th_kph\"", 26 + 2,
                               p_dapm_tanm_master_cfg->v_max_trailer_cal_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hitch_angle_safety_factor\"", 25 + 2,
                              p_dapm_tanm_master_cfg->hitch_angle_safety_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"suspend_est_abs_fwa_rate_degrees_s\"", 34 + 2,
                              p_dapm_tanm_master_cfg->suspend_est_abs_fwa_rate_degrees_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hitch_angle_max_hmi\"", 19 + 2,
                              p_dapm_tanm_master_cfg->hitch_angle_max_hmi );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hitch_angle_abort_factor\"", 24 + 2,
                              p_dapm_tanm_master_cfg->hitch_angle_abort_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_ang_margin_to_rev_ang_u16f\"", 33 + 2,
                               p_dapm_tanm_master_cfg->target_ang_margin_to_rev_ang_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hitch_angle_direct_act_max_deg\"", 30 + 2,
                              p_dapm_tanm_master_cfg->hitch_angle_direct_act_max_deg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_hest_cfg_S*/
void JSON_EncDAPM_hest_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_hest_cfg_S* p_dapm_hest_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"init_trailer_eff_wheelbase_mm\"", 29 + 2,
                               p_dapm_hest_cfg->init_trailer_eff_wheelbase_mm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_TANM_cfg_S*/
void JSON_EncDAPM_TANM_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_TANM_cfg_S* p_dapm_tanm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"tanm_master_cfg\"", 15 + 2);

    JSON_EncDAPM_tanm_master_cfg_S( p, p_fill_info, FALSE,
                                    &p_dapm_tanm_cfg->tanm_master_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"hest_cfg\"", 8 + 2);

    JSON_EncDAPM_hest_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_tanm_cfg->hest_cfg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_bsde_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void JSON_EncDAPM_bsde_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsde_cfg_S* p_dapm_bsde_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsfe_tmpl_reserved\"", 18 + 2,
                              p_dapm_bsde_cfg->dsfe_tmpl_reserved );
#if (F_DAS_BLIND_SPOT_DET_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stagnation_delay_ms\"", 19 + 2,
                               p_dapm_bsde_cfg->stagnation_delay_ms );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_dsfm_cfg_S*/
#if (F_DAS_BSD_1 == F_DAS_ON)
void JSON_EncDAPM_dsfm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dsfm_cfg_S* p_dapm_dsfm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (F_DAS_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"bsde_cfg\"", 8 + 2);

    JSON_EncDAPM_bsde_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_dsfm_cfg->bsde_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_BSD_1 == F_DAS_ON) */

/*KEY: DAPM_colt_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void JSON_EncDAPM_colt_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_colt_cfg_S* p_dapm_colt_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_decel_full_brake_fwd_cmps2\"", 30 + 2,
                               p_dapm_colt_cfg->max_decel_full_brake_fwd_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_decel_full_brake_bwd_cmps2\"", 30 + 2,
                               p_dapm_colt_cfg->max_decel_full_brake_bwd_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vaeb_enabled\"", 12 + 2,
                              p_dapm_colt_cfg->vaeb_enabled );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_ebpl_cfg_S*/
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
void JSON_EncDAPM_ebpl_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_ebpl_cfg_S* p_dapm_ebpl_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_processing_delay_ms\"", 28 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_processing_delay_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw1_late_ms\"", 21 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw1_late_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw1_std_ms\"", 20 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw1_std_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw1_early_ms\"", 22 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw1_early_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw2_late_ms\"", 21 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw2_late_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw2_std_ms\"", 20 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw2_std_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_fcw2_early_ms\"", 22 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_fcw2_early_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lin_safety_margin_host_speed_start_cmps\"", 39 + 2,
                               p_dapm_ebpl_cfg->lin_safety_margin_host_speed_start_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lin_safety_margin_host_speed_end_cmps\"", 37 + 2,
                               p_dapm_ebpl_cfg->lin_safety_margin_host_speed_end_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_incr_proc_delay_bwd_ms\"", 26 + 2,
                               p_dapm_ebpl_cfg->ttc_incr_proc_delay_bwd_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"partial_brake_decel_cmps2\"", 25 + 2,
                               p_dapm_ebpl_cfg->partial_brake_decel_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_margin_hs_cm\"", 19 + 2,
                              p_dapm_ebpl_cfg->safety_margin_hs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_margin_ls_cm\"", 19 + 2,
                              p_dapm_ebpl_cfg->safety_margin_ls_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_margin_backward_cm\"", 25 + 2,
                              p_dapm_ebpl_cfg->safety_margin_backward_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_decel_jerk_dmps3\"", 22 + 2,
                              p_dapm_ebpl_cfg->brake_decel_jerk_dmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_braking_for_radar_only_target\"", 33 + 2,
                              p_dapm_ebpl_cfg->max_braking_for_radar_only_target );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON)) */

/*KEY: DAPM_rcwm_cfg_S*/
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
void JSON_EncDAPM_rcwm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_rcwm_cfg_S* p_dapm_rcwm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_lvl1_thrs_ms\"", 16 + 2,
                               p_dapm_rcwm_cfg->ttc_lvl1_thrs_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_lvl2_thrs_ms\"", 16 + 2,
                               p_dapm_rcwm_cfg->ttc_lvl2_thrs_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rel_vel_max_lvl1_thrs_ttc_trans_cmps\"", 36 + 2,
                               p_dapm_rcwm_cfg->rel_vel_max_lvl1_thrs_ttc_trans_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rel_vel_min_lvl1_thrs_ttc_trans_cmps\"", 36 + 2,
                               p_dapm_rcwm_cfg->rel_vel_min_lvl1_thrs_ttc_trans_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rel_vel_cutoff_lvl2_thrs_ttc_trans_cmps\"", 39 + 2,
                               p_dapm_rcwm_cfg->rel_vel_cutoff_lvl2_thrs_ttc_trans_cmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_RCWA_1 == F_DAS_ON) */

/*KEY: DAPM_fcta_cfg_S*/
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
void JSON_EncDAPM_fcta_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_fcta_cfg_S* p_dapm_fcta_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_info_alert_ms\"", 17 + 2,
                               p_dapm_fcta_cfg->ttc_info_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warn_alert_ms\"", 17 + 2,
                               p_dapm_fcta_cfg->ttc_warn_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_delta_orient_valid_u16f\"", 30 + 2,
                               p_dapm_fcta_cfg->target_delta_orient_valid_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_start_dist_cm\"", 23 + 2,
                               p_dapm_fcta_cfg->info_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_size_time_ms\"", 22 + 2,
                               p_dapm_fcta_cfg->info_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_tte_ms\"", 16 + 2,
                               p_dapm_fcta_cfg->info_zone_tte_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_tte_mid_ms\"", 20 + 2,
                               p_dapm_fcta_cfg->info_zone_tte_mid_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_tte_high_ms\"", 21 + 2,
                               p_dapm_fcta_cfg->info_zone_tte_high_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_start_dist_cm\"", 23 + 2,
                               p_dapm_fcta_cfg->warn_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_size_time_ms\"", 22 + 2,
                               p_dapm_fcta_cfg->warn_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_tte_ms\"", 16 + 2,
                               p_dapm_fcta_cfg->warn_zone_tte_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_tte_mid_ms\"", 20 + 2,
                               p_dapm_fcta_cfg->warn_zone_tte_mid_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_tte_high_ms\"", 21 + 2,
                               p_dapm_fcta_cfg->warn_zone_tte_high_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_start_dist_cm\"", 24 + 2,
                               p_dapm_fcta_cfg->warn2_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_size_time_ms\"", 23 + 2,
                               p_dapm_fcta_cfg->warn2_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_sens_levels_tte_low_ms\"", 33 + 2,
                               p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_low_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_sens_levels_tte_mid_ms\"", 33 + 2,
                               p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_mid_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_sens_levels_tte_high_ms\"", 34 + 2,
                               p_dapm_fcta_cfg->warn2_zone_sens_levels_tte_high_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"activation_speed_min_kph\"", 24 + 2,
                              p_dapm_fcta_cfg->activation_speed_min_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"activation_speed_max_kph\"", 24 + 2,
                              p_dapm_fcta_cfg->activation_speed_max_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"distance_behind_bumper_cm\"", 25 + 2,
                              p_dapm_fcta_cfg->distance_behind_bumper_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"target_speed_max_kph\"", 20 + 2,
                              p_dapm_fcta_cfg->target_speed_max_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_speed_min_kph\"", 16 + 2,
                              p_dapm_fcta_cfg->pd_speed_min_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cta_tolerance_angle_deg\"", 23 + 2,
                              p_dapm_fcta_cfg->cta_tolerance_angle_deg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

/*KEY: DAPM_rcta_cfg_S*/
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
void JSON_EncDAPM_rcta_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_rcta_cfg_S* p_dapm_rcta_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_info_alert_ms\"", 17 + 2,
                               p_dapm_rcta_cfg->ttc_info_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warn_alert_ms\"", 17 + 2,
                               p_dapm_rcta_cfg->ttc_warn_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_delta_orient_valid_u16f\"", 30 + 2,
                               p_dapm_rcta_cfg->target_delta_orient_valid_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_action_alert_ms\"", 19 + 2,
                               p_dapm_rcta_cfg->ttc_action_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_start_dist_cm\"", 23 + 2,
                               p_dapm_rcta_cfg->info_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_size_time_ms\"", 22 + 2,
                               p_dapm_rcta_cfg->info_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"info_zone_tte_ms\"", 16 + 2,
                               p_dapm_rcta_cfg->info_zone_tte_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_start_dist_cm\"", 23 + 2,
                               p_dapm_rcta_cfg->warn_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_size_time_ms\"", 22 + 2,
                               p_dapm_rcta_cfg->warn_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_tte_ms\"", 16 + 2,
                               p_dapm_rcta_cfg->warn_zone_tte_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_start_dist_cm\"", 24 + 2,
                               p_dapm_rcta_cfg->warn2_zone_start_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_size_time_ms\"", 23 + 2,
                               p_dapm_rcta_cfg->warn2_zone_size_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn2_zone_tte_ms\"", 17 + 2,
                               p_dapm_rcta_cfg->warn2_zone_tte_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"activation_speed_kph\"", 20 + 2,
                              p_dapm_rcta_cfg->activation_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"target_speed_max_kph\"", 20 + 2,
                              p_dapm_rcta_cfg->target_speed_max_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"distance_behind_bumper_cm\"", 25 + 2,
                              p_dapm_rcta_cfg->distance_behind_bumper_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_speed_min_kph\"", 16 + 2,
                              p_dapm_rcta_cfg->pd_speed_min_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cta_tolerance_angle_deg\"", 23 + 2,
                              p_dapm_rcta_cfg->cta_tolerance_angle_deg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

/*KEY: DAPM_cvw_cfg_S*/
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
void JSON_EncDAPM_cvw_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_cvw_cfg_S* p_dapm_cvw_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warn_alert_ms\"", 17 + 2,
                               p_dapm_cvw_cfg->ttc_warn_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_city_warn_alert_ms\"", 22 + 2,
                               p_dapm_cvw_cfg->ttc_city_warn_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cvw_min_curve_radius_cm\"", 23 + 2,
                               p_dapm_cvw_cfg->cvw_min_curve_radius_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_LCAS_1 == F_DAS_ON) */

/*KEY: DAPM_dows_cfg_S*/
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
void JSON_EncDAPM_dows_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_dows_cfg_S* p_dapm_dows_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warn_alert_ms\"", 17 + 2,
                               p_dapm_dows_cfg->ttc_warn_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_delta_orient_valid_u16f\"", 30 + 2,
                               p_dapm_dows_cfg->target_delta_orient_valid_u16f );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_pd_speed_act_cmps\"", 21 + 2,
                               p_dapm_dows_cfg->min_pd_speed_act_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"target_max_valid_speed_cmps\"", 27 + 2,
                               p_dapm_dows_cfg->target_max_valid_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warnzone_max_lat_range_cm\"", 25 + 2,
                               p_dapm_dows_cfg->warnzone_max_lat_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warnzone_max_rear_range_cm\"", 26 + 2,
                               p_dapm_dows_cfg->warnzone_max_rear_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"collisionzone_front_limit_cm\"", 28 + 2,
                               p_dapm_dows_cfg->collisionzone_front_limit_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_hyst_lat_range_cm\"", 21 + 2,
                               p_dapm_dows_cfg->max_hyst_lat_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_lvl2_alert_ms\"", 17 + 2,
                               p_dapm_dows_cfg->ttc_lvl2_alert_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_speed_act_cmps\"", 18 + 2,
                                p_dapm_dows_cfg->min_speed_act_cmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

/*KEY: DAPM_bsd_cfg_S*/
void JSON_EncDAPM_bsd_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct DAPM_bsd_cfg_S* p_dapm_bsd_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_eyellipse_to_rear_axle_cm\"", 30 + 2,
                               p_dapm_bsd_cfg->dist_eyellipse_to_rear_axle_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_lat_max_range_cm\"", 26 + 2,
                               p_dapm_bsd_cfg->warn_zone_lat_max_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"warn_zone_lat_max_hyst_range_cm\"", 31 + 2,
                               p_dapm_bsd_cfg->warn_zone_lat_max_hyst_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_target_speed_cmps\"", 21 + 2,
                               p_dapm_bsd_cfg->min_target_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bsd_min_curve_radius_cm\"", 23 + 2,
                               p_dapm_bsd_cfg->bsd_min_curve_radius_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"warn_zone_long_min_hyst_range_cm\"", 32 + 2,
                              p_dapm_bsd_cfg->warn_zone_long_min_hyst_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"warn_zone_lat_min_hyst_range_cm\"", 31 + 2,
                              p_dapm_bsd_cfg->warn_zone_lat_min_hyst_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"warn_zone_long_max_hyst_range_cm\"", 32 + 2,
                              p_dapm_bsd_cfg->warn_zone_long_max_hyst_range_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rel_vel_threshold_sys_overtake_cmps\"", 35 + 2,
                               p_dapm_bsd_cfg->rel_vel_threshold_sys_overtake_cmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_mois_cfg_S*/
void JSON_EncDAPM_mois_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_mois_cfg_S* p_dapm_mois_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warning_2_ms\"", 16 + 2,
                               p_dapm_mois_cfg->ttc_warning_2_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warning_1_ms\"", 16 + 2,
                               p_dapm_mois_cfg->ttc_warning_1_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"moving_off_zone_x_max_cm\"", 24 + 2,
                               p_dapm_mois_cfg->moving_off_zone_x_max_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mois_zone_lowspeed_length_cm\"", 28 + 2,
                               p_dapm_mois_cfg->mois_zone_lowspeed_length_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"moving_off_zone_dl_cm\"", 21 + 2,
                              p_dapm_mois_cfg->moving_off_zone_dl_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_bsis_cfg_S*/
void JSON_EncDAPM_bsis_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_bsis_cfg_S* p_dapm_bsis_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_cross_3_ms\"", 14 + 2,
                               p_dapm_bsis_cfg->ttc_cross_3_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_cross_4_ms\"", 14 + 2,
                               p_dapm_bsis_cfg->ttc_cross_4_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warning_1_ms\"", 16 + 2,
                               p_dapm_bsis_cfg->ttc_warning_1_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ttc_warning_2_ms\"", 16 + 2,
                               p_dapm_bsis_cfg->ttc_warning_2_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone_1_start_delta_dist_cm\"", 26 + 2,
                               p_dapm_bsis_cfg->zone_1_start_delta_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone_1_end_delta_dist_cm\"", 24 + 2,
                               p_dapm_bsis_cfg->zone_1_end_delta_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"zone_2_x_min_cm\"", 15 + 2,
                              p_dapm_bsis_cfg->zone_2_x_min_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"zone_2_x_max_cm\"", 15 + 2,
                              p_dapm_bsis_cfg->zone_2_x_max_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone1_width_mm\"", 14 + 2,
                               p_dapm_bsis_cfg->zone1_width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone3_width_mm\"", 14 + 2,
                               p_dapm_bsis_cfg->zone3_width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone1_dl_mm\"", 11 + 2,
                               p_dapm_bsis_cfg->zone1_dl_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone3_dl_mm\"", 11 + 2,
                               p_dapm_bsis_cfg->zone3_dl_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_ego_min_kmh\"", 13 + 2,
                               p_dapm_bsis_cfg->v_ego_min_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_ego_max_kmh\"", 13 + 2,
                               p_dapm_bsis_cfg->v_ego_max_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_target_min_kmh\"", 16 + 2,
                               p_dapm_bsis_cfg->v_target_min_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"v_target_max_kmh\"", 16 + 2,
                               p_dapm_bsis_cfg->v_target_max_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vehicle_category\"", 16 + 2,
                              p_dapm_bsis_cfg->vehicle_category );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone1_x_min_cm\"", 14 + 2,
                               p_dapm_bsis_cfg->zone1_x_min_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"zone1_x_max_cm\"", 14 + 2,
                               p_dapm_bsis_cfg->zone1_x_max_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DAPM_cafm_cfg_S*/
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
void JSON_EncDAPM_cafm_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DAPM_cafm_cfg_S* p_dapm_cafm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"colt_cfg\"", 8 + 2);

    JSON_EncDAPM_colt_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->colt_cfg );
#endif
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ebpl_cfg\"", 8 + 2);

    JSON_EncDAPM_ebpl_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->ebpl_cfg );
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rcwm_cfg\"", 8 + 2);

    JSON_EncDAPM_rcwm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->rcwm_cfg );
#endif
#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"fcta_cfg\"", 8 + 2);

    JSON_EncDAPM_fcta_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->fcta_cfg );
#endif
#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"rcta_cfg\"", 8 + 2);

    JSON_EncDAPM_rcta_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->rcta_cfg );
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cvw_cfg\"", 7 + 2);

    JSON_EncDAPM_cvw_cfg_S( p, p_fill_info, FALSE,
                            &p_dapm_cafm_cfg->cvw_cfg );
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dows_cfg\"", 8 + 2);

    JSON_EncDAPM_dows_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->dows_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"bsd_cfg\"", 7 + 2);

    JSON_EncDAPM_bsd_cfg_S( p, p_fill_info, FALSE,
                            &p_dapm_cafm_cfg->bsd_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mois_cfg\"", 8 + 2);

    JSON_EncDAPM_mois_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->mois_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"bsis_cfg\"", 8 + 2);

    JSON_EncDAPM_bsis_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_cafm_cfg->bsis_cfg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

/*KEY: DAPM_config_S*/
void JSON_EncDAPM_config_S( u8 *p,
                            struct SPOC_jsn_help_info_S* p_fill_info,
                            const bool_T is_array_but_not_first_member,
                            const struct DAPM_config_S* p_dapm_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dapm_cfg\"", 8 + 2);

    JSON_EncDAPM_dapm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->dapm_cfg );
#if (F_DAS_SECTOR_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vdim_cfg\"", 8 + 2);

    JSON_EncDAPM_vdim_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->vdim_cfg );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ulfm_cfg\"", 8 + 2);

    JSON_EncDAPM_ulfm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->ulfm_cfg );
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ulsm_cfg\"", 8 + 2);

    JSON_EncDAPM_ulsm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->ulsm_cfg );
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"objm_cfg\"", 8 + 2);

    JSON_EncDAPM_objm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->objm_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"odom_cfg\"", 8 + 2);

    JSON_EncDAPM_odom_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->odom_cfg );
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"film_cfg\"", 8 + 2);

    JSON_EncDAPM_film_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->film_cfg );
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vctm_cfg\"", 8 + 2);

    JSON_EncDAPM_vctm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->vctm_cfg );
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"mopm_cfg\"", 8 + 2);

    JSON_EncDAPM_mopm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->mopm_cfg );
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"colm_cfg\"", 8 + 2);

    JSON_EncDAPM_colm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->colm_cfg );
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gmpm_cfg\"", 8 + 2);

    JSON_EncDAPM_gmpm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->gmpm_cfg );
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"iebm_cfg\"", 8 + 2);

    JSON_EncDAPM_iebm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->iebm_cfg );
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"tanm_cfg\"", 8 + 2);

    JSON_EncDAPM_TANM_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->tanm_cfg );
#endif
#if (F_DAS_BSD_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dsfm_cfg\"", 8 + 2);

    JSON_EncDAPM_dsfm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->dsfm_cfg );
#endif
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cafm_cfg\"", 8 + 2);

    JSON_EncDAPM_cafm_cfg_S( p, p_fill_info, FALSE,
                             &p_dapm_config->cafm_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}


void JSON_EncInPartsDAPM_config_S(
    u8* const p,
    u8* const p_curr_struct_num,
    u16* const p_curr_struct_curr_chunk_id,
    bool_T* const p_is_complete,
    u16 *p_filled_chunk_size,
    struct SPOC_jsn_help_info_S* p_fill_info,
    const struct DAPM_config_S* p_dapm_cfg)
{
    bool_T is_something_encoded = FALSE;

    *p_is_complete = FALSE;

    switch (*p_curr_struct_num)
    {
    case 0:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, "{\"dapm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_dapm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->dapm_cfg);
        is_something_encoded = TRUE;
        break;
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    case 1:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"vdim_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_vdim_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->vdim_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
    case 2:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"ulfm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_ulfm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->ulfm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if ((F_DAS_EXCLUDE_ULS_FROM_LSMS_CFG == F_DAS_OFF) && (F_DAS_ULS_1 == F_DAS_ON))
    case 3:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"ulsm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_ulsm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->ulsm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    case 4:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"objm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_objm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->objm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
    case 5:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"odom_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_odom_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->odom_cfg);
        is_something_encoded = TRUE;
        break;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    case 6:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"film_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_film_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->film_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    case 7:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"vctm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_vctm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->vctm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    case 8:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"mopm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_mopm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->mopm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    case 9:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"colm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_colm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->colm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    case 10:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"gmpm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_gmpm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->gmpm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    case 11:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"iebm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_iebm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->iebm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    case 12:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"tanm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_TANM_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->tanm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_BSD_1 == F_DAS_ON)
    case 13:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"dsfm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_dsfm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->dsfm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    case 14:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cafm_cfg\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDAPM_cafm_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cafm_cfg);
        is_something_encoded = TRUE;
        break;
#endif
    default:
        break;
    }

    if (is_something_encoded == TRUE)
    {
        *p_curr_struct_curr_chunk_id = *p_curr_struct_curr_chunk_id + 1;
    }

    if ( (is_something_encoded == FALSE) || (p_fill_info->cur_pos < p_fill_info->end) )
    {
        if (*p_curr_struct_num == 14)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, "}", 1);
            *p_is_complete = TRUE;
        }
        *p_curr_struct_num = (*p_curr_struct_num + 1) % 15;
        *p_curr_struct_curr_chunk_id = 0;
    }

    if (p_fill_info->cur_pos < p_fill_info->end)
    {
        *p_filled_chunk_size = (u16)(p_fill_info->cur_pos - p_fill_info->start);
    }
    else
    {
        *p_filled_chunk_size = (u16)(p_fill_info->end - p_fill_info->start);
    }
}

