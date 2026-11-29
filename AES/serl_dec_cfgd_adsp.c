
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
#include "serl_dec_cfgd_adsp.h"
#include "serl_dstd.h"

/*KEY: ACCF_cfg_S*/
#if (ACCF_W_ENABLE == F_DAS_ON)
void SERL_DecACCF_cfg_S(struct ACCF_cfg_S* p_accf_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_accf_cfg->trgt_start_vel_thresh_mps = Decode_f32(p, p_pos);
    p_accf_cfg->trgt_start_dist_thresh_m = Decode_f32(p, p_pos);
    p_accf_cfg->stop_dist_ok_thresh_m = Decode_f32(p, p_pos);
    p_accf_cfg->stop_dist_nok_thresh_m = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 12; i++)
        {
            p_accf_cfg->p_near_lost_lock_dist_dyn_th_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 12; i++)
        {
            p_accf_cfg->p_near_lost_lock_dist_egos_kph[i] = Decode_f32(p, p_pos);
        }
    }
    p_accf_cfg->reserved_f32 = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_accf_cfg->actv_time_w_ext_array_10th_s[i] = Decode_u32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_accf_cfg->deactv_time_w_ext_array_10th_s[i] = Decode_u32(p, p_pos);
        }
    }
    p_accf_cfg->p_near_lost_add_short_dist_cm = Decode_u16(p, p_pos);
    p_accf_cfg->blur1_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->blur2_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->blur3_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->blur1_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->blur2_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->blur3_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->rain_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->rain_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->splash1_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->splash2_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->splash1_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->splash2_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->fog_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->fog_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->sun_ray_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->sun_ray_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->low_sun_wo_ext_on_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->low_sun_wo_ext_off_time_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->ext_autorest_off_sw_deg = Decode_u16(p, p_pos);
    p_accf_cfg->time_restart_short_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->time_restart_extd_10th_s = Decode_u16(p, p_pos);
    p_accf_cfg->throttle_press_thrsh_dpcnt = Decode_u16(p, p_pos);
    p_accf_cfg->lost_slope_thrsh_100thperc = Decode_u16(p, p_pos);
    p_accf_cfg->lost_slope_host_speed_kph = Decode_u16(p, p_pos);
    p_accf_cfg->lost_slope_max_dist_cm = Decode_u16(p, p_pos);
    p_accf_cfg->reserved_u16 = Decode_u16(p, p_pos);
    p_accf_cfg->min_verify_obstr_time_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->timer_follow_to_hold_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->frequent_lost_interv_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->restart_lim_acc_time_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->steps_debounce_trgt_start = Decode_u8(p, p_pos);
    p_accf_cfg->frequent_lost_counter_num = Decode_u8(p, p_pos);
    p_accf_cfg->blur_w_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->blur_w_ext_thsh_deact = Decode_u8(p, p_pos);
    p_accf_cfg->blur1_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->blur2_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->blur3_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->blur1_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->blur2_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->blur3_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->rain_w_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->rain_w_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->rain_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->rain_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->splsh_w_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->splsh_w_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->splash1_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->splash2_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->splash1_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->splash2_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->fog_w_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->fog_w_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->fog_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->fog_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->sun_w_ext_ray_thrsh_act = Decode_u8(p, p_pos);
    p_accf_cfg->sun_ray_w_ext_thrsh_deact = Decode_u8(p, p_pos);
    p_accf_cfg->sun_ray_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->sun_ray_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->low_sun_w_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->low_sun_w_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->low_sun_wo_ext_thrsh_actv = Decode_u8(p, p_pos);
    p_accf_cfg->low_sun_wo_ext_thrsh_deactv = Decode_u8(p, p_pos);
    p_accf_cfg->max_lost_duration_slope_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->max_lost_duration_disappear_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->timer_ped_con_hld_fllw_10th_s = Decode_u8(p, p_pos);
    p_accf_cfg->thrshld_dist_pedes_fllw_act_m = Decode_u8(p, p_pos);
    p_accf_cfg->max_pedestrian_dist_detect_m = Decode_u8(p, p_pos);
    p_accf_cfg->max_con_dist_detect_m = Decode_u8(p, p_pos);
    p_accf_cfg->check_possible_near_lost = Decode_u8(p, p_pos);
    p_accf_cfg->ext_autorest_enable = Decode_u8(p, p_pos);
    p_accf_cfg->autorest_accel_lim_enable = Decode_u8(p, p_pos);
    p_accf_cfg->obstr_chk_hold_to_ctrl = Decode_u8(p, p_pos);
    p_accf_cfg->obstr_chk_r2s_to_cruise = Decode_u8(p, p_pos);
    p_accf_cfg->obstr_chk_short_autorest = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_accf_cfg->ego_lane_path_actv_avail[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_accf_cfg->obj_det_furthr_dist_actv_avail[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_accf_cfg->lane_det_actv_avail[i] = Decode_u8(p, p_pos);
        }
    }
    p_accf_cfg->frequent_lost_activ_avail = Decode_u8(p, p_pos);
    p_accf_cfg->lost_disappear_actv = Decode_u8(p, p_pos);
    p_accf_cfg->lost_slope_activ = Decode_u8(p, p_pos);
    p_accf_cfg->pedestrian_detection_activ = Decode_u8(p, p_pos);
    p_accf_cfg->construction_detection_activ = Decode_u8(p, p_pos);
    p_accf_cfg->reserved_u8 = Decode_u8(p, p_pos);
}
#endif /* #if (ACCF_W_ENABLE == F_DAS_ON) */

