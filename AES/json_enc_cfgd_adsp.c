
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
#include "json_enc_cfgd_adsp.h"

/*KEY: ACCF_cfg_S*/
#if (ACCF_W_ENABLE == F_DAS_ON)
void JSON_EncACCF_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ACCF_cfg_S* p_accf_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trgt_start_vel_thresh_mps\"", 25 + 2,
                               p_accf_cfg->trgt_start_vel_thresh_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trgt_start_dist_thresh_m\"", 24 + 2,
                               p_accf_cfg->trgt_start_dist_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"stop_dist_ok_thresh_m\"", 21 + 2,
                               p_accf_cfg->stop_dist_ok_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"stop_dist_nok_thresh_m\"", 22 + 2,
                               p_accf_cfg->stop_dist_nok_thresh_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"p_near_lost_lock_dist_dyn_th_m\"", 30 + 2,
                                    &p_accf_cfg->p_near_lost_lock_dist_dyn_th_m[0],
                                    12 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"p_near_lost_lock_dist_egos_kph\"", 30 + 2,
                                    &p_accf_cfg->p_near_lost_lock_dist_egos_kph[0],
                                    12 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"reserved_f32\"", 12 + 2,
                               p_accf_cfg->reserved_f32 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu32( p, p_fill_info, member_id,
                                    "\"actv_time_w_ext_array_10th_s\"", 28 + 2,
                                    &p_accf_cfg->actv_time_w_ext_array_10th_s[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu32( p, p_fill_info, member_id,
                                    "\"deactv_time_w_ext_array_10th_s\"", 30 + 2,
                                    &p_accf_cfg->deactv_time_w_ext_array_10th_s[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"p_near_lost_add_short_dist_cm\"", 29 + 2,
                               p_accf_cfg->p_near_lost_add_short_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur1_wo_ext_on_time_10th_s\"", 27 + 2,
                               p_accf_cfg->blur1_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur2_wo_ext_on_time_10th_s\"", 27 + 2,
                               p_accf_cfg->blur2_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur3_wo_ext_on_time_10th_s\"", 27 + 2,
                               p_accf_cfg->blur3_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur1_wo_ext_off_time_10th_s\"", 28 + 2,
                               p_accf_cfg->blur1_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur2_wo_ext_off_time_10th_s\"", 28 + 2,
                               p_accf_cfg->blur2_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"blur3_wo_ext_off_time_10th_s\"", 28 + 2,
                               p_accf_cfg->blur3_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rain_wo_ext_on_time_10th_s\"", 26 + 2,
                               p_accf_cfg->rain_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rain_wo_ext_off_time_10th_s\"", 27 + 2,
                               p_accf_cfg->rain_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"splash1_wo_ext_on_time_10th_s\"", 29 + 2,
                               p_accf_cfg->splash1_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"splash2_wo_ext_on_time_10th_s\"", 29 + 2,
                               p_accf_cfg->splash2_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"splash1_wo_ext_off_time_10th_s\"", 30 + 2,
                               p_accf_cfg->splash1_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"splash2_wo_ext_off_time_10th_s\"", 30 + 2,
                               p_accf_cfg->splash2_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"fog_wo_ext_on_time_10th_s\"", 25 + 2,
                               p_accf_cfg->fog_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"fog_wo_ext_off_time_10th_s\"", 26 + 2,
                               p_accf_cfg->fog_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"sun_ray_wo_ext_on_time_10th_s\"", 29 + 2,
                               p_accf_cfg->sun_ray_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"sun_ray_wo_ext_off_time_10th_s\"", 30 + 2,
                               p_accf_cfg->sun_ray_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_sun_wo_ext_on_time_10th_s\"", 29 + 2,
                               p_accf_cfg->low_sun_wo_ext_on_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_sun_wo_ext_off_time_10th_s\"", 30 + 2,
                               p_accf_cfg->low_sun_wo_ext_off_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_autorest_off_sw_deg\"", 23 + 2,
                               p_accf_cfg->ext_autorest_off_sw_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_restart_short_10th_s\"", 25 + 2,
                               p_accf_cfg->time_restart_short_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_restart_extd_10th_s\"", 24 + 2,
                               p_accf_cfg->time_restart_extd_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"throttle_press_thrsh_dpcnt\"", 26 + 2,
                               p_accf_cfg->throttle_press_thrsh_dpcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lost_slope_thrsh_100thperc\"", 26 + 2,
                               p_accf_cfg->lost_slope_thrsh_100thperc );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lost_slope_host_speed_kph\"", 25 + 2,
                               p_accf_cfg->lost_slope_host_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lost_slope_max_dist_cm\"", 22 + 2,
                               p_accf_cfg->lost_slope_max_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reserved_u16\"", 12 + 2,
                               p_accf_cfg->reserved_u16 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_verify_obstr_time_10th_s\"", 28 + 2,
                              p_accf_cfg->min_verify_obstr_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timer_follow_to_hold_10th_s\"", 27 + 2,
                              p_accf_cfg->timer_follow_to_hold_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"frequent_lost_interv_10th_s\"", 27 + 2,
                              p_accf_cfg->frequent_lost_interv_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"restart_lim_acc_time_10th_s\"", 27 + 2,
                              p_accf_cfg->restart_lim_acc_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steps_debounce_trgt_start\"", 25 + 2,
                              p_accf_cfg->steps_debounce_trgt_start );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"frequent_lost_counter_num\"", 25 + 2,
                              p_accf_cfg->frequent_lost_counter_num );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur_w_ext_thrsh_actv\"", 21 + 2,
                              p_accf_cfg->blur_w_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur_w_ext_thsh_deact\"", 21 + 2,
                              p_accf_cfg->blur_w_ext_thsh_deact );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur1_wo_ext_thrsh_actv\"", 23 + 2,
                              p_accf_cfg->blur1_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur2_wo_ext_thrsh_actv\"", 23 + 2,
                              p_accf_cfg->blur2_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur3_wo_ext_thrsh_actv\"", 23 + 2,
                              p_accf_cfg->blur3_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur1_wo_ext_thrsh_deactv\"", 25 + 2,
                              p_accf_cfg->blur1_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur2_wo_ext_thrsh_deactv\"", 25 + 2,
                              p_accf_cfg->blur2_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"blur3_wo_ext_thrsh_deactv\"", 25 + 2,
                              p_accf_cfg->blur3_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rain_w_ext_thrsh_actv\"", 21 + 2,
                              p_accf_cfg->rain_w_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rain_w_ext_thrsh_deactv\"", 23 + 2,
                              p_accf_cfg->rain_w_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rain_wo_ext_thrsh_actv\"", 22 + 2,
                              p_accf_cfg->rain_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rain_wo_ext_thrsh_deactv\"", 24 + 2,
                              p_accf_cfg->rain_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splsh_w_ext_thrsh_actv\"", 22 + 2,
                              p_accf_cfg->splsh_w_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splsh_w_ext_thrsh_deactv\"", 24 + 2,
                              p_accf_cfg->splsh_w_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splash1_wo_ext_thrsh_actv\"", 25 + 2,
                              p_accf_cfg->splash1_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splash2_wo_ext_thrsh_actv\"", 25 + 2,
                              p_accf_cfg->splash2_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splash1_wo_ext_thrsh_deactv\"", 27 + 2,
                              p_accf_cfg->splash1_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"splash2_wo_ext_thrsh_deactv\"", 27 + 2,
                              p_accf_cfg->splash2_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fog_w_ext_thrsh_actv\"", 20 + 2,
                              p_accf_cfg->fog_w_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fog_w_ext_thrsh_deactv\"", 22 + 2,
                              p_accf_cfg->fog_w_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fog_wo_ext_thrsh_actv\"", 21 + 2,
                              p_accf_cfg->fog_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fog_wo_ext_thrsh_deactv\"", 23 + 2,
                              p_accf_cfg->fog_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sun_w_ext_ray_thrsh_act\"", 23 + 2,
                              p_accf_cfg->sun_w_ext_ray_thrsh_act );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sun_ray_w_ext_thrsh_deact\"", 25 + 2,
                              p_accf_cfg->sun_ray_w_ext_thrsh_deact );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sun_ray_wo_ext_thrsh_actv\"", 25 + 2,
                              p_accf_cfg->sun_ray_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sun_ray_wo_ext_thrsh_deactv\"", 27 + 2,
                              p_accf_cfg->sun_ray_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_sun_w_ext_thrsh_actv\"", 24 + 2,
                              p_accf_cfg->low_sun_w_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_sun_w_ext_thrsh_deactv\"", 26 + 2,
                              p_accf_cfg->low_sun_w_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_sun_wo_ext_thrsh_actv\"", 25 + 2,
                              p_accf_cfg->low_sun_wo_ext_thrsh_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_sun_wo_ext_thrsh_deactv\"", 27 + 2,
                              p_accf_cfg->low_sun_wo_ext_thrsh_deactv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lost_duration_slope_10th_s\"", 30 + 2,
                              p_accf_cfg->max_lost_duration_slope_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lost_duration_disappear_10th_s\"", 34 + 2,
                              p_accf_cfg->max_lost_duration_disappear_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timer_ped_con_hld_fllw_10th_s\"", 29 + 2,
                              p_accf_cfg->timer_ped_con_hld_fllw_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thrshld_dist_pedes_fllw_act_m\"", 29 + 2,
                              p_accf_cfg->thrshld_dist_pedes_fllw_act_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_pedestrian_dist_detect_m\"", 28 + 2,
                              p_accf_cfg->max_pedestrian_dist_detect_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_con_dist_detect_m\"", 21 + 2,
                              p_accf_cfg->max_con_dist_detect_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"check_possible_near_lost\"", 24 + 2,
                              p_accf_cfg->check_possible_near_lost );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ext_autorest_enable\"", 19 + 2,
                              p_accf_cfg->ext_autorest_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"autorest_accel_lim_enable\"", 25 + 2,
                              p_accf_cfg->autorest_accel_lim_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obstr_chk_hold_to_ctrl\"", 22 + 2,
                              p_accf_cfg->obstr_chk_hold_to_ctrl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obstr_chk_r2s_to_cruise\"", 23 + 2,
                              p_accf_cfg->obstr_chk_r2s_to_cruise );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obstr_chk_short_autorest\"", 24 + 2,
                              p_accf_cfg->obstr_chk_short_autorest );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ego_lane_path_actv_avail\"", 24 + 2,
                                   &p_accf_cfg->ego_lane_path_actv_avail[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"obj_det_furthr_dist_actv_avail\"", 30 + 2,
                                   &p_accf_cfg->obj_det_furthr_dist_actv_avail[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lane_det_actv_avail\"", 19 + 2,
                                   &p_accf_cfg->lane_det_actv_avail[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"frequent_lost_activ_avail\"", 25 + 2,
                              p_accf_cfg->frequent_lost_activ_avail );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lost_disappear_actv\"", 19 + 2,
                              p_accf_cfg->lost_disappear_actv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lost_slope_activ\"", 16 + 2,
                              p_accf_cfg->lost_slope_activ );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pedestrian_detection_activ\"", 26 + 2,
                              p_accf_cfg->pedestrian_detection_activ );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"construction_detection_activ\"", 28 + 2,
                              p_accf_cfg->construction_detection_activ );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved_u8\"", 11 + 2,
                              p_accf_cfg->reserved_u8 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ACCF_W_ENABLE == F_DAS_ON) */

/*KEY: ALCD_cfg_S*/
#if (ALCD_W_ENABLE == F_DAS_ON)
void JSON_EncALCD_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ALCD_cfg_S* p_alcd_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"to_be_collis_threshold_ttc_ms\"", 29 + 2,
                                p_alcd_cfg->to_be_collis_threshold_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"to_be_collis_timeGap_base_ms\"", 28 + 2,
                                p_alcd_cfg->to_be_collis_timeGap_base_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"safety_distance_threshold_cm\"", 28 + 2,
                                p_alcd_cfg->safety_distance_threshold_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"threshold_x_front_dist_cm\"", 25 + 2,
                                p_alcd_cfg->threshold_x_front_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"threshold_x_rear_dist_cm\"", 24 + 2,
                                p_alcd_cfg->threshold_x_rear_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lcs_front_shil_active_ttc_ms\"", 28 + 2,
                                p_alcd_cfg->lcs_front_shil_active_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lcs_front_shil_active_dtc_cm\"", 28 + 2,
                                p_alcd_cfg->lcs_front_shil_active_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lcs_rear_shil_active_ttc_ms\"", 27 + 2,
                                p_alcd_cfg->lcs_rear_shil_active_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lcs_rear_shil_active_dtc_cm\"", 27 + 2,
                                p_alcd_cfg->lcs_rear_shil_active_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"elk_overtaking_dtc_cm\"", 21 + 2,
                                p_alcd_cfg->elk_overtaking_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"elk_target_min_rel_vel_cmps\"", 27 + 2,
                                p_alcd_cfg->elk_target_min_rel_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"elk_overtaking_ttc_ms\"", 21 + 2,
                               p_alcd_cfg->elk_overtaking_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"elk_target_min_abs_vel_cmps\"", 27 + 2,
                               p_alcd_cfg->elk_target_min_abs_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"elk_target_max_abs_vel_cmps\"", 27 + 2,
                               p_alcd_cfg->elk_target_max_abs_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"elk_target_max_rel_vel_cmps\"", 27 + 2,
                               p_alcd_cfg->elk_target_max_rel_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outer_line_lateral_dist_cm\"", 26 + 2,
                               p_alcd_cfg->outer_line_lateral_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ego_line_lateral_dist_cm\"", 24 + 2,
                               p_alcd_cfg->ego_line_lateral_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"critical_dist_driver_reaction_time_ms\"", 37 + 2,
                               p_alcd_cfg->critical_dist_driver_reaction_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"critical_dist_final_time_gap_ms\"", 31 + 2,
                               p_alcd_cfg->critical_dist_final_time_gap_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"critical_dist_decel_10th_mpss\"", 29 + 2,
                              p_alcd_cfg->critical_dist_decel_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_bicycle_detect_ovt_objs\"", 29 + 2,
                              p_alcd_cfg->allow_bicycle_detect_ovt_objs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_car_detection_for_shil_flag\"", 33 + 2,
                              p_alcd_cfg->allow_car_detection_for_shil_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"regulation_speed_kph\"", 20 + 2,
                              p_alcd_cfg->regulation_speed_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALCD_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_speed_thresh_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lcs_speed_thresh_cfg_S* p_alfu_lcs_speed_thresh_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_out_kmph\"", 15 + 2,
                              p_alfu_lcs_speed_thresh_cfg->higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_in_kmph\"", 14 + 2,
                              p_alfu_lcs_speed_thresh_cfg->higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_in_kmph\"", 13 + 2,
                              p_alfu_lcs_speed_thresh_cfg->lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_out_kmph\"", 14 + 2,
                              p_alfu_lcs_speed_thresh_cfg->lower_out_kmph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_lane_recog_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_lane_recog_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lcs_lane_recog_cfg_S* p_alfu_lcs_lane_recog_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vefo_max_driven_dist_m\"", 22 + 2,
                               p_alfu_lcs_lane_recog_cfg->vefo_max_driven_dist_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"lane_recognition_thrsh_spd_kmph\"", 31 + 2,
                                    &p_alfu_lcs_lane_recog_cfg->lane_recognition_thrsh_spd_kmph[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lane_recognition_thrsh_time_s\"", 29 + 2,
                                   &p_alfu_lcs_lane_recog_cfg->lane_recognition_thrsh_time_s[0],
                                   10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_recog_dec_time_10th_s\"", 26 + 2,
                              p_alfu_lcs_lane_recog_cfg->lane_recog_dec_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_wait_to_act_time_10th_s\"", 28 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_wait_to_act_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_str_trq_act_th_10th_Nm\"", 27 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_str_trq_act_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_str_trq_deact_th_10th_Nm\"", 29 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_str_trq_deact_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_speed_act_thresh_kmph\"", 26 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_speed_act_thresh_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_estimated_wo_prev_status\"", 30 + 2,
                              p_alfu_lcs_lane_recog_cfg->allow_estimated_wo_prev_status );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_speed_deact_thresh_kmph\"", 28 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_speed_deact_thresh_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_str_ang_act_thresh_deg\"", 27 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_str_ang_act_thresh_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_vehfollow_wo_prev_status\"", 30 + 2,
                              p_alfu_lcs_lane_recog_cfg->allow_vehfollow_wo_prev_status );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vefo_str_ang_deact_thresh_deg\"", 29 + 2,
                              p_alfu_lcs_lane_recog_cfg->vefo_str_ang_deact_thresh_deg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_handsoff_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_handsoff_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lcs_handsoff_cfg_S* p_alfu_lcs_handsoff_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_min_speed_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level2_min_speed_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_max_speed_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level2_max_speed_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_straight_time_10th_s\"", 27 + 2,
                               p_alfu_lcs_handsoff_cfg->level2_straight_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_curvature_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level2_curvature_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_min_speed_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level3_min_speed_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_max_speed_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level3_max_speed_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_straight_time_10th_s\"", 27 + 2,
                               p_alfu_lcs_handsoff_cfg->level3_straight_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_curvature_time_10th_s\"", 28 + 2,
                               p_alfu_lcs_handsoff_cfg->level3_curvature_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hod_level4_th_10th_s\"", 20 + 2,
                               p_alfu_lcs_handsoff_cfg->hod_level4_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mrm_stage1_th_10th_s\"", 20 + 2,
                               p_alfu_lcs_handsoff_cfg->mrm_stage1_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mrm_stage1_decel_req_cmpss\"", 26 + 2,
                               p_alfu_lcs_handsoff_cfg->mrm_stage1_decel_req_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mrm_stage2_decel_req_cmpss\"", 26 + 2,
                               p_alfu_lcs_handsoff_cfg->mrm_stage2_decel_req_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mrm_final_desired_sp_100th_kph\"", 30 + 2,
                               p_alfu_lcs_handsoff_cfg->mrm_final_desired_sp_100th_kph );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"level1_speed_bp_kmph\"", 20 + 2,
                                    &p_alfu_lcs_handsoff_cfg->level1_speed_bp_kmph[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"level1_straight_time_s\"", 22 + 2,
                                    &p_alfu_lcs_handsoff_cfg->level1_straight_time_s[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"level1_curvature_time_s\"", 23 + 2,
                                    &p_alfu_lcs_handsoff_cfg->level1_curvature_time_s[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"radius_min_m\"", 12 + 2,
                               p_alfu_lcs_handsoff_cfg->radius_min_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"radius_max_m\"", 12 + 2,
                               p_alfu_lcs_handsoff_cfg->radius_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_min_kmph\"", 14 + 2,
                              p_alfu_lcs_handsoff_cfg->speed_min_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_max_kmph\"", 14 + 2,
                              p_alfu_lcs_handsoff_cfg->speed_max_kmph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_steering_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_steering_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lcs_steering_cfg_S* p_alfu_lcs_steering_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_cncl_excd_time_10th_s\"", 29 + 2,
                               p_alfu_lcs_steering_cfg->str_trq_cncl_excd_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_spd_cncl_spd1_10th_Nmps\"", 31 + 2,
                               p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd1_10th_Nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_spd_cncl_spd2_10th_Nmps\"", 31 + 2,
                               p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd2_10th_Nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_spd_cncl_spd3_10th_Nmps\"", 31 + 2,
                               p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd3_10th_Nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_spd_cncl_excd_time_10th_s\"", 29 + 2,
                              p_alfu_lcs_steering_cfg->str_spd_cncl_excd_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_spd_cncl_keep_time_10th_s\"", 29 + 2,
                              p_alfu_lcs_steering_cfg->str_spd_cncl_keep_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_resume_th_10th_Nm\"", 25 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_resume_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_angle_range_thresh_deg\"", 26 + 2,
                              p_alfu_lcs_steering_cfg->str_angle_range_thresh_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_cncl_th_10th_Nm\"", 23 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_cncl_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_spd_cncl_thresh_degps\"", 25 + 2,
                              p_alfu_lcs_steering_cfg->str_spd_cncl_thresh_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_cncl_keep_10th_s\"", 24 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_cncl_keep_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_spd_cncl_trq_1_10th_Nm\"", 30 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_spd_cncl_trq_1_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_spd_cncl_trq_2_10th_Nm\"", 30 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_spd_cncl_trq_2_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_spd_cncl_excd_10th_s\"", 28 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_spd_cncl_excd_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_trq_spd_cncl_keep_10th_s\"", 28 + 2,
                              p_alfu_lcs_steering_cfg->str_trq_spd_cncl_keep_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_preproc_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_preproc_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ALFU_lcs_preproc_cfg_S* p_alfu_lcs_preproc_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_thresh\"", 12 + 2);

    JSON_EncALFU_lcs_speed_thresh_cfg_S( p, p_fill_info, FALSE,
                                         &p_alfu_lcs_preproc_cfg->speed_thresh );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_recognition\"", 16 + 2);

    JSON_EncALFU_lcs_lane_recog_cfg_S( p, p_fill_info, FALSE,
                                       &p_alfu_lcs_preproc_cfg->lane_recognition );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"handsoff\"", 8 + 2);

    JSON_EncALFU_lcs_handsoff_cfg_S( p, p_fill_info, FALSE,
                                     &p_alfu_lcs_preproc_cfg->handsoff );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"steering\"", 8 + 2);

    JSON_EncALFU_lcs_steering_cfg_S( p, p_fill_info, FALSE,
                                     &p_alfu_lcs_preproc_cfg->steering );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"reactivation_max_heading_angle_deg\"", 34 + 2,
                               p_alfu_lcs_preproc_cfg->reactivation_max_heading_angle_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_departure_thresh_cm\"", 24 + 2,
                               p_alfu_lcs_preproc_cfg->lane_departure_thresh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_center_thresh_cm\"", 21 + 2,
                               p_alfu_lcs_preproc_cfg->lane_center_thresh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_center_time_ms\"", 19 + 2,
                               p_alfu_lcs_preproc_cfg->lane_center_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_in_cm\"", 19 + 2,
                               p_alfu_lcs_preproc_cfg->lanewidth_max_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_out_cm\"", 20 + 2,
                               p_alfu_lcs_preproc_cfg->lanewidth_max_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_in_cm\"", 19 + 2,
                               p_alfu_lcs_preproc_cfg->lanewidth_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_out_cm\"", 20 + 2,
                               p_alfu_lcs_preproc_cfg->lanewidth_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"no_decel_dur_time_10th_s\"", 24 + 2,
                               p_alfu_lcs_preproc_cfg->no_decel_dur_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"inhibit_dist_thresh_m\"", 21 + 2,
                               p_alfu_lcs_preproc_cfg->inhibit_dist_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"inhibit_time_thresh_s\"", 21 + 2,
                               p_alfu_lcs_preproc_cfg->inhibit_time_thresh_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"decel_th_cmps2\"", 14 + 2,
                                p_alfu_lcs_preproc_cfg->decel_th_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_time_out_10th_s\"", 21 + 2,
                              p_alfu_lcs_preproc_cfg->brake_time_out_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"after_winker_off_dur_10th_s\"", 27 + 2,
                              p_alfu_lcs_preproc_cfg->after_winker_off_dur_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"after_winker_on_dur_10th_s\"", 26 + 2,
                              p_alfu_lcs_preproc_cfg->after_winker_on_dur_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_stop_n_go_kmph\"", 20 + 2,
                              p_alfu_lcs_preproc_cfg->speed_stop_n_go_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"decel_th_passed_dur_time_10th_s\"", 31 + 2,
                              p_alfu_lcs_preproc_cfg->decel_th_passed_dur_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"no_decel_th_cmps2\"", 17 + 2,
                               p_alfu_lcs_preproc_cfg->no_decel_th_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"inhibit_speed_thresh_kmph\"", 25 + 2,
                              p_alfu_lcs_preproc_cfg->inhibit_speed_thresh_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"inhibit_time_speed_thresh_kmph\"", 30 + 2,
                              p_alfu_lcs_preproc_cfg->inhibit_time_speed_thresh_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_external_handsoff_lvl\"", 25 + 2,
                              p_alfu_lcs_preproc_cfg->use_external_handsoff_lvl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_acc_active\"", 17 + 2,
                              p_alfu_lcs_preproc_cfg->enable_acc_active );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_brake_pressed\"", 20 + 2,
                              p_alfu_lcs_preproc_cfg->enable_brake_pressed );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lcs_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_lcs_cfg_S* p_alfu_lcs_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"preproc\"", 7 + 2);

    JSON_EncALFU_lcs_preproc_cfg_S( p, p_fill_info, FALSE,
                                    &p_alfu_lcs_cfg->preproc );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"safty_sys_overl_dec_time_100th_s\"", 32 + 2,
                               p_alfu_lcs_cfg->safty_sys_overl_dec_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_low_speed\"", 16 + 2,
                              p_alfu_lcs_cfg->enable_low_speed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_high_speed\"", 17 + 2,
                              p_alfu_lcs_cfg->enable_high_speed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ignore_blinker_slca\"", 19 + 2,
                              p_alfu_lcs_cfg->ignore_blinker_slca );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_hod_check_turn_ind\"", 25 + 2,
                              p_alfu_lcs_cfg->enable_hod_check_turn_ind );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"chck_hod_lcs_turn_ind_inhibit\"", 29 + 2,
                              p_alfu_lcs_cfg->chck_hod_lcs_turn_ind_inhibit );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_steering_torque_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_steering_torque_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct ALFU_lka_steering_torque_cfg_S* p_alfu_lka_steering_torque_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_trq_th_1_a_100th_Nm\"", 23 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_trq_th_1_a_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_vel_th_1_b_10th_degps\"", 25 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_vel_th_1_b_10th_degps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_vel_and_trq_1_d_time_ms\"", 27 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_vel_and_trq_1_d_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_vel_and_trq_1_sb_time_ms\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_vel_and_trq_1_sb_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_1_a_100th_Nm\"", 19 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_1_a_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_1_b_10th_Nmps\"", 24 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_1_b_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_1_d_time_ms\"", 27 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_1_d_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_1_sb_time_ms\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_1_sb_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_2_a_100th_Nm\"", 19 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_2_a_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_2_b_10th_Nmps\"", 24 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_2_b_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_2_d_time_ms\"", 27 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_2_d_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_2_sb_time_ms\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_2_sb_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_5_a_100th_Nm\"", 19 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_5_a_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_5_b_10th_Nmps\"", 24 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_5_b_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_5_d_time_ms\"", 27 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_5_d_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_and_trq_5_sb_time_ms\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_5_sb_time_ms[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_trq_th_1_a_r79_100th_Nm\"", 27 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_trq_th_1_a_r79_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_vel_th_1_b_r79_10th_degps\"", 29 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_vel_th_1_b_r79_10th_degps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_1_a_r79_100th_Nm\"", 23 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_1_a_r79_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_1_b_r79_10th_Nmps\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_1_b_r79_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_2_a_r79_100th_Nm\"", 23 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_2_a_r79_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_2_b_r79_10th_Nmps\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_2_b_r79_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_th_5_a_r79_100th_Nm\"", 23 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_th_5_a_r79_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trq_vel_th_5_b_r79_10th_Nmps\"", 28 + 2,
                                    &p_alfu_lka_steering_torque_cfg->trq_vel_th_5_b_r79_10th_Nmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_trq_timer_res_th_100th_Nm\"", 29 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_trq_timer_res_th_100th_Nm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"str_vel_timer_res_th_10th_degps\"", 31 + 2,
                                    &p_alfu_lka_steering_torque_cfg->str_vel_timer_res_th_10th_degps[0],
                                    2 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_driver_operation_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_driver_operation_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct ALFU_lka_driver_operation_cfg_S* p_alfu_lka_driver_operation_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"steering_torque\"", 15 + 2);

    JSON_EncALFU_lka_steering_torque_cfg_S( p, p_fill_info, FALSE,
                                            &p_alfu_lka_driver_operation_cfg->steering_torque );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"accel_pedal_th_a\"", 16 + 2,
                               p_alfu_lka_driver_operation_cfg->accel_pedal_th_a );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"accel_pedal_th_b_pcnt\"", 21 + 2,
                               p_alfu_lka_driver_operation_cfg->accel_pedal_th_b_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_pedal_th_pcnt\"", 19 + 2,
                              p_alfu_lka_driver_operation_cfg->brake_pedal_th_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"eps_str_scan_cycle_time_ms\"", 26 + 2,
                              p_alfu_lka_driver_operation_cfg->eps_str_scan_cycle_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_speed_th_kmph\"", 17 + 2,
                              p_alfu_lka_driver_operation_cfg->low_speed_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_ctrl_detect_time_th_10th_s\"", 30 + 2,
                              p_alfu_lka_driver_operation_cfg->low_ctrl_detect_time_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accel_pedal_sb_time_10th_s\"", 26 + 2,
                              p_alfu_lka_driver_operation_cfg->accel_pedal_sb_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"winker_on_sb_time_10th_s\"", 24 + 2,
                              p_alfu_lka_driver_operation_cfg->winker_on_sb_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"winker_off_sb_time_10th_s\"", 25 + 2,
                              p_alfu_lka_driver_operation_cfg->winker_off_sb_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_driveroper_time_10th_s\"", 27 + 2,
                              p_alfu_lka_driver_operation_cfg->wait_driveroper_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_ctrl_detect_time2_th_10th_s\"", 31 + 2,
                              p_alfu_lka_driver_operation_cfg->low_ctrl_detect_time2_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_departure_thresh_cm\"", 24 + 2,
                              p_alfu_lka_driver_operation_cfg->lane_departure_thresh_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_operation_time_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_operation_time_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct ALFU_lka_operation_time_cfg_S* p_alfu_lka_operation_time_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"assist_time_th_10th_s\"", 21 + 2,
                              p_alfu_lka_operation_time_cfg->assist_time_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"non_assist_time_th_10th_s\"", 25 + 2,
                                   &p_alfu_lka_operation_time_cfg->non_assist_time_th_10th_s[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_info_op_time_th_10th_s\"", 26 + 2,
                              p_alfu_lka_operation_time_cfg->str_info_op_time_th_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_speed_ranges_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_speed_ranges_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lka_speed_ranges_cfg_S* p_alfu_lka_speed_ranges_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elk_vel_th_a_kmph\"", 17 + 2,
                              p_alfu_lka_speed_ranges_cfg->elk_vel_th_a_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elk_vel_th_b_kmph\"", 17 + 2,
                              p_alfu_lka_speed_ranges_cfg->elk_vel_th_b_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_vel_th_a_kmph\"", 16 + 2,
                              p_alfu_lka_speed_ranges_cfg->lm_vel_th_a_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_vel_th_b_kmph\"", 16 + 2,
                              p_alfu_lka_speed_ranges_cfg->lm_vel_th_b_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_vel_th_a_kmph\"", 17 + 2,
                              p_alfu_lka_speed_ranges_cfg->vru_vel_th_a_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_vel_th_b_kmph\"", 17 + 2,
                              p_alfu_lka_speed_ranges_cfg->vru_vel_th_b_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elk_vel_th_a_out_kmph\"", 21 + 2,
                              p_alfu_lka_speed_ranges_cfg->elk_vel_th_a_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elk_vel_th_b_out_kmph\"", 21 + 2,
                              p_alfu_lka_speed_ranges_cfg->elk_vel_th_b_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_vel_th_a_out_kmph\"", 20 + 2,
                              p_alfu_lka_speed_ranges_cfg->lm_vel_th_a_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_vel_th_b_out_kmph\"", 20 + 2,
                              p_alfu_lka_speed_ranges_cfg->lm_vel_th_b_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_vel_th_a_out_kmph\"", 21 + 2,
                              p_alfu_lka_speed_ranges_cfg->vru_vel_th_a_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_vel_th_b_out_kmph\"", 21 + 2,
                              p_alfu_lka_speed_ranges_cfg->vru_vel_th_b_out_kmph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_vehicle_status_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_vehicle_status_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct ALFU_lka_vehicle_status_cfg_S* p_alfu_lka_vehicle_status_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"operation_time\"", 14 + 2);

    JSON_EncALFU_lka_operation_time_cfg_S( p, p_fill_info, FALSE,
                                           &p_alfu_lka_vehicle_status_cfg->operation_time );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_ranges\"", 12 + 2);

    JSON_EncALFU_lka_speed_ranges_cfg_S( p, p_fill_info, FALSE,
                                         &p_alfu_lka_vehicle_status_cfg->speed_ranges );
#endif

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"host_not_conv_vel_th_1_100th_mps\"", 32 + 2,
                                p_alfu_lka_vehicle_status_cfg->host_not_conv_vel_th_1_100th_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"host_not_conv_vel_th_2_100th_mps\"", 32 + 2,
                                p_alfu_lka_vehicle_status_cfg->host_not_conv_vel_th_2_100th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_angle_range_thresh_deg\"", 26 + 2,
                               p_alfu_lka_vehicle_status_cfg->str_angle_range_thresh_deg );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"hst_ncnv_prctlex_th1_100th_mps\"", 30 + 2,
                                p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctlex_th1_100th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"host_not_conv_rad_max_m\"", 23 + 2,
                               p_alfu_lka_vehicle_status_cfg->host_not_conv_rad_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"host_not_conv_rad_min_m\"", 23 + 2,
                               p_alfu_lka_vehicle_status_cfg->host_not_conv_rad_min_m );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"hst_ncnv_prctlex_th2_100th_mps\"", 30 + 2,
                                p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctlex_th2_100th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vel_in_range_sb_time_10th_s\"", 27 + 2,
                              p_alfu_lka_vehicle_status_cfg->vel_in_range_sb_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vel_in_range_d_time_10th_s\"", 26 + 2,
                              p_alfu_lka_vehicle_status_cfg->vel_in_range_d_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_not_conv_d_time_10th_s\"", 27 + 2,
                              p_alfu_lka_vehicle_status_cfg->host_not_conv_d_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_not_conv_pos_fac_max_pcnt\"", 30 + 2,
                              p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_fac_max_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_not_conv_pos_fac_min_pcnt\"", 30 + 2,
                              p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_fac_min_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_not_conv_pos_pcmss_th_cm\"", 29 + 2,
                              p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_pcmss_th_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"tlc_pos_departure_th_10th_s\"", 27 + 2,
                              p_alfu_lka_vehicle_status_cfg->tlc_pos_departure_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_of_act_reset_time_s\"", 23 + 2,
                              p_alfu_lka_vehicle_status_cfg->num_of_act_reset_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_of_activations_th\"", 21 + 2,
                              p_alfu_lka_vehicle_status_cfg->num_of_activations_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hst_ncnv_prctl_ex_pos_th_cm\"", 27 + 2,
                              p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctl_ex_pos_th_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_lane_width_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_lane_width_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_lane_width_cfg_S* p_alfu_lka_lane_width_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"low_limit_on_cm\"", 15 + 2,
                                    &p_alfu_lka_lane_width_cfg->low_limit_on_cm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"low_limit_off_cm\"", 16 + 2,
                                    &p_alfu_lka_lane_width_cfg->low_limit_off_cm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_range_d_time_10th_s\"", 22 + 2,
                              p_alfu_lka_lane_width_cfg->in_range_d_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_th_kmph\"", 13 + 2,
                              p_alfu_lka_lane_width_cfg->speed_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"upper_limit_on_m\"", 16 + 2,
                              p_alfu_lka_lane_width_cfg->upper_limit_on_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"upper_limit_off_m\"", 17 + 2,
                              p_alfu_lka_lane_width_cfg->upper_limit_off_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stable_d_time_10th_s\"", 20 + 2,
                              p_alfu_lka_lane_width_cfg->stable_d_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stable_diff_th_10th_m\"", 21 + 2,
                              p_alfu_lka_lane_width_cfg->stable_diff_th_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stable_step_time_10th_s\"", 23 + 2,
                              p_alfu_lka_lane_width_cfg->stable_step_time_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_host_in_lane_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_host_in_lane_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ALFU_lka_host_in_lane_cfg_S* p_alfu_lka_host_in_lane_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"inner_lane_dist_th_cm\"", 21 + 2,
                              p_alfu_lka_host_in_lane_cfg->inner_lane_dist_th_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lm_d_time_10th_s\"", 16 + 2,
                                   &p_alfu_lka_host_in_lane_cfg->lm_d_time_10th_s[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"re_d_time_10th_s\"", 16 + 2,
                                   &p_alfu_lka_host_in_lane_cfg->re_d_time_10th_s[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"onc_d_time_10th_s\"", 17 + 2,
                                   &p_alfu_lka_host_in_lane_cfg->onc_d_time_10th_s[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"vru_d_time_10th_s\"", 17 + 2,
                                   &p_alfu_lka_host_in_lane_cfg->vru_d_time_10th_s[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"latface_departure_re_ttc_10th_s\"", 31 + 2,
                              p_alfu_lka_host_in_lane_cfg->latface_departure_re_ttc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_y_jump_cm\"", 13 + 2,
                              p_alfu_lka_host_in_lane_cfg->max_y_jump_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"consider_velocity_range\"", 23 + 2,
                              p_alfu_lka_host_in_lane_cfg->consider_velocity_range );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_environment_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_environment_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ALFU_lka_environment_cfg_S* p_alfu_lka_environment_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_width\"", 10 + 2);

    JSON_EncALFU_lka_lane_width_cfg_S( p, p_fill_info, FALSE,
                                       &p_alfu_lka_environment_cfg->lane_width );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"host_in_lane\"", 12 + 2);

    JSON_EncALFU_lka_host_in_lane_cfg_S( p, p_fill_info, FALSE,
                                         &p_alfu_lka_environment_cfg->host_in_lane );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_obj_ttc_ms\"", 16 + 2,
                               p_alfu_lka_environment_cfg->front_obj_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_obj_dtc_cm\"", 15 + 2,
                               p_alfu_lka_environment_cfg->rear_obj_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"outside_lane_dist_th_10th_m\"", 27 + 2,
                               p_alfu_lka_environment_cfg->outside_lane_dist_th_10th_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_thresholds_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_thresholds_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_thresholds_cfg_S* p_alfu_lka_thresholds_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pre_ctrl_pos_100th_gain\"", 23 + 2,
                                     &p_alfu_lka_thresholds_cfg->pre_ctrl_pos_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pre_ctrl_pos_th_max_cm\"", 22 + 2,
                                     &p_alfu_lka_thresholds_cfg->pre_ctrl_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"str_info_pos_100th_gain\"", 23 + 2,
                                     &p_alfu_lka_thresholds_cfg->str_info_pos_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"str_info_pos_th_max_cm\"", 22 + 2,
                                     &p_alfu_lka_thresholds_cfg->str_info_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"str_assist_pos_100th_gain\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->str_assist_pos_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"str_assist_pos_th_max_cm\"", 24 + 2,
                                     &p_alfu_lka_thresholds_cfg->str_assist_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"re_pre_ctrl_time_th_100th_s\"", 27 + 2,
                                    &p_alfu_lka_thresholds_cfg->re_pre_ctrl_time_th_100th_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"re_str_assist_time_th_100th_s\"", 29 + 2,
                                    &p_alfu_lka_thresholds_cfg->re_str_assist_time_th_100th_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"onc_prectrl_pos_100th_gain\"", 26 + 2,
                                     &p_alfu_lka_thresholds_cfg->onc_prectrl_pos_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"onc_prectrl_pos_th_max_cm\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->onc_prectrl_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"onc_str_assist_100th_gain\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->onc_str_assist_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"onc_str_assist_pos_th_max_cm\"", 28 + 2,
                                     &p_alfu_lka_thresholds_cfg->onc_str_assist_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"onc_str_assist_d_time_100th_s\"", 29 + 2,
                                    &p_alfu_lka_thresholds_cfg->onc_str_assist_d_time_100th_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ovt_prectrl_100th_gain\"", 22 + 2,
                                     &p_alfu_lka_thresholds_cfg->ovt_prectrl_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ovt_prectrl_pos_th_max_cm\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->ovt_prectrl_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ovt_str_assist_100th_gain\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->ovt_str_assist_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ovt_str_assist_pos_th_max_cm\"", 28 + 2,
                                     &p_alfu_lka_thresholds_cfg->ovt_str_assist_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ovt_str_assist_d_time_100th_s\"", 29 + 2,
                                    &p_alfu_lka_thresholds_cfg->ovt_str_assist_d_time_100th_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"vru_prectrl_100th_gain\"", 22 + 2,
                                     &p_alfu_lka_thresholds_cfg->vru_prectrl_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"vru_prectrl_pos_th_max_cm\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->vru_prectrl_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"vru_str_assist_100th_gain\"", 25 + 2,
                                     &p_alfu_lka_thresholds_cfg->vru_str_assist_100th_gain[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"vru_str_assist_pos_th_max_cm\"", 28 + 2,
                                     &p_alfu_lka_thresholds_cfg->vru_str_assist_pos_th_max_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"vru_str_assist_d_time_100th_s\"", 29 + 2,
                                    &p_alfu_lka_thresholds_cfg->vru_str_assist_d_time_100th_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"prectrl_pos_off_offset_rel_cm\"", 29 + 2,
                                p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_rel_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"prectrl_pos_off_offset_abs_cm\"", 29 + 2,
                                p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_abs_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"prectrl_pos_off_lat_th_100th_mps\"", 32 + 2,
                                p_alfu_lka_thresholds_cfg->prectrl_pos_off_lat_th_100th_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pre_ctrl_off_lat_speed_th_cmps\"", 30 + 2,
                                p_alfu_lka_thresholds_cfg->pre_ctrl_off_lat_speed_th_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vru_curv_rad_activate_m\"", 23 + 2,
                               p_alfu_lka_thresholds_cfg->vru_curv_rad_activate_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ped_ttc_th_ms\"", 13 + 2,
                                    &p_alfu_lka_thresholds_cfg->ped_ttc_th_ms[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"cyclist_ttc_th_ms\"", 17 + 2,
                                    &p_alfu_lka_thresholds_cfg->cyclist_ttc_th_ms[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"onc_ttc_th_ms\"", 13 + 2,
                                    &p_alfu_lka_thresholds_cfg->onc_ttc_th_ms[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"onc_ttc_lower_limit_ms\"", 22 + 2,
                               p_alfu_lka_thresholds_cfg->onc_ttc_lower_limit_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ovt_ttc_th_ms\"", 13 + 2,
                                    &p_alfu_lka_thresholds_cfg->ovt_ttc_th_ms[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"onc_curv_rad_activate_m\"", 23 + 2,
                               p_alfu_lka_thresholds_cfg->onc_curv_rad_activate_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ovt_dtc_th_cm\"", 13 + 2,
                                    &p_alfu_lka_thresholds_cfg->ovt_dtc_th_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"onc_curv_rad_deactivate_m\"", 25 + 2,
                               p_alfu_lka_thresholds_cfg->onc_curv_rad_deactivate_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"pre_ctrl_start_pnt_cm\"", 21 + 2,
                                    &p_alfu_lka_thresholds_cfg->pre_ctrl_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"pre_ctrl_end_pnt_1_cm\"", 21 + 2,
                               p_alfu_lka_thresholds_cfg->pre_ctrl_end_pnt_1_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"pre_ctrl_end_pnt_2_cm\"", 21 + 2,
                               p_alfu_lka_thresholds_cfg->pre_ctrl_end_pnt_2_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"str_info_start_pnt_cm\"", 21 + 2,
                                    &p_alfu_lka_thresholds_cfg->str_info_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"str_info_pos_off_th_init_cm\"", 27 + 2,
                               p_alfu_lka_thresholds_cfg->str_info_pos_off_th_init_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"str_assist_start_pnt_cm\"", 23 + 2,
                                    &p_alfu_lka_thresholds_cfg->str_assist_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"onc_prectrl_start_pnt_cm\"", 24 + 2,
                                    &p_alfu_lka_thresholds_cfg->onc_prectrl_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"onc_str_assist_start_pnt_cm\"", 27 + 2,
                                    &p_alfu_lka_thresholds_cfg->onc_str_assist_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"ovt_prectrl_start_pnt_cm\"", 24 + 2,
                                    &p_alfu_lka_thresholds_cfg->ovt_prectrl_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"ovt_str_assist_start_pnt_cm\"", 27 + 2,
                                    &p_alfu_lka_thresholds_cfg->ovt_str_assist_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"vru_prectrl_start_pnt_cm\"", 24 + 2,
                                    &p_alfu_lka_thresholds_cfg->vru_prectrl_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"vru_str_assist_start_pnt_cm\"", 27 + 2,
                                    &p_alfu_lka_thresholds_cfg->vru_str_assist_start_pnt_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prectrl_d_time_100th_s\"", 22 + 2,
                              p_alfu_lka_thresholds_cfg->prectrl_d_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prectrl_sb_time_100th_s\"", 23 + 2,
                              p_alfu_lka_thresholds_cfg->prectrl_sb_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prectrl_pos_off_lat_time_10th_s\"", 31 + 2,
                              p_alfu_lka_thresholds_cfg->prectrl_pos_off_lat_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_assist_d_time_100th_s\"", 25 + 2,
                              p_alfu_lka_thresholds_cfg->str_assist_d_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"str_assist_sb_time_100th_s\"", 26 + 2,
                              p_alfu_lka_thresholds_cfg->str_assist_sb_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prectrl_pos_off_offset_abs_ena\"", 30 + 2,
                              p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_abs_ena );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_ldw_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_ldw_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct ALFU_lka_ldw_cfg_S* p_alfu_lka_ldw_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pos_on_100th_gain\"", 17 + 2,
                                     &p_alfu_lka_ldw_cfg->pos_on_100th_gain[0],
                                     3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pos_on_th_max_cm\"", 16 + 2,
                                     &p_alfu_lka_ldw_cfg->pos_on_th_max_cm[0],
                                     3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"pos_on_th_cm\"", 12 + 2,
                                    &p_alfu_lka_ldw_cfg->pos_on_th_cm[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"pos_off_th_cm\"", 13 + 2,
                                    &p_alfu_lka_ldw_cfg->pos_off_th_cm[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pos_on_offset_re_cm\"", 19 + 2,
                              p_alfu_lka_ldw_cfg->pos_on_offset_re_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"lat_vel_off_th_100th_mps\"", 24 + 2,
                                    &p_alfu_lka_ldw_cfg->lat_vel_off_th_100th_mps[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"on_time_th_10th_s\"", 17 + 2,
                                   &p_alfu_lka_ldw_cfg->on_time_th_10th_s[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"off_time_th_10th_s\"", 18 + 2,
                                   &p_alfu_lka_ldw_cfg->off_time_th_10th_s[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ptf_ldw_active\"", 17 + 2,
                              p_alfu_lka_ldw_cfg->is_ptf_ldw_active );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dshil_ldw_offset_cm\"", 19 + 2,
                              p_alfu_lka_ldw_cfg->dshil_ldw_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dshil_ldw_gain_100th\"", 20 + 2,
                              p_alfu_lka_ldw_cfg->dshil_ldw_gain_100th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_critical_modes_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_critical_modes_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_critical_modes_S* p_alfu_lka_critical_modes )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"desired_decel_cmps2\"", 19 + 2,
                               p_alfu_lka_critical_modes->desired_decel_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"desired_speed_reduction_kmph\"", 28 + 2,
                              p_alfu_lka_critical_modes->desired_speed_reduction_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lane_marker_mode_critical\"", 28 + 2,
                              p_alfu_lka_critical_modes->is_lane_marker_mode_critical );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_oncoming_mode_critical\"", 25 + 2,
                              p_alfu_lka_critical_modes->is_oncoming_mode_critical );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_overtaking_mode_critical\"", 27 + 2,
                              p_alfu_lka_critical_modes->is_overtaking_mode_critical );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_vru_mode_critical\"", 20 + 2,
                              p_alfu_lka_critical_modes->is_vru_mode_critical );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_road_edge_mode_critical\"", 26 + 2,
                              p_alfu_lka_critical_modes->is_road_edge_mode_critical );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offset_speed_decel_request_kmph\"", 31 + 2,
                              p_alfu_lka_critical_modes->offset_speed_decel_request_kmph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_dms_safety_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_dms_safety_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_dms_safety_cfg_S* p_alfu_lka_dms_safety_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dsl_early_act_debounce_ms\"", 25 + 2,
                               p_alfu_lka_dms_safety_cfg->dsl_early_act_debounce_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dsl_hold_time_gaze_ms\"", 21 + 2,
                               p_alfu_lka_dms_safety_cfg->dsl_hold_time_gaze_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dsl_hold_time_transient_ms\"", 26 + 2,
                               p_alfu_lka_dms_safety_cfg->dsl_hold_time_transient_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dsl_max_fallback_time_ms\"", 24 + 2,
                               p_alfu_lka_dms_safety_cfg->dsl_max_fallback_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsl_lka_offset_cm\"", 17 + 2,
                              p_alfu_lka_dms_safety_cfg->dsl_lka_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsl_lka_gain_100th\"", 18 + 2,
                              p_alfu_lka_dms_safety_cfg->dsl_lka_gain_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsl_ldw_offset_cm\"", 17 + 2,
                              p_alfu_lka_dms_safety_cfg->dsl_ldw_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsl_ldw_gain_100th\"", 18 + 2,
                              p_alfu_lka_dms_safety_cfg->dsl_ldw_gain_100th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_assistance_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_assistance_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ALFU_lka_assistance_cfg_S* p_alfu_lka_assistance_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"thresholds\"", 10 + 2);

    JSON_EncALFU_lka_thresholds_cfg_S( p, p_fill_info, FALSE,
                                       &p_alfu_lka_assistance_cfg->thresholds );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ldw\"", 3 + 2);

    JSON_EncALFU_lka_ldw_cfg_S( p, p_fill_info, FALSE,
                                &p_alfu_lka_assistance_cfg->ldw );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"critical_modes\"", 14 + 2);

    JSON_EncALFU_lka_critical_modes_S( p, p_fill_info, FALSE,
                                       &p_alfu_lka_assistance_cfg->critical_modes );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dms_safety\"", 10 + 2);

    JSON_EncALFU_lka_dms_safety_cfg_S( p, p_fill_info, FALSE,
                                       &p_alfu_lka_assistance_cfg->dms_safety );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"corner_cut_curv_limits_pm\"", 25 + 2,
                                    &p_alfu_lka_assistance_cfg->corner_cut_curv_limits_pm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lm_offset_narrow_cm\"", 19 + 2,
                                p_alfu_lka_assistance_cfg->lm_offset_narrow_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"onc_offset_narrow_cm\"", 20 + 2,
                                p_alfu_lka_assistance_cfg->onc_offset_narrow_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"ovt_offset_narrow_cm\"", 20 + 2,
                                p_alfu_lka_assistance_cfg->ovt_offset_narrow_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_offset_narrow_cm\"", 20 + 2,
                                p_alfu_lka_assistance_cfg->vru_offset_narrow_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"re_early_crossing_dist_cm\"", 25 + 2,
                                p_alfu_lka_assistance_cfg->re_early_crossing_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"re_offset_rb_present_100th_s\"", 28 + 2,
                                p_alfu_lka_assistance_cfg->re_offset_rb_present_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lm_offset_hands_on_cm\"", 21 + 2,
                                p_alfu_lka_assistance_cfg->lm_offset_hands_on_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"onc_offset_hands_on_cm\"", 22 + 2,
                                p_alfu_lka_assistance_cfg->onc_offset_hands_on_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"ovt_offset_hands_on_cm\"", 22 + 2,
                                p_alfu_lka_assistance_cfg->ovt_offset_hands_on_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_offset_hands_on_cm\"", 22 + 2,
                                p_alfu_lka_assistance_cfg->vru_offset_hands_on_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"re_offset_narrow_100th_s\"", 24 + 2,
                                p_alfu_lka_assistance_cfg->re_offset_narrow_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"re_offset_hands_on_100th_s\"", 26 + 2,
                                p_alfu_lka_assistance_cfg->re_offset_hands_on_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"host_determine_dep_rad_m\"", 24 + 2,
                               p_alfu_lka_assistance_cfg->host_determine_dep_rad_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"assist_time_th_light_10th_s\"", 27 + 2,
                               p_alfu_lka_assistance_cfg->assist_time_th_light_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"assist_time_th_mild_10th_s\"", 26 + 2,
                               p_alfu_lka_assistance_cfg->assist_time_th_mild_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"assist_time_th_critical_10th_s\"", 30 + 2,
                               p_alfu_lka_assistance_cfg->assist_time_th_critical_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_solid_cornercut_cm\"", 28 + 2,
                               p_alfu_lka_assistance_cfg->lanewidth_solid_cornercut_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_gain_narrow_100th\"", 20 + 2,
                              p_alfu_lka_assistance_cfg->lm_gain_narrow_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"onc_gain_narrow_100th\"", 21 + 2,
                              p_alfu_lka_assistance_cfg->onc_gain_narrow_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovt_gain_narrow_100th\"", 21 + 2,
                              p_alfu_lka_assistance_cfg->ovt_gain_narrow_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_gain_narrow_100th\"", 21 + 2,
                              p_alfu_lka_assistance_cfg->vru_gain_narrow_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lm_gain_hands_on_100th\"", 22 + 2,
                              p_alfu_lka_assistance_cfg->lm_gain_hands_on_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"onc_gain_hands_on_100th\"", 23 + 2,
                              p_alfu_lka_assistance_cfg->onc_gain_hands_on_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovt_gain_hands_on_100th\"", 23 + 2,
                              p_alfu_lka_assistance_cfg->ovt_gain_hands_on_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_gain_hands_on_100th\"", 23 + 2,
                              p_alfu_lka_assistance_cfg->vru_gain_hands_on_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_wide_th_10th_m\"", 25 + 2,
                              p_alfu_lka_assistance_cfg->lane_width_wide_th_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_narrow_th_10th_m\"", 27 + 2,
                              p_alfu_lka_assistance_cfg->lane_width_narrow_th_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_det_dep_spd_100th_mps\"", 26 + 2,
                              p_alfu_lka_assistance_cfg->host_det_dep_spd_100th_mps );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"corner_cut_limits_inner_cm\"", 26 + 2,
                                    &p_alfu_lka_assistance_cfg->corner_cut_limits_inner_cm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"corner_cut_limits_outer_cm\"", 26 + 2,
                                    &p_alfu_lka_assistance_cfg->corner_cut_limits_outer_cm[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elk_only\"", 8 + 2,
                              p_alfu_lka_assistance_cfg->elk_only );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_elk_with_lcs\"", 18 + 2,
                              p_alfu_lka_assistance_cfg->allow_elk_with_lcs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_lka_lm_with_lcs\"", 21 + 2,
                              p_alfu_lka_assistance_cfg->allow_lka_lm_with_lcs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_winker_check_ovt\"", 24 + 2,
                              p_alfu_lka_assistance_cfg->disable_winker_check_ovt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_winker_check_onc\"", 24 + 2,
                              p_alfu_lka_assistance_cfg->disable_winker_check_onc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_winker_check_re\"", 23 + 2,
                              p_alfu_lka_assistance_cfg->disable_winker_check_re );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_winker_check_vru\"", 24 + 2,
                              p_alfu_lka_assistance_cfg->disable_winker_check_vru );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_bicycle_overtake_enabled\"", 31 + 2,
                              p_alfu_lka_assistance_cfg->is_lka_bicycle_overtake_enabled );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"corner_cut_curv_lat_acc_dmps2\"", 29 + 2,
                                   &p_alfu_lka_assistance_cfg->corner_cut_curv_lat_acc_dmps2[0],
                                   2 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_eshil_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_eshil_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct ALFU_lka_eshil_cfg_S* p_alfu_lka_eshil_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"eshil_trajectory_timeout_us\"", 27 + 2,
                               p_alfu_lka_eshil_cfg->eshil_trajectory_timeout_us );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_out_cm\"", 20 + 2,
                               p_alfu_lka_eshil_cfg->lanewidth_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_in_cm\"", 19 + 2,
                               p_alfu_lka_eshil_cfg->lanewidth_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_in_cm\"", 19 + 2,
                               p_alfu_lka_eshil_cfg->lanewidth_max_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_out_cm\"", 20 + 2,
                               p_alfu_lka_eshil_cfg->lanewidth_max_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ovrl_throttle_pos_th_dpcnt\"", 26 + 2,
                               p_alfu_lka_eshil_cfg->ovrl_throttle_pos_th_dpcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dec_time_driver_overrule_ms\"", 27 + 2,
                               p_alfu_lka_eshil_cfg->dec_time_driver_overrule_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"eshil_speed_bp_kmph\"", 19 + 2,
                                    &p_alfu_lka_eshil_cfg->eshil_speed_bp_kmph[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"eshil_trigger_time_with_acc_10th_s\"", 34 + 2,
                                    &p_alfu_lka_eshil_cfg->eshil_trigger_time_with_acc_10th_s[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"eshil_trigger_time_10th_s\"", 25 + 2,
                                    &p_alfu_lka_eshil_cfg->eshil_trigger_time_10th_s[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"brake_insuff_d_time_ms\"", 22 + 2,
                               p_alfu_lka_eshil_cfg->brake_insuff_d_time_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"eshil_warning_time_10th_s\"", 25 + 2,
                                    &p_alfu_lka_eshil_cfg->eshil_warning_time_10th_s[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_curve_radius_in_m\"", 21 + 2,
                               p_alfu_lka_eshil_cfg->min_curve_radius_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_curve_radius_out_m\"", 22 + 2,
                               p_alfu_lka_eshil_cfg->min_curve_radius_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lateral_offset_factor_max_pcnt\"", 30 + 2,
                              p_alfu_lka_eshil_cfg->lateral_offset_factor_max_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_out_kmph\"", 14 + 2,
                              p_alfu_lka_eshil_cfg->lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_in_kmph\"", 13 + 2,
                              p_alfu_lka_eshil_cfg->lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_in_kmph\"", 14 + 2,
                              p_alfu_lka_eshil_cfg->higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_out_kmph\"", 15 + 2,
                              p_alfu_lka_eshil_cfg->higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trgt_abs_rel_angle_max_th_deg\"", 29 + 2,
                              p_alfu_lka_eshil_cfg->trgt_abs_rel_angle_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovrl_str_trq_th_10th_Nm\"", 23 + 2,
                              p_alfu_lka_eshil_cfg->ovrl_str_trq_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovrl_brake_pedal_pos_th_pcnt\"", 28 + 2,
                              p_alfu_lka_eshil_cfg->ovrl_brake_pedal_pos_th_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_test_mode\"", 16 + 2,
                              p_alfu_lka_eshil_cfg->enable_test_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"acc_speed_reduction_th_kmph\"", 27 + 2,
                              p_alfu_lka_eshil_cfg->acc_speed_reduction_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_acc_partial_brake_mode\"", 29 + 2,
                              p_alfu_lka_eshil_cfg->enable_acc_partial_brake_mode );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_maneuver_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_maneuver_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ALFU_lka_maneuver_cfg_S* p_alfu_lka_maneuver_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_inhibit_post_pre_ovt_s\"", 27 + 2,
                              p_alfu_lka_maneuver_cfg->time_inhibit_post_pre_ovt_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_inhibit_post_post_ovt_s\"", 28 + 2,
                              p_alfu_lka_maneuver_cfg->time_inhibit_post_post_ovt_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_inhibit_post_onc_eva_s\"", 27 + 2,
                              p_alfu_lka_maneuver_cfg->time_inhibit_post_onc_eva_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_inhibit_highway_entry_s\"", 28 + 2,
                              p_alfu_lka_maneuver_cfg->time_inhibit_highway_entry_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_inhibit_shil_s\"", 19 + 2,
                              p_alfu_lka_maneuver_cfg->time_inhibit_shil_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_lka_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_lka_cfg_S* p_alfu_lka_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"driver_operation\"", 16 + 2);

    JSON_EncALFU_lka_driver_operation_cfg_S( p, p_fill_info, FALSE,
                                             &p_alfu_lka_cfg->driver_operation );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vehicle_status\"", 14 + 2);

    JSON_EncALFU_lka_vehicle_status_cfg_S( p, p_fill_info, FALSE,
                                           &p_alfu_lka_cfg->vehicle_status );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"environment\"", 11 + 2);

    JSON_EncALFU_lka_environment_cfg_S( p, p_fill_info, FALSE,
                                        &p_alfu_lka_cfg->environment );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"assistance\"", 10 + 2);

    JSON_EncALFU_lka_assistance_cfg_S( p, p_fill_info, FALSE,
                                       &p_alfu_lka_cfg->assistance );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lka_eshil_cfg\"", 13 + 2);

    JSON_EncALFU_lka_eshil_cfg_S( p, p_fill_info, FALSE,
                                  &p_alfu_lka_cfg->lka_eshil_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"maneuver_cfg\"", 12 + 2);

    JSON_EncALFU_lka_maneuver_cfg_S( p, p_fill_info, FALSE,
                                     &p_alfu_lka_cfg->maneuver_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_lat_decel_req_on\"", 23 + 2,
                              p_alfu_lka_cfg->is_lka_lat_decel_req_on );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sys_latency_time_100th_s\"", 24 + 2,
                              p_alfu_lka_cfg->sys_latency_time_100th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"logic_mode\"", 10 + 2,
                                   &p_alfu_lka_cfg->logic_mode[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"control_timing\"", 14 + 2,
                                   &p_alfu_lka_cfg->control_timing[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"always_plan_to_boundary_lane\"", 28 + 2,
                              p_alfu_lka_cfg->always_plan_to_boundary_lane );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_internal_termination\"", 24 + 2,
                              p_alfu_lka_cfg->use_internal_termination );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"switch_on_default\"", 17 + 2,
                              p_alfu_lka_cfg->switch_on_default );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_slca_speed_thresh_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct ALFU_slca_speed_thresh_cfg_S* p_alfu_slca_speed_thresh_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_out_active_kmph\"", 22 + 2,
                              p_alfu_slca_speed_thresh_cfg->higher_out_active_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_out_kmph\"", 15 + 2,
                              p_alfu_slca_speed_thresh_cfg->higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"higher_in_kmph\"", 14 + 2,
                              p_alfu_slca_speed_thresh_cfg->higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_in_kmph\"", 13 + 2,
                              p_alfu_slca_speed_thresh_cfg->lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_out_kmph\"", 14 + 2,
                              p_alfu_slca_speed_thresh_cfg->lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_out_active_kmph\"", 21 + 2,
                              p_alfu_slca_speed_thresh_cfg->lower_out_active_kmph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_slca_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct ALFU_slca_cfg_S* p_alfu_slca_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_thresh\"", 12 + 2);

    JSON_EncALFU_slca_speed_thresh_cfg_S( p, p_fill_info, FALSE,
                                          &p_alfu_slca_cfg->speed_thresh );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_procedure_dur_ms\"", 20 + 2,
                               p_alfu_slca_cfg->max_procedure_dur_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_wait_bef_reject_dur_ms\"", 26 + 2,
                               p_alfu_slca_cfg->max_wait_bef_reject_dur_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"min_time_to_lat_mvt_ms\"", 22 + 2,
                               p_alfu_slca_cfg->min_time_to_lat_mvt_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_time_to_cross_line_ms\"", 25 + 2,
                               p_alfu_slca_cfg->max_time_to_cross_line_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"overtaking_obj_ttc_ms\"", 21 + 2,
                               p_alfu_slca_cfg->overtaking_obj_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"side_obj_dtc_cm\"", 15 + 2,
                               p_alfu_slca_cfg->side_obj_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_return_dur_ms\"", 17 + 2,
                               p_alfu_slca_cfg->max_return_dur_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_manoeuvre_dur_ms\"", 20 + 2,
                               p_alfu_slca_cfg->max_manoeuvre_dur_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_reject_dur_ms\"", 17 + 2,
                               p_alfu_slca_cfg->min_reject_dur_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"overrule_ind_ms\"", 15 + 2,
                               p_alfu_slca_cfg->overrule_ind_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hod_level1_th_10th_s\"", 20 + 2,
                               p_alfu_slca_cfg->hod_level1_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hod_level2_th_10th_s\"", 20 + 2,
                               p_alfu_slca_cfg->hod_level2_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_in_cm\"", 19 + 2,
                               p_alfu_slca_cfg->lanewidth_max_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_out_cm\"", 20 + 2,
                               p_alfu_slca_cfg->lanewidth_max_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_in_cm\"", 19 + 2,
                               p_alfu_slca_cfg->lanewidth_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_out_cm\"", 20 + 2,
                               p_alfu_slca_cfg->lanewidth_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"gen_lc_interval_period_ms\"", 25 + 2,
                               p_alfu_slca_cfg->gen_lc_interval_period_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ov_lc_interval_period_ms\"", 24 + 2,
                               p_alfu_slca_cfg->ov_lc_interval_period_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"driver_suppress_ov_period_ms\"", 28 + 2,
                               p_alfu_slca_cfg->driver_suppress_ov_period_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_min_risk_ttc_bef_cop_ms\"", 26 + 2,
                               p_alfu_slca_cfg->lc_min_risk_ttc_bef_cop_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_med_risk_ttc_bef_cop_ms\"", 26 + 2,
                               p_alfu_slca_cfg->lc_med_risk_ttc_bef_cop_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_max_risk_ttc_bef_cop_ms\"", 26 + 2,
                               p_alfu_slca_cfg->lc_max_risk_ttc_bef_cop_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_min_risk_ttc_aft_cop_ms\"", 26 + 2,
                               p_alfu_slca_cfg->lc_min_risk_ttc_aft_cop_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_max_risk_ttc_aft_cop_ms\"", 26 + 2,
                               p_alfu_slca_cfg->lc_max_risk_ttc_aft_cop_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_max_hold_duration_ms\"", 23 + 2,
                               p_alfu_slca_cfg->lc_max_hold_duration_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_max_req_duration_ms\"", 22 + 2,
                               p_alfu_slca_cfg->lc_max_req_duration_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_hold2ret_duration_ms\"", 23 + 2,
                               p_alfu_slca_cfg->lc_hold2ret_duration_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ped_dist_cm\"", 11 + 2,
                               p_alfu_slca_cfg->ped_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"a_rear_obj_cmp2\"", 15 + 2,
                               p_alfu_slca_cfg->a_rear_obj_cmp2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_time_buffer_ms\"", 17 + 2,
                               p_alfu_slca_cfg->lc_time_buffer_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_b_rear_obj_10th_s\"", 19 + 2,
                              p_alfu_slca_cfg->t_b_rear_obj_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_g_rear_obj_10th_s\"", 19 + 2,
                              p_alfu_slca_cfg->t_g_rear_obj_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_pos_error_cm\"", 16 + 2,
                              p_alfu_slca_cfg->max_pos_error_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"adj_lane_usability_dec_ms\"", 25 + 2,
                              p_alfu_slca_cfg->adj_lane_usability_dec_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_external_handsoff_lvl\"", 25 + 2,
                              p_alfu_slca_cfg->use_external_handsoff_lvl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lca_driver_monitored_activ\"", 29 + 2,
                              p_alfu_slca_cfg->is_lca_driver_monitored_activ );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"consider_driver_overrule\"", 24 + 2,
                              p_alfu_slca_cfg->consider_driver_overrule );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_slca_ped_check\"", 20 + 2,
                              p_alfu_slca_cfg->allow_slca_ped_check );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_spd_chk_trans_to_abort\"", 28 + 2,
                              p_alfu_slca_cfg->allow_spd_chk_trans_to_abort );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reject_if_not_in_time\"", 21 + 2,
                              p_alfu_slca_cfg->reject_if_not_in_time );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_arb_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_arb_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_arb_cfg_S* p_alfu_arb_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lcs_cncl_lat_factor\"", 19 + 2,
                                    &p_alfu_arb_cfg->lcs_cncl_lat_factor[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lcs_cncl_lat_acc_bp\"", 19 + 2,
                                    &p_alfu_arb_cfg->lcs_cncl_lat_acc_bp[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_low_spd_hptc_info_thd_kph\"", 29 + 2,
                               p_alfu_arb_cfg->lcs_low_spd_hptc_info_thd_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_resu_tran_ti\"", 16 + 2,
                               p_alfu_arb_cfg->lcs_resu_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_lo_ctrl_cncl_tran_ti\"", 24 + 2,
                               p_alfu_arb_cfg->lcs_lo_ctrl_cncl_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_ovrl_cncl_tran_ti\"", 21 + 2,
                               p_alfu_arb_cfg->lcs_ovrl_cncl_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lka_immediate_tran_100th_ti\"", 27 + 2,
                               p_alfu_arb_cfg->lka_immediate_tran_100th_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_long_cncl_tran_ti\"", 21 + 2,
                               p_alfu_arb_cfg->lcs_long_cncl_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_cncl_tran_ti_min\"", 20 + 2,
                               p_alfu_arb_cfg->lcs_cncl_tran_ti_min );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_cncl_tran_ti_max\"", 20 + 2,
                               p_alfu_arb_cfg->lcs_cncl_tran_ti_max );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lka_ini_grdl_ti\"", 15 + 2,
                               p_alfu_arb_cfg->lka_ini_grdl_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lka_cncl_tran_ti\"", 16 + 2,
                               p_alfu_arb_cfg->lka_cncl_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eshil_ini_grdl_ti\"", 17 + 2,
                               p_alfu_arb_cfg->eshil_ini_grdl_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"tran_susp_dly\"", 13 + 2,
                               p_alfu_arb_cfg->tran_susp_dly );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lka_pre_ctrl_cncl_tran_ti\"", 25 + 2,
                               p_alfu_arb_cfg->lka_pre_ctrl_cncl_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lcs_cncl_tran_crvt_rd_min\"", 25 + 2,
                               p_alfu_arb_cfg->lcs_cncl_tran_crvt_rd_min );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lcs_cncl_tran_crvt_rd_max\"", 25 + 2,
                               p_alfu_arb_cfg->lcs_cncl_tran_crvt_rd_max );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lka_activation_delay_ms\"", 23 + 2,
                               p_alfu_arb_cfg->lka_activation_delay_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_eps_steer_mode_available\"", 27 + 2,
                              p_alfu_arb_cfg->is_eps_steer_mode_available );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_hmi_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_hmi_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_hmi_cfg_S* p_alfu_hmi_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_ready_beep_time_10th_s\"", 27 + 2,
                              p_alfu_hmi_cfg->wait_ready_beep_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_run_beep_time_10th_s\"", 25 + 2,
                              p_alfu_hmi_cfg->wait_run_beep_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fail_beep_time_10th_s\"", 21 + 2,
                              p_alfu_hmi_cfg->fail_beep_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_run_ind_time_10th_s\"", 24 + 2,
                              p_alfu_hmi_cfg->wait_run_ind_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"buzzer_not_enabled_default\"", 26 + 2,
                              p_alfu_hmi_cfg->buzzer_not_enabled_default );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_gen_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_gen_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ALFU_gen_cfg_S* p_alfu_gen_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"cycle_time_s\"", 12 + 2,
                               p_alfu_gen_cfg->cycle_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"str_spd_lp_cutoff_freq_Hz\"", 25 + 2,
                               p_alfu_gen_cfg->str_spd_lp_cutoff_freq_Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"str_trq_lp_cutoff_freq_Hz\"", 25 + 2,
                               p_alfu_gen_cfg->str_trq_lp_cutoff_freq_Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reserved_1_u16\"", 14 + 2,
                               p_alfu_gen_cfg->reserved_1_u16 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"reserved_2_u16\"", 14 + 2,
                               p_alfu_gen_cfg->reserved_2_u16 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_bulb_check_time_s\"", 22 + 2,
                              p_alfu_gen_cfg->wait_bulb_check_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_lcs_slca_handsoff_driving\"", 31 + 2,
                              p_alfu_gen_cfg->allow_lcs_slca_handsoff_driving );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nop_spd_lower_out_th_kmph\"", 25 + 2,
                              p_alfu_gen_cfg->nop_spd_lower_out_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nop_spd_lower_in_th_kmph\"", 24 + 2,
                              p_alfu_gen_cfg->nop_spd_lower_in_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nop_spd_higher_in_th_kmph\"", 25 + 2,
                              p_alfu_gen_cfg->nop_spd_higher_in_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"nop_spd_higher_out_th_kmph\"", 26 + 2,
                              p_alfu_gen_cfg->nop_spd_higher_out_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_nop_enabled\"", 14 + 2,
                              p_alfu_gen_cfg->is_nop_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved_1_u8\"", 13 + 2,
                              p_alfu_gen_cfg->reserved_1_u8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved_2_u8\"", 13 + 2,
                              p_alfu_gen_cfg->reserved_2_u8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserved_3_u8\"", 13 + 2,
                              p_alfu_gen_cfg->reserved_3_u8 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void JSON_EncALFU_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ALFU_cfg_S* p_alfu_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_cfg\"", 7 + 2);

    JSON_EncALFU_lcs_cfg_S( p, p_fill_info, FALSE,
                            &p_alfu_cfg->lcs_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lka_cfg\"", 7 + 2);

    JSON_EncALFU_lka_cfg_S( p, p_fill_info, FALSE,
                            &p_alfu_cfg->lka_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"slca_cfg\"", 8 + 2);

    JSON_EncALFU_slca_cfg_S( p, p_fill_info, FALSE,
                             &p_alfu_cfg->slca_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"arb_cfg\"", 7 + 2);

    JSON_EncALFU_arb_cfg_S( p, p_fill_info, FALSE,
                            &p_alfu_cfg->arb_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"hmi_cfg\"", 7 + 2);

    JSON_EncALFU_hmi_cfg_S( p, p_fill_info, FALSE,
                            &p_alfu_cfg->hmi_cfg );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_cfg\"", 7 + 2);

    JSON_EncALFU_gen_cfg_S( p, p_fill_info, FALSE,
                            &p_alfu_cfg->gen_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_speed_limit_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_speed_limit_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct DIVA_speed_limit_cfg_S* p_diva_speed_limit_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_response_time_s\"", 19 + 2,
                               p_diva_speed_limit_cfg->min_response_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_response_time_s\"", 19 + 2,
                               p_diva_speed_limit_cfg->max_response_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"early_warning_time_s\"", 20 + 2,
                               p_diva_speed_limit_cfg->early_warning_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"time_dist_higher_spd_lim_s\"", 26 + 2,
                               p_diva_speed_limit_cfg->time_dist_higher_spd_lim_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_response_time\"", 21 + 2,
                              p_diva_speed_limit_cfg->disable_response_time );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ignore_out_of_range\"", 19 + 2,
                              p_diva_speed_limit_cfg->ignore_out_of_range );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_speed_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_set_speed_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DIVA_set_speed_cfg_S* p_diva_set_speed_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_set_speed_kph\"", 17 + 2,
                              p_diva_set_speed_cfg->min_set_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_set_speed_mph\"", 17 + 2,
                              p_diva_set_speed_cfg->min_set_speed_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"small_incr_size_kph\"", 19 + 2,
                              p_diva_set_speed_cfg->small_incr_size_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"big_incr_size_kph\"", 17 + 2,
                              p_diva_set_speed_cfg->big_incr_size_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"small_incr_size_mph\"", 19 + 2,
                              p_diva_set_speed_cfg->small_incr_size_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"big_incr_size_mph\"", 17 + 2,
                              p_diva_set_speed_cfg->big_incr_size_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"set_speed_unavailable\"", 21 + 2,
                              p_diva_set_speed_cfg->set_speed_unavailable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_delta_speed_th\"", 18 + 2,
                              p_diva_set_speed_cfg->max_delta_speed_th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"available_in_off\"", 16 + 2,
                              p_diva_set_speed_cfg->available_in_off );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"available_in_failure\"", 20 + 2,
                              p_diva_set_speed_cfg->available_in_failure );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"available_in_waiting\"", 20 + 2,
                              p_diva_set_speed_cfg->available_in_waiting );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_dist_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_set_dist_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DIVA_set_dist_cfg_S* p_diva_set_dist_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"set_distance_default_idx\"", 24 + 2,
                              p_diva_set_dist_cfg->set_distance_default_idx );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void JSON_EncDIVA_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct DIVA_cfg_S* p_diva_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (DIVA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_limit_cfg\"", 15 + 2);

    JSON_EncDIVA_speed_limit_cfg_S( p, p_fill_info, FALSE,
                                    &p_diva_cfg->speed_limit_cfg );
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"set_speed_cfg\"", 13 + 2);

    JSON_EncDIVA_set_speed_cfg_S( p, p_fill_info, FALSE,
                                  &p_diva_cfg->set_speed_cfg );
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"set_dist_cfg\"", 12 + 2);

    JSON_EncDIVA_set_dist_cfg_S( p, p_fill_info, FALSE,
                                 &p_diva_cfg->set_dist_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_pre_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_pre_overtake_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct DRSM_pre_overtake_cfg_S* p_drsm_pre_overtake_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_whl_trq_pre_overtake_thr_mnm\"", 32 + 2,
                               p_drsm_pre_overtake_cfg->str_whl_trq_pre_overtake_thr_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_whl_trq_pre_overtake_no_blinker_thr_mnm\"", 43 + 2,
                               p_drsm_pre_overtake_cfg->str_whl_trq_pre_overtake_no_blinker_thr_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_rate_preovt_thr_mnmps\"", 29 + 2,
                               p_drsm_pre_overtake_cfg->str_trq_rate_preovt_thr_mnmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cntr_disable_preovt_thr_ms\"", 26 + 2,
                               p_drsm_pre_overtake_cfg->cntr_disable_preovt_thr_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_line_pre_overtake_thr_cm\"", 32 + 2,
                              p_drsm_pre_overtake_cfg->dist_to_line_pre_overtake_thr_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_hands_off_preovt_s\"", 22 + 2,
                              p_drsm_pre_overtake_cfg->thr_hands_off_preovt_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pre_ovt_dec_time_ms\"", 19 + 2,
                              p_drsm_pre_overtake_cfg->pre_ovt_dec_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_line_prev_overtake_no_blinker_thr_cm\"", 44 + 2,
                              p_drsm_pre_overtake_cfg->dist_to_line_prev_overtake_no_blinker_thr_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_spd_pre_overtake_thr_cmps\"", 29 + 2,
                              p_drsm_pre_overtake_cfg->lat_spd_pre_overtake_thr_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_pre_overtake_blnk_s\"", 32 + 2,
                              p_drsm_pre_overtake_cfg->toler_period_pre_overtake_blnk_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_pre_overtake_noblnk_s\"", 34 + 2,
                              p_drsm_pre_overtake_cfg->toler_period_pre_overtake_noblnk_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_pre_obj_inhibit\"", 22 + 2,
                              p_drsm_pre_overtake_cfg->enable_pre_obj_inhibit );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_post_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_post_overtake_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DRSM_post_overtake_cfg_S* p_drsm_post_overtake_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_whl_trq_post_overtake_blnk_thr_mnm\"", 38 + 2,
                               p_drsm_post_overtake_cfg->str_whl_trq_post_overtake_blnk_thr_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_whl_trq_post_overtake_noblnk_thr_mnm\"", 40 + 2,
                               p_drsm_post_overtake_cfg->str_whl_trq_post_overtake_noblnk_thr_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_rate_postovt_thr_mnmps\"", 30 + 2,
                               p_drsm_post_overtake_cfg->str_trq_rate_postovt_thr_mnmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cntr_disable_postovt_thr_ms\"", 27 + 2,
                               p_drsm_post_overtake_cfg->cntr_disable_postovt_thr_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_lat_spd_postovt_cmps\"", 24 + 2,
                              p_drsm_post_overtake_cfg->thr_lat_spd_postovt_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_line_post_overtake_thr_blink_cm\"", 39 + 2,
                              p_drsm_post_overtake_cfg->dist_to_line_post_overtake_thr_blink_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_line_post_overtake_thr_no_blink_cm\"", 42 + 2,
                              p_drsm_post_overtake_cfg->dist_to_line_post_overtake_thr_no_blink_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"post_ovt_dec_time_ms\"", 20 + 2,
                              p_drsm_post_overtake_cfg->post_ovt_dec_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_max_time_no_obj_postovt_s\"", 29 + 2,
                              p_drsm_post_overtake_cfg->thr_max_time_no_obj_postovt_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_hands_off_postovt_s\"", 23 + 2,
                              p_drsm_post_overtake_cfg->thr_hands_off_postovt_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_post_overtake_s\"", 28 + 2,
                              p_drsm_post_overtake_cfg->toler_period_post_overtake_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_post_overtake_blnk_s\"", 33 + 2,
                              p_drsm_post_overtake_cfg->toler_period_post_overtake_blnk_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_post_overtake_noblnk_s\"", 35 + 2,
                              p_drsm_post_overtake_cfg->toler_period_post_overtake_noblnk_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_disable_post_postovt_s\"", 27 + 2,
                              p_drsm_post_overtake_cfg->time_disable_post_postovt_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_oncoming_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_oncoming_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct DRSM_oncoming_cfg_S* p_drsm_oncoming_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cntr_disable_onc_thr_ms\"", 23 + 2,
                               p_drsm_oncoming_cfg->cntr_disable_onc_thr_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_dist_to_line_onc_eva_blink_cm\"", 33 + 2,
                              p_drsm_oncoming_cfg->thr_dist_to_line_onc_eva_blink_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_dist_to_line_onc_eva_noblnk_cm\"", 34 + 2,
                              p_drsm_oncoming_cfg->thr_dist_to_line_onc_eva_noblnk_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_hands_off_onc_eva_s\"", 23 + 2,
                              p_drsm_oncoming_cfg->thr_hands_off_onc_eva_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_onc_eva_blnk_s\"", 27 + 2,
                              p_drsm_oncoming_cfg->toler_period_onc_eva_blnk_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toler_period_onc_eva_noblnk_s\"", 29 + 2,
                              p_drsm_oncoming_cfg->toler_period_onc_eva_noblnk_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_highway_entry_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_highway_entry_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct DRSM_highway_entry_cfg_S* p_drsm_highway_entry_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"thr_dist_to_line_high_entry_blink_cm\"", 36 + 2,
                               p_drsm_highway_entry_cfg->thr_dist_to_line_high_entry_blink_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"thr_dist_to_line_high_entry_noblnk_cm\"", 37 + 2,
                               p_drsm_highway_entry_cfg->thr_dist_to_line_high_entry_noblnk_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"cntr_disable_highway_thr_ms\"", 27 + 2,
                               p_drsm_highway_entry_cfg->cntr_disable_highway_thr_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"highway_entry_timeout_s\"", 23 + 2,
                              p_drsm_highway_entry_cfg->highway_entry_timeout_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_hands_off_highway_entry_s\"", 29 + 2,
                              p_drsm_highway_entry_cfg->thr_hands_off_highway_entry_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_he_obj_inhibit\"", 21 + 2,
                              p_drsm_highway_entry_cfg->enable_he_obj_inhibit );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_shil_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_shil_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DRSM_shil_cfg_S* p_drsm_shil_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_hands_off_shil_s\"", 20 + 2,
                              p_drsm_shil_cfg->thr_hands_off_shil_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_dist_to_line_shil_cm\"", 24 + 2,
                              p_drsm_shil_cfg->thr_dist_to_line_shil_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"thr_center_disable_shil_s\"", 25 + 2,
                              p_drsm_shil_cfg->thr_center_disable_shil_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_shil_obj_inhibit\"", 23 + 2,
                              p_drsm_shil_cfg->enable_shil_obj_inhibit );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_dms_fault_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_dms_fault_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct DRSM_dms_fault_cfg_S* p_drsm_dms_fault_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dsl_fault_window_time_ms\"", 24 + 2,
                               p_drsm_dms_fault_cfg->dsl_fault_window_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dsl_max_shifts\"", 14 + 2,
                              p_drsm_dms_fault_cfg->dsl_max_shifts );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void JSON_EncDRSM_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct DRSM_cfg_S* p_drsm_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pre_overtake_cfg\"", 16 + 2);

    JSON_EncDRSM_pre_overtake_cfg_S( p, p_fill_info, FALSE,
                                     &p_drsm_cfg->pre_overtake_cfg );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"post_overtake_cfg\"", 17 + 2);

    JSON_EncDRSM_post_overtake_cfg_S( p, p_fill_info, FALSE,
                                      &p_drsm_cfg->post_overtake_cfg );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"oncoming_cfg\"", 12 + 2);

    JSON_EncDRSM_oncoming_cfg_S( p, p_fill_info, FALSE,
                                 &p_drsm_cfg->oncoming_cfg );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"highway_entry_cfg\"", 17 + 2);

    JSON_EncDRSM_highway_entry_cfg_S( p, p_fill_info, FALSE,
                                      &p_drsm_cfg->highway_entry_cfg );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shil_cfg\"", 8 + 2);

    JSON_EncDRSM_shil_cfg_S( p, p_fill_info, FALSE,
                             &p_drsm_cfg->shil_cfg );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dms_fault\"", 9 + 2);

    JSON_EncDRSM_dms_fault_cfg_S( p, p_fill_info, FALSE,
                                  &p_drsm_cfg->dms_fault );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trigger_intent_timeout_s\"", 24 + 2,
                              p_drsm_cfg->trigger_intent_timeout_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_to_line_activate_cm\"", 24 + 2,
                              p_drsm_cfg->dist_to_line_activate_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_headon_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void JSON_EncEFUL_headon_cfg_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct EFUL_headon_cfg_S* p_eful_headon_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"head_on_veh_lat_vel_in_mps\"", 26 + 2,
                               p_eful_headon_cfg->head_on_veh_lat_vel_in_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"head_on_veh_lat_vel_out_mps\"", 27 + 2,
                               p_eful_headon_cfg->head_on_veh_lat_vel_out_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_bike_stable_dtc_in_m\"", 28 + 2,
                               p_eful_headon_cfg->head_on_bike_stable_dtc_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_bike_stable_dtc_out_m\"", 29 + 2,
                               p_eful_headon_cfg->head_on_bike_stable_dtc_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_veh_stable_dtc_in_m\"", 27 + 2,
                               p_eful_headon_cfg->head_on_veh_stable_dtc_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_veh_stable_dtc_out_m\"", 28 + 2,
                               p_eful_headon_cfg->head_on_veh_stable_dtc_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_pd_stable_dtc_in_m\"", 26 + 2,
                               p_eful_headon_cfg->head_on_pd_stable_dtc_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_pd_stable_dtc_out_m\"", 27 + 2,
                               p_eful_headon_cfg->head_on_pd_stable_dtc_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_bicyc_stable_dtc_in_m\"", 29 + 2,
                               p_eful_headon_cfg->head_on_bicyc_stable_dtc_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"head_on_bicyc_stable_dtc_out_m\"", 30 + 2,
                               p_eful_headon_cfg->head_on_bicyc_stable_dtc_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_lower_in_kmph\"", 25 + 2,
                              p_eful_headon_cfg->head_on_veh_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_lower_out_kmph\"", 26 + 2,
                              p_eful_headon_cfg->head_on_veh_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_higher_in_kmph\"", 26 + 2,
                              p_eful_headon_cfg->head_on_veh_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_higher_out_kmph\"", 27 + 2,
                              p_eful_headon_cfg->head_on_veh_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_bike_lower_in_kmph\"", 26 + 2,
                              p_eful_headon_cfg->head_on_bike_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_bike_lower_out_kmph\"", 27 + 2,
                              p_eful_headon_cfg->head_on_bike_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_bike_higher_in_kmph\"", 27 + 2,
                              p_eful_headon_cfg->head_on_bike_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_bike_higher_out_kmph\"", 28 + 2,
                              p_eful_headon_cfg->head_on_bike_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_vru_lower_in_kmph\"", 25 + 2,
                              p_eful_headon_cfg->head_on_vru_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_vru_lower_out_kmph\"", 26 + 2,
                              p_eful_headon_cfg->head_on_vru_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_vru_higher_in_kmph\"", 26 + 2,
                              p_eful_headon_cfg->head_on_vru_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_vru_higher_out_kmph\"", 27 + 2,
                              p_eful_headon_cfg->head_on_vru_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_angle_in_deg\"", 24 + 2,
                              p_eful_headon_cfg->head_on_veh_angle_in_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"head_on_veh_angle_out_deg\"", 25 + 2,
                              p_eful_headon_cfg->head_on_veh_angle_out_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_abs_rel_angle_max_th_deg\"", 27 + 2,
                              p_eful_headon_cfg->pd_abs_rel_angle_max_th_deg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void JSON_EncEFUL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EFUL_cfg_S* p_eful_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (EFUL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"headon_cfg\"", 10 + 2);

    JSON_EncEFUL_headon_cfg_S( p, p_fill_info, FALSE,
                               &p_eful_cfg->headon_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"aes_ttc_steer_max_lat_accl_mps2\"", 31 + 2,
                               p_eful_cfg->aes_ttc_steer_max_lat_accl_mps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"aes_max_silent_buffer_time_s\"", 28 + 2,
                               p_eful_cfg->aes_max_silent_buffer_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"aes_ttc_steer_max_jerk_mps3\"", 27 + 2,
                               p_eful_cfg->aes_ttc_steer_max_jerk_mps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"safety_dist_vru_cm\"", 18 + 2,
                               p_eful_cfg->safety_dist_vru_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"safety_dist_veh_cm\"", 18 + 2,
                               p_eful_cfg->safety_dist_veh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"safety_dist_bike_cm\"", 19 + 2,
                               p_eful_cfg->safety_dist_bike_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"aes_max_heading_align_thrs_10th_sec\"", 35 + 2,
                               p_eful_cfg->aes_max_heading_align_thrs_10th_sec );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"aes_heading_align_dtc_cm\"", 24 + 2,
                               p_eful_cfg->aes_heading_align_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"aes_heading_align_lat_dist_cm\"", 29 + 2,
                               p_eful_cfg->aes_heading_align_lat_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"oncoming_adj_lane_obj_ttc_ms\"", 28 + 2,
                                p_eful_cfg->oncoming_adj_lane_obj_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_in_cm\"", 19 + 2,
                               p_eful_cfg->lanewidth_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_min_out_cm\"", 20 + 2,
                               p_eful_cfg->lanewidth_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_in_cm\"", 19 + 2,
                               p_eful_cfg->lanewidth_max_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lanewidth_max_out_cm\"", 20 + 2,
                               p_eful_cfg->lanewidth_max_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_speed_th_10th_degps\"", 23 + 2,
                               p_eful_cfg->str_speed_th_10th_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_angle_th_10th_deg\"", 21 + 2,
                               p_eful_cfg->str_angle_th_10th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_speed_ret_th_10th_degps\"", 27 + 2,
                               p_eful_cfg->str_speed_ret_th_10th_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_angle_ret_th_10th_deg\"", 25 + 2,
                               p_eful_cfg->str_angle_ret_th_10th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"str_trq_th_mnm\"", 14 + 2,
                               p_eful_cfg->str_trq_th_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dec_time_driver_evas_dir_ms\"", 27 + 2,
                               p_eful_cfg->dec_time_driver_evas_dir_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dec_time_driver_overrule_ms\"", 27 + 2,
                               p_eful_cfg->dec_time_driver_overrule_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_since_dtc_zero_thresh_ms\"", 29 + 2,
                               p_eful_cfg->time_since_dtc_zero_thresh_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"handsoff_max_thrs_ms\"", 20 + 2,
                               p_eful_cfg->handsoff_max_thrs_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ovrl_throttle_pos_th_dpcnt\"", 26 + 2,
                               p_eful_cfg->ovrl_throttle_pos_th_dpcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"delta_lat_lane_jump_cm\"", 22 + 2,
                               p_eful_cfg->delta_lat_lane_jump_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ess_support_start_time_ms\"", 25 + 2,
                               p_eful_cfg->ess_support_start_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_adj_obj_time_gap_min_ms\"", 29 + 2,
                               p_eful_cfg->front_adj_obj_time_gap_min_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"front_adj_obj_ttc_min_ms\"", 24 + 2,
                               p_eful_cfg->front_adj_obj_ttc_min_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_curve_radius_in_m\"", 21 + 2,
                               p_eful_cfg->min_curve_radius_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_curve_radius_out_m\"", 22 + 2,
                               p_eful_cfg->min_curve_radius_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_adj_obj_time_gap_min_ms\"", 28 + 2,
                               p_eful_cfg->rear_adj_obj_time_gap_min_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rear_adj_obj_ttc_min_ms\"", 23 + 2,
                               p_eful_cfg->rear_adj_obj_ttc_min_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"coll_trgt_lost_stby_time_ms\"", 27 + 2,
                               p_eful_cfg->coll_trgt_lost_stby_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wait_for_driver_return_input_ms\"", 31 + 2,
                               p_eful_cfg->wait_for_driver_return_input_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"adj_lane_check_duration_ms\"", 26 + 2,
                               p_eful_cfg->adj_lane_check_duration_ms );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"lane_safety_margin_cm\"", 21 + 2,
                                p_eful_cfg->lane_safety_margin_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_lower_in_kmph\"", 17 + 2,
                              p_eful_cfg->veh_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_lower_out_kmph\"", 18 + 2,
                              p_eful_cfg->veh_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_higher_in_kmph\"", 18 + 2,
                              p_eful_cfg->veh_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_higher_out_kmph\"", 19 + 2,
                              p_eful_cfg->veh_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_lower_in_kmph\"", 18 + 2,
                              p_eful_cfg->bike_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_lower_out_kmph\"", 19 + 2,
                              p_eful_cfg->bike_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_higher_in_kmph\"", 19 + 2,
                              p_eful_cfg->bike_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_higher_out_kmph\"", 20 + 2,
                              p_eful_cfg->bike_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_lower_in_kmph\"", 17 + 2,
                              p_eful_cfg->vru_lower_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_lower_out_kmph\"", 18 + 2,
                              p_eful_cfg->vru_lower_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_higher_in_kmph\"", 18 + 2,
                              p_eful_cfg->vru_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vru_higher_out_kmph\"", 19 + 2,
                              p_eful_cfg->vru_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_rel_higher_in_kmph\"", 22 + 2,
                              p_eful_cfg->veh_rel_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"veh_rel_higher_out_kmph\"", 23 + 2,
                              p_eful_cfg->veh_rel_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_rel_higher_in_kmph\"", 23 + 2,
                              p_eful_cfg->bike_rel_higher_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bike_rel_higher_out_kmph\"", 24 + 2,
                              p_eful_cfg->bike_rel_higher_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovrl_str_trq_th_10th_Nm\"", 23 + 2,
                              p_eful_cfg->ovrl_str_trq_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovrl_brake_pedal_pos_th_pcnt\"", 28 + 2,
                              p_eful_cfg->ovrl_brake_pedal_pos_th_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_cross_abs_rel_ang_max_th_deg\"", 31 + 2,
                              p_eful_cfg->pd_cross_abs_rel_ang_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pd_abs_rel_angle_max_th_deg\"", 27 + 2,
                              p_eful_cfg->pd_abs_rel_angle_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"bicyc_abs_rel_angle_max_th_deg\"", 30 + 2,
                              p_eful_cfg->bicyc_abs_rel_angle_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"static_object_max_th_kmph\"", 25 + 2,
                              p_eful_cfg->static_object_max_th_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_acc_threshold_in_dmpss\"", 30 + 2,
                              p_eful_cfg->max_lat_acc_threshold_in_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_acc_threshold_out_dmpss\"", 31 + 2,
                              p_eful_cfg->max_lat_acc_threshold_out_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_activatable_clear_in_dm\"", 27 + 2,
                              p_eful_cfg->min_activatable_clear_in_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_activatable_clear_out_dm\"", 28 + 2,
                              p_eful_cfg->min_activatable_clear_out_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"test_ignore_coll_trgt\"", 21 + 2,
                              p_eful_cfg->test_ignore_coll_trgt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_sim_aeb_ess_enable_cond\"", 26 + 2,
                              p_eful_cfg->is_sim_aeb_ess_enable_cond );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_sim_aeb_warning_or_braking\"", 29 + 2,
                              p_eful_cfg->is_sim_aeb_warning_or_braking );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_test_mode\"", 12 + 2,
                              p_eful_cfg->is_test_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_large_vehicle_allowed\"", 28 + 2,
                              p_eful_cfg->is_ess_large_vehicle_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_vru_allowed\"", 18 + 2,
                              p_eful_cfg->is_ess_vru_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_ptw_allowed\"", 18 + 2,
                              p_eful_cfg->is_ess_ptw_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_crossing_pd_allowed\"", 26 + 2,
                              p_eful_cfg->is_ess_crossing_pd_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_return_to_path_allowed\"", 25 + 2,
                              p_eful_cfg->is_return_to_path_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_no_lanes_allowed\"", 23 + 2,
                              p_eful_cfg->is_ess_no_lanes_allowed );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_aes_enabled\"", 14 + 2,
                              p_eful_cfg->is_aes_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_enabled\"", 14 + 2,
                              p_eful_cfg->is_ess_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_aes_head_on_enabled\"", 22 + 2,
                              p_eful_cfg->is_aes_head_on_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_head_on_enabled\"", 22 + 2,
                              p_eful_cfg->is_ess_head_on_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_on_oncoming_adj_lane_enabled\"", 35 + 2,
                              p_eful_cfg->is_ess_on_oncoming_adj_lane_enabled );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_low_control_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_low_control_config_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct EGOW_low_control_config_S* p_egow_low_control_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_a1\"", 21 + 2,
                               p_egow_low_control_config->low_control_filter_a1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_b0\"", 21 + 2,
                               p_egow_low_control_config->low_control_filter_b0 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_b1\"", 21 + 2,
                               p_egow_low_control_config->low_control_filter_b1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"handsoff_validation_time_ms\"", 27 + 2,
                               p_egow_low_control_config->handsoff_validation_time_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"hands_off_thrd_lookup_table_100th\"", 33 + 2,
                                    &p_egow_low_control_config->hands_off_thrd_lookup_table_100th[0],
                                    9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"hands_on_thrd_lookup_table_100th\"", 32 + 2,
                                    &p_egow_low_control_config->hands_on_thrd_lookup_table_100th[0],
                                    9 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_control_entry_time_ms\"", 25 + 2,
                               p_egow_low_control_config->low_control_entry_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_control_exit_time_ms\"", 24 + 2,
                               p_egow_low_control_config->low_control_exit_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_hod_entry_time_ms\"", 21 + 2,
                               p_egow_low_control_config->ext_hod_entry_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_hod_exit_time_ms\"", 20 + 2,
                               p_egow_low_control_config->ext_hod_exit_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_threshold_kmh\"", 23 + 2,
                              p_egow_low_control_config->min_speed_threshold_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_threshold_kmh\"", 23 + 2,
                              p_egow_low_control_config->max_speed_threshold_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"percentile_value\"", 16 + 2,
                              p_egow_low_control_config->percentile_value );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_handsoff_validation\"", 26 + 2,
                              p_egow_low_control_config->enable_handsoff_validation );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_design_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_design_cfg_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct EGOW_design_cfg_S* p_egow_design_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"offs_est_fwa_eg_min_yawrt_radps\"", 31 + 2,
                               p_egow_design_cfg->offs_est_fwa_eg_min_yawrt_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"vely_vx_pow_factor\"", 18 + 2,
                               p_egow_design_cfg->vely_vx_pow_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_pdu_global_time_diff_us\"", 27 + 2,
                               p_egow_design_cfg->max_pdu_global_time_diff_us );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"max_time_diff_us\"", 16 + 2,
                               p_egow_design_cfg->max_time_diff_us );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"offs_est_gyro_speed_min_mps_100th\"", 33 + 2,
                               p_egow_design_cfg->offs_est_gyro_speed_min_mps_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"offs_est_gyro_speed_max_mps_100th\"", 33 + 2,
                               p_egow_design_cfg->offs_est_gyro_speed_max_mps_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"envr_drv_st_det_max_speed_mps_100th\"", 35 + 2,
                               p_egow_design_cfg->envr_drv_st_det_max_speed_mps_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vely_acc_pow_factor_100th\"", 25 + 2,
                               p_egow_design_cfg->vely_acc_pow_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wheel_pls_buff_size\"", 19 + 2,
                               p_egow_design_cfg->wheel_pls_buff_size );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_invalid_time_counts\"", 23 + 2,
                               p_egow_design_cfg->max_invalid_time_counts );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_est_fwa_speed_min_mps_10th\"", 31 + 2,
                              p_egow_design_cfg->offs_est_fwa_speed_min_mps_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_est_fwa_speed_max_mps\"", 26 + 2,
                              p_egow_design_cfg->offs_est_fwa_speed_max_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_est_learn_factor_min_10th\"", 30 + 2,
                              p_egow_design_cfg->offs_est_learn_factor_min_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_est_learn_factor_max_10th\"", 30 + 2,
                              p_egow_design_cfg->offs_est_learn_factor_max_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_fwa_factor_pos\"", 19 + 2,
                              p_egow_design_cfg->offs_fwa_factor_pos );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_fwa_factor_neg\"", 19 + 2,
                              p_egow_design_cfg->offs_fwa_factor_neg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_fwa_factor_absolute\"", 24 + 2,
                              p_egow_design_cfg->offs_fwa_factor_absolute );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_long_acc_stab_thrsh_mps2_10th\"", 34 + 2,
                              p_egow_design_cfg->offs_long_acc_stab_thrsh_mps2_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_fwa_stability_thresh_deg_10th\"", 34 + 2,
                              p_egow_design_cfg->offs_fwa_stability_thresh_deg_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"envr_drv_st_det_min_speed_mps\"", 29 + 2,
                              p_egow_design_cfg->envr_drv_st_det_min_speed_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vely_bm_min_speed_kin_mps\"", 25 + 2,
                              p_egow_design_cfg->vely_bm_min_speed_kin_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vely_bm_max_speed_kin_mps\"", 25 + 2,
                              p_egow_design_cfg->vely_bm_max_speed_kin_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vely_max_speed_bm_mps\"", 21 + 2,
                              p_egow_design_cfg->vely_max_speed_bm_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_stwa_lpf_xv\"", 16 + 2,
                              p_egow_design_cfg->offs_stwa_lpf_xv );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offs_stwa_lpf_yv\"", 16 + 2,
                              p_egow_design_cfg->offs_stwa_lpf_yv );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"vely_min_accy_bm_mps2_10th\"", 26 + 2,
                               p_egow_design_cfg->vely_min_accy_bm_mps2_10th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"vely_vert_acc_weight_pos_10th\"", 29 + 2,
                               p_egow_design_cfg->vely_vert_acc_weight_pos_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_fwa_factor_estimation\"", 28 + 2,
                              p_egow_design_cfg->enable_fwa_factor_estimation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_eg_estimation\"", 20 + 2,
                              p_egow_design_cfg->enable_eg_estimation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_sg_estimation\"", 20 + 2,
                              p_egow_design_cfg->enable_sg_estimation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_ntp_timestamp\"", 17 + 2,
                              p_egow_design_cfg->use_ntp_timestamp );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_steerable_rear_axle\"", 22 + 2,
                              p_egow_design_cfg->is_steerable_rear_axle );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_steerwhl_offset_comp\"", 27 + 2,
                              p_egow_design_cfg->enable_steerwhl_offset_comp );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_in_out_range_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_in_out_range_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct EGOW_in_out_range_cfg_S* p_egow_in_out_range_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"data_sg_hi_rad\"", 14 + 2,
                               p_egow_in_out_range_cfg->data_sg_hi_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"data_sg_lo_rad\"", 14 + 2,
                               p_egow_in_out_range_cfg->data_sg_lo_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"data_eg_hi_rad\"", 14 + 2,
                               p_egow_in_out_range_cfg->data_eg_hi_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"data_eg_lo_rad\"", 14 + 2,
                               p_egow_in_out_range_cfg->data_eg_lo_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"out_yaw_rate_lo_radps\"", 21 + 2,
                               p_egow_in_out_range_cfg->out_yaw_rate_lo_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"out_yaw_rate_hi_radps\"", 21 + 2,
                               p_egow_in_out_range_cfg->out_yaw_rate_hi_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_yaw_rate_lo_radps\"", 20 + 2,
                               p_egow_in_out_range_cfg->in_yaw_rate_lo_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_yaw_rate_hi_radps\"", 20 + 2,
                               p_egow_in_out_range_cfg->in_yaw_rate_hi_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_pitch_rate_lo_radps\"", 22 + 2,
                               p_egow_in_out_range_cfg->in_pitch_rate_lo_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_pitch_rate_hi_radps\"", 22 + 2,
                               p_egow_in_out_range_cfg->in_pitch_rate_hi_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_roll_rate_lo_radps\"", 21 + 2,
                               p_egow_in_out_range_cfg->in_roll_rate_lo_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_roll_rate_hi_radps\"", 21 + 2,
                               p_egow_in_out_range_cfg->in_roll_rate_hi_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_front_wheel_angle_lo_rad\"", 27 + 2,
                               p_egow_in_out_range_cfg->in_front_wheel_angle_lo_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_front_wheel_angle_hi_rad\"", 27 + 2,
                               p_egow_in_out_range_cfg->in_front_wheel_angle_hi_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_rear_wheel_angle_lo_rad\"", 26 + 2,
                               p_egow_in_out_range_cfg->in_rear_wheel_angle_lo_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_rear_wheel_angle_hi_rad\"", 26 + 2,
                               p_egow_in_out_range_cfg->in_rear_wheel_angle_hi_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_accel_long_lo_mps2\"", 21 + 2,
                               p_egow_in_out_range_cfg->in_accel_long_lo_mps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_accel_lat_lo_mps2\"", 20 + 2,
                               p_egow_in_out_range_cfg->in_accel_lat_lo_mps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_accel_vertical_lo_mps2\"", 25 + 2,
                               p_egow_in_out_range_cfg->in_accel_vertical_lo_mps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_accel_long_hi_mps2\"", 21 + 2,
                               p_egow_in_out_range_cfg->in_accel_long_hi_mps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"in_wheel_frequency_hi_rpm\"", 25 + 2,
                               p_egow_in_out_range_cfg->in_wheel_frequency_hi_rpm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"in_accel_lat_hi_mps2_1000th\"", 27 + 2,
                               p_egow_in_out_range_cfg->in_accel_lat_hi_mps2_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"in_accel_vertical_hi_mps2_1000th\"", 32 + 2,
                               p_egow_in_out_range_cfg->in_accel_vertical_hi_mps2_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"in_wheel_pulses_hi_cnt\"", 22 + 2,
                               p_egow_in_out_range_cfg->in_wheel_pulses_hi_cnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"in_wheel_pulses_lo_cnt\"", 22 + 2,
                               p_egow_in_out_range_cfg->in_wheel_pulses_lo_cnt );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"in_vehicle_level_lo_m_1000th\"", 28 + 2,
                               p_egow_in_out_range_cfg->in_vehicle_level_lo_m_1000th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"out_velocity_long_lo_mps\"", 24 + 2,
                               p_egow_in_out_range_cfg->out_velocity_long_lo_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"out_velocity_lat_lo_mps\"", 23 + 2,
                               p_egow_in_out_range_cfg->out_velocity_lat_lo_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"in_yaw_rate_offset_ext_lo_radps_1000th\"", 38 + 2,
                               p_egow_in_out_range_cfg->in_yaw_rate_offset_ext_lo_radps_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_yaw_rate_offset_ext_hi_radps_1000th\"", 38 + 2,
                              p_egow_in_out_range_cfg->in_yaw_rate_offset_ext_hi_radps_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_wheel_frequency_lo_rpm\"", 25 + 2,
                              p_egow_in_out_range_cfg->in_wheel_frequency_lo_rpm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"out_velocity_long_hi_mps\"", 24 + 2,
                              p_egow_in_out_range_cfg->out_velocity_long_hi_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_vehicle_level_hi_m_1000th\"", 28 + 2,
                              p_egow_in_out_range_cfg->in_vehicle_level_hi_m_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"out_velocity_lat_hi_mps\"", 23 + 2,
                              p_egow_in_out_range_cfg->out_velocity_lat_hi_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_wheel_circ_ext_lo_m_10th\"", 27 + 2,
                              p_egow_in_out_range_cfg->in_wheel_circ_ext_lo_m_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"in_wheel_circ_ext_hi_m_10th\"", 27 + 2,
                              p_egow_in_out_range_cfg->in_wheel_circ_ext_hi_m_10th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_driving_straight_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_driving_straight_config_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct EGOW_driving_straight_config_S* p_egow_driving_straight_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"norm_vel_threshold\"", 18 + 2,
                               p_egow_driving_straight_config->norm_vel_threshold );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"str_whl_ang_off_alpha_gain\"", 26 + 2,
                               p_egow_driving_straight_config->str_whl_ang_off_alpha_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"str_whl_ang_off_lpf_coeff_1Hz\"", 29 + 2,
                               p_egow_driving_straight_config->str_whl_ang_off_lpf_coeff_1Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"str_whl_ang_off_lpf_gain_1Hz\"", 28 + 2,
                               p_egow_driving_straight_config->str_whl_ang_off_lpf_gain_1Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_abs_yaw_rate_mradps_10th\"", 28 + 2,
                               p_egow_driving_straight_config->max_abs_yaw_rate_mradps_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"driving_straight_entry_time_ms\"", 30 + 2,
                               p_egow_driving_straight_config->driving_straight_entry_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"strt_swa_offset_thrd_deg_10th\"", 29 + 2,
                               p_egow_driving_straight_config->strt_swa_offset_thrd_deg_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"drv_strt_min_spd_thrd_kmh\"", 25 + 2,
                              p_egow_driving_straight_config->drv_strt_min_spd_thrd_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"drv_strt_max_spd_thrd_kmh\"", 25 + 2,
                              p_egow_driving_straight_config->drv_strt_max_spd_thrd_kmh );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_yaw_rate_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_yaw_rate_config_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct EGOW_yaw_rate_config_S* p_egow_yaw_rate_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"yaw_rate_offset_lpf_gain_1Hz\"", 28 + 2,
                               p_egow_yaw_rate_config->yaw_rate_offset_lpf_gain_1Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"yaw_rate_offset_lpf_coeff_1Hz\"", 29 + 2,
                               p_egow_yaw_rate_config->yaw_rate_offset_lpf_coeff_1Hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"yaw_rate_offset_alpha_gain\"", 26 + 2,
                               p_egow_yaw_rate_config->yaw_rate_offset_alpha_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"yaw_rate_offset_threshold_rads_1000th\"", 37 + 2,
                               p_egow_yaw_rate_config->yaw_rate_offset_threshold_rads_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"yaw_rate_abs_err_thrd_rads\"", 26 + 2,
                              p_egow_yaw_rate_config->yaw_rate_abs_err_thrd_rads );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void JSON_EncEGOW_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EGOW_cfg_S* p_egow_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"low_control_config\"", 18 + 2);

    JSON_EncEGOW_low_control_config_S( p, p_fill_info, FALSE,
                                       &p_egow_cfg->low_control_config );
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"design_config\"", 13 + 2);

    JSON_EncEGOW_design_cfg_S( p, p_fill_info, FALSE,
                               &p_egow_cfg->design_config );
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"input_output_range\"", 18 + 2);

    JSON_EncEGOW_in_out_range_cfg_S( p, p_fill_info, FALSE,
                                     &p_egow_cfg->input_output_range );
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"driving_straight_config\"", 23 + 2);

    JSON_EncEGOW_driving_straight_config_S( p, p_fill_info, FALSE,
                                            &p_egow_cfg->driving_straight_config );
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"yaw_rate_config\"", 15 + 2);

    JSON_EncEGOW_yaw_rate_config_S( p, p_fill_info, FALSE,
                                    &p_egow_cfg->yaw_rate_config );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eg_rad\"", 6 + 2,
                               p_egow_cfg->eg_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"sg_rad\"", 6 + 2,
                               p_egow_cfg->sg_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eg_yaw_pol_a1\"", 13 + 2,
                               p_egow_cfg->eg_yaw_pol_a1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eg_yaw_pol_a2\"", 13 + 2,
                               p_egow_cfg->eg_yaw_pol_a2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eg_yaw_pol_a3\"", 13 + 2,
                               p_egow_cfg->eg_yaw_pol_a3 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"eg_min_bm_yawrate_radps\"", 23 + 2,
                               p_egow_cfg->eg_min_bm_yawrate_radps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"straight_max_yaw_rate\"", 21 + 2,
                               p_egow_cfg->straight_max_yaw_rate );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"track_width_mm\"", 14 + 2,
                               p_egow_cfg->track_width_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"cog_height_mm\"", 13 + 2,
                               p_egow_cfg->cog_height_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"enter_standstill_timer_thres_us\"", 31 + 2,
                               p_egow_cfg->enter_standstill_timer_thres_us );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"eg_low_long_speed_cmps\"", 22 + 2,
                               p_egow_cfg->eg_low_long_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"eg_high_long_speed_cmps\"", 23 + 2,
                               p_egow_cfg->eg_high_long_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"eg_max_lat_acc_cmps2\"", 20 + 2,
                               p_egow_cfg->eg_max_lat_acc_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"mounting_x_m_100th\"", 18 + 2,
                                p_egow_cfg->mounting_x_m_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"mounting_z2_m_1000th\"", 20 + 2,
                                p_egow_cfg->mounting_z2_m_1000th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"straight_max_lat_acc_mps2_100th\"", 31 + 2,
                                p_egow_cfg->straight_max_lat_acc_mps2_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"release_standstill_pulses_count\"", 31 + 2,
                               p_egow_cfg->release_standstill_pulses_count );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"front_weight_factor_10th\"", 24 + 2,
                              p_egow_cfg->front_weight_factor_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"imu_mount_pos_from_front_axle_m_10th\"", 36 + 2,
                              p_egow_cfg->imu_mount_pos_from_front_axle_m_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pitch_rate_gain_10th\"", 20 + 2,
                              p_egow_cfg->pitch_rate_gain_10th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"vx_from_ax_gain_10th\"", 20 + 2,
                               p_egow_cfg->vx_from_ax_gain_10th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"vx_from_ax_abs_gain_10th\"", 24 + 2,
                               p_egow_cfg->vx_from_ax_abs_gain_10th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"straight_dist_thr_factor_100th\"", 30 + 2,
                               p_egow_cfg->straight_dist_thr_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_external_steering_velocity_flag\"", 35 + 2,
                              p_egow_cfg->use_external_steering_velocity_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_standstill_detection\"", 27 + 2,
                              p_egow_cfg->enable_standstill_detection );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_internal_velocity_flag\"", 26 + 2,
                              p_egow_cfg->use_internal_velocity_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_wheel_circum_correct\"", 27 + 2,
                              p_egow_cfg->enable_wheel_circum_correct );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_accel_signals_usage\"", 26 + 2,
                              p_egow_cfg->enable_accel_signals_usage );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rear_axle_gain\"", 14 + 2,
                              p_egow_cfg->rear_axle_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_yaw_rate_signal_compensation\"", 34 + 2,
                              p_egow_cfg->allow_yaw_rate_signal_compensation );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGPR_cfg_S*/
#if (EGPR_W_ENABLE == F_DAS_ON)
void JSON_EncEGPR_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct EGPR_cfg_S* p_egpr_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi32( p, p_fill_info, member_id,
                                     "\"range_table_cm\"", 14 + 2,
                                     &p_egpr_cfg->range_table_cm[0],
                                     6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi32( p, p_fill_info, member_id,
                                     "\"vel_table_cmps\"", 14 + 2,
                                     &p_egpr_cfg->vel_table_cmps[0],
                                     6 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"vel_tau1\"", 8 + 2,
                               p_egpr_cfg->vel_tau1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"yr_tau1\"", 7 + 2,
                               p_egpr_cfg->yr_tau1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"yr_tau2\"", 7 + 2,
                               p_egpr_cfg->yr_tau2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_vel_reg_pred_kph\"", 20 + 2,
                               p_egpr_cfg->min_vel_reg_pred_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (EGPR_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_pli_range_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void JSON_EncELCH_pli_range_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct ELCH_pli_range_S* p_elch_pli_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_speeds_cmps\"", 15 + 2,
                                     &p_elch_pli_range->ego_speeds_cmps[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"pli_range_cm\"", 12 + 2,
                                     &p_elch_pli_range->pli_range_cm[0],
                                     7 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_cfg_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void JSON_EncELCH_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ELCH_cfg_S* p_elch_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ELCH_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pli_range\"", 9 + 2);

    JSON_EncELCH_pli_range_S( p, p_fill_info, FALSE,
                              &p_elch_cfg->pli_range );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_blink_interruption_s\"", 24 + 2,
                               p_elch_cfg->max_blink_interruption_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"c0_rate_actv_thrs_low_cmps\"", 26 + 2,
                               p_elch_cfg->c0_rate_actv_thrs_low_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"c0_rate_actv_thrs_high_cmps\"", 27 + 2,
                               p_elch_cfg->c0_rate_actv_thrs_high_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"c0_rate_deactv_thrs_cmps\"", 24 + 2,
                               p_elch_cfg->c0_rate_deactv_thrs_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"c0_rate_filter_window_us\"", 24 + 2,
                               p_elch_cfg->c0_rate_filter_window_us );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_lane_change_m\"", 17 + 2,
                               p_elch_cfg->max_lane_change_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_offs_before_lane_change_m\"", 29 + 2,
                               p_elch_cfg->max_offs_before_lane_change_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_actv_intention_m\"", 25 + 2,
                               p_elch_cfg->max_dist_actv_intention_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_actv_changing_m\"", 24 + 2,
                               p_elch_cfg->max_dist_actv_changing_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"c0_rate_actv_thrs_wo_bli_cmps\"", 29 + 2,
                               p_elch_cfg->c0_rate_actv_thrs_wo_bli_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_actv_intent_wo_bli_m\"", 29 + 2,
                               p_elch_cfg->max_dist_actv_intent_wo_bli_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_actv_intent_pli_m\"", 26 + 2,
                               p_elch_cfg->max_dist_actv_intent_pli_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_actv_intent_pli_w_bli_m\"", 32 + 2,
                               p_elch_cfg->max_dist_actv_intent_pli_w_bli_m );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pli_range_curve_cm\"", 18 + 2,
                                p_elch_cfg->pli_range_curve_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pli_min_radius_straight_m\"", 25 + 2,
                                p_elch_cfg->pli_min_radius_straight_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_common_lateral_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_common_lateral_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ELMO02_common_lateral_cfg_S* p_elmo02_common_lateral_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_departure_thresh_m\"", 23 + 2,
                               p_elmo02_common_lateral_cfg->lane_departure_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"curvature_filter_param\"", 22 + 2,
                               p_elmo02_common_lateral_cfg->curvature_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_width_filter_param\"", 23 + 2,
                               p_elmo02_common_lateral_cfg->lane_width_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"shadowl_max_str8_cap_angle_rad\"", 30 + 2,
                               p_elmo02_common_lateral_cfg->shadowl_max_str8_cap_angle_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"shadowl_min_curve_cap_angle_rad\"", 31 + 2,
                               p_elmo02_common_lateral_cfg->shadowl_min_curve_cap_angle_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_2_line_before_jump_m\"", 29 + 2,
                               p_elmo02_common_lateral_cfg->max_dist_2_line_before_jump_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_jump_dist_on_lane_change_m\"", 30 + 2,
                               p_elmo02_common_lateral_cfg->max_jump_dist_on_lane_change_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lane_width_drive_lut_m\"", 22 + 2,
                                    &p_elmo02_common_lateral_cfg->lane_width_drive_lut_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lane_center_thresh_m\"", 20 + 2,
                                    &p_elmo02_common_lateral_cfg->lane_center_thresh_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_straight_road_radius_m\"", 26 + 2,
                               p_elmo02_common_lateral_cfg->min_straight_road_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"shadowl_min_str8_radius_m\"", 25 + 2,
                               p_elmo02_common_lateral_cfg->shadowl_min_str8_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"shadowl_max_curved_radius_m\"", 27 + 2,
                               p_elmo02_common_lateral_cfg->shadowl_max_curved_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"shadowl_curve_radius_lah_m\"", 26 + 2,
                              p_elmo02_common_lateral_cfg->shadowl_curve_radius_lah_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"shadowl_cap_angle_lah_m\"", 23 + 2,
                              p_elmo02_common_lateral_cfg->shadowl_cap_angle_lah_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_lcs_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_lcs_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_lcs_specific_cfg_S* p_elmo02_lcs_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist_generic_2_extend_m\"", 23 + 2,
                               p_elmo02_lcs_specific_cfg->dist_generic_2_extend_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist_estimate_2_extend_m\"", 24 + 2,
                               p_elmo02_lcs_specific_cfg->dist_estimate_2_extend_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_vehi_follow_m\"", 22 + 2,
                               p_elmo02_lcs_specific_cfg->max_dist_vehi_follow_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ctr_poly_shared_bnd_ratio\"", 25 + 2,
                               p_elmo02_lcs_specific_cfg->ctr_poly_shared_bnd_ratio );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ctr_poly_single_bnd_ratio\"", 25 + 2,
                               p_elmo02_lcs_specific_cfg->ctr_poly_single_bnd_ratio );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_d2lc_jump_on_bd_switch_m\"", 28 + 2,
                               p_elmo02_lcs_specific_cfg->max_d2lc_jump_on_bd_switch_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_d2lc_on_vf_2_estimate_m\"", 27 + 2,
                               p_elmo02_lcs_specific_cfg->max_d2lc_on_vf_2_estimate_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_d2c_jump_on_vf_2_estimate_m\"", 31 + 2,
                               p_elmo02_lcs_specific_cfg->max_d2c_jump_on_vf_2_estimate_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_dist_4_single_line_act_m\"", 28 + 2,
                               p_elmo02_lcs_specific_cfg->min_dist_4_single_line_act_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_dist_4_vehi_follow_act_m\"", 28 + 2,
                               p_elmo02_lcs_specific_cfg->min_dist_4_vehi_follow_act_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_line_re_4_act_m\"", 24 + 2,
                               p_elmo02_lcs_specific_cfg->max_dist_line_re_4_act_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"keep_estimate_lane_usability_ms\"", 31 + 2,
                               p_elmo02_lcs_specific_cfg->keep_estimate_lane_usability_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"keep_generic_lane_usability_ms\"", 30 + 2,
                               p_elmo02_lcs_specific_cfg->keep_generic_lane_usability_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_single_line_activation\"", 28 + 2,
                              p_elmo02_lcs_specific_cfg->allow_single_line_activation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_vehi_follow_activation\"", 28 + 2,
                              p_elmo02_lcs_specific_cfg->allow_vehi_follow_activation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vehi_follow_prio_over_estimate\"", 30 + 2,
                              p_elmo02_lcs_specific_cfg->vehi_follow_prio_over_estimate );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_line_road_edge_act\"", 24 + 2,
                              p_elmo02_lcs_specific_cfg->allow_line_road_edge_act );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_vehi_follow_act_kph\"", 29 + 2,
                              p_elmo02_lcs_specific_cfg->max_speed_vehi_follow_act_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_vehi_follow_deact_kph\"", 31 + 2,
                              p_elmo02_lcs_specific_cfg->max_speed_vehi_follow_deact_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_elk_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_elk_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_elk_specific_cfg_S* p_elmo02_elk_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_road_edge_tlc_m\"", 24 + 2,
                               p_elmo02_elk_specific_cfg->max_dist_road_edge_tlc_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"saturation_lat_vel_tlc_cmps\"", 27 + 2,
                               p_elmo02_elk_specific_cfg->saturation_lat_vel_tlc_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_bnd_dist_filter_param\"", 26 + 2,
                               p_elmo02_elk_specific_cfg->lane_bnd_dist_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_bnd_lat_vel_filter_param\"", 29 + 2,
                               p_elmo02_elk_specific_cfg->lane_bnd_lat_vel_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"road_edg_dist_filter_param\"", 26 + 2,
                               p_elmo02_elk_specific_cfg->road_edg_dist_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"road_edg_lat_vel_filter_param\"", 29 + 2,
                               p_elmo02_elk_specific_cfg->road_edg_lat_vel_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lka_thrshld_boundary_pos_to_line_cm\"", 35 + 2,
                               p_elmo02_elk_specific_cfg->lka_thrshld_boundary_pos_to_line_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_bnd_moving_averg_nb_sampl\"", 30 + 2,
                              p_elmo02_elk_specific_cfg->lane_bnd_moving_averg_nb_sampl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"road_edg_moving_averg_nb_sampl\"", 30 + 2,
                              p_elmo02_elk_specific_cfg->road_edg_moving_averg_nb_sampl );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_acc_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_acc_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_acc_specific_cfg_S* p_elmo02_acc_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lah_curvature_filter_param\"", 26 + 2,
                               p_elmo02_acc_specific_cfg->lah_curvature_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"curvature_lookahead_time_s\"", 26 + 2,
                               p_elmo02_acc_specific_cfg->curvature_lookahead_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_detect_end_4_lah_curve_m\"", 28 + 2,
                              p_elmo02_acc_specific_cfg->min_detect_end_4_lah_curve_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_slca_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_slca_specific_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ELMO02_slca_specific_cfg_S* p_elmo02_slca_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"boundary_stable_threshold_us\"", 28 + 2,
                               p_elmo02_slca_specific_cfg->boundary_stable_threshold_us );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lookahead_time_range_s\"", 22 + 2,
                               p_elmo02_slca_specific_cfg->lookahead_time_range_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"boundary_unstable_threshold_us\"", 30 + 2,
                               p_elmo02_slca_specific_cfg->boundary_unstable_threshold_us );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_tol_bumper\"", 21 + 2,
                              p_elmo02_slca_specific_cfg->lane_width_tol_bumper );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_tol_lookahead\"", 24 + 2,
                              p_elmo02_slca_specific_cfg->lane_width_tol_lookahead );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_act_on_adj_road_edge\"", 26 + 2,
                              p_elmo02_slca_specific_cfg->allow_act_on_adj_road_edge );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_ess_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_ess_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ELMO02_ess_specific_cfg_S* p_elmo02_ess_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"curvature_filter_param\"", 22 + 2,
                               p_elmo02_ess_specific_cfg->curvature_filter_param );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_stability_detection_time_ms\"", 31 + 2,
                               p_elmo02_ess_specific_cfg->min_stability_detection_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_re_stability_detect_time_ms\"", 31 + 2,
                               p_elmo02_ess_specific_cfg->min_re_stability_detect_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_drivable_lane_width_thrs_cm\"", 31 + 2,
                               p_elmo02_ess_specific_cfg->min_drivable_lane_width_thrs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lookahead_distance_m\"", 24 + 2,
                              p_elmo02_ess_specific_cfg->max_lookahead_distance_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_margin_in_abs_of_re_cm\"", 29 + 2,
                              p_elmo02_ess_specific_cfg->safety_margin_in_abs_of_re_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_usable_line_length_m\"", 24 + 2,
                              p_elmo02_ess_specific_cfg->min_usable_line_length_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lane_width_tolerance_pct\"", 28 + 2,
                              p_elmo02_ess_specific_cfg->max_lane_width_tolerance_pct );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lane_width_tolerance_lookahead_pct\"", 38 + 2,
                              p_elmo02_ess_specific_cfg->max_lane_width_tolerance_lookahead_pct );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_margin_re_cm\"", 19 + 2,
                              p_elmo02_ess_specific_cfg->safety_margin_re_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void JSON_EncELMO02_cfg_S( u8 *p,
                           struct SPOC_jsn_help_info_S* p_fill_info,
                           const bool_T is_array_but_not_first_member,
                           const struct ELMO02_cfg_S* p_elmo02_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"common_lateral_cfg\"", 18 + 2);

    JSON_EncELMO02_common_lateral_cfg_S( p, p_fill_info, FALSE,
                                         &p_elmo02_cfg->common_lateral_cfg );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_specific_cfg\"", 16 + 2);

    JSON_EncELMO02_lcs_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_elmo02_cfg->lcs_specific_cfg );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"elk_specific_cfg\"", 16 + 2);

    JSON_EncELMO02_elk_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_elmo02_cfg->elk_specific_cfg );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"acc_specific_cfg\"", 16 + 2);

    JSON_EncELMO02_acc_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_elmo02_cfg->acc_specific_cfg );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"slca_specific_cfg\"", 17 + 2);

    JSON_EncELMO02_slca_specific_cfg_S( p, p_fill_info, FALSE,
                                        &p_elmo02_cfg->slca_specific_cfg );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ess_specific_cfg\"", 16 + 2);

    JSON_EncELMO02_ess_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_elmo02_cfg->ess_specific_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_lat_preparation_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void JSON_EncESAB_lat_preparation_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ESAB_lat_preparation_cfg_S* p_esab_lat_preparation_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist2ref_lookahead_time_s\"", 25 + 2,
                               p_esab_lat_preparation_cfg->dist2ref_lookahead_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"distance_filtering_param\"", 24 + 2,
                               p_esab_lat_preparation_cfg->distance_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"curvature_filtering_param\"", 25 + 2,
                               p_esab_lat_preparation_cfg->curvature_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"cap_angle_filtering_param\"", 25 + 2,
                               p_esab_lat_preparation_cfg->cap_angle_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ywrt_based_cap_angle_pole\"", 25 + 2,
                               p_esab_lat_preparation_cfg->ywrt_based_cap_angle_pole );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lin_lookahead_time_s\"", 20 + 2,
                               p_esab_lat_preparation_cfg->lin_lookahead_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lah_distance_filtering_param\"", 28 + 2,
                               p_esab_lat_preparation_cfg->lah_distance_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lah_curvature_filtering_param\"", 29 + 2,
                               p_esab_lat_preparation_cfg->lah_curvature_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"curve_radius_lah_time_s\"", 23 + 2,
                               p_esab_lat_preparation_cfg->curve_radius_lah_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"cap_angle_lah_time_s\"", 20 + 2,
                               p_esab_lat_preparation_cfg->cap_angle_lah_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lah_cap_angle_filtering_param\"", 29 + 2,
                               p_esab_lat_preparation_cfg->lah_cap_angle_filtering_param );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lah_curvature_recover_time_s\"", 28 + 2,
                               p_esab_lat_preparation_cfg->lah_curvature_recover_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist2ref_use_lin_lookahead\"", 26 + 2,
                              p_esab_lat_preparation_cfg->dist2ref_use_lin_lookahead );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void JSON_EncESAB_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ESAB_cfg_S* p_esab_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ESAB_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lat_preparation_cfg\"", 19 + 2);

    JSON_EncESAB_lat_preparation_cfg_S( p, p_fill_info, FALSE,
                                        &p_esab_cfg->lat_preparation_cfg );
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lat_preparation_ess_cfg\"", 23 + 2);

    JSON_EncESAB_lat_preparation_cfg_S( p, p_fill_info, FALSE,
                                        &p_esab_cfg->lat_preparation_ess_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lcs_controller_for_lka\"", 26 + 2,
                              p_esab_cfg->use_lcs_controller_for_lka );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lah_cap_angle\"", 17 + 2,
                              p_esab_cfg->use_lah_cap_angle );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_split_curv_radius\"", 21 + 2,
                              p_esab_cfg->use_split_curv_radius );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESPL_cfg_S*/
#if (ESPL_W_ENABLE == F_DAS_ON)
void JSON_EncESPL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ESPL_cfg_S* p_espl_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ess_cap_angle_tol_10th_mrad\"", 27 + 2,
                               p_espl_cfg->ess_cap_angle_tol_10th_mrad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"aes_cap_angle_tol_10th_mrad\"", 27 + 2,
                               p_espl_cfg->aes_cap_angle_tol_10th_mrad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"test_dtc_cm\"", 11 + 2,
                               p_espl_cfg->test_dtc_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"test_lateral_overlap_cm\"", 23 + 2,
                               p_espl_cfg->test_lateral_overlap_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ess_max_lat_acc_dmps2\"", 21 + 2,
                              p_espl_cfg->ess_max_lat_acc_dmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"aes_max_lat_acc_dmps2\"", 21 + 2,
                              p_espl_cfg->aes_max_lat_acc_dmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ess_target_lat_acc_dmps2\"", 24 + 2,
                              p_espl_cfg->ess_target_lat_acc_dmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"aes_target_lat_acc_dmps2\"", 24 + 2,
                              p_espl_cfg->aes_target_lat_acc_dmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ess_head_on_trgt_spd_fac_100th\"", 30 + 2,
                              p_espl_cfg->ess_head_on_trgt_spd_fac_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"aes_head_on_trgt_spd_fac_100th\"", 30 + 2,
                              p_espl_cfg->aes_head_on_trgt_spd_fac_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_safety_margin_dm\"", 21 + 2,
                              p_espl_cfg->lane_safety_margin_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"adj_lane_safety_margin_dm\"", 25 + 2,
                              p_espl_cfg->adj_lane_safety_margin_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_after_coll_traj_ends_10th_s\"", 32 + 2,
                              p_espl_cfg->time_after_coll_traj_ends_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_safety_dist_cm\"", 18 + 2,
                              p_espl_cfg->lat_safety_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_safety_dist_motorbike_cm\"", 28 + 2,
                              p_espl_cfg->lat_safety_dist_motorbike_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_safety_dist_vru_cm\"", 22 + 2,
                              p_espl_cfg->lat_safety_dist_vru_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_safety_dist_vru_spd_fac_100th\"", 33 + 2,
                              p_espl_cfg->lat_safety_dist_vru_spd_fac_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"keep_last_valid_trgt_pos_10th_s\"", 31 + 2,
                              p_espl_cfg->keep_last_valid_trgt_pos_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ess_lat_offset_plan_traj_tol_cm\"", 31 + 2,
                              p_espl_cfg->ess_lat_offset_plan_traj_tol_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"aes_lat_offset_plan_traj_tol_cm\"", 31 + 2,
                              p_espl_cfg->aes_lat_offset_plan_traj_tol_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ess_head_on_max_lat_disp_dm\"", 27 + 2,
                              p_espl_cfg->ess_head_on_max_lat_disp_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"aes_head_on_max_lat_disp_dm\"", 27 + 2,
                              p_espl_cfg->aes_head_on_max_lat_disp_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_test_mode\"", 12 + 2,
                              p_espl_cfg->is_test_mode );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ESPL_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_acc_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_acc_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct FUSA_acc_cfg_S* p_fusa_acc_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_max_s1_cmps2\"", 18 + 2,
                               p_fusa_acc_cfg->accel_max_s1_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_max_s2_cmps2\"", 18 + 2,
                               p_fusa_acc_cfg->accel_max_s2_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_max_s1_cmps2\"", 18 + 2,
                               p_fusa_acc_cfg->decel_max_s1_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_max_s2_cmps2\"", 18 + 2,
                               p_fusa_acc_cfg->decel_max_s2_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_jerk_max_s1_cmps3\"", 23 + 2,
                               p_fusa_acc_cfg->decel_jerk_max_s1_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_jerk_max_s2_cmps3\"", 23 + 2,
                               p_fusa_acc_cfg->decel_jerk_max_s2_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_speed_threshold_s1_cmps\"", 29 + 2,
                               p_fusa_acc_cfg->decel_speed_threshold_s1_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"decel_speed_threshold_s2_cmps\"", 29 + 2,
                               p_fusa_acc_cfg->decel_speed_threshold_s2_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_speed_threshold_s1_cmps\"", 29 + 2,
                               p_fusa_acc_cfg->accel_speed_threshold_s1_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_speed_threshold_s2_cmps\"", 29 + 2,
                               p_fusa_acc_cfg->accel_speed_threshold_s2_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"jerk_speed_threshold_s1_cmps\"", 28 + 2,
                               p_fusa_acc_cfg->jerk_speed_threshold_s1_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"jerk_speed_threshold_s2_cmps\"", 28 + 2,
                               p_fusa_acc_cfg->jerk_speed_threshold_s2_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avg_sliding_time_10th_s\"", 23 + 2,
                              p_fusa_acc_cfg->avg_sliding_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_avg_sliding_time_10th_s\"", 28 + 2,
                              p_fusa_acc_cfg->jerk_avg_sliding_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mrm_acc_pdl_pos_lim_pcnt\"", 24 + 2,
                              p_fusa_acc_cfg->mrm_acc_pdl_pos_lim_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_current_accel_limits\"", 27 + 2,
                              p_fusa_acc_cfg->enable_current_accel_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_target_accel_limits\"", 26 + 2,
                              p_fusa_acc_cfg->enable_target_accel_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_current_decel_limits\"", 27 + 2,
                              p_fusa_acc_cfg->enable_current_decel_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_target_decel_limits\"", 26 + 2,
                              p_fusa_acc_cfg->enable_target_decel_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_current_jerk_limits\"", 26 + 2,
                              p_fusa_acc_cfg->enable_current_jerk_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_target_jerk_limits\"", 25 + 2,
                              p_fusa_acc_cfg->enable_target_jerk_limits );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_fusa\"", 11 + 2,
                              p_fusa_acc_cfg->enable_fusa );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_handsoff_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_lcs_handsoff_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct FUSA_lcs_handsoff_cfg_S* p_fusa_lcs_handsoff_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_straight_time_10th_s\"", 27 + 2,
                               p_fusa_lcs_handsoff_cfg->level2_straight_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level2_curvature_time_10th_s\"", 28 + 2,
                               p_fusa_lcs_handsoff_cfg->level2_curvature_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_straight_time_10th_s\"", 27 + 2,
                               p_fusa_lcs_handsoff_cfg->level3_straight_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"level3_curvature_time_10th_s\"", 28 + 2,
                               p_fusa_lcs_handsoff_cfg->level3_curvature_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hod_level4_th_10th_s\"", 20 + 2,
                               p_fusa_lcs_handsoff_cfg->hod_level4_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mrm_stage1_th_10th_s\"", 20 + 2,
                               p_fusa_lcs_handsoff_cfg->mrm_stage1_th_10th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"level1_straight_time_s\"", 22 + 2,
                                    &p_fusa_lcs_handsoff_cfg->level1_straight_time_s[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"level1_curvature_time_s\"", 23 + 2,
                                    &p_fusa_lcs_handsoff_cfg->level1_curvature_time_s[0],
                                    10 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_lcs_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct FUSA_lcs_cfg_S* p_fusa_lcs_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (FUSA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_handsoff\"", 12 + 2);

    JSON_EncFUSA_lcs_handsoff_cfg_S( p, p_fill_info, FALSE,
                                     &p_fusa_lcs_cfg->lcs_handsoff );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lcs_resu_tran_ti\"", 16 + 2,
                               p_fusa_lcs_cfg->lcs_resu_tran_ti );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"later_jrk_sliding_time_s\"", 24 + 2,
                               p_fusa_lcs_cfg->later_jrk_sliding_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_allowed_lat_acc_cmps2\"", 25 + 2,
                               p_fusa_lcs_cfg->max_allowed_lat_acc_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_allowed_lat_jerk_cmps3\"", 26 + 2,
                               p_fusa_lcs_cfg->max_allowed_lat_jerk_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lcs_str_trq_cncl_th_10th_Nm\"", 27 + 2,
                              p_fusa_lcs_cfg->lcs_str_trq_cncl_th_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_drv_whl_no_trq_ratio_10th_Nm\"", 32 + 2,
                              p_fusa_lcs_cfg->max_drv_whl_no_trq_ratio_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lcs_str_trq_cncl_keep_10th_s\"", 28 + 2,
                              p_fusa_lcs_cfg->lcs_str_trq_cncl_keep_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lcs_str_spd_cncl_thresh_degps\"", 29 + 2,
                              p_fusa_lcs_cfg->lcs_str_spd_cncl_thresh_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_hod_monitor\"", 18 + 2,
                              p_fusa_lcs_cfg->enable_hod_monitor );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_drv_takovr_monitor\"", 25 + 2,
                              p_fusa_lcs_cfg->enable_drv_takovr_monitor );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_str_req_ramp_monitor\"", 27 + 2,
                              p_fusa_lcs_cfg->enable_str_req_ramp_monitor );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lat_acc_monitoring\"", 25 + 2,
                              p_fusa_lcs_cfg->enable_lat_acc_monitoring );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lat_jerk_monitoring\"", 26 + 2,
                              p_fusa_lcs_cfg->enable_lat_jerk_monitoring );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_fusa\"", 11 + 2,
                              p_fusa_lcs_cfg->enable_fusa );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_data_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_cfg_data_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct FUSA_cfg_data_S* p_fusa_cfg_data )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (FUSA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"acc_cfg\"", 7 + 2);

    JSON_EncFUSA_acc_cfg_S( p, p_fill_info, FALSE,
                            &p_fusa_cfg_data->acc_cfg );
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_cfg\"", 7 + 2);

    JSON_EncFUSA_lcs_cfg_S( p, p_fill_info, FALSE,
                            &p_fusa_cfg_data->lcs_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fault_confirmation_time_cycles\"", 30 + 2,
                              p_fusa_cfg_data->fault_confirmation_time_cycles );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void JSON_EncFUSA_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct FUSA_cfg_S* p_fusa_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (FUSA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"data\"", 4 + 2);

    JSON_EncFUSA_cfg_data_S( p, p_fill_info, FALSE,
                             &p_fusa_cfg->data );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crc8\"", 4 + 2,
                              p_fusa_cfg->crc8 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_low_control_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_low_control_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct HODL_low_control_cfg_S* p_hodl_low_control_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_a1\"", 21 + 2,
                               p_hodl_low_control_cfg->low_control_filter_a1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_b0\"", 21 + 2,
                               p_hodl_low_control_cfg->low_control_filter_b0 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"low_control_filter_b1\"", 21 + 2,
                               p_hodl_low_control_cfg->low_control_filter_b1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"handsoff_validation_time_ms\"", 27 + 2,
                               p_hodl_low_control_cfg->handsoff_validation_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_control_entry_time_ms\"", 25 + 2,
                               p_hodl_low_control_cfg->low_control_entry_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"low_control_exit_time_ms\"", 24 + 2,
                               p_hodl_low_control_cfg->low_control_exit_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_hod_entry_time_ms\"", 21 + 2,
                               p_hodl_low_control_cfg->ext_hod_entry_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ext_hod_exit_time_ms\"", 20 + 2,
                               p_hodl_low_control_cfg->ext_hod_exit_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_threshold_kmh\"", 23 + 2,
                              p_hodl_low_control_cfg->min_speed_threshold_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_speed_threshold_kmh\"", 23 + 2,
                              p_hodl_low_control_cfg->max_speed_threshold_kmh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_handsoff_validation\"", 26 + 2,
                              p_hodl_low_control_cfg->enable_handsoff_validation );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"hands_off_thrd_lookup_table_100th\"", 33 + 2,
                                    &p_hodl_low_control_cfg->hands_off_thrd_lookup_table_100th[0],
                                    9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"hands_on_thrd_lookup_table_100th\"", 32 + 2,
                                    &p_hodl_low_control_cfg->hands_on_thrd_lookup_table_100th[0],
                                    9 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_online_calib_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_online_calib_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct HODL_online_calib_cfg_S* p_hodl_online_calib_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bpf_b0\"", 6 + 2,
                               p_hodl_online_calib_cfg->bpf_b0 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bpf_b1\"", 6 + 2,
                               p_hodl_online_calib_cfg->bpf_b1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bpf_b2\"", 6 + 2,
                               p_hodl_online_calib_cfg->bpf_b2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bpf_a1\"", 6 + 2,
                               p_hodl_online_calib_cfg->bpf_a1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bpf_a2\"", 6 + 2,
                               p_hodl_online_calib_cfg->bpf_a2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"rls_forget_fctr\"", 15 + 2,
                               p_hodl_online_calib_cfg->rls_forget_fctr );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"interv_lpf_gain\"", 15 + 2,
                               p_hodl_online_calib_cfg->interv_lpf_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"interv_lpf_coeff\"", 16 + 2,
                               p_hodl_online_calib_cfg->interv_lpf_coeff );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"interv_alpha\"", 12 + 2,
                               p_hodl_online_calib_cfg->interv_alpha );

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"handson_energy_threshold_mnm2\"", 29 + 2,
                               p_hodl_online_calib_cfg->handson_energy_threshold_mnm2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"onl_torq_offset_threshold_low_mnm\"", 33 + 2,
                                p_hodl_online_calib_cfg->onl_torq_offset_threshold_low_mnm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"onl_torq_offset_threshold_high_mnm\"", 34 + 2,
                                p_hodl_online_calib_cfg->onl_torq_offset_threshold_high_mnm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"testing_bias_mnm\"", 16 + 2,
                                p_hodl_online_calib_cfg->testing_bias_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"energy_window_size_ms\"", 21 + 2,
                               p_hodl_online_calib_cfg->energy_window_size_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"online_calib_torq_entry_rate_mnmps\"", 34 + 2,
                               p_hodl_online_calib_cfg->online_calib_torq_entry_rate_mnmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"onl_fric_torq_threshold_low_mnm\"", 31 + 2,
                               p_hodl_online_calib_cfg->onl_fric_torq_threshold_low_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"onl_fric_torq_threshold_high_mnm\"", 32 + 2,
                               p_hodl_online_calib_cfg->onl_fric_torq_threshold_high_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_corrected_torque\"", 20 + 2,
                              p_hodl_online_calib_cfg->use_corrected_torque );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_ctrl_factor_thr\"", 21 + 2,
                              p_hodl_online_calib_cfg->steer_ctrl_factor_thr );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_intervention_estimator\"", 26 + 2,
                              p_hodl_online_calib_cfg->use_intervention_estimator );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_accel_thr_10th_mps2\"", 23 + 2,
                              p_hodl_online_calib_cfg->lat_accel_thr_10th_mps2 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void JSON_EncHODL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct HODL_cfg_S* p_hodl_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (HODL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"low_control_config\"", 18 + 2);

    JSON_EncHODL_low_control_cfg_S( p, p_fill_info, FALSE,
                                    &p_hodl_cfg->low_control_config );
#endif
#if (HODL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"online_calib_config\"", 19 + 2);

    JSON_EncHODL_online_calib_cfg_S( p, p_fill_info, FALSE,
                                     &p_hodl_cfg->online_calib_config );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODN_cfg_S*/
#if (HODN_W_ENABLE == F_DAS_ON)
void JSON_EncHODN_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct HODN_cfg_S* p_hodn_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hands_off_decision_time_ms\"", 26 + 2,
                               p_hodn_cfg->hands_off_decision_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"hands_on_decision_time_ms\"", 25 + 2,
                               p_hodn_cfg->hands_on_decision_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prob_hands_off_thr_100th\"", 24 + 2,
                              p_hodn_cfg->prob_hands_off_thr_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"prob_hands_on_thr_100th\"", 23 + 2,
                              p_hodn_cfg->prob_hands_on_thr_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"smoothing_window_cycles\"", 23 + 2,
                              p_hodn_cfg->smoothing_window_cycles );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"skip_cycles\"", 11 + 2,
                              p_hodn_cfg->skip_cycles );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (HODN_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_curv_plan_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_curv_plan_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct LAAP_curv_plan_cfg_S* p_laap_curv_plan_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_acc_dmpss\"", 13 + 2,
                                   &p_laap_curv_plan_cfg->lat_acc_dmpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ref_curv_lah_time_10th_s\"", 24 + 2,
                              p_laap_curv_plan_cfg->ref_curv_lah_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_shift_cm\"", 12 + 2,
                              p_laap_curv_plan_cfg->max_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_radius_10th_km\"", 18 + 2,
                              p_laap_curv_plan_cfg->min_radius_10th_km );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"margin_fac_100th\"", 16 + 2,
                              p_laap_curv_plan_cfg->margin_fac_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"margin_fac_oncoming_100th\"", 25 + 2,
                              p_laap_curv_plan_cfg->margin_fac_oncoming_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rate_limit_cmps\"", 15 + 2,
                              p_laap_curv_plan_cfg->rate_limit_cmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lcs_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_lcs_specific_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LAAP_lcs_specific_cfg_S* p_laap_lcs_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"curv_plan_cfg\"", 13 + 2);

    JSON_EncLAAP_curv_plan_cfg_S( p, p_fill_info, FALSE,
                                  &p_laap_lcs_specific_cfg->curv_plan_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"y_ctr_rate_lim_inc_width_mps\"", 28 + 2,
                               p_laap_lcs_specific_cfg->y_ctr_rate_lim_inc_width_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"y_ctr_rate_lim_dec_width_mps\"", 28 + 2,
                               p_laap_lcs_specific_cfg->y_ctr_rate_lim_dec_width_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"y_ctr_rate_lim_st_change_mps\"", 28 + 2,
                               p_laap_lcs_specific_cfg->y_ctr_rate_lim_st_change_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_ref_off_4_rate_lim_act_m\"", 28 + 2,
                               p_laap_lcs_specific_cfg->max_ref_off_4_rate_lim_act_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_ref_off_4_rate_lim_deac_m\"", 29 + 2,
                               p_laap_lcs_specific_cfg->min_ref_off_4_rate_lim_deac_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lka_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_lka_specific_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LAAP_lka_specific_cfg_S* p_laap_lka_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"correction_offset_cm\"", 20 + 2,
                               p_laap_lka_specific_cfg->correction_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_motion_limit_fac_perc\"", 25 + 2,
                              p_laap_lka_specific_cfg->ego_motion_limit_fac_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan1_desired_ref_ofs_cm\"", 24 + 2,
                              p_laap_lka_specific_cfg->plan1_desired_ref_ofs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan1_max_lat_acc_10th_m_s2\"", 27 + 2,
                              p_laap_lka_specific_cfg->plan1_max_lat_acc_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan1_smooth_fac_100th\"", 22 + 2,
                              p_laap_lka_specific_cfg->plan1_smooth_fac_100th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"plan2_desired_ref_ofs_cm\"", 24 + 2,
                                   &p_laap_lka_specific_cfg->plan2_desired_ref_ofs_cm[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan2_max_lat_acc_10th_m_s2\"", 27 + 2,
                              p_laap_lka_specific_cfg->plan2_max_lat_acc_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan2_smooth_fac_100th\"", 22 + 2,
                              p_laap_lka_specific_cfg->plan2_smooth_fac_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan3_desired_ref_ofs_cm\"", 24 + 2,
                              p_laap_lka_specific_cfg->plan3_desired_ref_ofs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan3_max_lat_acc_10th_m_s2\"", 27 + 2,
                              p_laap_lka_specific_cfg->plan3_max_lat_acc_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan3_smooth_fac_100th\"", 22 + 2,
                              p_laap_lka_specific_cfg->plan3_smooth_fac_100th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"plan4_desired_ref_ofs_cm\"", 24 + 2,
                                   &p_laap_lka_specific_cfg->plan4_desired_ref_ofs_cm[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan4_max_lat_acc_10th_m_s2\"", 27 + 2,
                              p_laap_lka_specific_cfg->plan4_max_lat_acc_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan4_smooth_fac_100th\"", 22 + 2,
                              p_laap_lka_specific_cfg->plan4_smooth_fac_100th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"plan24_phase2_start_time_10th_s\"", 31 + 2,
                                   &p_laap_lka_specific_cfg->plan24_phase2_start_time_10th_s[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"plan24_phase2_ofs_shift_cm\"", 26 + 2,
                                   &p_laap_lka_specific_cfg->plan24_phase2_ofs_shift_cm[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan24_phase2_ramp_rate_cmps\"", 28 + 2,
                              p_laap_lka_specific_cfg->plan24_phase2_ramp_rate_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"plan24_use_external_offset\"", 26 + 2,
                              p_laap_lka_specific_cfg->plan24_use_external_offset );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"finish_cap_angle_1s_y_shift_cm\"", 30 + 2,
                                   &p_laap_lka_specific_cfg->finish_cap_angle_1s_y_shift_cm[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"finish_max_pos_error_cm\"", 23 + 2,
                                   &p_laap_lka_specific_cfg->finish_max_pos_error_cm[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"threshold_hands_off_time_s\"", 26 + 2,
                              p_laap_lka_specific_cfg->threshold_hands_off_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_plan_approach\"", 17 + 2,
                              p_laap_lka_specific_cfg->use_plan_approach );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_shil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_shil_specific_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LAAP_shil_specific_cfg_S* p_laap_shil_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steer_wheel_trq_filter_cof_hz\"", 29 + 2,
                               p_laap_shil_specific_cfg->steer_wheel_trq_filter_cof_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steer_wheel_trq_exceed_th_nm\"", 28 + 2,
                               p_laap_shil_specific_cfg->steer_wheel_trq_exceed_th_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steer_wheel_trq_exceed_time_s\"", 29 + 2,
                               p_laap_shil_specific_cfg->steer_wheel_trq_exceed_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"activation_delay_time_s\"", 23 + 2,
                               p_laap_shil_specific_cfg->activation_delay_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"reactivation_delay_time_s\"", 25 + 2,
                               p_laap_shil_specific_cfg->reactivation_delay_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_center_offset_m\"", 20 + 2,
                               p_laap_shil_specific_cfg->lane_center_offset_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"rampup_rate_mps\"", 15 + 2,
                               p_laap_shil_specific_cfg->rampup_rate_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"slow_rampdown_rate_mps\"", 22 + 2,
                               p_laap_shil_specific_cfg->slow_rampdown_rate_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"fast_rampdown_rate_mps\"", 22 + 2,
                               p_laap_shil_specific_cfg->fast_rampdown_rate_mps );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_ref_offset_lwidth_bp_cm\"", 28 + 2,
                                    &p_laap_shil_specific_cfg->shil_ref_offset_lwidth_bp_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_ref_offset_lut_cm\"", 22 + 2,
                                    &p_laap_shil_specific_cfg->shil_ref_offset_lut_cm[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pshil_trgt_lat_acc_10th_m_s2\"", 28 + 2,
                              p_laap_shil_specific_cfg->pshil_trgt_lat_acc_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pshil_ofs_cm\"", 12 + 2,
                              p_laap_shil_specific_cfg->pshil_ofs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_boundary_margin_cm\"", 22 + 2,
                              p_laap_shil_specific_cfg->min_boundary_margin_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_slca_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_slca_specific_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LAAP_slca_specific_cfg_S* p_laap_slca_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_abs_lat_acceleration\"", 24 + 2,
                               p_laap_slca_specific_cfg->max_abs_lat_acceleration );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_lat_acceleration\"", 20 + 2,
                                    &p_laap_slca_specific_cfg->max_lat_acceleration[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_lat_jerk\"", 12 + 2,
                                    &p_laap_slca_specific_cfg->max_lat_jerk[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"start_lat_acceleration_jump\"", 27 + 2,
                                    &p_laap_slca_specific_cfg->start_lat_acceleration_jump[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_lat_acceleration_return\"", 27 + 2,
                                    &p_laap_slca_specific_cfg->max_lat_acceleration_return[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"pt_of_no_return_y_dist\"", 22 + 2,
                               p_laap_slca_specific_cfg->pt_of_no_return_y_dist );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_delta_lat_acc_lane_prediction\"", 33 + 2,
                               p_laap_slca_specific_cfg->max_delta_lat_acc_lane_prediction );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_time\"", 8 + 2,
                               p_laap_slca_specific_cfg->max_time );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_motion_limit_fac_perc\"", 25 + 2,
                              p_laap_slca_specific_cfg->ego_motion_limit_fac_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_time_ego_lane_10th_s\"", 24 + 2,
                              p_laap_slca_specific_cfg->min_time_ego_lane_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"abort_cap_ang_1s_y_shift_cm\"", 27 + 2,
                              p_laap_slca_specific_cfg->abort_cap_ang_1s_y_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_last_point_for_return_path\"", 30 + 2,
                              p_laap_slca_specific_cfg->use_last_point_for_return_path );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_dshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_dshil_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LAAP_dshil_specific_cfg_S* p_laap_dshil_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"limits_ctrl_margin_vel_kph_x\"", 28 + 2,
                                   &p_laap_dshil_specific_cfg->limits_ctrl_margin_vel_kph_x[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"limits_ctrl_margin_perc_y\"", 25 + 2,
                                   &p_laap_dshil_specific_cfg->limits_ctrl_margin_perc_y[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"limits_dist_to_road_edge_cm\"", 27 + 2,
                              p_laap_dshil_specific_cfg->limits_dist_to_road_edge_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"limits_lat_acc_dmpss\"", 20 + 2,
                                   &p_laap_dshil_specific_cfg->limits_lat_acc_dmpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_ratio_act_100th\"", 21 + 2,
                              p_laap_dshil_specific_cfg->steer_ratio_act_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_ratio_filt_10th_hz\"", 24 + 2,
                              p_laap_dshil_specific_cfg->steer_ratio_filt_10th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ofs_detect_min_shift_cm\"", 23 + 2,
                              p_laap_dshil_specific_cfg->ofs_detect_min_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ofs_detect_ang_1s_y_shift_cm\"", 28 + 2,
                              p_laap_dshil_specific_cfg->ofs_detect_ang_1s_y_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ofs_detect_time_10th_s\"", 22 + 2,
                              p_laap_dshil_specific_cfg->ofs_detect_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ofs_detect_time_back_shift_10th_s\"", 33 + 2,
                              p_laap_dshil_specific_cfg->ofs_detect_time_back_shift_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"deact_curv_1s_y_shift_cm\"", 24 + 2,
                              p_laap_dshil_specific_cfg->deact_curv_1s_y_shift_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"deact_rampdown_rate_cmps\"", 24 + 2,
                              p_laap_dshil_specific_cfg->deact_rampdown_rate_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"act_min_vel_kph\"", 15 + 2,
                              p_laap_dshil_specific_cfg->act_min_vel_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"act_max_vel_kph\"", 15 + 2,
                              p_laap_dshil_specific_cfg->act_max_vel_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_driver_shil\"", 18 + 2,
                              p_laap_dshil_specific_cfg->enable_driver_shil );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_eshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_eshil_specific_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LAAP_eshil_specific_cfg_S* p_laap_eshil_specific_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_side_vru_dm\"", 23 + 2,
                              p_laap_eshil_specific_cfg->safety_dist_side_vru_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_rear_vru_dm\"", 23 + 2,
                              p_laap_eshil_specific_cfg->safety_dist_rear_vru_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_side_veh_dm\"", 23 + 2,
                              p_laap_eshil_specific_cfg->safety_dist_side_veh_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_rear_veh_dm\"", 23 + 2,
                              p_laap_eshil_specific_cfg->safety_dist_rear_veh_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_lane_cm\"", 19 + 2,
                              p_laap_eshil_specific_cfg->safety_dist_lane_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_after_trgt_crossed_10th_s\"", 30 + 2,
                              p_laap_eshil_specific_cfg->time_after_trgt_crossed_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_abs_lat_accel_10th_m_s2\"", 27 + 2,
                              p_laap_eshil_specific_cfg->max_abs_lat_accel_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_rel_lat_accel_10th_m_s2\"", 27 + 2,
                              p_laap_eshil_specific_cfg->max_rel_lat_accel_10th_m_s2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_abs_lat_jerk_10th_m_s3\"", 26 + 2,
                              p_laap_eshil_specific_cfg->max_abs_lat_jerk_10th_m_s3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_motion_limit_fac_perc\"", 25 + 2,
                              p_laap_eshil_specific_cfg->ego_motion_limit_fac_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_test_mode\"", 16 + 2,
                              p_laap_eshil_specific_cfg->enable_test_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"test_mode_object_ttc_10th_s\"", 27 + 2,
                              p_laap_eshil_specific_cfg->test_mode_object_ttc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"test_mode_ego_lane_clearance_dm\"", 31 + 2,
                               p_laap_eshil_specific_cfg->test_mode_ego_lane_clearance_dm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void JSON_EncLAAP_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LAAP_cfg_S* p_laap_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_specific_cfg\"", 16 + 2);

    JSON_EncLAAP_lcs_specific_cfg_S( p, p_fill_info, FALSE,
                                     &p_laap_cfg->lcs_specific_cfg );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lka_specific_cfg\"", 16 + 2);

    JSON_EncLAAP_lka_specific_cfg_S( p, p_fill_info, FALSE,
                                     &p_laap_cfg->lka_specific_cfg );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shil_specific_cfg\"", 17 + 2);

    JSON_EncLAAP_shil_specific_cfg_S( p, p_fill_info, FALSE,
                                      &p_laap_cfg->shil_specific_cfg );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"slca_specific_cfg\"", 17 + 2);

    JSON_EncLAAP_slca_specific_cfg_S( p, p_fill_info, FALSE,
                                      &p_laap_cfg->slca_specific_cfg );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dshil_specific_cfg\"", 18 + 2);

    JSON_EncLAAP_dshil_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_laap_cfg->dshil_specific_cfg );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"eshil_specific_cfg\"", 18 + 2);

    JSON_EncLAAP_eshil_specific_cfg_S( p, p_fill_info, FALSE,
                                       &p_laap_cfg->eshil_specific_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_core_parameters_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_core_parameters_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct LACT_core_parameters_S* p_lact_core_parameters )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lc_err_angle_gain_lut\"", 21 + 2,
                                    &p_lact_core_parameters->lc_err_angle_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lc_err_pos_gain_lut\"", 19 + 2,
                                    &p_lact_core_parameters->lc_err_pos_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lc_yaw_rate_err_gain_lut\"", 24 + 2,
                                    &p_lact_core_parameters->lc_yaw_rate_err_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lc_feedforward_gain_lut\"", 23 + 2,
                                    &p_lact_core_parameters->lc_feedforward_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_integral_curve_time_ms\"", 25 + 2,
                               p_lact_core_parameters->lc_integral_curve_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_integral_curve_max_mrad\"", 26 + 2,
                               p_lact_core_parameters->lc_integral_curve_max_mrad );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lc_road_banking_gain_lut\"", 24 + 2,
                                   &p_lact_core_parameters->lc_road_banking_gain_lut[0],
                                   10 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_llc_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_llc_config_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct LACT_llc_config_S* p_lact_llc_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"llc_inst_value_ff_speed_lut\"", 27 + 2,
                                    &p_lact_llc_config->llc_inst_value_ff_speed_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"llc_inst_value_ff_derivative_entry\"", 34 + 2,
                                    &p_lact_llc_config->llc_inst_value_ff_derivative_entry[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"llc_inst_value_ff_derivative_exit\"", 33 + 2,
                                    &p_lact_llc_config->llc_inst_value_ff_derivative_exit[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"llc_inst_val_p_gain_lut\"", 23 + 2,
                                    &p_lact_llc_config->llc_inst_val_p_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"llc_inst_value_d_gain_lut\"", 25 + 2,
                                    &p_lact_llc_config->llc_inst_value_d_gain_lut[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"llc_inst_val_i_gain\"", 19 + 2,
                               p_lact_llc_config->llc_inst_val_i_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"llc_inst_val_i_torq_lim_100th_nm\"", 32 + 2,
                              p_lact_llc_config->llc_inst_val_i_torq_lim_100th_nm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_rate_limiter_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_rate_limiter_config_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct LACT_rate_limiter_config_S* p_lact_rate_limiter_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_rate_rampup_nmps\"", 20 + 2,
                               p_lact_rate_limiter_config->out_rate_rampup_nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_rate_rampdown_nmps\"", 22 + 2,
                               p_lact_rate_limiter_config->out_rate_rampdown_nmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_curv_based_limit_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_curv_based_limit_config_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct LACT_curv_based_limit_config_S* p_lact_curv_based_limit_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lut_x_kph\"", 9 + 2,
                                   &p_lact_curv_based_limit_config->lut_x_kph[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_acc_lut_a_dmpss\"", 19 + 2,
                                   &p_lact_curv_based_limit_config->lat_acc_lut_a_dmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_acc_ffwd_lut_a_dmpss\"", 24 + 2,
                                   &p_lact_curv_based_limit_config->lat_acc_ffwd_lut_a_dmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_jerk_lut_j_dmpsss\"", 21 + 2,
                                   &p_lact_curv_based_limit_config->lat_jerk_lut_j_dmpsss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_jerk_ffwd_lut_j_dmpsss\"", 26 + 2,
                                   &p_lact_curv_based_limit_config->lat_jerk_ffwd_lut_j_dmpsss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lat_jerk_cap_lut_j_dmpsss\"", 25 + 2,
                                   &p_lact_curv_based_limit_config->lat_jerk_cap_lut_j_dmpsss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_limit_radius_for_ffwd_m\"", 27 + 2,
                              p_lact_curv_based_limit_config->min_limit_radius_for_ffwd_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"act_lat_acc_ffwd_limits\"", 23 + 2,
                              p_lact_curv_based_limit_config->act_lat_acc_ffwd_limits );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_adv_ramp_up_freeze_cfg_S*/
void JSON_EncLACT_adv_ramp_up_freeze_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct LACT_adv_ramp_up_freeze_cfg_S* p_lact_adv_ramp_up_freeze_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"default_up_rate_limit_100th_ps\"", 30 + 2,
                               p_lact_adv_ramp_up_freeze_cfg->default_up_rate_limit_100th_ps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_up_rate_limit_100th_ps\"", 26 + 2,
                               p_lact_adv_ramp_up_freeze_cfg->min_up_rate_limit_100th_ps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"default_delta_1s_lah_pos_cm\"", 27 + 2,
                              p_lact_adv_ramp_up_freeze_cfg->default_delta_1s_lah_pos_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_delta_1s_lah_pos_cm\"", 23 + 2,
                              p_lact_adv_ramp_up_freeze_cfg->min_delta_1s_lah_pos_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ctrl_margin_for_min_up_limiter_perc\"", 35 + 2,
                              p_lact_adv_ramp_up_freeze_cfg->ctrl_margin_for_min_up_limiter_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_acc_thres_dmpss\"", 23 + 2,
                              p_lact_adv_ramp_up_freeze_cfg->max_lat_acc_thres_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_lat_acc_thres_dmpss\"", 23 + 2,
                              p_lact_adv_ramp_up_freeze_cfg->min_lat_acc_thres_dmpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: LACT_dtorq_based_ratio_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_dtorq_based_ratio_config_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct LACT_dtorq_based_ratio_config_S* p_lact_dtorq_based_ratio_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"adv_ramp_up_freeze_cfg\"", 22 + 2);

    JSON_EncLACT_adv_ramp_up_freeze_cfg_S( p, p_fill_info, FALSE,
                                           &p_lact_dtorq_based_ratio_config->adv_ramp_up_freeze_cfg );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ref_magnitude_lut_100th_nm_x\"", 28 + 2,
                                   &p_lact_dtorq_based_ratio_config->ref_magnitude_lut_100th_nm_x[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ref_ratio_lut_100th_y\"", 21 + 2,
                                   &p_lact_dtorq_based_ratio_config->ref_ratio_lut_100th_y[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"vel_lut_kph_x\"", 13 + 2,
                                   &p_lact_dtorq_based_ratio_config->vel_lut_kph_x[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"shift_mag_vel_lut_100th_nm_y0\"", 29 + 2,
                                    &p_lact_dtorq_based_ratio_config->shift_mag_vel_lut_100th_nm_y0[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"shift_mag_vel_lut_100th_nm_y1\"", 29 + 2,
                                    &p_lact_dtorq_based_ratio_config->shift_mag_vel_lut_100th_nm_y1[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"lane_lim_margin_pos_lut_perc_x\"", 30 + 2,
                                    &p_lact_dtorq_based_ratio_config->lane_lim_margin_pos_lut_perc_x[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lane_lim_ratio_pos_lut_100th_y\"", 30 + 2,
                                   &p_lact_dtorq_based_ratio_config->lane_lim_ratio_pos_lut_100th_y[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lane_lim_fac_vel_lut_100th_z\"", 28 + 2,
                                   &p_lact_dtorq_based_ratio_config->lane_lim_fac_vel_lut_100th_z[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_lim_max_ctrl_margin_cm\"", 27 + 2,
                              p_lact_dtorq_based_ratio_config->lane_lim_max_ctrl_margin_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"lka_shift_ratio_vel_lut_y1\"", 26 + 2,
                                    &p_lact_dtorq_based_ratio_config->lka_shift_ratio_vel_lut_y1[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"torque_filt_10th_hz\"", 19 + 2,
                              p_lact_dtorq_based_ratio_config->torque_filt_10th_hz );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_usg_estimator_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_usg_estimator_config_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LACT_usg_estimator_config_S* p_lact_usg_estimator_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_vel_kph\"", 11 + 2,
                              p_lact_usg_estimator_config->min_vel_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_lat_acc_dmpss\"", 17 + 2,
                              p_lact_usg_estimator_config->min_lat_acc_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_jerk_dmpsss\"", 15 + 2,
                              p_lact_usg_estimator_config->max_jerk_dmpsss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dtorq_10th_Nm\"", 17 + 2,
                              p_lact_usg_estimator_config->max_dtorq_10th_Nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_steer_ctrl_fac_perc\"", 23 + 2,
                              p_lact_usg_estimator_config->min_steer_ctrl_fac_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_acc_filt_freq_10th_hz\"", 25 + 2,
                              p_lact_usg_estimator_config->lat_acc_filt_freq_10th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"usg_filt_freq_100th_hz\"", 22 + 2,
                              p_lact_usg_estimator_config->usg_filt_freq_100th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"usg_max_margin_perc\"", 19 + 2,
                              p_lact_usg_estimator_config->usg_max_margin_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"usg_min_margin_perc\"", 19 + 2,
                              p_lact_usg_estimator_config->usg_min_margin_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"estimator_mode\"", 14 + 2,
                              p_lact_usg_estimator_config->estimator_mode );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_dtorq_pos_err_lim_S*/
void JSON_EncLACT_dtorq_pos_err_lim_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LACT_dtorq_pos_err_lim_S* p_lact_dtorq_pos_err_lim )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_pos_limit_cm\"", 16 + 2,
                              p_lact_dtorq_pos_err_lim->min_pos_limit_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hoff_up_limiter_cmps\"", 20 + 2,
                              p_lact_dtorq_pos_err_lim->hoff_up_limiter_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hon_down_limiter_cmps\"", 21 + 2,
                              p_lact_dtorq_pos_err_lim->hon_down_limiter_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dtorq_threshold_100th_nm\"", 24 + 2,
                              p_lact_dtorq_pos_err_lim->dtorq_threshold_100th_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pos_rate_cut_off_freq_100th_hz\"", 30 + 2,
                              p_lact_dtorq_pos_err_lim->pos_rate_cut_off_freq_100th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ang_limit_mrad\"", 18 + 2,
                              p_lact_dtorq_pos_err_lim->min_ang_limit_mrad );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hoff_up_ang_limiter_mradps\"", 26 + 2,
                              p_lact_dtorq_pos_err_lim->hoff_up_ang_limiter_mradps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hon_down_ang_limiter_mradps\"", 27 + 2,
                              p_lact_dtorq_pos_err_lim->hon_down_ang_limiter_mradps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_disabled\"", 11 + 2,
                              p_lact_dtorq_pos_err_lim->is_disabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve\"", 7 + 2,
                              p_lact_dtorq_pos_err_lim->reserve );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: LACT_cfg_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void JSON_EncLACT_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LACT_cfg_S* p_lact_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lc_core_params_ESS\"", 18 + 2);

    JSON_EncLACT_core_parameters_S( p, p_fill_info, FALSE,
                                    &p_lact_cfg->lc_core_params_ESS );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lc_core_params_LCS\"", 18 + 2);

    JSON_EncLACT_core_parameters_S( p, p_fill_info, FALSE,
                                    &p_lact_cfg->lc_core_params_LCS );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lc_core_params_ELKA\"", 19 + 2);

    JSON_EncLACT_core_parameters_S( p, p_fill_info, FALSE,
                                    &p_lact_cfg->lc_core_params_ELKA );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"llc_cfg_ess\"", 11 + 2);

    JSON_EncLACT_llc_config_S( p, p_fill_info, FALSE,
                               &p_lact_cfg->llc_cfg_ess );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"llc_cfg_lcs\"", 11 + 2);

    JSON_EncLACT_llc_config_S( p, p_fill_info, FALSE,
                               &p_lact_cfg->llc_cfg_lcs );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"llc_cfg_elka\"", 12 + 2);

    JSON_EncLACT_llc_config_S( p, p_fill_info, FALSE,
                               &p_lact_cfg->llc_cfg_elka );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"out_rate_limit_ess\"", 18 + 2);

    JSON_EncLACT_rate_limiter_config_S( p, p_fill_info, FALSE,
                                        &p_lact_cfg->out_rate_limit_ess );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"out_rate_limit_lcs\"", 18 + 2);

    JSON_EncLACT_rate_limiter_config_S( p, p_fill_info, FALSE,
                                        &p_lact_cfg->out_rate_limit_lcs );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"out_rate_limit_elka\"", 19 + 2);

    JSON_EncLACT_rate_limiter_config_S( p, p_fill_info, FALSE,
                                        &p_lact_cfg->out_rate_limit_elka );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_curv_based_limits\"", 21 + 2);

    JSON_EncLACT_curv_based_limit_config_S( p, p_fill_info, FALSE,
                                            &p_lact_cfg->lcs_curv_based_limits );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"driver_torque_ratio\"", 19 + 2);

    JSON_EncLACT_dtorq_based_ratio_config_S( p, p_fill_info, FALSE,
                                             &p_lact_cfg->driver_torque_ratio );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"usg_estimator\"", 13 + 2);

    JSON_EncLACT_usg_estimator_config_S( p, p_fill_info, FALSE,
                                         &p_lact_cfg->usg_estimator );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"driver_torq_pos_err_lim\"", 23 + 2);

    JSON_EncLACT_dtorq_pos_err_lim_S( p, p_fill_info, FALSE,
                                      &p_lact_cfg->driver_torq_pos_err_lim );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lact_understeer_gradient\"", 24 + 2,
                               p_lact_cfg->lact_understeer_gradient );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lc_int_init_val_rad\"", 19 + 2,
                               p_lact_cfg->lc_int_init_val_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"llc_inst_value_d_gain_filter\"", 28 + 2,
                               p_lact_cfg->llc_inst_value_d_gain_filter );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"out_1order_filter_torq_ratio_hz\"", 31 + 2,
                               p_lact_cfg->out_1order_filter_torq_ratio_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"llc_inst_value_ff_derivative_fil\"", 32 + 2,
                               p_lact_cfg->llc_inst_value_ff_derivative_fil );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"curve_detect_lat_acc_cmps\"", 25 + 2,
                               p_lact_cfg->curve_detect_lat_acc_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"curve_detect_radius_m\"", 21 + 2,
                               p_lact_cfg->curve_detect_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_curve_angle_limit_mrad\"", 29 + 2,
                               p_lact_cfg->lc_int_curve_angle_limit_mrad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_curve_dist_limit_cm\"", 26 + 2,
                               p_lact_cfg->lc_int_curve_dist_limit_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_dist_limit_cm\"", 20 + 2,
                               p_lact_cfg->lc_int_dist_limit_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_straight_time_ms\"", 23 + 2,
                               p_lact_cfg->lc_int_straight_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_max_mrad\"", 15 + 2,
                               p_lact_cfg->lc_int_max_mrad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lc_int_hands_off_limit_ms\"", 25 + 2,
                               p_lact_cfg->lc_int_hands_off_limit_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_lcs_torque_lim_mnm\"", 22 + 2,
                               p_lact_cfg->out_lcs_torque_lim_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_vhf_torque_lim_mnm\"", 22 + 2,
                               p_lact_cfg->out_vhf_torque_lim_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_tja_torque_lim_mnm\"", 22 + 2,
                               p_lact_cfg->out_tja_torque_lim_mnm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"out_torque_bias_mnm\"", 19 + 2,
                                p_lact_cfg->out_torque_bias_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_elka_torque_lim_mnm\"", 23 + 2,
                               p_lact_cfg->out_elka_torque_lim_mnm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"out_elka_steer_assist_rate_lim\"", 30 + 2,
                               p_lact_cfg->out_elka_steer_assist_rate_lim );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wa_filter_cut_off_100th_hz\"", 26 + 2,
                               p_lact_cfg->wa_filter_cut_off_100th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wa_ess_filter_cut_off_100th_hz\"", 30 + 2,
                               p_lact_cfg->wa_ess_filter_cut_off_100th_hz );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lc_err_pos_ratio_lut_100th_x\"", 28 + 2,
                                   &p_lact_cfg->lc_err_pos_ratio_lut_100th_x[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"lc_err_pos_ratio_lut_100th_z\"", 28 + 2,
                                   &p_lact_cfg->lc_err_pos_ratio_lut_100th_z[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lc_int_switch_on_speed_kph\"", 26 + 2,
                              p_lact_cfg->lc_int_switch_on_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lc_int_inst_value_ratio_min\"", 27 + 2,
                              p_lact_cfg->lc_int_inst_value_ratio_min );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lc_int_delay_time_s\"", 19 + 2,
                              p_lact_cfg->lc_int_delay_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lc_int_switch_off_speed_kph\"", 27 + 2,
                              p_lact_cfg->lc_int_switch_off_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lc_int_ramp_down_time_10th_s\"", 28 + 2,
                              p_lact_cfg->lc_int_ramp_down_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elka_pre_control_output_val\"", 27 + 2,
                              p_lact_cfg->elka_pre_control_output_val );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_lat_acc_limit_dmpss\"", 23 + 2,
                              p_lact_cfg->lka_lat_acc_limit_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_lat_jerk_limit_dmpsss\"", 25 + 2,
                              p_lact_cfg->lka_lat_jerk_limit_dmpsss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"eshil_lat_acc_limit_dmpss\"", 25 + 2,
                              p_lact_cfg->eshil_lat_acc_limit_dmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"eshil_lat_jerk_limit_dmpsss\"", 27 + 2,
                              p_lact_cfg->eshil_lat_jerk_limit_dmpsss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"torq_ratio_up_10th_hz\"", 21 + 2,
                              p_lact_cfg->torq_ratio_up_10th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"torq_ratio_up_limiter_10th_ps\"", 29 + 2,
                              p_lact_cfg->torq_ratio_up_limiter_10th_ps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_torq_ratio_up_lim_10th_ps\"", 29 + 2,
                              p_lact_cfg->lka_torq_ratio_up_lim_10th_ps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pos_err_rate_filt_freq_100th_hz\"", 31 + 2,
                              p_lact_cfg->pos_err_rate_filt_freq_100th_hz );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_torque_ratio_ramp_down_mode2\"", 32 + 2,
                              p_lact_cfg->use_torque_ratio_ramp_down_mode2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lah_curv_for_curve_detection\"", 32 + 2,
                              p_lact_cfg->use_lah_curv_for_curve_detection );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_req_swa_ofs_compensation\"", 28 + 2,
                              p_lact_cfg->use_req_swa_ofs_compensation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lc_err_pos_ratio_mode2\"", 26 + 2,
                              p_lact_cfg->use_lc_err_pos_ratio_mode2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_only_lc_int\"", 15 + 2,
                              p_lact_cfg->use_only_lc_int );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_llc_ffwd_mode2\"", 18 + 2,
                              p_lact_cfg->use_llc_ffwd_mode2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lcs_cfg_for_eshil\"", 21 + 2,
                              p_lact_cfg->use_lcs_cfg_for_eshil );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_generic_flag_act\"", 20 + 2,
                              p_lact_cfg->use_generic_flag_act );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dist_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_dist_ctrl_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_dist_ctrl_S* p_loct_dist_ctrl )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"rel_speed_gain_bp_cmps\"", 22 + 2,
                                     &p_loct_dist_ctrl->rel_speed_gain_bp_cmps[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"target_speed_gain_bp_cmps\"", 25 + 2,
                                     &p_loct_dist_ctrl->target_speed_gain_bp_cmps[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"dist_neg_follow_gain_10000th\"", 28 + 2,
                                    &p_loct_dist_ctrl->dist_neg_follow_gain_10000th[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"dist_pos_follow_gain_10000th\"", 28 + 2,
                                    &p_loct_dist_ctrl->dist_pos_follow_gain_10000th[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"dist_pos_folw_gain_shrt_10000th\"", 31 + 2,
                                    &p_loct_dist_ctrl->dist_pos_folw_gain_shrt_10000th[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"catch_up_set_speed_fact_bp_cmps\"", 31 + 2,
                                    &p_loct_dist_ctrl->catch_up_set_speed_fact_bp_cmps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"bp_dict_appr_tg_100th_s\"", 23 + 2,
                                     &p_loct_dist_ctrl->bp_dict_appr_tg_100th_s[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_rel_v_catch_up_id0_cmps\"", 27 + 2,
                                    &p_loct_dist_ctrl->max_rel_v_catch_up_id0_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_rel_v_catch_up_id1_cmps\"", 27 + 2,
                                    &p_loct_dist_ctrl->max_rel_v_catch_up_id1_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_rel_v_catch_up_id2_cmps\"", 27 + 2,
                                    &p_loct_dist_ctrl->max_rel_v_catch_up_id2_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_rel_v_catch_up_id3_cmps\"", 27 + 2,
                                    &p_loct_dist_ctrl->max_rel_v_catch_up_id3_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_rel_v_catch_up_id4_cmps\"", 27 + 2,
                                    &p_loct_dist_ctrl->max_rel_v_catch_up_id4_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"min_v_catchup_cmps\"", 18 + 2,
                                    &p_loct_dist_ctrl->min_v_catchup_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ddist_utp_gain_100th\"", 20 + 2,
                                     &p_loct_dist_ctrl->ddist_utp_gain_100th[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"des_v_oshoot_max_cmps\"", 21 + 2,
                               p_loct_dist_ctrl->des_v_oshoot_max_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"des_v_ushoot_max_cmps\"", 21 + 2,
                               p_loct_dist_ctrl->des_v_ushoot_max_cmps );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"rel_speed_gain_10th\"", 19 + 2,
                                    &p_loct_dist_ctrl->rel_speed_gain_10th[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"target_speed_gain_10th\"", 22 + 2,
                                    &p_loct_dist_ctrl->target_speed_gain_10th[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"dist_follow_bp_m\"", 16 + 2,
                                   &p_loct_dist_ctrl->dist_follow_bp_m[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"catch_up_set_speed_factor_10th\"", 30 + 2,
                                   &p_loct_dist_ctrl->catch_up_set_speed_factor_10th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"tg_factor_dict_appr_100th\"", 25 + 2,
                                   &p_loct_dist_ctrl->tg_factor_dict_appr_100th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rel_speed_gain_approaching_10th\"", 31 + 2,
                                   &p_loct_dist_ctrl->rel_speed_gain_approaching_10th[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rel_speed_gain_apprh_bp_cmps\"", 28 + 2,
                                   &p_loct_dist_ctrl->rel_speed_gain_apprh_bp_cmps[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_rel_v_catch_up_bp_dist_m\"", 28 + 2,
                                   &p_loct_dist_ctrl->max_rel_v_catch_up_bp_dist_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_v_catchup_bp_m\"", 18 + 2,
                                   &p_loct_dist_ctrl->min_v_catchup_bp_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fac_dist_ctrl_utp_10th\"", 22 + 2,
                                   &p_loct_dist_ctrl->fac_dist_ctrl_utp_10th[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fac_dist_ctrl_utp_bp_perc\"", 25 + 2,
                                   &p_loct_dist_ctrl->fac_dist_ctrl_utp_bp_perc[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"ddist_utp_gain_bp_ddist_m\"", 25 + 2,
                                    &p_loct_dist_ctrl->ddist_utp_gain_bp_ddist_m[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"filt_dv_coef_des_ddist_100th\"", 28 + 2,
                              p_loct_dist_ctrl->filt_dv_coef_des_ddist_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_ddist_follow_dist_gain\"", 27 + 2,
                              p_loct_dist_ctrl->enbl_ddist_follow_dist_gain );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_ddist_follow_utp\"", 21 + 2,
                              p_loct_dist_ctrl->enbl_ddist_follow_utp );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_vel_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_vel_ctrl_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct LOCT_vel_ctrl_S* p_loct_vel_ctrl )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"des_accel_tg_mpss\"", 17 + 2,
                                    &p_loct_vel_ctrl->des_accel_tg_mpss[0],
                                    52 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_neg_gain_10000th\"", 26 + 2,
                                    &p_loct_vel_ctrl->des_accel_neg_gain_10000th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_pos_gain_id1_100th\"", 28 + 2,
                                    &p_loct_vel_ctrl->des_accel_pos_gain_id1_100th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_pos_gain_id0_100th\"", 28 + 2,
                                    &p_loct_vel_ctrl->des_accel_pos_gain_id0_100th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_pos_gain_id2_100th\"", 28 + 2,
                                    &p_loct_vel_ctrl->des_accel_pos_gain_id2_100th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_pos_gain_id3_100th\"", 28 + 2,
                                    &p_loct_vel_ctrl->des_accel_pos_gain_id3_100th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accel_pos_gain_id4_100th\"", 28 + 2,
                                    &p_loct_vel_ctrl->des_accel_pos_gain_id4_100th[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"des_accelv_bp_mmps\"", 18 + 2,
                                    &p_loct_vel_ctrl->des_accelv_bp_mmps[0],
                                    11 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"FF_accel_bp_dist_factor_100th\"", 29 + 2,
                                     &p_loct_vel_ctrl->FF_accel_bp_dist_factor_100th[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"delta_v_bp_des_accel_cmps\"", 25 + 2,
                                     &p_loct_vel_ctrl->delta_v_bp_des_accel_cmps[0],
                                     13 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"target_accel_reset_th_cmpss\"", 27 + 2,
                                p_loct_vel_ctrl->target_accel_reset_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"gain_vctrl_ACC_FF_100th\"", 23 + 2,
                                   &p_loct_vel_ctrl->gain_vctrl_ACC_FF_100th[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"gain_vctrl_FF_ttc_bp_s\"", 22 + 2,
                                   &p_loct_vel_ctrl->gain_vctrl_FF_ttc_bp_s[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"gain_vctrl_ACC_FF_v_fac_100th\"", 29 + 2,
                                   &p_loct_vel_ctrl->gain_vctrl_ACC_FF_v_fac_100th[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"gain_vctrl_FF_v_bp_kph\"", 22 + 2,
                                   &p_loct_vel_ctrl->gain_vctrl_FF_v_bp_kph[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"FF_accel_factor_delta_dist_100th\"", 32 + 2,
                                   &p_loct_vel_ctrl->FF_accel_factor_delta_dist_100th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_trgt_accel_brklight_FF_cmpss\"", 32 + 2,
                               p_loct_vel_ctrl->max_trgt_accel_brklight_FF_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_accel_FF_error_lim_cmpss\"", 28 + 2,
                               p_loct_vel_ctrl->max_accel_FF_error_lim_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hysteresis_trgt_accel_FF_cmpss\"", 30 + 2,
                              p_loct_vel_ctrl->hysteresis_trgt_accel_FF_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"daccel_req_reset_100th\"", 22 + 2,
                               p_loct_vel_ctrl->daccel_req_reset_100th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_des_accel_id0_100th\"", 26 + 2,
                                   &p_loct_vel_ctrl->factor_des_accel_id0_100th[0],
                                   13 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_des_accel_id1_100th\"", 26 + 2,
                                   &p_loct_vel_ctrl->factor_des_accel_id1_100th[0],
                                   13 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_des_accel_id2_100th\"", 26 + 2,
                                   &p_loct_vel_ctrl->factor_des_accel_id2_100th[0],
                                   13 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_des_accel_id3_100th\"", 26 + 2,
                                   &p_loct_vel_ctrl->factor_des_accel_id3_100th[0],
                                   13 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_des_accel_id4_100th\"", 26 + 2,
                                   &p_loct_vel_ctrl->factor_des_accel_id4_100th[0],
                                   13 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"timegap_bp_des_accel_10th\"", 25 + 2,
                                   &p_loct_vel_ctrl->timegap_bp_des_accel_10th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ctrl_speed_cmps\"", 19 + 2,
                              p_loct_vel_ctrl->min_ctrl_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_tg_rating_follow\"", 21 + 2,
                              p_loct_vel_ctrl->enbl_tg_rating_follow );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_acct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_acct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_acct_config_S* p_loct_acct_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dist_ctrl\"", 9 + 2);

    JSON_EncLOCT_dist_ctrl_S( p, p_fill_info, FALSE,
                              &p_loct_acct_config->dist_ctrl );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"vel_ctrl\"", 8 + 2);

    JSON_EncLOCT_vel_ctrl_S( p, p_fill_info, FALSE,
                             &p_loct_acct_config->vel_ctrl );
#endif

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"d_relv_th_j_accel_cmps\"", 22 + 2,
                                p_loct_acct_config->d_relv_th_j_accel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"trg_accel_thr_cmpss\"", 19 + 2,
                                p_loct_acct_config->trg_accel_thr_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"trg_decel_hard_thr_cmpss\"", 24 + 2,
                                p_loct_acct_config->trg_decel_hard_thr_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"trg_decel_thr_cmpss\"", 19 + 2,
                                p_loct_acct_config->trg_decel_thr_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_entry_critic_s\"", 18 + 2,
                              p_loct_acct_config->ttc_entry_critic_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_exit_critic_s\"", 17 + 2,
                              p_loct_acct_config->ttc_exit_critic_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_curve_ctrl_S( u8 *p,
                                struct SPOC_jsn_help_info_S* p_fill_info,
                                const bool_T is_array_but_not_first_member,
                                const struct LOCT_curve_ctrl_S* p_loct_curve_ctrl )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"speed_error_steady_state_kph\"", 28 + 2,
                                    &p_loct_curve_ctrl->speed_error_steady_state_kph[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"gain_curv_prop_cmpss\"", 20 + 2,
                                     &p_loct_curve_ctrl->gain_curv_prop_cmpss[0],
                                     14 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"gain_curv_prop_bp_err_10th_mps\"", 30 + 2,
                                     &p_loct_curve_ctrl->gain_curv_prop_bp_err_10th_mps[0],
                                     14 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"gain_curv_deriv_cmpss\"", 21 + 2,
                                     &p_loct_curve_ctrl->gain_curv_deriv_cmpss[0],
                                     14 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"gain_curv_deriv_bp_err_10th_mps\"", 31 + 2,
                                     &p_loct_curve_ctrl->gain_curv_deriv_bp_err_10th_mps[0],
                                     14 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_deriv_decel_curve_cmpss\"", 27 + 2,
                                p_loct_curve_ctrl->max_deriv_decel_curve_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_deriv_accel_curve_cmpss\"", 27 + 2,
                                p_loct_curve_ctrl->max_deriv_accel_curve_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_accel_curv_ctrl_cmpss\"", 25 + 2,
                               p_loct_curve_ctrl->max_accel_curv_ctrl_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"t_stdy_after_predcrvctrl_100th_s\"", 32 + 2,
                               p_loct_curve_ctrl->t_stdy_after_predcrvctrl_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"big_err_spd_accel_activ_cmps\"", 28 + 2,
                               p_loct_curve_ctrl->big_err_spd_accel_activ_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lat_accel_activ_big_e_spd_cmpss\"", 31 + 2,
                               p_loct_curve_ctrl->lat_accel_activ_big_e_spd_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lat_accel_off_cmpss\"", 19 + 2,
                               p_loct_curve_ctrl->lat_accel_off_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"big_err_spd_brk_activation_cmps\"", 31 + 2,
                               p_loct_curve_ctrl->big_err_spd_brk_activation_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"speed_error_release_cmps\"", 24 + 2,
                                p_loct_curve_ctrl->speed_error_release_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_ahead_radius_10th_s\"", 24 + 2,
                               p_loct_curve_ctrl->time_ahead_radius_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_braking_10th_s\"", 19 + 2,
                               p_loct_curve_ctrl->time_braking_10th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_curv_ctrl_id0_cmpss\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_curv_ctrl_id0_cmpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_curv_ctrl_id1_cmpss\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_curv_ctrl_id1_cmpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_curv_ctrl_id2_cmpss\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_curv_ctrl_id2_cmpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_curv_ctrl_id3_cmpss\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_curv_ctrl_id3_cmpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_curv_ctrl_id4_cmpss\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_curv_ctrl_id4_cmpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_crv_ctrl_bp_spd_kph\"", 29 + 2,
                                   &p_loct_curve_ctrl->max_decel_crv_ctrl_bp_spd_kph[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_error_steady_state_th_cmps\"", 32 + 2,
                              p_loct_curve_ctrl->speed_error_steady_state_th_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crv_spd_offset_folwmde_10th_mps\"", 31 + 2,
                              p_loct_curve_ctrl->crv_spd_offset_folwmde_10th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_error_active_cmps\"", 23 + 2,
                              p_loct_curve_ctrl->speed_error_active_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_error_brk_cmps\"", 20 + 2,
                              p_loct_curve_ctrl->speed_error_brk_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_accel_brk_big_e_spd_cmpss\"", 29 + 2,
                              p_loct_curve_ctrl->lat_accel_brk_big_e_spd_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"delta_speed_error_steady_cmps\"", 29 + 2,
                               p_loct_curve_ctrl->delta_speed_error_steady_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_lane_to_actv_curv_10th_s\"", 29 + 2,
                              p_loct_curve_ctrl->time_lane_to_actv_curv_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"delta_radius_lane_odom_curv_m\"", 29 + 2,
                              p_loct_curve_ctrl->delta_radius_lane_odom_curv_m );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"offset_lat_accel_activ_cmpss\"", 28 + 2,
                               p_loct_curve_ctrl->offset_lat_accel_activ_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"factor_accel_jerk_100th\"", 23 + 2,
                                   &p_loct_curve_ctrl->factor_accel_jerk_100th[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_jerk_bp_steer_radius_deg\"", 30 + 2,
                                   &p_loct_curve_ctrl->accel_jerk_bp_steer_radius_deg[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_brk_100th\"", 28 + 2,
                               p_loct_curve_ctrl->jerk_pos_acc_curve_brk_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_brk_100th\"", 28 + 2,
                               p_loct_curve_ctrl->jerk_pos_dec_curve_brk_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_brk_100th\"", 28 + 2,
                               p_loct_curve_ctrl->jerk_neg_acc_curve_brk_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_brk_100th\"", 28 + 2,
                               p_loct_curve_ctrl->jerk_neg_dec_curve_brk_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_drel_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_acc_curve_drel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_drel_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_dec_curve_drel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_drel_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_acc_curve_drel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_drel_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_dec_curve_drel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_stdy_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_acc_curve_stdy_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_stdy_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_dec_curve_stdy_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_stdy_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_acc_curve_stdy_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_stdy_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_dec_curve_stdy_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_rels_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_acc_curve_rels_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_rels_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_pos_dec_curve_rels_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_rels_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_acc_curve_rels_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_rels_100th\"", 29 + 2,
                               p_loct_curve_ctrl->jerk_neg_dec_curve_rels_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_accel_100th\"", 30 + 2,
                               p_loct_curve_ctrl->jerk_pos_acc_curve_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_accel_100th\"", 30 + 2,
                               p_loct_curve_ctrl->jerk_pos_dec_curve_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_accel_100th\"", 30 + 2,
                               p_loct_curve_ctrl->jerk_neg_acc_curve_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_accel_100th\"", 30 + 2,
                               p_loct_curve_ctrl->jerk_neg_dec_curve_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fac_roundabout_lim_10th\"", 23 + 2,
                              p_loct_curve_ctrl->fac_roundabout_lim_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fac_roundabout_exit_10th\"", 24 + 2,
                              p_loct_curve_ctrl->fac_roundabout_exit_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_curve_ctrl_flg\"", 19 + 2,
                              p_loct_curve_ctrl->enbl_curve_ctrl_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_lane_radius_flg\"", 20 + 2,
                              p_loct_curve_ctrl->enbl_lane_radius_flg );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ego_speed_bp_kph\"", 16 + 2,
                                   &p_loct_curve_ctrl->ego_speed_bp_kph[0],
                                   3 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_crct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_crct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_crct_config_S* p_loct_crct_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"curve_ctrl\"", 10 + 2);

    JSON_EncLOCT_curve_ctrl_S( p, p_fill_info, FALSE,
                               &p_loct_crct_config->curve_ctrl );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"rate_CC_diff_v_10th_kph\"", 23 + 2,
                                     &p_loct_crct_config->rate_CC_diff_v_10th_kph[0],
                                     23 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"rate_desired_speed_CC_100th\"", 27 + 2,
                               p_loct_crct_config->rate_desired_speed_CC_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_ego_spd_lowspdcrv_cmps\"", 26 + 2,
                               p_loct_crct_config->max_ego_spd_lowspdcrv_cmps );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"rate_CC_gain_100th\"", 18 + 2,
                                    &p_loct_crct_config->rate_CC_gain_100th[0],
                                    46 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rate_CC_veh_v_disp_kph_bp\"", 25 + 2,
                                   &p_loct_crct_config->rate_CC_veh_v_disp_kph_bp[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"offset_reduced_tap_100th\"", 24 + 2,
                               p_loct_crct_config->offset_reduced_tap_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"offset_increased_tap_100th\"", 26 + 2,
                               p_loct_crct_config->offset_increased_tap_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"trg_set_pos_cc_offset_100th\"", 27 + 2,
                               p_loct_crct_config->trg_set_pos_cc_offset_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"trg_reset_pos_cc_offset_100th\"", 29 + 2,
                               p_loct_crct_config->trg_reset_pos_cc_offset_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"trg_set_neg_cc_offset_100th\"", 27 + 2,
                               p_loct_crct_config->trg_set_neg_cc_offset_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"trg_reset_neg_cc_offset_100th\"", 29 + 2,
                               p_loct_crct_config->trg_reset_neg_cc_offset_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ctrl_speed_cmps\"", 19 + 2,
                              p_loct_crct_config->min_ctrl_speed_cmps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_lsbg_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_lsbg_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_lsbg_config_S* p_loct_lsbg_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"a_init_cutin_e_brk_cmpss\"", 24 + 2,
                                p_loct_lsbg_config->a_init_cutin_e_brk_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"new_trgt_speed_tr_cmps\"", 22 + 2,
                                    &p_loct_lsbg_config->new_trgt_speed_tr_cmps[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"init_rel_v_cutin_bp_10th_kph\"", 28 + 2,
                                     &p_loct_lsbg_config->init_rel_v_cutin_bp_10th_kph[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"minimum_distance_cutin_cm\"", 25 + 2,
                                    &p_loct_lsbg_config->minimum_distance_cutin_cm[0],
                                    56 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"rate_val_after_fake_DD_pos_cmps\"", 31 + 2,
                                    &p_loct_lsbg_config->rate_val_after_fake_DD_pos_cmps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rate_val_after_fake_DD_neg_cmps\"", 31 + 2,
                                p_loct_lsbg_config->rate_val_after_fake_DD_neg_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stdy_st_enter_accel_req_th_cmpss\"", 32 + 2,
                               p_loct_lsbg_config->stdy_st_enter_accel_req_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stdy_st_enter_ddist_th_100th_m\"", 30 + 2,
                                    &p_loct_lsbg_config->stdy_st_enter_ddist_th_100th_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stdy_st_enter_rel_v_th_cmps\"", 27 + 2,
                                    &p_loct_lsbg_config->stdy_st_enter_rel_v_th_cmps[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stdy_st_exit_ddist_th_10th_m\"", 28 + 2,
                                    &p_loct_lsbg_config->stdy_st_exit_ddist_th_10th_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stdy_st_exit_rel_v_th_cmps\"", 26 + 2,
                                    &p_loct_lsbg_config->stdy_st_exit_rel_v_th_cmps[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"obj_age_low_age_ms\"", 18 + 2,
                               p_loct_lsbg_config->obj_age_low_age_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ushoot_apprch_spd_cmps\"", 22 + 2,
                                     &p_loct_lsbg_config->ushoot_apprch_spd_cmps[0],
                                     2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"dyn_rel_spd_rate_trg_accel_cmpss\"", 32 + 2,
                                     &p_loct_lsbg_config->dyn_rel_spd_rate_trg_accel_cmpss[0],
                                     2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"dyn_rel_spd_rate_cmps\"", 21 + 2,
                                     &p_loct_lsbg_config->dyn_rel_spd_rate_cmps[0],
                                     2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_accel_not_braking_tgt_cmpss\"", 31 + 2,
                                p_loct_lsbg_config->min_accel_not_braking_tgt_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_accel_braking_tgt_cmpss\"", 27 + 2,
                                p_loct_lsbg_config->max_accel_braking_tgt_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_offst_trgtbrk_backup_cmpss\"", 32 + 2,
                               p_loct_lsbg_config->accel_offst_trgtbrk_backup_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"apprch_dist_from_ddist_m\"", 24 + 2,
                                   &p_loct_lsbg_config->apprch_dist_from_ddist_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"apprch_dist_bp_ddist_m\"", 22 + 2,
                                   &p_loct_lsbg_config->apprch_dist_bp_ddist_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"new_trgt_trsh_bp_m\"", 18 + 2,
                                   &p_loct_lsbg_config->new_trgt_trsh_bp_m[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"new_trgt_dist_tr_m\"", 18 + 2,
                                   &p_loct_lsbg_config->new_trgt_dist_tr_m[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dur_init_fact_d_trgt_v_10th_s\"", 29 + 2,
                              p_loct_lsbg_config->dur_init_fact_d_trgt_v_10th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"egov_stdy_state_bp\"", 18 + 2,
                                   &p_loct_lsbg_config->egov_stdy_state_bp[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"final_fact_d_trgt_v_100th\"", 25 + 2,
                              p_loct_lsbg_config->final_fact_d_trgt_v_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"init_fact_d_trgt_v_100th\"", 24 + 2,
                              p_loct_lsbg_config->init_fact_d_trgt_v_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rate2final_fact_d_trgt_v_10th\"", 29 + 2,
                              p_loct_lsbg_config->rate2final_fact_d_trgt_v_10th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"rate_val_after_fake_DD_pos_bp\"", 29 + 2,
                                   &p_loct_lsbg_config->rate_val_after_fake_DD_pos_bp[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_des_dist_on_trg_speed\"", 25 + 2,
                              p_loct_lsbg_config->min_des_dist_on_trg_speed );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"bp_trgt_spd_for_spd_ushoot_10th_mps\"", 35 + 2,
                                   &p_loct_lsbg_config->bp_trgt_spd_for_spd_ushoot_10th_mps[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_speed_ushoot_cmps\"", 21 + 2,
                                   &p_loct_lsbg_config->min_speed_ushoot_cmps[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"bp_steady_state_dd_factor_m\"", 27 + 2,
                                    &p_loct_lsbg_config->bp_steady_state_dd_factor_m[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"steady_state_dd_factor_100th\"", 28 + 2,
                                   &p_loct_lsbg_config->steady_state_dd_factor_100th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"trgt_v_cutin_bp\"", 15 + 2,
                                   &p_loct_lsbg_config->trgt_v_cutin_bp[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"egov_th_low_age_kph\"", 19 + 2,
                              p_loct_lsbg_config->egov_th_low_age_kph );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ushoot_predict_apprch_bp_dist_m\"", 31 + 2,
                                   &p_loct_lsbg_config->ushoot_predict_apprch_bp_dist_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ushoot_minim_fake_DD_dm\"", 23 + 2,
                              p_loct_lsbg_config->ushoot_minim_fake_DD_dm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"init_fact_d_trgt_v_flg\"", 22 + 2,
                              p_loct_lsbg_config->init_fact_d_trgt_v_flg );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"des_elasticity_100th_perc\"", 25 + 2,
                                   &p_loct_lsbg_config->des_elasticity_100th_perc[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_distance_up_rating_10th\"", 27 + 2,
                              p_loct_lsbg_config->min_distance_up_rating_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fac_up_rating_prev_dd_10th\"", 26 + 2,
                              p_loct_lsbg_config->fac_up_rating_prev_dd_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_trgt_spd_for_elasticity_mps\"", 31 + 2,
                              p_loct_lsbg_config->min_trgt_spd_for_elasticity_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_host_spd_for_elasticity_mps\"", 31 + 2,
                              p_loct_lsbg_config->min_host_spd_for_elasticity_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_compensated_min_dist_m\"", 26 + 2,
                              p_loct_lsbg_config->min_compensated_min_dist_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"tg_compensated_min_dist_100th_s\"", 31 + 2,
                                   &p_loct_lsbg_config->tg_compensated_min_dist_100th_s[0],
                                   16 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"bp_ego_spd_comp_min_dist_kph\"", 28 + 2,
                                   &p_loct_lsbg_config->bp_ego_spd_comp_min_dist_kph[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timestep_fac_rel_spd_limited\"", 28 + 2,
                              p_loct_lsbg_config->timestep_fac_rel_spd_limited );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timestep_fac_rel_spd_unlimited\"", 30 + 2,
                              p_loct_lsbg_config->timestep_fac_rel_spd_unlimited );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rate_limiter_rel_spd_filt_up_10th\"", 33 + 2,
                              p_loct_lsbg_config->rate_limiter_rel_spd_filt_up_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_time_trgtbrk_backup_10th_s\"", 30 + 2,
                              p_loct_lsbg_config->min_time_trgtbrk_backup_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_lim_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_curve_lim_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_curve_lim_S* p_loct_curve_lim )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_curv_G_1000th\"", 23 + 2,
                                    &p_loct_curve_lim->max_accel_curv_G_1000th[0],
                                    100 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_pre_curv_G_1000th\"", 27 + 2,
                                    &p_loct_curve_lim->max_accel_pre_curv_G_1000th[0],
                                    100 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"latacc_curv_bp_cmpss\"", 20 + 2,
                                    &p_loct_curve_lim->latacc_curv_bp_cmpss[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_accel_roundabout_cmpss\"", 26 + 2,
                               p_loct_curve_lim->max_accel_roundabout_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_accel_lowspdcrv_cmpss\"", 25 + 2,
                               p_loct_curve_lim->max_accel_lowspdcrv_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ego_speed_th_lowspdcrv_cmps\"", 27 + 2,
                               p_loct_curve_lim->ego_speed_th_lowspdcrv_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"steer_angl_th_lowspdcrv_deg\"", 27 + 2,
                               p_loct_curve_lim->steer_angl_th_lowspdcrv_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"steer_angl_th_off_lowspdcrv_deg\"", 31 + 2,
                               p_loct_curve_lim->steer_angl_th_off_lowspdcrv_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_accel_curv_flbk_rate\"", 24 + 2,
                               p_loct_curve_lim->max_accel_curv_flbk_rate );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_accel_curve_overbrk_cmpss\"", 29 + 2,
                                p_loct_curve_lim->min_accel_curve_overbrk_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ego_speed_curv_bp_kph\"", 21 + 2,
                                   &p_loct_curve_lim->ego_speed_curv_bp_kph[0],
                                   10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_th_lim_roundabout_10th_s\"", 29 + 2,
                              p_loct_curve_lim->time_th_lim_roundabout_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"strwhl_angl_roundabout_entry_deg\"", 32 + 2,
                              p_loct_curve_lim->strwhl_angl_roundabout_entry_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"strwhl_angl_roundabout_in_deg\"", 29 + 2,
                              p_loct_curve_lim->strwhl_angl_roundabout_in_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"spd_th_accel_lim_crv_overbrk_kph\"", 32 + 2,
                              p_loct_curve_lim->spd_th_accel_lim_crv_overbrk_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"limbrk_roudabt_reset_ttc_10th_s\"", 31 + 2,
                              p_loct_curve_lim->limbrk_roudabt_reset_ttc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"limbrk_roudabt_rset_trgacl_cmpss\"", 32 + 2,
                              p_loct_curve_lim->limbrk_roudabt_rset_trgacl_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_accel_curv_enbl_switch\"", 26 + 2,
                              p_loct_curve_lim->max_accel_curv_enbl_switch );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lowspdcrv_allow_follow\"", 22 + 2,
                              p_loct_curve_lim->lowspdcrv_allow_follow );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lowspdcrv_allow_blinkers\"", 24 + 2,
                              p_loct_curve_lim->lowspdcrv_allow_blinkers );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_time_actv_roudabt_flg_s\"", 27 + 2,
                              p_loct_curve_lim->max_time_actv_roudabt_flg_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_sfct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_sfct_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_sfct_config_S* p_loct_sfct_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"curve\"", 5 + 2);

    JSON_EncLOCT_curve_lim_S( p, p_fill_info, FALSE,
                              &p_loct_sfct_config->curve );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"trg_braking_act_area_cmpss\"", 26 + 2,
                                     &p_loct_sfct_config->trg_braking_act_area_cmpss[0],
                                     30 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"trg_brk_bp_egov_cmps\"", 20 + 2,
                                    &p_loct_sfct_config->trg_brk_bp_egov_cmps[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"rel_v_low_speed_th_cmps\"", 23 + 2,
                                     &p_loct_sfct_config->rel_v_low_speed_th_cmps[0],
                                     3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"vel_bp_rel_v_low_speed_cmps\"", 27 + 2,
                                    &p_loct_sfct_config->vel_bp_rel_v_low_speed_cmps[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_trgt_th_to_strong_brk_cm\"", 29 + 2,
                               p_loct_sfct_config->dist_trgt_th_to_strong_brk_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"final_brk_no_trpz_cmpss\"", 23 + 2,
                               p_loct_sfct_config->final_brk_no_trpz_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"final_brk_stonger_no_trpz_cmpss\"", 31 + 2,
                               p_loct_sfct_config->final_brk_stonger_no_trpz_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drelv_res_holdto0_cin_cmps\"", 26 + 2,
                               p_loct_sfct_config->drelv_res_holdto0_cin_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"recov_brk_cutin_trpz_cmpss\"", 26 + 2,
                                p_loct_sfct_config->recov_brk_cutin_trpz_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"fast_trg_speed_cmps\"", 19 + 2,
                               p_loct_sfct_config->fast_trg_speed_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"trgt_brkg_close_th_cmpss\"", 24 + 2,
                                p_loct_sfct_config->trgt_brkg_close_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"rel_v_threshold_cmps\"", 20 + 2,
                                p_loct_sfct_config->rel_v_threshold_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"k_delta_v_cmps\"", 14 + 2,
                               p_loct_sfct_config->k_delta_v_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"crit_accel_threshold_cmpss\"", 26 + 2,
                                p_loct_sfct_config->crit_accel_threshold_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"final_brk_no_trpz_offst_time_ms\"", 31 + 2,
                               p_loct_sfct_config->final_brk_no_trpz_offst_time_ms );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"trg_brk_bp_ddist_m\"", 18 + 2,
                                    &p_loct_sfct_config->trg_brk_bp_ddist_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"recov_accel_cutin_trpz_cmpss\"", 28 + 2,
                              p_loct_sfct_config->recov_accel_cutin_trpz_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rel_time_to_ddist_10th_s\"", 24 + 2,
                              p_loct_sfct_config->rel_time_to_ddist_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"fast_trg_proibit_time_10th_s\"", 28 + 2,
                              p_loct_sfct_config->fast_trg_proibit_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_accel_fast_trg_cmpss\"", 24 + 2,
                              p_loct_sfct_config->min_accel_fast_trg_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hold_fast_trg_time_10th_s\"", 25 + 2,
                              p_loct_sfct_config->hold_fast_trg_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hold_lost_time_10th_s\"", 21 + 2,
                              p_loct_sfct_config->hold_lost_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trg_brking_activ_time_10th_s\"", 28 + 2,
                              p_loct_sfct_config->trg_brking_activ_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trg_brking_release_time_10th_s\"", 30 + 2,
                              p_loct_sfct_config->trg_brking_release_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"accel_threshold_10th_mpss\"", 25 + 2,
                               p_loct_sfct_config->accel_threshold_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"des_dist_on_trg_v_ratio\"", 23 + 2,
                              p_loct_sfct_config->des_dist_on_trg_v_ratio );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"k_scale_min_dist_100th\"", 22 + 2,
                              p_loct_sfct_config->k_scale_min_dist_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"min_dist_safety_10th\"", 20 + 2,
                               p_loct_sfct_config->min_dist_safety_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crit_timegap_s\"", 14 + 2,
                              p_loct_sfct_config->crit_timegap_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fast_mb_cutin_lim_100th_mpss\"", 28 + 2,
                                   &p_loct_sfct_config->fast_mb_cutin_lim_100th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fast_mb_cutin_lim_bp_100th_mpss\"", 31 + 2,
                                   &p_loct_sfct_config->fast_mb_cutin_lim_bp_100th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_brk_no_trpz_100th\"", 22 + 2,
                              p_loct_sfct_config->jerk_brk_no_trpz_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"final_brk_stonger_no_trpz_flg\"", 29 + 2,
                              p_loct_sfct_config->final_brk_stonger_no_trpz_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_accel_min_dist_US_flg\"", 26 + 2,
                              p_loct_sfct_config->enbl_accel_min_dist_US_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_active_stopped_flg\"", 23 + 2,
                              p_loct_sfct_config->enbl_active_stopped_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_brk_limit_in_cutin\"", 23 + 2,
                              p_loct_sfct_config->enbl_brk_limit_in_cutin );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_ebrk_stop_Notrpz_flg\"", 25 + 2,
                              p_loct_sfct_config->enbl_ebrk_stop_Notrpz_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_trgt_is_brking_flg\"", 23 + 2,
                              p_loct_sfct_config->enbl_trgt_is_brking_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hold_lost_activ_flg\"", 19 + 2,
                              p_loct_sfct_config->hold_lost_activ_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hold_fast_trg_activ_flg\"", 23 + 2,
                              p_loct_sfct_config->hold_fast_trg_activ_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"spd_stabil_lw_age_accel_th_cmpss\"", 32 + 2,
                              p_loct_sfct_config->spd_stabil_lw_age_accel_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"spd_stabil_lost_accel_th_cmpss\"", 30 + 2,
                              p_loct_sfct_config->spd_stabil_lost_accel_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_low_age_spd_stabil_m\"", 29 + 2,
                              p_loct_sfct_config->min_dist_low_age_spd_stabil_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_age_hgh_spd_tg_for_dd_10th_s\"", 32 + 2,
                              p_loct_sfct_config->low_age_hgh_spd_tg_for_dd_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_shared_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_shared_config_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct LOCT_shared_config_S* p_loct_shared_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"accel_max_cmpss\"", 15 + 2,
                               p_loct_shared_config->accel_max_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"accel_min_cmpss\"", 15 + 2,
                                p_loct_shared_config->accel_min_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_max_m\"", 10 + 2,
                              p_loct_shared_config->dist_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"vel_max_mps\"", 11 + 2,
                              p_loct_shared_config->vel_max_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"ebrake_cmpss\"", 12 + 2,
                               p_loct_shared_config->ebrake_cmpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trfl_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trfl_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_trfl_config_S* p_loct_trfl_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"min_cntrljerk_100th_mpss\"", 24 + 2,
                                    &p_loct_trfl_config->min_cntrljerk_100th_mpss[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"req_accel_appr_th_cmpss\"", 23 + 2,
                                p_loct_trfl_config->req_accel_appr_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"jerk_CC_long_trans_bp_cmpss\"", 27 + 2,
                                     &p_loct_trfl_config->jerk_CC_long_trans_bp_cmpss[0],
                                     3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"delta_v_CC_th_cmps\"", 18 + 2,
                                p_loct_trfl_config->delta_v_CC_th_cmps );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"jerk_trg_accel_bp_cmps\"", 22 + 2,
                                    &p_loct_trfl_config->jerk_trg_accel_bp_cmps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ego_v_min_cntrl_jerk_kph_bp\"", 27 + 2,
                                   &p_loct_trfl_config->ego_v_min_cntrl_jerk_kph_bp[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_neg_dec_dyn_stat_bp_m\"", 26 + 2,
                                   &p_loct_trfl_config->jerk_neg_dec_dyn_stat_bp_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_neg_dec_dyn_stat_LUT_100th\"", 31 + 2,
                                    &p_loct_trfl_config->jerk_neg_dec_dyn_stat_LUT_100th[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_pos_acc_trg_accl_LUT_100th\"", 31 + 2,
                                    &p_loct_trfl_config->jerk_pos_acc_trg_accl_LUT_100th[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_pos_acc_tgacl_utp_LUT_100th\"", 32 + 2,
                                    &p_loct_trfl_config->jerk_pos_acc_tgacl_utp_LUT_100th[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_pos_dec_CC_long_trns_LUT_100th\"", 35 + 2,
                                    &p_loct_trfl_config->jerk_pos_dec_CC_long_trns_LUT_100th[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_pos_dec_trg_accel_LUT_100th\"", 32 + 2,
                                    &p_loct_trfl_config->jerk_pos_dec_trg_accel_LUT_100th[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"jerk_pos_dec_tgacl_utp_LUT_100th\"", 32 + 2,
                                    &p_loct_trfl_config->jerk_pos_dec_tgacl_utp_LUT_100th[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"delta_dist_jerk_factor_bp\"", 25 + 2,
                                   &p_loct_trfl_config->delta_dist_jerk_factor_bp[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"delta_dist_jerk_factor_10th\"", 27 + 2,
                                   &p_loct_trfl_config->delta_dist_jerk_factor_10th[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cutout_release_time_10th_s\"", 26 + 2,
                              p_loct_trfl_config->cutout_release_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"delta_dist_appr_th_m\"", 20 + 2,
                              p_loct_trfl_config->delta_dist_appr_th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elc_release_time_10th_s\"", 23 + 2,
                              p_loct_trfl_config->elc_release_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_min_cntrljerk_flg\"", 22 + 2,
                              p_loct_trfl_config->enbl_min_cntrljerk_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_multi_tap_jerk_CC\"", 22 + 2,
                              p_loct_trfl_config->enbl_multi_tap_jerk_CC );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"filt_accel_req_100th_s\"", 22 + 2,
                              p_loct_trfl_config->filt_accel_req_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"filt_dtrgtv_coef_100th\"", 22 + 2,
                              p_loct_trfl_config->filt_dtrgtv_coef_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_activ_stop\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_acc_activ_stop );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_apprch_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_neg_acc_apprch_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_CC_100th\"", 21 + 2,
                               p_loct_trfl_config->jerk_neg_acc_CC_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_CC_long_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_neg_acc_CC_long_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_crit_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_acc_crit_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_CC_shrt_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_neg_acc_CC_shrt_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_crit_utp_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_neg_acc_crit_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_curve_100th\"", 24 + 2,
                               p_loct_trfl_config->jerk_neg_acc_curve_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_cutout_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_neg_acc_cutout_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_dyn_stat_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_neg_acc_dyn_stat_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_elc_100th\"", 22 + 2,
                               p_loct_trfl_config->jerk_neg_acc_elc_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_fast_trg_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_neg_acc_fast_trg_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_low_age_100th\"", 26 + 2,
                               p_loct_trfl_config->jerk_neg_acc_low_age_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_low_speed_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_neg_acc_low_speed_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_slow_decel_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_neg_acc_slow_decel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_slow_decl_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_neg_acc_slow_decl_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_stdy_state_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_neg_acc_stdy_state_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_to_ebrk_100th\"", 26 + 2,
                               p_loct_trfl_config->jerk_neg_acc_to_ebrk_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_trg_accel_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_neg_acc_trg_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_trg_accel_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_neg_acc_trg_accel_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_acc_lost_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_acc_lost_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_activ_stop\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_dec_activ_stop );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_apprch_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_neg_dec_apprch_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_CC_100th\"", 21 + 2,
                               p_loct_trfl_config->jerk_neg_dec_CC_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_CC_long_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_neg_dec_CC_long_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_CC_shrt_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_neg_dec_CC_shrt_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_crit_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_dec_crit_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_crit_utp_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_neg_dec_crit_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_curve_100th\"", 24 + 2,
                               p_loct_trfl_config->jerk_neg_dec_curve_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_cutout_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_neg_dec_cutout_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_elc_100th\"", 22 + 2,
                               p_loct_trfl_config->jerk_neg_dec_elc_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_fast_trg_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_neg_dec_fast_trg_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_low_age_100th\"", 26 + 2,
                               p_loct_trfl_config->jerk_neg_dec_low_age_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_low_speed_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_neg_dec_low_speed_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_slow_decel_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_neg_dec_slow_decel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_slow_decl_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_neg_dec_slow_decl_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_stdy_state_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_neg_dec_stdy_state_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_trg_accel_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_neg_dec_trg_accel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_trg_accel_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_neg_dec_trg_accel_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_neg_dec_lost_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_neg_dec_lost_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_activ_stop\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_acc_activ_stop );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_apprch_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_pos_acc_apprch_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_CC_100th\"", 21 + 2,
                               p_loct_trfl_config->jerk_pos_acc_CC_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_CC_long_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_pos_acc_CC_long_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_CC_shrt_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_pos_acc_CC_shrt_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_crit_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_acc_crit_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_crit_utp_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_acc_crit_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_curve_100th\"", 24 + 2,
                               p_loct_trfl_config->jerk_pos_acc_curve_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_cutout_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_pos_acc_cutout_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_dyn_stat_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_acc_dyn_stat_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_elc_100th\"", 22 + 2,
                               p_loct_trfl_config->jerk_pos_acc_elc_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_fast_trg_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_acc_fast_trg_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_low_age_100th\"", 26 + 2,
                               p_loct_trfl_config->jerk_pos_acc_low_age_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_low_speed_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_pos_acc_low_speed_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_slow_decel_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_pos_acc_slow_decel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_slow_decl_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_pos_acc_slow_decl_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_stdy_state_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_pos_acc_stdy_state_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_lost_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_acc_lost_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_activ_stop\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_dec_activ_stop );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_apprch_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_pos_dec_apprch_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_CC_100th\"", 21 + 2,
                               p_loct_trfl_config->jerk_pos_dec_CC_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_CC_shrt_trns_100th\"", 31 + 2,
                               p_loct_trfl_config->jerk_pos_dec_CC_shrt_trns_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_crit_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_dec_crit_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_crit_utp_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_dec_crit_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_curve_100th\"", 24 + 2,
                               p_loct_trfl_config->jerk_pos_dec_curve_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_cutout_100th\"", 25 + 2,
                               p_loct_trfl_config->jerk_pos_dec_cutout_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rel_v_low_speed_th_mps\"", 22 + 2,
                              p_loct_trfl_config->rel_v_low_speed_th_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_dyn_stat_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_dec_dyn_stat_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_elc_100th\"", 22 + 2,
                               p_loct_trfl_config->jerk_pos_dec_elc_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_fast_trg_100th\"", 27 + 2,
                               p_loct_trfl_config->jerk_pos_dec_fast_trg_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_low_age_100th\"", 26 + 2,
                               p_loct_trfl_config->jerk_pos_dec_low_age_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_low_speed_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_pos_dec_low_speed_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_slow_decel_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_pos_dec_slow_decel_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_slow_decl_utp_100th\"", 32 + 2,
                               p_loct_trfl_config->jerk_pos_dec_slow_decl_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"apply_jerk_from_sstill_th_mps\"", 29 + 2,
                               p_loct_trfl_config->apply_jerk_from_sstill_th_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_stdy_state_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_pos_dec_stdy_state_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_pos_dec_time_10th_s\"", 24 + 2,
                              p_loct_trfl_config->jerk_pos_dec_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_pos_dec_time_flg\"", 21 + 2,
                              p_loct_trfl_config->jerk_pos_dec_time_flg );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_lost_100th\"", 23 + 2,
                               p_loct_trfl_config->jerk_pos_dec_lost_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_trpz_to_pd_100th\"", 29 + 2,
                               p_loct_trfl_config->jerk_pos_dec_trpz_to_pd_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"margin_v_st_jerk_eng_brk_mps\"", 28 + 2,
                              p_loct_trfl_config->margin_v_st_jerk_eng_brk_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_release_strong_jerk_100th_s\"", 29 + 2,
                              p_loct_trfl_config->t_release_strong_jerk_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"decel_th_crv_deact_rel_10th_mpss\"", 32 + 2,
                              p_loct_trfl_config->decel_th_crv_deact_rel_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"utp_dist_deselect_10th_m\"", 24 + 2,
                              p_loct_trfl_config->utp_dist_deselect_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_dec_after_utp_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_pos_dec_after_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"jerk_pos_acc_after_utp_100th\"", 28 + 2,
                               p_loct_trfl_config->jerk_pos_acc_after_utp_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"spd_offset_crv_brk_flg_10th_kph\"", 31 + 2,
                              p_loct_trfl_config->spd_offset_crv_brk_flg_10th_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trapezoid_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trapezoid_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct LOCT_trapezoid_S* p_loct_trapezoid )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"factor_ff_j_brk_to_a_lim\"", 24 + 2,
                                    &p_loct_trapezoid->factor_ff_j_brk_to_a_lim[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_brk_init\"", 10 + 2,
                               p_loct_trapezoid->j_brk_init );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_rel_init\"", 10 + 2,
                               p_loct_trapezoid->j_rel_init );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_brk_init_ss\"", 13 + 2,
                               p_loct_trapezoid->j_brk_init_ss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_rel_init_ss\"", 13 + 2,
                               p_loct_trapezoid->j_rel_init_ss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_rel_max\"", 9 + 2,
                               p_loct_trapezoid->j_rel_max );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_double_rel\"", 12 + 2,
                               p_loct_trapezoid->j_double_rel );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"j_fast_release_stopping\"", 23 + 2,
                               p_loct_trapezoid->j_fast_release_stopping );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"a_init_ss\"", 9 + 2,
                               p_loct_trapezoid->a_init_ss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"a_max\"", 5 + 2,
                               p_loct_trapezoid->a_max );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"t_stop\"", 6 + 2,
                               p_loct_trapezoid->t_stop );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"a_stop\"", 6 + 2,
                               p_loct_trapezoid->a_stop );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ratio_j_brk_to_a_lim\"", 20 + 2,
                               p_loct_trapezoid->ratio_j_brk_to_a_lim );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ratio_j_rel_to_a_lim\"", 20 + 2,
                               p_loct_trapezoid->ratio_j_rel_to_a_lim );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ratio_j_rel_to_a_lim_ss\"", 23 + 2,
                               p_loct_trapezoid->ratio_j_rel_to_a_lim_ss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"factor_j_brk_for_cutin\"", 22 + 2,
                               p_loct_trapezoid->factor_j_brk_for_cutin );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"t_system_delay\"", 14 + 2,
                               p_loct_trapezoid->t_system_delay );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"accel_ref_jerk_to_ebrk_cutin\"", 28 + 2,
                               p_loct_trapezoid->accel_ref_jerk_to_ebrk_cutin );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"accel_ref_jerk_to_ebrk\"", 22 + 2,
                               p_loct_trapezoid->accel_ref_jerk_to_ebrk );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"bp_ff_req_j_brk_to_a_lim_cmpss\"", 30 + 2,
                                     &p_loct_trapezoid->bp_ff_req_j_brk_to_a_lim_cmpss[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"a_stop_max_a_lim_perc\"", 21 + 2,
                              p_loct_trapezoid->a_stop_max_a_lim_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ideal_approach_dist_pred\"", 28 + 2,
                              p_loct_trapezoid->min_ideal_approach_dist_pred );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"apprch_search_gain_factor_100th\"", 31 + 2,
                              p_loct_trapezoid->apprch_search_gain_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"apprch_search_gain_limit_100th\"", 30 + 2,
                              p_loct_trapezoid->apprch_search_gain_limit_100th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_activation_logic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_activation_logic_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LOCT_activation_logic_S* p_loct_activation_logic )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"rel_target_speed_low_thres\"", 26 + 2,
                               p_loct_activation_logic->rel_target_speed_low_thres );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"rel_target_speed_hig_thres\"", 26 + 2,
                                    &p_loct_activation_logic->rel_target_speed_hig_thres[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"steps_standstill\"", 16 + 2,
                                    &p_loct_activation_logic->steps_standstill[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"vel_bp_standstill\"", 17 + 2,
                                    &p_loct_activation_logic->vel_bp_standstill[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_target_accel_mpss\"", 21 + 2,
                                    &p_loct_activation_logic->max_target_accel_mpss[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_target_accel_bp_mps\"", 23 + 2,
                                    &p_loct_activation_logic->max_target_accel_bp_mps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"target_accel_filter_coeff\"", 25 + 2,
                                    &p_loct_activation_logic->target_accel_filter_coeff[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"target_accel_hyst_mpss\"", 22 + 2,
                               p_loct_activation_logic->target_accel_hyst_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"stop_distance_hyst_s\"", 20 + 2,
                               p_loct_activation_logic->stop_distance_hyst_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_delta_distance_approaching\"", 30 + 2,
                               p_loct_activation_logic->min_delta_distance_approaching );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_delta_distance_cutin\"", 24 + 2,
                               p_loct_activation_logic->min_delta_distance_cutin );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_v_activ_mps\"", 15 + 2,
                               p_loct_activation_logic->min_v_activ_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_crt_trg_dec_appr_mpss\"", 26 + 2,
                               p_loct_activation_logic->trpz_crt_trg_dec_appr_mpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"target_speed_low_thres_mps\"", 26 + 2,
                                    &p_loct_activation_logic->target_speed_low_thres_mps[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_new_trg_spd_trpz_activ_cmps\"", 31 + 2,
                                p_loct_activation_logic->min_new_trg_spd_trpz_activ_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pd_accel_req_deact_stop_th_cmpss\"", 32 + 2,
                                p_loct_activation_logic->pd_accel_req_deact_stop_th_cmpss );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"target_speed_bp_dist_m\"", 22 + 2,
                                   &p_loct_activation_logic->target_speed_bp_dist_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_pd_for_apprch_decel_trgt\"", 29 + 2,
                              p_loct_activation_logic->enbl_pd_for_apprch_decel_trgt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_to_dd_switch_to_pd\"", 22 + 2,
                              p_loct_activation_logic->ttc_to_dd_switch_to_pd );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trgaccl_nobrklght_swthtopd_10th\"", 31 + 2,
                              p_loct_activation_logic->trgaccl_nobrklght_swthtopd_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trgaccl_wbrklght_swthtopd_10th\"", 30 + 2,
                              p_loct_activation_logic->trgaccl_wbrklght_swthtopd_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accel_req_error_th_10th_mpss\"", 28 + 2,
                              p_loct_activation_logic->accel_req_error_th_10th_mpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_desired_stop_dist_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_desired_stop_dist_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LOCT_desired_stop_dist_S* p_loct_desired_stop_dist )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"vel_thres_trgt_stop_dist_calc\"", 29 + 2,
                               p_loct_desired_stop_dist->vel_thres_trgt_stop_dist_calc );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"target_accel_filter_coeff\"", 25 + 2,
                                    &p_loct_desired_stop_dist->target_accel_filter_coeff[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"uestim_trgt_travel_dist\"", 23 + 2,
                               p_loct_desired_stop_dist->uestim_trgt_travel_dist );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_trgt_min_decel\"", 19 + 2,
                               p_loct_desired_stop_dist->trpz_trgt_min_decel );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_overshoot_approach_time_s\"", 29 + 2,
                               p_loct_desired_stop_dist->max_overshoot_approach_time_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ideal_approach_dist_bp\"", 22 + 2,
                                   &p_loct_desired_stop_dist->ideal_approach_dist_bp[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"ideal_approach_dist_offset_10th\"", 31 + 2,
                                   &p_loct_desired_stop_dist->ideal_approach_dist_offset_10th[0],
                                   3 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_tuning_factors_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_tuning_factors_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct LOCT_tuning_factors_S* p_loct_tuning_factors )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_d1\"", 4 + 2,
                               p_loct_tuning_factors->f_d1 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_d2\"", 4 + 2,
                               p_loct_tuning_factors->f_d2 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_d3\"", 4 + 2,
                               p_loct_tuning_factors->f_d3 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_d4\"", 4 + 2,
                               p_loct_tuning_factors->f_d4 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_d_total\"", 9 + 2,
                               p_loct_tuning_factors->f_d_total );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"f_t_stop\"", 8 + 2,
                               p_loct_tuning_factors->f_t_stop );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"stop_dist_offset\"", 16 + 2,
                               p_loct_tuning_factors->stop_dist_offset );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"additional_dist_for_cutin_10th_m\"", 32 + 2,
                               p_loct_tuning_factors->additional_dist_for_cutin_10th_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dive_in_control_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_dive_in_control_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct LOCT_dive_in_control_S* p_loct_dive_in_control )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"overshoot_decay_per_cycle\"", 25 + 2,
                               p_loct_dive_in_control->overshoot_decay_per_cycle );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steady_mode_transition_delta_a_mpss\"", 35 + 2,
                               p_loct_dive_in_control->steady_mode_transition_delta_a_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steady_mode_transition_a_lim_updt_low\"", 37 + 2,
                               p_loct_dive_in_control->steady_mode_transition_a_lim_updt_low );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steady_mode_transition_a_lim_updt_hig\"", 37 + 2,
                               p_loct_dive_in_control->steady_mode_transition_a_lim_updt_hig );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steady_mode_dist_upd_factor\"", 27 + 2,
                               p_loct_dive_in_control->steady_mode_dist_upd_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"steady_mode_a_lim_upd_factor\"", 28 + 2,
                               p_loct_dive_in_control->steady_mode_a_lim_upd_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"normal_mode_dist_upd_factor\"", 27 + 2,
                               p_loct_dive_in_control->normal_mode_dist_upd_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"normal_mode_a_lim_upd_factor\"", 28 + 2,
                               p_loct_dive_in_control->normal_mode_a_lim_upd_factor );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"reasonable_dive_pcnt\"", 20 + 2,
                                    &p_loct_dive_in_control->reasonable_dive_pcnt[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"reasonable_dive_decel\"", 21 + 2,
                                    &p_loct_dive_in_control->reasonable_dive_decel[0],
                                    2 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_generic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trpz_generic_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOCT_trpz_generic_S* p_loct_trpz_generic )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trgt_accel_rising_lim\"", 21 + 2,
                                    &p_loct_trpz_generic->trgt_accel_rising_lim[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trpz_apred_tim_apr_bp_mps\"", 25 + 2,
                                    &p_loct_trpz_generic->trpz_apred_tim_apr_bp_mps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_apred_pos_sat_mps\"", 22 + 2,
                               p_loct_trpz_generic->trpz_apred_pos_sat_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_a_max_cutin\"", 16 + 2,
                               p_loct_trpz_generic->trpz_a_max_cutin );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_apred_neg_sat_mps\"", 22 + 2,
                               p_loct_trpz_generic->trpz_apred_neg_sat_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"perc_max_ushoot_short\"", 21 + 2,
                               p_loct_trpz_generic->perc_max_ushoot_short );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_ushoot_approach_m\"", 21 + 2,
                               p_loct_trpz_generic->max_ushoot_approach_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trpz_j_rel_min\"", 14 + 2,
                               p_loct_trpz_generic->trpz_j_rel_min );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"rel_target_speed_deact_thres\"", 28 + 2,
                               p_loct_trpz_generic->rel_target_speed_deact_thres );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trpz_a_predict_time_appr\"", 24 + 2,
                                    &p_loct_trpz_generic->trpz_a_predict_time_appr[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trgt_accel_fallig_lim\"", 21 + 2,
                               p_loct_trpz_generic->trgt_accel_fallig_lim );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"perc_toll_est_stop_dist\"", 23 + 2,
                               p_loct_trpz_generic->perc_toll_est_stop_dist );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"bp_a_lim_j_brk_standstill_cmpss\"", 31 + 2,
                                     &p_loct_trpz_generic->bp_a_lim_j_brk_standstill_cmpss[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"trgt_accel_ris_lim_bp_mps\"", 25 + 2,
                                    &p_loct_trpz_generic->trgt_accel_ris_lim_bp_mps[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"trpz_j_brk_max_100th\"", 20 + 2,
                                   &p_loct_trpz_generic->trpz_j_brk_max_100th[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stop_a_lim_upd_factor_100th\"", 27 + 2,
                              p_loct_trpz_generic->stop_a_lim_upd_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stop_a_lim_upd_factor_lim_100th\"", 31 + 2,
                              p_loct_trpz_generic->stop_a_lim_upd_factor_lim_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"a_stop_upd_factor_high_1000th\"", 29 + 2,
                              p_loct_trpz_generic->a_stop_upd_factor_high_1000th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"a_stop_upd_factor_low_1000th\"", 28 + 2,
                              p_loct_trpz_generic->a_stop_upd_factor_low_1000th );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"bp_ego_spd_j_brk_standstill_mps\"", 31 + 2,
                                   &p_loct_trpz_generic->bp_ego_spd_j_brk_standstill_mps[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"j_brk_standstill_100th\"", 22 + 2,
                                   &p_loct_trpz_generic->j_brk_standstill_100th[0],
                                   12 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_negative_tolerance\"", 22 + 2,
                               p_loct_trpz_generic->max_negative_tolerance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"too_early_stop_th_10th_m\"", 24 + 2,
                              p_loct_trpz_generic->too_early_stop_th_10th_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_trpz_config_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct LOCT_trpz_config_S* p_loct_trpz_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"trapezoid\"", 9 + 2);

    JSON_EncLOCT_trapezoid_S( p, p_fill_info, FALSE,
                              &p_loct_trpz_config->trapezoid );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"activation_logic\"", 16 + 2);

    JSON_EncLOCT_activation_logic_S( p, p_fill_info, FALSE,
                                     &p_loct_trpz_config->activation_logic );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"desired_stop_dist\"", 17 + 2);

    JSON_EncLOCT_desired_stop_dist_S( p, p_fill_info, FALSE,
                                      &p_loct_trpz_config->desired_stop_dist );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"tuning_factors\"", 14 + 2);

    JSON_EncLOCT_tuning_factors_S( p, p_fill_info, FALSE,
                                   &p_loct_trpz_config->tuning_factors );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"dive_in_control\"", 15 + 2);

    JSON_EncLOCT_dive_in_control_S( p, p_fill_info, FALSE,
                                    &p_loct_trpz_config->dive_in_control );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_param\"", 9 + 2);

    JSON_EncLOCT_trpz_generic_S( p, p_fill_info, FALSE,
                                 &p_loct_trpz_config->gen_param );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"toll_logic_activ\"", 16 + 2,
                              p_loct_trpz_config->toll_logic_activ );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_cfg_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void JSON_EncLOCT_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOCT_cfg_S* p_loct_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"acct\"", 4 + 2);

    JSON_EncLOCT_acct_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->acct );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"crct\"", 4 + 2);

    JSON_EncLOCT_crct_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->crct );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lsbg\"", 4 + 2);

    JSON_EncLOCT_lsbg_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->lsbg );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sfct\"", 4 + 2);

    JSON_EncLOCT_sfct_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->sfct );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shared\"", 6 + 2);

    JSON_EncLOCT_shared_config_S( p, p_fill_info, FALSE,
                                  &p_loct_cfg->shared );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"trfl\"", 4 + 2);

    JSON_EncLOCT_trfl_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->trfl );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"trpz\"", 4 + 2);

    JSON_EncLOCT_trpz_config_S( p, p_fill_info, FALSE,
                                &p_loct_cfg->trpz );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_set_speed_planning\"", 25 + 2,
                              p_loct_cfg->enable_set_speed_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_plan_on_target_veh\"", 25 + 2,
                              p_loct_cfg->enable_plan_on_target_veh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_stopping\"", 15 + 2,
                              p_loct_cfg->enable_stopping );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOTQ_cfg_S*/
#if (LOTQ_W_ENABLE == F_DAS_ON)
void JSON_EncLOTQ_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOTQ_cfg_S* p_lotq_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ctrl_brk_p_gain\"", 15 + 2,
                                    &p_lotq_cfg->ctrl_brk_p_gain[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ctrl_pwt_p_gain\"", 15 + 2,
                                    &p_lotq_cfg->ctrl_pwt_p_gain[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"ctrl_creep_p_gain\"", 17 + 2,
                                    &p_lotq_cfg->ctrl_creep_p_gain[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"iso_limit_spd_bp_cmps\"", 21 + 2,
                                    &p_lotq_cfg->iso_limit_spd_bp_cmps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"iso_acc_max_values_cmps2\"", 24 + 2,
                                    &p_lotq_cfg->iso_acc_max_values_cmps2[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"iso_dec_max_values_cmps2\"", 24 + 2,
                                    &p_lotq_cfg->iso_dec_max_values_cmps2[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"iso_dec_jerk_max_values_cmps3\"", 29 + 2,
                                    &p_lotq_cfg->iso_dec_jerk_max_values_cmps3[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stop_jerk_inc_cmps3\"", 19 + 2,
                                    &p_lotq_cfg->stop_jerk_inc_cmps3[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"stop_jerk_inc_dist_bp_cm\"", 24 + 2,
                                    &p_lotq_cfg->stop_jerk_inc_dist_bp_cm[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"brk_trq_scl_dec_fact_bp_cmps2\"", 29 + 2,
                                     &p_lotq_cfg->brk_trq_scl_dec_fact_bp_cmps2[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"pwt_trq_filt_time_ms\"", 20 + 2,
                               p_lotq_cfg->pwt_trq_filt_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_brk_int_time_ms\"", 20 + 2,
                               p_lotq_cfg->ctrl_brk_int_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_pwt_int_time_ms\"", 20 + 2,
                               p_lotq_cfg->ctrl_pwt_int_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_creep_int_time_ms\"", 22 + 2,
                               p_lotq_cfg->ctrl_creep_int_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_brk_actuation_time_ms\"", 26 + 2,
                               p_lotq_cfg->ctrl_brk_actuation_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_pwt_actuation_time_ms\"", 26 + 2,
                               p_lotq_cfg->ctrl_pwt_actuation_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_debounce_time_ms\"", 21 + 2,
                               p_lotq_cfg->ctrl_debounce_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_ffwd_forecast_time_ms\"", 26 + 2,
                               p_lotq_cfg->ctrl_ffwd_forecast_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ctrl_min_forecast_spd_cmps\"", 26 + 2,
                               p_lotq_cfg->ctrl_min_forecast_spd_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_integrator_trq_nm\"", 21 + 2,
                               p_lotq_cfg->max_integrator_trq_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_to_acc_iso_lim_ms\"", 22 + 2,
                               p_lotq_cfg->time_to_acc_iso_lim_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_from_acc_iso_lim_ms\"", 24 + 2,
                               p_lotq_cfg->time_from_acc_iso_lim_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_to_dec_iso_lim_ms\"", 22 + 2,
                               p_lotq_cfg->time_to_dec_iso_lim_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"time_from_dec_iso_lim_ms\"", 24 + 2,
                               p_lotq_cfg->time_from_dec_iso_lim_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"acc_from_speed_filt_time_ms\"", 27 + 2,
                               p_lotq_cfg->acc_from_speed_filt_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"jerk_from_acc_filt_time_ms\"", 26 + 2,
                               p_lotq_cfg->jerk_from_acc_filt_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drive_off_min_accel_cmps2\"", 25 + 2,
                               p_lotq_cfg->drive_off_min_accel_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drive_off_pwt_max_build_time_ms\"", 31 + 2,
                               p_lotq_cfg->drive_off_pwt_max_build_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drive_off_pwt_jerk_cmps3\"", 24 + 2,
                               p_lotq_cfg->drive_off_pwt_jerk_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drive_off_brk_jerk_cmps3\"", 24 + 2,
                               p_lotq_cfg->drive_off_brk_jerk_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drive_off_min_pwt_trq_nm\"", 24 + 2,
                               p_lotq_cfg->drive_off_min_pwt_trq_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"brk_jerk_rel_max_cmps3\"", 22 + 2,
                               p_lotq_cfg->brk_jerk_rel_max_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"brk_jerk_inc_max_cmps3\"", 22 + 2,
                               p_lotq_cfg->brk_jerk_inc_max_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mix_jerk_rel_max_cmps3\"", 22 + 2,
                               p_lotq_cfg->mix_jerk_rel_max_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mix_jerk_inc_max_cmps3\"", 22 + 2,
                               p_lotq_cfg->mix_jerk_inc_max_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"mix_max_pwt_trq_req_nm\"", 22 + 2,
                                p_lotq_cfg->mix_max_pwt_trq_req_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mix_pwt_jerk_max_cmps\"", 21 + 2,
                               p_lotq_cfg->mix_pwt_jerk_max_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"comb_ctrl_uphill_trq_thrh_nm\"", 28 + 2,
                               p_lotq_cfg->comb_ctrl_uphill_trq_thrh_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"comb_ctrl_brk_trq_thrh_nm\"", 25 + 2,
                               p_lotq_cfg->comb_ctrl_brk_trq_thrh_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"pwt_jerk_max_cmps3\"", 18 + 2,
                               p_lotq_cfg->pwt_jerk_max_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_pwt_trq_req_dev_nm\"", 22 + 2,
                               p_lotq_cfg->max_pwt_trq_req_dev_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stopping_time_ms\"", 16 + 2,
                               p_lotq_cfg->stopping_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stopping_decel_cmps2\"", 20 + 2,
                               p_lotq_cfg->stopping_decel_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_jerk_rel_cmps3\"", 19 + 2,
                               p_lotq_cfg->stop_jerk_rel_cmps3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_brk_grad_trq_build_time_ms\"", 31 + 2,
                               p_lotq_cfg->stop_brk_grad_trq_build_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_pwt_trq_inc_rate_nm_s\"", 26 + 2,
                               p_lotq_cfg->stop_pwt_trq_inc_rate_nm_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"prefill_brk_accel_thrh_cmps2\"", 28 + 2,
                               p_lotq_cfg->prefill_brk_accel_thrh_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"maint_brk_grad_trq_build_time_ms\"", 32 + 2,
                               p_lotq_cfg->maint_brk_grad_trq_build_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"maint_brk_min_time_ms\"", 21 + 2,
                               p_lotq_cfg->maint_brk_min_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"maint_brk_min_trq_rate_nmps\"", 27 + 2,
                               p_lotq_cfg->maint_brk_min_trq_rate_nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"maint_brk_torque_offset_nm\"", 26 + 2,
                               p_lotq_cfg->maint_brk_torque_offset_nm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"pwt_min_ctrl_trq_nm\"", 19 + 2,
                                p_lotq_cfg->pwt_min_ctrl_trq_nm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"brake_creep_exit_thrh_nm\"", 24 + 2,
                                p_lotq_cfg->brake_creep_exit_thrh_nm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"brk_trq_scl_spd_fact_lut_100th\"", 30 + 2,
                                   &p_lotq_cfg->brk_trq_scl_spd_fact_lut_100th[0],
                                   10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"pwt_trq_scl_spd_fact_lut_100th\"", 30 + 2,
                                   &p_lotq_cfg->pwt_trq_scl_spd_fact_lut_100th[0],
                                   10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"brk_trq_scl_dec_fact_lut_100th\"", 30 + 2,
                                   &p_lotq_cfg->brk_trq_scl_dec_fact_lut_100th[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accel_req_derive_coeff_rad_s\"", 28 + 2,
                              p_lotq_cfg->accel_req_derive_coeff_rad_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_deadzone_nm\"", 17 + 2,
                              p_lotq_cfg->brake_deadzone_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_resolution_nm\"", 19 + 2,
                              p_lotq_cfg->brake_resolution_nm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pwt_deadzone_cmps2\"", 18 + 2,
                              p_lotq_cfg->pwt_deadzone_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"creep_trq_scl_factor_100th\"", 26 + 2,
                              p_lotq_cfg->creep_trq_scl_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ctrl_ffwd_rampd_thrh_acc_cmps2\"", 30 + 2,
                              p_lotq_cfg->ctrl_ffwd_rampd_thrh_acc_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"iso_safety_margin_perc\"", 22 + 2,
                              p_lotq_cfg->iso_safety_margin_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_creeping_ctrl\"", 20 + 2,
                              p_lotq_cfg->enable_creeping_ctrl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"consider_pwt_trq_du_brk\"", 23 + 2,
                              p_lotq_cfg->consider_pwt_trq_du_brk );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ctrl_brk_creep_mode\"", 19 + 2,
                              p_lotq_cfg->ctrl_brk_creep_mode );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTQ_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_crossing_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_crossing_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOTR_crossing_cfg_S* p_lotr_crossing_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"roi_max_x_dist_cm\"", 17 + 2,
                               p_lotr_crossing_cfg->roi_max_x_dist_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"roi_lut_ego_speed_kph\"", 21 + 2,
                                     &p_lotr_crossing_cfg->roi_lut_ego_speed_kph[0],
                                     3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"roi_lut_max_dist_cm\"", 19 + 2,
                                     &p_lotr_crossing_cfg->roi_lut_max_dist_cm[0],
                                     3 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_lock_on_off_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_lock_on_off_range_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct LOTR_lock_on_off_range_S* p_lotr_lock_on_off_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_speeds_cmps\"", 15 + 2,
                                     &p_lotr_lock_on_off_range->ego_speeds_cmps[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"internal_lock_on_ranges_cm\"", 26 + 2,
                                     &p_lotr_lock_on_off_range->internal_lock_on_ranges_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_off_offset_cm\"", 18 + 2,
                                     &p_lotr_lock_on_off_range->lock_off_offset_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"slower_obj_ahead_range_cm\"", 25 + 2,
                                     &p_lotr_lock_on_off_range->slower_obj_ahead_range_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"adp_relative_speed_cmps\"", 23 + 2,
                                     &p_lotr_lock_on_off_range->adp_relative_speed_cmps[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"adp_lock_on_ranges_cm\"", 21 + 2,
                                     &p_lotr_lock_on_off_range->adp_lock_on_ranges_cm[0],
                                     25 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ego_path_conf_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_ego_path_conf_range_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct LOTR_ego_path_conf_range_S* p_lotr_ego_path_conf_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"steering_wheel_angle_deg\"", 24 + 2,
                                    &p_lotr_ego_path_conf_range->steering_wheel_angle_deg[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"range_m\"", 7 + 2,
                                    &p_lotr_ego_path_conf_range->range_m[0],
                                    4 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sncipv_lock_on_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_sncipv_lock_on_range_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_sncipv_lock_on_range_S* p_lotr_sncipv_lock_on_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"ego_velocity_long_mps\"", 21 + 2,
                                    &p_lotr_sncipv_lock_on_range->ego_velocity_long_mps[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_on_range_cm\"", 16 + 2,
                                     &p_lotr_sncipv_lock_on_range->lock_on_range_cm[0],
                                     8 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_sncipv_obj_config_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_path_sncipv_obj_config_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct LOTR_path_sncipv_obj_config_S* p_lotr_path_sncipv_obj_config )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"sncipv_lo_range_lut\"", 19 + 2);

    JSON_EncLOTR_sncipv_lock_on_range_S( p, p_fill_info, FALSE,
                                         &p_lotr_path_sncipv_obj_config->sncipv_lo_range_lut );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu32( p, p_fill_info, member_id, 
                               "\"min_str8t_driving_time_ms\"", 25 + 2,
                               p_lotr_path_sncipv_obj_config->min_str8t_driving_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_yaw_rate_degps\"", 18 + 2,
                               p_lotr_path_sncipv_obj_config->max_yaw_rate_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_velocity_lat_mps\"", 20 + 2,
                               p_lotr_path_sncipv_obj_config->max_velocity_lat_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_velocity_long_mps\"", 21 + 2,
                               p_lotr_path_sncipv_obj_config->min_velocity_long_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_velocity_long_mps\"", 21 + 2,
                               p_lotr_path_sncipv_obj_config->max_velocity_long_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_object_age_ms\"", 17 + 2,
                               p_lotr_path_sncipv_obj_config->min_object_age_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"roi_extend_distance_cm\"", 22 + 2,
                               p_lotr_path_sncipv_obj_config->roi_extend_distance_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"roi_y_limit_cm\"", 14 + 2,
                               p_lotr_path_sncipv_obj_config->roi_y_limit_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_based_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_radius_based_range_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LOTR_radius_based_range_S* p_lotr_radius_based_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"radius_m\"", 8 + 2,
                                    &p_lotr_radius_based_range->radius_m[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"range_m\"", 7 + 2,
                                    &p_lotr_radius_based_range->range_m[0],
                                    3 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_reachability_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_reachability_range_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct LOTR_reachability_range_S* p_lotr_reachability_range )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"long_distance_range_m\"", 21 + 2,
                                    &p_lotr_reachability_range->long_distance_range_m[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"lat_margin_range_m\"", 18 + 2,
                                    &p_lotr_reachability_range->lat_margin_range_m[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"host_speed_range_kph\"", 20 + 2,
                                    &p_lotr_reachability_range->host_speed_range_kph[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_thresh_hyst_cm\"", 18 + 2,
                              p_lotr_reachability_range->lat_thresh_hyst_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_ahead_estimation_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_radius_ahead_estimation_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct LOTR_radius_ahead_estimation_S* p_lotr_radius_ahead_estimation )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_boundary_radius_m\"", 21 + 2,
                               p_lotr_radius_ahead_estimation->min_boundary_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_boundary_radius_m\"", 21 + 2,
                               p_lotr_radius_ahead_estimation->max_boundary_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"window_size\"", 11 + 2,
                               p_lotr_radius_ahead_estimation->window_size );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_target_in_safety_distance_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_target_in_safety_distance_S( u8 *p,
                                               struct SPOC_jsn_help_info_S* p_fill_info,
                                               const bool_T is_array_but_not_first_member,
                                               const struct LOTR_target_in_safety_distance_S* p_lotr_target_in_safety_distance )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"host_velocity_long_range_kmh\"", 28 + 2,
                                    &p_lotr_target_in_safety_distance->host_velocity_long_range_kmh[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trgt_ttc_in_range_s\"", 19 + 2,
                                    &p_lotr_target_in_safety_distance->trgt_ttc_in_range_s[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trgt_long_out_range_m\"", 21 + 2,
                                    &p_lotr_target_in_safety_distance->trgt_long_out_range_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trgt_lat_margin_in_range_m\"", 26 + 2,
                                    &p_lotr_target_in_safety_distance->trgt_lat_margin_in_range_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"trgt_lat_margin_out_range_m\"", 27 + 2,
                                    &p_lotr_target_in_safety_distance->trgt_lat_margin_out_range_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trgt_abs_lat_speed_in_mps\"", 25 + 2,
                               p_lotr_target_in_safety_distance->trgt_abs_lat_speed_in_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"trgt_abs_lat_speed_out_mps\"", 26 + 2,
                               p_lotr_target_in_safety_distance->trgt_abs_lat_speed_out_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bound_radius_threshold_in_m\"", 27 + 2,
                               p_lotr_target_in_safety_distance->bound_radius_threshold_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"bound_radius_threshold_out_m\"", 28 + 2,
                               p_lotr_target_in_safety_distance->bound_radius_threshold_out_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"close_trgt_long_in_m\"", 20 + 2,
                               p_lotr_target_in_safety_distance->close_trgt_long_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"close_trgt_long_out_m\"", 21 + 2,
                               p_lotr_target_in_safety_distance->close_trgt_long_out_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"tisd_long_distance_m\"", 20 + 2,
                                     &p_lotr_target_in_safety_distance->tisd_long_distance_m[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_lane_ovrlp_static_in_cm\"", 27 + 2,
                                     &p_lotr_target_in_safety_distance->ego_lane_ovrlp_static_in_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_lane_ovrlp_static_out_cm\"", 28 + 2,
                                     &p_lotr_target_in_safety_distance->ego_lane_ovrlp_static_out_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_lane_ovrlp_dynamic_in_cm\"", 28 + 2,
                                     &p_lotr_target_in_safety_distance->ego_lane_ovrlp_dynamic_in_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_lane_ovrlp_dynamic_out_cm\"", 29 + 2,
                                     &p_lotr_target_in_safety_distance->ego_lane_ovrlp_dynamic_out_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"meBB_distance_to_ego_lane_thrs_cm\"", 33 + 2,
                                p_lotr_target_in_safety_distance->meBB_distance_to_ego_lane_thrs_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_lane_wide_prcnt_thrs\"", 24 + 2,
                              p_lotr_target_in_safety_distance->ego_lane_wide_prcnt_thrs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_detect_end_far_thrs_m\"", 26 + 2,
                              p_lotr_target_in_safety_distance->lane_detect_end_far_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_on_virtual_lanes\"", 22 + 2,
                              p_lotr_target_in_safety_distance->allow_on_virtual_lanes );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_ME_BB\"", 9 + 2,
                              p_lotr_target_in_safety_distance->use_ME_BB );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"truck_ego_lane_ovrlp_dyn_in_cm\"", 30 + 2,
                                     &p_lotr_target_in_safety_distance->truck_ego_lane_ovrlp_dyn_in_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"truck_ego_lane_ovrlp_dyn_out_cm\"", 31 + 2,
                                     &p_lotr_target_in_safety_distance->truck_ego_lane_ovrlp_dyn_out_cm[0],
                                     5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_ncipv_static_obj_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_path_ncipv_static_obj_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct LOTR_path_ncipv_static_obj_S* p_lotr_path_ncipv_static_obj )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_lat_ovrlp_ego_prcnt\"", 23 + 2,
                              p_lotr_path_ncipv_static_obj->obj_lat_ovrlp_ego_prcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_rel_spd_kph_10th\"", 20 + 2,
                              p_lotr_path_ncipv_static_obj->obj_rel_spd_kph_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"basic_checks_cycles_counter\"", 27 + 2,
                              p_lotr_path_ncipv_static_obj->basic_checks_cycles_counter );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_atp_thrs_ddeg\"", 17 + 2,
                              p_lotr_path_ncipv_static_obj->obj_atp_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"incurve_host_yaw_thrs_degps\"", 27 + 2,
                              p_lotr_path_ncipv_static_obj->incurve_host_yaw_thrs_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"incurve_obj_min_long_pos_m\"", 26 + 2,
                              p_lotr_path_ncipv_static_obj->incurve_obj_min_long_pos_m );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_speed_lut_cmps\"", 18 + 2,
                                     &p_lotr_path_ncipv_static_obj->ego_speed_lut_cmps[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"obj_max_x_pos_lut_cm\"", 20 + 2,
                                     &p_lotr_path_ncipv_static_obj->obj_max_x_pos_lut_cm[0],
                                     4 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ghost_filter_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_ghost_filter_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct LOTR_ghost_filter_cfg_S* p_lotr_ghost_filter_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_obj_age_ms\"", 14 + 2,
                               p_lotr_ghost_filter_cfg->max_obj_age_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_obj_distance_cm\"", 19 + 2,
                               p_lotr_ghost_filter_cfg->max_obj_distance_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"far_ghost_obj_distance_cm_hyst\"", 30 + 2,
                               p_lotr_ghost_filter_cfg->far_ghost_obj_distance_cm_hyst );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"far_ghost_obj_distance_cm\"", 25 + 2,
                               p_lotr_ghost_filter_cfg->far_ghost_obj_distance_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dead_prob_rad_pcnt\"", 22 + 2,
                              p_lotr_ghost_filter_cfg->min_dead_prob_rad_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_yaw_rate_actv_degps\"", 23 + 2,
                              p_lotr_ghost_filter_cfg->min_yaw_rate_actv_degps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_time_actv_ghost_s\"", 21 + 2,
                              p_lotr_ghost_filter_cfg->max_time_actv_ghost_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"far_ghost_dead_prob_rad_pcnt_hyst\"", 33 + 2,
                              p_lotr_ghost_filter_cfg->far_ghost_dead_prob_rad_pcnt_hyst );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"far_ghost_dead_prob_rad_pcnt\"", 28 + 2,
                              p_lotr_ghost_filter_cfg->far_ghost_dead_prob_rad_pcnt );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_pedestrian_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_pedestrian_selection_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_pedestrian_selection_S* p_lotr_pedestrian_selection )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"path_conf_yaw_rate_lut_deps\"", 27 + 2,
                                    &p_lotr_pedestrian_selection->path_conf_yaw_rate_lut_deps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"path_conf_range_lut_m\"", 21 + 2,
                                    &p_lotr_pedestrian_selection->path_conf_range_lut_m[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"host_speed_lut_cmps\"", 19 + 2,
                                     &p_lotr_pedestrian_selection->host_speed_lut_cmps[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_on_lut_cm\"", 14 + 2,
                                     &p_lotr_pedestrian_selection->lock_on_lut_cm[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_off_lut_cm\"", 15 + 2,
                                     &p_lotr_pedestrian_selection->lock_off_lut_cm[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_left_boundary_radius_m\"", 26 + 2,
                               p_lotr_pedestrian_selection->min_left_boundary_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_right_boundary_radius_m\"", 27 + 2,
                               p_lotr_pedestrian_selection->min_right_boundary_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_obj_type_confidence_pcnt\"", 28 + 2,
                              p_lotr_pedestrian_selection->min_obj_type_confidence_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_distance_low_cm\"", 22 + 2,
                              p_lotr_pedestrian_selection->safety_distance_low_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_distance_high_cm\"", 23 + 2,
                              p_lotr_pedestrian_selection->safety_distance_high_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sobj_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_sobj_selection_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct LOTR_sobj_selection_S* p_lotr_sobj_selection )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"path_conf_yaw_rate_lut_degps\"", 28 + 2,
                                    &p_lotr_sobj_selection->path_conf_yaw_rate_lut_degps[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"path_conf_dist_lut_m\"", 20 + 2,
                                    &p_lotr_sobj_selection->path_conf_dist_lut_m[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_speed_lut_cmps\"", 18 + 2,
                                     &p_lotr_sobj_selection->ego_speed_lut_cmps[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_on_range_lut_cm\"", 20 + 2,
                                     &p_lotr_sobj_selection->lock_on_range_lut_cm[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_off_range_lut_cm\"", 21 + 2,
                                     &p_lotr_sobj_selection->lock_off_range_lut_cm[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_left_bound_radius_m\"", 23 + 2,
                               p_lotr_sobj_selection->min_left_bound_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_rght_bound_radius_m\"", 23 + 2,
                               p_lotr_sobj_selection->min_rght_bound_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_distance_low_cm\"", 22 + 2,
                              p_lotr_sobj_selection->safety_distance_low_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_distance_high_cm\"", 23 + 2,
                              p_lotr_sobj_selection->safety_distance_high_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_multi_trgt_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_multi_trgt_selection_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct LOTR_multi_trgt_selection_S* p_lotr_multi_trgt_selection )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_on_lut_cm\"", 14 + 2,
                                     &p_lotr_multi_trgt_selection->lock_on_lut_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"lock_off_lut_cm\"", 15 + 2,
                                     &p_lotr_multi_trgt_selection->lock_off_lut_cm[0],
                                     5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"ego_speed_lut_cmps\"", 18 + 2,
                                     &p_lotr_multi_trgt_selection->ego_speed_lut_cmps[0],
                                     5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_no_free_path_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_no_free_path_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct LOTR_no_free_path_S* p_lotr_no_free_path )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"swheel_ang_thrs_pblkr_hys_ddeg\"", 30 + 2,
                               p_lotr_no_free_path->swheel_ang_thrs_pblkr_hys_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_safety_thresh_cm\"", 20 + 2,
                              p_lotr_no_free_path->lat_safety_thresh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lat_offset_hyster_cm\"", 20 + 2,
                              p_lotr_no_free_path->lat_offset_hyster_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_no_free_path_ddeg\"", 21 + 2,
                              p_lotr_no_free_path->atp_no_free_path_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"long_distance_gap_thresh_m\"", 26 + 2,
                              p_lotr_no_free_path->long_distance_gap_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lateral_dist_cm\"", 15 + 2,
                              p_lotr_no_free_path->lateral_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lateral_dist_hyst_cm\"", 20 + 2,
                              p_lotr_no_free_path->lateral_dist_hyst_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"swheel_ang_thrs_pblkr_ddeg\"", 26 + 2,
                              p_lotr_no_free_path->swheel_ang_thrs_pblkr_ddeg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void JSON_EncLOTR_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct LOTR_cfg_S* p_lotr_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"crossing_target_cfg\"", 19 + 2);

    JSON_EncLOTR_crossing_cfg_S( p, p_fill_info, FALSE,
                                 &p_lotr_cfg->crossing_target_cfg );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lock_on_off_range\"", 17 + 2);

    JSON_EncLOTR_lock_on_off_range_S( p, p_fill_info, FALSE,
                                      &p_lotr_cfg->lock_on_off_range );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ego_path_conf_range\"", 19 + 2);

    JSON_EncLOTR_ego_path_conf_range_S( p, p_fill_info, FALSE,
                                        &p_lotr_cfg->ego_path_conf_range );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"path_sncipv_obj_config\"", 22 + 2);

    JSON_EncLOTR_path_sncipv_obj_config_S( p, p_fill_info, FALSE,
                                           &p_lotr_cfg->path_sncipv_obj_config );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"radius_based_range\"", 18 + 2);

    JSON_EncLOTR_radius_based_range_S( p, p_fill_info, FALSE,
                                       &p_lotr_cfg->radius_based_range );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"reachability_range\"", 18 + 2);

    JSON_EncLOTR_reachability_range_S( p, p_fill_info, FALSE,
                                       &p_lotr_cfg->reachability_range );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"radius_ahead_estimation\"", 23 + 2);

    JSON_EncLOTR_radius_ahead_estimation_S( p, p_fill_info, FALSE,
                                            &p_lotr_cfg->radius_ahead_estimation );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"target_in_safety_distance\"", 25 + 2);

    JSON_EncLOTR_target_in_safety_distance_S( p, p_fill_info, FALSE,
                                              &p_lotr_cfg->target_in_safety_distance );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"path_ncipv_static_obj\"", 21 + 2);

    JSON_EncLOTR_path_ncipv_static_obj_S( p, p_fill_info, FALSE,
                                          &p_lotr_cfg->path_ncipv_static_obj );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ghost_filter_config\"", 19 + 2);

    JSON_EncLOTR_ghost_filter_cfg_S( p, p_fill_info, FALSE,
                                     &p_lotr_cfg->ghost_filter_config );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pedestrian_selection\"", 20 + 2);

    JSON_EncLOTR_pedestrian_selection_S( p, p_fill_info, FALSE,
                                         &p_lotr_cfg->pedestrian_selection );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"stationary_obj_selection\"", 24 + 2);

    JSON_EncLOTR_sobj_selection_S( p, p_fill_info, FALSE,
                                   &p_lotr_cfg->stationary_obj_selection );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"multi_trgt_selection\"", 20 + 2);

    JSON_EncLOTR_multi_trgt_selection_S( p, p_fill_info, FALSE,
                                         &p_lotr_cfg->multi_trgt_selection );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"no_free_path_cfg\"", 16 + 2);

    JSON_EncLOTR_no_free_path_S( p, p_fill_info, FALSE,
                                 &p_lotr_cfg->no_free_path_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ttc_next_lane_target_min_s\"", 26 + 2,
                               p_lotr_cfg->ttc_next_lane_target_min_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"cipv_angle_small_tangent_thrs\"", 29 + 2,
                               p_lotr_cfg->cipv_angle_small_tangent_thrs );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"target_memory_duration_s\"", 24 + 2,
                               p_lotr_cfg->target_memory_duration_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"target_low_level_hld_duration_s\"", 31 + 2,
                               p_lotr_cfg->target_low_level_hld_duration_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"primary_trgt_prediction_time_s\"", 30 + 2,
                               p_lotr_cfg->primary_trgt_prediction_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_dist_arb_target_m\"", 21 + 2,
                               p_lotr_cfg->max_dist_arb_target_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_ttc_arb_target_s\"", 20 + 2,
                               p_lotr_cfg->max_ttc_arb_target_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist_cut_in_to_prim_min_m\"", 25 + 2,
                               p_lotr_cfg->dist_cut_in_to_prim_min_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"stop_obstr_chck_spd_mps\"", 23 + 2,
                               p_lotr_cfg->stop_obstr_chck_spd_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_rel_vel_slow_ob_ahead_kph\"", 29 + 2,
                               p_lotr_cfg->min_rel_vel_slow_ob_ahead_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"static_orient_filter_begin_rad\"", 30 + 2,
                               p_lotr_cfg->static_orient_filter_begin_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"static_orient_filter_end_rad\"", 28 + 2,
                               p_lotr_cfg->static_orient_filter_end_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_orientation_dynamic_rad\"", 27 + 2,
                               p_lotr_cfg->max_orientation_dynamic_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_speedv_dyn_no_orient_rad\"", 28 + 2,
                               p_lotr_cfg->max_speedv_dyn_no_orient_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_speedvector_dynamic_rad\"", 27 + 2,
                               p_lotr_cfg->max_speedvector_dynamic_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dynamic_orient_filter_end_rad\"", 29 + 2,
                               p_lotr_cfg->dynamic_orient_filter_end_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dynamic_orient_filter_begin_rad\"", 31 + 2,
                               p_lotr_cfg->dynamic_orient_filter_begin_rad );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_obj_age_for_lost_ms\"", 23 + 2,
                               p_lotr_cfg->min_obj_age_for_lost_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"atp_stnry_veh_max_dist_cm\"", 25 + 2,
                               p_lotr_cfg->atp_stnry_veh_max_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"radius_thrs_cipv_path_trgt_m\"", 28 + 2,
                               p_lotr_cfg->radius_thrs_cipv_path_trgt_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"no_lanes_close_target_dist_cm\"", 29 + 2,
                               p_lotr_cfg->no_lanes_close_target_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_faster_lane_lost\"", 23 + 2,
                              p_lotr_cfg->enable_faster_lane_lost );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_ttc_arbitration\"", 22 + 2,
                              p_lotr_cfg->enable_ttc_arbitration );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_existence_prob_thrs_pcnt\"", 28 + 2,
                              p_lotr_cfg->obj_existence_prob_thrs_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_bikes_min_thrs_ddeg\"", 23 + 2,
                              p_lotr_cfg->atp_bikes_min_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_bikes_max_thrs_ddeg\"", 23 + 2,
                              p_lotr_cfg->atp_bikes_max_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_vehicles_min_thrs_ddeg\"", 26 + 2,
                              p_lotr_cfg->atp_vehicles_min_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_vehicles_max_thrs_ddeg\"", 26 + 2,
                              p_lotr_cfg->atp_vehicles_max_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_pli_min_thrs_ddeg\"", 21 + 2,
                              p_lotr_cfg->atp_pli_min_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_pli_max_thrs_ddeg\"", 21 + 2,
                              p_lotr_cfg->atp_pli_max_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_driving_tube_safety_dist_cm\"", 31 + 2,
                              p_lotr_cfg->atp_driving_tube_safety_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_angle_threshold_tight_ddeg\"", 30 + 2,
                              p_lotr_cfg->atp_angle_threshold_tight_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_bikes_threshold_tight_ddeg\"", 30 + 2,
                              p_lotr_cfg->atp_bikes_threshold_tight_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"two_opp_static_obj_safety_dist\"", 30 + 2,
                              p_lotr_cfg->two_opp_static_obj_safety_dist );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"two_opp_static_max_long_dist\"", 28 + 2,
                              p_lotr_cfg->two_opp_static_max_long_dist );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lost_half_fov_angle_deg\"", 26 + 2,
                              p_lotr_cfg->is_lost_half_fov_angle_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_vel_diff_motorbike_cmps\"", 27 + 2,
                              p_lotr_cfg->max_vel_diff_motorbike_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sfty_dist_mb_prev_sel_cm\"", 24 + 2,
                              p_lotr_cfg->sfty_dist_mb_prev_sel_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"sfty_dist_mb_new_sel_cm\"", 23 + 2,
                              p_lotr_cfg->sfty_dist_mb_new_sel_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"acc_mode_enable\"", 15 + 2,
                              p_lotr_cfg->acc_mode_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"atp_no_lanes_close_target_angle_thrs_ddeg\"", 41 + 2,
                              p_lotr_cfg->atp_no_lanes_close_target_angle_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"high_host_speed_thrs_kph\"", 24 + 2,
                              p_lotr_cfg->high_host_speed_thrs_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: MADE_cfg_S*/
#if (MADE_W_ENABLE == F_DAS_ON)
void JSON_EncMADE_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct MADE_cfg_S* p_made_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"ego_motion_comp_fac1_100th\"", 26 + 2,
                                p_made_cfg->ego_motion_comp_fac1_100th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_motion_compensation_mode\"", 28 + 2,
                              p_made_cfg->ego_motion_compensation_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_ego_motion_compensation\"", 30 + 2,
                              p_made_cfg->enable_ego_motion_compensation );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (MADE_W_ENABLE == F_DAS_ON) */

/*KEY: OBEN_cfg_S*/
#if (OBEN_W_ENABLE == F_DAS_ON)
void JSON_EncOBEN_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct OBEN_cfg_S* p_oben_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_add_width_vln_static_m\"", 26 + 2,
                                    &p_oben_cfg->max_add_width_vln_static_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"long_dist_vln_static_m\"", 22 + 2,
                                    &p_oben_cfg->long_dist_vln_static_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"max_add_width_vln_dynamic_m\"", 27 + 2,
                                    &p_oben_cfg->max_add_width_vln_dynamic_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"long_dist_vln_dynamic_m\"", 23 + 2,
                                    &p_oben_cfg->long_dist_vln_dynamic_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"add_to_host_lane_width_thrs_m\"", 29 + 2,
                                    &p_oben_cfg->add_to_host_lane_width_thrs_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"vlane_obj_long_dist_m\"", 21 + 2,
                                    &p_oben_cfg->vlane_obj_long_dist_m[0],
                                    5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"oncoming_vel_lower_limit_cmps\"", 29 + 2,
                                    &p_oben_cfg->oncoming_vel_lower_limit_cmps[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"oncoming_vel_upper_limit_cmps\"", 29 + 2,
                                    &p_oben_cfg->oncoming_vel_upper_limit_cmps[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"host_vel_long_onc_mps\"", 21 + 2,
                                    &p_oben_cfg->host_vel_long_onc_mps[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"host_acc_long_onc_mmpss\"", 23 + 2,
                                    &p_oben_cfg->host_acc_long_onc_mmpss[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ego_path_lane_width_m\"", 21 + 2,
                               p_oben_cfg->ego_path_lane_width_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ego_path_max_trust_range_m\"", 26 + 2,
                               p_oben_cfg->ego_path_max_trust_range_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"sigma_coeff_ln_detected\"", 23 + 2,
                               p_oben_cfg->sigma_coeff_ln_detected );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"sigma_coeff_ln_extrap\"", 21 + 2,
                               p_oben_cfg->sigma_coeff_ln_extrap );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"sigma_coeff_path_dt\"", 19 + 2,
                               p_oben_cfg->sigma_coeff_path_dt );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"sigma_coeff_path_trust\"", 22 + 2,
                               p_oben_cfg->sigma_coeff_path_trust );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"out_to_in_path_thrs_m\"", 21 + 2,
                               p_oben_cfg->out_to_in_path_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"in_to_out_path_thrs_m\"", 21 + 2,
                               p_oben_cfg->in_to_out_path_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dolb_cipv_in_path_thrs_m\"", 24 + 2,
                               p_oben_cfg->dolb_cipv_in_path_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_assign\"", 15 + 2,
                               p_oben_cfg->min_prob_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_diff_assign\"", 20 + 2,
                               p_oben_cfg->min_prob_diff_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_init_assign\"", 20 + 2,
                               p_oben_cfg->min_prob_init_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_path_assign\"", 20 + 2,
                               p_oben_cfg->min_prob_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_diff_path_assign\"", 25 + 2,
                               p_oben_cfg->min_prob_diff_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_prob_init_path_assign\"", 25 + 2,
                               p_oben_cfg->min_prob_init_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_spd_enable_ln_chng_mps\"", 26 + 2,
                               p_oben_cfg->min_spd_enable_ln_chng_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_spd_disable_ln_chng_mps\"", 27 + 2,
                               p_oben_cfg->min_spd_disable_ln_chng_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"weight_p_cumul_prev\"", 19 + 2,
                               p_oben_cfg->weight_p_cumul_prev );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"weight_p_curr_meas\"", 18 + 2,
                               p_oben_cfg->weight_p_curr_meas );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_p_for_cumul_calc\"", 20 + 2,
                               p_oben_cfg->min_p_for_cumul_calc );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"roi_x_max_m\"", 11 + 2,
                               p_oben_cfg->roi_x_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"roi_y_near_m\"", 12 + 2,
                               p_oben_cfg->roi_y_near_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"roi_y_far_m\"", 11 + 2,
                               p_oben_cfg->roi_y_far_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_lane_width_m\"", 16 + 2,
                               p_oben_cfg->max_lane_width_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist_info_min_detect_range_m\"", 28 + 2,
                               p_oben_cfg->dist_info_min_detect_range_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"dist_info_min_dist_m\"", 20 + 2,
                               p_oben_cfg->dist_info_min_dist_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"speed_towards_lane_lpf_alpha\"", 28 + 2,
                               p_oben_cfg->speed_towards_lane_lpf_alpha );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ca_ego_path_lane_width_m\"", 24 + 2,
                               p_oben_cfg->ca_ego_path_lane_width_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ca_in_to_out_path_thrs_m\"", 24 + 2,
                               p_oben_cfg->ca_in_to_out_path_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"ca_out_to_in_path_thrs_m\"", 24 + 2,
                               p_oben_cfg->ca_out_to_in_path_thrs_m );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"default_dist_to_ego_edge_cm\"", 27 + 2,
                                p_oben_cfg->default_dist_to_ego_edge_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"ca_def_dist_to_ego_edge_cm\"", 26 + 2,
                                p_oben_cfg->ca_def_dist_to_ego_edge_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"coltrgt_lowspd_thrs_cmps\"", 24 + 2,
                               p_oben_cfg->coltrgt_lowspd_thrs_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"coltgt_min_vel_spd_angle_cmps\"", 29 + 2,
                               p_oben_cfg->coltgt_min_vel_spd_angle_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"mla_curve_radius_thresh_m\"", 25 + 2,
                               p_oben_cfg->mla_curve_radius_thresh_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ref_pt_shift_dist_thrsh_cm\"", 26 + 2,
                               p_oben_cfg->ref_pt_shift_dist_thrsh_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ref_pt_shift_dist_thr_stnry_cm\"", 30 + 2,
                               p_oben_cfg->ref_pt_shift_dist_thr_stnry_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_roi_check\"", 16 + 2,
                              p_oben_cfg->enable_roi_check );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trgt_abs_rel_angle_max_th_deg\"", 29 + 2,
                              p_oben_cfg->trgt_abs_rel_angle_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"straight_to_intocurve_pc_diff\"", 29 + 2,
                              p_oben_cfg->straight_to_intocurve_pc_diff );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"incrv_to_stblincrv_pc_diff_10th\"", 31 + 2,
                              p_oben_cfg->incrv_to_stblincrv_pc_diff_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stblincrv_to_outcrv_pc_diff\"", 27 + 2,
                              p_oben_cfg->stblincrv_to_outcrv_pc_diff );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_min_path_curve_pc_m\"", 22 + 2,
                              p_oben_cfg->ra_min_path_curve_pc_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_min_long_vel_pc_kph\"", 22 + 2,
                              p_oben_cfg->ra_min_long_vel_pc_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_min_angle_to_path_thrs_deg\"", 29 + 2,
                              p_oben_cfg->ra_min_angle_to_path_thrs_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_max_angle_to_path_thrs_deg\"", 29 + 2,
                              p_oben_cfg->ra_max_angle_to_path_thrs_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_opp_str_direction_offset_m\"", 29 + 2,
                              p_oben_cfg->ra_opp_str_direction_offset_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_lat_ovrlp_ego_prcnt\"", 23 + 2,
                              p_oben_cfg->obj_lat_ovrlp_ego_prcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"obj_rel_spd_kph_10th\"", 20 + 2,
                              p_oben_cfg->obj_rel_spd_kph_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ego_path_max_trust_range_st_m\"", 29 + 2,
                              p_oben_cfg->ego_path_max_trust_range_st_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ra_str_direction_offset_m\"", 25 + 2,
                              p_oben_cfg->ra_str_direction_offset_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_num_speed_hold_cycles\"", 25 + 2,
                              p_oben_cfg->min_num_speed_hold_cycles );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_towards_lane_bias_prcnt\"", 29 + 2,
                              p_oben_cfg->speed_towards_lane_bias_prcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_towards_lane_lpf_enable\"", 29 + 2,
                              p_oben_cfg->speed_towards_lane_lpf_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutin_long_dist_max_m\"", 26 + 2,
                              p_oben_cfg->path_cutin_long_dist_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutin_long_dist_hyster_m\"", 29 + 2,
                              p_oben_cfg->path_cutin_long_dist_hyster_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutin_lat_spd_enable_cmps\"", 30 + 2,
                              p_oben_cfg->path_cutin_lat_spd_enable_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutin_lat_spd_disable_cmps\"", 31 + 2,
                              p_oben_cfg->path_cutin_lat_spd_disable_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutin_lat_spd_hyster_cmps\"", 30 + 2,
                              p_oben_cfg->path_cutin_lat_spd_hyster_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutout_long_dist_max_m\"", 27 + 2,
                              p_oben_cfg->path_cutout_long_dist_max_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutout_lat_spd_cmps\"", 24 + 2,
                              p_oben_cfg->path_cutout_lat_spd_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutout_lat_spd_hyst_cmps\"", 29 + 2,
                              p_oben_cfg->path_cutout_lat_spd_hyst_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutout_atp_deg\"", 19 + 2,
                              p_oben_cfg->path_cutout_atp_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"path_cutout_atp_hyst_deg\"", 24 + 2,
                              p_oben_cfg->path_cutout_atp_hyst_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_assign\"", 19 + 2,
                              p_oben_cfg->ped_min_prob_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_init_assign\"", 24 + 2,
                              p_oben_cfg->ped_min_prob_init_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_diff_assign\"", 24 + 2,
                              p_oben_cfg->ped_min_prob_diff_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_path_assign\"", 24 + 2,
                              p_oben_cfg->ped_min_prob_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_init_path_assign\"", 29 + 2,
                              p_oben_cfg->ped_min_prob_init_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ped_min_prob_diff_path_assign\"", 29 + 2,
                              p_oben_cfg->ped_min_prob_diff_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_assign\"", 18 + 2,
                              p_oben_cfg->ca_min_prob_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_init_assign\"", 23 + 2,
                              p_oben_cfg->ca_min_prob_init_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_diff_assign\"", 23 + 2,
                              p_oben_cfg->ca_min_prob_diff_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_path_assign\"", 23 + 2,
                              p_oben_cfg->ca_min_prob_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_init_path_assign\"", 28 + 2,
                              p_oben_cfg->ca_min_prob_init_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_min_prob_diff_path_assign\"", 28 + 2,
                              p_oben_cfg->ca_min_prob_diff_path_assign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"v_x_tgt_thr_for_abs_spd_cmps\"", 28 + 2,
                              p_oben_cfg->v_x_tgt_thr_for_abs_spd_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mla_abs_speed_mps\"", 17 + 2,
                              p_oben_cfg->mla_abs_speed_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"me_lane_assign_enable\"", 21 + 2,
                              p_oben_cfg->me_lane_assign_enable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"truck_cutout_angle_ddeg_thrs\"", 28 + 2,
                              p_oben_cfg->truck_cutout_angle_ddeg_thrs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dyn_ornt_ln_diff_thrs_ddeg\"", 26 + 2,
                              p_oben_cfg->dyn_ornt_ln_diff_thrs_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dyn_ornt_ln_diff_thrs_hys_ddeg\"", 30 + 2,
                              p_oben_cfg->dyn_ornt_ln_diff_thrs_hys_ddeg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stnry_ornt_ln_diff_thrs_deg\"", 27 + 2,
                              p_oben_cfg->stnry_ornt_ln_diff_thrs_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_vln_two_wheelers\"", 23 + 2,
                              p_oben_cfg->enable_vln_two_wheelers );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"high_host_speed_thrs_kph\"", 24 + 2,
                              p_oben_cfg->high_host_speed_thrs_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (OBEN_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_eshil_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct ONCD_eshil_cfg_S* p_oncd_eshil_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_ttc_ms\"", 10 + 2,
                               p_oncd_eshil_cfg->min_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vicinity_length_front_cm\"", 24 + 2,
                               p_oncd_eshil_cfg->vicinity_length_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vicinity_length_rear_cm\"", 23 + 2,
                               p_oncd_eshil_cfg->vicinity_length_rear_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vicinity_width_cm\"", 17 + 2,
                               p_oncd_eshil_cfg->vicinity_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"look_ahead_pos_in_msec\"", 22 + 2,
                               p_oncd_eshil_cfg->look_ahead_pos_in_msec );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"drv_tube_min_overlap_veh_pcnt\"", 29 + 2,
                              p_oncd_eshil_cfg->drv_tube_min_overlap_veh_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"drv_tube_min_overlap_vru_pcnt\"", 29 + 2,
                              p_oncd_eshil_cfg->drv_tube_min_overlap_vru_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"trgt_abs_rel_angle_max_th_deg\"", 29 + 2,
                              p_oncd_eshil_cfg->trgt_abs_rel_angle_max_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_drv_tube_cm\"", 23 + 2,
                              p_oncd_eshil_cfg->safety_dist_drv_tube_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"cap_ang_diff_thresh_ddeg\"", 24 + 2,
                              p_oncd_eshil_cfg->cap_ang_diff_thresh_ddeg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_ca_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_ca_eshil_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct ONCD_ca_eshil_cfg_S* p_oncd_ca_eshil_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ca_min_ttc_ms\"", 13 + 2,
                               p_oncd_ca_eshil_cfg->ca_min_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ca_vicinity_length_front_cm\"", 27 + 2,
                               p_oncd_ca_eshil_cfg->ca_vicinity_length_front_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ca_vicinity_length_rear_cm\"", 26 + 2,
                               p_oncd_ca_eshil_cfg->ca_vicinity_length_rear_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"ca_vicinity_width_cm\"", 20 + 2,
                               p_oncd_ca_eshil_cfg->ca_vicinity_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"drv_tube_min_overlap_ca_pcnt\"", 28 + 2,
                              p_oncd_ca_eshil_cfg->drv_tube_min_overlap_ca_pcnt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ca_safety_dist_drv_tube_cm\"", 26 + 2,
                              p_oncd_ca_eshil_cfg->ca_safety_dist_drv_tube_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void JSON_EncONCD_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ONCD_cfg_S* p_oncd_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ONCD_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"eshil_cfg\"", 9 + 2);

    JSON_EncONCD_eshil_cfg_S( p, p_fill_info, FALSE,
                              &p_oncd_cfg->eshil_cfg );
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ca_eshil_cfg\"", 12 + 2);

    JSON_EncONCD_ca_eshil_cfg_S( p, p_fill_info, FALSE,
                                 &p_oncd_cfg->ca_eshil_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_x_pos_object_m\"", 18 + 2,
                               p_oncd_cfg->max_x_pos_object_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_lane_width_m\"", 16 + 2,
                               p_oncd_cfg->min_lane_width_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_lane_width_m\"", 16 + 2,
                               p_oncd_cfg->max_lane_width_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"onc_obj_offs_ego_lane_fraction\"", 30 + 2,
                               p_oncd_cfg->onc_obj_offs_ego_lane_fraction );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"abs_yaw_rate_thrsh_turn_mradps\"", 30 + 2,
                               p_oncd_cfg->abs_yaw_rate_thrsh_turn_mradps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"delta_y_lane_jump_cm\"", 20 + 2,
                                p_oncd_cfg->delta_y_lane_jump_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"min_vel_in_oncoming_dir_cmps\"", 28 + 2,
                                p_oncd_cfg->min_vel_in_oncoming_dir_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_abs_vru_vel_cmps\"", 20 + 2,
                                p_oncd_cfg->max_abs_vru_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_abs_vru_x_vel_cmps\"", 22 + 2,
                                p_oncd_cfg->max_abs_vru_x_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_abs_vru_y_vel_cmps\"", 22 + 2,
                                p_oncd_cfg->max_abs_vru_y_vel_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"max_abs_vru_y_vel_turn_cmps\"", 27 + 2,
                                p_oncd_cfg->max_abs_vru_y_vel_turn_cmps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_offset_far_cm\"", 22 + 2,
                                p_oncd_cfg->vru_zone_offset_far_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_offset_near_cm\"", 23 + 2,
                                p_oncd_cfg->vru_zone_offset_near_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_width_far_cm\"", 21 + 2,
                                p_oncd_cfg->vru_zone_width_far_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_width_near_cm\"", 22 + 2,
                                p_oncd_cfg->vru_zone_width_near_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_x_max_cm\"", 17 + 2,
                                p_oncd_cfg->vru_zone_x_max_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"vru_zone_x_min_cm\"", 17 + 2,
                                p_oncd_cfg->vru_zone_x_min_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_ttc_ms\"", 10 + 2,
                               p_oncd_cfg->max_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_precontrol_ttc_ms\"", 21 + 2,
                               p_oncd_cfg->max_precontrol_ttc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_to_bound_offset_cm\"", 23 + 2,
                               p_oncd_cfg->dist_to_bound_offset_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_cycles_hold_adjacent\"", 24 + 2,
                              p_oncd_cfg->num_cycles_hold_adjacent );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"num_cycles_hold_vru\"", 19 + 2,
                              p_oncd_cfg->num_cycles_hold_vru );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_vru_cycle_age_for_output\"", 28 + 2,
                              p_oncd_cfg->min_vru_cycle_age_for_output );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"filter_adj_lane_vru_by_y\"", 24 + 2,
                              p_oncd_cfg->filter_adj_lane_vru_by_y );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"check_motion_type\"", 17 + 2,
                              p_oncd_cfg->check_motion_type );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"use_lane_assignment\"", 19 + 2,
                              p_oncd_cfg->use_lane_assignment );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"test_mode\"", 9 + 2,
                              p_oncd_cfg->test_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_cycles_hold_eshil\"", 21 + 2,
                              p_oncd_cfg->max_cycles_hold_eshil );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: RLES_cfg_S*/
#if (RLES_W_ENABLE == F_DAS_ON)
void JSON_EncRLES_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct RLES_cfg_S* p_rles_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"mass_est_init_state_cov\"", 23 + 2,
                                    &p_rles_cfg->mass_est_init_state_cov[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"mass_est_process_cov\"", 20 + 2,
                                    &p_rles_cfg->mass_est_process_cov[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"grad_est_init_state_cov\"", 23 + 2,
                                    &p_rles_cfg->grad_est_init_state_cov[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferf32( p, p_fill_info, member_id,
                                    "\"grad_est_process_cov\"", 20 + 2,
                                    &p_rles_cfg->grad_est_process_cov[0],
                                    3 );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"mass_est_add_brk_trq_cov\"", 24 + 2,
                               p_rles_cfg->mass_est_add_brk_trq_cov );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"measurement_cov_acc\"", 19 + 2,
                               p_rles_cfg->measurement_cov_acc );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"measurement_cov_spd\"", 19 + 2,
                               p_rles_cfg->measurement_cov_spd );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"grad_est_standstill_time_ms\"", 27 + 2,
                               p_rles_cfg->grad_est_standstill_time_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"est_spd_thr_cmps\"", 16 + 2,
                               p_rles_cfg->est_spd_thr_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"torque_deriv_filt_freq_mradps\"", 29 + 2,
                               p_rles_cfg->torque_deriv_filt_freq_mradps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"torque_rate_thrh_up_nmps\"", 24 + 2,
                               p_rles_cfg->torque_rate_thrh_up_nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"torque_rate_thrh_lo_nmps\"", 24 + 2,
                               p_rles_cfg->torque_rate_thrh_lo_nmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"steady_accel_thresh_cmps2\"", 25 + 2,
                               p_rles_cfg->steady_accel_thresh_cmps2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"bank_est_cut_off_freq_mradps\"", 28 + 2,
                               p_rles_cfg->bank_est_cut_off_freq_mradps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_gradient_est\"", 19 + 2,
                              p_rles_cfg->enable_gradient_est );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_banking_est\"", 18 + 2,
                              p_rles_cfg->enable_banking_est );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_mass_estimation\"", 22 + 2,
                              p_rles_cfg->enable_mass_estimation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mass_est_use_brake_torque\"", 25 + 2,
                              p_rles_cfg->mass_est_use_brake_torque );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brake_pressure_interface\"", 24 + 2,
                              p_rles_cfg->brake_pressure_interface );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"estm_pwt_trq_override_du_brk\"", 28 + 2,
                              p_rles_cfg->estm_pwt_trq_override_du_brk );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (RLES_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_splitting_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_splitting_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct ROMO_lane_splitting_cfg_S* p_romo_lane_splitting_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_width_sampling_rate_m\"", 26 + 2,
                               p_romo_lane_splitting_cfg->lane_width_sampling_rate_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_width_expiration_m\"", 23 + 2,
                               p_romo_lane_splitting_cfg->lane_width_expiration_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_distance_to_hwe_cm\"", 22 + 2,
                               p_romo_lane_splitting_cfg->max_distance_to_hwe_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_split_lah_distance_m\"", 25 + 2,
                               p_romo_lane_splitting_cfg->lane_split_lah_distance_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"start_split_threshhold_cm\"", 25 + 2,
                               p_romo_lane_splitting_cfg->start_split_threshhold_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_split_threshhold_cm\"", 24 + 2,
                               p_romo_lane_splitting_cfg->stop_split_threshhold_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"default_stable_lane_width_cm\"", 28 + 2,
                               p_romo_lane_splitting_cfg->default_stable_lane_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_width_expiration_cycles\"", 28 + 2,
                               p_romo_lane_splitting_cfg->lane_width_expiration_cycles );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_allowed_stablelane_width_cm\"", 31 + 2,
                               p_romo_lane_splitting_cfg->min_allowed_stablelane_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_allowed_stablelane_width_cm\"", 31 + 2,
                               p_romo_lane_splitting_cfg->max_allowed_stablelane_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lane_splitting\"", 21 + 2,
                              p_romo_lane_splitting_cfg->enable_lane_splitting );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_nb_samples\"", 21 + 2,
                              p_romo_lane_splitting_cfg->lane_width_nb_samples );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lane_width_sampling_rate_cycles\"", 31 + 2,
                              p_romo_lane_splitting_cfg->lane_width_sampling_rate_cycles );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_reconstruct_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_reconstruct_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_reconstruct_cfg_S* p_romo_lane_reconstruct_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_offset_of_virtual_cm\"", 24 + 2,
                               p_romo_lane_reconstruct_cfg->min_offset_of_virtual_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_offset_of_detected_cm\"", 25 + 2,
                               p_romo_lane_reconstruct_cfg->min_offset_of_detected_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_enter_max_wdth_cm\"", 25 + 2,
                               p_romo_lane_reconstruct_cfg->wide_rd_enter_max_wdth_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_enter_min_wdth_cm\"", 25 + 2,
                               p_romo_lane_reconstruct_cfg->wide_rd_enter_min_wdth_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_max_wdth_cm\"", 19 + 2,
                               p_romo_lane_reconstruct_cfg->wide_rd_max_wdth_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_min_wdth_cm\"", 19 + 2,
                               p_romo_lane_reconstruct_cfg->wide_rd_min_wdth_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"straight_road_min_radius_m\"", 26 + 2,
                               p_romo_lane_reconstruct_cfg->straight_road_min_radius_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lane_reconstruction\"", 26 + 2,
                              p_romo_lane_reconstruct_cfg->enable_lane_reconstruction );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_virtual_lines_thru_ego\"", 29 + 2,
                              p_romo_lane_reconstruct_cfg->enable_virtual_lines_thru_ego );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_virtual_map_based_lanes\"", 30 + 2,
                              p_romo_lane_reconstruct_cfg->enable_virtual_map_based_lanes );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_wide_rd_det\"", 18 + 2,
                              p_romo_lane_reconstruct_cfg->enable_wide_rd_det );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_recon_to_adj_bound_cm\"", 30 + 2,
                              p_romo_lane_reconstruct_cfg->min_dist_recon_to_adj_bound_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elongate_thrs_pcnt\"", 18 + 2,
                              p_romo_lane_reconstruct_cfg->elongate_thrs_pcnt );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_extrapolate_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_extrapolate_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_extrapolate_cfg_S* p_romo_lane_extrapolate_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"extrapolation_factor\"", 20 + 2,
                               p_romo_lane_extrapolate_cfg->extrapolation_factor );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_time_ahead_s\"", 17 + 2,
                               p_romo_lane_extrapolate_cfg->lane_time_ahead_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lane_extrapolation\"", 25 + 2,
                              p_romo_lane_extrapolate_cfg->enable_lane_extrapolation );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elongate_thrs_pcnt\"", 18 + 2,
                              p_romo_lane_extrapolate_cfg->elongate_thrs_pcnt );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_width_check_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_lane_width_check_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct ROMO_lane_width_check_cfg_S* p_romo_lane_width_check_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_lane_width_cm\"", 17 + 2,
                               p_romo_lane_width_check_cfg->min_lane_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_lane_width_cm\"", 17 + 2,
                               p_romo_lane_width_check_cfg->max_lane_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lane_width_checking\"", 26 + 2,
                              p_romo_lane_width_check_cfg->enable_lane_width_checking );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwe_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_hwe_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ROMO_hwe_cfg_S* p_romo_hwe_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"map_offset_error_cm\"", 19 + 2,
                               p_romo_hwe_cfg->map_offset_error_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"start_split_threshhold_with_map_cm\"", 34 + 2,
                               p_romo_hwe_cfg->start_split_threshhold_with_map_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_split_threshhold_with_map_cm\"", 33 + 2,
                               p_romo_hwe_cfg->stop_split_threshhold_with_map_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_hwe_tracking\"", 19 + 2,
                              p_romo_hwe_cfg->enable_hwe_tracking );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_hwe_map_data\"", 19 + 2,
                              p_romo_hwe_cfg->enable_hwe_map_data );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_Invalidation_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_Invalidation_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ROMO_Invalidation_cfg_S* p_romo_invalidation_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"detection_start_far_m\"", 21 + 2,
                               p_romo_invalidation_cfg->detection_start_far_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"detection_start_near_m\"", 22 + 2,
                               p_romo_invalidation_cfg->detection_start_near_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"lane_width_tolerance\"", 20 + 2,
                               p_romo_invalidation_cfg->lane_width_tolerance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"heading_angle_tolerance\"", 23 + 2,
                              p_romo_invalidation_cfg->heading_angle_tolerance );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_start_invalidation\"", 25 + 2,
                              p_romo_invalidation_cfg->enable_start_invalidation );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_road_events_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_road_events_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ROMO_road_events_cfg_S* p_romo_road_events_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_dist_for_hwe_curve_m\"", 24 + 2,
                               p_romo_road_events_cfg->max_dist_for_hwe_curve_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_lane_width_drivable_10th_m\"", 30 + 2,
                              p_romo_road_events_cfg->min_lane_width_drivable_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lane_width_drivable_10th_m\"", 30 + 2,
                              p_romo_road_events_cfg->max_lane_width_drivable_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_stub_turn_angle_t_junction_deg\"", 34 + 2,
                              p_romo_road_events_cfg->min_stub_turn_angle_t_junction_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_stub_turn_angle_x_junction_deg\"", 34 + 2,
                              p_romo_road_events_cfg->max_stub_turn_angle_x_junction_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_intersections_kph\"", 28 + 2,
                              p_romo_road_events_cfg->min_sl_for_intersections_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_intersections_mph\"", 28 + 2,
                              p_romo_road_events_cfg->min_sl_for_intersections_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_sl_for_intersections_kph\"", 28 + 2,
                              p_romo_road_events_cfg->max_sl_for_intersections_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_sl_for_intersections_mph\"", 28 + 2,
                              p_romo_road_events_cfg->max_sl_for_intersections_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_hwe_kph\"", 18 + 2,
                              p_romo_road_events_cfg->min_sl_for_hwe_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_hwe_mph\"", 18 + 2,
                              p_romo_road_events_cfg->min_sl_for_hwe_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_t_junction_kph\"", 25 + 2,
                              p_romo_road_events_cfg->min_sl_for_t_junction_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_sl_for_t_junction_mph\"", 25 + 2,
                              p_romo_road_events_cfg->min_sl_for_t_junction_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_sl_for_stop_intersection_kph\"", 32 + 2,
                              p_romo_road_events_cfg->max_sl_for_stop_intersection_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_sl_for_stop_intersection_mph\"", 32 + 2,
                              p_romo_road_events_cfg->max_sl_for_stop_intersection_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"extract_x_junction\"", 18 + 2,
                              p_romo_road_events_cfg->extract_x_junction );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_rel_prob_stub_for_route\"", 27 + 2,
                              p_romo_road_events_cfg->min_rel_prob_stub_for_route );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"navi_needed_for_give_way_sign\"", 29 + 2,
                              p_romo_road_events_cfg->navi_needed_for_give_way_sign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"navi_needed_for_stop_sign\"", 25 + 2,
                              p_romo_road_events_cfg->navi_needed_for_stop_sign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"strght_applcbl_give_way_sign\"", 28 + 2,
                              p_romo_road_events_cfg->strght_applcbl_give_way_sign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"strght_applcbl_stop_sign\"", 24 + 2,
                              p_romo_road_events_cfg->strght_applcbl_stop_sign );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hwe_only_from_navi\"", 18 + 2,
                              p_romo_road_events_cfg->hwe_only_from_navi );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offset_traff_sign_m\"", 19 + 2,
                              p_romo_road_events_cfg->offset_traff_sign_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_stub_match_segment_hwe_dist_m\"", 33 + 2,
                              p_romo_road_events_cfg->max_stub_match_segment_hwe_dist_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwn_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_hwn_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct ROMO_hwn_cfg_S* p_romo_hwn_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_detect_dist_m\"", 17 + 2,
                               p_romo_hwn_cfg->hwn_detect_dist_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_lane_to_road_edge_dist_m\"", 28 + 2,
                               p_romo_hwn_cfg->hwn_lane_to_road_edge_dist_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_cond_time_s\"", 15 + 2,
                               p_romo_hwn_cfg->hwn_cond_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_curve_thresh_inv_m\"", 22 + 2,
                               p_romo_hwn_cfg->hwn_curve_thresh_inv_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_lookahead_curv_m\"", 20 + 2,
                               p_romo_hwn_cfg->hwn_lookahead_curv_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_curve_diff_thresh_inv_m\"", 27 + 2,
                               p_romo_hwn_cfg->hwn_curve_diff_thresh_inv_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hwn_timeout_s\"", 13 + 2,
                               p_romo_hwn_cfg->hwn_timeout_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void JSON_EncROMO_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ROMO_cfg_S* p_romo_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_split_config\"", 17 + 2);

    JSON_EncROMO_lane_splitting_cfg_S( p, p_fill_info, FALSE,
                                       &p_romo_cfg->lane_split_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_reconstruct_config\"", 23 + 2);

    JSON_EncROMO_lane_reconstruct_cfg_S( p, p_fill_info, FALSE,
                                         &p_romo_cfg->lane_reconstruct_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_extrapolate_config\"", 23 + 2);

    JSON_EncROMO_lane_extrapolate_cfg_S( p, p_fill_info, FALSE,
                                         &p_romo_cfg->lane_extrapolate_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_width_check_config\"", 23 + 2);

    JSON_EncROMO_lane_width_check_cfg_S( p, p_fill_info, FALSE,
                                         &p_romo_cfg->lane_width_check_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"hwe_config\"", 10 + 2);

    JSON_EncROMO_hwe_cfg_S( p, p_fill_info, FALSE,
                            &p_romo_cfg->hwe_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lane_invalidation_config\"", 24 + 2);

    JSON_EncROMO_Invalidation_cfg_S( p, p_fill_info, FALSE,
                                     &p_romo_cfg->lane_invalidation_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"road_events_config\"", 18 + 2);

    JSON_EncROMO_road_events_cfg_S( p, p_fill_info, FALSE,
                                    &p_romo_cfg->road_events_config );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"highway_entry_config\"", 20 + 2);

    JSON_EncROMO_hwn_cfg_S( p, p_fill_info, FALSE,
                            &p_romo_cfg->highway_entry_config );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_proposal_eff_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_lc_proposal_eff_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct ROPL_lc_proposal_eff_cfg_S* p_ropl_lc_proposal_eff_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"start_lc_ttc_10th_s\"", 19 + 2,
                              p_ropl_lc_proposal_eff_cfg->start_lc_ttc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"start_fac_last_ovt_lane_perc\"", 28 + 2,
                              p_ropl_lc_proposal_eff_cfg->start_fac_last_ovt_lane_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"start_lc_td_10th_s\"", 18 + 2,
                              p_ropl_lc_proposal_eff_cfg->start_lc_td_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"start_fac_last_traffic_scal_perc\"", 32 + 2,
                              p_ropl_lc_proposal_eff_cfg->start_fac_last_traffic_scal_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"wait_timer_next_lc_10th_s\"", 25 + 2,
                              p_ropl_lc_proposal_eff_cfg->wait_timer_next_lc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_lc_speed_diff_10th_kph\"", 26 + 2,
                              p_ropl_lc_proposal_eff_cfg->min_lc_speed_diff_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dt_consider_next_spd_limit_ovt\"", 30 + 2,
                              p_ropl_lc_proposal_eff_cfg->dt_consider_next_spd_limit_ovt );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dt_consider_next_spd_limit_ret\"", 30 + 2,
                              p_ropl_lc_proposal_eff_cfg->dt_consider_next_spd_limit_ret );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lah_time_entry_lane_block_ret\"", 29 + 2,
                              p_ropl_lc_proposal_eff_cfg->lah_time_entry_lane_block_ret );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_rear_req_dec_block_ovt_10th\"", 31 + 2,
                              p_ropl_lc_proposal_eff_cfg->max_rear_req_dec_block_ovt_10th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_req_check_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_lc_req_check_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct ROPL_lc_req_check_cfg_S* p_ropl_lc_req_check_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"td_front_limit_10th_s\"", 21 + 2,
                              p_ropl_lc_req_check_cfg->td_front_limit_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_front_limit_10th_s\"", 22 + 2,
                              p_ropl_lc_req_check_cfg->ttc_front_limit_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"td_rear_limit_10th_s\"", 20 + 2,
                              p_ropl_lc_req_check_cfg->td_rear_limit_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_rear_limit_10th_s\"", 21 + 2,
                              p_ropl_lc_req_check_cfg->ttc_rear_limit_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"low_traffic_inc_limit_scal_fac_10th\"", 35 + 2,
                              p_ropl_lc_req_check_cfg->low_traffic_inc_limit_scal_fac_10th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_traffic_fac_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_traffic_fac_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct ROPL_traffic_fac_cfg_S* p_ropl_traffic_fac_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"update_time_min\"", 15 + 2,
                              p_ropl_traffic_fac_cfg->update_time_min );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_req_interspaces\"", 19 + 2,
                              p_ropl_traffic_fac_cfg->min_req_interspaces );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_interspace_td_10th_s\"", 24 + 2,
                              p_ropl_traffic_fac_cfg->max_interspace_td_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_interspace_td_10th_s\"", 24 + 2,
                              p_ropl_traffic_fac_cfg->min_interspace_td_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reduced_spd_ref_kph\"", 19 + 2,
                              p_ropl_traffic_fac_cfg->reduced_spd_ref_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void JSON_EncROPL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct ROPL_cfg_S* p_ropl_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ROPL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lc_proposal_eff\"", 15 + 2);

    JSON_EncROPL_lc_proposal_eff_cfg_S( p, p_fill_info, FALSE,
                                        &p_ropl_cfg->lc_proposal_eff );
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lc_req_check\"", 12 + 2);

    JSON_EncROPL_lc_req_check_cfg_S( p, p_fill_info, FALSE,
                                     &p_ropl_cfg->lc_req_check );
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"traffic_fac\"", 11 + 2);

    JSON_EncROPL_traffic_fac_cfg_S( p, p_fill_info, FALSE,
                                    &p_ropl_cfg->traffic_fac );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_indicator_time_10th_s\"", 25 + 2,
                                   &p_ropl_cfg->min_indicator_time_10th_s[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"act_indicator_driver_confirm\"", 28 + 2,
                              p_ropl_cfg->act_indicator_driver_confirm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve1\"", 8 + 2,
                              p_ropl_cfg->reserve1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve2\"", 8 + 2,
                              p_ropl_cfg->reserve2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reserve3\"", 8 + 2,
                              p_ropl_cfg->reserve3 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_general_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_general_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct SHIL_general_cfg_S* p_shil_general_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_width_min_in_cm\"", 20 + 2,
                               p_shil_general_cfg->lane_width_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"lane_width_min_out_cm\"", 21 + 2,
                               p_shil_general_cfg->lane_width_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"shil_standby_time_10th_s\"", 24 + 2,
                               p_shil_general_cfg->shil_standby_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"shil_host_spd_bp_kmh\"", 20 + 2,
                                   &p_shil_general_cfg->shil_host_spd_bp_kmh[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_wall_enabled\"", 20 + 2,
                              p_shil_general_cfg->is_shil_wall_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_vehicle_enabled\"", 23 + 2,
                              p_shil_general_cfg->is_shil_vehicle_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"shil_deactivation_confirm_time_ms\"", 33 + 2,
                              p_shil_general_cfg->shil_deactivation_confirm_time_ms );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_boundary_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_boundary_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct SHIL_shift_for_boundary_cfg_S* p_shil_shift_for_boundary_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_bound_act_radius_m\"", 23 + 2,
                                    &p_shil_shift_for_boundary_cfg->shil_bound_act_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_bound_deact_radius_m\"", 25 + 2,
                                    &p_shil_shift_for_boundary_cfg->shil_bound_deact_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"inner_bound_qual_nok_dbnc_ms\"", 28 + 2,
                               p_shil_shift_for_boundary_cfg->inner_bound_qual_nok_dbnc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"inner_bound_type_nok_dbnc_ms\"", 28 + 2,
                               p_shil_shift_for_boundary_cfg->inner_bound_type_nok_dbnc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"outer_bound_type_nok_dbnc_ms\"", 28 + 2,
                               p_shil_shift_for_boundary_cfg->outer_bound_type_nok_dbnc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_boundary_cfg->host_max_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_boundary_cfg->host_max_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_boundary_cfg->host_min_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_boundary_cfg->host_min_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_line_to_bound_act_cm\"", 25 + 2,
                              p_shil_shift_for_boundary_cfg->dist_line_to_bound_act_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_line_to_bound_deact_cm\"", 27 + 2,
                              p_shil_shift_for_boundary_cfg->dist_line_to_bound_deact_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_vehicle_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_vehicle_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct SHIL_shift_for_vehicle_cfg_S* p_shil_shift_for_vehicle_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_host_to_target_ttc_in_ms\"", 29 + 2,
                                    &p_shil_shift_for_vehicle_cfg->shil_host_to_target_ttc_in_ms[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"target_lat_dist_to_line_exit_cm\"", 31 + 2,
                                     &p_shil_shift_for_vehicle_cfg->target_lat_dist_to_line_exit_cm[0],
                                     6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_veh_act_radius_m\"", 21 + 2,
                                    &p_shil_shift_for_vehicle_cfg->shil_veh_act_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_host_to_target_ttc_out_ms\"", 30 + 2,
                                    &p_shil_shift_for_vehicle_cfg->shil_host_to_target_ttc_out_ms[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_veh_deact_radius_m\"", 23 + 2,
                                    &p_shil_shift_for_vehicle_cfg->shil_veh_deact_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"target_lat_dist_to_line_cm\"", 26 + 2,
                                     &p_shil_shift_for_vehicle_cfg->target_lat_dist_to_line_cm[0],
                                     6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_object_age_ms\"", 17 + 2,
                               p_shil_shift_for_vehicle_cfg->min_object_age_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"shil_veh_exit_time_max_ms\"", 25 + 2,
                               p_shil_shift_for_vehicle_cfg->shil_veh_exit_time_max_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"host_lat_dist_to_target_cm\"", 26 + 2,
                               p_shil_shift_for_vehicle_cfg->host_lat_dist_to_target_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"host_lat_dist_to_target_exit_cm\"", 31 + 2,
                               p_shil_shift_for_vehicle_cfg->host_lat_dist_to_target_exit_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"shil_veh_exit_relative_dist_cm\"", 30 + 2,
                                p_shil_shift_for_vehicle_cfg->shil_veh_exit_relative_dist_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"shil_long_dist_start_timeout_cm\"", 31 + 2,
                                p_shil_shift_for_vehicle_cfg->shil_long_dist_start_timeout_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"host_lat_dist_to_opp_line_cm\"", 28 + 2,
                                p_shil_shift_for_vehicle_cfg->host_lat_dist_to_opp_line_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"host_long_clearance_aft_overtk_cm\"", 33 + 2,
                                p_shil_shift_for_vehicle_cfg->host_long_clearance_aft_overtk_cm );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"host_lat_dist_to_opp_line_exit_cm\"", 33 + 2,
                                p_shil_shift_for_vehicle_cfg->host_lat_dist_to_opp_line_exit_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_vehicle_cfg->host_max_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_vehicle_cfg->host_max_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_vehicle_cfg->host_min_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_vehicle_cfg->host_min_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"target_min_speed_kmph\"", 21 + 2,
                              p_shil_shift_for_vehicle_cfg->target_min_speed_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_cars_enabled\"", 20 + 2,
                              p_shil_shift_for_vehicle_cfg->is_shil_cars_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"shil_target_speed_error\"", 23 + 2,
                              p_shil_shift_for_vehicle_cfg->shil_target_speed_error );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_obstacles_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_for_obstacles_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct SHIL_shift_for_obstacles_cfg_S* p_shil_shift_for_obstacles_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_obst_deact_radius_m\"", 24 + 2,
                                    &p_shil_shift_for_obstacles_cfg->shil_obst_deact_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_obst_act_radius_m\"", 22 + 2,
                                    &p_shil_shift_for_obstacles_cfg->shil_obst_act_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_host_to_obstacle_ttc_out_ms\"", 32 + 2,
                                    &p_shil_shift_for_obstacles_cfg->shil_host_to_obstacle_ttc_out_ms[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_host_to_obstacle_ttc_in_ms\"", 31 + 2,
                                    &p_shil_shift_for_obstacles_cfg->shil_host_to_obstacle_ttc_in_ms[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_clearance_dist_in_cm\"", 24 + 2,
                               p_shil_shift_for_obstacles_cfg->min_clearance_dist_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"min_clearance_dist_out_cm\"", 25 + 2,
                               p_shil_shift_for_obstacles_cfg->min_clearance_dist_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_obstacles_cfg->host_max_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_obstacles_cfg->host_max_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_for_obstacles_cfg->host_min_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_for_obstacles_cfg->host_min_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_obstacles_enabled\"", 25 + 2,
                              p_shil_shift_for_obstacles_cfg->is_shil_obstacles_enabled );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"abs_obstacle_lat_dist_to_line_in_cm\"", 35 + 2,
                                   &p_shil_shift_for_obstacles_cfg->abs_obstacle_lat_dist_to_line_in_cm[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"abs_obstacle_lat_dist_to_line_out_cm\"", 36 + 2,
                                   &p_shil_shift_for_obstacles_cfg->abs_obstacle_lat_dist_to_line_out_cm[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stable_detect_dist_in_m\"", 23 + 2,
                              p_shil_shift_for_obstacles_cfg->stable_detect_dist_in_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stable_detect_dist_out_m\"", 24 + 2,
                              p_shil_shift_for_obstacles_cfg->stable_detect_dist_out_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_wide_rd_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_shift_wide_rd_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct SHIL_shift_wide_rd_cfg_S* p_shil_shift_wide_rd_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_wide_rd_act_radius_m\"", 25 + 2,
                                    &p_shil_shift_wide_rd_cfg->shil_wide_rd_act_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"shil_wide_rd_deact_radius_m\"", 27 + 2,
                                    &p_shil_shift_wide_rd_cfg->shil_wide_rd_deact_radius_m[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"relevant_bound_qual_nok_dbnc_ms\"", 31 + 2,
                               p_shil_shift_wide_rd_cfg->relevant_bound_qual_nok_dbnc_ms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_lane_width_min_in_cm\"", 28 + 2,
                               p_shil_shift_wide_rd_cfg->wide_rd_lane_width_min_in_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wide_rd_lane_width_min_out_cm\"", 29 + 2,
                               p_shil_shift_wide_rd_cfg->wide_rd_lane_width_min_out_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_wide_rd_cfg->host_max_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_max_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_wide_rd_cfg->host_max_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_in_kmph\"", 22 + 2,
                              p_shil_shift_wide_rd_cfg->host_min_speed_in_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"host_min_speed_out_kmph\"", 23 + 2,
                              p_shil_shift_wide_rd_cfg->host_min_speed_out_kmph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_wide_rd_enabled\"", 23 + 2,
                              p_shil_shift_wide_rd_cfg->is_shil_wide_rd_enabled );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void JSON_EncSHIL_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct SHIL_cfg_S* p_shil_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"general_cfg\"", 11 + 2);

    JSON_EncSHIL_general_cfg_S( p, p_fill_info, FALSE,
                                &p_shil_cfg->general_cfg );
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shift_for_boundary_cfg\"", 22 + 2);

    JSON_EncSHIL_shift_for_boundary_cfg_S( p, p_fill_info, FALSE,
                                           &p_shil_cfg->shift_for_boundary_cfg );
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shift_for_vehicle_cfg\"", 21 + 2);

    JSON_EncSHIL_shift_for_vehicle_cfg_S( p, p_fill_info, FALSE,
                                          &p_shil_cfg->shift_for_vehicle_cfg );
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shift_for_obstacles_cfg\"", 23 + 2);

    JSON_EncSHIL_shift_for_obstacles_cfg_S( p, p_fill_info, FALSE,
                                            &p_shil_cfg->shift_for_obstacles_cfg );
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"shift_for_wide_rd_cfg\"", 21 + 2);

    JSON_EncSHIL_shift_wide_rd_cfg_S( p, p_fill_info, FALSE,
                                      &p_shil_cfg->shift_for_wide_rd_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pre_boost_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_pre_boost_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_pre_boost_cfg_S* p_trac_pre_boost_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"speed_arr_for_dist_kph\"", 22 + 2,
                                   &p_trac_pre_boost_cfg->speed_arr_for_dist_kph[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_dist_arr_m\"", 14 + 2,
                                   &p_trac_pre_boost_cfg->min_dist_arr_m[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_dist_lne_chng_trgt_arr_m\"", 28 + 2,
                                   &p_trac_pre_boost_cfg->min_dist_lne_chng_trgt_arr_m[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"host_speed_for_accel_arr_kph\"", 28 + 2,
                                   &p_trac_pre_boost_cfg->host_speed_for_accel_arr_kph[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_arr_idx1_cmpss\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->max_accel_arr_idx1_cmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_arr_idx2_cmpss\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->max_accel_arr_idx2_cmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_arr_idx3_cmpss\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->max_accel_arr_idx3_cmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_arr_idx4_cmpss\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->max_accel_arr_idx4_cmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_arr_idx5_cmpss\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->max_accel_arr_idx5_cmpss[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"dist_div_spd_arr_100th\"", 22 + 2,
                                   &p_trac_pre_boost_cfg->dist_div_spd_arr_100th[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_dist_recov_arr_kph\"", 24 + 2,
                                   &p_trac_pre_boost_cfg->v_rel_dist_recov_arr_kph[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"final_accel_arr_cmpss\"", 21 + 2,
                                   &p_trac_pre_boost_cfg->final_accel_arr_cmpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_fin_accel_arr_10th_mps\"", 28 + 2,
                                   &p_trac_pre_boost_cfg->v_rel_fin_accel_arr_10th_mps[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_kph\"", 13 + 2,
                              p_trac_pre_boost_cfg->min_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_adj_trgt_v_rel_10th_kph\"", 27 + 2,
                              p_trac_pre_boost_cfg->min_adj_trgt_v_rel_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_adj_trgt_v_rel_corr_10th_kph\"", 32 + 2,
                              p_trac_pre_boost_cfg->min_adj_trgt_v_rel_corr_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_rel_speed_kph\"", 17 + 2,
                              p_trac_pre_boost_cfg->max_rel_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pred_lne_chng_time_10th_s\"", 25 + 2,
                              p_trac_pre_boost_cfg->pred_lne_chng_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"decel_to_release_10th_mpss\"", 26 + 2,
                              p_trac_pre_boost_cfg->decel_to_release_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"decel_lne_chng_10th_mpss\"", 24 + 2,
                              p_trac_pre_boost_cfg->decel_lne_chng_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ttc_10th_s\"", 14 + 2,
                              p_trac_pre_boost_cfg->min_ttc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_req_time_10th_s\"", 19 + 2,
                              p_trac_pre_boost_cfg->max_req_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_boost_time_10th_s\"", 21 + 2,
                              p_trac_pre_boost_cfg->min_boost_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_boost_10th_s\"", 19 + 2,
                              p_trac_pre_boost_cfg->t_fall_boost_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_eng_brake_10th_s\"", 23 + 2,
                              p_trac_pre_boost_cfg->t_rise_eng_brake_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_eng_brake_10th_s\"", 23 + 2,
                              p_trac_pre_boost_cfg->t_fall_eng_brake_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_cancel_10th_s\"", 20 + 2,
                              p_trac_pre_boost_cfg->t_fall_cancel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_final_accel_10th_s\"", 25 + 2,
                              p_trac_pre_boost_cfg->t_rise_final_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_final_accel_10th_s\"", 25 + 2,
                              p_trac_pre_boost_cfg->t_fall_final_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_rel_speed_dist_recov_kph\"", 28 + 2,
                              p_trac_pre_boost_cfg->min_rel_speed_dist_recov_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_rel_speed_dist_recov_kph\"", 28 + 2,
                              p_trac_pre_boost_cfg->max_rel_speed_dist_recov_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_recover_dist_s\"", 16 + 2,
                              p_trac_pre_boost_cfg->t_recover_dist_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rel_dec_prior_bst_jerk_100th_Gps\"", 32 + 2,
                              p_trac_pre_boost_cfg->rel_dec_prior_bst_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"reach_boost_jerk_100th_Gps\"", 26 + 2,
                              p_trac_pre_boost_cfg->reach_boost_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_act_dist_margin_m\"", 21 + 2,
                              p_trac_pre_boost_cfg->min_act_dist_margin_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_adj_trg_age_for_ttc_100th_s\"", 31 + 2,
                              p_trac_pre_boost_cfg->min_adj_trg_age_for_ttc_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_blinker_act_time_s\"", 22 + 2,
                              p_trac_pre_boost_cfg->max_blinker_act_time_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ttc_adj_trgt_act_10th_s\"", 27 + 2,
                              p_trac_pre_boost_cfg->min_ttc_adj_trgt_act_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_deact_aftr_fst_ln_chngd_10th_s\"", 32 + 2,
                              p_trac_pre_boost_cfg->t_deact_aftr_fst_ln_chngd_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_t_blnkr_off_to_deact_10th_s\"", 31 + 2,
                              p_trac_pre_boost_cfg->min_t_blnkr_off_to_deact_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"en_t_min_check_on_lne_chng_trg\"", 30 + 2,
                              p_trac_pre_boost_cfg->en_t_min_check_on_lne_chng_trg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_overide_t_for_rel_pb_10th_s\"", 31 + 2,
                              p_trac_pre_boost_cfg->max_overide_t_for_rel_pb_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_release_pb_overide_10th_s\"", 27 + 2,
                              p_trac_pre_boost_cfg->t_release_pb_overide_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"apply_delay_pd_during_slca\"", 26 + 2,
                              p_trac_pre_boost_cfg->apply_delay_pd_during_slca );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_in_dist_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_speed_in_dist_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_speed_in_dist_cfg_S* p_trac_speed_in_dist_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_arr_for_accel_kph\"", 19 + 2,
                                   &p_trac_speed_in_dist_cfg->v_arr_for_accel_kph[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_arr_10th_mpss\"", 19 + 2,
                                   &p_trac_speed_in_dist_cfg->accel_arr_10th_mpss[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_abs_decel_arr_10th_mpss\"", 27 + 2,
                                   &p_trac_speed_in_dist_cfg->min_abs_decel_arr_10th_mpss[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_delta_speed_for_accel\"", 28 + 2,
                              p_trac_speed_in_dist_cfg->enable_delta_speed_for_accel );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_accl_before_spd_in_dist_10th_s\"", 32 + 2,
                              p_trac_speed_in_dist_cfg->t_accl_before_spd_in_dist_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_accel_10th_s\"", 19 + 2,
                              p_trac_speed_in_dist_cfg->t_fall_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_speed_in_dist_cfg->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_accel_10th_s\"", 19 + 2,
                              p_trac_speed_in_dist_cfg->t_rise_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_decel_10th_s\"", 19 + 2,
                              p_trac_speed_in_dist_cfg->t_rise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_abs_decel_10th_mpss\"", 23 + 2,
                              p_trac_speed_in_dist_cfg->max_abs_decel_10th_mpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_lim_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_speed_lim_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_speed_lim_cfg_S* p_trac_speed_lim_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_in_dist_cfg\"", 17 + 2);

    JSON_EncTRAC_speed_in_dist_cfg_S( p, p_fill_info, FALSE,
                                      &p_trac_speed_lim_cfg->speed_in_dist_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"t_offset_lower_speed_lim_10th_s\"", 31 + 2,
                               p_trac_speed_lim_cfg->t_offset_lower_speed_lim_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pre_decel_time_10th_s\"", 21 + 2,
                              p_trac_speed_lim_cfg->pre_decel_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pre_decel_value_10th_mpss\"", 25 + 2,
                              p_trac_speed_lim_cfg->pre_decel_value_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_decel_pct_after_interrupt\"", 29 + 2,
                              p_trac_speed_lim_cfg->min_decel_pct_after_interrupt );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_set_speed_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_set_speed_cfg_S( u8 *p,
                                   struct SPOC_jsn_help_info_S* p_fill_info,
                                   const bool_T is_array_but_not_first_member,
                                   const struct TRAC_set_speed_cfg_S* p_trac_set_speed_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"host_spd_for_jerk\"", 17 + 2,
                                   &p_trac_set_speed_cfg->host_spd_for_jerk[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_1_100th_Gps\"", 31 + 2,
                                   &p_trac_set_speed_cfg->jerk_accel_drv_mode_1_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_2_100th_Gps\"", 31 + 2,
                                   &p_trac_set_speed_cfg->jerk_accel_drv_mode_2_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_3_100th_Gps\"", 31 + 2,
                                   &p_trac_set_speed_cfg->jerk_accel_drv_mode_3_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_4_100th_Gps\"", 31 + 2,
                                   &p_trac_set_speed_cfg->jerk_accel_drv_mode_4_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_5_100th_Gps\"", 31 + 2,
                                   &p_trac_set_speed_cfg->jerk_accel_drv_mode_5_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"abs_upper_lim_dv_for_brake_kph\"", 30 + 2,
                              p_trac_set_speed_cfg->abs_upper_lim_dv_for_brake_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"abs_upper_lim_dv_for_decel_kph\"", 30 + 2,
                              p_trac_set_speed_cfg->abs_upper_lim_dv_for_decel_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lower_lim_dv_for_accel_kph\"", 26 + 2,
                              p_trac_set_speed_cfg->lower_lim_dv_for_accel_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_accel_10th_s\"", 19 + 2,
                              p_trac_set_speed_cfg->t_rise_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_accel_10th_s\"", 19 + 2,
                              p_trac_set_speed_cfg->t_fall_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_init_decel_10th_s\"", 24 + 2,
                              p_trac_set_speed_cfg->t_fall_init_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_set_speed_cfg->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_init_dec_cout_10th_s\"", 27 + 2,
                              p_trac_set_speed_cfg->t_fall_init_dec_cout_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_cout_wo_trgt_100th_Gps\"", 27 + 2,
                              p_trac_set_speed_cfg->jerk_cout_wo_trgt_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_decel_10th_s\"", 19 + 2,
                              p_trac_set_speed_cfg->t_rise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steady_accel_10th_mpss\"", 22 + 2,
                              p_trac_set_speed_cfg->steady_accel_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_avoid_cc_accel\"", 21 + 2,
                              p_trac_set_speed_cfg->enable_avoid_cc_accel );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avoid_cc_accel_incr_flg\"", 23 + 2,
                              p_trac_set_speed_cfg->avoid_cc_accel_incr_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avoid_cc_accel_timeout_10th_s\"", 29 + 2,
                              p_trac_set_speed_cfg->avoid_cc_accel_timeout_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_avd_accl_cc_rel_pos_100th_Gps\"", 31 + 2,
                              p_trac_set_speed_cfg->j_avd_accl_cc_rel_pos_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_avd_accl_cc_rel_neg_100th_Gps\"", 31 + 2,
                              p_trac_set_speed_cfg->j_avd_accl_cc_rel_neg_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_avd_accl_cc_exit_100th_Gps\"", 28 + 2,
                              p_trac_set_speed_cfg->j_avd_accl_cc_exit_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_v_host_avd_accl_cc_kph\"", 26 + 2,
                              p_trac_set_speed_cfg->min_v_host_avd_accl_cc_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_curve_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_curve_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct TRAC_curve_cfg_S* p_trac_curve_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"road_width_for_max_lat_accel_cm\"", 31 + 2,
                                    &p_trac_curve_cfg->road_width_for_max_lat_accel_cm[0],
                                    6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_for_max_lat_accel_kph\"", 23 + 2,
                                   &p_trac_curve_cfg->v_for_max_lat_accel_kph[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_idx_1_10th_mpss\"", 29 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_idx_1_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_idx_2_10th_mpss\"", 29 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_idx_2_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_idx_3_10th_mpss\"", 29 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_idx_3_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_idx_4_10th_mpss\"", 29 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_idx_4_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_idx_5_10th_mpss\"", 29 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_idx_5_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_pacc_idx_1_10th_mpss\"", 32 + 2,
                                   &p_trac_curve_cfg->max_lat_acl_pacc_idx_1_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_pacc_idx_2_10th_mpss\"", 32 + 2,
                                   &p_trac_curve_cfg->max_lat_acl_pacc_idx_2_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_pacc_idx_3_10th_mpss\"", 32 + 2,
                                   &p_trac_curve_cfg->max_lat_acl_pacc_idx_3_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_pacc_idx_4_10th_mpss\"", 32 + 2,
                                   &p_trac_curve_cfg->max_lat_acl_pacc_idx_4_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_pacc_idx_5_10th_mpss\"", 32 + 2,
                                   &p_trac_curve_cfg->max_lat_acl_pacc_idx_5_10th_mpss[0],
                                   9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_accel_road_width_pct\"", 28 + 2,
                                   &p_trac_curve_cfg->max_lat_accel_road_width_pct[0],
                                   6 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"delta_v_arr_kph\"", 15 + 2,
                                   &p_trac_curve_cfg->delta_v_arr_kph[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_idx_1_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->accel_idx_1_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_idx_2_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->accel_idx_2_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_idx_3_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->accel_idx_3_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_idx_4_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->accel_idx_4_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accel_idx_5_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->accel_idx_5_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"decel_idx_1_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->decel_idx_1_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"decel_idx_2_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->decel_idx_2_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"decel_idx_3_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->decel_idx_3_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"decel_idx_4_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->decel_idx_4_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"decel_idx_5_10th_mpss\"", 21 + 2,
                                   &p_trac_curve_cfg->decel_idx_5_10th_mpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_accel_lcs_10th_mpss\"", 27 + 2,
                              p_trac_curve_cfg->max_lat_accel_lcs_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_accel_lcs_fac_10th\"", 26 + 2,
                              p_trac_curve_cfg->max_lat_accel_lcs_fac_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_accel_road_class_pct\"", 28 + 2,
                              p_trac_curve_cfg->max_lat_accel_road_class_pct );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_accel_10th_s\"", 19 + 2,
                              p_trac_curve_cfg->t_rise_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_accel_10th_s\"", 19 + 2,
                              p_trac_curve_cfg->t_fall_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_decel_10th_s\"", 19 + 2,
                              p_trac_curve_cfg->t_rise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_curve_cfg->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_react_curve_start_end_10th_s\"", 30 + 2,
                              p_trac_curve_cfg->t_react_curve_start_end_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dv_to_act_kph\"", 17 + 2,
                              p_trac_curve_cfg->min_dv_to_act_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_highway_ramp_spd_kph\"", 24 + 2,
                              p_trac_curve_cfg->min_highway_ramp_spd_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"allow_accel\"", 11 + 2,
                              p_trac_curve_cfg->allow_accel );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_curr_curve_by_override\"", 30 + 2,
                              p_trac_curve_cfg->disable_curr_curve_by_override );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_max_lat_accel_lcs\"", 24 + 2,
                              p_trac_curve_cfg->enable_max_lat_accel_lcs );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_lat_accel_lcs_switch\"", 24 + 2,
                              p_trac_curve_cfg->max_lat_accel_lcs_switch );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_gen_act_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct TRAC_stop_gen_act_cfg_S* p_trac_stop_gen_act_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_speed_stopng_10th_mps\"", 25 + 2,
                              p_trac_stop_gen_act_cfg->min_speed_stopng_10th_mps );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_rel_speed_act_stopng_10th_mps\"", 33 + 2,
                               p_trac_stop_gen_act_cfg->max_rel_speed_act_stopng_10th_mps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_behavior_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_gen_behavior_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct TRAC_stop_gen_behavior_cfg_S* p_trac_stop_gen_behavior_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"crawl_j_rel_dcl_v_host_tbl\"", 26 + 2,
                                   &p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_v_host_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"crawl_j_rel_dcl_a_trgt_10th_tbl\"", 31 + 2,
                                    &p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_a_trgt_10th_tbl[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"crawl_j_rel_dcl_10th_a0_tbl\"", 27 + 2,
                                   &p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_10th_a0_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"crawl_j_rel_dcl_10th_a1_tbl\"", 27 + 2,
                                   &p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_10th_a1_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_stat_trgt_10th_s\"", 23 + 2,
                              p_trac_stop_gen_behavior_cfg->t_rise_stat_trgt_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_stat_trgt_10th_s\"", 23 + 2,
                              p_trac_stop_gen_behavior_cfg->t_fall_stat_trgt_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_release_to_eng_brk_10th_s\"", 27 + 2,
                              p_trac_stop_gen_behavior_cfg->t_release_to_eng_brk_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"inital_deceleration_cmps\"", 24 + 2,
                              p_trac_stop_gen_behavior_cfg->inital_deceleration_cmps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"stopping_margin_cm\"", 18 + 2,
                              p_trac_stop_gen_behavior_cfg->stopping_margin_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"final_stop_brk_cmpss\"", 20 + 2,
                              p_trac_stop_gen_behavior_cfg->final_stop_brk_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_abs_decel_at_stat_trg_cmpss\"", 31 + 2,
                              p_trac_stop_gen_behavior_cfg->min_abs_decel_at_stat_trg_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crawl_normal_jerk\"", 17 + 2,
                              p_trac_stop_gen_behavior_cfg->crawl_normal_jerk );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"final_stop_time_10th_s\"", 22 + 2,
                              p_trac_stop_gen_behavior_cfg->final_stop_time_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crawl_crit_brake_jerk\"", 21 + 2,
                              p_trac_stop_gen_behavior_cfg->crawl_crit_brake_jerk );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"crawl_towards_stat_trgt_jerk\"", 28 + 2,
                              p_trac_stop_gen_behavior_cfg->crawl_towards_stat_trgt_jerk );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"def_dist_margin_decr_fact_100th\"", 31 + 2,
                              p_trac_stop_gen_behavior_cfg->def_dist_margin_decr_fact_100th );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_act_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct TRAC_stop_no_stat_trg_act_cfg_S* p_trac_stop_no_stat_trg_act_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"trgt_v_for_max_trgt_a_10th_mps\"", 30 + 2,
                                   &p_trac_stop_no_stat_trg_act_cfg->trgt_v_for_max_trgt_a_10th_mps[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"trgt_max_accel_arr_10th_mpss\"", 28 + 2,
                                    &p_trac_stop_no_stat_trg_act_cfg->trgt_max_accel_arr_10th_mpss[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_trgt_speed_stopng_10th_mps\"", 30 + 2,
                              p_trac_stop_no_stat_trg_act_cfg->max_trgt_speed_stopng_10th_mps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_bhr_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_bhr_cfg_S( u8 *p,
                                              struct SPOC_jsn_help_info_S* p_fill_info,
                                              const bool_T is_array_but_not_first_member,
                                              const struct TRAC_stop_no_stat_trg_bhr_cfg_S* p_trac_stop_no_stat_trg_bhr_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_brake_trgt_10th_s\"", 24 + 2,
                              p_trac_stop_no_stat_trg_bhr_cfg->t_rise_brake_trgt_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_brake_trgt_10th_s\"", 24 + 2,
                              p_trac_stop_no_stat_trg_bhr_cfg->t_fall_brake_trgt_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_deact_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_no_stat_trg_deact_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct TRAC_stop_no_stat_trg_deact_S* p_trac_stop_no_stat_trg_deact )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"stop_deact_on_dist_vel_kph\"", 26 + 2,
                                   &p_trac_stop_no_stat_trg_deact->stop_deact_on_dist_vel_kph[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"stop_deact_on_dist_m\"", 20 + 2,
                                   &p_trac_stop_no_stat_trg_deact->stop_deact_on_dist_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"max_rel_speed_stopng_10th_mps\"", 29 + 2,
                               p_trac_stop_no_stat_trg_deact->max_rel_speed_stopng_10th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"target_accel_hyst_cmpss\"", 23 + 2,
                              p_trac_stop_no_stat_trg_deact->target_accel_hyst_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"min_dv_deact_stop_10th_mps\"", 26 + 2,
                               p_trac_stop_no_stat_trg_deact->min_dv_deact_stop_10th_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_deact_stop_on_v_trg_m\"", 30 + 2,
                              p_trac_stop_no_stat_trg_deact->max_dist_deact_stop_on_v_trg_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"deact_stop_on_v_trg_hyst_kph\"", 28 + 2,
                              p_trac_stop_no_stat_trg_deact->deact_stop_on_v_trg_hyst_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_deact_stop_on_v_trg_100th_s\"", 29 + 2,
                              p_trac_stop_no_stat_trg_deact->t_deact_stop_on_v_trg_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_deact_stop_on_a_trg_100th_s\"", 29 + 2,
                              p_trac_stop_no_stat_trg_deact->t_deact_stop_on_a_trg_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_deact_stop_on_dist_10th_s\"", 27 + 2,
                              p_trac_stop_no_stat_trg_deact->t_deact_stop_on_dist_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_min_dist_for_trg_accel_10th_s\"", 31 + 2,
                              p_trac_stop_no_stat_trg_deact->t_min_dist_for_trg_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_d_dist_for_trg_accel_10th_m\"", 31 + 2,
                              p_trac_stop_no_stat_trg_deact->min_d_dist_for_trg_accel_10th_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stopping_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct TRAC_stopping_cfg_S* p_trac_stopping_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_stop_act\"", 12 + 2);

    JSON_EncTRAC_stop_gen_act_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_stopping_cfg->gen_stop_act );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_stop_behavior\"", 17 + 2);

    JSON_EncTRAC_stop_gen_behavior_cfg_S( p, p_fill_info, FALSE,
                                          &p_trac_stopping_cfg->gen_stop_behavior );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_trgt_stop_act\"", 22 + 2);

    JSON_EncTRAC_stop_no_stat_trg_act_cfg_S( p, p_fill_info, FALSE,
                                             &p_trac_stopping_cfg->non_stat_trgt_stop_act );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_trgt_stop_behavior\"", 27 + 2);

    JSON_EncTRAC_stop_no_stat_trg_bhr_cfg_S( p, p_fill_info, FALSE,
                                             &p_trac_stopping_cfg->non_stat_trgt_stop_behavior );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_stop_deact\"", 19 + 2);

    JSON_EncTRAC_stop_no_stat_trg_deact_S( p, p_fill_info, FALSE,
                                           &p_trac_stopping_cfg->non_stat_stop_deact );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_veh_plan_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_veh_plan_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct TRAC_veh_plan_S* p_trac_veh_plan )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"j_rel_init_dcl_v_host_tbl\"", 25 + 2,
                                   &p_trac_veh_plan->j_rel_init_dcl_v_host_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"j_rel_init_dcl_a_trgt_10th_tbl\"", 30 + 2,
                                    &p_trac_veh_plan->j_rel_init_dcl_a_trgt_10th_tbl[0],
                                    2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"j_rel_init_dcl_10th_a0_tbl\"", 26 + 2,
                                   &p_trac_veh_plan->j_rel_init_dcl_10th_a0_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"j_rel_init_dcl_10th_a1_tbl\"", 26 + 2,
                                   &p_trac_veh_plan->j_rel_init_dcl_10th_a1_tbl[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"d_dist_catchup_arr_m\"", 20 + 2,
                                   &p_trac_veh_plan->d_dist_catchup_arr_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph_idx1\"", 26 + 2,
                                   &p_trac_veh_plan->v_rel_catchup_arr_kph_idx1[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph_idx2\"", 26 + 2,
                                   &p_trac_veh_plan->v_rel_catchup_arr_kph_idx2[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph_idx3\"", 26 + 2,
                                   &p_trac_veh_plan->v_rel_catchup_arr_kph_idx3[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph_idx4\"", 26 + 2,
                                   &p_trac_veh_plan->v_rel_catchup_arr_kph_idx4[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph_idx5\"", 26 + 2,
                                   &p_trac_veh_plan->v_rel_catchup_arr_kph_idx5[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"min_v_host_catchup_arr_kph\"", 26 + 2,
                                   &p_trac_veh_plan->min_v_host_catchup_arr_kph[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"dist_min_v_host_catchup_arr_m\"", 29 + 2,
                                   &p_trac_veh_plan->dist_min_v_host_catchup_arr_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"d_dist_for_elasticity_arr\"", 25 + 2,
                                    &p_trac_veh_plan->d_dist_for_elasticity_arr[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi8( p, p_fill_info, member_id,
                                    "\"percentage_elasticity_arr\"", 25 + 2,
                                    &p_trac_veh_plan->percentage_elasticity_arr[0],
                                    4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"dist_div_spd_arr_10th_s\"", 23 + 2,
                                   &p_trac_veh_plan->dist_div_spd_arr_10th_s[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"fast_cutin_decel_arr_cmpss\"", 26 + 2,
                                   &p_trac_veh_plan->fast_cutin_decel_arr_cmpss[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_dist_recov_arr_kph\"", 24 + 2,
                                   &p_trac_veh_plan->v_rel_dist_recov_arr_kph[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_final_accel_arr_10th_mps\"", 30 + 2,
                                   &p_trac_veh_plan->v_rel_final_accel_arr_10th_mps[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"final_accel_arr_cmpss\"", 21 + 2,
                                   &p_trac_veh_plan->final_accel_arr_cmpss[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"new_trg_act_diff_dist_m\"", 23 + 2,
                                   &p_trac_veh_plan->new_trg_act_diff_dist_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"spd_new_trg_act_diff_dist\"", 25 + 2,
                                   &p_trac_veh_plan->spd_new_trg_act_diff_dist[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"host_speed_for_jerk\"", 19 + 2,
                                   &p_trac_veh_plan->host_speed_for_jerk[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_1_100th_Gps\"", 31 + 2,
                                   &p_trac_veh_plan->jerk_accel_drv_mode_1_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_2_100th_Gps\"", 31 + 2,
                                   &p_trac_veh_plan->jerk_accel_drv_mode_2_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_3_100th_Gps\"", 31 + 2,
                                   &p_trac_veh_plan->jerk_accel_drv_mode_3_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_4_100th_Gps\"", 31 + 2,
                                   &p_trac_veh_plan->jerk_accel_drv_mode_4_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"jerk_accel_drv_mode_5_100th_Gps\"", 31 + 2,
                                   &p_trac_veh_plan->jerk_accel_drv_mode_5_100th_Gps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_accel_normal_10th_s\"", 26 + 2,
                              p_trac_veh_plan->t_fall_accel_normal_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_veh_plan->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_decel_10th_s\"", 19 + 2,
                              p_trac_veh_plan->t_rise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_final_accel_10th_s\"", 25 + 2,
                              p_trac_veh_plan->t_rise_final_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_final_accel_10th_s\"", 25 + 2,
                              p_trac_veh_plan->t_fall_final_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_init_decel_10th_s\"", 24 + 2,
                              p_trac_veh_plan->t_fall_init_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"time_to_recover_dist_s\"", 22 + 2,
                              p_trac_veh_plan->time_to_recover_dist_s );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"min_v_rel_fast_cutin_kph\"", 24 + 2,
                               p_trac_veh_plan->min_v_rel_fast_cutin_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_allowed_elast_dist_m\"", 24 + 2,
                              p_trac_veh_plan->min_allowed_elast_dist_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_v_rel_dist_recov_kph\"", 24 + 2,
                              p_trac_veh_plan->max_v_rel_dist_recov_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_v_rel_dist_recov_kph\"", 24 + 2,
                              p_trac_veh_plan->min_v_rel_dist_recov_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_min_decel_10th_s\"", 18 + 2,
                              p_trac_veh_plan->t_min_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timegap_change_accel_cmpss\"", 26 + 2,
                              p_trac_veh_plan->timegap_change_accel_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_t_strt_after_stndstl_10th_s\"", 31 + 2,
                              p_trac_veh_plan->max_t_strt_after_stndstl_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"timegap_change_decel_cmpss\"", 26 + 2,
                              p_trac_veh_plan->timegap_change_decel_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_brake_cmpss\"", 15 + 2,
                              p_trac_veh_plan->min_brake_cmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_init_v_starting_kph\"", 23 + 2,
                              p_trac_veh_plan->max_init_v_starting_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_t_catchup_low_spd_10th_s\"", 28 + 2,
                              p_trac_veh_plan->max_t_catchup_low_spd_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_duration_low_age_10th_s\"", 27 + 2,
                              p_trac_veh_plan->max_duration_low_age_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_host_speed_low_age_kph\"", 26 + 2,
                              p_trac_veh_plan->min_host_speed_low_age_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_timegap_low_age_10th_s\"", 26 + 2,
                              p_trac_veh_plan->min_timegap_low_age_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_old_primary_spd_low_age_kph\"", 31 + 2,
                              p_trac_veh_plan->min_old_primary_spd_low_age_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_stable_spd_low_age\"", 27 + 2,
                              p_trac_veh_plan->max_dist_stable_spd_low_age );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_a_stable_low_age_10th_mpss\"", 30 + 2,
                              p_trac_veh_plan->max_a_stable_low_age_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_cutout_time_low_age_10th_s\"", 30 + 2,
                              p_trac_veh_plan->max_cutout_time_low_age_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ttc_low_age_s\"", 17 + 2,
                              p_trac_veh_plan->min_ttc_low_age_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"des_dist_offset_low_age\"", 23 + 2,
                              p_trac_veh_plan->des_dist_offset_low_age );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_avoid_acc_accel\"", 22 + 2,
                              p_trac_veh_plan->enable_avoid_acc_accel );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_v_host_avd_accl_acc_kph\"", 27 + 2,
                              p_trac_veh_plan->min_v_host_avd_accl_acc_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avoid_acc_accel_timeout_10th_s\"", 30 + 2,
                              p_trac_veh_plan->avoid_acc_accel_timeout_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avoid_acc_accel_incr_flg\"", 24 + 2,
                              p_trac_veh_plan->avoid_acc_accel_incr_flg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_avd_accl_acc_rel_pos_100th_Gps\"", 32 + 2,
                              p_trac_veh_plan->j_avd_accl_acc_rel_pos_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_avd_accl_acc_rel_neg_100th_Gps\"", 32 + 2,
                              p_trac_veh_plan->j_avd_accl_acc_rel_neg_100th_Gps );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ext_request_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_ext_request_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct TRAC_ext_request_S* p_trac_ext_request )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_raise_decel_10th_s\"", 20 + 2,
                              p_trac_ext_request->t_raise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_ext_request->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_init_accel_10th_s\"", 24 + 2,
                              p_trac_ext_request->t_fall_init_accel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"delta_decel_trigger_10th_mpss\"", 29 + 2,
                              p_trac_ext_request->delta_decel_trigger_10th_mpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_undertake_prev_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_undertake_prev_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct TRAC_undertake_prev_S* p_trac_undertake_prev )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"t_react_trg_disappeared_ovrde_s\"", 31 + 2,
                               p_trac_undertake_prev->t_react_trg_disappeared_ovrde_s );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"delta_dist_act_arr_m\"", 20 + 2,
                                   &p_trac_undertake_prev->delta_dist_act_arr_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_for_delta_dist_arr_kph\"", 24 + 2,
                                   &p_trac_undertake_prev->v_for_delta_dist_arr_kph[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_10th_mpss\"", 19 + 2,
                                   &p_trac_undertake_prev->max_decel_10th_mpss[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"d_dist_catchup_arr_m\"", 20 + 2,
                                   &p_trac_undertake_prev->d_dist_catchup_arr_m[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_catchup_arr_kph\"", 21 + 2,
                                   &p_trac_undertake_prev->v_rel_catchup_arr_kph[0],
                                   2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ego_speed_act_kph\"", 21 + 2,
                              p_trac_undertake_prev->min_ego_speed_act_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ego_speed_offset_kph\"", 24 + 2,
                              p_trac_undertake_prev->min_ego_speed_offset_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_trgt_speed_kph\"", 18 + 2,
                              p_trac_undertake_prev->min_trgt_speed_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_trgt_speed_offset_kph\"", 25 + 2,
                              p_trac_undertake_prev->min_trgt_speed_offset_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_init_decel_10th_s\"", 24 + 2,
                              p_trac_undertake_prev->t_fall_init_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_accel_normal_10th_s\"", 26 + 2,
                              p_trac_undertake_prev->t_fall_accel_normal_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ttc_min_for_act_10th_s\"", 22 + 2,
                              p_trac_undertake_prev->ttc_min_for_act_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_decel_10th_s\"", 19 + 2,
                              p_trac_undertake_prev->t_rise_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_decel_10th_s\"", 19 + 2,
                              p_trac_undertake_prev->t_fall_decel_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"goal_dist_offset_act_10th_m\"", 27 + 2,
                              p_trac_undertake_prev->goal_dist_offset_act_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"avd_utp_if_no_brk_in_time_posbl\"", 31 + 2,
                              p_trac_undertake_prev->avd_utp_if_no_brk_in_time_posbl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_t_catchup_low_spd_10th_s\"", 28 + 2,
                              p_trac_undertake_prev->max_t_catchup_low_spd_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"deselect_dist_10th_m\"", 20 + 2,
                              p_trac_undertake_prev->deselect_dist_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"jerk_accel_100th_Gps\"", 20 + 2,
                              p_trac_undertake_prev->jerk_accel_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_release_after_abort_100th_Gps\"", 31 + 2,
                              p_trac_undertake_prev->j_release_after_abort_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"j_pos_after_abort_100th_Gps\"", 27 + 2,
                              p_trac_undertake_prev->j_pos_after_abort_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_override_logic\"", 21 + 2,
                              p_trac_undertake_prev->enable_override_logic );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_override_after_react\"", 27 + 2,
                              p_trac_undertake_prev->enable_override_after_react );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_desired_speed_kph\"", 21 + 2,
                              p_trac_undertake_prev->min_desired_speed_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_constr_area_obj_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_constr_area_obj_cfg_S( u8 *p,
                                         struct SPOC_jsn_help_info_S* p_fill_info,
                                         const bool_T is_array_but_not_first_member,
                                         const struct TRAC_constr_area_obj_cfg_S* p_trac_constr_area_obj_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"activation\"", 10 + 2);

    JSON_EncTRAC_stop_gen_act_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_constr_area_obj_cfg->activation );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"behavior\"", 8 + 2);

    JSON_EncTRAC_stop_gen_behavior_cfg_S( p, p_fill_info, FALSE,
                                          &p_trac_constr_area_obj_cfg->behavior );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_dist_cm\"", 12 + 2,
                               p_trac_constr_area_obj_cfg->stop_dist_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_10th_mpss\"", 19 + 2,
                                   &p_trac_constr_area_obj_cfg->max_decel_10th_mpss[0],
                                   7 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pedestrian_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_pedestrian_stopping_cfg_S( u8 *p,
                                             struct SPOC_jsn_help_info_S* p_fill_info,
                                             const bool_T is_array_but_not_first_member,
                                             const struct TRAC_pedestrian_stopping_cfg_S* p_trac_pedestrian_stopping_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_activation\"", 14 + 2);

    JSON_EncTRAC_stop_gen_act_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_pedestrian_stopping_cfg->gen_activation );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_activation\"", 19 + 2);

    JSON_EncTRAC_stop_no_stat_trg_act_cfg_S( p, p_fill_info, FALSE,
                                             &p_trac_pedestrian_stopping_cfg->non_stat_activation );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_deactivation\"", 21 + 2);

    JSON_EncTRAC_stop_no_stat_trg_deact_S( p, p_fill_info, FALSE,
                                           &p_trac_pedestrian_stopping_cfg->non_stat_deactivation );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_behavior\"", 12 + 2);

    JSON_EncTRAC_stop_gen_behavior_cfg_S( p, p_fill_info, FALSE,
                                          &p_trac_pedestrian_stopping_cfg->gen_behavior );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"non_stat_behavior\"", 17 + 2);

    JSON_EncTRAC_stop_no_stat_trg_bhr_cfg_S( p, p_fill_info, FALSE,
                                             &p_trac_pedestrian_stopping_cfg->non_stat_behavior );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"stop_dist_cm\"", 12 + 2,
                               p_trac_pedestrian_stopping_cfg->stop_dist_cm );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_decel_10th_mpss\"", 19 + 2,
                                   &p_trac_pedestrian_stopping_cfg->max_decel_10th_mpss[0],
                                   7 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_walking_pedestrian_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_walking_pedestrian_cfg_S( u8 *p,
                                            struct SPOC_jsn_help_info_S* p_fill_info,
                                            const bool_T is_array_but_not_first_member,
                                            const struct TRAC_walking_pedestrian_cfg_S* p_trac_walking_pedestrian_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_cfg\"", 7 + 2);

    JSON_EncTRAC_veh_plan_S( p, p_fill_info, FALSE,
                             &p_trac_walking_pedestrian_cfg->gen_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_factor\"", 16 + 2,
                                   &p_trac_walking_pedestrian_cfg->max_accel_factor[0],
                                   5 );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ajd_lane_trgt_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_ajd_lane_trgt_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_ajd_lane_trgt_cfg_S* p_trac_ajd_lane_trgt_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"gen_cfg\"", 7 + 2);

    JSON_EncTRAC_veh_plan_S( p, p_fill_info, FALSE,
                             &p_trac_ajd_lane_trgt_cfg->gen_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_factor\"", 16 + 2,
                                   &p_trac_ajd_lane_trgt_cfg->max_accel_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_ttc_to_act_10th_s\"", 21 + 2,
                              p_trac_ajd_lane_trgt_cfg->min_ttc_to_act_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_t_no_elc_to_act_10th_s\"", 26 + 2,
                              p_trac_ajd_lane_trgt_cfg->min_t_no_elc_to_act_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_crossing_target_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_crossing_target_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct TRAC_crossing_target_S* p_trac_crossing_target )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_ego_spd_kph\"", 15 + 2,
                              p_trac_crossing_target->max_ego_spd_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_fall_brake_cross_trgt_10th_s\"", 30 + 2,
                              p_trac_crossing_target->t_fall_brake_cross_trgt_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_brake_cross_trgt_10th_s\"", 30 + 2,
                              p_trac_crossing_target->t_rise_brake_cross_trgt_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_dist_margin_10th_m\"", 25 + 2,
                              p_trac_crossing_target->safety_dist_margin_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safety_time_margin_10th_s\"", 25 + 2,
                              p_trac_crossing_target->safety_time_margin_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_v_goal_kph\"", 14 + 2,
                              p_trac_crossing_target->min_v_goal_kph );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_gen_intersect_cfg_S( u8 *p,
                                       struct SPOC_jsn_help_info_S* p_fill_info,
                                       const bool_T is_array_but_not_first_member,
                                       const struct TRAC_gen_intersect_cfg_S* p_trac_gen_intersect_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_wheel_big_th_deg\"", 22 + 2,
                              p_trac_gen_intersect_cfg->steer_wheel_big_th_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"delta_swa_deact_deg\"", 19 + 2,
                              p_trac_gen_intersect_cfg->delta_swa_deact_deg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_min_steer_wheel_deact_10th_s\"", 30 + 2,
                              p_trac_gen_intersect_cfg->t_min_steer_wheel_deact_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_pred_acc_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_gen_pred_acc_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct TRAC_gen_pred_acc_cfg_S* p_trac_gen_pred_acc_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_in_dist_cfg\"", 17 + 2);

    JSON_EncTRAC_speed_in_dist_cfg_S( p, p_fill_info, FALSE,
                                      &p_trac_gen_pred_acc_cfg->speed_in_dist_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"offset_dist\"", 11 + 2,
                              p_trac_gen_pred_acc_cfg->offset_dist );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"v_goal_kph\"", 10 + 2,
                              p_trac_gen_pred_acc_cfg->v_goal_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"v_goal_mph\"", 10 + 2,
                              p_trac_gen_pred_acc_cfg->v_goal_mph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"disable_by_ovrde\"", 16 + 2,
                              p_trac_gen_pred_acc_cfg->disable_by_ovrde );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"ovr_min_host_spd_kph\"", 20 + 2,
                              p_trac_gen_pred_acc_cfg->ovr_min_host_spd_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_gps_inaccuracy_10th_s\"", 23 + 2,
                              p_trac_gen_pred_acc_cfg->t_gps_inaccuracy_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"pre_decel_value_10th_mpss\"", 25 + 2,
                              p_trac_gen_pred_acc_cfg->pre_decel_value_10th_mpss );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_giveway_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_giveway_intersect_cfg_S( u8 *p,
                                           struct SPOC_jsn_help_info_S* p_fill_info,
                                           const bool_T is_array_but_not_first_member,
                                           const struct TRAC_giveway_intersect_cfg_S* p_trac_giveway_intersect_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_giveway_intersect_cfg->pred_acc_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_stop_intersect_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct TRAC_stop_intersect_cfg_S* p_trac_stop_intersect_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_stop_intersect_cfg->pred_acc_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_xcross_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_xcross_intersect_cfg_S( u8 *p,
                                          struct SPOC_jsn_help_info_S* p_fill_info,
                                          const bool_T is_array_but_not_first_member,
                                          const struct TRAC_xcross_intersect_cfg_S* p_trac_xcross_intersect_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_xcross_intersect_cfg->pred_acc_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_min_blinker_10th_s\"", 20 + 2,
                              p_trac_xcross_intersect_cfg->t_min_blinker_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_toll_booth_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_toll_booth_cfg_S( u8 *p,
                                    struct SPOC_jsn_help_info_S* p_fill_info,
                                    const bool_T is_array_but_not_first_member,
                                    const struct TRAC_toll_booth_cfg_S* p_trac_toll_booth_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_toll_booth_cfg->pred_acc_cfg );
#endif


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_roundabouts_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_roundabouts_cfg_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct TRAC_roundabouts_cfg_S* p_trac_roundabouts_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_roundabouts_cfg->pred_acc_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_lat_acl_rndbt_10th_mpss\"", 27 + 2,
                                   &p_trac_roundabouts_cfg->max_lat_acl_rndbt_10th_mpss[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_crv_pln_ihbt_aftr_rndb_10th_s\"", 31 + 2,
                              p_trac_roundabouts_cfg->t_crv_pln_ihbt_aftr_rndb_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"roundabout_entered_dist_thr\"", 27 + 2,
                              p_trac_roundabouts_cfg->roundabout_entered_dist_thr );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"safe_dist_offset_perc\"", 21 + 2,
                              p_trac_roundabouts_cfg->safe_dist_offset_perc );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_extracted_roundabout_spd\"", 29 + 2,
                              p_trac_roundabouts_cfg->enbl_extracted_roundabout_spd );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enbl_deactv_by_blinker_roundabout\"", 33 + 2,
                              p_trac_roundabouts_cfg->enbl_deactv_by_blinker_roundabout );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_thr_el_range_for_exit_10th\"", 28 + 2,
                              p_trac_roundabouts_cfg->t_thr_el_range_for_exit_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"el_range_for_entry_thr\"", 22 + 2,
                              p_trac_roundabouts_cfg->el_range_for_entry_thr );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"el_range_for_exit_thr\"", 21 + 2,
                              p_trac_roundabouts_cfg->el_range_for_exit_thr );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"v_thr_for_override_kph\"", 22 + 2,
                              p_trac_roundabouts_cfg->v_thr_for_override_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_thr_rndbt_approach_10th_s\"", 27 + 2,
                              p_trac_roundabouts_cfg->t_thr_rndbt_approach_10th_s );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_hwe_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_hwe_cfg_S( u8 *p,
                             struct SPOC_jsn_help_info_S* p_fill_info,
                             const bool_T is_array_but_not_first_member,
                             const struct TRAC_hwe_cfg_S* p_trac_hwe_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pred_acc_cfg\"", 12 + 2);

    JSON_EncTRAC_gen_pred_acc_cfg_S( p, p_fill_info, FALSE,
                                     &p_trac_hwe_cfg->pred_acc_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_2_step_approach\"", 22 + 2,
                              p_trac_hwe_cfg->enable_2_step_approach );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"speed_offset_perc_step_1\"", 24 + 2,
                              p_trac_hwe_cfg->speed_offset_perc_step_1 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_min_hw_exit_active_10th_s\"", 27 + 2,
                              p_trac_hwe_cfg->t_min_hw_exit_active_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_thr_since_end_of_elc_10th\"", 27 + 2,
                              p_trac_hwe_cfg->t_thr_since_end_of_elc_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_hwe_dist_for_elc_window_10m\"", 31 + 2,
                              p_trac_hwe_cfg->min_hwe_dist_for_elc_window_10m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void JSON_EncTRAC_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct TRAC_cfg_S* p_trac_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pre_boost_cfg\"", 13 + 2);

    JSON_EncTRAC_pre_boost_cfg_S( p, p_fill_info, FALSE,
                                  &p_trac_cfg->pre_boost_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"speed_lim_cfg\"", 13 + 2);

    JSON_EncTRAC_speed_lim_cfg_S( p, p_fill_info, FALSE,
                                  &p_trac_cfg->speed_lim_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"set_speed_cfg\"", 13 + 2);

    JSON_EncTRAC_set_speed_cfg_S( p, p_fill_info, FALSE,
                                  &p_trac_cfg->set_speed_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"curve_cfg\"", 9 + 2);

    JSON_EncTRAC_curve_cfg_S( p, p_fill_info, FALSE,
                              &p_trac_cfg->curve_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"stopping_cfg\"", 12 + 2);

    JSON_EncTRAC_stopping_cfg_S( p, p_fill_info, FALSE,
                                 &p_trac_cfg->stopping_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"veh_plan_cfg\"", 12 + 2);

    JSON_EncTRAC_veh_plan_S( p, p_fill_info, FALSE,
                             &p_trac_cfg->veh_plan_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ext_request_cfg\"", 15 + 2);

    JSON_EncTRAC_ext_request_S( p, p_fill_info, FALSE,
                                &p_trac_cfg->ext_request_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"undertake_prev_cfg\"", 18 + 2);

    JSON_EncTRAC_undertake_prev_S( p, p_fill_info, FALSE,
                                   &p_trac_cfg->undertake_prev_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"construction_area_cfg\"", 21 + 2);

    JSON_EncTRAC_constr_area_obj_cfg_S( p, p_fill_info, FALSE,
                                        &p_trac_cfg->construction_area_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"pedestrian_stopping_cfg\"", 23 + 2);

    JSON_EncTRAC_pedestrian_stopping_cfg_S( p, p_fill_info, FALSE,
                                            &p_trac_cfg->pedestrian_stopping_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"walking_pedestrian_cfg\"", 22 + 2);

    JSON_EncTRAC_walking_pedestrian_cfg_S( p, p_fill_info, FALSE,
                                           &p_trac_cfg->walking_pedestrian_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"adj_lane_trgt_cfg\"", 17 + 2);

    JSON_EncTRAC_ajd_lane_trgt_cfg_S( p, p_fill_info, FALSE,
                                      &p_trac_cfg->adj_lane_trgt_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"crossing_target_cfg\"", 19 + 2);

    JSON_EncTRAC_crossing_target_S( p, p_fill_info, FALSE,
                                    &p_trac_cfg->crossing_target_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"generic_intersect_cfg\"", 21 + 2);

    JSON_EncTRAC_gen_intersect_cfg_S( p, p_fill_info, FALSE,
                                      &p_trac_cfg->generic_intersect_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"giveway_intersect_cfg\"", 21 + 2);

    JSON_EncTRAC_giveway_intersect_cfg_S( p, p_fill_info, FALSE,
                                          &p_trac_cfg->giveway_intersect_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"stop_intersect_cfg\"", 18 + 2);

    JSON_EncTRAC_stop_intersect_cfg_S( p, p_fill_info, FALSE,
                                       &p_trac_cfg->stop_intersect_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"x_cross_intersect_cfg\"", 21 + 2);

    JSON_EncTRAC_xcross_intersect_cfg_S( p, p_fill_info, FALSE,
                                         &p_trac_cfg->x_cross_intersect_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"toll_booth_intersect_cfg\"", 24 + 2);

    JSON_EncTRAC_toll_booth_cfg_S( p, p_fill_info, FALSE,
                                   &p_trac_cfg->toll_booth_intersect_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"roundabout_cfg\"", 14 + 2);

    JSON_EncTRAC_roundabouts_cfg_S( p, p_fill_info, FALSE,
                                    &p_trac_cfg->roundabout_cfg );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"hwe_cfg\"", 7 + 2);

    JSON_EncTRAC_hwe_cfg_S( p, p_fill_info, FALSE,
                            &p_trac_cfg->hwe_cfg );
#endif

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx0_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx0_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx1_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx1_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx2_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx2_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx3_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx3_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx4_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx4_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx5_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx5_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx6_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx6_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_idx7_cm\"", 20 + 2,
                                    &p_trac_cfg->desired_dist_idx7_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_utp_cm\"", 19 + 2,
                                    &p_trac_cfg->desired_dist_utp_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"desired_dist_adj_lne_trgt_cm\"", 28 + 2,
                                    &p_trac_cfg->desired_dist_adj_lne_trgt_cm[0],
                                    8 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_acc_idx1_mmpss\"", 24 + 2,
                                    &p_trac_cfg->max_accel_acc_idx1_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_acc_idx2_mmpss\"", 24 + 2,
                                    &p_trac_cfg->max_accel_acc_idx2_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_acc_idx3_mmpss\"", 24 + 2,
                                    &p_trac_cfg->max_accel_acc_idx3_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_acc_idx4_mmpss\"", 24 + 2,
                                    &p_trac_cfg->max_accel_acc_idx4_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_acc_idx5_mmpss\"", 24 + 2,
                                    &p_trac_cfg->max_accel_acc_idx5_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_cc_idx1_mmpss\"", 23 + 2,
                                    &p_trac_cfg->max_accel_cc_idx1_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_cc_idx2_mmpss\"", 23 + 2,
                                    &p_trac_cfg->max_accel_cc_idx2_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_cc_idx3_mmpss\"", 23 + 2,
                                    &p_trac_cfg->max_accel_cc_idx3_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_cc_idx4_mmpss\"", 23 + 2,
                                    &p_trac_cfg->max_accel_cc_idx4_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_accel_cc_idx5_mmpss\"", 23 + 2,
                                    &p_trac_cfg->max_accel_cc_idx5_mmpss[0],
                                    7 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_accel_ext_autorest_mmpss\"", 28 + 2,
                               p_trac_cfg->max_accel_ext_autorest_mmpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"starting_jerk_pedestrian_mmpsss\"", 31 + 2,
                               p_trac_cfg->starting_jerk_pedestrian_mmpsss );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"max_decel_acc_mmpss\"", 19 + 2,
                                     &p_trac_cfg->max_decel_acc_mmpss[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"max_decel_cc_mmpss\"", 18 + 2,
                                     &p_trac_cfg->max_decel_cc_mmpss[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"max_neg_jerk_arr_mmsss\"", 22 + 2,
                                     &p_trac_cfg->max_neg_jerk_arr_mmsss[0],
                                     4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"max_decel_tapdown_mmpss\"", 23 + 2,
                                     &p_trac_cfg->max_decel_tapdown_mmpss[0],
                                     7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"accl_req_pct_for_real_accl_stop\"", 31 + 2,
                                   &p_trac_cfg->accl_req_pct_for_real_accl_stop[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_acc_idx1_factor\"", 25 + 2,
                                   &p_trac_cfg->max_accel_acc_idx1_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_acc_idx2_factor\"", 25 + 2,
                                   &p_trac_cfg->max_accel_acc_idx2_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_acc_idx3_factor\"", 25 + 2,
                                   &p_trac_cfg->max_accel_acc_idx3_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_acc_idx4_factor\"", 25 + 2,
                                   &p_trac_cfg->max_accel_acc_idx4_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_acc_idx5_factor\"", 25 + 2,
                                   &p_trac_cfg->max_accel_acc_idx5_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_utp_factor\"", 20 + 2,
                                   &p_trac_cfg->max_accel_utp_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_cc_idx1_factor\"", 24 + 2,
                                   &p_trac_cfg->max_accel_cc_idx1_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_max_accel_acc_fact_kph\"", 28 + 2,
                                   &p_trac_cfg->v_rel_max_accel_acc_fact_kph[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_cc_idx2_factor\"", 24 + 2,
                                   &p_trac_cfg->max_accel_cc_idx2_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_rel_max_accel_cc_fact_kph\"", 27 + 2,
                                   &p_trac_cfg->v_rel_max_accel_cc_fact_kph[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"desired_dist_lock_spd_kph\"", 25 + 2,
                                   &p_trac_cfg->desired_dist_lock_spd_kph[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_cc_idx3_factor\"", 24 + 2,
                                   &p_trac_cfg->max_accel_cc_idx3_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"abs_dist_for_steady_arr_m\"", 25 + 2,
                                   &p_trac_cfg->abs_dist_for_steady_arr_m[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_cc_idx4_factor\"", 24 + 2,
                                   &p_trac_cfg->max_accel_cc_idx4_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"desired_dist_lock_m\"", 19 + 2,
                                   &p_trac_cfg->desired_dist_lock_m[0],
                                   3 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"max_accel_cc_idx5_factor\"", 24 + 2,
                                   &p_trac_cfg->max_accel_cc_idx5_factor[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"d_dist_steady_arr_10th_m\"", 24 + 2,
                                   &p_trac_cfg->d_dist_steady_arr_10th_m[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"speed_arr_for_jerk_kph\"", 22 + 2,
                                   &p_trac_cfg->speed_arr_for_jerk_kph[0],
                                   4 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"speed_arr_for_accel_kph\"", 23 + 2,
                                   &p_trac_cfg->speed_arr_for_accel_kph[0],
                                   7 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"v_steady_10th_mps\"", 17 + 2,
                                   &p_trac_cfg->v_steady_10th_mps[0],
                                   5 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu8( p, p_fill_info, member_id,
                                   "\"speed_arr_for_dist_kph\"", 22 + 2,
                                   &p_trac_cfg->speed_arr_for_dist_kph[0],
                                   8 );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_release_shiftup_10th_s\"", 24 + 2,
                              p_trac_cfg->t_release_shiftup_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"engine_brake_100th_mpss\"", 23 + 2,
                              p_trac_cfg->engine_brake_100th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"release_accel_jerk_10th_mpsss\"", 29 + 2,
                               p_trac_cfg->release_accel_jerk_10th_mpsss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elc_release_accel_jerk_100th_Gps\"", 32 + 2,
                              p_trac_cfg->elc_release_accel_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elc_release_decel_jerk_100th_Gps\"", 32 + 2,
                              p_trac_cfg->elc_release_decel_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"elc_reach_accel_jerk_100th_Gps\"", 30 + 2,
                              p_trac_cfg->elc_reach_accel_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_decel_rel_jerk_100th_Gps\"", 28 + 2,
                              p_trac_cfg->min_decel_rel_jerk_100th_Gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"t_rise_cc_accl_aftr_pacc_10th_s\"", 31 + 2,
                              p_trac_cfg->t_rise_cc_accl_aftr_pacc_10th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"d_dist_dt_for_dist_incr_10th\"", 28 + 2,
                              p_trac_cfg->d_dist_dt_for_dist_incr_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"d_dist_dt_for_dist_decr_10th\"", 28 + 2,
                              p_trac_cfg->d_dist_dt_for_dist_decr_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"decel_delay_100th_s\"", 19 + 2,
                              p_trac_cfg->decel_delay_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accel_delay_100th_s\"", 19 + 2,
                              p_trac_cfg->accel_delay_100th_s );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"display_speed_factor_100th\"", 26 + 2,
                              p_trac_cfg->display_speed_factor_100th );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"display_speed_offset_10th_kph\"", 29 + 2,
                               p_trac_cfg->display_speed_offset_10th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"accel_steady_10th_mpss\"", 22 + 2,
                              p_trac_cfg->accel_steady_10th_mpss );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"min_dist_hlf_trgt_offset\"", 24 + 2,
                              p_trac_cfg->min_dist_hlf_trgt_offset );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"set_speed_incr_offset_100th_kph\"", 31 + 2,
                               p_trac_cfg->set_speed_incr_offset_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBuffersi8( p, p_fill_info, member_id, 
                               "\"set_speed_decr_offset_100th_kph\"", 31 + 2,
                               p_trac_cfg->set_speed_decr_offset_100th_kph );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"brk_capacity_warning_active\"", 27 + 2,
                              p_trac_cfg->brk_capacity_warning_active );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"dist_ofst_brk_capacty_wrn_10th_m\"", 32 + 2,
                              p_trac_cfg->dist_ofst_brk_capacty_wrn_10th_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perc_min_interrupt_dist_low\"", 27 + 2,
                              p_trac_cfg->perc_min_interrupt_dist_low );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"perc_min_interrupt_dist_high\"", 28 + 2,
                              p_trac_cfg->perc_min_interrupt_dist_high );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_low_trgt_age_mode\"", 24 + 2,
                              p_trac_cfg->enable_low_trgt_age_mode );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_set_speed_planning\"", 25 + 2,
                              p_trac_cfg->enable_set_speed_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_plan_on_target_veh\"", 25 + 2,
                              p_trac_cfg->enable_plan_on_target_veh );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_pre_boost\"", 16 + 2,
                              p_trac_cfg->enable_pre_boost );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_stopping\"", 15 + 2,
                              p_trac_cfg->enable_stopping );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_speed_lim_pln\"", 20 + 2,
                              p_trac_cfg->enable_speed_lim_pln );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_curve_pln\"", 16 + 2,
                              p_trac_cfg->enable_curve_pln );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_lat_decel_pln\"", 20 + 2,
                              p_trac_cfg->enable_lat_decel_pln );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_undertake_prev\"", 21 + 2,
                              p_trac_cfg->enable_undertake_prev );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_pedestrian_stop\"", 22 + 2,
                              p_trac_cfg->enable_pedestrian_stop );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_pedestrian_ctrl\"", 22 + 2,
                              p_trac_cfg->enable_pedestrian_ctrl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_construction_area_ctrl\"", 29 + 2,
                              p_trac_cfg->enable_construction_area_ctrl );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_brk_cross_target\"", 23 + 2,
                              p_trac_cfg->enable_brk_cross_target );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_intersection_planning\"", 28 + 2,
                              p_trac_cfg->enable_intersection_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_ext_long_decel_pln\"", 25 + 2,
                              p_trac_cfg->enable_ext_long_decel_pln );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_roundabout_planning\"", 26 + 2,
                              p_trac_cfg->enable_roundabout_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_toll_booth_planning\"", 26 + 2,
                              p_trac_cfg->enable_toll_booth_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_hwe_planning\"", 19 + 2,
                              p_trac_cfg->enable_hwe_planning );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_adj_lne_trgt_planning\"", 28 + 2,
                              p_trac_cfg->enable_adj_lne_trgt_planning );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRRU_cfg_S*/
#if (TRRU_W_ENABLE == F_DAS_ON)
void JSON_EncTRRU_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct TRRU_cfg_S* p_trru_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_for_matching_sl_m\"", 26 + 2,
                              p_trru_cfg->max_dist_for_matching_sl_m );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"max_dist_ignore_delayed_fsa_m\"", 29 + 2,
                              p_trru_cfg->max_dist_ignore_delayed_fsa_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (TRRU_W_ENABLE == F_DAS_ON) */

/*KEY: VEFO_cfg_S*/
#if (VEFO_W_ENABLE == F_DAS_ON)
void JSON_EncVEFO_cfg_S( u8 *p,
                         struct SPOC_jsn_help_info_S* p_fill_info,
                         const bool_T is_array_but_not_first_member,
                         const struct VEFO_cfg_S* p_vefo_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_lat_offs_new_point_m\"", 24 + 2,
                               p_vefo_cfg->max_lat_offs_new_point_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_lat_offs_existing_point_m\"", 29 + 2,
                               p_vefo_cfg->max_lat_offs_existing_point_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"min_target_distance_m\"", 21 + 2,
                               p_vefo_cfg->min_target_distance_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"max_target_lat_vel_mps\"", 22 + 2,
                               p_vefo_cfg->max_target_lat_vel_mps );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"set_dist_for_deactivation_m\"", 27 + 2,
                               p_vefo_cfg->set_dist_for_deactivation_m );

    member_id++;
    SPOC_JsnHlpAddToBufferf32( p, p_fill_info, member_id, 
                               "\"hyst_dist_deactivation_m\"", 24 + 2,
                               p_vefo_cfg->hyst_dist_deactivation_m );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}
#endif /* #if (VEFO_W_ENABLE == F_DAS_ON) */

/*KEY: CASP_ctrl_var_cfg_S*/
void JSON_EncCASP_ctrl_var_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct CASP_ctrl_var_cfg_S* p_casp_ctrl_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"min_max_whl_trq_spd_bp_kph\"", 26 + 2,
                                    &p_casp_ctrl_var_cfg->min_max_whl_trq_spd_bp_kph[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"min_whl_brk_trq_nm\"", 18 + 2,
                                    &p_casp_ctrl_var_cfg->min_whl_brk_trq_nm[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBufferu16( p, p_fill_info, member_id,
                                    "\"max_whl_brk_trq_nm\"", 18 + 2,
                                    &p_casp_ctrl_var_cfg->max_whl_brk_trq_nm[0],
                                    10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"min_whl_pwt_trq_nm\"", 18 + 2,
                                     &p_casp_ctrl_var_cfg->min_whl_pwt_trq_nm[0],
                                     10 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"max_whl_pwt_trq_nm\"", 18 + 2,
                                     &p_casp_ctrl_var_cfg->max_whl_pwt_trq_nm[0],
                                     10 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"drag_area_cm2\"", 13 + 2,
                               p_casp_ctrl_var_cfg->drag_area_cm2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"pwt_inertia_gm2\"", 15 + 2,
                               p_casp_ctrl_var_cfg->pwt_inertia_gm2 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"pwt_inertia_rate_gms\"", 20 + 2,
                               p_casp_ctrl_var_cfg->pwt_inertia_rate_gms );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"brake_pressure_2_torque_cm3\"", 27 + 2,
                               p_casp_ctrl_var_cfg->brake_pressure_2_torque_cm3 );

    member_id++;
    SPOC_JsnHlpAddToBuffersi16( p, p_fill_info, member_id, 
                                "\"friction_losses_coefficent_gps\"", 30 + 2,
                                p_casp_ctrl_var_cfg->friction_losses_coefficent_gps );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"rolling_resistance_coefficient\"", 30 + 2,
                              p_casp_ctrl_var_cfg->rolling_resistance_coefficient );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_acc_var_cfg_S*/
void JSON_EncCASP_acc_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_acc_var_cfg_S* p_casp_acc_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ctrl_cfg\"", 8 + 2);

    JSON_EncCASP_ctrl_var_cfg_S( p, p_fill_info, FALSE,
                                 &p_casp_acc_var_cfg->ctrl_cfg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"iacc_available_flag\"", 19 + 2,
                              p_casp_acc_var_cfg->iacc_available_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_pacc_enabled\"", 15 + 2,
                              p_casp_acc_var_cfg->is_pacc_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"set_distances_num\"", 17 + 2,
                              p_casp_acc_var_cfg->set_distances_num );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_lka_var_cfg_S*/
void JSON_EncCASP_lka_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_lka_var_cfg_S* p_casp_lka_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_cyclist_enabled\"", 22 + 2,
                              p_casp_lka_var_cfg->is_lka_cyclist_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_pedestrian_enabled\"", 25 + 2,
                              p_casp_lka_var_cfg->is_lka_pedestrian_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_default_on\"", 17 + 2,
                              p_casp_lka_var_cfg->is_lka_default_on );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_oncoming_enabled\"", 23 + 2,
                              p_casp_lka_var_cfg->is_lka_oncoming_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_road_edge_enabled\"", 24 + 2,
                              p_casp_lka_var_cfg->is_lka_road_edge_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_side_depend_available_flag\"", 30 + 2,
                              p_casp_lka_var_cfg->lka_side_depend_available_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_overtake_enabled\"", 23 + 2,
                              p_casp_lka_var_cfg->is_lka_overtake_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_default_cust_manufact\"", 25 + 2,
                              p_casp_lka_var_cfg->lka_default_cust_manufact );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_vru_assist_side\"", 19 + 2,
                              p_casp_lka_var_cfg->lka_vru_assist_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"lka_oncoming_assist_side\"", 24 + 2,
                              p_casp_lka_var_cfg->lka_oncoming_assist_side );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_elk_shil_vcm_enabled\"", 23 + 2,
                              p_casp_lka_var_cfg->is_elk_shil_vcm_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_elk_shil_veh_static_enabled\"", 30 + 2,
                              p_casp_lka_var_cfg->is_elk_shil_veh_static_enabled );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_lcs_var_cfg_S*/
void JSON_EncCASP_lcs_var_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_lcs_var_cfg_S* p_casp_lcs_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"mrm_available_flag\"", 18 + 2,
                              p_casp_lcs_var_cfg->mrm_available_flag );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"not_mrm_available_flag\"", 22 + 2,
                              p_casp_lcs_var_cfg->not_mrm_available_flag );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_emer_steer_var_cfg_S*/
void JSON_EncCASP_emer_steer_var_cfg_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct CASP_emer_steer_var_cfg_S* p_casp_emer_steer_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_default_on\"", 13 + 2,
                              p_casp_emer_steer_var_cfg->is_default_on );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"enable_while_aeb_braking\"", 24 + 2,
                              p_casp_emer_steer_var_cfg->enable_while_aeb_braking );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_lat_func_var_cfg_S*/
void JSON_EncCASP_lat_func_var_cfg_S( u8 *p,
                                      struct SPOC_jsn_help_info_S* p_fill_info,
                                      const bool_T is_array_but_not_first_member,
                                      const struct CASP_lat_func_var_cfg_S* p_casp_lat_func_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lka_cfg\"", 7 + 2);

    JSON_EncCASP_lka_var_cfg_S( p, p_fill_info, FALSE,
                                &p_casp_lat_func_var_cfg->lka_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lcs_cfg\"", 7 + 2);

    JSON_EncCASP_lcs_var_cfg_S( p, p_fill_info, FALSE,
                                &p_casp_lat_func_var_cfg->lcs_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"aes_cfg\"", 7 + 2);

    JSON_EncCASP_emer_steer_var_cfg_S( p, p_fill_info, FALSE,
                                       &p_casp_lat_func_var_cfg->aes_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"ess_cfg\"", 7 + 2);

    JSON_EncCASP_emer_steer_var_cfg_S( p, p_fill_info, FALSE,
                                       &p_casp_lat_func_var_cfg->ess_cfg );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lka_enabled\"", 14 + 2,
                              p_casp_lat_func_var_cfg->is_lka_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_lcs_enabled\"", 14 + 2,
                              p_casp_lat_func_var_cfg->is_lcs_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ldw_enabled\"", 14 + 2,
                              p_casp_lat_func_var_cfg->is_ldw_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_aes_available\"", 16 + 2,
                              p_casp_lat_func_var_cfg->is_aes_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ess_available\"", 16 + 2,
                              p_casp_lat_func_var_cfg->is_ess_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_slca_available\"", 17 + 2,
                              p_casp_lat_func_var_cfg->is_slca_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_shil_enabled\"", 15 + 2,
                              p_casp_lat_func_var_cfg->is_shil_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_rear_shil_enabled\"", 20 + 2,
                              p_casp_lat_func_var_cfg->is_rear_shil_enabled );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_ext_hod_available\"", 20 + 2,
                              p_casp_lat_func_var_cfg->is_ext_hod_available );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"is_r79_applicable\"", 17 + 2,
                              p_casp_lat_func_var_cfg->is_r79_applicable );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"hod_mode\"", 8 + 2,
                              p_casp_lat_func_var_cfg->hod_mode );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_func_var_cfg_S*/
void JSON_EncCASP_func_var_cfg_S( u8 *p,
                                  struct SPOC_jsn_help_info_S* p_fill_info,
                                  const bool_T is_array_but_not_first_member,
                                  const struct CASP_func_var_cfg_S* p_casp_func_var_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"acc\"", 3 + 2);

    JSON_EncCASP_acc_var_cfg_S( p, p_fill_info, FALSE,
                                &p_casp_func_var_cfg->acc );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"lateral\"", 7 + 2);

    JSON_EncCASP_lat_func_var_cfg_S( p, p_fill_info, FALSE,
                                     &p_casp_func_var_cfg->lateral );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_vehicle_dimensions_S*/
void JSON_EncCASP_vehicle_dimensions_S( u8 *p,
                                        struct SPOC_jsn_help_info_S* p_fill_info,
                                        const bool_T is_array_but_not_first_member,
                                        const struct CASP_vehicle_dimensions_S* p_casp_vehicle_dimensions )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_cam_to_front_bumper_cm\"", 27 + 2,
                               p_casp_vehicle_dimensions->dist_cam_to_front_bumper_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"dist_cam_to_rear_axis_cm\"", 24 + 2,
                               p_casp_vehicle_dimensions->dist_cam_to_rear_axis_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_width_cm\"", 16 + 2,
                               p_casp_vehicle_dimensions->vehicle_width_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_length_cm\"", 17 + 2,
                               p_casp_vehicle_dimensions->vehicle_length_cm );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wheel_base_cm\"", 13 + 2,
                               p_casp_vehicle_dimensions->wheel_base_cm );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_vehicle_weights_S*/
void JSON_EncCASP_vehicle_weights_S( u8 *p,
                                     struct SPOC_jsn_help_info_S* p_fill_info,
                                     const bool_T is_array_but_not_first_member,
                                     const struct CASP_vehicle_weights_S* p_casp_vehicle_weights )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_curb_weight_kg\"", 22 + 2,
                               p_casp_vehicle_weights->vehicle_curb_weight_kg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"vehicle_gross_weight_kg\"", 23 + 2,
                               p_casp_vehicle_weights->vehicle_gross_weight_kg );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"default_vehicle_weight_kg\"", 25 + 2,
                               p_casp_vehicle_weights->default_vehicle_weight_kg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_wheel_cfg_S*/
void JSON_EncCASP_wheel_cfg_S( u8 *p,
                               struct SPOC_jsn_help_info_S* p_fill_info,
                               const bool_T is_array_but_not_first_member,
                               const struct CASP_wheel_cfg_S* p_casp_wheel_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"friction_trq_mnm\"", 16 + 2,
                                     &p_casp_wheel_cfg->friction_trq_mnm[0],
                                     9 );

    member_id++;
    SPOC_JsnHlpAddArrayToBuffersi16( p, p_fill_info, member_id,
                                     "\"friction_trq_offset_mnm\"", 23 + 2,
                                     &p_casp_wheel_cfg->friction_trq_offset_mnm[0],
                                     9 );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"max_wheel_ticks\"", 15 + 2,
                               p_casp_wheel_cfg->max_wheel_ticks );

    member_id++;
    SPOC_JsnHlpAddToBufferu16( p, p_fill_info, member_id, 
                               "\"wheel_diameter_mm\"", 17 + 2,
                               p_casp_wheel_cfg->wheel_diameter_mm );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_ratio_10th\"", 16 + 2,
                              p_casp_wheel_cfg->steer_ratio_10th );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"steer_wheel_pos\"", 15 + 2,
                              p_casp_wheel_cfg->steer_wheel_pos );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: CASP_variant_cfg_S*/
void JSON_EncCASP_variant_cfg_S( u8 *p,
                                 struct SPOC_jsn_help_info_S* p_fill_info,
                                 const bool_T is_array_but_not_first_member,
                                 const struct CASP_variant_cfg_S* p_casp_variant_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);


    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"func_cfg\"", 8 + 2);

    JSON_EncCASP_func_var_cfg_S( p, p_fill_info, FALSE,
                                 &p_casp_variant_cfg->func_cfg );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"veh_dimensions\"", 14 + 2);

    JSON_EncCASP_vehicle_dimensions_S( p, p_fill_info, FALSE,
                                       &p_casp_variant_cfg->veh_dimensions );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"veh_weights\"", 11 + 2);

    JSON_EncCASP_vehicle_weights_S( p, p_fill_info, FALSE,
                                    &p_casp_variant_cfg->veh_weights );

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"veh_wheels\"", 10 + 2);

    JSON_EncCASP_wheel_cfg_S( p, p_fill_info, FALSE,
                              &p_casp_variant_cfg->veh_wheels );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"market_country\"", 14 + 2,
                              p_casp_variant_cfg->market_country );

    member_id++;
    SPOC_JsnHlpAddToBufferu8( p, p_fill_info, member_id, 
                              "\"transmission_type\"", 17 + 2,
                              p_casp_variant_cfg->transmission_type );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}

/*KEY: DADI_full_cfg_S*/
void JSON_EncDADI_full_cfg_S( u8 *p,
                              struct SPOC_jsn_help_info_S* p_fill_info,
                              const bool_T is_array_but_not_first_member,
                              const struct DADI_full_cfg_S* p_dadi_full_cfg )
{
    u16 member_id = 0;

    SPOC_JsnHlpAddStructBeginBrace(p, p_fill_info, is_array_but_not_first_member);

#if (ACCF_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_accf\"", 8 + 2);

    JSON_EncACCF_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_accf );
#endif
#if (ALCD_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_alcd\"", 8 + 2);

    JSON_EncALCD_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_alcd );
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_alfu\"", 8 + 2);

    JSON_EncALFU_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_alfu );
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_diva\"", 8 + 2);

    JSON_EncDIVA_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_diva );
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_drsm\"", 8 + 2);

    JSON_EncDRSM_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_drsm );
#endif
#if (EFUL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_eful\"", 8 + 2);

    JSON_EncEFUL_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_eful );
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_egow\"", 8 + 2);

    JSON_EncEGOW_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_egow );
#endif
#if (EGPR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_egpr\"", 8 + 2);

    JSON_EncEGPR_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_egpr );
#endif
#if (ELCH_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_elch\"", 8 + 2);

    JSON_EncELCH_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_elch );
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_elmo02\"", 10 + 2);

    JSON_EncELMO02_cfg_S( p, p_fill_info, FALSE,
                          &p_dadi_full_cfg->cfg_elmo02 );
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_esab\"", 8 + 2);

    JSON_EncESAB_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_esab );
#endif
#if (ESPL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_espl\"", 8 + 2);

    JSON_EncESPL_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_espl );
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_fusa\"", 8 + 2);

    JSON_EncFUSA_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_fusa );
#endif
#if (HODL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_hodl\"", 8 + 2);

    JSON_EncHODL_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_hodl );
#endif
#if (HODN_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_hodn\"", 8 + 2);

    JSON_EncHODN_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_hodn );
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_laap\"", 8 + 2);

    JSON_EncLAAP_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_laap );
#endif
#if (LACT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_lact\"", 8 + 2);

    JSON_EncLACT_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_lact );
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_loct\"", 8 + 2);

    JSON_EncLOCT_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_loct );
#endif
#if (LOTQ_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_lotq\"", 8 + 2);

    JSON_EncLOTQ_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_lotq );
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_lotr\"", 8 + 2);

    JSON_EncLOTR_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_lotr );
#endif
#if (MADE_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_made\"", 8 + 2);

    JSON_EncMADE_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_made );
#endif
#if (OBEN_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_oben\"", 8 + 2);

    JSON_EncOBEN_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_oben );
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_oncd\"", 8 + 2);

    JSON_EncONCD_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_oncd );
#endif
#if (RLES_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_rles\"", 8 + 2);

    JSON_EncRLES_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_rles );
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_romo\"", 8 + 2);

    JSON_EncROMO_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_romo );
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_ropl\"", 8 + 2);

    JSON_EncROPL_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_ropl );
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_shil\"", 8 + 2);

    JSON_EncSHIL_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_shil );
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_trac\"", 8 + 2);

    JSON_EncTRAC_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_trac );
#endif
#if (TRRU_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_trru\"", 8 + 2);

    JSON_EncTRRU_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_trru );
#endif
#if (VEFO_W_ENABLE == F_DAS_ON)

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"cfg_vefo\"", 8 + 2);

    JSON_EncVEFO_cfg_S( p, p_fill_info, FALSE,
                        &p_dadi_full_cfg->cfg_vefo );
#endif

    member_id++;
    SPOC_JsnHlpAddStructHeader(p, p_fill_info, member_id, "\"variant_cfg\"", 11 + 2);

    JSON_EncCASP_variant_cfg_S( p, p_fill_info, FALSE,
                                &p_dadi_full_cfg->variant_cfg );


    SPOC_JsnHlpAddStructEndBrance(p, p_fill_info);
}


void JSON_EncInPartsDADI_full_cfg_S(
    u8* const p,
    u8* const p_curr_struct_num,
    u16* const p_curr_struct_curr_chunk_id,
    bool_T* const p_is_complete,
    u16 *p_filled_chunk_size,
    struct SPOC_jsn_help_info_S* p_fill_info,
    const struct DADI_full_cfg_S* p_dapm_cfg)
{
    bool_T is_something_encoded = FALSE;

    *p_is_complete = FALSE;

    switch (*p_curr_struct_num)
    {
#if (ACCF_W_ENABLE == F_DAS_ON)
    case 0:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, "{\"cfg_accf\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncACCF_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_accf);
        is_something_encoded = TRUE;
        break;
#endif
#if (ALCD_W_ENABLE == F_DAS_ON)
    case 1:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_alcd\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncALCD_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_alcd);
        is_something_encoded = TRUE;
        break;
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    case 2:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_alfu\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncALFU_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_alfu);
        is_something_encoded = TRUE;
        break;
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)
    case 3:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_diva\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDIVA_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_diva);
        is_something_encoded = TRUE;
        break;
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    case 4:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_drsm\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncDRSM_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_drsm);
        is_something_encoded = TRUE;
        break;
#endif
#if (EFUL_W_ENABLE == F_DAS_ON)
    case 5:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_eful\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncEFUL_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_eful);
        is_something_encoded = TRUE;
        break;
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    case 6:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_egow\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncEGOW_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_egow);
        is_something_encoded = TRUE;
        break;
#endif
#if (EGPR_W_ENABLE == F_DAS_ON)
    case 7:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_egpr\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncEGPR_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_egpr);
        is_something_encoded = TRUE;
        break;
#endif
#if (ELCH_W_ENABLE == F_DAS_ON)
    case 8:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_elch\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncELCH_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_elch);
        is_something_encoded = TRUE;
        break;
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    case 9:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_elmo02\":", 10 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 10 + 4;
        }
        JSON_EncELMO02_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_elmo02);
        is_something_encoded = TRUE;
        break;
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)
    case 10:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_esab\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncESAB_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_esab);
        is_something_encoded = TRUE;
        break;
#endif
#if (ESPL_W_ENABLE == F_DAS_ON)
    case 11:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_espl\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncESPL_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_espl);
        is_something_encoded = TRUE;
        break;
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)
    case 12:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_fusa\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncFUSA_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_fusa);
        is_something_encoded = TRUE;
        break;
#endif
#if (HODL_W_ENABLE == F_DAS_ON)
    case 13:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_hodl\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncHODL_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_hodl);
        is_something_encoded = TRUE;
        break;
#endif
#if (HODN_W_ENABLE == F_DAS_ON)
    case 14:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_hodn\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncHODN_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_hodn);
        is_something_encoded = TRUE;
        break;
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    case 15:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_laap\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncLAAP_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_laap);
        is_something_encoded = TRUE;
        break;
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    case 16:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_lact\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncLACT_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_lact);
        is_something_encoded = TRUE;
        break;
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    case 17:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_loct\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncLOCT_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_loct);
        is_something_encoded = TRUE;
        break;
#endif
#if (LOTQ_W_ENABLE == F_DAS_ON)
    case 18:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_lotq\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncLOTQ_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_lotq);
        is_something_encoded = TRUE;
        break;
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    case 19:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_lotr\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncLOTR_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_lotr);
        is_something_encoded = TRUE;
        break;
#endif
#if (MADE_W_ENABLE == F_DAS_ON)
    case 20:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_made\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncMADE_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_made);
        is_something_encoded = TRUE;
        break;
#endif
#if (OBEN_W_ENABLE == F_DAS_ON)
    case 21:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_oben\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncOBEN_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_oben);
        is_something_encoded = TRUE;
        break;
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)
    case 22:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_oncd\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncONCD_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_oncd);
        is_something_encoded = TRUE;
        break;
#endif
#if (RLES_W_ENABLE == F_DAS_ON)
    case 23:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_rles\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncRLES_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_rles);
        is_something_encoded = TRUE;
        break;
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    case 24:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_romo\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncROMO_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_romo);
        is_something_encoded = TRUE;
        break;
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)
    case 25:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_ropl\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncROPL_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_ropl);
        is_something_encoded = TRUE;
        break;
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    case 26:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_shil\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncSHIL_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_shil);
        is_something_encoded = TRUE;
        break;
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    case 27:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_trac\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncTRAC_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_trac);
        is_something_encoded = TRUE;
        break;
#endif
#if (TRRU_W_ENABLE == F_DAS_ON)
    case 28:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_trru\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncTRRU_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_trru);
        is_something_encoded = TRUE;
        break;
#endif
#if (VEFO_W_ENABLE == F_DAS_ON)
    case 29:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"cfg_vefo\":", 8 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 8 + 4;
        }
        JSON_EncVEFO_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->cfg_vefo);
        is_something_encoded = TRUE;
        break;
#endif
    case 30:
        if (*p_curr_struct_curr_chunk_id == 0)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, ",\"variant_cfg\":", 11 + 4);
        }
        else
        {
            p_fill_info->cur_pos = 11 + 4;
        }
        JSON_EncCASP_variant_cfg_S(&p[0], p_fill_info, FALSE, &p_dapm_cfg->variant_cfg);
        is_something_encoded = TRUE;
        break;
    default:
        break;
    }

    if (is_something_encoded == TRUE)
    {
        *p_curr_struct_curr_chunk_id = *p_curr_struct_curr_chunk_id + 1;
    }

    if ( (is_something_encoded == FALSE) || (p_fill_info->cur_pos < p_fill_info->end) )
    {
        if (*p_curr_struct_num == 30)
        {
            SPOC_JsnHlpEnterStringToBuffer(&p[0], p_fill_info, "}", 1);
            *p_is_complete = TRUE;
        }
        *p_curr_struct_num = (*p_curr_struct_num + 1) % 31;
        *p_curr_struct_curr_chunk_id = 0;
    }

    if (p_fill_info->cur_pos < p_fill_info->end)
    {
        *p_filled_chunk_size = p_fill_info->cur_pos - p_fill_info->start;
    }
    else
    {
        *p_filled_chunk_size = p_fill_info->end - p_fill_info->start;
    }
}