/*KEY: ALCD_cfg_S*/
#if (ALCD_W_ENABLE == F_DAS_ON)
void SERL_DecALCD_cfg_S(struct ALCD_cfg_S* p_alcd_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_alcd_cfg->to_be_collis_threshold_ttc_ms = Decode_si16(p, p_pos);
    p_alcd_cfg->to_be_collis_timeGap_base_ms = Decode_si16(p, p_pos);
    p_alcd_cfg->safety_distance_threshold_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->threshold_x_front_dist_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->threshold_x_rear_dist_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->lcs_front_shil_active_ttc_ms = Decode_si16(p, p_pos);
    p_alcd_cfg->lcs_front_shil_active_dtc_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->lcs_rear_shil_active_ttc_ms = Decode_si16(p, p_pos);
    p_alcd_cfg->lcs_rear_shil_active_dtc_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->elk_overtaking_dtc_cm = Decode_si16(p, p_pos);
    p_alcd_cfg->elk_target_min_rel_vel_cmps = Decode_si16(p, p_pos);
    p_alcd_cfg->elk_overtaking_ttc_ms = Decode_u16(p, p_pos);
    p_alcd_cfg->elk_target_min_abs_vel_cmps = Decode_u16(p, p_pos);
    p_alcd_cfg->elk_target_max_abs_vel_cmps = Decode_u16(p, p_pos);
    p_alcd_cfg->elk_target_max_rel_vel_cmps = Decode_u16(p, p_pos);
    p_alcd_cfg->outer_line_lateral_dist_cm = Decode_u16(p, p_pos);
    p_alcd_cfg->ego_line_lateral_dist_cm = Decode_u16(p, p_pos);
    p_alcd_cfg->critical_dist_driver_reaction_time_ms = Decode_u16(p, p_pos);
    p_alcd_cfg->critical_dist_final_time_gap_ms = Decode_u16(p, p_pos);
    p_alcd_cfg->critical_dist_decel_10th_mpss = Decode_u8(p, p_pos);
    p_alcd_cfg->allow_bicycle_detect_ovt_objs = Decode_u8(p, p_pos);
    p_alcd_cfg->allow_car_detection_for_shil_flag = Decode_u8(p, p_pos);
    p_alcd_cfg->regulation_speed_kph = Decode_u8(p, p_pos);
}
#endif /* #if (ALCD_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_speed_thresh_cfg_S(struct ALFU_lcs_speed_thresh_cfg_S* p_alfu_lcs_speed_thresh_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_alfu_lcs_speed_thresh_cfg->higher_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_speed_thresh_cfg->higher_in_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_speed_thresh_cfg->lower_in_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_speed_thresh_cfg->lower_out_kmph = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_lane_recog_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_lane_recog_cfg_S(struct ALFU_lcs_lane_recog_cfg_S* p_alfu_lcs_lane_recog_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_alfu_lcs_lane_recog_cfg->vefo_max_driven_dist_m = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_alfu_lcs_lane_recog_cfg->lane_recognition_thrsh_spd_kmph[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_alfu_lcs_lane_recog_cfg->lane_recognition_thrsh_time_s[i] = Decode_u8(p, p_pos);
        }
    }
    p_alfu_lcs_lane_recog_cfg->lane_recog_dec_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_wait_to_act_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_str_trq_act_th_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_str_trq_deact_th_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_speed_act_thresh_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->allow_estimated_wo_prev_status = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_speed_deact_thresh_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_str_ang_act_thresh_deg = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->allow_vehfollow_wo_prev_status = Decode_u8(p, p_pos);
    p_alfu_lcs_lane_recog_cfg->vefo_str_ang_deact_thresh_deg = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_handsoff_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_handsoff_cfg_S(struct ALFU_lcs_handsoff_cfg_S* p_alfu_lcs_handsoff_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_alfu_lcs_handsoff_cfg->level2_min_speed_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level2_max_speed_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level2_straight_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level2_curvature_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level3_min_speed_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level3_max_speed_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level3_straight_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->level3_curvature_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->hod_level4_th_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->mrm_stage1_th_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->mrm_stage1_decel_req_cmpss = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->mrm_stage2_decel_req_cmpss = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->mrm_final_desired_sp_100th_kph = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_alfu_lcs_handsoff_cfg->level1_speed_bp_kmph[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_alfu_lcs_handsoff_cfg->level1_straight_time_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_alfu_lcs_handsoff_cfg->level1_curvature_time_s[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lcs_handsoff_cfg->radius_min_m = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->radius_max_m = Decode_u16(p, p_pos);
    p_alfu_lcs_handsoff_cfg->speed_min_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_handsoff_cfg->speed_max_kmph = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_steering_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_steering_cfg_S(struct ALFU_lcs_steering_cfg_S* p_alfu_lcs_steering_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_alfu_lcs_steering_cfg->str_trq_cncl_excd_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd1_10th_Nmps = Decode_u16(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd2_10th_Nmps = Decode_u16(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_spd3_10th_Nmps = Decode_u16(p, p_pos);
    p_alfu_lcs_steering_cfg->str_spd_cncl_excd_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_spd_cncl_keep_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_resume_th_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_angle_range_thresh_deg = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_cncl_th_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_spd_cncl_thresh_degps = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_cncl_keep_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_trq_1_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_trq_2_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_excd_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_steering_cfg->str_trq_spd_cncl_keep_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_preproc_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_preproc_cfg_S(struct ALFU_lcs_preproc_cfg_S* p_alfu_lcs_preproc_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_speed_thresh_cfg_S(&p_alfu_lcs_preproc_cfg->speed_thresh, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_lane_recog_cfg_S(&p_alfu_lcs_preproc_cfg->lane_recognition, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_handsoff_cfg_S(&p_alfu_lcs_preproc_cfg->handsoff, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_steering_cfg_S(&p_alfu_lcs_preproc_cfg->steering, p, p_pos);
#endif
    p_alfu_lcs_preproc_cfg->reactivation_max_heading_angle_deg = Decode_f32(p, p_pos);
    p_alfu_lcs_preproc_cfg->lane_departure_thresh_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lane_center_thresh_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lane_center_time_ms = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lanewidth_max_in_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lanewidth_max_out_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lanewidth_min_in_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->lanewidth_min_out_cm = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->no_decel_dur_time_10th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->inhibit_dist_thresh_m = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->inhibit_time_thresh_s = Decode_u16(p, p_pos);
    p_alfu_lcs_preproc_cfg->decel_th_cmps2 = Decode_si16(p, p_pos);
    p_alfu_lcs_preproc_cfg->brake_time_out_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->after_winker_off_dur_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->after_winker_on_dur_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->speed_stop_n_go_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->decel_th_passed_dur_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->no_decel_th_cmps2 = Decode_si8(p, p_pos);
    p_alfu_lcs_preproc_cfg->inhibit_speed_thresh_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->inhibit_time_speed_thresh_kmph = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->use_external_handsoff_lvl = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->enable_acc_active = Decode_u8(p, p_pos);
    p_alfu_lcs_preproc_cfg->enable_brake_pressed = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lcs_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lcs_cfg_S(struct ALFU_lcs_cfg_S* p_alfu_lcs_cfg,
                            const u8* p,
                            u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_preproc_cfg_S(&p_alfu_lcs_cfg->preproc, p, p_pos);
#endif
    p_alfu_lcs_cfg->safty_sys_overl_dec_time_100th_s = Decode_u16(p, p_pos);
    p_alfu_lcs_cfg->enable_low_speed = Decode_u8(p, p_pos);
    p_alfu_lcs_cfg->enable_high_speed = Decode_u8(p, p_pos);
    p_alfu_lcs_cfg->ignore_blinker_slca = Decode_u8(p, p_pos);
    p_alfu_lcs_cfg->enable_hod_check_turn_ind = Decode_u8(p, p_pos);
    p_alfu_lcs_cfg->chck_hod_lcs_turn_ind_inhibit = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_steering_torque_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_steering_torque_cfg_S(struct ALFU_lka_steering_torque_cfg_S* p_alfu_lka_steering_torque_cfg,
                                            const u8* p,
                                            u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_trq_th_1_a_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_vel_th_1_b_10th_degps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_vel_and_trq_1_d_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_vel_and_trq_1_sb_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_1_a_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_1_b_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_1_d_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_1_sb_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_2_a_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_2_b_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_2_d_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_2_sb_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_5_a_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_5_b_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_5_d_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_and_trq_5_sb_time_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_trq_th_1_a_r79_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_vel_th_1_b_r79_10th_degps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_1_a_r79_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_1_b_r79_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_2_a_r79_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_2_b_r79_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_th_5_a_r79_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->trq_vel_th_5_b_r79_10th_Nmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_trq_timer_res_th_100th_Nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_steering_torque_cfg->str_vel_timer_res_th_10th_degps[i] = Decode_u16(p, p_pos);
        }
    }
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_driver_operation_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_driver_operation_cfg_S(struct ALFU_lka_driver_operation_cfg_S* p_alfu_lka_driver_operation_cfg,
                                             const u8* p,
                                             u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_steering_torque_cfg_S(&p_alfu_lka_driver_operation_cfg->steering_torque, p, p_pos);
#endif
    p_alfu_lka_driver_operation_cfg->accel_pedal_th_a = Decode_f32(p, p_pos);
    p_alfu_lka_driver_operation_cfg->accel_pedal_th_b_pcnt = Decode_f32(p, p_pos);
    p_alfu_lka_driver_operation_cfg->brake_pedal_th_pcnt = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->eps_str_scan_cycle_time_ms = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->low_speed_th_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->low_ctrl_detect_time_th_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->accel_pedal_sb_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->winker_on_sb_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->winker_off_sb_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->wait_driveroper_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->low_ctrl_detect_time2_th_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_driver_operation_cfg->lane_departure_thresh_cm = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_operation_time_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_operation_time_cfg_S(struct ALFU_lka_operation_time_cfg_S* p_alfu_lka_operation_time_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

    p_alfu_lka_operation_time_cfg->assist_time_th_10th_s = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_operation_time_cfg->non_assist_time_th_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    p_alfu_lka_operation_time_cfg->str_info_op_time_th_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_speed_ranges_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_speed_ranges_cfg_S(struct ALFU_lka_speed_ranges_cfg_S* p_alfu_lka_speed_ranges_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_alfu_lka_speed_ranges_cfg->elk_vel_th_a_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->elk_vel_th_b_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->lm_vel_th_a_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->lm_vel_th_b_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->vru_vel_th_a_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->vru_vel_th_b_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->elk_vel_th_a_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->elk_vel_th_b_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->lm_vel_th_a_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->lm_vel_th_b_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->vru_vel_th_a_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_speed_ranges_cfg->vru_vel_th_b_out_kmph = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_vehicle_status_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_vehicle_status_cfg_S(struct ALFU_lka_vehicle_status_cfg_S* p_alfu_lka_vehicle_status_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_operation_time_cfg_S(&p_alfu_lka_vehicle_status_cfg->operation_time, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_speed_ranges_cfg_S(&p_alfu_lka_vehicle_status_cfg->speed_ranges, p, p_pos);
#endif
    p_alfu_lka_vehicle_status_cfg->host_not_conv_vel_th_1_100th_mps = Decode_si16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_vel_th_2_100th_mps = Decode_si16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->str_angle_range_thresh_deg = Decode_u16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctlex_th1_100th_mps = Decode_si16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_rad_max_m = Decode_u16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_rad_min_m = Decode_u16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctlex_th2_100th_mps = Decode_si16(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->vel_in_range_sb_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->vel_in_range_d_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_d_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_fac_max_pcnt = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_fac_min_pcnt = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->host_not_conv_pos_pcmss_th_cm = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->tlc_pos_departure_th_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->num_of_act_reset_time_s = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->num_of_activations_th = Decode_u8(p, p_pos);
    p_alfu_lka_vehicle_status_cfg->hst_ncnv_prctl_ex_pos_th_cm = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_lane_width_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_lane_width_cfg_S(struct ALFU_lka_lane_width_cfg_S* p_alfu_lka_lane_width_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_lane_width_cfg->low_limit_on_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_lane_width_cfg->low_limit_off_cm[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_lane_width_cfg->in_range_d_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->speed_th_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->upper_limit_on_m = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->upper_limit_off_m = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->stable_d_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->stable_diff_th_10th_m = Decode_u8(p, p_pos);
    p_alfu_lka_lane_width_cfg->stable_step_time_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_host_in_lane_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_host_in_lane_cfg_S(struct ALFU_lka_host_in_lane_cfg_S* p_alfu_lka_host_in_lane_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_alfu_lka_host_in_lane_cfg->inner_lane_dist_th_cm = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_host_in_lane_cfg->lm_d_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_host_in_lane_cfg->re_d_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_host_in_lane_cfg->onc_d_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_host_in_lane_cfg->vru_d_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    p_alfu_lka_host_in_lane_cfg->latface_departure_re_ttc_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_host_in_lane_cfg->max_y_jump_cm = Decode_u8(p, p_pos);
    p_alfu_lka_host_in_lane_cfg->consider_velocity_range = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_environment_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_environment_cfg_S(struct ALFU_lka_environment_cfg_S* p_alfu_lka_environment_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_lane_width_cfg_S(&p_alfu_lka_environment_cfg->lane_width, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_host_in_lane_cfg_S(&p_alfu_lka_environment_cfg->host_in_lane, p, p_pos);
#endif
    p_alfu_lka_environment_cfg->front_obj_ttc_ms = Decode_u16(p, p_pos);
    p_alfu_lka_environment_cfg->rear_obj_dtc_cm = Decode_u16(p, p_pos);
    p_alfu_lka_environment_cfg->outside_lane_dist_th_10th_m = Decode_si8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_thresholds_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_thresholds_cfg_S(struct ALFU_lka_thresholds_cfg_S* p_alfu_lka_thresholds_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->pre_ctrl_pos_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->pre_ctrl_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_info_pos_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_info_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_assist_pos_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_assist_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->re_pre_ctrl_time_th_100th_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->re_str_assist_time_th_100th_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_prectrl_pos_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_prectrl_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_str_assist_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_str_assist_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_str_assist_d_time_100th_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_prectrl_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_prectrl_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_str_assist_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_str_assist_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_str_assist_d_time_100th_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_prectrl_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_prectrl_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_str_assist_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_str_assist_pos_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_str_assist_d_time_100th_s[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_rel_cm = Decode_si16(p, p_pos);
    p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_abs_cm = Decode_si16(p, p_pos);
    p_alfu_lka_thresholds_cfg->prectrl_pos_off_lat_th_100th_mps = Decode_si16(p, p_pos);
    p_alfu_lka_thresholds_cfg->pre_ctrl_off_lat_speed_th_cmps = Decode_si16(p, p_pos);
    p_alfu_lka_thresholds_cfg->vru_curv_rad_activate_m = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ped_ttc_th_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->cyclist_ttc_th_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_ttc_th_ms[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->onc_ttc_lower_limit_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_ttc_th_ms[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->onc_curv_rad_activate_m = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_dtc_th_cm[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->onc_curv_rad_deactivate_m = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->pre_ctrl_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->pre_ctrl_end_pnt_1_cm = Decode_si8(p, p_pos);
    p_alfu_lka_thresholds_cfg->pre_ctrl_end_pnt_2_cm = Decode_si8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_info_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->str_info_pos_off_th_init_cm = Decode_si8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->str_assist_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_prectrl_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->onc_str_assist_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_prectrl_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->ovt_str_assist_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_prectrl_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_thresholds_cfg->vru_str_assist_start_pnt_cm[i] = Decode_si8(p, p_pos);
        }
    }
    p_alfu_lka_thresholds_cfg->prectrl_d_time_100th_s = Decode_u8(p, p_pos);
    p_alfu_lka_thresholds_cfg->prectrl_sb_time_100th_s = Decode_u8(p, p_pos);
    p_alfu_lka_thresholds_cfg->prectrl_pos_off_lat_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_lka_thresholds_cfg->str_assist_d_time_100th_s = Decode_u8(p, p_pos);
    p_alfu_lka_thresholds_cfg->str_assist_sb_time_100th_s = Decode_u8(p, p_pos);
    p_alfu_lka_thresholds_cfg->prectrl_pos_off_offset_abs_ena = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_ldw_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_ldw_cfg_S(struct ALFU_lka_ldw_cfg_S* p_alfu_lka_ldw_cfg,
                                const u8* p,
                                u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->pos_on_100th_gain[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->pos_on_th_max_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->pos_on_th_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->pos_off_th_cm[i] = Decode_si8(p, p_pos);
        }
    }
    p_alfu_lka_ldw_cfg->pos_on_offset_re_cm = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->lat_vel_off_th_100th_mps[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->on_time_th_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_alfu_lka_ldw_cfg->off_time_th_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    p_alfu_lka_ldw_cfg->is_ptf_ldw_active = Decode_u8(p, p_pos);
    p_alfu_lka_ldw_cfg->dshil_ldw_offset_cm = Decode_u8(p, p_pos);
    p_alfu_lka_ldw_cfg->dshil_ldw_gain_100th = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_critical_modes_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_critical_modes_S(struct ALFU_lka_critical_modes_S* p_alfu_lka_critical_modes,
                                       const u8* p,
                                       u32* p_pos)
{

    p_alfu_lka_critical_modes->desired_decel_cmps2 = Decode_u16(p, p_pos);
    p_alfu_lka_critical_modes->desired_speed_reduction_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->is_lane_marker_mode_critical = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->is_oncoming_mode_critical = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->is_overtaking_mode_critical = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->is_vru_mode_critical = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->is_road_edge_mode_critical = Decode_u8(p, p_pos);
    p_alfu_lka_critical_modes->offset_speed_decel_request_kmph = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_dms_safety_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_dms_safety_cfg_S(struct ALFU_lka_dms_safety_cfg_S* p_alfu_lka_dms_safety_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_alfu_lka_dms_safety_cfg->dsl_early_act_debounce_ms = Decode_u16(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_hold_time_gaze_ms = Decode_u16(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_hold_time_transient_ms = Decode_u16(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_max_fallback_time_ms = Decode_u16(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_lka_offset_cm = Decode_u8(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_lka_gain_100th = Decode_u8(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_ldw_offset_cm = Decode_u8(p, p_pos);
    p_alfu_lka_dms_safety_cfg->dsl_ldw_gain_100th = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_assistance_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_assistance_cfg_S(struct ALFU_lka_assistance_cfg_S* p_alfu_lka_assistance_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_thresholds_cfg_S(&p_alfu_lka_assistance_cfg->thresholds, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_ldw_cfg_S(&p_alfu_lka_assistance_cfg->ldw, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_critical_modes_S(&p_alfu_lka_assistance_cfg->critical_modes, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_dms_safety_cfg_S(&p_alfu_lka_assistance_cfg->dms_safety, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_assistance_cfg->corner_cut_curv_limits_pm[i] = Decode_f32(p, p_pos);
        }
    }
    p_alfu_lka_assistance_cfg->lm_offset_narrow_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->onc_offset_narrow_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->ovt_offset_narrow_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->vru_offset_narrow_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->re_early_crossing_dist_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->re_offset_rb_present_100th_s = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->lm_offset_hands_on_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->onc_offset_hands_on_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->ovt_offset_hands_on_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->vru_offset_hands_on_cm = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->re_offset_narrow_100th_s = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->re_offset_hands_on_100th_s = Decode_si16(p, p_pos);
    p_alfu_lka_assistance_cfg->host_determine_dep_rad_m = Decode_u16(p, p_pos);
    p_alfu_lka_assistance_cfg->assist_time_th_light_10th_s = Decode_u16(p, p_pos);
    p_alfu_lka_assistance_cfg->assist_time_th_mild_10th_s = Decode_u16(p, p_pos);
    p_alfu_lka_assistance_cfg->assist_time_th_critical_10th_s = Decode_u16(p, p_pos);
    p_alfu_lka_assistance_cfg->lanewidth_solid_cornercut_cm = Decode_u16(p, p_pos);
    p_alfu_lka_assistance_cfg->lm_gain_narrow_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->onc_gain_narrow_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->ovt_gain_narrow_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->vru_gain_narrow_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->lm_gain_hands_on_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->onc_gain_hands_on_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->ovt_gain_hands_on_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->vru_gain_hands_on_100th = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->lane_width_wide_th_10th_m = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->lane_width_narrow_th_10th_m = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->host_det_dep_spd_100th_mps = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_assistance_cfg->corner_cut_limits_inner_cm[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_assistance_cfg->corner_cut_limits_outer_cm[i] = Decode_si8(p, p_pos);
        }
    }
    p_alfu_lka_assistance_cfg->elk_only = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->allow_elk_with_lcs = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->allow_lka_lm_with_lcs = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->disable_winker_check_ovt = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->disable_winker_check_onc = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->disable_winker_check_re = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->disable_winker_check_vru = Decode_u8(p, p_pos);
    p_alfu_lka_assistance_cfg->is_lka_bicycle_overtake_enabled = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_alfu_lka_assistance_cfg->corner_cut_curv_lat_acc_dmps2[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_eshil_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_eshil_cfg_S(struct ALFU_lka_eshil_cfg_S* p_alfu_lka_eshil_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    p_alfu_lka_eshil_cfg->eshil_trajectory_timeout_us = Decode_u32(p, p_pos);
    p_alfu_lka_eshil_cfg->lanewidth_min_out_cm = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->lanewidth_min_in_cm = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->lanewidth_max_in_cm = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->lanewidth_max_out_cm = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->ovrl_throttle_pos_th_dpcnt = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->dec_time_driver_overrule_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_lka_eshil_cfg->eshil_speed_bp_kmph[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_lka_eshil_cfg->eshil_trigger_time_with_acc_10th_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_lka_eshil_cfg->eshil_trigger_time_10th_s[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_eshil_cfg->brake_insuff_d_time_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_lka_eshil_cfg->eshil_warning_time_10th_s[i] = Decode_u16(p, p_pos);
        }
    }
    p_alfu_lka_eshil_cfg->min_curve_radius_in_m = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->min_curve_radius_out_m = Decode_u16(p, p_pos);
    p_alfu_lka_eshil_cfg->lateral_offset_factor_max_pcnt = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->lower_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->lower_in_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->higher_in_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->higher_out_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->trgt_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->ovrl_str_trq_th_10th_Nm = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->ovrl_brake_pedal_pos_th_pcnt = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->enable_test_mode = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->acc_speed_reduction_th_kmph = Decode_u8(p, p_pos);
    p_alfu_lka_eshil_cfg->enable_acc_partial_brake_mode = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_maneuver_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_maneuver_cfg_S(struct ALFU_lka_maneuver_cfg_S* p_alfu_lka_maneuver_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_alfu_lka_maneuver_cfg->time_inhibit_post_pre_ovt_s = Decode_u8(p, p_pos);
    p_alfu_lka_maneuver_cfg->time_inhibit_post_post_ovt_s = Decode_u8(p, p_pos);
    p_alfu_lka_maneuver_cfg->time_inhibit_post_onc_eva_s = Decode_u8(p, p_pos);
    p_alfu_lka_maneuver_cfg->time_inhibit_highway_entry_s = Decode_u8(p, p_pos);
    p_alfu_lka_maneuver_cfg->time_inhibit_shil_s = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_lka_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_lka_cfg_S(struct ALFU_lka_cfg_S* p_alfu_lka_cfg,
                            const u8* p,
                            u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_driver_operation_cfg_S(&p_alfu_lka_cfg->driver_operation, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_vehicle_status_cfg_S(&p_alfu_lka_cfg->vehicle_status, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_environment_cfg_S(&p_alfu_lka_cfg->environment, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_assistance_cfg_S(&p_alfu_lka_cfg->assistance, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_eshil_cfg_S(&p_alfu_lka_cfg->lka_eshil_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_maneuver_cfg_S(&p_alfu_lka_cfg->maneuver_cfg, p, p_pos);
#endif
    p_alfu_lka_cfg->is_lka_lat_decel_req_on = Decode_u8(p, p_pos);
    p_alfu_lka_cfg->sys_latency_time_100th_s = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_cfg->logic_mode[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_alfu_lka_cfg->control_timing[i] = Decode_u8(p, p_pos);
        }
    }
    p_alfu_lka_cfg->always_plan_to_boundary_lane = Decode_u8(p, p_pos);
    p_alfu_lka_cfg->use_internal_termination = Decode_u8(p, p_pos);
    p_alfu_lka_cfg->switch_on_default = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_speed_thresh_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_slca_speed_thresh_cfg_S(struct ALFU_slca_speed_thresh_cfg_S* p_alfu_slca_speed_thresh_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    p_alfu_slca_speed_thresh_cfg->higher_out_active_kmph = Decode_u8(p, p_pos);
    p_alfu_slca_speed_thresh_cfg->higher_out_kmph = Decode_u8(p, p_pos);
    p_alfu_slca_speed_thresh_cfg->higher_in_kmph = Decode_u8(p, p_pos);
    p_alfu_slca_speed_thresh_cfg->lower_in_kmph = Decode_u8(p, p_pos);
    p_alfu_slca_speed_thresh_cfg->lower_out_kmph = Decode_u8(p, p_pos);
    p_alfu_slca_speed_thresh_cfg->lower_out_active_kmph = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_slca_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_slca_cfg_S(struct ALFU_slca_cfg_S* p_alfu_slca_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_slca_speed_thresh_cfg_S(&p_alfu_slca_cfg->speed_thresh, p, p_pos);
#endif
    p_alfu_slca_cfg->max_procedure_dur_ms = Decode_u32(p, p_pos);
    p_alfu_slca_cfg->max_wait_bef_reject_dur_ms = Decode_u32(p, p_pos);
    p_alfu_slca_cfg->min_time_to_lat_mvt_ms = Decode_u32(p, p_pos);
    p_alfu_slca_cfg->max_time_to_cross_line_ms = Decode_u32(p, p_pos);
    p_alfu_slca_cfg->overtaking_obj_ttc_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->side_obj_dtc_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->max_return_dur_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->max_manoeuvre_dur_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->min_reject_dur_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->overrule_ind_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->hod_level1_th_10th_s = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->hod_level2_th_10th_s = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lanewidth_max_in_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lanewidth_max_out_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lanewidth_min_in_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lanewidth_min_out_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->gen_lc_interval_period_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->ov_lc_interval_period_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->driver_suppress_ov_period_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_min_risk_ttc_bef_cop_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_med_risk_ttc_bef_cop_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_max_risk_ttc_bef_cop_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_min_risk_ttc_aft_cop_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_max_risk_ttc_aft_cop_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_max_hold_duration_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_max_req_duration_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_hold2ret_duration_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->ped_dist_cm = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->a_rear_obj_cmp2 = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->lc_time_buffer_ms = Decode_u16(p, p_pos);
    p_alfu_slca_cfg->t_b_rear_obj_10th_s = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->t_g_rear_obj_10th_s = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->max_pos_error_cm = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->adj_lane_usability_dec_ms = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->use_external_handsoff_lvl = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->is_lca_driver_monitored_activ = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->consider_driver_overrule = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->allow_slca_ped_check = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->allow_spd_chk_trans_to_abort = Decode_u8(p, p_pos);
    p_alfu_slca_cfg->reject_if_not_in_time = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_arb_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_arb_cfg_S(struct ALFU_arb_cfg_S* p_alfu_arb_cfg,
                            const u8* p,
                            u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_arb_cfg->lcs_cncl_lat_factor[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_alfu_arb_cfg->lcs_cncl_lat_acc_bp[i] = Decode_f32(p, p_pos);
        }
    }
    p_alfu_arb_cfg->lcs_low_spd_hptc_info_thd_kph = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_resu_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_lo_ctrl_cncl_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_ovrl_cncl_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lka_immediate_tran_100th_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_long_cncl_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_cncl_tran_ti_min = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_cncl_tran_ti_max = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lka_ini_grdl_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lka_cncl_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->eshil_ini_grdl_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->tran_susp_dly = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lka_pre_ctrl_cncl_tran_ti = Decode_f32(p, p_pos);
    p_alfu_arb_cfg->lcs_cncl_tran_crvt_rd_min = Decode_u16(p, p_pos);
    p_alfu_arb_cfg->lcs_cncl_tran_crvt_rd_max = Decode_u16(p, p_pos);
    p_alfu_arb_cfg->lka_activation_delay_ms = Decode_u16(p, p_pos);
    p_alfu_arb_cfg->is_eps_steer_mode_available = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_hmi_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_hmi_cfg_S(struct ALFU_hmi_cfg_S* p_alfu_hmi_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_alfu_hmi_cfg->wait_ready_beep_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_hmi_cfg->wait_run_beep_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_hmi_cfg->fail_beep_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_hmi_cfg->wait_run_ind_time_10th_s = Decode_u8(p, p_pos);
    p_alfu_hmi_cfg->buzzer_not_enabled_default = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_gen_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_gen_cfg_S(struct ALFU_gen_cfg_S* p_alfu_gen_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_alfu_gen_cfg->cycle_time_s = Decode_f32(p, p_pos);
    p_alfu_gen_cfg->str_spd_lp_cutoff_freq_Hz = Decode_f32(p, p_pos);
    p_alfu_gen_cfg->str_trq_lp_cutoff_freq_Hz = Decode_f32(p, p_pos);
    p_alfu_gen_cfg->reserved_1_u16 = Decode_u16(p, p_pos);
    p_alfu_gen_cfg->reserved_2_u16 = Decode_u16(p, p_pos);
    p_alfu_gen_cfg->wait_bulb_check_time_s = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->allow_lcs_slca_handsoff_driving = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->nop_spd_lower_out_th_kmph = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->nop_spd_lower_in_th_kmph = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->nop_spd_higher_in_th_kmph = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->nop_spd_higher_out_th_kmph = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->is_nop_enabled = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->reserved_1_u8 = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->reserved_2_u8 = Decode_u8(p, p_pos);
    p_alfu_gen_cfg->reserved_3_u8 = Decode_u8(p, p_pos);
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: ALFU_cfg_S*/
#if (ALFU_W_ENABLE == F_DAS_ON)
void SERL_DecALFU_cfg_S(struct ALFU_cfg_S* p_alfu_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lcs_cfg_S(&p_alfu_cfg->lcs_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_lka_cfg_S(&p_alfu_cfg->lka_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_slca_cfg_S(&p_alfu_cfg->slca_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_arb_cfg_S(&p_alfu_cfg->arb_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_hmi_cfg_S(&p_alfu_cfg->hmi_cfg, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_gen_cfg_S(&p_alfu_cfg->gen_cfg, p, p_pos);
#endif
}
#endif /* #if (ALFU_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_speed_limit_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_speed_limit_cfg_S(struct DIVA_speed_limit_cfg_S* p_diva_speed_limit_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_diva_speed_limit_cfg->min_response_time_s = Decode_f32(p, p_pos);
    p_diva_speed_limit_cfg->max_response_time_s = Decode_f32(p, p_pos);
    p_diva_speed_limit_cfg->early_warning_time_s = Decode_f32(p, p_pos);
    p_diva_speed_limit_cfg->time_dist_higher_spd_lim_s = Decode_f32(p, p_pos);
    p_diva_speed_limit_cfg->disable_response_time = Decode_u8(p, p_pos);
    p_diva_speed_limit_cfg->ignore_out_of_range = Decode_u8(p, p_pos);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_speed_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_set_speed_cfg_S(struct DIVA_set_speed_cfg_S* p_diva_set_speed_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    p_diva_set_speed_cfg->min_set_speed_kph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->min_set_speed_mph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->small_incr_size_kph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->big_incr_size_kph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->small_incr_size_mph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->big_incr_size_mph = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->set_speed_unavailable = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->max_delta_speed_th = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->available_in_off = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->available_in_failure = Decode_u8(p, p_pos);
    p_diva_set_speed_cfg->available_in_waiting = Decode_u8(p, p_pos);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_set_dist_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_set_dist_cfg_S(struct DIVA_set_dist_cfg_S* p_diva_set_dist_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    p_diva_set_dist_cfg->set_distance_default_idx = Decode_u8(p, p_pos);
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DIVA_cfg_S*/
#if (DIVA_W_ENABLE == F_DAS_ON)
void SERL_DecDIVA_cfg_S(struct DIVA_cfg_S* p_diva_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (DIVA_W_ENABLE == F_DAS_ON)
    SERL_DecDIVA_speed_limit_cfg_S(&p_diva_cfg->speed_limit_cfg, p, p_pos);
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)
    SERL_DecDIVA_set_speed_cfg_S(&p_diva_cfg->set_speed_cfg, p, p_pos);
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)
    SERL_DecDIVA_set_dist_cfg_S(&p_diva_cfg->set_dist_cfg, p, p_pos);
#endif
}
#endif /* #if (DIVA_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_pre_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_pre_overtake_cfg_S(struct DRSM_pre_overtake_cfg_S* p_drsm_pre_overtake_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_drsm_pre_overtake_cfg->str_whl_trq_pre_overtake_thr_mnm = Decode_u16(p, p_pos);
    p_drsm_pre_overtake_cfg->str_whl_trq_pre_overtake_no_blinker_thr_mnm = Decode_u16(p, p_pos);
    p_drsm_pre_overtake_cfg->str_trq_rate_preovt_thr_mnmps = Decode_u16(p, p_pos);
    p_drsm_pre_overtake_cfg->cntr_disable_preovt_thr_ms = Decode_u16(p, p_pos);
    p_drsm_pre_overtake_cfg->dist_to_line_pre_overtake_thr_cm = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->thr_hands_off_preovt_s = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->pre_ovt_dec_time_ms = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->dist_to_line_prev_overtake_no_blinker_thr_cm = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->lat_spd_pre_overtake_thr_cmps = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->toler_period_pre_overtake_blnk_s = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->toler_period_pre_overtake_noblnk_s = Decode_u8(p, p_pos);
    p_drsm_pre_overtake_cfg->enable_pre_obj_inhibit = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_post_overtake_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_post_overtake_cfg_S(struct DRSM_post_overtake_cfg_S* p_drsm_post_overtake_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_drsm_post_overtake_cfg->str_whl_trq_post_overtake_blnk_thr_mnm = Decode_u16(p, p_pos);
    p_drsm_post_overtake_cfg->str_whl_trq_post_overtake_noblnk_thr_mnm = Decode_u16(p, p_pos);
    p_drsm_post_overtake_cfg->str_trq_rate_postovt_thr_mnmps = Decode_u16(p, p_pos);
    p_drsm_post_overtake_cfg->cntr_disable_postovt_thr_ms = Decode_u16(p, p_pos);
    p_drsm_post_overtake_cfg->thr_lat_spd_postovt_cmps = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->dist_to_line_post_overtake_thr_blink_cm = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->dist_to_line_post_overtake_thr_no_blink_cm = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->post_ovt_dec_time_ms = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->thr_max_time_no_obj_postovt_s = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->thr_hands_off_postovt_s = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->toler_period_post_overtake_s = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->toler_period_post_overtake_blnk_s = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->toler_period_post_overtake_noblnk_s = Decode_u8(p, p_pos);
    p_drsm_post_overtake_cfg->time_disable_post_postovt_s = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_oncoming_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_oncoming_cfg_S(struct DRSM_oncoming_cfg_S* p_drsm_oncoming_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    p_drsm_oncoming_cfg->cntr_disable_onc_thr_ms = Decode_u16(p, p_pos);
    p_drsm_oncoming_cfg->thr_dist_to_line_onc_eva_blink_cm = Decode_u8(p, p_pos);
    p_drsm_oncoming_cfg->thr_dist_to_line_onc_eva_noblnk_cm = Decode_u8(p, p_pos);
    p_drsm_oncoming_cfg->thr_hands_off_onc_eva_s = Decode_u8(p, p_pos);
    p_drsm_oncoming_cfg->toler_period_onc_eva_blnk_s = Decode_u8(p, p_pos);
    p_drsm_oncoming_cfg->toler_period_onc_eva_noblnk_s = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_highway_entry_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_highway_entry_cfg_S(struct DRSM_highway_entry_cfg_S* p_drsm_highway_entry_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_drsm_highway_entry_cfg->thr_dist_to_line_high_entry_blink_cm = Decode_u16(p, p_pos);
    p_drsm_highway_entry_cfg->thr_dist_to_line_high_entry_noblnk_cm = Decode_u16(p, p_pos);
    p_drsm_highway_entry_cfg->cntr_disable_highway_thr_ms = Decode_u16(p, p_pos);
    p_drsm_highway_entry_cfg->highway_entry_timeout_s = Decode_u8(p, p_pos);
    p_drsm_highway_entry_cfg->thr_hands_off_highway_entry_s = Decode_u8(p, p_pos);
    p_drsm_highway_entry_cfg->enable_he_obj_inhibit = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_shil_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_shil_cfg_S(struct DRSM_shil_cfg_S* p_drsm_shil_cfg,
                             const u8* p,
                             u32* p_pos)
{

    p_drsm_shil_cfg->thr_hands_off_shil_s = Decode_u8(p, p_pos);
    p_drsm_shil_cfg->thr_dist_to_line_shil_cm = Decode_u8(p, p_pos);
    p_drsm_shil_cfg->thr_center_disable_shil_s = Decode_u8(p, p_pos);
    p_drsm_shil_cfg->enable_shil_obj_inhibit = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_dms_fault_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_dms_fault_cfg_S(struct DRSM_dms_fault_cfg_S* p_drsm_dms_fault_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    p_drsm_dms_fault_cfg->dsl_fault_window_time_ms = Decode_u16(p, p_pos);
    p_drsm_dms_fault_cfg->dsl_max_shifts = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: DRSM_cfg_S*/
#if (DRSM_W_ENABLE == F_DAS_ON)
void SERL_DecDRSM_cfg_S(struct DRSM_cfg_S* p_drsm_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_pre_overtake_cfg_S(&p_drsm_cfg->pre_overtake_cfg, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_post_overtake_cfg_S(&p_drsm_cfg->post_overtake_cfg, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_oncoming_cfg_S(&p_drsm_cfg->oncoming_cfg, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_highway_entry_cfg_S(&p_drsm_cfg->highway_entry_cfg, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_shil_cfg_S(&p_drsm_cfg->shil_cfg, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_dms_fault_cfg_S(&p_drsm_cfg->dms_fault, p, p_pos);
#endif
    p_drsm_cfg->trigger_intent_timeout_s = Decode_u8(p, p_pos);
    p_drsm_cfg->dist_to_line_activate_cm = Decode_u8(p, p_pos);
}
#endif /* #if (DRSM_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_headon_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void SERL_DecEFUL_headon_cfg_S(struct EFUL_headon_cfg_S* p_eful_headon_cfg,
                               const u8* p,
                               u32* p_pos)
{

    p_eful_headon_cfg->head_on_veh_lat_vel_in_mps = Decode_f32(p, p_pos);
    p_eful_headon_cfg->head_on_veh_lat_vel_out_mps = Decode_f32(p, p_pos);
    p_eful_headon_cfg->head_on_bike_stable_dtc_in_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_bike_stable_dtc_out_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_veh_stable_dtc_in_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_veh_stable_dtc_out_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_pd_stable_dtc_in_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_pd_stable_dtc_out_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_bicyc_stable_dtc_in_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_bicyc_stable_dtc_out_m = Decode_u16(p, p_pos);
    p_eful_headon_cfg->head_on_veh_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_veh_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_veh_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_veh_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_bike_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_bike_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_bike_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_bike_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_vru_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_vru_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_vru_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_vru_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_veh_angle_in_deg = Decode_u8(p, p_pos);
    p_eful_headon_cfg->head_on_veh_angle_out_deg = Decode_u8(p, p_pos);
    p_eful_headon_cfg->pd_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
}
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EFUL_cfg_S*/
#if (EFUL_W_ENABLE == F_DAS_ON)
void SERL_DecEFUL_cfg_S(struct EFUL_cfg_S* p_eful_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (EFUL_W_ENABLE == F_DAS_ON)
    SERL_DecEFUL_headon_cfg_S(&p_eful_cfg->headon_cfg, p, p_pos);
#endif
    p_eful_cfg->aes_ttc_steer_max_lat_accl_mps2 = Decode_f32(p, p_pos);
    p_eful_cfg->aes_max_silent_buffer_time_s = Decode_f32(p, p_pos);
    p_eful_cfg->aes_ttc_steer_max_jerk_mps3 = Decode_f32(p, p_pos);
    p_eful_cfg->safety_dist_vru_cm = Decode_f32(p, p_pos);
    p_eful_cfg->safety_dist_veh_cm = Decode_f32(p, p_pos);
    p_eful_cfg->safety_dist_bike_cm = Decode_f32(p, p_pos);
    p_eful_cfg->aes_max_heading_align_thrs_10th_sec = Decode_u16(p, p_pos);
    p_eful_cfg->aes_heading_align_dtc_cm = Decode_u16(p, p_pos);
    p_eful_cfg->aes_heading_align_lat_dist_cm = Decode_u16(p, p_pos);
    p_eful_cfg->oncoming_adj_lane_obj_ttc_ms = Decode_si16(p, p_pos);
    p_eful_cfg->lanewidth_min_in_cm = Decode_u16(p, p_pos);
    p_eful_cfg->lanewidth_min_out_cm = Decode_u16(p, p_pos);
    p_eful_cfg->lanewidth_max_in_cm = Decode_u16(p, p_pos);
    p_eful_cfg->lanewidth_max_out_cm = Decode_u16(p, p_pos);
    p_eful_cfg->str_speed_th_10th_degps = Decode_u16(p, p_pos);
    p_eful_cfg->str_angle_th_10th_deg = Decode_u16(p, p_pos);
    p_eful_cfg->str_speed_ret_th_10th_degps = Decode_u16(p, p_pos);
    p_eful_cfg->str_angle_ret_th_10th_deg = Decode_u16(p, p_pos);
    p_eful_cfg->str_trq_th_mnm = Decode_u16(p, p_pos);
    p_eful_cfg->dec_time_driver_evas_dir_ms = Decode_u16(p, p_pos);
    p_eful_cfg->dec_time_driver_overrule_ms = Decode_u16(p, p_pos);
    p_eful_cfg->time_since_dtc_zero_thresh_ms = Decode_u16(p, p_pos);
    p_eful_cfg->handsoff_max_thrs_ms = Decode_u16(p, p_pos);
    p_eful_cfg->ovrl_throttle_pos_th_dpcnt = Decode_u16(p, p_pos);
    p_eful_cfg->delta_lat_lane_jump_cm = Decode_u16(p, p_pos);
    p_eful_cfg->ess_support_start_time_ms = Decode_u16(p, p_pos);
    p_eful_cfg->front_adj_obj_time_gap_min_ms = Decode_u16(p, p_pos);
    p_eful_cfg->front_adj_obj_ttc_min_ms = Decode_u16(p, p_pos);
    p_eful_cfg->min_curve_radius_in_m = Decode_u16(p, p_pos);
    p_eful_cfg->min_curve_radius_out_m = Decode_u16(p, p_pos);
    p_eful_cfg->rear_adj_obj_time_gap_min_ms = Decode_u16(p, p_pos);
    p_eful_cfg->rear_adj_obj_ttc_min_ms = Decode_u16(p, p_pos);
    p_eful_cfg->coll_trgt_lost_stby_time_ms = Decode_u16(p, p_pos);
    p_eful_cfg->wait_for_driver_return_input_ms = Decode_u16(p, p_pos);
    p_eful_cfg->adj_lane_check_duration_ms = Decode_u16(p, p_pos);
    p_eful_cfg->lane_safety_margin_cm = Decode_si16(p, p_pos);
    p_eful_cfg->veh_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->veh_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->veh_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->veh_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->vru_lower_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->vru_lower_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->vru_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->vru_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->veh_rel_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->veh_rel_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_rel_higher_in_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->bike_rel_higher_out_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->ovrl_str_trq_th_10th_Nm = Decode_u8(p, p_pos);
    p_eful_cfg->ovrl_brake_pedal_pos_th_pcnt = Decode_u8(p, p_pos);
    p_eful_cfg->pd_cross_abs_rel_ang_max_th_deg = Decode_u8(p, p_pos);
    p_eful_cfg->pd_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
    p_eful_cfg->bicyc_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
    p_eful_cfg->static_object_max_th_kmph = Decode_u8(p, p_pos);
    p_eful_cfg->max_lat_acc_threshold_in_dmpss = Decode_u8(p, p_pos);
    p_eful_cfg->max_lat_acc_threshold_out_dmpss = Decode_u8(p, p_pos);
    p_eful_cfg->min_activatable_clear_in_dm = Decode_u8(p, p_pos);
    p_eful_cfg->min_activatable_clear_out_dm = Decode_u8(p, p_pos);
    p_eful_cfg->test_ignore_coll_trgt = Decode_u8(p, p_pos);
    p_eful_cfg->is_sim_aeb_ess_enable_cond = Decode_u8(p, p_pos);
    p_eful_cfg->is_sim_aeb_warning_or_braking = Decode_u8(p, p_pos);
    p_eful_cfg->is_test_mode = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_large_vehicle_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_vru_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_ptw_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_crossing_pd_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_return_to_path_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_no_lanes_allowed = Decode_u8(p, p_pos);
    p_eful_cfg->is_aes_enabled = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_enabled = Decode_u8(p, p_pos);
    p_eful_cfg->is_aes_head_on_enabled = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_head_on_enabled = Decode_u8(p, p_pos);
    p_eful_cfg->is_ess_on_oncoming_adj_lane_enabled = Decode_u8(p, p_pos);
}
#endif /* #if (EFUL_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_low_control_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_low_control_config_S(struct EGOW_low_control_config_S* p_egow_low_control_config,
                                       const u8* p,
                                       u32* p_pos)
{

    p_egow_low_control_config->low_control_filter_a1 = Decode_f32(p, p_pos);
    p_egow_low_control_config->low_control_filter_b0 = Decode_f32(p, p_pos);
    p_egow_low_control_config->low_control_filter_b1 = Decode_f32(p, p_pos);
    p_egow_low_control_config->handsoff_validation_time_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_egow_low_control_config->hands_off_thrd_lookup_table_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_egow_low_control_config->hands_on_thrd_lookup_table_100th[i] = Decode_u16(p, p_pos);
        }
    }
    p_egow_low_control_config->low_control_entry_time_ms = Decode_u16(p, p_pos);
    p_egow_low_control_config->low_control_exit_time_ms = Decode_u16(p, p_pos);
    p_egow_low_control_config->ext_hod_entry_time_ms = Decode_u16(p, p_pos);
    p_egow_low_control_config->ext_hod_exit_time_ms = Decode_u16(p, p_pos);
    p_egow_low_control_config->min_speed_threshold_kmh = Decode_u8(p, p_pos);
    p_egow_low_control_config->max_speed_threshold_kmh = Decode_u8(p, p_pos);
    p_egow_low_control_config->percentile_value = Decode_u8(p, p_pos);
    p_egow_low_control_config->enable_handsoff_validation = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_design_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_design_cfg_S(struct EGOW_design_cfg_S* p_egow_design_cfg,
                               const u8* p,
                               u32* p_pos)
{

    p_egow_design_cfg->offs_est_fwa_eg_min_yawrt_radps = Decode_f32(p, p_pos);
    p_egow_design_cfg->vely_vx_pow_factor = Decode_f32(p, p_pos);
    p_egow_design_cfg->max_pdu_global_time_diff_us = Decode_u32(p, p_pos);
    p_egow_design_cfg->max_time_diff_us = Decode_u32(p, p_pos);
    p_egow_design_cfg->offs_est_gyro_speed_min_mps_100th = Decode_u16(p, p_pos);
    p_egow_design_cfg->offs_est_gyro_speed_max_mps_100th = Decode_u16(p, p_pos);
    p_egow_design_cfg->envr_drv_st_det_max_speed_mps_100th = Decode_u16(p, p_pos);
    p_egow_design_cfg->vely_acc_pow_factor_100th = Decode_u16(p, p_pos);
    p_egow_design_cfg->wheel_pls_buff_size = Decode_u16(p, p_pos);
    p_egow_design_cfg->max_invalid_time_counts = Decode_u16(p, p_pos);
    p_egow_design_cfg->offs_est_fwa_speed_min_mps_10th = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_est_fwa_speed_max_mps = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_est_learn_factor_min_10th = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_est_learn_factor_max_10th = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_fwa_factor_pos = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_fwa_factor_neg = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_fwa_factor_absolute = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_long_acc_stab_thrsh_mps2_10th = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_fwa_stability_thresh_deg_10th = Decode_u8(p, p_pos);
    p_egow_design_cfg->envr_drv_st_det_min_speed_mps = Decode_u8(p, p_pos);
    p_egow_design_cfg->vely_bm_min_speed_kin_mps = Decode_u8(p, p_pos);
    p_egow_design_cfg->vely_bm_max_speed_kin_mps = Decode_u8(p, p_pos);
    p_egow_design_cfg->vely_max_speed_bm_mps = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_stwa_lpf_xv = Decode_u8(p, p_pos);
    p_egow_design_cfg->offs_stwa_lpf_yv = Decode_u8(p, p_pos);
    p_egow_design_cfg->vely_min_accy_bm_mps2_10th = Decode_si8(p, p_pos);
    p_egow_design_cfg->vely_vert_acc_weight_pos_10th = Decode_si8(p, p_pos);
    p_egow_design_cfg->enable_fwa_factor_estimation = Decode_u8(p, p_pos);
    p_egow_design_cfg->enable_eg_estimation = Decode_u8(p, p_pos);
    p_egow_design_cfg->enable_sg_estimation = Decode_u8(p, p_pos);
    p_egow_design_cfg->use_ntp_timestamp = Decode_u8(p, p_pos);
    p_egow_design_cfg->is_steerable_rear_axle = Decode_u8(p, p_pos);
    p_egow_design_cfg->enable_steerwhl_offset_comp = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_in_out_range_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_in_out_range_cfg_S(struct EGOW_in_out_range_cfg_S* p_egow_in_out_range_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_egow_in_out_range_cfg->data_sg_hi_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->data_sg_lo_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->data_eg_hi_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->data_eg_lo_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->out_yaw_rate_lo_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->out_yaw_rate_hi_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_yaw_rate_lo_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_yaw_rate_hi_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_pitch_rate_lo_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_pitch_rate_hi_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_roll_rate_lo_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_roll_rate_hi_radps = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_front_wheel_angle_lo_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_front_wheel_angle_hi_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_rear_wheel_angle_lo_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_rear_wheel_angle_hi_rad = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_long_lo_mps2 = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_lat_lo_mps2 = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_vertical_lo_mps2 = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_long_hi_mps2 = Decode_f32(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_frequency_hi_rpm = Decode_u16(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_lat_hi_mps2_1000th = Decode_u16(p, p_pos);
    p_egow_in_out_range_cfg->in_accel_vertical_hi_mps2_1000th = Decode_u16(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_pulses_hi_cnt = Decode_u16(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_pulses_lo_cnt = Decode_u16(p, p_pos);
    p_egow_in_out_range_cfg->in_vehicle_level_lo_m_1000th = Decode_si8(p, p_pos);
    p_egow_in_out_range_cfg->out_velocity_long_lo_mps = Decode_si8(p, p_pos);
    p_egow_in_out_range_cfg->out_velocity_lat_lo_mps = Decode_si8(p, p_pos);
    p_egow_in_out_range_cfg->in_yaw_rate_offset_ext_lo_radps_1000th = Decode_si8(p, p_pos);
    p_egow_in_out_range_cfg->in_yaw_rate_offset_ext_hi_radps_1000th = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_frequency_lo_rpm = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->out_velocity_long_hi_mps = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->in_vehicle_level_hi_m_1000th = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->out_velocity_lat_hi_mps = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_circ_ext_lo_m_10th = Decode_u8(p, p_pos);
    p_egow_in_out_range_cfg->in_wheel_circ_ext_hi_m_10th = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_driving_straight_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_driving_straight_config_S(struct EGOW_driving_straight_config_S* p_egow_driving_straight_config,
                                            const u8* p,
                                            u32* p_pos)
{

    p_egow_driving_straight_config->norm_vel_threshold = Decode_f32(p, p_pos);
    p_egow_driving_straight_config->str_whl_ang_off_alpha_gain = Decode_f32(p, p_pos);
    p_egow_driving_straight_config->str_whl_ang_off_lpf_coeff_1Hz = Decode_f32(p, p_pos);
    p_egow_driving_straight_config->str_whl_ang_off_lpf_gain_1Hz = Decode_f32(p, p_pos);
    p_egow_driving_straight_config->max_abs_yaw_rate_mradps_10th = Decode_u16(p, p_pos);
    p_egow_driving_straight_config->driving_straight_entry_time_ms = Decode_u16(p, p_pos);
    p_egow_driving_straight_config->strt_swa_offset_thrd_deg_10th = Decode_u16(p, p_pos);
    p_egow_driving_straight_config->drv_strt_min_spd_thrd_kmh = Decode_u8(p, p_pos);
    p_egow_driving_straight_config->drv_strt_max_spd_thrd_kmh = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_yaw_rate_config_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_yaw_rate_config_S(struct EGOW_yaw_rate_config_S* p_egow_yaw_rate_config,
                                    const u8* p,
                                    u32* p_pos)
{

    p_egow_yaw_rate_config->yaw_rate_offset_lpf_gain_1Hz = Decode_f32(p, p_pos);
    p_egow_yaw_rate_config->yaw_rate_offset_lpf_coeff_1Hz = Decode_f32(p, p_pos);
    p_egow_yaw_rate_config->yaw_rate_offset_alpha_gain = Decode_f32(p, p_pos);
    p_egow_yaw_rate_config->yaw_rate_offset_threshold_rads_1000th = Decode_u16(p, p_pos);
    p_egow_yaw_rate_config->yaw_rate_abs_err_thrd_rads = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGOW_cfg_S*/
#if (EGOW_W_ENABLE == F_DAS_ON)
void SERL_DecEGOW_cfg_S(struct EGOW_cfg_S* p_egow_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_low_control_config_S(&p_egow_cfg->low_control_config, p, p_pos);
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_design_cfg_S(&p_egow_cfg->design_config, p, p_pos);
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_in_out_range_cfg_S(&p_egow_cfg->input_output_range, p, p_pos);
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_driving_straight_config_S(&p_egow_cfg->driving_straight_config, p, p_pos);
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_yaw_rate_config_S(&p_egow_cfg->yaw_rate_config, p, p_pos);
#endif
    p_egow_cfg->eg_rad = Decode_f32(p, p_pos);
    p_egow_cfg->sg_rad = Decode_f32(p, p_pos);
    p_egow_cfg->eg_yaw_pol_a1 = Decode_f32(p, p_pos);
    p_egow_cfg->eg_yaw_pol_a2 = Decode_f32(p, p_pos);
    p_egow_cfg->eg_yaw_pol_a3 = Decode_f32(p, p_pos);
    p_egow_cfg->eg_min_bm_yawrate_radps = Decode_f32(p, p_pos);
    p_egow_cfg->straight_max_yaw_rate = Decode_f32(p, p_pos);
    p_egow_cfg->track_width_mm = Decode_u32(p, p_pos);
    p_egow_cfg->cog_height_mm = Decode_u32(p, p_pos);
    p_egow_cfg->enter_standstill_timer_thres_us = Decode_u32(p, p_pos);
    p_egow_cfg->eg_low_long_speed_cmps = Decode_u32(p, p_pos);
    p_egow_cfg->eg_high_long_speed_cmps = Decode_u32(p, p_pos);
    p_egow_cfg->eg_max_lat_acc_cmps2 = Decode_u32(p, p_pos);
    p_egow_cfg->mounting_x_m_100th = Decode_si16(p, p_pos);
    p_egow_cfg->mounting_z2_m_1000th = Decode_si16(p, p_pos);
    p_egow_cfg->straight_max_lat_acc_mps2_100th = Decode_si16(p, p_pos);
    p_egow_cfg->release_standstill_pulses_count = Decode_u16(p, p_pos);
    p_egow_cfg->front_weight_factor_10th = Decode_u8(p, p_pos);
    p_egow_cfg->imu_mount_pos_from_front_axle_m_10th = Decode_u8(p, p_pos);
    p_egow_cfg->pitch_rate_gain_10th = Decode_u8(p, p_pos);
    p_egow_cfg->vx_from_ax_gain_10th = Decode_si8(p, p_pos);
    p_egow_cfg->vx_from_ax_abs_gain_10th = Decode_si8(p, p_pos);
    p_egow_cfg->straight_dist_thr_factor_100th = Decode_si8(p, p_pos);
    p_egow_cfg->use_external_steering_velocity_flag = Decode_u8(p, p_pos);
    p_egow_cfg->enable_standstill_detection = Decode_u8(p, p_pos);
    p_egow_cfg->use_internal_velocity_flag = Decode_u8(p, p_pos);
    p_egow_cfg->enable_wheel_circum_correct = Decode_u8(p, p_pos);
    p_egow_cfg->enable_accel_signals_usage = Decode_u8(p, p_pos);
    p_egow_cfg->rear_axle_gain = Decode_u8(p, p_pos);
    p_egow_cfg->allow_yaw_rate_signal_compensation = Decode_u8(p, p_pos);
}
#endif /* #if (EGOW_W_ENABLE == F_DAS_ON) */

/*KEY: EGPR_cfg_S*/
#if (EGPR_W_ENABLE == F_DAS_ON)
void SERL_DecEGPR_cfg_S(struct EGPR_cfg_S* p_egpr_cfg,
                        const u8* p,
                        u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_egpr_cfg->range_table_cm[i] = Decode_si32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_egpr_cfg->vel_table_cmps[i] = Decode_si32(p, p_pos);
        }
    }
    p_egpr_cfg->vel_tau1 = Decode_f32(p, p_pos);
    p_egpr_cfg->yr_tau1 = Decode_f32(p, p_pos);
    p_egpr_cfg->yr_tau2 = Decode_f32(p, p_pos);
    p_egpr_cfg->min_vel_reg_pred_kph = Decode_u16(p, p_pos);
}
#endif /* #if (EGPR_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_pli_range_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void SERL_DecELCH_pli_range_S(struct ELCH_pli_range_S* p_elch_pli_range,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_elch_pli_range->ego_speeds_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_elch_pli_range->pli_range_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELCH_cfg_S*/
#if (ELCH_W_ENABLE == F_DAS_ON)
void SERL_DecELCH_cfg_S(struct ELCH_cfg_S* p_elch_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ELCH_W_ENABLE == F_DAS_ON)
    SERL_DecELCH_pli_range_S(&p_elch_cfg->pli_range, p, p_pos);
#endif
    p_elch_cfg->max_blink_interruption_s = Decode_f32(p, p_pos);
    p_elch_cfg->c0_rate_actv_thrs_low_cmps = Decode_f32(p, p_pos);
    p_elch_cfg->c0_rate_actv_thrs_high_cmps = Decode_f32(p, p_pos);
    p_elch_cfg->c0_rate_deactv_thrs_cmps = Decode_f32(p, p_pos);
    p_elch_cfg->c0_rate_filter_window_us = Decode_u32(p, p_pos);
    p_elch_cfg->max_lane_change_m = Decode_f32(p, p_pos);
    p_elch_cfg->max_offs_before_lane_change_m = Decode_f32(p, p_pos);
    p_elch_cfg->max_dist_actv_intention_m = Decode_f32(p, p_pos);
    p_elch_cfg->max_dist_actv_changing_m = Decode_f32(p, p_pos);
    p_elch_cfg->c0_rate_actv_thrs_wo_bli_cmps = Decode_f32(p, p_pos);
    p_elch_cfg->max_dist_actv_intent_wo_bli_m = Decode_f32(p, p_pos);
    p_elch_cfg->max_dist_actv_intent_pli_m = Decode_f32(p, p_pos);
    p_elch_cfg->max_dist_actv_intent_pli_w_bli_m = Decode_f32(p, p_pos);
    p_elch_cfg->pli_range_curve_cm = Decode_si16(p, p_pos);
    p_elch_cfg->pli_min_radius_straight_m = Decode_si16(p, p_pos);
}
#endif /* #if (ELCH_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_common_lateral_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_common_lateral_cfg_S(struct ELMO02_common_lateral_cfg_S* p_elmo02_common_lateral_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_elmo02_common_lateral_cfg->lane_departure_thresh_m = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->curvature_filter_param = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->lane_width_filter_param = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_max_str8_cap_angle_rad = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_min_curve_cap_angle_rad = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->max_dist_2_line_before_jump_m = Decode_f32(p, p_pos);
    p_elmo02_common_lateral_cfg->max_jump_dist_on_lane_change_m = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_elmo02_common_lateral_cfg->lane_width_drive_lut_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_elmo02_common_lateral_cfg->lane_center_thresh_m[i] = Decode_f32(p, p_pos);
        }
    }
    p_elmo02_common_lateral_cfg->min_straight_road_radius_m = Decode_u16(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_min_str8_radius_m = Decode_u16(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_max_curved_radius_m = Decode_u16(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_curve_radius_lah_m = Decode_u8(p, p_pos);
    p_elmo02_common_lateral_cfg->shadowl_cap_angle_lah_m = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_lcs_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_lcs_specific_cfg_S(struct ELMO02_lcs_specific_cfg_S* p_elmo02_lcs_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_elmo02_lcs_specific_cfg->dist_generic_2_extend_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->dist_estimate_2_extend_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_dist_vehi_follow_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->ctr_poly_shared_bnd_ratio = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->ctr_poly_single_bnd_ratio = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_d2lc_jump_on_bd_switch_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_d2lc_on_vf_2_estimate_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_d2c_jump_on_vf_2_estimate_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->min_dist_4_single_line_act_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->min_dist_4_vehi_follow_act_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_dist_line_re_4_act_m = Decode_f32(p, p_pos);
    p_elmo02_lcs_specific_cfg->keep_estimate_lane_usability_ms = Decode_u16(p, p_pos);
    p_elmo02_lcs_specific_cfg->keep_generic_lane_usability_ms = Decode_u16(p, p_pos);
    p_elmo02_lcs_specific_cfg->allow_single_line_activation = Decode_u8(p, p_pos);
    p_elmo02_lcs_specific_cfg->allow_vehi_follow_activation = Decode_u8(p, p_pos);
    p_elmo02_lcs_specific_cfg->vehi_follow_prio_over_estimate = Decode_u8(p, p_pos);
    p_elmo02_lcs_specific_cfg->allow_line_road_edge_act = Decode_u8(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_speed_vehi_follow_act_kph = Decode_u8(p, p_pos);
    p_elmo02_lcs_specific_cfg->max_speed_vehi_follow_deact_kph = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_elk_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_elk_specific_cfg_S(struct ELMO02_elk_specific_cfg_S* p_elmo02_elk_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_elmo02_elk_specific_cfg->max_dist_road_edge_tlc_m = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->saturation_lat_vel_tlc_cmps = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->lane_bnd_dist_filter_param = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->lane_bnd_lat_vel_filter_param = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->road_edg_dist_filter_param = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->road_edg_lat_vel_filter_param = Decode_f32(p, p_pos);
    p_elmo02_elk_specific_cfg->lka_thrshld_boundary_pos_to_line_cm = Decode_u16(p, p_pos);
    p_elmo02_elk_specific_cfg->lane_bnd_moving_averg_nb_sampl = Decode_u8(p, p_pos);
    p_elmo02_elk_specific_cfg->road_edg_moving_averg_nb_sampl = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_acc_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_acc_specific_cfg_S(struct ELMO02_acc_specific_cfg_S* p_elmo02_acc_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_elmo02_acc_specific_cfg->lah_curvature_filter_param = Decode_f32(p, p_pos);
    p_elmo02_acc_specific_cfg->curvature_lookahead_time_s = Decode_f32(p, p_pos);
    p_elmo02_acc_specific_cfg->min_detect_end_4_lah_curve_m = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_slca_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_slca_specific_cfg_S(struct ELMO02_slca_specific_cfg_S* p_elmo02_slca_specific_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_elmo02_slca_specific_cfg->boundary_stable_threshold_us = Decode_u32(p, p_pos);
    p_elmo02_slca_specific_cfg->lookahead_time_range_s = Decode_f32(p, p_pos);
    p_elmo02_slca_specific_cfg->boundary_unstable_threshold_us = Decode_u32(p, p_pos);
    p_elmo02_slca_specific_cfg->lane_width_tol_bumper = Decode_u8(p, p_pos);
    p_elmo02_slca_specific_cfg->lane_width_tol_lookahead = Decode_u8(p, p_pos);
    p_elmo02_slca_specific_cfg->allow_act_on_adj_road_edge = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_ess_specific_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_ess_specific_cfg_S(struct ELMO02_ess_specific_cfg_S* p_elmo02_ess_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_elmo02_ess_specific_cfg->curvature_filter_param = Decode_f32(p, p_pos);
    p_elmo02_ess_specific_cfg->min_stability_detection_time_ms = Decode_u16(p, p_pos);
    p_elmo02_ess_specific_cfg->min_re_stability_detect_time_ms = Decode_u16(p, p_pos);
    p_elmo02_ess_specific_cfg->min_drivable_lane_width_thrs_cm = Decode_u16(p, p_pos);
    p_elmo02_ess_specific_cfg->max_lookahead_distance_m = Decode_u8(p, p_pos);
    p_elmo02_ess_specific_cfg->safety_margin_in_abs_of_re_cm = Decode_u8(p, p_pos);
    p_elmo02_ess_specific_cfg->min_usable_line_length_m = Decode_u8(p, p_pos);
    p_elmo02_ess_specific_cfg->max_lane_width_tolerance_pct = Decode_u8(p, p_pos);
    p_elmo02_ess_specific_cfg->max_lane_width_tolerance_lookahead_pct = Decode_u8(p, p_pos);
    p_elmo02_ess_specific_cfg->safety_margin_re_cm = Decode_u8(p, p_pos);
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ELMO02_cfg_S*/
#if (ELMO02_W_ENABLE == F_DAS_ON)
void SERL_DecELMO02_cfg_S(struct ELMO02_cfg_S* p_elmo02_cfg,
                          const u8* p,
                          u32* p_pos)
{

#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_common_lateral_cfg_S(&p_elmo02_cfg->common_lateral_cfg, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_lcs_specific_cfg_S(&p_elmo02_cfg->lcs_specific_cfg, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_elk_specific_cfg_S(&p_elmo02_cfg->elk_specific_cfg, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_acc_specific_cfg_S(&p_elmo02_cfg->acc_specific_cfg, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_slca_specific_cfg_S(&p_elmo02_cfg->slca_specific_cfg, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_ess_specific_cfg_S(&p_elmo02_cfg->ess_specific_cfg, p, p_pos);
#endif
}
#endif /* #if (ELMO02_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_lat_preparation_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void SERL_DecESAB_lat_preparation_cfg_S(struct ESAB_lat_preparation_cfg_S* p_esab_lat_preparation_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_esab_lat_preparation_cfg->dist2ref_lookahead_time_s = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->distance_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->curvature_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->cap_angle_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->ywrt_based_cap_angle_pole = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->lin_lookahead_time_s = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->lah_distance_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->lah_curvature_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->curve_radius_lah_time_s = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->cap_angle_lah_time_s = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->lah_cap_angle_filtering_param = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->lah_curvature_recover_time_s = Decode_f32(p, p_pos);
    p_esab_lat_preparation_cfg->dist2ref_use_lin_lookahead = Decode_u8(p, p_pos);
}
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESAB_cfg_S*/
#if (ESAB_W_ENABLE == F_DAS_ON)
void SERL_DecESAB_cfg_S(struct ESAB_cfg_S* p_esab_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ESAB_W_ENABLE == F_DAS_ON)
    SERL_DecESAB_lat_preparation_cfg_S(&p_esab_cfg->lat_preparation_cfg, p, p_pos);
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)
    SERL_DecESAB_lat_preparation_cfg_S(&p_esab_cfg->lat_preparation_ess_cfg, p, p_pos);
#endif
    p_esab_cfg->use_lcs_controller_for_lka = Decode_u8(p, p_pos);
    p_esab_cfg->use_lah_cap_angle = Decode_u8(p, p_pos);
    p_esab_cfg->use_split_curv_radius = Decode_u8(p, p_pos);
}
#endif /* #if (ESAB_W_ENABLE == F_DAS_ON) */

/*KEY: ESPL_cfg_S*/
#if (ESPL_W_ENABLE == F_DAS_ON)
void SERL_DecESPL_cfg_S(struct ESPL_cfg_S* p_espl_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_espl_cfg->ess_cap_angle_tol_10th_mrad = Decode_u16(p, p_pos);
    p_espl_cfg->aes_cap_angle_tol_10th_mrad = Decode_u16(p, p_pos);
    p_espl_cfg->test_dtc_cm = Decode_u16(p, p_pos);
    p_espl_cfg->test_lateral_overlap_cm = Decode_u16(p, p_pos);
    p_espl_cfg->ess_max_lat_acc_dmps2 = Decode_u8(p, p_pos);
    p_espl_cfg->aes_max_lat_acc_dmps2 = Decode_u8(p, p_pos);
    p_espl_cfg->ess_target_lat_acc_dmps2 = Decode_u8(p, p_pos);
    p_espl_cfg->aes_target_lat_acc_dmps2 = Decode_u8(p, p_pos);
    p_espl_cfg->ess_head_on_trgt_spd_fac_100th = Decode_u8(p, p_pos);
    p_espl_cfg->aes_head_on_trgt_spd_fac_100th = Decode_u8(p, p_pos);
    p_espl_cfg->lane_safety_margin_dm = Decode_u8(p, p_pos);
    p_espl_cfg->adj_lane_safety_margin_dm = Decode_u8(p, p_pos);
    p_espl_cfg->time_after_coll_traj_ends_10th_s = Decode_u8(p, p_pos);
    p_espl_cfg->lat_safety_dist_cm = Decode_u8(p, p_pos);
    p_espl_cfg->lat_safety_dist_motorbike_cm = Decode_u8(p, p_pos);
    p_espl_cfg->lat_safety_dist_vru_cm = Decode_u8(p, p_pos);
    p_espl_cfg->lat_safety_dist_vru_spd_fac_100th = Decode_u8(p, p_pos);
    p_espl_cfg->keep_last_valid_trgt_pos_10th_s = Decode_u8(p, p_pos);
    p_espl_cfg->ess_lat_offset_plan_traj_tol_cm = Decode_u8(p, p_pos);
    p_espl_cfg->aes_lat_offset_plan_traj_tol_cm = Decode_u8(p, p_pos);
    p_espl_cfg->ess_head_on_max_lat_disp_dm = Decode_u8(p, p_pos);
    p_espl_cfg->aes_head_on_max_lat_disp_dm = Decode_u8(p, p_pos);
    p_espl_cfg->is_test_mode = Decode_u8(p, p_pos);
}
#endif /* #if (ESPL_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_acc_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_acc_cfg_S(struct FUSA_acc_cfg_S* p_fusa_acc_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_fusa_acc_cfg->accel_max_s1_cmps2 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->accel_max_s2_cmps2 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_max_s1_cmps2 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_max_s2_cmps2 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_jerk_max_s1_cmps3 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_jerk_max_s2_cmps3 = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_speed_threshold_s1_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->decel_speed_threshold_s2_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->accel_speed_threshold_s1_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->accel_speed_threshold_s2_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->jerk_speed_threshold_s1_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->jerk_speed_threshold_s2_cmps = Decode_u16(p, p_pos);
    p_fusa_acc_cfg->avg_sliding_time_10th_s = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->jerk_avg_sliding_time_10th_s = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->mrm_acc_pdl_pos_lim_pcnt = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_current_accel_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_target_accel_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_current_decel_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_target_decel_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_current_jerk_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_target_jerk_limits = Decode_u8(p, p_pos);
    p_fusa_acc_cfg->enable_fusa = Decode_u8(p, p_pos);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_handsoff_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_lcs_handsoff_cfg_S(struct FUSA_lcs_handsoff_cfg_S* p_fusa_lcs_handsoff_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_fusa_lcs_handsoff_cfg->level2_straight_time_10th_s = Decode_u16(p, p_pos);
    p_fusa_lcs_handsoff_cfg->level2_curvature_time_10th_s = Decode_u16(p, p_pos);
    p_fusa_lcs_handsoff_cfg->level3_straight_time_10th_s = Decode_u16(p, p_pos);
    p_fusa_lcs_handsoff_cfg->level3_curvature_time_10th_s = Decode_u16(p, p_pos);
    p_fusa_lcs_handsoff_cfg->hod_level4_th_10th_s = Decode_u16(p, p_pos);
    p_fusa_lcs_handsoff_cfg->mrm_stage1_th_10th_s = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_fusa_lcs_handsoff_cfg->level1_straight_time_s[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_fusa_lcs_handsoff_cfg->level1_curvature_time_s[i] = Decode_u16(p, p_pos);
        }
    }
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_lcs_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_lcs_cfg_S(struct FUSA_lcs_cfg_S* p_fusa_lcs_cfg,
                            const u8* p,
                            u32* p_pos)
{

#if (FUSA_W_ENABLE == F_DAS_ON)
    SERL_DecFUSA_lcs_handsoff_cfg_S(&p_fusa_lcs_cfg->lcs_handsoff, p, p_pos);
#endif
    p_fusa_lcs_cfg->lcs_resu_tran_ti = Decode_f32(p, p_pos);
    p_fusa_lcs_cfg->later_jrk_sliding_time_s = Decode_f32(p, p_pos);
    p_fusa_lcs_cfg->max_allowed_lat_acc_cmps2 = Decode_u16(p, p_pos);
    p_fusa_lcs_cfg->max_allowed_lat_jerk_cmps3 = Decode_u16(p, p_pos);
    p_fusa_lcs_cfg->lcs_str_trq_cncl_th_10th_Nm = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->max_drv_whl_no_trq_ratio_10th_Nm = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->lcs_str_trq_cncl_keep_10th_s = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->lcs_str_spd_cncl_thresh_degps = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_hod_monitor = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_drv_takovr_monitor = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_str_req_ramp_monitor = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_lat_acc_monitoring = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_lat_jerk_monitoring = Decode_u8(p, p_pos);
    p_fusa_lcs_cfg->enable_fusa = Decode_u8(p, p_pos);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_data_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_cfg_data_S(struct FUSA_cfg_data_S* p_fusa_cfg_data,
                             const u8* p,
                             u32* p_pos)
{

#if (FUSA_W_ENABLE == F_DAS_ON)
    SERL_DecFUSA_acc_cfg_S(&p_fusa_cfg_data->acc_cfg, p, p_pos);
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)
    SERL_DecFUSA_lcs_cfg_S(&p_fusa_cfg_data->lcs_cfg, p, p_pos);
#endif
    p_fusa_cfg_data->fault_confirmation_time_cycles = Decode_u8(p, p_pos);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: FUSA_cfg_S*/
#if (FUSA_W_ENABLE == F_DAS_ON)
void SERL_DecFUSA_cfg_S(struct FUSA_cfg_S* p_fusa_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (FUSA_W_ENABLE == F_DAS_ON)
    SERL_DecFUSA_cfg_data_S(&p_fusa_cfg->data, p, p_pos);
#endif
    p_fusa_cfg->crc8 = Decode_u8(p, p_pos);
}
#endif /* #if (FUSA_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_low_control_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_low_control_cfg_S(struct HODL_low_control_cfg_S* p_hodl_low_control_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_hodl_low_control_cfg->low_control_filter_a1 = Decode_f32(p, p_pos);
    p_hodl_low_control_cfg->low_control_filter_b0 = Decode_f32(p, p_pos);
    p_hodl_low_control_cfg->low_control_filter_b1 = Decode_f32(p, p_pos);
    p_hodl_low_control_cfg->handsoff_validation_time_ms = Decode_u16(p, p_pos);
    p_hodl_low_control_cfg->low_control_entry_time_ms = Decode_u16(p, p_pos);
    p_hodl_low_control_cfg->low_control_exit_time_ms = Decode_u16(p, p_pos);
    p_hodl_low_control_cfg->ext_hod_entry_time_ms = Decode_u16(p, p_pos);
    p_hodl_low_control_cfg->ext_hod_exit_time_ms = Decode_u16(p, p_pos);
    p_hodl_low_control_cfg->min_speed_threshold_kmh = Decode_u8(p, p_pos);
    p_hodl_low_control_cfg->max_speed_threshold_kmh = Decode_u8(p, p_pos);
    p_hodl_low_control_cfg->enable_handsoff_validation = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_hodl_low_control_cfg->hands_off_thrd_lookup_table_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_hodl_low_control_cfg->hands_on_thrd_lookup_table_100th[i] = Decode_u16(p, p_pos);
        }
    }
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_online_calib_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_online_calib_cfg_S(struct HODL_online_calib_cfg_S* p_hodl_online_calib_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_hodl_online_calib_cfg->bpf_b0 = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->bpf_b1 = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->bpf_b2 = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->bpf_a1 = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->bpf_a2 = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->rls_forget_fctr = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->interv_lpf_gain = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->interv_lpf_coeff = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->interv_alpha = Decode_f32(p, p_pos);
    p_hodl_online_calib_cfg->handson_energy_threshold_mnm2 = Decode_u32(p, p_pos);
    p_hodl_online_calib_cfg->onl_torq_offset_threshold_low_mnm = Decode_si16(p, p_pos);
    p_hodl_online_calib_cfg->onl_torq_offset_threshold_high_mnm = Decode_si16(p, p_pos);
    p_hodl_online_calib_cfg->testing_bias_mnm = Decode_si16(p, p_pos);
    p_hodl_online_calib_cfg->energy_window_size_ms = Decode_u16(p, p_pos);
    p_hodl_online_calib_cfg->online_calib_torq_entry_rate_mnmps = Decode_u16(p, p_pos);
    p_hodl_online_calib_cfg->onl_fric_torq_threshold_low_mnm = Decode_u16(p, p_pos);
    p_hodl_online_calib_cfg->onl_fric_torq_threshold_high_mnm = Decode_u16(p, p_pos);
    p_hodl_online_calib_cfg->use_corrected_torque = Decode_u8(p, p_pos);
    p_hodl_online_calib_cfg->steer_ctrl_factor_thr = Decode_u8(p, p_pos);
    p_hodl_online_calib_cfg->use_intervention_estimator = Decode_u8(p, p_pos);
    p_hodl_online_calib_cfg->lat_accel_thr_10th_mps2 = Decode_u8(p, p_pos);
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODL_cfg_S*/
#if (HODL_W_ENABLE == F_DAS_ON)
void SERL_DecHODL_cfg_S(struct HODL_cfg_S* p_hodl_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (HODL_W_ENABLE == F_DAS_ON)
    SERL_DecHODL_low_control_cfg_S(&p_hodl_cfg->low_control_config, p, p_pos);
#endif
#if (HODL_W_ENABLE == F_DAS_ON)
    SERL_DecHODL_online_calib_cfg_S(&p_hodl_cfg->online_calib_config, p, p_pos);
#endif
}
#endif /* #if (HODL_W_ENABLE == F_DAS_ON) */

/*KEY: HODN_cfg_S*/
#if (HODN_W_ENABLE == F_DAS_ON)
void SERL_DecHODN_cfg_S(struct HODN_cfg_S* p_hodn_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_hodn_cfg->hands_off_decision_time_ms = Decode_u16(p, p_pos);
    p_hodn_cfg->hands_on_decision_time_ms = Decode_u16(p, p_pos);
    p_hodn_cfg->prob_hands_off_thr_100th = Decode_u8(p, p_pos);
    p_hodn_cfg->prob_hands_on_thr_100th = Decode_u8(p, p_pos);
    p_hodn_cfg->smoothing_window_cycles = Decode_u8(p, p_pos);
    p_hodn_cfg->skip_cycles = Decode_u8(p, p_pos);
}
#endif /* #if (HODN_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_curv_plan_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_curv_plan_cfg_S(struct LAAP_curv_plan_cfg_S* p_laap_curv_plan_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_curv_plan_cfg->lat_acc_dmpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_curv_plan_cfg->ref_curv_lah_time_10th_s = Decode_u8(p, p_pos);
    p_laap_curv_plan_cfg->max_shift_cm = Decode_u8(p, p_pos);
    p_laap_curv_plan_cfg->min_radius_10th_km = Decode_u8(p, p_pos);
    p_laap_curv_plan_cfg->margin_fac_100th = Decode_u8(p, p_pos);
    p_laap_curv_plan_cfg->margin_fac_oncoming_100th = Decode_u8(p, p_pos);
    p_laap_curv_plan_cfg->rate_limit_cmps = Decode_u8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lcs_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_lcs_specific_cfg_S(struct LAAP_lcs_specific_cfg_S* p_laap_lcs_specific_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_curv_plan_cfg_S(&p_laap_lcs_specific_cfg->curv_plan_cfg, p, p_pos);
#endif
    p_laap_lcs_specific_cfg->y_ctr_rate_lim_inc_width_mps = Decode_f32(p, p_pos);
    p_laap_lcs_specific_cfg->y_ctr_rate_lim_dec_width_mps = Decode_f32(p, p_pos);
    p_laap_lcs_specific_cfg->y_ctr_rate_lim_st_change_mps = Decode_f32(p, p_pos);
    p_laap_lcs_specific_cfg->max_ref_off_4_rate_lim_act_m = Decode_f32(p, p_pos);
    p_laap_lcs_specific_cfg->min_ref_off_4_rate_lim_deac_m = Decode_f32(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_lka_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_lka_specific_cfg_S(struct LAAP_lka_specific_cfg_S* p_laap_lka_specific_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_laap_lka_specific_cfg->correction_offset_cm = Decode_si8(p, p_pos);
    p_laap_lka_specific_cfg->ego_motion_limit_fac_perc = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan1_desired_ref_ofs_cm = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan1_max_lat_acc_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan1_smooth_fac_100th = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->plan2_desired_ref_ofs_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_lka_specific_cfg->plan2_max_lat_acc_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan2_smooth_fac_100th = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan3_desired_ref_ofs_cm = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan3_max_lat_acc_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan3_smooth_fac_100th = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->plan4_desired_ref_ofs_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_lka_specific_cfg->plan4_max_lat_acc_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan4_smooth_fac_100th = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->plan24_phase2_start_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->plan24_phase2_ofs_shift_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_lka_specific_cfg->plan24_phase2_ramp_rate_cmps = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->plan24_use_external_offset = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->finish_cap_angle_1s_y_shift_cm[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_lka_specific_cfg->finish_max_pos_error_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_lka_specific_cfg->threshold_hands_off_time_s = Decode_u8(p, p_pos);
    p_laap_lka_specific_cfg->use_plan_approach = Decode_u8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_shil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_shil_specific_cfg_S(struct LAAP_shil_specific_cfg_S* p_laap_shil_specific_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_laap_shil_specific_cfg->steer_wheel_trq_filter_cof_hz = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->steer_wheel_trq_exceed_th_nm = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->steer_wheel_trq_exceed_time_s = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->activation_delay_time_s = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->reactivation_delay_time_s = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->lane_center_offset_m = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->rampup_rate_mps = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->slow_rampdown_rate_mps = Decode_f32(p, p_pos);
    p_laap_shil_specific_cfg->fast_rampdown_rate_mps = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_laap_shil_specific_cfg->shil_ref_offset_lwidth_bp_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_laap_shil_specific_cfg->shil_ref_offset_lut_cm[i] = Decode_u16(p, p_pos);
        }
    }
    p_laap_shil_specific_cfg->pshil_trgt_lat_acc_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_shil_specific_cfg->pshil_ofs_cm = Decode_u8(p, p_pos);
    p_laap_shil_specific_cfg->min_boundary_margin_cm = Decode_u8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_slca_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_slca_specific_cfg_S(struct LAAP_slca_specific_cfg_S* p_laap_slca_specific_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_laap_slca_specific_cfg->max_abs_lat_acceleration = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_slca_specific_cfg->max_lat_acceleration[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_slca_specific_cfg->max_lat_jerk[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_slca_specific_cfg->start_lat_acceleration_jump[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_slca_specific_cfg->max_lat_acceleration_return[i] = Decode_f32(p, p_pos);
        }
    }
    p_laap_slca_specific_cfg->pt_of_no_return_y_dist = Decode_f32(p, p_pos);
    p_laap_slca_specific_cfg->max_delta_lat_acc_lane_prediction = Decode_f32(p, p_pos);
    p_laap_slca_specific_cfg->max_time = Decode_f32(p, p_pos);
    p_laap_slca_specific_cfg->ego_motion_limit_fac_perc = Decode_u8(p, p_pos);
    p_laap_slca_specific_cfg->min_time_ego_lane_10th_s = Decode_u8(p, p_pos);
    p_laap_slca_specific_cfg->abort_cap_ang_1s_y_shift_cm = Decode_u8(p, p_pos);
    p_laap_slca_specific_cfg->use_last_point_for_return_path = Decode_u8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_dshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_dshil_specific_cfg_S(struct LAAP_dshil_specific_cfg_S* p_laap_dshil_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_laap_dshil_specific_cfg->limits_ctrl_margin_vel_kph_x[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_laap_dshil_specific_cfg->limits_ctrl_margin_perc_y[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_dshil_specific_cfg->limits_dist_to_road_edge_cm = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_laap_dshil_specific_cfg->limits_lat_acc_dmpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_laap_dshil_specific_cfg->steer_ratio_act_100th = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->steer_ratio_filt_10th_hz = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->ofs_detect_min_shift_cm = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->ofs_detect_ang_1s_y_shift_cm = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->ofs_detect_time_10th_s = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->ofs_detect_time_back_shift_10th_s = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->deact_curv_1s_y_shift_cm = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->deact_rampdown_rate_cmps = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->act_min_vel_kph = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->act_max_vel_kph = Decode_u8(p, p_pos);
    p_laap_dshil_specific_cfg->enable_driver_shil = Decode_u8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_eshil_specific_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_eshil_specific_cfg_S(struct LAAP_eshil_specific_cfg_S* p_laap_eshil_specific_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_laap_eshil_specific_cfg->safety_dist_side_vru_dm = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->safety_dist_rear_vru_dm = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->safety_dist_side_veh_dm = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->safety_dist_rear_veh_dm = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->safety_dist_lane_cm = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->time_after_trgt_crossed_10th_s = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->max_abs_lat_accel_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->max_rel_lat_accel_10th_m_s2 = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->max_abs_lat_jerk_10th_m_s3 = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->ego_motion_limit_fac_perc = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->enable_test_mode = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->test_mode_object_ttc_10th_s = Decode_u8(p, p_pos);
    p_laap_eshil_specific_cfg->test_mode_ego_lane_clearance_dm = Decode_si8(p, p_pos);
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LAAP_cfg_S*/
#if (LAAP_W_ENABLE == F_DAS_ON)
void SERL_DecLAAP_cfg_S(struct LAAP_cfg_S* p_laap_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_lcs_specific_cfg_S(&p_laap_cfg->lcs_specific_cfg, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_lka_specific_cfg_S(&p_laap_cfg->lka_specific_cfg, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_shil_specific_cfg_S(&p_laap_cfg->shil_specific_cfg, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_slca_specific_cfg_S(&p_laap_cfg->slca_specific_cfg, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_dshil_specific_cfg_S(&p_laap_cfg->dshil_specific_cfg, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_eshil_specific_cfg_S(&p_laap_cfg->eshil_specific_cfg, p, p_pos);
#endif
}
#endif /* #if (LAAP_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_core_parameters_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_core_parameters_S(struct LACT_core_parameters_S* p_lact_core_parameters,
                                    const u8* p,
                                    u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_core_parameters->lc_err_angle_gain_lut[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_core_parameters->lc_err_pos_gain_lut[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_core_parameters->lc_yaw_rate_err_gain_lut[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_core_parameters->lc_feedforward_gain_lut[i] = Decode_f32(p, p_pos);
        }
    }
    p_lact_core_parameters->lc_integral_curve_time_ms = Decode_u16(p, p_pos);
    p_lact_core_parameters->lc_integral_curve_max_mrad = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_core_parameters->lc_road_banking_gain_lut[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_llc_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_llc_config_S(struct LACT_llc_config_S* p_lact_llc_config,
                               const u8* p,
                               u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_llc_config->llc_inst_value_ff_speed_lut[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_llc_config->llc_inst_value_ff_derivative_entry[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_llc_config->llc_inst_value_ff_derivative_exit[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_llc_config->llc_inst_val_p_gain_lut[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lact_llc_config->llc_inst_value_d_gain_lut[i] = Decode_u16(p, p_pos);
        }
    }
    p_lact_llc_config->llc_inst_val_i_gain = Decode_u16(p, p_pos);
    p_lact_llc_config->llc_inst_val_i_torq_lim_100th_nm = Decode_u8(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_rate_limiter_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_rate_limiter_config_S(struct LACT_rate_limiter_config_S* p_lact_rate_limiter_config,
                                        const u8* p,
                                        u32* p_pos)
{

    p_lact_rate_limiter_config->out_rate_rampup_nmps = Decode_u16(p, p_pos);
    p_lact_rate_limiter_config->out_rate_rampdown_nmps = Decode_u16(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_curv_based_limit_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_curv_based_limit_config_S(struct LACT_curv_based_limit_config_S* p_lact_curv_based_limit_config,
                                            const u8* p,
                                            u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lut_x_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lat_acc_lut_a_dmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lat_acc_ffwd_lut_a_dmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lat_jerk_lut_j_dmpsss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lat_jerk_ffwd_lut_j_dmpsss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_lact_curv_based_limit_config->lat_jerk_cap_lut_j_dmpsss[i] = Decode_u8(p, p_pos);
        }
    }
    p_lact_curv_based_limit_config->min_limit_radius_for_ffwd_m = Decode_u8(p, p_pos);
    p_lact_curv_based_limit_config->act_lat_acc_ffwd_limits = Decode_u8(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_adv_ramp_up_freeze_cfg_S*/
void SERL_DecLACT_adv_ramp_up_freeze_cfg_S(struct LACT_adv_ramp_up_freeze_cfg_S* p_lact_adv_ramp_up_freeze_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

    p_lact_adv_ramp_up_freeze_cfg->default_up_rate_limit_100th_ps = Decode_u16(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->min_up_rate_limit_100th_ps = Decode_u16(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->default_delta_1s_lah_pos_cm = Decode_u8(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->min_delta_1s_lah_pos_cm = Decode_u8(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->ctrl_margin_for_min_up_limiter_perc = Decode_u8(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->max_lat_acc_thres_dmpss = Decode_u8(p, p_pos);
    p_lact_adv_ramp_up_freeze_cfg->min_lat_acc_thres_dmpss = Decode_u8(p, p_pos);
}

/*KEY: LACT_dtorq_based_ratio_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_dtorq_based_ratio_config_S(struct LACT_dtorq_based_ratio_config_S* p_lact_dtorq_based_ratio_config,
                                             const u8* p,
                                             u32* p_pos)
{

    SERL_DecLACT_adv_ramp_up_freeze_cfg_S(&p_lact_dtorq_based_ratio_config->adv_ramp_up_freeze_cfg, p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lact_dtorq_based_ratio_config->ref_magnitude_lut_100th_nm_x[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lact_dtorq_based_ratio_config->ref_ratio_lut_100th_y[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->vel_lut_kph_x[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->shift_mag_vel_lut_100th_nm_y0[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->shift_mag_vel_lut_100th_nm_y1[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->lane_lim_margin_pos_lut_perc_x[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->lane_lim_ratio_pos_lut_100th_y[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->lane_lim_fac_vel_lut_100th_z[i] = Decode_u8(p, p_pos);
        }
    }
    p_lact_dtorq_based_ratio_config->lane_lim_max_ctrl_margin_cm = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_dtorq_based_ratio_config->lka_shift_ratio_vel_lut_y1[i] = Decode_si8(p, p_pos);
        }
    }
    p_lact_dtorq_based_ratio_config->torque_filt_10th_hz = Decode_u8(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_usg_estimator_config_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_usg_estimator_config_S(struct LACT_usg_estimator_config_S* p_lact_usg_estimator_config,
                                         const u8* p,
                                         u32* p_pos)
{

    p_lact_usg_estimator_config->min_vel_kph = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->min_lat_acc_dmpss = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->max_jerk_dmpsss = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->max_dtorq_10th_Nm = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->min_steer_ctrl_fac_perc = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->lat_acc_filt_freq_10th_hz = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->usg_filt_freq_100th_hz = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->usg_max_margin_perc = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->usg_min_margin_perc = Decode_u8(p, p_pos);
    p_lact_usg_estimator_config->estimator_mode = Decode_u8(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LACT_dtorq_pos_err_lim_S*/
void SERL_DecLACT_dtorq_pos_err_lim_S(struct LACT_dtorq_pos_err_lim_S* p_lact_dtorq_pos_err_lim,
                                      const u8* p,
                                      u32* p_pos)
{

    p_lact_dtorq_pos_err_lim->min_pos_limit_cm = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->hoff_up_limiter_cmps = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->hon_down_limiter_cmps = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->dtorq_threshold_100th_nm = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->pos_rate_cut_off_freq_100th_hz = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->min_ang_limit_mrad = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->hoff_up_ang_limiter_mradps = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->hon_down_ang_limiter_mradps = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->is_disabled = Decode_u8(p, p_pos);
    p_lact_dtorq_pos_err_lim->reserve = Decode_u8(p, p_pos);
}

/*KEY: LACT_cfg_S*/
#if (LACT_W_ENABLE == F_DAS_ON)
void SERL_DecLACT_cfg_S(struct LACT_cfg_S* p_lact_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_core_parameters_S(&p_lact_cfg->lc_core_params_ESS, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_core_parameters_S(&p_lact_cfg->lc_core_params_LCS, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_core_parameters_S(&p_lact_cfg->lc_core_params_ELKA, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_llc_config_S(&p_lact_cfg->llc_cfg_ess, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_llc_config_S(&p_lact_cfg->llc_cfg_lcs, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_llc_config_S(&p_lact_cfg->llc_cfg_elka, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_rate_limiter_config_S(&p_lact_cfg->out_rate_limit_ess, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_rate_limiter_config_S(&p_lact_cfg->out_rate_limit_lcs, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_rate_limiter_config_S(&p_lact_cfg->out_rate_limit_elka, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_curv_based_limit_config_S(&p_lact_cfg->lcs_curv_based_limits, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_dtorq_based_ratio_config_S(&p_lact_cfg->driver_torque_ratio, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_usg_estimator_config_S(&p_lact_cfg->usg_estimator, p, p_pos);
#endif
    SERL_DecLACT_dtorq_pos_err_lim_S(&p_lact_cfg->driver_torq_pos_err_lim, p, p_pos);
    p_lact_cfg->lact_understeer_gradient = Decode_f32(p, p_pos);
    p_lact_cfg->lc_int_init_val_rad = Decode_f32(p, p_pos);
    p_lact_cfg->llc_inst_value_d_gain_filter = Decode_f32(p, p_pos);
    p_lact_cfg->out_1order_filter_torq_ratio_hz = Decode_f32(p, p_pos);
    p_lact_cfg->llc_inst_value_ff_derivative_fil = Decode_f32(p, p_pos);
    p_lact_cfg->curve_detect_lat_acc_cmps = Decode_u16(p, p_pos);
    p_lact_cfg->curve_detect_radius_m = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_curve_angle_limit_mrad = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_curve_dist_limit_cm = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_dist_limit_cm = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_straight_time_ms = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_max_mrad = Decode_u16(p, p_pos);
    p_lact_cfg->lc_int_hands_off_limit_ms = Decode_u16(p, p_pos);
    p_lact_cfg->out_lcs_torque_lim_mnm = Decode_u16(p, p_pos);
    p_lact_cfg->out_vhf_torque_lim_mnm = Decode_u16(p, p_pos);
    p_lact_cfg->out_tja_torque_lim_mnm = Decode_u16(p, p_pos);
    p_lact_cfg->out_torque_bias_mnm = Decode_si16(p, p_pos);
    p_lact_cfg->out_elka_torque_lim_mnm = Decode_u16(p, p_pos);
    p_lact_cfg->out_elka_steer_assist_rate_lim = Decode_u16(p, p_pos);
    p_lact_cfg->wa_filter_cut_off_100th_hz = Decode_u16(p, p_pos);
    p_lact_cfg->wa_ess_filter_cut_off_100th_hz = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_cfg->lc_err_pos_ratio_lut_100th_x[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lact_cfg->lc_err_pos_ratio_lut_100th_z[i] = Decode_u8(p, p_pos);
        }
    }
    p_lact_cfg->lc_int_switch_on_speed_kph = Decode_u8(p, p_pos);
    p_lact_cfg->lc_int_inst_value_ratio_min = Decode_u8(p, p_pos);
    p_lact_cfg->lc_int_delay_time_s = Decode_u8(p, p_pos);
    p_lact_cfg->lc_int_switch_off_speed_kph = Decode_u8(p, p_pos);
    p_lact_cfg->lc_int_ramp_down_time_10th_s = Decode_u8(p, p_pos);
    p_lact_cfg->elka_pre_control_output_val = Decode_u8(p, p_pos);
    p_lact_cfg->lka_lat_acc_limit_dmpss = Decode_u8(p, p_pos);
    p_lact_cfg->lka_lat_jerk_limit_dmpsss = Decode_u8(p, p_pos);
    p_lact_cfg->eshil_lat_acc_limit_dmpss = Decode_u8(p, p_pos);
    p_lact_cfg->eshil_lat_jerk_limit_dmpsss = Decode_u8(p, p_pos);
    p_lact_cfg->torq_ratio_up_10th_hz = Decode_u8(p, p_pos);
    p_lact_cfg->torq_ratio_up_limiter_10th_ps = Decode_u8(p, p_pos);
    p_lact_cfg->lka_torq_ratio_up_lim_10th_ps = Decode_u8(p, p_pos);
    p_lact_cfg->pos_err_rate_filt_freq_100th_hz = Decode_u8(p, p_pos);
    p_lact_cfg->use_torque_ratio_ramp_down_mode2 = Decode_u8(p, p_pos);
    p_lact_cfg->use_lah_curv_for_curve_detection = Decode_u8(p, p_pos);
    p_lact_cfg->use_req_swa_ofs_compensation = Decode_u8(p, p_pos);
    p_lact_cfg->use_lc_err_pos_ratio_mode2 = Decode_u8(p, p_pos);
    p_lact_cfg->use_only_lc_int = Decode_u8(p, p_pos);
    p_lact_cfg->use_llc_ffwd_mode2 = Decode_u8(p, p_pos);
    p_lact_cfg->use_lcs_cfg_for_eshil = Decode_u8(p, p_pos);
    p_lact_cfg->use_generic_flag_act = Decode_u8(p, p_pos);
}
#endif /* #if (LACT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dist_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_dist_ctrl_S(struct LOCT_dist_ctrl_S* p_loct_dist_ctrl,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->rel_speed_gain_bp_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->target_speed_gain_bp_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_dist_ctrl->dist_neg_follow_gain_10000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_dist_ctrl->dist_pos_follow_gain_10000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_dist_ctrl->dist_pos_folw_gain_shrt_10000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_dist_ctrl->catch_up_set_speed_fact_bp_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_dist_ctrl->bp_dict_appr_tg_100th_s[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_id0_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_id1_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_id2_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_id3_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_id4_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->min_v_catchup_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->ddist_utp_gain_100th[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_dist_ctrl->des_v_oshoot_max_cmps = Decode_u16(p, p_pos);
    p_loct_dist_ctrl->des_v_ushoot_max_cmps = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->rel_speed_gain_10th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->target_speed_gain_10th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_dist_ctrl->dist_follow_bp_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_dist_ctrl->catch_up_set_speed_factor_10th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_dist_ctrl->tg_factor_dict_appr_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_dist_ctrl->rel_speed_gain_approaching_10th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_dist_ctrl->rel_speed_gain_apprh_bp_cmps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->max_rel_v_catch_up_bp_dist_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dist_ctrl->min_v_catchup_bp_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_dist_ctrl->fac_dist_ctrl_utp_10th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_dist_ctrl->fac_dist_ctrl_utp_bp_perc[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_dist_ctrl->ddist_utp_gain_bp_ddist_m[i] = Decode_si8(p, p_pos);
        }
    }
    p_loct_dist_ctrl->filt_dv_coef_des_ddist_100th = Decode_u8(p, p_pos);
    p_loct_dist_ctrl->enbl_ddist_follow_dist_gain = Decode_u8(p, p_pos);
    p_loct_dist_ctrl->enbl_ddist_follow_utp = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_vel_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_vel_ctrl_S(struct LOCT_vel_ctrl_S* p_loct_vel_ctrl,
                             const u8* p,
                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 52; i++)
        {
            p_loct_vel_ctrl->des_accel_tg_mpss[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_neg_gain_10000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_pos_gain_id1_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_pos_gain_id0_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_pos_gain_id2_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_pos_gain_id3_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accel_pos_gain_id4_100th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 11; i++)
        {
            p_loct_vel_ctrl->des_accelv_bp_mmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_vel_ctrl->FF_accel_bp_dist_factor_100th[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->delta_v_bp_des_accel_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_vel_ctrl->target_accel_reset_th_cmpss = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_vel_ctrl->gain_vctrl_ACC_FF_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_vel_ctrl->gain_vctrl_FF_ttc_bp_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_vel_ctrl->gain_vctrl_ACC_FF_v_fac_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_vel_ctrl->gain_vctrl_FF_v_bp_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_vel_ctrl->FF_accel_factor_delta_dist_100th[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_vel_ctrl->max_trgt_accel_brklight_FF_cmpss = Decode_si8(p, p_pos);
    p_loct_vel_ctrl->max_accel_FF_error_lim_cmpss = Decode_si8(p, p_pos);
    p_loct_vel_ctrl->hysteresis_trgt_accel_FF_cmpss = Decode_u8(p, p_pos);
    p_loct_vel_ctrl->daccel_req_reset_100th = Decode_si8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->factor_des_accel_id0_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->factor_des_accel_id1_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->factor_des_accel_id2_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->factor_des_accel_id3_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 13; i++)
        {
            p_loct_vel_ctrl->factor_des_accel_id4_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_vel_ctrl->timegap_bp_des_accel_10th[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_vel_ctrl->min_ctrl_speed_cmps = Decode_u8(p, p_pos);
    p_loct_vel_ctrl->enbl_tg_rating_follow = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_acct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_acct_config_S(struct LOCT_acct_config_S* p_loct_acct_config,
                                const u8* p,
                                u32* p_pos)
{

#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_dist_ctrl_S(&p_loct_acct_config->dist_ctrl, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_vel_ctrl_S(&p_loct_acct_config->vel_ctrl, p, p_pos);
#endif
    p_loct_acct_config->d_relv_th_j_accel_cmps = Decode_si16(p, p_pos);
    p_loct_acct_config->trg_accel_thr_cmpss = Decode_si16(p, p_pos);
    p_loct_acct_config->trg_decel_hard_thr_cmpss = Decode_si16(p, p_pos);
    p_loct_acct_config->trg_decel_thr_cmpss = Decode_si16(p, p_pos);
    p_loct_acct_config->ttc_entry_critic_s = Decode_u8(p, p_pos);
    p_loct_acct_config->ttc_exit_critic_s = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_ctrl_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_curve_ctrl_S(struct LOCT_curve_ctrl_S* p_loct_curve_ctrl,
                               const u8* p,
                               u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_curve_ctrl->speed_error_steady_state_kph[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 14; i++)
        {
            p_loct_curve_ctrl->gain_curv_prop_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 14; i++)
        {
            p_loct_curve_ctrl->gain_curv_prop_bp_err_10th_mps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 14; i++)
        {
            p_loct_curve_ctrl->gain_curv_deriv_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 14; i++)
        {
            p_loct_curve_ctrl->gain_curv_deriv_bp_err_10th_mps[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_curve_ctrl->max_deriv_decel_curve_cmpss = Decode_si16(p, p_pos);
    p_loct_curve_ctrl->max_deriv_accel_curve_cmpss = Decode_si16(p, p_pos);
    p_loct_curve_ctrl->max_accel_curv_ctrl_cmpss = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->t_stdy_after_predcrvctrl_100th_s = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->big_err_spd_accel_activ_cmps = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->lat_accel_activ_big_e_spd_cmpss = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->lat_accel_off_cmpss = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->big_err_spd_brk_activation_cmps = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->speed_error_release_cmps = Decode_si16(p, p_pos);
    p_loct_curve_ctrl->time_ahead_radius_10th_s = Decode_u16(p, p_pos);
    p_loct_curve_ctrl->time_braking_10th_s = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_curv_ctrl_id0_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_curv_ctrl_id1_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_curv_ctrl_id2_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_curv_ctrl_id3_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_curv_ctrl_id4_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_loct_curve_ctrl->max_decel_crv_ctrl_bp_spd_kph[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_curve_ctrl->speed_error_steady_state_th_cmps = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->crv_spd_offset_folwmde_10th_mps = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->speed_error_active_cmps = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->speed_error_brk_cmps = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->lat_accel_brk_big_e_spd_cmpss = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->delta_speed_error_steady_cmps = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->time_lane_to_actv_curv_10th_s = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->delta_radius_lane_odom_curv_m = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->offset_lat_accel_activ_cmpss = Decode_si8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_curve_ctrl->factor_accel_jerk_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_curve_ctrl->accel_jerk_bp_steer_radius_deg[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_curve_ctrl->jerk_pos_acc_curve_brk_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_dec_curve_brk_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_acc_curve_brk_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_dec_curve_brk_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_acc_curve_drel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_dec_curve_drel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_acc_curve_drel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_dec_curve_drel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_acc_curve_stdy_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_dec_curve_stdy_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_acc_curve_stdy_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_dec_curve_stdy_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_acc_curve_rels_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_dec_curve_rels_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_acc_curve_rels_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_dec_curve_rels_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_acc_curve_accel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_pos_dec_curve_accel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_acc_curve_accel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->jerk_neg_dec_curve_accel_100th = Decode_si8(p, p_pos);
    p_loct_curve_ctrl->fac_roundabout_lim_10th = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->fac_roundabout_exit_10th = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->enbl_curve_ctrl_flg = Decode_u8(p, p_pos);
    p_loct_curve_ctrl->enbl_lane_radius_flg = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_curve_ctrl->ego_speed_bp_kph[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_crct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_crct_config_S(struct LOCT_crct_config_S* p_loct_crct_config,
                                const u8* p,
                                u32* p_pos)
{

#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_curve_ctrl_S(&p_loct_crct_config->curve_ctrl, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 23; i++)
        {
            p_loct_crct_config->rate_CC_diff_v_10th_kph[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_crct_config->rate_desired_speed_CC_100th = Decode_u16(p, p_pos);
    p_loct_crct_config->max_ego_spd_lowspdcrv_cmps = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 46; i++)
        {
            p_loct_crct_config->rate_CC_gain_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_crct_config->rate_CC_veh_v_disp_kph_bp[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_crct_config->offset_reduced_tap_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->offset_increased_tap_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->trg_set_pos_cc_offset_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->trg_reset_pos_cc_offset_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->trg_set_neg_cc_offset_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->trg_reset_neg_cc_offset_100th = Decode_si8(p, p_pos);
    p_loct_crct_config->min_ctrl_speed_cmps = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_lsbg_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_lsbg_config_S(struct LOCT_lsbg_config_S* p_loct_lsbg_config,
                                const u8* p,
                                u32* p_pos)
{

    p_loct_lsbg_config->a_init_cutin_e_brk_cmpss = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->new_trgt_speed_tr_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_loct_lsbg_config->init_rel_v_cutin_bp_10th_kph[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 56; i++)
        {
            p_loct_lsbg_config->minimum_distance_cutin_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->rate_val_after_fake_DD_pos_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    p_loct_lsbg_config->rate_val_after_fake_DD_neg_cmps = Decode_si16(p, p_pos);
    p_loct_lsbg_config->stdy_st_enter_accel_req_th_cmpss = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->stdy_st_enter_ddist_th_100th_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->stdy_st_enter_rel_v_th_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->stdy_st_exit_ddist_th_10th_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->stdy_st_exit_rel_v_th_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    p_loct_lsbg_config->obj_age_low_age_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->ushoot_apprch_spd_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->dyn_rel_spd_rate_trg_accel_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->dyn_rel_spd_rate_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_lsbg_config->min_accel_not_braking_tgt_cmpss = Decode_si16(p, p_pos);
    p_loct_lsbg_config->max_accel_braking_tgt_cmpss = Decode_si16(p, p_pos);
    p_loct_lsbg_config->accel_offst_trgtbrk_backup_cmpss = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_lsbg_config->apprch_dist_from_ddist_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_lsbg_config->apprch_dist_bp_ddist_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->new_trgt_trsh_bp_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->new_trgt_dist_tr_m[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->dur_init_fact_d_trgt_v_10th_s = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_lsbg_config->egov_stdy_state_bp[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->final_fact_d_trgt_v_100th = Decode_u8(p, p_pos);
    p_loct_lsbg_config->init_fact_d_trgt_v_100th = Decode_u8(p, p_pos);
    p_loct_lsbg_config->rate2final_fact_d_trgt_v_10th = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->rate_val_after_fake_DD_pos_bp[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->min_des_dist_on_trg_speed = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->bp_trgt_spd_for_spd_ushoot_10th_mps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->min_speed_ushoot_cmps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_lsbg_config->bp_steady_state_dd_factor_m[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_lsbg_config->steady_state_dd_factor_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_loct_lsbg_config->trgt_v_cutin_bp[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->egov_th_low_age_kph = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_lsbg_config->ushoot_predict_apprch_bp_dist_m[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->ushoot_minim_fake_DD_dm = Decode_u8(p, p_pos);
    p_loct_lsbg_config->init_fact_d_trgt_v_flg = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_lsbg_config->des_elasticity_100th_perc[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->min_distance_up_rating_10th = Decode_u8(p, p_pos);
    p_loct_lsbg_config->fac_up_rating_prev_dd_10th = Decode_u8(p, p_pos);
    p_loct_lsbg_config->min_trgt_spd_for_elasticity_mps = Decode_u8(p, p_pos);
    p_loct_lsbg_config->min_host_spd_for_elasticity_mps = Decode_u8(p, p_pos);
    p_loct_lsbg_config->min_compensated_min_dist_m = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 16; i++)
        {
            p_loct_lsbg_config->tg_compensated_min_dist_100th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_lsbg_config->bp_ego_spd_comp_min_dist_kph[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_lsbg_config->timestep_fac_rel_spd_limited = Decode_u8(p, p_pos);
    p_loct_lsbg_config->timestep_fac_rel_spd_unlimited = Decode_u8(p, p_pos);
    p_loct_lsbg_config->rate_limiter_rel_spd_filt_up_10th = Decode_u8(p, p_pos);
    p_loct_lsbg_config->min_time_trgtbrk_backup_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_curve_lim_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_curve_lim_S(struct LOCT_curve_lim_S* p_loct_curve_lim,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 100; i++)
        {
            p_loct_curve_lim->max_accel_curv_G_1000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 100; i++)
        {
            p_loct_curve_lim->max_accel_pre_curv_G_1000th[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_loct_curve_lim->latacc_curv_bp_cmpss[i] = Decode_u16(p, p_pos);
        }
    }
    p_loct_curve_lim->max_accel_roundabout_cmpss = Decode_u16(p, p_pos);
    p_loct_curve_lim->max_accel_lowspdcrv_cmpss = Decode_u16(p, p_pos);
    p_loct_curve_lim->ego_speed_th_lowspdcrv_cmps = Decode_u16(p, p_pos);
    p_loct_curve_lim->steer_angl_th_lowspdcrv_deg = Decode_u16(p, p_pos);
    p_loct_curve_lim->steer_angl_th_off_lowspdcrv_deg = Decode_u16(p, p_pos);
    p_loct_curve_lim->max_accel_curv_flbk_rate = Decode_u16(p, p_pos);
    p_loct_curve_lim->min_accel_curve_overbrk_cmpss = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_loct_curve_lim->ego_speed_curv_bp_kph[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_curve_lim->time_th_lim_roundabout_10th_s = Decode_u8(p, p_pos);
    p_loct_curve_lim->strwhl_angl_roundabout_entry_deg = Decode_u8(p, p_pos);
    p_loct_curve_lim->strwhl_angl_roundabout_in_deg = Decode_u8(p, p_pos);
    p_loct_curve_lim->spd_th_accel_lim_crv_overbrk_kph = Decode_u8(p, p_pos);
    p_loct_curve_lim->limbrk_roudabt_reset_ttc_10th_s = Decode_u8(p, p_pos);
    p_loct_curve_lim->limbrk_roudabt_rset_trgacl_cmpss = Decode_u8(p, p_pos);
    p_loct_curve_lim->max_accel_curv_enbl_switch = Decode_u8(p, p_pos);
    p_loct_curve_lim->lowspdcrv_allow_follow = Decode_u8(p, p_pos);
    p_loct_curve_lim->lowspdcrv_allow_blinkers = Decode_u8(p, p_pos);
    p_loct_curve_lim->max_time_actv_roudabt_flg_s = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_sfct_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_sfct_config_S(struct LOCT_sfct_config_S* p_loct_sfct_config,
                                const u8* p,
                                u32* p_pos)
{

#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_curve_lim_S(&p_loct_sfct_config->curve, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 30; i++)
        {
            p_loct_sfct_config->trg_braking_act_area_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_loct_sfct_config->trg_brk_bp_egov_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_sfct_config->rel_v_low_speed_th_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_sfct_config->vel_bp_rel_v_low_speed_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    p_loct_sfct_config->dist_trgt_th_to_strong_brk_cm = Decode_u16(p, p_pos);
    p_loct_sfct_config->final_brk_no_trpz_cmpss = Decode_u16(p, p_pos);
    p_loct_sfct_config->final_brk_stonger_no_trpz_cmpss = Decode_u16(p, p_pos);
    p_loct_sfct_config->drelv_res_holdto0_cin_cmps = Decode_u16(p, p_pos);
    p_loct_sfct_config->recov_brk_cutin_trpz_cmpss = Decode_si16(p, p_pos);
    p_loct_sfct_config->fast_trg_speed_cmps = Decode_u16(p, p_pos);
    p_loct_sfct_config->trgt_brkg_close_th_cmpss = Decode_si16(p, p_pos);
    p_loct_sfct_config->rel_v_threshold_cmps = Decode_si16(p, p_pos);
    p_loct_sfct_config->k_delta_v_cmps = Decode_u16(p, p_pos);
    p_loct_sfct_config->crit_accel_threshold_cmpss = Decode_si16(p, p_pos);
    p_loct_sfct_config->final_brk_no_trpz_offst_time_ms = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_sfct_config->trg_brk_bp_ddist_m[i] = Decode_si8(p, p_pos);
        }
    }
    p_loct_sfct_config->recov_accel_cutin_trpz_cmpss = Decode_u8(p, p_pos);
    p_loct_sfct_config->rel_time_to_ddist_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->fast_trg_proibit_time_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->min_accel_fast_trg_cmpss = Decode_u8(p, p_pos);
    p_loct_sfct_config->hold_fast_trg_time_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->hold_lost_time_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->trg_brking_activ_time_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->trg_brking_release_time_10th_s = Decode_u8(p, p_pos);
    p_loct_sfct_config->accel_threshold_10th_mpss = Decode_si8(p, p_pos);
    p_loct_sfct_config->des_dist_on_trg_v_ratio = Decode_u8(p, p_pos);
    p_loct_sfct_config->k_scale_min_dist_100th = Decode_u8(p, p_pos);
    p_loct_sfct_config->min_dist_safety_10th = Decode_si8(p, p_pos);
    p_loct_sfct_config->crit_timegap_s = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_sfct_config->fast_mb_cutin_lim_100th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_sfct_config->fast_mb_cutin_lim_bp_100th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_sfct_config->jerk_brk_no_trpz_100th = Decode_u8(p, p_pos);
    p_loct_sfct_config->final_brk_stonger_no_trpz_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->enbl_accel_min_dist_US_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->enbl_active_stopped_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->enbl_brk_limit_in_cutin = Decode_u8(p, p_pos);
    p_loct_sfct_config->enbl_ebrk_stop_Notrpz_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->enbl_trgt_is_brking_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->hold_lost_activ_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->hold_fast_trg_activ_flg = Decode_u8(p, p_pos);
    p_loct_sfct_config->spd_stabil_lw_age_accel_th_cmpss = Decode_u8(p, p_pos);
    p_loct_sfct_config->spd_stabil_lost_accel_th_cmpss = Decode_u8(p, p_pos);
    p_loct_sfct_config->min_dist_low_age_spd_stabil_m = Decode_u8(p, p_pos);
    p_loct_sfct_config->low_age_hgh_spd_tg_for_dd_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_shared_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_shared_config_S(struct LOCT_shared_config_S* p_loct_shared_config,
                                  const u8* p,
                                  u32* p_pos)
{

    p_loct_shared_config->accel_max_cmpss = Decode_u16(p, p_pos);
    p_loct_shared_config->accel_min_cmpss = Decode_si16(p, p_pos);
    p_loct_shared_config->dist_max_m = Decode_u8(p, p_pos);
    p_loct_shared_config->vel_max_mps = Decode_u8(p, p_pos);
    p_loct_shared_config->ebrake_cmpss = Decode_si8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trfl_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trfl_config_S(struct LOCT_trfl_config_S* p_loct_trfl_config,
                                const u8* p,
                                u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->min_cntrljerk_100th_mpss[i] = Decode_u16(p, p_pos);
        }
    }
    p_loct_trfl_config->req_accel_appr_th_cmpss = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->jerk_CC_long_trans_bp_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_trfl_config->delta_v_CC_th_cmps = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->jerk_trg_accel_bp_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->ego_v_min_cntrl_jerk_kph_bp[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->jerk_neg_dec_dyn_stat_bp_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->jerk_neg_dec_dyn_stat_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->jerk_pos_acc_trg_accl_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->jerk_pos_acc_tgacl_utp_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->jerk_pos_dec_CC_long_trns_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->jerk_pos_dec_trg_accel_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trfl_config->jerk_pos_dec_tgacl_utp_LUT_100th[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->delta_dist_jerk_factor_bp[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trfl_config->delta_dist_jerk_factor_10th[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_trfl_config->cutout_release_time_10th_s = Decode_u8(p, p_pos);
    p_loct_trfl_config->delta_dist_appr_th_m = Decode_u8(p, p_pos);
    p_loct_trfl_config->elc_release_time_10th_s = Decode_u8(p, p_pos);
    p_loct_trfl_config->enbl_min_cntrljerk_flg = Decode_u8(p, p_pos);
    p_loct_trfl_config->enbl_multi_tap_jerk_CC = Decode_u8(p, p_pos);
    p_loct_trfl_config->filt_accel_req_100th_s = Decode_u8(p, p_pos);
    p_loct_trfl_config->filt_dtrgtv_coef_100th = Decode_u8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_activ_stop = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_apprch_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_CC_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_CC_long_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_crit_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_CC_shrt_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_crit_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_curve_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_cutout_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_dyn_stat_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_elc_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_fast_trg_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_low_age_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_low_speed_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_slow_decel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_slow_decl_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_stdy_state_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_to_ebrk_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_trg_accel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_trg_accel_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_acc_lost_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_activ_stop = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_apprch_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_CC_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_CC_long_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_CC_shrt_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_crit_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_crit_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_curve_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_cutout_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_elc_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_fast_trg_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_low_age_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_low_speed_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_slow_decel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_slow_decl_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_stdy_state_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_trg_accel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_trg_accel_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_neg_dec_lost_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_activ_stop = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_apprch_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_CC_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_CC_long_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_CC_shrt_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_crit_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_crit_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_curve_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_cutout_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_dyn_stat_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_elc_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_fast_trg_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_low_age_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_low_speed_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_slow_decel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_slow_decl_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_stdy_state_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_lost_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_activ_stop = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_apprch_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_CC_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_CC_shrt_trns_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_crit_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_crit_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_curve_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_cutout_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->rel_v_low_speed_th_mps = Decode_u8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_dyn_stat_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_elc_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_fast_trg_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_low_age_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_low_speed_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_slow_decel_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_slow_decl_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->apply_jerk_from_sstill_th_mps = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_stdy_state_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_time_10th_s = Decode_u8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_time_flg = Decode_u8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_lost_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_trpz_to_pd_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->margin_v_st_jerk_eng_brk_mps = Decode_u8(p, p_pos);
    p_loct_trfl_config->t_release_strong_jerk_100th_s = Decode_u8(p, p_pos);
    p_loct_trfl_config->decel_th_crv_deact_rel_10th_mpss = Decode_u8(p, p_pos);
    p_loct_trfl_config->utp_dist_deselect_10th_m = Decode_u8(p, p_pos);
    p_loct_trfl_config->jerk_pos_dec_after_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->jerk_pos_acc_after_utp_100th = Decode_si8(p, p_pos);
    p_loct_trfl_config->spd_offset_crv_brk_flg_10th_kph = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trapezoid_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trapezoid_S(struct LOCT_trapezoid_S* p_loct_trapezoid,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trapezoid->factor_ff_j_brk_to_a_lim[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_trapezoid->j_brk_init = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_rel_init = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_brk_init_ss = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_rel_init_ss = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_rel_max = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_double_rel = Decode_f32(p, p_pos);
    p_loct_trapezoid->j_fast_release_stopping = Decode_f32(p, p_pos);
    p_loct_trapezoid->a_init_ss = Decode_f32(p, p_pos);
    p_loct_trapezoid->a_max = Decode_f32(p, p_pos);
    p_loct_trapezoid->t_stop = Decode_f32(p, p_pos);
    p_loct_trapezoid->a_stop = Decode_f32(p, p_pos);
    p_loct_trapezoid->ratio_j_brk_to_a_lim = Decode_f32(p, p_pos);
    p_loct_trapezoid->ratio_j_rel_to_a_lim = Decode_f32(p, p_pos);
    p_loct_trapezoid->ratio_j_rel_to_a_lim_ss = Decode_f32(p, p_pos);
    p_loct_trapezoid->factor_j_brk_for_cutin = Decode_f32(p, p_pos);
    p_loct_trapezoid->t_system_delay = Decode_f32(p, p_pos);
    p_loct_trapezoid->accel_ref_jerk_to_ebrk_cutin = Decode_f32(p, p_pos);
    p_loct_trapezoid->accel_ref_jerk_to_ebrk = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trapezoid->bp_ff_req_j_brk_to_a_lim_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    p_loct_trapezoid->a_stop_max_a_lim_perc = Decode_u8(p, p_pos);
    p_loct_trapezoid->min_ideal_approach_dist_pred = Decode_u8(p, p_pos);
    p_loct_trapezoid->apprch_search_gain_factor_100th = Decode_u8(p, p_pos);
    p_loct_trapezoid->apprch_search_gain_limit_100th = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_activation_logic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_activation_logic_S(struct LOCT_activation_logic_S* p_loct_activation_logic,
                                     const u8* p,
                                     u32* p_pos)
{

    p_loct_activation_logic->rel_target_speed_low_thres = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_activation_logic->rel_target_speed_hig_thres[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_activation_logic->steps_standstill[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_activation_logic->vel_bp_standstill[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_activation_logic->max_target_accel_mpss[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_activation_logic->max_target_accel_bp_mps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_activation_logic->target_accel_filter_coeff[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_activation_logic->target_accel_hyst_mpss = Decode_f32(p, p_pos);
    p_loct_activation_logic->stop_distance_hyst_s = Decode_f32(p, p_pos);
    p_loct_activation_logic->min_delta_distance_approaching = Decode_f32(p, p_pos);
    p_loct_activation_logic->min_delta_distance_cutin = Decode_f32(p, p_pos);
    p_loct_activation_logic->min_v_activ_mps = Decode_f32(p, p_pos);
    p_loct_activation_logic->trpz_crt_trg_dec_appr_mpss = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_activation_logic->target_speed_low_thres_mps[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_activation_logic->min_new_trg_spd_trpz_activ_cmps = Decode_si16(p, p_pos);
    p_loct_activation_logic->pd_accel_req_deact_stop_th_cmpss = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_activation_logic->target_speed_bp_dist_m[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_activation_logic->enbl_pd_for_apprch_decel_trgt = Decode_u8(p, p_pos);
    p_loct_activation_logic->ttc_to_dd_switch_to_pd = Decode_u8(p, p_pos);
    p_loct_activation_logic->trgaccl_nobrklght_swthtopd_10th = Decode_u8(p, p_pos);
    p_loct_activation_logic->trgaccl_wbrklght_swthtopd_10th = Decode_u8(p, p_pos);
    p_loct_activation_logic->accel_req_error_th_10th_mpss = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_desired_stop_dist_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_desired_stop_dist_S(struct LOCT_desired_stop_dist_S* p_loct_desired_stop_dist,
                                      const u8* p,
                                      u32* p_pos)
{

    p_loct_desired_stop_dist->vel_thres_trgt_stop_dist_calc = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_desired_stop_dist->target_accel_filter_coeff[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_desired_stop_dist->uestim_trgt_travel_dist = Decode_f32(p, p_pos);
    p_loct_desired_stop_dist->trpz_trgt_min_decel = Decode_f32(p, p_pos);
    p_loct_desired_stop_dist->max_overshoot_approach_time_s = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_desired_stop_dist->ideal_approach_dist_bp[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_desired_stop_dist->ideal_approach_dist_offset_10th[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_tuning_factors_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_tuning_factors_S(struct LOCT_tuning_factors_S* p_loct_tuning_factors,
                                   const u8* p,
                                   u32* p_pos)
{

    p_loct_tuning_factors->f_d1 = Decode_f32(p, p_pos);
    p_loct_tuning_factors->f_d2 = Decode_f32(p, p_pos);
    p_loct_tuning_factors->f_d3 = Decode_f32(p, p_pos);
    p_loct_tuning_factors->f_d4 = Decode_f32(p, p_pos);
    p_loct_tuning_factors->f_d_total = Decode_f32(p, p_pos);
    p_loct_tuning_factors->f_t_stop = Decode_f32(p, p_pos);
    p_loct_tuning_factors->stop_dist_offset = Decode_f32(p, p_pos);
    p_loct_tuning_factors->additional_dist_for_cutin_10th_m = Decode_si8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_dive_in_control_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_dive_in_control_S(struct LOCT_dive_in_control_S* p_loct_dive_in_control,
                                    const u8* p,
                                    u32* p_pos)
{

    p_loct_dive_in_control->overshoot_decay_per_cycle = Decode_f32(p, p_pos);
    p_loct_dive_in_control->steady_mode_transition_delta_a_mpss = Decode_f32(p, p_pos);
    p_loct_dive_in_control->steady_mode_transition_a_lim_updt_low = Decode_f32(p, p_pos);
    p_loct_dive_in_control->steady_mode_transition_a_lim_updt_hig = Decode_f32(p, p_pos);
    p_loct_dive_in_control->steady_mode_dist_upd_factor = Decode_f32(p, p_pos);
    p_loct_dive_in_control->steady_mode_a_lim_upd_factor = Decode_f32(p, p_pos);
    p_loct_dive_in_control->normal_mode_dist_upd_factor = Decode_f32(p, p_pos);
    p_loct_dive_in_control->normal_mode_a_lim_upd_factor = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dive_in_control->reasonable_dive_pcnt[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_loct_dive_in_control->reasonable_dive_decel[i] = Decode_f32(p, p_pos);
        }
    }
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_generic_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trpz_generic_S(struct LOCT_trpz_generic_S* p_loct_trpz_generic,
                                 const u8* p,
                                 u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_trpz_generic->trgt_accel_rising_lim[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trpz_generic->trpz_apred_tim_apr_bp_mps[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_trpz_generic->trpz_apred_pos_sat_mps = Decode_f32(p, p_pos);
    p_loct_trpz_generic->trpz_a_max_cutin = Decode_f32(p, p_pos);
    p_loct_trpz_generic->trpz_apred_neg_sat_mps = Decode_f32(p, p_pos);
    p_loct_trpz_generic->perc_max_ushoot_short = Decode_f32(p, p_pos);
    p_loct_trpz_generic->max_ushoot_approach_m = Decode_f32(p, p_pos);
    p_loct_trpz_generic->trpz_j_rel_min = Decode_f32(p, p_pos);
    p_loct_trpz_generic->rel_target_speed_deact_thres = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trpz_generic->trpz_a_predict_time_appr[i] = Decode_f32(p, p_pos);
        }
    }
    p_loct_trpz_generic->trgt_accel_fallig_lim = Decode_f32(p, p_pos);
    p_loct_trpz_generic->perc_toll_est_stop_dist = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_loct_trpz_generic->bp_a_lim_j_brk_standstill_cmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_loct_trpz_generic->trgt_accel_ris_lim_bp_mps[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trpz_generic->trpz_j_brk_max_100th[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_trpz_generic->stop_a_lim_upd_factor_100th = Decode_u8(p, p_pos);
    p_loct_trpz_generic->stop_a_lim_upd_factor_lim_100th = Decode_u8(p, p_pos);
    p_loct_trpz_generic->a_stop_upd_factor_high_1000th = Decode_u8(p, p_pos);
    p_loct_trpz_generic->a_stop_upd_factor_low_1000th = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_loct_trpz_generic->bp_ego_spd_j_brk_standstill_mps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 12; i++)
        {
            p_loct_trpz_generic->j_brk_standstill_100th[i] = Decode_u8(p, p_pos);
        }
    }
    p_loct_trpz_generic->max_negative_tolerance = Decode_si8(p, p_pos);
    p_loct_trpz_generic->too_early_stop_th_10th_m = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_trpz_config_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_trpz_config_S(struct LOCT_trpz_config_S* p_loct_trpz_config,
                                const u8* p,
                                u32* p_pos)
{

#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_trapezoid_S(&p_loct_trpz_config->trapezoid, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_activation_logic_S(&p_loct_trpz_config->activation_logic, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_desired_stop_dist_S(&p_loct_trpz_config->desired_stop_dist, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_tuning_factors_S(&p_loct_trpz_config->tuning_factors, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_dive_in_control_S(&p_loct_trpz_config->dive_in_control, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_trpz_generic_S(&p_loct_trpz_config->gen_param, p, p_pos);
#endif
    p_loct_trpz_config->toll_logic_activ = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOCT_cfg_S*/
#if (LOCT_W_ENABLE == F_DAS_ON)
void SERL_DecLOCT_cfg_S(struct LOCT_cfg_S* p_loct_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_acct_config_S(&p_loct_cfg->acct, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_crct_config_S(&p_loct_cfg->crct, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_lsbg_config_S(&p_loct_cfg->lsbg, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_sfct_config_S(&p_loct_cfg->sfct, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_shared_config_S(&p_loct_cfg->shared, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_trfl_config_S(&p_loct_cfg->trfl, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_trpz_config_S(&p_loct_cfg->trpz, p, p_pos);
#endif
    p_loct_cfg->enable_set_speed_planning = Decode_u8(p, p_pos);
    p_loct_cfg->enable_plan_on_target_veh = Decode_u8(p, p_pos);
    p_loct_cfg->enable_stopping = Decode_u8(p, p_pos);
}
#endif /* #if (LOCT_W_ENABLE == F_DAS_ON) */

/*KEY: LOTQ_cfg_S*/
#if (LOTQ_W_ENABLE == F_DAS_ON)
void SERL_DecLOTQ_cfg_S(struct LOTQ_cfg_S* p_lotq_cfg,
                        const u8* p,
                        u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lotq_cfg->ctrl_brk_p_gain[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lotq_cfg->ctrl_pwt_p_gain[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lotq_cfg->ctrl_creep_p_gain[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->iso_limit_spd_bp_cmps[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->iso_acc_max_values_cmps2[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->iso_dec_max_values_cmps2[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->iso_dec_jerk_max_values_cmps3[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->stop_jerk_inc_cmps3[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->stop_jerk_inc_dist_bp_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->brk_trq_scl_dec_fact_bp_cmps2[i] = Decode_si16(p, p_pos);
        }
    }
    p_lotq_cfg->pwt_trq_filt_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_brk_int_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_pwt_int_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_creep_int_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_brk_actuation_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_pwt_actuation_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_debounce_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_ffwd_forecast_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->ctrl_min_forecast_spd_cmps = Decode_u16(p, p_pos);
    p_lotq_cfg->max_integrator_trq_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->time_to_acc_iso_lim_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->time_from_acc_iso_lim_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->time_to_dec_iso_lim_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->time_from_dec_iso_lim_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->acc_from_speed_filt_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->jerk_from_acc_filt_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->drive_off_min_accel_cmps2 = Decode_u16(p, p_pos);
    p_lotq_cfg->drive_off_pwt_max_build_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->drive_off_pwt_jerk_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->drive_off_brk_jerk_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->drive_off_min_pwt_trq_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->brk_jerk_rel_max_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->brk_jerk_inc_max_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->mix_jerk_rel_max_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->mix_jerk_inc_max_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->mix_max_pwt_trq_req_nm = Decode_si16(p, p_pos);
    p_lotq_cfg->mix_pwt_jerk_max_cmps = Decode_u16(p, p_pos);
    p_lotq_cfg->comb_ctrl_uphill_trq_thrh_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->comb_ctrl_brk_trq_thrh_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->pwt_jerk_max_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->max_pwt_trq_req_dev_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->stopping_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->stopping_decel_cmps2 = Decode_u16(p, p_pos);
    p_lotq_cfg->stop_jerk_rel_cmps3 = Decode_u16(p, p_pos);
    p_lotq_cfg->stop_brk_grad_trq_build_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->stop_pwt_trq_inc_rate_nm_s = Decode_u16(p, p_pos);
    p_lotq_cfg->prefill_brk_accel_thrh_cmps2 = Decode_u16(p, p_pos);
    p_lotq_cfg->maint_brk_grad_trq_build_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->maint_brk_min_time_ms = Decode_u16(p, p_pos);
    p_lotq_cfg->maint_brk_min_trq_rate_nmps = Decode_u16(p, p_pos);
    p_lotq_cfg->maint_brk_torque_offset_nm = Decode_u16(p, p_pos);
    p_lotq_cfg->pwt_min_ctrl_trq_nm = Decode_si16(p, p_pos);
    p_lotq_cfg->brake_creep_exit_thrh_nm = Decode_si16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lotq_cfg->brk_trq_scl_spd_fact_lut_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_lotq_cfg->pwt_trq_scl_spd_fact_lut_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotq_cfg->brk_trq_scl_dec_fact_lut_100th[i] = Decode_u8(p, p_pos);
        }
    }
    p_lotq_cfg->accel_req_derive_coeff_rad_s = Decode_u8(p, p_pos);
    p_lotq_cfg->brake_deadzone_nm = Decode_u8(p, p_pos);
    p_lotq_cfg->brake_resolution_nm = Decode_u8(p, p_pos);
    p_lotq_cfg->pwt_deadzone_cmps2 = Decode_u8(p, p_pos);
    p_lotq_cfg->creep_trq_scl_factor_100th = Decode_u8(p, p_pos);
    p_lotq_cfg->ctrl_ffwd_rampd_thrh_acc_cmps2 = Decode_u8(p, p_pos);
    p_lotq_cfg->iso_safety_margin_perc = Decode_u8(p, p_pos);
    p_lotq_cfg->enable_creeping_ctrl = Decode_u8(p, p_pos);
    p_lotq_cfg->consider_pwt_trq_du_brk = Decode_u8(p, p_pos);
    p_lotq_cfg->ctrl_brk_creep_mode = Decode_u8(p, p_pos);
}
#endif /* #if (LOTQ_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_crossing_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_crossing_cfg_S(struct LOTR_crossing_cfg_S* p_lotr_crossing_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    p_lotr_crossing_cfg->roi_max_x_dist_cm = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_lotr_crossing_cfg->roi_lut_ego_speed_kph[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_lotr_crossing_cfg->roi_lut_max_dist_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_lock_on_off_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_lock_on_off_range_S(struct LOTR_lock_on_off_range_S* p_lotr_lock_on_off_range,
                                      const u8* p,
                                      u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_lock_on_off_range->ego_speeds_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_lock_on_off_range->internal_lock_on_ranges_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_lock_on_off_range->lock_off_offset_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_lock_on_off_range->slower_obj_ahead_range_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_lock_on_off_range->adp_relative_speed_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 25; i++)
        {
            p_lotr_lock_on_off_range->adp_lock_on_ranges_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ego_path_conf_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_ego_path_conf_range_S(struct LOTR_ego_path_conf_range_S* p_lotr_ego_path_conf_range,
                                        const u8* p,
                                        u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_ego_path_conf_range->steering_wheel_angle_deg[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_ego_path_conf_range->range_m[i] = Decode_f32(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sncipv_lock_on_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_sncipv_lock_on_range_S(struct LOTR_sncipv_lock_on_range_S* p_lotr_sncipv_lock_on_range,
                                         const u8* p,
                                         u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_lotr_sncipv_lock_on_range->ego_velocity_long_mps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_lotr_sncipv_lock_on_range->lock_on_range_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_sncipv_obj_config_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_path_sncipv_obj_config_S(struct LOTR_path_sncipv_obj_config_S* p_lotr_path_sncipv_obj_config,
                                           const u8* p,
                                           u32* p_pos)
{

#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_sncipv_lock_on_range_S(&p_lotr_path_sncipv_obj_config->sncipv_lo_range_lut, p, p_pos);
#endif
    p_lotr_path_sncipv_obj_config->min_str8t_driving_time_ms = Decode_u32(p, p_pos);
    p_lotr_path_sncipv_obj_config->max_yaw_rate_degps = Decode_f32(p, p_pos);
    p_lotr_path_sncipv_obj_config->max_velocity_lat_mps = Decode_f32(p, p_pos);
    p_lotr_path_sncipv_obj_config->min_velocity_long_mps = Decode_f32(p, p_pos);
    p_lotr_path_sncipv_obj_config->max_velocity_long_mps = Decode_f32(p, p_pos);
    p_lotr_path_sncipv_obj_config->min_object_age_ms = Decode_u16(p, p_pos);
    p_lotr_path_sncipv_obj_config->roi_extend_distance_cm = Decode_u16(p, p_pos);
    p_lotr_path_sncipv_obj_config->roi_y_limit_cm = Decode_u16(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_based_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_radius_based_range_S(struct LOTR_radius_based_range_S* p_lotr_radius_based_range,
                                       const u8* p,
                                       u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_lotr_radius_based_range->radius_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_lotr_radius_based_range->range_m[i] = Decode_f32(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_reachability_range_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_reachability_range_S(struct LOTR_reachability_range_S* p_lotr_reachability_range,
                                       const u8* p,
                                       u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_reachability_range->long_distance_range_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_reachability_range->lat_margin_range_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_reachability_range->host_speed_range_kph[i] = Decode_f32(p, p_pos);
        }
    }
    p_lotr_reachability_range->lat_thresh_hyst_cm = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_radius_ahead_estimation_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_radius_ahead_estimation_S(struct LOTR_radius_ahead_estimation_S* p_lotr_radius_ahead_estimation,
                                            const u8* p,
                                            u32* p_pos)
{

    p_lotr_radius_ahead_estimation->min_boundary_radius_m = Decode_u16(p, p_pos);
    p_lotr_radius_ahead_estimation->max_boundary_radius_m = Decode_u16(p, p_pos);
    p_lotr_radius_ahead_estimation->window_size = Decode_u16(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_target_in_safety_distance_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_target_in_safety_distance_S(struct LOTR_target_in_safety_distance_S* p_lotr_target_in_safety_distance,
                                              const u8* p,
                                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->host_velocity_long_range_kmh[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->trgt_ttc_in_range_s[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->trgt_long_out_range_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->trgt_lat_margin_in_range_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->trgt_lat_margin_out_range_m[i] = Decode_f32(p, p_pos);
        }
    }
    p_lotr_target_in_safety_distance->trgt_abs_lat_speed_in_mps = Decode_f32(p, p_pos);
    p_lotr_target_in_safety_distance->trgt_abs_lat_speed_out_mps = Decode_f32(p, p_pos);
    p_lotr_target_in_safety_distance->bound_radius_threshold_in_m = Decode_f32(p, p_pos);
    p_lotr_target_in_safety_distance->bound_radius_threshold_out_m = Decode_f32(p, p_pos);
    p_lotr_target_in_safety_distance->close_trgt_long_in_m = Decode_f32(p, p_pos);
    p_lotr_target_in_safety_distance->close_trgt_long_out_m = Decode_f32(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->tisd_long_distance_m[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->ego_lane_ovrlp_static_in_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->ego_lane_ovrlp_static_out_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->ego_lane_ovrlp_dynamic_in_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->ego_lane_ovrlp_dynamic_out_cm[i] = Decode_si16(p, p_pos);
        }
    }
    p_lotr_target_in_safety_distance->meBB_distance_to_ego_lane_thrs_cm = Decode_si16(p, p_pos);
    p_lotr_target_in_safety_distance->ego_lane_wide_prcnt_thrs = Decode_u8(p, p_pos);
    p_lotr_target_in_safety_distance->lane_detect_end_far_thrs_m = Decode_u8(p, p_pos);
    p_lotr_target_in_safety_distance->allow_on_virtual_lanes = Decode_u8(p, p_pos);
    p_lotr_target_in_safety_distance->use_ME_BB = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->truck_ego_lane_ovrlp_dyn_in_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_target_in_safety_distance->truck_ego_lane_ovrlp_dyn_out_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_path_ncipv_static_obj_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_path_ncipv_static_obj_S(struct LOTR_path_ncipv_static_obj_S* p_lotr_path_ncipv_static_obj,
                                          const u8* p,
                                          u32* p_pos)
{

    p_lotr_path_ncipv_static_obj->obj_lat_ovrlp_ego_prcnt = Decode_u8(p, p_pos);
    p_lotr_path_ncipv_static_obj->obj_rel_spd_kph_10th = Decode_u8(p, p_pos);
    p_lotr_path_ncipv_static_obj->basic_checks_cycles_counter = Decode_u8(p, p_pos);
    p_lotr_path_ncipv_static_obj->obj_atp_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_path_ncipv_static_obj->incurve_host_yaw_thrs_degps = Decode_u8(p, p_pos);
    p_lotr_path_ncipv_static_obj->incurve_obj_min_long_pos_m = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_path_ncipv_static_obj->ego_speed_lut_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_path_ncipv_static_obj->obj_max_x_pos_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_ghost_filter_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_ghost_filter_cfg_S(struct LOTR_ghost_filter_cfg_S* p_lotr_ghost_filter_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_lotr_ghost_filter_cfg->max_obj_age_ms = Decode_u16(p, p_pos);
    p_lotr_ghost_filter_cfg->max_obj_distance_cm = Decode_u16(p, p_pos);
    p_lotr_ghost_filter_cfg->far_ghost_obj_distance_cm_hyst = Decode_u16(p, p_pos);
    p_lotr_ghost_filter_cfg->far_ghost_obj_distance_cm = Decode_u16(p, p_pos);
    p_lotr_ghost_filter_cfg->min_dead_prob_rad_pcnt = Decode_u8(p, p_pos);
    p_lotr_ghost_filter_cfg->min_yaw_rate_actv_degps = Decode_u8(p, p_pos);
    p_lotr_ghost_filter_cfg->max_time_actv_ghost_s = Decode_u8(p, p_pos);
    p_lotr_ghost_filter_cfg->far_ghost_dead_prob_rad_pcnt_hyst = Decode_u8(p, p_pos);
    p_lotr_ghost_filter_cfg->far_ghost_dead_prob_rad_pcnt = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_pedestrian_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_pedestrian_selection_S(struct LOTR_pedestrian_selection_S* p_lotr_pedestrian_selection,
                                         const u8* p,
                                         u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_pedestrian_selection->path_conf_yaw_rate_lut_deps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_pedestrian_selection->path_conf_range_lut_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_pedestrian_selection->host_speed_lut_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_pedestrian_selection->lock_on_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_pedestrian_selection->lock_off_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    p_lotr_pedestrian_selection->min_left_boundary_radius_m = Decode_u16(p, p_pos);
    p_lotr_pedestrian_selection->min_right_boundary_radius_m = Decode_u16(p, p_pos);
    p_lotr_pedestrian_selection->min_obj_type_confidence_pcnt = Decode_u8(p, p_pos);
    p_lotr_pedestrian_selection->safety_distance_low_cm = Decode_u8(p, p_pos);
    p_lotr_pedestrian_selection->safety_distance_high_cm = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_sobj_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_sobj_selection_S(struct LOTR_sobj_selection_S* p_lotr_sobj_selection,
                                   const u8* p,
                                   u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_sobj_selection->path_conf_yaw_rate_lut_degps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_sobj_selection->path_conf_dist_lut_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_sobj_selection->ego_speed_lut_cmps[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_sobj_selection->lock_on_range_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_lotr_sobj_selection->lock_off_range_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    p_lotr_sobj_selection->min_left_bound_radius_m = Decode_u16(p, p_pos);
    p_lotr_sobj_selection->min_rght_bound_radius_m = Decode_u16(p, p_pos);
    p_lotr_sobj_selection->safety_distance_low_cm = Decode_u8(p, p_pos);
    p_lotr_sobj_selection->safety_distance_high_cm = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_multi_trgt_selection_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_multi_trgt_selection_S(struct LOTR_multi_trgt_selection_S* p_lotr_multi_trgt_selection,
                                         const u8* p,
                                         u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_multi_trgt_selection->lock_on_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_multi_trgt_selection->lock_off_lut_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_lotr_multi_trgt_selection->ego_speed_lut_cmps[i] = Decode_si16(p, p_pos);
        }
    }
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_no_free_path_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_no_free_path_S(struct LOTR_no_free_path_S* p_lotr_no_free_path,
                                 const u8* p,
                                 u32* p_pos)
{

    p_lotr_no_free_path->swheel_ang_thrs_pblkr_hys_ddeg = Decode_u16(p, p_pos);
    p_lotr_no_free_path->lat_safety_thresh_cm = Decode_u8(p, p_pos);
    p_lotr_no_free_path->lat_offset_hyster_cm = Decode_u8(p, p_pos);
    p_lotr_no_free_path->atp_no_free_path_ddeg = Decode_u8(p, p_pos);
    p_lotr_no_free_path->long_distance_gap_thresh_m = Decode_u8(p, p_pos);
    p_lotr_no_free_path->lateral_dist_cm = Decode_u8(p, p_pos);
    p_lotr_no_free_path->lateral_dist_hyst_cm = Decode_u8(p, p_pos);
    p_lotr_no_free_path->swheel_ang_thrs_pblkr_ddeg = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: LOTR_cfg_S*/
#if (LOTR_W_ENABLE == F_DAS_ON)
void SERL_DecLOTR_cfg_S(struct LOTR_cfg_S* p_lotr_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_crossing_cfg_S(&p_lotr_cfg->crossing_target_cfg, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_lock_on_off_range_S(&p_lotr_cfg->lock_on_off_range, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_ego_path_conf_range_S(&p_lotr_cfg->ego_path_conf_range, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_path_sncipv_obj_config_S(&p_lotr_cfg->path_sncipv_obj_config, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_radius_based_range_S(&p_lotr_cfg->radius_based_range, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_reachability_range_S(&p_lotr_cfg->reachability_range, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_radius_ahead_estimation_S(&p_lotr_cfg->radius_ahead_estimation, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_target_in_safety_distance_S(&p_lotr_cfg->target_in_safety_distance, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_path_ncipv_static_obj_S(&p_lotr_cfg->path_ncipv_static_obj, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_ghost_filter_cfg_S(&p_lotr_cfg->ghost_filter_config, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_pedestrian_selection_S(&p_lotr_cfg->pedestrian_selection, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_sobj_selection_S(&p_lotr_cfg->stationary_obj_selection, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_multi_trgt_selection_S(&p_lotr_cfg->multi_trgt_selection, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_no_free_path_S(&p_lotr_cfg->no_free_path_cfg, p, p_pos);
#endif
    p_lotr_cfg->ttc_next_lane_target_min_s = Decode_f32(p, p_pos);
    p_lotr_cfg->cipv_angle_small_tangent_thrs = Decode_f32(p, p_pos);
    p_lotr_cfg->target_memory_duration_s = Decode_f32(p, p_pos);
    p_lotr_cfg->target_low_level_hld_duration_s = Decode_f32(p, p_pos);
    p_lotr_cfg->primary_trgt_prediction_time_s = Decode_f32(p, p_pos);
    p_lotr_cfg->max_dist_arb_target_m = Decode_f32(p, p_pos);
    p_lotr_cfg->max_ttc_arb_target_s = Decode_f32(p, p_pos);
    p_lotr_cfg->dist_cut_in_to_prim_min_m = Decode_f32(p, p_pos);
    p_lotr_cfg->stop_obstr_chck_spd_mps = Decode_f32(p, p_pos);
    p_lotr_cfg->min_rel_vel_slow_ob_ahead_kph = Decode_f32(p, p_pos);
    p_lotr_cfg->static_orient_filter_begin_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->static_orient_filter_end_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->max_orientation_dynamic_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->max_speedv_dyn_no_orient_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->max_speedvector_dynamic_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->dynamic_orient_filter_end_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->dynamic_orient_filter_begin_rad = Decode_f32(p, p_pos);
    p_lotr_cfg->min_obj_age_for_lost_ms = Decode_u16(p, p_pos);
    p_lotr_cfg->atp_stnry_veh_max_dist_cm = Decode_u16(p, p_pos);
    p_lotr_cfg->radius_thrs_cipv_path_trgt_m = Decode_u16(p, p_pos);
    p_lotr_cfg->no_lanes_close_target_dist_cm = Decode_u16(p, p_pos);
    p_lotr_cfg->enable_faster_lane_lost = Decode_u8(p, p_pos);
    p_lotr_cfg->enable_ttc_arbitration = Decode_u8(p, p_pos);
    p_lotr_cfg->obj_existence_prob_thrs_pcnt = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_bikes_min_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_bikes_max_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_vehicles_min_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_vehicles_max_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_pli_min_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_pli_max_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_driving_tube_safety_dist_cm = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_angle_threshold_tight_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_bikes_threshold_tight_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->two_opp_static_obj_safety_dist = Decode_u8(p, p_pos);
    p_lotr_cfg->two_opp_static_max_long_dist = Decode_u8(p, p_pos);
    p_lotr_cfg->is_lost_half_fov_angle_deg = Decode_u8(p, p_pos);
    p_lotr_cfg->max_vel_diff_motorbike_cmps = Decode_u8(p, p_pos);
    p_lotr_cfg->sfty_dist_mb_prev_sel_cm = Decode_u8(p, p_pos);
    p_lotr_cfg->sfty_dist_mb_new_sel_cm = Decode_u8(p, p_pos);
    p_lotr_cfg->acc_mode_enable = Decode_u8(p, p_pos);
    p_lotr_cfg->atp_no_lanes_close_target_angle_thrs_ddeg = Decode_u8(p, p_pos);
    p_lotr_cfg->high_host_speed_thrs_kph = Decode_u8(p, p_pos);
}
#endif /* #if (LOTR_W_ENABLE == F_DAS_ON) */

/*KEY: MADE_cfg_S*/
#if (MADE_W_ENABLE == F_DAS_ON)
void SERL_DecMADE_cfg_S(struct MADE_cfg_S* p_made_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_made_cfg->ego_motion_comp_fac1_100th = Decode_si16(p, p_pos);
    p_made_cfg->ego_motion_compensation_mode = Decode_u8(p, p_pos);
    p_made_cfg->enable_ego_motion_compensation = Decode_u8(p, p_pos);
}
#endif /* #if (MADE_W_ENABLE == F_DAS_ON) */

/*KEY: OBEN_cfg_S*/
#if (OBEN_W_ENABLE == F_DAS_ON)
void SERL_DecOBEN_cfg_S(struct OBEN_cfg_S* p_oben_cfg,
                        const u8* p,
                        u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_oben_cfg->max_add_width_vln_static_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_oben_cfg->long_dist_vln_static_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_oben_cfg->max_add_width_vln_dynamic_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_oben_cfg->long_dist_vln_dynamic_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_oben_cfg->add_to_host_lane_width_thrs_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_oben_cfg->vlane_obj_long_dist_m[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_oben_cfg->oncoming_vel_lower_limit_cmps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_oben_cfg->oncoming_vel_upper_limit_cmps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_oben_cfg->host_vel_long_onc_mps[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_oben_cfg->host_acc_long_onc_mmpss[i] = Decode_f32(p, p_pos);
        }
    }
    p_oben_cfg->ego_path_lane_width_m = Decode_f32(p, p_pos);
    p_oben_cfg->ego_path_max_trust_range_m = Decode_f32(p, p_pos);
    p_oben_cfg->sigma_coeff_ln_detected = Decode_f32(p, p_pos);
    p_oben_cfg->sigma_coeff_ln_extrap = Decode_f32(p, p_pos);
    p_oben_cfg->sigma_coeff_path_dt = Decode_f32(p, p_pos);
    p_oben_cfg->sigma_coeff_path_trust = Decode_f32(p, p_pos);
    p_oben_cfg->out_to_in_path_thrs_m = Decode_f32(p, p_pos);
    p_oben_cfg->in_to_out_path_thrs_m = Decode_f32(p, p_pos);
    p_oben_cfg->dolb_cipv_in_path_thrs_m = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_diff_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_init_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_path_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_diff_path_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_prob_init_path_assign = Decode_f32(p, p_pos);
    p_oben_cfg->min_spd_enable_ln_chng_mps = Decode_f32(p, p_pos);
    p_oben_cfg->min_spd_disable_ln_chng_mps = Decode_f32(p, p_pos);
    p_oben_cfg->weight_p_cumul_prev = Decode_f32(p, p_pos);
    p_oben_cfg->weight_p_curr_meas = Decode_f32(p, p_pos);
    p_oben_cfg->min_p_for_cumul_calc = Decode_f32(p, p_pos);
    p_oben_cfg->roi_x_max_m = Decode_f32(p, p_pos);
    p_oben_cfg->roi_y_near_m = Decode_f32(p, p_pos);
    p_oben_cfg->roi_y_far_m = Decode_f32(p, p_pos);
    p_oben_cfg->max_lane_width_m = Decode_f32(p, p_pos);
    p_oben_cfg->dist_info_min_detect_range_m = Decode_f32(p, p_pos);
    p_oben_cfg->dist_info_min_dist_m = Decode_f32(p, p_pos);
    p_oben_cfg->speed_towards_lane_lpf_alpha = Decode_f32(p, p_pos);
    p_oben_cfg->ca_ego_path_lane_width_m = Decode_f32(p, p_pos);
    p_oben_cfg->ca_in_to_out_path_thrs_m = Decode_f32(p, p_pos);
    p_oben_cfg->ca_out_to_in_path_thrs_m = Decode_f32(p, p_pos);
    p_oben_cfg->default_dist_to_ego_edge_cm = Decode_si16(p, p_pos);
    p_oben_cfg->ca_def_dist_to_ego_edge_cm = Decode_si16(p, p_pos);
    p_oben_cfg->coltrgt_lowspd_thrs_cmps = Decode_u16(p, p_pos);
    p_oben_cfg->coltgt_min_vel_spd_angle_cmps = Decode_u16(p, p_pos);
    p_oben_cfg->mla_curve_radius_thresh_m = Decode_u16(p, p_pos);
    p_oben_cfg->ref_pt_shift_dist_thrsh_cm = Decode_u16(p, p_pos);
    p_oben_cfg->ref_pt_shift_dist_thr_stnry_cm = Decode_u16(p, p_pos);
    p_oben_cfg->enable_roi_check = Decode_u8(p, p_pos);
    p_oben_cfg->trgt_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
    p_oben_cfg->straight_to_intocurve_pc_diff = Decode_u8(p, p_pos);
    p_oben_cfg->incrv_to_stblincrv_pc_diff_10th = Decode_u8(p, p_pos);
    p_oben_cfg->stblincrv_to_outcrv_pc_diff = Decode_u8(p, p_pos);
    p_oben_cfg->ra_min_path_curve_pc_m = Decode_u8(p, p_pos);
    p_oben_cfg->ra_min_long_vel_pc_kph = Decode_u8(p, p_pos);
    p_oben_cfg->ra_min_angle_to_path_thrs_deg = Decode_u8(p, p_pos);
    p_oben_cfg->ra_max_angle_to_path_thrs_deg = Decode_u8(p, p_pos);
    p_oben_cfg->ra_opp_str_direction_offset_m = Decode_u8(p, p_pos);
    p_oben_cfg->obj_lat_ovrlp_ego_prcnt = Decode_u8(p, p_pos);
    p_oben_cfg->obj_rel_spd_kph_10th = Decode_u8(p, p_pos);
    p_oben_cfg->ego_path_max_trust_range_st_m = Decode_u8(p, p_pos);
    p_oben_cfg->ra_str_direction_offset_m = Decode_u8(p, p_pos);
    p_oben_cfg->min_num_speed_hold_cycles = Decode_u8(p, p_pos);
    p_oben_cfg->speed_towards_lane_bias_prcnt = Decode_u8(p, p_pos);
    p_oben_cfg->speed_towards_lane_lpf_enable = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutin_long_dist_max_m = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutin_long_dist_hyster_m = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutin_lat_spd_enable_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutin_lat_spd_disable_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutin_lat_spd_hyster_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutout_long_dist_max_m = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutout_lat_spd_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutout_lat_spd_hyst_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutout_atp_deg = Decode_u8(p, p_pos);
    p_oben_cfg->path_cutout_atp_hyst_deg = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_init_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_diff_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_init_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ped_min_prob_diff_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_init_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_diff_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_init_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->ca_min_prob_diff_path_assign = Decode_u8(p, p_pos);
    p_oben_cfg->v_x_tgt_thr_for_abs_spd_cmps = Decode_u8(p, p_pos);
    p_oben_cfg->mla_abs_speed_mps = Decode_u8(p, p_pos);
    p_oben_cfg->me_lane_assign_enable = Decode_u8(p, p_pos);
    p_oben_cfg->truck_cutout_angle_ddeg_thrs = Decode_u8(p, p_pos);
    p_oben_cfg->dyn_ornt_ln_diff_thrs_ddeg = Decode_u8(p, p_pos);
    p_oben_cfg->dyn_ornt_ln_diff_thrs_hys_ddeg = Decode_u8(p, p_pos);
    p_oben_cfg->stnry_ornt_ln_diff_thrs_deg = Decode_u8(p, p_pos);
    p_oben_cfg->enable_vln_two_wheelers = Decode_u8(p, p_pos);
    p_oben_cfg->high_host_speed_thrs_kph = Decode_u8(p, p_pos);
}
#endif /* #if (OBEN_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_eshil_cfg_S(struct ONCD_eshil_cfg_S* p_oncd_eshil_cfg,
                              const u8* p,
                              u32* p_pos)
{

    p_oncd_eshil_cfg->min_ttc_ms = Decode_u16(p, p_pos);
    p_oncd_eshil_cfg->vicinity_length_front_cm = Decode_u16(p, p_pos);
    p_oncd_eshil_cfg->vicinity_length_rear_cm = Decode_u16(p, p_pos);
    p_oncd_eshil_cfg->vicinity_width_cm = Decode_u16(p, p_pos);
    p_oncd_eshil_cfg->look_ahead_pos_in_msec = Decode_u16(p, p_pos);
    p_oncd_eshil_cfg->drv_tube_min_overlap_veh_pcnt = Decode_u8(p, p_pos);
    p_oncd_eshil_cfg->drv_tube_min_overlap_vru_pcnt = Decode_u8(p, p_pos);
    p_oncd_eshil_cfg->trgt_abs_rel_angle_max_th_deg = Decode_u8(p, p_pos);
    p_oncd_eshil_cfg->safety_dist_drv_tube_cm = Decode_u8(p, p_pos);
    p_oncd_eshil_cfg->cap_ang_diff_thresh_ddeg = Decode_u8(p, p_pos);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_ca_eshil_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_ca_eshil_cfg_S(struct ONCD_ca_eshil_cfg_S* p_oncd_ca_eshil_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    p_oncd_ca_eshil_cfg->ca_min_ttc_ms = Decode_u16(p, p_pos);
    p_oncd_ca_eshil_cfg->ca_vicinity_length_front_cm = Decode_u16(p, p_pos);
    p_oncd_ca_eshil_cfg->ca_vicinity_length_rear_cm = Decode_u16(p, p_pos);
    p_oncd_ca_eshil_cfg->ca_vicinity_width_cm = Decode_u16(p, p_pos);
    p_oncd_ca_eshil_cfg->drv_tube_min_overlap_ca_pcnt = Decode_u8(p, p_pos);
    p_oncd_ca_eshil_cfg->ca_safety_dist_drv_tube_cm = Decode_u8(p, p_pos);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: ONCD_cfg_S*/
#if (ONCD_W_ENABLE == F_DAS_ON)
void SERL_DecONCD_cfg_S(struct ONCD_cfg_S* p_oncd_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ONCD_W_ENABLE == F_DAS_ON)
    SERL_DecONCD_eshil_cfg_S(&p_oncd_cfg->eshil_cfg, p, p_pos);
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)
    SERL_DecONCD_ca_eshil_cfg_S(&p_oncd_cfg->ca_eshil_cfg, p, p_pos);
#endif
    p_oncd_cfg->max_x_pos_object_m = Decode_f32(p, p_pos);
    p_oncd_cfg->min_lane_width_m = Decode_f32(p, p_pos);
    p_oncd_cfg->max_lane_width_m = Decode_f32(p, p_pos);
    p_oncd_cfg->onc_obj_offs_ego_lane_fraction = Decode_f32(p, p_pos);
    p_oncd_cfg->abs_yaw_rate_thrsh_turn_mradps = Decode_f32(p, p_pos);
    p_oncd_cfg->delta_y_lane_jump_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->min_vel_in_oncoming_dir_cmps = Decode_si16(p, p_pos);
    p_oncd_cfg->max_abs_vru_vel_cmps = Decode_si16(p, p_pos);
    p_oncd_cfg->max_abs_vru_x_vel_cmps = Decode_si16(p, p_pos);
    p_oncd_cfg->max_abs_vru_y_vel_cmps = Decode_si16(p, p_pos);
    p_oncd_cfg->max_abs_vru_y_vel_turn_cmps = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_offset_far_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_offset_near_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_width_far_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_width_near_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_x_max_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->vru_zone_x_min_cm = Decode_si16(p, p_pos);
    p_oncd_cfg->max_ttc_ms = Decode_u16(p, p_pos);
    p_oncd_cfg->max_precontrol_ttc_ms = Decode_u16(p, p_pos);
    p_oncd_cfg->dist_to_bound_offset_cm = Decode_u16(p, p_pos);
    p_oncd_cfg->num_cycles_hold_adjacent = Decode_u8(p, p_pos);
    p_oncd_cfg->num_cycles_hold_vru = Decode_u8(p, p_pos);
    p_oncd_cfg->min_vru_cycle_age_for_output = Decode_u8(p, p_pos);
    p_oncd_cfg->filter_adj_lane_vru_by_y = Decode_u8(p, p_pos);
    p_oncd_cfg->check_motion_type = Decode_u8(p, p_pos);
    p_oncd_cfg->use_lane_assignment = Decode_u8(p, p_pos);
    p_oncd_cfg->test_mode = Decode_u8(p, p_pos);
    p_oncd_cfg->max_cycles_hold_eshil = Decode_u8(p, p_pos);
}
#endif /* #if (ONCD_W_ENABLE == F_DAS_ON) */

/*KEY: RLES_cfg_S*/
#if (RLES_W_ENABLE == F_DAS_ON)
void SERL_DecRLES_cfg_S(struct RLES_cfg_S* p_rles_cfg,
                        const u8* p,
                        u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_rles_cfg->mass_est_init_state_cov[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_rles_cfg->mass_est_process_cov[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_rles_cfg->grad_est_init_state_cov[i] = Decode_f32(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_rles_cfg->grad_est_process_cov[i] = Decode_f32(p, p_pos);
        }
    }
    p_rles_cfg->mass_est_add_brk_trq_cov = Decode_f32(p, p_pos);
    p_rles_cfg->measurement_cov_acc = Decode_f32(p, p_pos);
    p_rles_cfg->measurement_cov_spd = Decode_f32(p, p_pos);
    p_rles_cfg->grad_est_standstill_time_ms = Decode_u16(p, p_pos);
    p_rles_cfg->est_spd_thr_cmps = Decode_u16(p, p_pos);
    p_rles_cfg->torque_deriv_filt_freq_mradps = Decode_u16(p, p_pos);
    p_rles_cfg->torque_rate_thrh_up_nmps = Decode_u16(p, p_pos);
    p_rles_cfg->torque_rate_thrh_lo_nmps = Decode_u16(p, p_pos);
    p_rles_cfg->steady_accel_thresh_cmps2 = Decode_u16(p, p_pos);
    p_rles_cfg->bank_est_cut_off_freq_mradps = Decode_u16(p, p_pos);
    p_rles_cfg->enable_gradient_est = Decode_u8(p, p_pos);
    p_rles_cfg->enable_banking_est = Decode_u8(p, p_pos);
    p_rles_cfg->enable_mass_estimation = Decode_u8(p, p_pos);
    p_rles_cfg->mass_est_use_brake_torque = Decode_u8(p, p_pos);
    p_rles_cfg->brake_pressure_interface = Decode_u8(p, p_pos);
    p_rles_cfg->estm_pwt_trq_override_du_brk = Decode_u8(p, p_pos);
}
#endif /* #if (RLES_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_splitting_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_splitting_cfg_S(struct ROMO_lane_splitting_cfg_S* p_romo_lane_splitting_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_romo_lane_splitting_cfg->lane_width_sampling_rate_m = Decode_f32(p, p_pos);
    p_romo_lane_splitting_cfg->lane_width_expiration_m = Decode_f32(p, p_pos);
    p_romo_lane_splitting_cfg->max_distance_to_hwe_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->lane_split_lah_distance_m = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->start_split_threshhold_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->stop_split_threshhold_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->default_stable_lane_width_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->lane_width_expiration_cycles = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->min_allowed_stablelane_width_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->max_allowed_stablelane_width_cm = Decode_u16(p, p_pos);
    p_romo_lane_splitting_cfg->enable_lane_splitting = Decode_u8(p, p_pos);
    p_romo_lane_splitting_cfg->lane_width_nb_samples = Decode_u8(p, p_pos);
    p_romo_lane_splitting_cfg->lane_width_sampling_rate_cycles = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_reconstruct_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_reconstruct_cfg_S(struct ROMO_lane_reconstruct_cfg_S* p_romo_lane_reconstruct_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_romo_lane_reconstruct_cfg->min_offset_of_virtual_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->min_offset_of_detected_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->wide_rd_enter_max_wdth_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->wide_rd_enter_min_wdth_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->wide_rd_max_wdth_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->wide_rd_min_wdth_cm = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->straight_road_min_radius_m = Decode_u16(p, p_pos);
    p_romo_lane_reconstruct_cfg->enable_lane_reconstruction = Decode_u8(p, p_pos);
    p_romo_lane_reconstruct_cfg->enable_virtual_lines_thru_ego = Decode_u8(p, p_pos);
    p_romo_lane_reconstruct_cfg->enable_virtual_map_based_lanes = Decode_u8(p, p_pos);
    p_romo_lane_reconstruct_cfg->enable_wide_rd_det = Decode_u8(p, p_pos);
    p_romo_lane_reconstruct_cfg->min_dist_recon_to_adj_bound_cm = Decode_u8(p, p_pos);
    p_romo_lane_reconstruct_cfg->elongate_thrs_pcnt = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_extrapolate_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_extrapolate_cfg_S(struct ROMO_lane_extrapolate_cfg_S* p_romo_lane_extrapolate_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_romo_lane_extrapolate_cfg->extrapolation_factor = Decode_f32(p, p_pos);
    p_romo_lane_extrapolate_cfg->lane_time_ahead_s = Decode_f32(p, p_pos);
    p_romo_lane_extrapolate_cfg->enable_lane_extrapolation = Decode_u8(p, p_pos);
    p_romo_lane_extrapolate_cfg->elongate_thrs_pcnt = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_lane_width_check_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_lane_width_check_cfg_S(struct ROMO_lane_width_check_cfg_S* p_romo_lane_width_check_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

    p_romo_lane_width_check_cfg->min_lane_width_cm = Decode_u16(p, p_pos);
    p_romo_lane_width_check_cfg->max_lane_width_cm = Decode_u16(p, p_pos);
    p_romo_lane_width_check_cfg->enable_lane_width_checking = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwe_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_hwe_cfg_S(struct ROMO_hwe_cfg_S* p_romo_hwe_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_romo_hwe_cfg->map_offset_error_cm = Decode_u16(p, p_pos);
    p_romo_hwe_cfg->start_split_threshhold_with_map_cm = Decode_u16(p, p_pos);
    p_romo_hwe_cfg->stop_split_threshhold_with_map_cm = Decode_u16(p, p_pos);
    p_romo_hwe_cfg->enable_hwe_tracking = Decode_u8(p, p_pos);
    p_romo_hwe_cfg->enable_hwe_map_data = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_Invalidation_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_Invalidation_cfg_S(struct ROMO_Invalidation_cfg_S* p_romo_invalidation_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_romo_invalidation_cfg->detection_start_far_m = Decode_f32(p, p_pos);
    p_romo_invalidation_cfg->detection_start_near_m = Decode_f32(p, p_pos);
    p_romo_invalidation_cfg->lane_width_tolerance = Decode_f32(p, p_pos);
    p_romo_invalidation_cfg->heading_angle_tolerance = Decode_u8(p, p_pos);
    p_romo_invalidation_cfg->enable_start_invalidation = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_road_events_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_road_events_cfg_S(struct ROMO_road_events_cfg_S* p_romo_road_events_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_romo_road_events_cfg->max_dist_for_hwe_curve_m = Decode_u16(p, p_pos);
    p_romo_road_events_cfg->min_lane_width_drivable_10th_m = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_lane_width_drivable_10th_m = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_stub_turn_angle_t_junction_deg = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_stub_turn_angle_x_junction_deg = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_intersections_kph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_intersections_mph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_sl_for_intersections_kph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_sl_for_intersections_mph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_hwe_kph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_hwe_mph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_t_junction_kph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_sl_for_t_junction_mph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_sl_for_stop_intersection_kph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_sl_for_stop_intersection_mph = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->extract_x_junction = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->min_rel_prob_stub_for_route = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->navi_needed_for_give_way_sign = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->navi_needed_for_stop_sign = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->strght_applcbl_give_way_sign = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->strght_applcbl_stop_sign = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->hwe_only_from_navi = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->offset_traff_sign_m = Decode_u8(p, p_pos);
    p_romo_road_events_cfg->max_stub_match_segment_hwe_dist_m = Decode_u8(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_hwn_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_hwn_cfg_S(struct ROMO_hwn_cfg_S* p_romo_hwn_cfg,
                            const u8* p,
                            u32* p_pos)
{

    p_romo_hwn_cfg->hwn_detect_dist_m = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_lane_to_road_edge_dist_m = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_cond_time_s = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_curve_thresh_inv_m = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_lookahead_curv_m = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_curve_diff_thresh_inv_m = Decode_f32(p, p_pos);
    p_romo_hwn_cfg->hwn_timeout_s = Decode_f32(p, p_pos);
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROMO_cfg_S*/
#if (ROMO_W_ENABLE == F_DAS_ON)
void SERL_DecROMO_cfg_S(struct ROMO_cfg_S* p_romo_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_lane_splitting_cfg_S(&p_romo_cfg->lane_split_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_lane_reconstruct_cfg_S(&p_romo_cfg->lane_reconstruct_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_lane_extrapolate_cfg_S(&p_romo_cfg->lane_extrapolate_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_lane_width_check_cfg_S(&p_romo_cfg->lane_width_check_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_hwe_cfg_S(&p_romo_cfg->hwe_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_Invalidation_cfg_S(&p_romo_cfg->lane_invalidation_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_road_events_cfg_S(&p_romo_cfg->road_events_config, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_hwn_cfg_S(&p_romo_cfg->highway_entry_config, p, p_pos);
#endif
}
#endif /* #if (ROMO_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_proposal_eff_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_lc_proposal_eff_cfg_S(struct ROPL_lc_proposal_eff_cfg_S* p_ropl_lc_proposal_eff_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

    p_ropl_lc_proposal_eff_cfg->start_lc_ttc_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->start_fac_last_ovt_lane_perc = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->start_lc_td_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->start_fac_last_traffic_scal_perc = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->wait_timer_next_lc_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->min_lc_speed_diff_10th_kph = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->dt_consider_next_spd_limit_ovt = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->dt_consider_next_spd_limit_ret = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->lah_time_entry_lane_block_ret = Decode_u8(p, p_pos);
    p_ropl_lc_proposal_eff_cfg->max_rear_req_dec_block_ovt_10th = Decode_u8(p, p_pos);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_lc_req_check_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_lc_req_check_cfg_S(struct ROPL_lc_req_check_cfg_S* p_ropl_lc_req_check_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_ropl_lc_req_check_cfg->td_front_limit_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_req_check_cfg->ttc_front_limit_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_req_check_cfg->td_rear_limit_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_req_check_cfg->ttc_rear_limit_10th_s = Decode_u8(p, p_pos);
    p_ropl_lc_req_check_cfg->low_traffic_inc_limit_scal_fac_10th = Decode_u8(p, p_pos);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_traffic_fac_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_traffic_fac_cfg_S(struct ROPL_traffic_fac_cfg_S* p_ropl_traffic_fac_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

    p_ropl_traffic_fac_cfg->update_time_min = Decode_u8(p, p_pos);
    p_ropl_traffic_fac_cfg->min_req_interspaces = Decode_u8(p, p_pos);
    p_ropl_traffic_fac_cfg->max_interspace_td_10th_s = Decode_u8(p, p_pos);
    p_ropl_traffic_fac_cfg->min_interspace_td_10th_s = Decode_u8(p, p_pos);
    p_ropl_traffic_fac_cfg->reduced_spd_ref_kph = Decode_u8(p, p_pos);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: ROPL_cfg_S*/
#if (ROPL_W_ENABLE == F_DAS_ON)
void SERL_DecROPL_cfg_S(struct ROPL_cfg_S* p_ropl_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (ROPL_W_ENABLE == F_DAS_ON)
    SERL_DecROPL_lc_proposal_eff_cfg_S(&p_ropl_cfg->lc_proposal_eff, p, p_pos);
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)
    SERL_DecROPL_lc_req_check_cfg_S(&p_ropl_cfg->lc_req_check, p, p_pos);
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)
    SERL_DecROPL_traffic_fac_cfg_S(&p_ropl_cfg->traffic_fac, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_ropl_cfg->min_indicator_time_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    p_ropl_cfg->act_indicator_driver_confirm = Decode_u8(p, p_pos);
    p_ropl_cfg->reserve1 = Decode_u8(p, p_pos);
    p_ropl_cfg->reserve2 = Decode_u8(p, p_pos);
    p_ropl_cfg->reserve3 = Decode_u8(p, p_pos);
}
#endif /* #if (ROPL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_general_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_general_cfg_S(struct SHIL_general_cfg_S* p_shil_general_cfg,
                                const u8* p,
                                u32* p_pos)
{

    p_shil_general_cfg->lane_width_min_in_cm = Decode_u16(p, p_pos);
    p_shil_general_cfg->lane_width_min_out_cm = Decode_u16(p, p_pos);
    p_shil_general_cfg->shil_standby_time_10th_s = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_general_cfg->shil_host_spd_bp_kmh[i] = Decode_u8(p, p_pos);
        }
    }
    p_shil_general_cfg->is_shil_wall_enabled = Decode_u8(p, p_pos);
    p_shil_general_cfg->is_shil_vehicle_enabled = Decode_u8(p, p_pos);
    p_shil_general_cfg->shil_deactivation_confirm_time_ms = Decode_u8(p, p_pos);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_boundary_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_boundary_cfg_S(struct SHIL_shift_for_boundary_cfg_S* p_shil_shift_for_boundary_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_boundary_cfg->shil_bound_act_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_boundary_cfg->shil_bound_deact_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    p_shil_shift_for_boundary_cfg->inner_bound_qual_nok_dbnc_ms = Decode_u16(p, p_pos);
    p_shil_shift_for_boundary_cfg->inner_bound_type_nok_dbnc_ms = Decode_u16(p, p_pos);
    p_shil_shift_for_boundary_cfg->outer_bound_type_nok_dbnc_ms = Decode_u16(p, p_pos);
    p_shil_shift_for_boundary_cfg->host_max_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_boundary_cfg->host_max_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_boundary_cfg->host_min_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_boundary_cfg->host_min_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_boundary_cfg->dist_line_to_bound_act_cm = Decode_u8(p, p_pos);
    p_shil_shift_for_boundary_cfg->dist_line_to_bound_deact_cm = Decode_u8(p, p_pos);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_vehicle_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_vehicle_cfg_S(struct SHIL_shift_for_vehicle_cfg_S* p_shil_shift_for_vehicle_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->shil_host_to_target_ttc_in_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->target_lat_dist_to_line_exit_cm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->shil_veh_act_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->shil_host_to_target_ttc_out_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->shil_veh_deact_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_vehicle_cfg->target_lat_dist_to_line_cm[i] = Decode_si16(p, p_pos);
        }
    }
    p_shil_shift_for_vehicle_cfg->min_object_age_ms = Decode_u16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->shil_veh_exit_time_max_ms = Decode_u16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_lat_dist_to_target_cm = Decode_u16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_lat_dist_to_target_exit_cm = Decode_u16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->shil_veh_exit_relative_dist_cm = Decode_si16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->shil_long_dist_start_timeout_cm = Decode_si16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_lat_dist_to_opp_line_cm = Decode_si16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_long_clearance_aft_overtk_cm = Decode_si16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_lat_dist_to_opp_line_exit_cm = Decode_si16(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_max_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_max_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_min_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->host_min_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->target_min_speed_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->is_shil_cars_enabled = Decode_u8(p, p_pos);
    p_shil_shift_for_vehicle_cfg->shil_target_speed_error = Decode_u8(p, p_pos);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_for_obstacles_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_for_obstacles_cfg_S(struct SHIL_shift_for_obstacles_cfg_S* p_shil_shift_for_obstacles_cfg,
                                            const u8* p,
                                            u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->shil_obst_deact_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->shil_obst_act_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->shil_host_to_obstacle_ttc_out_ms[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->shil_host_to_obstacle_ttc_in_ms[i] = Decode_u16(p, p_pos);
        }
    }
    p_shil_shift_for_obstacles_cfg->min_clearance_dist_in_cm = Decode_u16(p, p_pos);
    p_shil_shift_for_obstacles_cfg->min_clearance_dist_out_cm = Decode_u16(p, p_pos);
    p_shil_shift_for_obstacles_cfg->host_max_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_obstacles_cfg->host_max_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_obstacles_cfg->host_min_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_obstacles_cfg->host_min_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_for_obstacles_cfg->is_shil_obstacles_enabled = Decode_u8(p, p_pos);
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->abs_obstacle_lat_dist_to_line_in_cm[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_for_obstacles_cfg->abs_obstacle_lat_dist_to_line_out_cm[i] = Decode_u8(p, p_pos);
        }
    }
    p_shil_shift_for_obstacles_cfg->stable_detect_dist_in_m = Decode_u8(p, p_pos);
    p_shil_shift_for_obstacles_cfg->stable_detect_dist_out_m = Decode_u8(p, p_pos);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_shift_wide_rd_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_shift_wide_rd_cfg_S(struct SHIL_shift_wide_rd_cfg_S* p_shil_shift_wide_rd_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_wide_rd_cfg->shil_wide_rd_act_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_shil_shift_wide_rd_cfg->shil_wide_rd_deact_radius_m[i] = Decode_u16(p, p_pos);
        }
    }
    p_shil_shift_wide_rd_cfg->relevant_bound_qual_nok_dbnc_ms = Decode_u16(p, p_pos);
    p_shil_shift_wide_rd_cfg->wide_rd_lane_width_min_in_cm = Decode_u16(p, p_pos);
    p_shil_shift_wide_rd_cfg->wide_rd_lane_width_min_out_cm = Decode_u16(p, p_pos);
    p_shil_shift_wide_rd_cfg->host_max_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_wide_rd_cfg->host_max_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_wide_rd_cfg->host_min_speed_in_kmph = Decode_u8(p, p_pos);
    p_shil_shift_wide_rd_cfg->host_min_speed_out_kmph = Decode_u8(p, p_pos);
    p_shil_shift_wide_rd_cfg->is_shil_wide_rd_enabled = Decode_u8(p, p_pos);
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: SHIL_cfg_S*/
#if (SHIL_W_ENABLE == F_DAS_ON)
void SERL_DecSHIL_cfg_S(struct SHIL_cfg_S* p_shil_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_general_cfg_S(&p_shil_cfg->general_cfg, p, p_pos);
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_shift_for_boundary_cfg_S(&p_shil_cfg->shift_for_boundary_cfg, p, p_pos);
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_shift_for_vehicle_cfg_S(&p_shil_cfg->shift_for_vehicle_cfg, p, p_pos);
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_shift_for_obstacles_cfg_S(&p_shil_cfg->shift_for_obstacles_cfg, p, p_pos);
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_shift_wide_rd_cfg_S(&p_shil_cfg->shift_for_wide_rd_cfg, p, p_pos);
#endif
}
#endif /* #if (SHIL_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pre_boost_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_pre_boost_cfg_S(struct TRAC_pre_boost_cfg_S* p_trac_pre_boost_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pre_boost_cfg->speed_arr_for_dist_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pre_boost_cfg->min_dist_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pre_boost_cfg->min_dist_lne_chng_trgt_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->host_speed_for_accel_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->max_accel_arr_idx1_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->max_accel_arr_idx2_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->max_accel_arr_idx3_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->max_accel_arr_idx4_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_pre_boost_cfg->max_accel_arr_idx5_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pre_boost_cfg->dist_div_spd_arr_100th[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pre_boost_cfg->v_rel_dist_recov_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_pre_boost_cfg->final_accel_arr_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_pre_boost_cfg->v_rel_fin_accel_arr_10th_mps[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_pre_boost_cfg->min_speed_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_adj_trgt_v_rel_10th_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_adj_trgt_v_rel_corr_10th_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->max_rel_speed_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->pred_lne_chng_time_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->decel_to_release_10th_mpss = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->decel_lne_chng_10th_mpss = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_ttc_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->max_req_time_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_boost_time_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_fall_boost_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_rise_eng_brake_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_fall_eng_brake_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_fall_cancel_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_rise_final_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_fall_final_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_rel_speed_dist_recov_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->max_rel_speed_dist_recov_kph = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_recover_dist_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->rel_dec_prior_bst_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->reach_boost_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_act_dist_margin_m = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_adj_trg_age_for_ttc_100th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->max_blinker_act_time_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_ttc_adj_trgt_act_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_deact_aftr_fst_ln_chngd_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->min_t_blnkr_off_to_deact_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->en_t_min_check_on_lne_chng_trg = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->max_overide_t_for_rel_pb_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->t_release_pb_overide_10th_s = Decode_u8(p, p_pos);
    p_trac_pre_boost_cfg->apply_delay_pd_during_slca = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_in_dist_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_speed_in_dist_cfg_S(struct TRAC_speed_in_dist_cfg_S* p_trac_speed_in_dist_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_speed_in_dist_cfg->v_arr_for_accel_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_speed_in_dist_cfg->accel_arr_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_speed_in_dist_cfg->min_abs_decel_arr_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_speed_in_dist_cfg->enable_delta_speed_for_accel = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->t_accl_before_spd_in_dist_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->t_fall_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->t_rise_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->t_rise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_in_dist_cfg->max_abs_decel_10th_mpss = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_speed_lim_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_speed_lim_cfg_S(struct TRAC_speed_lim_cfg_S* p_trac_speed_lim_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_speed_in_dist_cfg_S(&p_trac_speed_lim_cfg->speed_in_dist_cfg, p, p_pos);
#endif
    p_trac_speed_lim_cfg->t_offset_lower_speed_lim_10th_s = Decode_si8(p, p_pos);
    p_trac_speed_lim_cfg->pre_decel_time_10th_s = Decode_u8(p, p_pos);
    p_trac_speed_lim_cfg->pre_decel_value_10th_mpss = Decode_u8(p, p_pos);
    p_trac_speed_lim_cfg->min_decel_pct_after_interrupt = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_set_speed_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_set_speed_cfg_S(struct TRAC_set_speed_cfg_S* p_trac_set_speed_cfg,
                                  const u8* p,
                                  u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->host_spd_for_jerk[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->jerk_accel_drv_mode_1_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->jerk_accel_drv_mode_2_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->jerk_accel_drv_mode_3_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->jerk_accel_drv_mode_4_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_set_speed_cfg->jerk_accel_drv_mode_5_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_set_speed_cfg->abs_upper_lim_dv_for_brake_kph = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->abs_upper_lim_dv_for_decel_kph = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->lower_lim_dv_for_accel_kph = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_rise_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_fall_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_fall_init_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_fall_init_dec_cout_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->jerk_cout_wo_trgt_100th_Gps = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->t_rise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->steady_accel_10th_mpss = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->enable_avoid_cc_accel = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->avoid_cc_accel_incr_flg = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->avoid_cc_accel_timeout_10th_s = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->j_avd_accl_cc_rel_pos_100th_Gps = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->j_avd_accl_cc_rel_neg_100th_Gps = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->j_avd_accl_cc_exit_100th_Gps = Decode_u8(p, p_pos);
    p_trac_set_speed_cfg->min_v_host_avd_accl_cc_kph = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_curve_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_curve_cfg_S(struct TRAC_curve_cfg_S* p_trac_curve_cfg,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_curve_cfg->road_width_for_max_lat_accel_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->v_for_max_lat_accel_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_accel_idx_1_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_accel_idx_2_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_accel_idx_3_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_accel_idx_4_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_accel_idx_5_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_acl_pacc_idx_1_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_acl_pacc_idx_2_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_acl_pacc_idx_3_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_acl_pacc_idx_4_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_trac_curve_cfg->max_lat_acl_pacc_idx_5_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 6; i++)
        {
            p_trac_curve_cfg->max_lat_accel_road_width_pct[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->delta_v_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->accel_idx_1_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->accel_idx_2_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->accel_idx_3_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->accel_idx_4_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->accel_idx_5_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->decel_idx_1_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->decel_idx_2_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->decel_idx_3_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->decel_idx_4_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_curve_cfg->decel_idx_5_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_curve_cfg->max_lat_accel_lcs_10th_mpss = Decode_u8(p, p_pos);
    p_trac_curve_cfg->max_lat_accel_lcs_fac_10th = Decode_u8(p, p_pos);
    p_trac_curve_cfg->max_lat_accel_road_class_pct = Decode_u8(p, p_pos);
    p_trac_curve_cfg->t_rise_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_curve_cfg->t_fall_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_curve_cfg->t_rise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_curve_cfg->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_curve_cfg->t_react_curve_start_end_10th_s = Decode_u8(p, p_pos);
    p_trac_curve_cfg->min_dv_to_act_kph = Decode_u8(p, p_pos);
    p_trac_curve_cfg->min_highway_ramp_spd_kph = Decode_u8(p, p_pos);
    p_trac_curve_cfg->allow_accel = Decode_u8(p, p_pos);
    p_trac_curve_cfg->disable_curr_curve_by_override = Decode_u8(p, p_pos);
    p_trac_curve_cfg->enable_max_lat_accel_lcs = Decode_u8(p, p_pos);
    p_trac_curve_cfg->max_lat_accel_lcs_switch = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_gen_act_cfg_S(struct TRAC_stop_gen_act_cfg_S* p_trac_stop_gen_act_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    p_trac_stop_gen_act_cfg->min_speed_stopng_10th_mps = Decode_u8(p, p_pos);
    p_trac_stop_gen_act_cfg->max_rel_speed_act_stopng_10th_mps = Decode_si8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_gen_behavior_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_gen_behavior_cfg_S(struct TRAC_stop_gen_behavior_cfg_S* p_trac_stop_gen_behavior_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_v_host_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_a_trgt_10th_tbl[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_10th_a0_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_stop_gen_behavior_cfg->crawl_j_rel_dcl_10th_a1_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_stop_gen_behavior_cfg->t_rise_stat_trgt_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->t_fall_stat_trgt_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->t_release_to_eng_brk_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->inital_deceleration_cmps = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->stopping_margin_cm = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->final_stop_brk_cmpss = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->min_abs_decel_at_stat_trg_cmpss = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->crawl_normal_jerk = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->final_stop_time_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->crawl_crit_brake_jerk = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->crawl_towards_stat_trgt_jerk = Decode_u8(p, p_pos);
    p_trac_stop_gen_behavior_cfg->def_dist_margin_decr_fact_100th = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_act_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_act_cfg_S(struct TRAC_stop_no_stat_trg_act_cfg_S* p_trac_stop_no_stat_trg_act_cfg,
                                             const u8* p,
                                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_stop_no_stat_trg_act_cfg->trgt_v_for_max_trgt_a_10th_mps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_stop_no_stat_trg_act_cfg->trgt_max_accel_arr_10th_mpss[i] = Decode_si8(p, p_pos);
        }
    }
    p_trac_stop_no_stat_trg_act_cfg->max_trgt_speed_stopng_10th_mps = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_bhr_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_bhr_cfg_S(struct TRAC_stop_no_stat_trg_bhr_cfg_S* p_trac_stop_no_stat_trg_bhr_cfg,
                                             const u8* p,
                                             u32* p_pos)
{

    p_trac_stop_no_stat_trg_bhr_cfg->t_rise_brake_trgt_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_bhr_cfg->t_fall_brake_trgt_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_no_stat_trg_deact_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_no_stat_trg_deact_S(struct TRAC_stop_no_stat_trg_deact_S* p_trac_stop_no_stat_trg_deact,
                                           const u8* p,
                                           u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_stop_no_stat_trg_deact->stop_deact_on_dist_vel_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_stop_no_stat_trg_deact->stop_deact_on_dist_m[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_stop_no_stat_trg_deact->max_rel_speed_stopng_10th_mps = Decode_si8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->target_accel_hyst_cmpss = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->min_dv_deact_stop_10th_mps = Decode_si8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->max_dist_deact_stop_on_v_trg_m = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->deact_stop_on_v_trg_hyst_kph = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->t_deact_stop_on_v_trg_100th_s = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->t_deact_stop_on_a_trg_100th_s = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->t_deact_stop_on_dist_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->t_min_dist_for_trg_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_stop_no_stat_trg_deact->min_d_dist_for_trg_accel_10th_m = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stopping_cfg_S(struct TRAC_stopping_cfg_S* p_trac_stopping_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_act_cfg_S(&p_trac_stopping_cfg->gen_stop_act, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_behavior_cfg_S(&p_trac_stopping_cfg->gen_stop_behavior, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_act_cfg_S(&p_trac_stopping_cfg->non_stat_trgt_stop_act, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_bhr_cfg_S(&p_trac_stopping_cfg->non_stat_trgt_stop_behavior, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_deact_S(&p_trac_stopping_cfg->non_stat_stop_deact, p, p_pos);
#endif
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_veh_plan_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_veh_plan_S(struct TRAC_veh_plan_S* p_trac_veh_plan,
                             const u8* p,
                             u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_veh_plan->j_rel_init_dcl_v_host_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->j_rel_init_dcl_a_trgt_10th_tbl[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_veh_plan->j_rel_init_dcl_10th_a0_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_veh_plan->j_rel_init_dcl_10th_a1_tbl[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->d_dist_catchup_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_catchup_arr_kph_idx1[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_catchup_arr_kph_idx2[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_catchup_arr_kph_idx3[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_catchup_arr_kph_idx4[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_catchup_arr_kph_idx5[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->min_v_host_catchup_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->dist_min_v_host_catchup_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_veh_plan->d_dist_for_elasticity_arr[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_veh_plan->percentage_elasticity_arr[i] = Decode_si8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_veh_plan->dist_div_spd_arr_10th_s[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_veh_plan->fast_cutin_decel_arr_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_veh_plan->v_rel_dist_recov_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->v_rel_final_accel_arr_10th_mps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_veh_plan->final_accel_arr_cmpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_veh_plan->new_trg_act_diff_dist_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_veh_plan->spd_new_trg_act_diff_dist[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->host_speed_for_jerk[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->jerk_accel_drv_mode_1_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->jerk_accel_drv_mode_2_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->jerk_accel_drv_mode_3_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->jerk_accel_drv_mode_4_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_veh_plan->jerk_accel_drv_mode_5_100th_Gps[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_veh_plan->t_fall_accel_normal_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_rise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_rise_final_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_fall_final_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_fall_init_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->time_to_recover_dist_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_v_rel_fast_cutin_kph = Decode_si8(p, p_pos);
    p_trac_veh_plan->min_allowed_elast_dist_m = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_v_rel_dist_recov_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_v_rel_dist_recov_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->t_min_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->timegap_change_accel_cmpss = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_t_strt_after_stndstl_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->timegap_change_decel_cmpss = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_brake_cmpss = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_init_v_starting_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_t_catchup_low_spd_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_duration_low_age_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_host_speed_low_age_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_timegap_low_age_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_old_primary_spd_low_age_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_dist_stable_spd_low_age = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_a_stable_low_age_10th_mpss = Decode_u8(p, p_pos);
    p_trac_veh_plan->max_cutout_time_low_age_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_ttc_low_age_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->des_dist_offset_low_age = Decode_u8(p, p_pos);
    p_trac_veh_plan->enable_avoid_acc_accel = Decode_u8(p, p_pos);
    p_trac_veh_plan->min_v_host_avd_accl_acc_kph = Decode_u8(p, p_pos);
    p_trac_veh_plan->avoid_acc_accel_timeout_10th_s = Decode_u8(p, p_pos);
    p_trac_veh_plan->avoid_acc_accel_incr_flg = Decode_u8(p, p_pos);
    p_trac_veh_plan->j_avd_accl_acc_rel_pos_100th_Gps = Decode_u8(p, p_pos);
    p_trac_veh_plan->j_avd_accl_acc_rel_neg_100th_Gps = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ext_request_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_ext_request_S(struct TRAC_ext_request_S* p_trac_ext_request,
                                const u8* p,
                                u32* p_pos)
{

    p_trac_ext_request->t_raise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_ext_request->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_ext_request->t_fall_init_accel_10th_s = Decode_u8(p, p_pos);
    p_trac_ext_request->delta_decel_trigger_10th_mpss = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_undertake_prev_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_undertake_prev_S(struct TRAC_undertake_prev_S* p_trac_undertake_prev,
                                   const u8* p,
                                   u32* p_pos)
{

    p_trac_undertake_prev->t_react_trg_disappeared_ovrde_s = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_undertake_prev->delta_dist_act_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_undertake_prev->v_for_delta_dist_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_undertake_prev->max_decel_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_undertake_prev->d_dist_catchup_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 2; i++)
        {
            p_trac_undertake_prev->v_rel_catchup_arr_kph[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_undertake_prev->min_ego_speed_act_kph = Decode_u8(p, p_pos);
    p_trac_undertake_prev->min_ego_speed_offset_kph = Decode_u8(p, p_pos);
    p_trac_undertake_prev->min_trgt_speed_kph = Decode_u8(p, p_pos);
    p_trac_undertake_prev->min_trgt_speed_offset_kph = Decode_u8(p, p_pos);
    p_trac_undertake_prev->t_fall_init_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->t_fall_accel_normal_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->ttc_min_for_act_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->t_rise_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->t_fall_decel_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->goal_dist_offset_act_10th_m = Decode_u8(p, p_pos);
    p_trac_undertake_prev->avd_utp_if_no_brk_in_time_posbl = Decode_u8(p, p_pos);
    p_trac_undertake_prev->max_t_catchup_low_spd_10th_s = Decode_u8(p, p_pos);
    p_trac_undertake_prev->deselect_dist_10th_m = Decode_u8(p, p_pos);
    p_trac_undertake_prev->jerk_accel_100th_Gps = Decode_u8(p, p_pos);
    p_trac_undertake_prev->j_release_after_abort_100th_Gps = Decode_u8(p, p_pos);
    p_trac_undertake_prev->j_pos_after_abort_100th_Gps = Decode_u8(p, p_pos);
    p_trac_undertake_prev->enable_override_logic = Decode_u8(p, p_pos);
    p_trac_undertake_prev->enable_override_after_react = Decode_u8(p, p_pos);
    p_trac_undertake_prev->min_desired_speed_kph = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_constr_area_obj_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_constr_area_obj_cfg_S(struct TRAC_constr_area_obj_cfg_S* p_trac_constr_area_obj_cfg,
                                        const u8* p,
                                        u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_act_cfg_S(&p_trac_constr_area_obj_cfg->activation, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_behavior_cfg_S(&p_trac_constr_area_obj_cfg->behavior, p, p_pos);
#endif
    p_trac_constr_area_obj_cfg->stop_dist_cm = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_constr_area_obj_cfg->max_decel_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_pedestrian_stopping_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_pedestrian_stopping_cfg_S(struct TRAC_pedestrian_stopping_cfg_S* p_trac_pedestrian_stopping_cfg,
                                            const u8* p,
                                            u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_act_cfg_S(&p_trac_pedestrian_stopping_cfg->gen_activation, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_act_cfg_S(&p_trac_pedestrian_stopping_cfg->non_stat_activation, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_deact_S(&p_trac_pedestrian_stopping_cfg->non_stat_deactivation, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_gen_behavior_cfg_S(&p_trac_pedestrian_stopping_cfg->gen_behavior, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_no_stat_trg_bhr_cfg_S(&p_trac_pedestrian_stopping_cfg->non_stat_behavior, p, p_pos);
#endif
    p_trac_pedestrian_stopping_cfg->stop_dist_cm = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_pedestrian_stopping_cfg->max_decel_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_walking_pedestrian_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_walking_pedestrian_cfg_S(struct TRAC_walking_pedestrian_cfg_S* p_trac_walking_pedestrian_cfg,
                                           const u8* p,
                                           u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_veh_plan_S(&p_trac_walking_pedestrian_cfg->gen_cfg, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_walking_pedestrian_cfg->max_accel_factor[i] = Decode_u8(p, p_pos);
        }
    }
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_ajd_lane_trgt_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_ajd_lane_trgt_cfg_S(struct TRAC_ajd_lane_trgt_cfg_S* p_trac_ajd_lane_trgt_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_veh_plan_S(&p_trac_ajd_lane_trgt_cfg->gen_cfg, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_ajd_lane_trgt_cfg->max_accel_factor[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_ajd_lane_trgt_cfg->min_ttc_to_act_10th_s = Decode_u8(p, p_pos);
    p_trac_ajd_lane_trgt_cfg->min_t_no_elc_to_act_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_crossing_target_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_crossing_target_S(struct TRAC_crossing_target_S* p_trac_crossing_target,
                                    const u8* p,
                                    u32* p_pos)
{

    p_trac_crossing_target->max_ego_spd_kph = Decode_u8(p, p_pos);
    p_trac_crossing_target->t_fall_brake_cross_trgt_10th_s = Decode_u8(p, p_pos);
    p_trac_crossing_target->t_rise_brake_cross_trgt_10th_s = Decode_u8(p, p_pos);
    p_trac_crossing_target->safety_dist_margin_10th_m = Decode_u8(p, p_pos);
    p_trac_crossing_target->safety_time_margin_10th_s = Decode_u8(p, p_pos);
    p_trac_crossing_target->min_v_goal_kph = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_gen_intersect_cfg_S(struct TRAC_gen_intersect_cfg_S* p_trac_gen_intersect_cfg,
                                      const u8* p,
                                      u32* p_pos)
{

    p_trac_gen_intersect_cfg->steer_wheel_big_th_deg = Decode_u8(p, p_pos);
    p_trac_gen_intersect_cfg->delta_swa_deact_deg = Decode_u8(p, p_pos);
    p_trac_gen_intersect_cfg->t_min_steer_wheel_deact_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_gen_pred_acc_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_gen_pred_acc_cfg_S(struct TRAC_gen_pred_acc_cfg_S* p_trac_gen_pred_acc_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_speed_in_dist_cfg_S(&p_trac_gen_pred_acc_cfg->speed_in_dist_cfg, p, p_pos);
#endif
    p_trac_gen_pred_acc_cfg->offset_dist = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->v_goal_kph = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->v_goal_mph = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->disable_by_ovrde = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->ovr_min_host_spd_kph = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->t_gps_inaccuracy_10th_s = Decode_u8(p, p_pos);
    p_trac_gen_pred_acc_cfg->pre_decel_value_10th_mpss = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_giveway_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_giveway_intersect_cfg_S(struct TRAC_giveway_intersect_cfg_S* p_trac_giveway_intersect_cfg,
                                          const u8* p,
                                          u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_giveway_intersect_cfg->pred_acc_cfg, p, p_pos);
#endif
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_stop_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_stop_intersect_cfg_S(struct TRAC_stop_intersect_cfg_S* p_trac_stop_intersect_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_stop_intersect_cfg->pred_acc_cfg, p, p_pos);
#endif
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_xcross_intersect_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_xcross_intersect_cfg_S(struct TRAC_xcross_intersect_cfg_S* p_trac_xcross_intersect_cfg,
                                         const u8* p,
                                         u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_xcross_intersect_cfg->pred_acc_cfg, p, p_pos);
#endif
    p_trac_xcross_intersect_cfg->t_min_blinker_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_toll_booth_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_toll_booth_cfg_S(struct TRAC_toll_booth_cfg_S* p_trac_toll_booth_cfg,
                                   const u8* p,
                                   u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_toll_booth_cfg->pred_acc_cfg, p, p_pos);
#endif
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_roundabouts_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_roundabouts_cfg_S(struct TRAC_roundabouts_cfg_S* p_trac_roundabouts_cfg,
                                    const u8* p,
                                    u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_roundabouts_cfg->pred_acc_cfg, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_roundabouts_cfg->max_lat_acl_rndbt_10th_mpss[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_roundabouts_cfg->t_crv_pln_ihbt_aftr_rndb_10th_s = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->roundabout_entered_dist_thr = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->safe_dist_offset_perc = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->enbl_extracted_roundabout_spd = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->enbl_deactv_by_blinker_roundabout = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->t_thr_el_range_for_exit_10th = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->el_range_for_entry_thr = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->el_range_for_exit_thr = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->v_thr_for_override_kph = Decode_u8(p, p_pos);
    p_trac_roundabouts_cfg->t_thr_rndbt_approach_10th_s = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_hwe_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_hwe_cfg_S(struct TRAC_hwe_cfg_S* p_trac_hwe_cfg,
                            const u8* p,
                            u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_pred_acc_cfg_S(&p_trac_hwe_cfg->pred_acc_cfg, p, p_pos);
#endif
    p_trac_hwe_cfg->enable_2_step_approach = Decode_u8(p, p_pos);
    p_trac_hwe_cfg->speed_offset_perc_step_1 = Decode_u8(p, p_pos);
    p_trac_hwe_cfg->t_min_hw_exit_active_10th_s = Decode_u8(p, p_pos);
    p_trac_hwe_cfg->t_thr_since_end_of_elc_10th = Decode_u8(p, p_pos);
    p_trac_hwe_cfg->min_hwe_dist_for_elc_window_10m = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRAC_cfg_S*/
#if (TRAC_W_ENABLE == F_DAS_ON)
void SERL_DecTRAC_cfg_S(struct TRAC_cfg_S* p_trac_cfg,
                        const u8* p,
                        u32* p_pos)
{

#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_pre_boost_cfg_S(&p_trac_cfg->pre_boost_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_speed_lim_cfg_S(&p_trac_cfg->speed_lim_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_set_speed_cfg_S(&p_trac_cfg->set_speed_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_curve_cfg_S(&p_trac_cfg->curve_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stopping_cfg_S(&p_trac_cfg->stopping_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_veh_plan_S(&p_trac_cfg->veh_plan_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_ext_request_S(&p_trac_cfg->ext_request_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_undertake_prev_S(&p_trac_cfg->undertake_prev_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_constr_area_obj_cfg_S(&p_trac_cfg->construction_area_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_pedestrian_stopping_cfg_S(&p_trac_cfg->pedestrian_stopping_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_walking_pedestrian_cfg_S(&p_trac_cfg->walking_pedestrian_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_ajd_lane_trgt_cfg_S(&p_trac_cfg->adj_lane_trgt_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_crossing_target_S(&p_trac_cfg->crossing_target_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_gen_intersect_cfg_S(&p_trac_cfg->generic_intersect_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_giveway_intersect_cfg_S(&p_trac_cfg->giveway_intersect_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_stop_intersect_cfg_S(&p_trac_cfg->stop_intersect_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_xcross_intersect_cfg_S(&p_trac_cfg->x_cross_intersect_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_toll_booth_cfg_S(&p_trac_cfg->toll_booth_intersect_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_roundabouts_cfg_S(&p_trac_cfg->roundabout_cfg, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_hwe_cfg_S(&p_trac_cfg->hwe_cfg, p, p_pos);
#endif
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx0_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx1_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx2_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx3_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx4_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx5_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx6_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_idx7_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_utp_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->desired_dist_adj_lne_trgt_cm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_acc_idx1_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_acc_idx2_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_acc_idx3_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_acc_idx4_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_acc_idx5_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_cc_idx1_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_cc_idx2_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_cc_idx3_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_cc_idx4_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_accel_cc_idx5_mmpss[i] = Decode_u16(p, p_pos);
        }
    }
    p_trac_cfg->max_accel_ext_autorest_mmpss = Decode_u16(p, p_pos);
    p_trac_cfg->starting_jerk_pedestrian_mmpsss = Decode_u16(p, p_pos);
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_decel_acc_mmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_decel_cc_mmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_cfg->max_neg_jerk_arr_mmsss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->max_decel_tapdown_mmpss[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->accl_req_pct_for_real_accl_stop[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_acc_idx1_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_acc_idx2_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_acc_idx3_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_acc_idx4_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_acc_idx5_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_utp_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_cc_idx1_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->v_rel_max_accel_acc_fact_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_cc_idx2_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->v_rel_max_accel_cc_fact_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_cfg->desired_dist_lock_spd_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_cc_idx3_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->abs_dist_for_steady_arr_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_cc_idx4_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 3; i++)
        {
            p_trac_cfg->desired_dist_lock_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->max_accel_cc_idx5_factor[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->d_dist_steady_arr_10th_m[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 4; i++)
        {
            p_trac_cfg->speed_arr_for_jerk_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 7; i++)
        {
            p_trac_cfg->speed_arr_for_accel_kph[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 5; i++)
        {
            p_trac_cfg->v_steady_10th_mps[i] = Decode_u8(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 8; i++)
        {
            p_trac_cfg->speed_arr_for_dist_kph[i] = Decode_u8(p, p_pos);
        }
    }
    p_trac_cfg->t_release_shiftup_10th_s = Decode_u8(p, p_pos);
    p_trac_cfg->engine_brake_100th_mpss = Decode_u8(p, p_pos);
    p_trac_cfg->release_accel_jerk_10th_mpsss = Decode_si8(p, p_pos);
    p_trac_cfg->elc_release_accel_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_cfg->elc_release_decel_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_cfg->elc_reach_accel_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_cfg->min_decel_rel_jerk_100th_Gps = Decode_u8(p, p_pos);
    p_trac_cfg->t_rise_cc_accl_aftr_pacc_10th_s = Decode_u8(p, p_pos);
    p_trac_cfg->d_dist_dt_for_dist_incr_10th = Decode_u8(p, p_pos);
    p_trac_cfg->d_dist_dt_for_dist_decr_10th = Decode_u8(p, p_pos);
    p_trac_cfg->decel_delay_100th_s = Decode_u8(p, p_pos);
    p_trac_cfg->accel_delay_100th_s = Decode_u8(p, p_pos);
    p_trac_cfg->display_speed_factor_100th = Decode_u8(p, p_pos);
    p_trac_cfg->display_speed_offset_10th_kph = Decode_si8(p, p_pos);
    p_trac_cfg->accel_steady_10th_mpss = Decode_u8(p, p_pos);
    p_trac_cfg->min_dist_hlf_trgt_offset = Decode_u8(p, p_pos);
    p_trac_cfg->set_speed_incr_offset_100th_kph = Decode_si8(p, p_pos);
    p_trac_cfg->set_speed_decr_offset_100th_kph = Decode_si8(p, p_pos);
    p_trac_cfg->brk_capacity_warning_active = Decode_u8(p, p_pos);
    p_trac_cfg->dist_ofst_brk_capacty_wrn_10th_m = Decode_u8(p, p_pos);
    p_trac_cfg->perc_min_interrupt_dist_low = Decode_u8(p, p_pos);
    p_trac_cfg->perc_min_interrupt_dist_high = Decode_u8(p, p_pos);
    p_trac_cfg->enable_low_trgt_age_mode = Decode_u8(p, p_pos);
    p_trac_cfg->enable_set_speed_planning = Decode_u8(p, p_pos);
    p_trac_cfg->enable_plan_on_target_veh = Decode_u8(p, p_pos);
    p_trac_cfg->enable_pre_boost = Decode_u8(p, p_pos);
    p_trac_cfg->enable_stopping = Decode_u8(p, p_pos);
    p_trac_cfg->enable_speed_lim_pln = Decode_u8(p, p_pos);
    p_trac_cfg->enable_curve_pln = Decode_u8(p, p_pos);
    p_trac_cfg->enable_lat_decel_pln = Decode_u8(p, p_pos);
    p_trac_cfg->enable_undertake_prev = Decode_u8(p, p_pos);
    p_trac_cfg->enable_pedestrian_stop = Decode_u8(p, p_pos);
    p_trac_cfg->enable_pedestrian_ctrl = Decode_u8(p, p_pos);
    p_trac_cfg->enable_construction_area_ctrl = Decode_u8(p, p_pos);
    p_trac_cfg->enable_brk_cross_target = Decode_u8(p, p_pos);
    p_trac_cfg->enable_intersection_planning = Decode_u8(p, p_pos);
    p_trac_cfg->enable_ext_long_decel_pln = Decode_u8(p, p_pos);
    p_trac_cfg->enable_roundabout_planning = Decode_u8(p, p_pos);
    p_trac_cfg->enable_toll_booth_planning = Decode_u8(p, p_pos);
    p_trac_cfg->enable_hwe_planning = Decode_u8(p, p_pos);
    p_trac_cfg->enable_adj_lne_trgt_planning = Decode_u8(p, p_pos);
}
#endif /* #if (TRAC_W_ENABLE == F_DAS_ON) */

/*KEY: TRRU_cfg_S*/
#if (TRRU_W_ENABLE == F_DAS_ON)
void SERL_DecTRRU_cfg_S(struct TRRU_cfg_S* p_trru_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_trru_cfg->max_dist_for_matching_sl_m = Decode_u8(p, p_pos);
    p_trru_cfg->max_dist_ignore_delayed_fsa_m = Decode_u8(p, p_pos);
}
#endif /* #if (TRRU_W_ENABLE == F_DAS_ON) */

/*KEY: VEFO_cfg_S*/
#if (VEFO_W_ENABLE == F_DAS_ON)
void SERL_DecVEFO_cfg_S(struct VEFO_cfg_S* p_vefo_cfg,
                        const u8* p,
                        u32* p_pos)
{

    p_vefo_cfg->max_lat_offs_new_point_m = Decode_f32(p, p_pos);
    p_vefo_cfg->max_lat_offs_existing_point_m = Decode_f32(p, p_pos);
    p_vefo_cfg->min_target_distance_m = Decode_f32(p, p_pos);
    p_vefo_cfg->max_target_lat_vel_mps = Decode_f32(p, p_pos);
    p_vefo_cfg->set_dist_for_deactivation_m = Decode_f32(p, p_pos);
    p_vefo_cfg->hyst_dist_deactivation_m = Decode_f32(p, p_pos);
}
#endif /* #if (VEFO_W_ENABLE == F_DAS_ON) */

/*KEY: CASP_ctrl_var_cfg_S*/
void SERL_DecCASP_ctrl_var_cfg_S(struct CASP_ctrl_var_cfg_S* p_casp_ctrl_var_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_casp_ctrl_var_cfg->min_max_whl_trq_spd_bp_kph[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_casp_ctrl_var_cfg->min_whl_brk_trq_nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_casp_ctrl_var_cfg->max_whl_brk_trq_nm[i] = Decode_u16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_casp_ctrl_var_cfg->min_whl_pwt_trq_nm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 10; i++)
        {
            p_casp_ctrl_var_cfg->max_whl_pwt_trq_nm[i] = Decode_si16(p, p_pos);
        }
    }
    p_casp_ctrl_var_cfg->drag_area_cm2 = Decode_u16(p, p_pos);
    p_casp_ctrl_var_cfg->pwt_inertia_gm2 = Decode_u16(p, p_pos);
    p_casp_ctrl_var_cfg->pwt_inertia_rate_gms = Decode_u16(p, p_pos);
    p_casp_ctrl_var_cfg->brake_pressure_2_torque_cm3 = Decode_u16(p, p_pos);
    p_casp_ctrl_var_cfg->friction_losses_coefficent_gps = Decode_si16(p, p_pos);
    p_casp_ctrl_var_cfg->rolling_resistance_coefficient = Decode_u8(p, p_pos);
}

/*KEY: CASP_acc_var_cfg_S*/
void SERL_DecCASP_acc_var_cfg_S(struct CASP_acc_var_cfg_S* p_casp_acc_var_cfg,
                                const u8* p,
                                u32* p_pos)
{

    SERL_DecCASP_ctrl_var_cfg_S(&p_casp_acc_var_cfg->ctrl_cfg, p, p_pos);
    p_casp_acc_var_cfg->iacc_available_flag = Decode_u8(p, p_pos);
    p_casp_acc_var_cfg->is_pacc_enabled = Decode_u8(p, p_pos);
    p_casp_acc_var_cfg->set_distances_num = Decode_u8(p, p_pos);
}

/*KEY: CASP_lka_var_cfg_S*/
void SERL_DecCASP_lka_var_cfg_S(struct CASP_lka_var_cfg_S* p_casp_lka_var_cfg,
                                const u8* p,
                                u32* p_pos)
{

    p_casp_lka_var_cfg->is_lka_cyclist_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_lka_pedestrian_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_lka_default_on = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_lka_oncoming_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_lka_road_edge_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->lka_side_depend_available_flag = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_lka_overtake_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->lka_default_cust_manufact = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->lka_vru_assist_side = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->lka_oncoming_assist_side = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_elk_shil_vcm_enabled = Decode_u8(p, p_pos);
    p_casp_lka_var_cfg->is_elk_shil_veh_static_enabled = Decode_u8(p, p_pos);
}

/*KEY: CASP_lcs_var_cfg_S*/
void SERL_DecCASP_lcs_var_cfg_S(struct CASP_lcs_var_cfg_S* p_casp_lcs_var_cfg,
                                const u8* p,
                                u32* p_pos)
{

    p_casp_lcs_var_cfg->mrm_available_flag = Decode_u8(p, p_pos);
    p_casp_lcs_var_cfg->not_mrm_available_flag = Decode_u8(p, p_pos);
}

/*KEY: CASP_emer_steer_var_cfg_S*/
void SERL_DecCASP_emer_steer_var_cfg_S(struct CASP_emer_steer_var_cfg_S* p_casp_emer_steer_var_cfg,
                                       const u8* p,
                                       u32* p_pos)
{

    p_casp_emer_steer_var_cfg->is_default_on = Decode_u8(p, p_pos);
    p_casp_emer_steer_var_cfg->enable_while_aeb_braking = Decode_u8(p, p_pos);
}

/*KEY: CASP_lat_func_var_cfg_S*/
void SERL_DecCASP_lat_func_var_cfg_S(struct CASP_lat_func_var_cfg_S* p_casp_lat_func_var_cfg,
                                     const u8* p,
                                     u32* p_pos)
{

    SERL_DecCASP_lka_var_cfg_S(&p_casp_lat_func_var_cfg->lka_cfg, p, p_pos);
    SERL_DecCASP_lcs_var_cfg_S(&p_casp_lat_func_var_cfg->lcs_cfg, p, p_pos);
    SERL_DecCASP_emer_steer_var_cfg_S(&p_casp_lat_func_var_cfg->aes_cfg, p, p_pos);
    SERL_DecCASP_emer_steer_var_cfg_S(&p_casp_lat_func_var_cfg->ess_cfg, p, p_pos);
    p_casp_lat_func_var_cfg->is_lka_enabled = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_lcs_enabled = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_ldw_enabled = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_aes_available = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_ess_available = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_slca_available = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_shil_enabled = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_rear_shil_enabled = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_ext_hod_available = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->is_r79_applicable = Decode_u8(p, p_pos);
    p_casp_lat_func_var_cfg->hod_mode = Decode_u8(p, p_pos);
}

/*KEY: CASP_func_var_cfg_S*/
void SERL_DecCASP_func_var_cfg_S(struct CASP_func_var_cfg_S* p_casp_func_var_cfg,
                                 const u8* p,
                                 u32* p_pos)
{

    SERL_DecCASP_acc_var_cfg_S(&p_casp_func_var_cfg->acc, p, p_pos);
    SERL_DecCASP_lat_func_var_cfg_S(&p_casp_func_var_cfg->lateral, p, p_pos);
}

/*KEY: CASP_vehicle_dimensions_S*/
void SERL_DecCASP_vehicle_dimensions_S(struct CASP_vehicle_dimensions_S* p_casp_vehicle_dimensions,
                                       const u8* p,
                                       u32* p_pos)
{

    p_casp_vehicle_dimensions->dist_cam_to_front_bumper_cm = Decode_u16(p, p_pos);
    p_casp_vehicle_dimensions->dist_cam_to_rear_axis_cm = Decode_u16(p, p_pos);
    p_casp_vehicle_dimensions->vehicle_width_cm = Decode_u16(p, p_pos);
    p_casp_vehicle_dimensions->vehicle_length_cm = Decode_u16(p, p_pos);
    p_casp_vehicle_dimensions->wheel_base_cm = Decode_u16(p, p_pos);
}

/*KEY: CASP_vehicle_weights_S*/
void SERL_DecCASP_vehicle_weights_S(struct CASP_vehicle_weights_S* p_casp_vehicle_weights,
                                    const u8* p,
                                    u32* p_pos)
{

    p_casp_vehicle_weights->vehicle_curb_weight_kg = Decode_u16(p, p_pos);
    p_casp_vehicle_weights->vehicle_gross_weight_kg = Decode_u16(p, p_pos);
    p_casp_vehicle_weights->default_vehicle_weight_kg = Decode_u16(p, p_pos);
}

/*KEY: CASP_wheel_cfg_S*/
void SERL_DecCASP_wheel_cfg_S(struct CASP_wheel_cfg_S* p_casp_wheel_cfg,
                              const u8* p,
                              u32* p_pos)
{

    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_casp_wheel_cfg->friction_trq_mnm[i] = Decode_si16(p, p_pos);
        }
    }
    {
        u16 i;
        for(i=0; i < 9; i++)
        {
            p_casp_wheel_cfg->friction_trq_offset_mnm[i] = Decode_si16(p, p_pos);
        }
    }
    p_casp_wheel_cfg->max_wheel_ticks = Decode_u16(p, p_pos);
    p_casp_wheel_cfg->wheel_diameter_mm = Decode_u16(p, p_pos);
    p_casp_wheel_cfg->steer_ratio_10th = Decode_u8(p, p_pos);
    p_casp_wheel_cfg->steer_wheel_pos = Decode_u8(p, p_pos);
}

/*KEY: CASP_variant_cfg_S*/
void SERL_DecCASP_variant_cfg_S(struct CASP_variant_cfg_S* p_casp_variant_cfg,
                                const u8* p,
                                u32* p_pos)
{

    SERL_DecCASP_func_var_cfg_S(&p_casp_variant_cfg->func_cfg, p, p_pos);
    SERL_DecCASP_vehicle_dimensions_S(&p_casp_variant_cfg->veh_dimensions, p, p_pos);
    SERL_DecCASP_vehicle_weights_S(&p_casp_variant_cfg->veh_weights, p, p_pos);
    SERL_DecCASP_wheel_cfg_S(&p_casp_variant_cfg->veh_wheels, p, p_pos);
    p_casp_variant_cfg->market_country = Decode_u8(p, p_pos);
    p_casp_variant_cfg->transmission_type = Decode_u8(p, p_pos);
}

/*KEY: DADI_full_cfg_S*/
void SERL_DecDADI_full_cfg_S(struct DADI_full_cfg_S* p_dadi_full_cfg,
                             const u8* p,
                             u32* p_pos)
{

#if (ACCF_W_ENABLE == F_DAS_ON)
    SERL_DecACCF_cfg_S(&p_dadi_full_cfg->cfg_accf, p, p_pos);
#endif
#if (ALCD_W_ENABLE == F_DAS_ON)
    SERL_DecALCD_cfg_S(&p_dadi_full_cfg->cfg_alcd, p, p_pos);
#endif
#if (ALFU_W_ENABLE == F_DAS_ON)
    SERL_DecALFU_cfg_S(&p_dadi_full_cfg->cfg_alfu, p, p_pos);
#endif
#if (DIVA_W_ENABLE == F_DAS_ON)
    SERL_DecDIVA_cfg_S(&p_dadi_full_cfg->cfg_diva, p, p_pos);
#endif
#if (DRSM_W_ENABLE == F_DAS_ON)
    SERL_DecDRSM_cfg_S(&p_dadi_full_cfg->cfg_drsm, p, p_pos);
#endif
#if (EFUL_W_ENABLE == F_DAS_ON)
    SERL_DecEFUL_cfg_S(&p_dadi_full_cfg->cfg_eful, p, p_pos);
#endif
#if (EGOW_W_ENABLE == F_DAS_ON)
    SERL_DecEGOW_cfg_S(&p_dadi_full_cfg->cfg_egow, p, p_pos);
#endif
#if (EGPR_W_ENABLE == F_DAS_ON)
    SERL_DecEGPR_cfg_S(&p_dadi_full_cfg->cfg_egpr, p, p_pos);
#endif
#if (ELCH_W_ENABLE == F_DAS_ON)
    SERL_DecELCH_cfg_S(&p_dadi_full_cfg->cfg_elch, p, p_pos);
#endif
#if (ELMO02_W_ENABLE == F_DAS_ON)
    SERL_DecELMO02_cfg_S(&p_dadi_full_cfg->cfg_elmo02, p, p_pos);
#endif
#if (ESAB_W_ENABLE == F_DAS_ON)
    SERL_DecESAB_cfg_S(&p_dadi_full_cfg->cfg_esab, p, p_pos);
#endif
#if (ESPL_W_ENABLE == F_DAS_ON)
    SERL_DecESPL_cfg_S(&p_dadi_full_cfg->cfg_espl, p, p_pos);
#endif
#if (FUSA_W_ENABLE == F_DAS_ON)
    SERL_DecFUSA_cfg_S(&p_dadi_full_cfg->cfg_fusa, p, p_pos);
#endif
#if (HODL_W_ENABLE == F_DAS_ON)
    SERL_DecHODL_cfg_S(&p_dadi_full_cfg->cfg_hodl, p, p_pos);
#endif
#if (HODN_W_ENABLE == F_DAS_ON)
    SERL_DecHODN_cfg_S(&p_dadi_full_cfg->cfg_hodn, p, p_pos);
#endif
#if (LAAP_W_ENABLE == F_DAS_ON)
    SERL_DecLAAP_cfg_S(&p_dadi_full_cfg->cfg_laap, p, p_pos);
#endif
#if (LACT_W_ENABLE == F_DAS_ON)
    SERL_DecLACT_cfg_S(&p_dadi_full_cfg->cfg_lact, p, p_pos);
#endif
#if (LOCT_W_ENABLE == F_DAS_ON)
    SERL_DecLOCT_cfg_S(&p_dadi_full_cfg->cfg_loct, p, p_pos);
#endif
#if (LOTQ_W_ENABLE == F_DAS_ON)
    SERL_DecLOTQ_cfg_S(&p_dadi_full_cfg->cfg_lotq, p, p_pos);
#endif
#if (LOTR_W_ENABLE == F_DAS_ON)
    SERL_DecLOTR_cfg_S(&p_dadi_full_cfg->cfg_lotr, p, p_pos);
#endif
#if (MADE_W_ENABLE == F_DAS_ON)
    SERL_DecMADE_cfg_S(&p_dadi_full_cfg->cfg_made, p, p_pos);
#endif
#if (OBEN_W_ENABLE == F_DAS_ON)
    SERL_DecOBEN_cfg_S(&p_dadi_full_cfg->cfg_oben, p, p_pos);
#endif
#if (ONCD_W_ENABLE == F_DAS_ON)
    SERL_DecONCD_cfg_S(&p_dadi_full_cfg->cfg_oncd, p, p_pos);
#endif
#if (RLES_W_ENABLE == F_DAS_ON)
    SERL_DecRLES_cfg_S(&p_dadi_full_cfg->cfg_rles, p, p_pos);
#endif
#if (ROMO_W_ENABLE == F_DAS_ON)
    SERL_DecROMO_cfg_S(&p_dadi_full_cfg->cfg_romo, p, p_pos);
#endif
#if (ROPL_W_ENABLE == F_DAS_ON)
    SERL_DecROPL_cfg_S(&p_dadi_full_cfg->cfg_ropl, p, p_pos);
#endif
#if (SHIL_W_ENABLE == F_DAS_ON)
    SERL_DecSHIL_cfg_S(&p_dadi_full_cfg->cfg_shil, p, p_pos);
#endif
#if (TRAC_W_ENABLE == F_DAS_ON)
    SERL_DecTRAC_cfg_S(&p_dadi_full_cfg->cfg_trac, p, p_pos);
#endif
#if (TRRU_W_ENABLE == F_DAS_ON)
    SERL_DecTRRU_cfg_S(&p_dadi_full_cfg->cfg_trru, p, p_pos);
#endif
#if (VEFO_W_ENABLE == F_DAS_ON)
    SERL_DecVEFO_cfg_S(&p_dadi_full_cfg->cfg_vefo, p, p_pos);
#endif
    SERL_DecCASP_variant_cfg_S(&p_dadi_full_cfg->variant_cfg, p, p_pos);
}
