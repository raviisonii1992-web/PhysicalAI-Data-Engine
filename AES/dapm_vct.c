/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file DAPM_VCT.C
 *
 * Distibuted integration of VCTL into DAPM.
 */

/* %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Thorsten Seifert, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

/******************************************************************************/
/*              Include of common and project definitions header              */
/******************************************************************************/
#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "dassert.h"
#include "tmp_pdf.h"

#ifndef I_DAPM_SDF_H
#  error dapm_sdf.h must be included in tmp_pdf.h
#endif

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "dapm_vct.h"
#include "dapm_tsk.h"
#include "dapm_v_l.h"
#include "dapm_svc.h"
#include "dapm_typ.h"
#include "dapm_cfg.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
#  include "vctm.h"
#  include "vctc_lot.h"
#endif

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
#  include "paco.h"
#endif

#include "errt.h"

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
#  include "rutm.h"
#endif

#include "zpyc.h"
#include "mtli.h"
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#  include "odoc.h"
#endif
#include "capp.h"

#  include "dapm_vct_canfd.h"

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
#  include "dapm_lsm_zpy.h"
#endif
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
/**
 * defines the morphing states for morphing the STRS tables (the ones for forward and backward)
 * into one another.
 */
enum swa_ipo_state_E
{
    SWA_IPO_IDLE = 0,
    SWA_IPO
};

/**
 * defines all data necessary to morph the two wheel angle STRS tables (the ones for forward and backward)
 * into one another.
 */
struct swa_ipo_data_S
{
    u8 curr_ipo_perc;
    enum swa_ipo_state_E state;    /**< the current state of the morphing process. */
    enum CAPP_dr_dir_E old_dr_dir;  /**< holds the driving direction from last cycle as calculated by the system. */
    enum CAPP_dr_dir_E target_dr_dir;
};
#endif

struct loc_dapm_vct_intern_data_S
{
    struct DAPM_state_data_S state_obj;             /**< DAPM subsystem state */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    struct DAPM_vct_output_obj_S output_obj;        /**< the dapm_vct output object */
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    struct swa_ipo_data_S swa_ipo_data; /**< holds the data necessary from morphing one wheel angle table
                                             into the other one depending on the driving direction. */
    si16 cmd_steering_output;                       /**< holds the steering output to be sent. */
#endif
    u8 max_man_velo_10th_kph;

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    struct ODOC_output_S *odom_instance_output;
    const struct ODOC_common_input_S *odom_instance_common_input;
    struct ODOC_vehicle_common_config_S *odom_cfg_inst_veh_common_cfg;
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ODOM_data_S odom_instance;
    struct ODOM_cfg_S odom_cfg_instance;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    struct ODOM_ext_data_S odom_ext_instance;
    struct ODOM_ext_cfg_S odom_ext_cfg_instance;
#endif
#if (F_DAS_ERRT_1 == F_DAS_ON)
    struct DAPM_svc_errt_data_S errt_data;
#endif
    u8 cyc_count_fun_out_vct_in_old;
    u8 cyc_count_vct_delta;

    /** \brief Safety Token, generated by AVP and sent to VCTL
     *  to make sure that the vehicle control commands are related to the path generated by AVP app.
     *  Unit: -, Resolution: 1, Range: [0, 255].
     */
    u8 safety_token;

    /** \brief Active steering mode set by operator */
    bool_T active_steering_mode;

#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
    u16 zpy_path_index_cnt;
#endif
#if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
    u16 zpyc_path_index_cnt;
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    enum DAPM_odom_mode_E ext_or_int_odom;
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    struct VCTC_vel_constr_data_S vel_constr_DistToObjPath;
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    u32 vct_start_timestamp_2us;
#endif
    u32 uls_meas_timestamp_2us;
    bool_T enable_comfort_braking_logic;
    bool_T enable_iso8855_conversion;
};

struct loc_zpy_vct_data_S
{
    u32 vct_runtime;
    u32 vct_calltime;
    u32 vct_odom_timestamp_2us;
    u8 vct_out_fun_in_data_counter;
    u8 fun_out_vct_in_data_counter;
    u32 vct_exec_start_timestamp_2us;
    u32 uls_meas_timestamp_2us;
};
/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/
#define LOC_DTC_MAX 25000
#define LOC_DTC_MIN -10000
/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/** holds the mini DAPMs static data. */
static struct loc_dapm_vct_intern_data_S st_dapm_vct_intern;

static struct loc_zpy_vct_data_S st_zpy_vct_data_old;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
static bool_T InitVctl(const struct DAPM_dapm_cfg_S *dapm_cfg, const struct DAPM_vctm_cfg_S *dapm_vctm_cfg, const struct DAPM_iebm_cfg_S *dapm_iebm_cfg);
static void UpdateVctl(const struct DAPM_vct_input_S *vctl_input);
static si16 HandleLongAccDrivingDirection(si16 acc_mm_per_s2, enum CAPP_dr_dir_E driving_dir);
#endif

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
static void UpdateCmdSteeringOutputFront(const struct DAPM_vct_input_S *dapm_vct_input);
#endif
#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
static void FillVctZpyDataCycle1(struct DAPM_zpy_vct_data_S *p_zpy_vct_data);
static void FillVctZpyDataCycle2(struct DAPM_zpy_vct_data_S *p_zpy_vct_data);
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
static void GenerateVctZpyData2(void);
#endif
void GenerateVctDevId(void);
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * initializes the VCTL-subsystem and all of its submodules out of the external VCTL-configuration space.
 * \param[in] dapm_cfg a pointer to the buffer where the external DAPM configuration parameters are read from.
 * \param[in] dapm_vctm_cfg a pointer to the buffer where the external VCTL configuration parameters are read from.
 */
static bool_T InitVctl(const struct DAPM_dapm_cfg_S *dapm_cfg, const struct DAPM_vctm_cfg_S *dapm_vctm_cfg, const struct DAPM_iebm_cfg_S *dapm_iebm_cfg)
{
    struct VCTM_config_S temp_config_vctm;
    u8 temp_idx;
    bool_T ret_val = TRUE;

# if (F_DAS_ERRT_1 == F_DAS_ON)
    if (DAPM_SvcInitializeErrt(&st_dapm_vct_intern.errt_data,
        (enum ERRT_error_handle_level_E)dapm_cfg->errt_error_level_thresh) == FALSE)
    {
        ret_val = FALSE;
    }
    /* don't continue execution of local function, if DAPM_SvcInitializeErrt returns FALSE - STD_VDR_9847 */
    if (ret_val != FALSE)
# endif
    {
        st_dapm_vct_intern.enable_iso8855_conversion = (bool_T)dapm_vctm_cfg->enable_iso8855_conversion;
        VCTM_GetModuleParameters(&temp_config_vctm);
    /******************************/
    /* 1. longitudinal Config Part*/
    /******************************/

        /**************************/
        /* 1.1 Generic Config Part*/
        /**************************/
        temp_config_vctm.lot_cfg.forecast_time_ms = dapm_cfg->lot_ctrl_forecast_time_ms;
        temp_config_vctm.lot_cfg.dv_ds_1000th = dapm_cfg->v_max_dv_ds_100th * 10;
        temp_config_vctm.lot_cfg.tol_to_stop_mm = dapm_cfg->lot_tol_to_stop_mm;

#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
        for(temp_idx = 0U; temp_idx < (u8)VCTC_NUMBER_OF_MOVE_OFF_ELEMENTS; ++temp_idx)
        {
            temp_config_vctm.lot_cfg.move_off_velocity_mm_s[temp_idx] = dapm_cfg->move_off_velocity_mm_s[temp_idx];
            temp_config_vctm.lot_cfg.move_off_acceleration_mm_s2[temp_idx] = dapm_vctm_cfg->move_off_acceleration_mm_s2[temp_idx];
        }
        temp_config_vctm.lot_cfg.v_target_tol_perc = dapm_cfg->v_target_tol_perc;
#  endif

        /***********************/
        /* 1.2 IEBM Config Part*/
        /***********************/
        temp_config_vctm.lot_cfg.iebm_max_acc_for_pred_brak_mms2 = dapm_iebm_cfg->max_acc_for_pred_brak_mms2;
        temp_config_vctm.lot_cfg.iebm_max_speed_100thkmh = dapm_iebm_cfg->max_speed_100thkmh;
        temp_config_vctm.lot_cfg.iebm_time_for_pred_brake_ms = dapm_iebm_cfg->time_for_pred_brake_ms;
        temp_config_vctm.lot_cfg.iebm_time_for_prefill_ms = dapm_iebm_cfg->time_for_prefill_ms;
        temp_config_vctm.lot_cfg.iebm_time_to_warnbrake_ms  = dapm_iebm_cfg->time_to_warnbrake_ms;

#  if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
        temp_config_vctm.lot_cfg.iebm_min_acc_pedal_ratio_perc = dapm_iebm_cfg->min_acc_pedal_ratio_perc;
        temp_config_vctm.lot_cfg.iebm_min_acc_pedal_vel_ratio_perc_s = dapm_iebm_cfg->min_acc_pedal_vel_ratio_perc_s;
        temp_config_vctm.lot_cfg.iebm_max_dtc_gas_pedal_inhibition = dapm_iebm_cfg->max_dtc_gas_pedal_inhibition;
#  endif

        temp_config_vctm.lot_cfg.iebm_system_latency_ms = dapm_iebm_cfg->system_latency_ms;
        temp_config_vctm.lot_cfg.iebm_target_offset_mm = dapm_iebm_cfg->target_offset_mm;
        temp_config_vctm.lot_cfg.iebm_target_veh_deceleration_mm_s2 = dapm_iebm_cfg->target_veh_deceleration_mm_s2;
        temp_config_vctm.lot_cfg.iebm_ignore_late_braking = (bool_T)dapm_iebm_cfg->ignore_late_braking;
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
        temp_config_vctm.lot_cfg.braking_comfort_abs_a_max_mm_s2 = dapm_iebm_cfg->braking_comfort_abs_a_max_mm_s2;
        temp_config_vctm.lot_cfg.braking_comfort_abs_j_max_mm_s3 = dapm_iebm_cfg->braking_comfort_abs_j_max_mm_s3;
        if ((temp_config_vctm.lot_cfg.braking_comfort_abs_a_max_mm_s2 == 0U) &&
        (temp_config_vctm.lot_cfg.braking_comfort_abs_j_max_mm_s3 == 0U))
        {
          st_dapm_vct_intern.enable_comfort_braking_logic = FALSE;
        }
        else
        {
          st_dapm_vct_intern.enable_comfort_braking_logic = TRUE;
        }
#endif
        for (temp_idx = 0; temp_idx < 8; temp_idx++)
        {
            temp_config_vctm.lot_cfg.iebm_default_braking_table_dist_fwd_mm[temp_idx] =
                dapm_iebm_cfg->braking_table_dist_fwd_mm[temp_idx];
            temp_config_vctm.lot_cfg.iebm_default_braking_table_dist_bwd_mm[temp_idx] =
                dapm_iebm_cfg->braking_table_dist_bwd_mm[temp_idx];
            temp_config_vctm.lot_cfg.iebm_default_brake_table_speed_fwd_100thkmh[temp_idx] =
                dapm_iebm_cfg->brake_table_speed_fwd_100thkmh[temp_idx];
            temp_config_vctm.lot_cfg.iebm_default_brake_table_speed_bwd_100thkmh[temp_idx] =
                dapm_iebm_cfg->brake_table_speed_bwd_100thkmh[temp_idx];

            temp_config_vctm.lot_cfg.iebm_freedrive_braking_table_dist_fwd_mm[temp_idx] =
                dapm_iebm_cfg->freedrive_braking_table_dist_fwd_mm[temp_idx];
            temp_config_vctm.lot_cfg.iebm_freedrive_braking_table_dist_bwd_mm[temp_idx] =
                dapm_iebm_cfg->freedrive_braking_table_dist_bwd_mm[temp_idx];
            temp_config_vctm.lot_cfg.iebm_freedrive_brake_table_speed_fwd_100thkmh[temp_idx] =
                dapm_iebm_cfg->freedrive_brake_table_speed_fwd_100thkmh[temp_idx];
            temp_config_vctm.lot_cfg.iebm_freedrive_brake_table_speed_bwd_100thkmh[temp_idx] =
                dapm_iebm_cfg->freedrive_brake_table_speed_bwd_100thkmh[temp_idx];
        }


        /***********************/
        /* 1.2 VPEX Config Part*/
        /***********************/
#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
        temp_config_vctm.lot_cfg.vpex_a_max_mm_s2 = dapm_vctm_cfg->a_max_mm_s2;
        temp_config_vctm.lot_cfg.vpex_j_max_mm_s3 = dapm_vctm_cfg->vpex_cfg.j_max_mm_s3;
        temp_config_vctm.lot_cfg.vpex_remain_dist_act_distance_mm = dapm_vctm_cfg->vpex_cfg.remain_dist_act_distance_mm;
        temp_config_vctm.lot_cfg.vpex_min_standstill_time_100th_s = dapm_vctm_cfg->vpex_cfg.min_standstill_time_100th_s;
        temp_config_vctm.lot_cfg.vpex_a_hold_veh_mms2 = dapm_vctm_cfg->vpex_cfg.a_hold_veh_mms2;
#  endif

        /***********************/
        /* 1.3 VELC Config Part*/
        /***********************/
#  if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
        temp_config_vctm.lot_cfg.velc_max_pos_dev_mm = dapm_vctm_cfg->velc_cfg.max_pos_dev_mm;
        temp_config_vctm.lot_cfg.velc_max_acc_mm_s2 = dapm_vctm_cfg->velc_cfg.max_acc_mm_s2;
        temp_config_vctm.lot_cfg.velc_max_i_acc_part_mm_s2 = dapm_vctm_cfg->velc_cfg.max_i_acc_part_mm_s2;
        temp_config_vctm.lot_cfg.velc_filter_fac_pos_1000th = dapm_vctm_cfg->velc_cfg.filter_fac_pos_1000th;
        temp_config_vctm.lot_cfg.velc_filter_fac_vel_d_1000th = dapm_vctm_cfg->velc_cfg.filter_fac_vel_d_1000th;
        temp_config_vctm.lot_cfg.velc_vel_ctrl_high_gain_p = dapm_vctm_cfg->velc_cfg.vel_ctrl_high_gain_p;
        temp_config_vctm.lot_cfg.velc_vel_ctrl_low_gain_p = dapm_vctm_cfg->velc_cfg.vel_ctrl_low_gain_p;
        temp_config_vctm.lot_cfg.velc_vel_ctrl_gain_d = dapm_vctm_cfg->velc_cfg.vel_ctrl_gain_d;
        temp_config_vctm.lot_cfg.velc_vel_ctrl_gain_i = dapm_vctm_cfg->velc_cfg.vel_ctrl_gain_i;
        temp_config_vctm.lot_cfg.velc_pos_ctrl_gain_p = dapm_vctm_cfg->velc_cfg.pos_ctrl_gain_p;
        temp_config_vctm.lot_cfg.velc_pos_ffwd_multip_100th = dapm_cfg->pos_acc_ffwd_multip_100th ;
        temp_config_vctm.lot_cfg.velc_neg_ffwd_multip_100th = dapm_cfg->neg_acc_ffwd_multip_100th;
#  endif

        /************************/
        /* 1.4 BRAKE Config Part*/
        /************************/
#  if (F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON)
        temp_config_vctm.lot_cfg.brake.max_abs_dec_em_brk_mm_s2 = dapm_cfg->max_abs_dec_em_brk_mm_s2;
        temp_config_vctm.lot_cfg.brake.decel_abort_brk_mm_s2 = dapm_cfg->decel_abort_mm_s2;
#  endif
    /*************************/
    /* 2. Lateral Config Part*/
    /*************************/

        /**************************/
        /* 2.1 Generic Config Part*/
        /**************************/
        temp_config_vctm.lat_cfg.wheel_base_mm = dapm_cfg->vehicle_cfg.wheel_base_mm;
        temp_config_vctm.lat_cfg.max_front_wheel_ang_u16f = dapm_cfg->vehicle_cfg.max_wheel_angle_front_u16f;
        temp_config_vctm.lat_cfg.max_rear_wheel_ang_u16f = dapm_cfg->vehicle_cfg.max_wheel_angle_rear_u16f;
        temp_config_vctm.lat_cfg.front_forecast_time_ms = dapm_cfg->front_angle_forecast_ms;
        temp_config_vctm.lat_cfg.rear_forecast_time_ms = dapm_cfg->rear_angle_forecast_ms;
        temp_config_vctm.lat_cfg.max_front_wheel_ang_vel_u16f_s  =
                (u16) (((u32)dapm_cfg->vehicle_cfg.fw_ang_velocity_driving * 90) / 100);
        temp_config_vctm.lat_cfg.max_rear_wheel_ang_vel_u16f_s  =
                (u16) (((u32)dapm_cfg->vehicle_cfg.bw_ang_velocity * 90) / 100);
        temp_config_vctm.lat_cfg.max_front_wheel_ang_acc_u16f_s2  =
                (u16) (((u32)dapm_cfg->vehicle_cfg.fw_ang_acceleration_driving * 90) / 100);
        temp_config_vctm.lat_cfg.max_rear_wheel_ang_acc_u16f_s2  =
                (u16) (((u32)dapm_cfg->vehicle_cfg.bw_ang_acceleration * 90) / 100);
        temp_config_vctm.lat_cfg.max_lateral_acc_mm_s2 = dapm_vctm_cfg->max_lateral_acc_mm_s2;
        temp_config_vctm.lat_cfg.max_pos_ctrl_lag_mm = dapm_vctm_cfg->max_pos_ctrl_lag_mm;
        temp_config_vctm.lat_cfg.max_ang_ctrl_lag_u16f = dapm_vctm_cfg->max_ang_ctrl_lag_u16f;
#  if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
        temp_config_vctm.lat_cfg.max_wheel_ang_ctrl_lag_u16f = dapm_cfg->max_wheel_ang_ctrl_lag_u16f;
#  endif
        temp_config_vctm.lat_cfg.standstill_front_wheel_ang_vel_u16f_s =
                (u16)dapm_cfg->vehicle_cfg.fw_ang_velocity_standstill;
        temp_config_vctm.lat_cfg.standstill_front_wheel_ang_acc_u16f_s2 =
                (u16)dapm_cfg->vehicle_cfg.fw_ang_acceleration_standstill;
        temp_config_vctm.lat_cfg.max_wa_diff_for_acc_u16f = dapm_vctm_cfg->max_wa_diff_for_acc_u16f;
        temp_config_vctm.lat_cfg.max_steering_torque_10th_nm = dapm_vctm_cfg->max_steering_torque_10th_nm;
        temp_config_vctm.lat_cfg.debounce_steer_torque_100_ms = dapm_vctm_cfg->debounce_steer_torque_100_ms;
        temp_config_vctm.lat_cfg.max_dist_against_path_mm = ((u16)dapm_cfg->max_dist_against_gear_cm * 10);
        temp_config_vctm.lat_cfg.steering_vel_constr_safety_factor = dapm_vctm_cfg->steering_vel_constr_safety_factor;

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
        for (temp_idx = 0U; temp_idx < VCTC_NUMBER_OF_VELOCITIES; temp_idx++)
        {
            temp_config_vctm.lat_cfg.percentages_of_angular_vel_tbl1[temp_idx] = dapm_vctm_cfg->percentages_of_angular_vel_tbl1[temp_idx];
            temp_config_vctm.lat_cfg.percentages_of_angular_acc_tbl1[temp_idx] = dapm_vctm_cfg->percentages_of_angular_acc_tbl1[temp_idx];
            temp_config_vctm.lat_cfg.percentages_of_angular_vel_tbl2[temp_idx] = dapm_vctm_cfg->percentages_of_angular_vel_tbl2[temp_idx];
            temp_config_vctm.lat_cfg.percentages_of_angular_acc_tbl2[temp_idx] = dapm_vctm_cfg->percentages_of_angular_acc_tbl2[temp_idx];
        }

        for (temp_idx = 0U; temp_idx < 5U; temp_idx++)
        {
            temp_config_vctm.lat_cfg.veh_vel_tbl1_100th_kmh[temp_idx] = dapm_vctm_cfg->paco_cfg.veh_vel_tbl_100th_kmh[temp_idx];
        }

        for (temp_idx = 5U; temp_idx < VCTC_NUMBER_OF_VELOCITIES; temp_idx++)
        {
            temp_config_vctm.lat_cfg.veh_vel_tbl1_100th_kmh[temp_idx] = dapm_vctm_cfg->paco_ext_cfg.veh_vel_tbl_100th_kmh[temp_idx - 5U];
        }
#  endif

        /***********************/
        /* 2.2 PIPO Config Part*/
        /***********************/
#  if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON)
        temp_config_vctm.lat_cfg.pipo_curv2_ipo_width_v1_100th_km = dapm_vctm_cfg->pipo_cfg.curv2_ipo_width_v1_100th_km;
        temp_config_vctm.lat_cfg.pipo_curv2_ipo_width_v2_100th_km = dapm_vctm_cfg->pipo_cfg.curv2_ipo_width_v2_100th_km;
        temp_config_vctm.lat_cfg.pipo_curv2_ipo_width_b1_mm =
            (si16)((u16)dapm_vctm_cfg->pipo_cfg.curv2_ipo_width_b1_cm * 10);
        temp_config_vctm.lat_cfg.pipo_curv2_ipo_width_b2_mm =
            (si16)((u16)dapm_vctm_cfg->pipo_cfg.curv2_ipo_width_b2_cm * 10);
#  endif

        /***********************/
        /* 2.3 PACO Config Part*/
        /***********************/
#  if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
        for (temp_idx = 0U; (temp_idx < PACO_NUMBER_OF_VELOCITIES) && (temp_idx < 5U); temp_idx++)
        {
            temp_config_vctm.lat_cfg.paco_pole_tbl1[temp_idx] = (si16)dapm_vctm_cfg->paco_cfg.pole_tbl[temp_idx] * 10;
            temp_config_vctm.lat_cfg.paco_veh_vel_tbl2_100th_kmh[temp_idx] = dapm_vctm_cfg->paco_cfg.veh_vel_tbl_100th_kmh_bda[temp_idx];
            temp_config_vctm.lat_cfg.paco_pole_tbl2[temp_idx] = (si16)dapm_vctm_cfg->paco_cfg.pole_tbl_bda[temp_idx] * 10;
        }

        for (temp_idx = 5U; temp_idx < PACO_NUMBER_OF_VELOCITIES; temp_idx++)
        {
            temp_config_vctm.lat_cfg.paco_pole_tbl1[temp_idx] = dapm_vctm_cfg->paco_ext_cfg.pole_tbl[temp_idx - 5U];
            temp_config_vctm.lat_cfg.paco_veh_vel_tbl2_100th_kmh[temp_idx] = dapm_vctm_cfg->paco_ext_cfg.veh_vel_tbl_100th_kmh_bda[temp_idx - 5U];
            temp_config_vctm.lat_cfg.paco_pole_tbl2[temp_idx] = dapm_vctm_cfg->paco_ext_cfg.pole_tbl_bda[temp_idx - 5U];
        }

        /***********************/
        /* 2.4 STRF Config Part*/
        /***********************/
        temp_config_vctm.lat_cfg.strf_gain_p_1024th_s = dapm_vctm_cfg->strf_cfg.gain_p_1024th_s;
        temp_config_vctm.lat_cfg.strf_time_to_reach_target_ms = dapm_vctm_cfg->strf_cfg.time_to_reach_target_ms;
        temp_config_vctm.lat_cfg.strf_overshoot_wheel_ang_u16f = dapm_vctm_cfg->strf_cfg.overshoot_wheel_ang_u16f;
        temp_config_vctm.lat_cfg.strf_tol_tgt_wheel_ang_u16f = dapm_vctm_cfg->strf_cfg.tol_tgt_wheel_ang_u16f;
        temp_config_vctm.lat_cfg.strf_tol_tgt_wheel_ang2_u16f = dapm_vctm_cfg->strf_cfg.tol_tgt_wheel_ang2_u16f;
        temp_config_vctm.lat_cfg.cooperative_steering_gain = dapm_vctm_cfg->strf_cfg.cooperative_steering_gain;

#  endif

        /***********************/
        /* 2.5 TORC Config Part*/
        /***********************/
#  if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
        temp_config_vctm.lat_cfg.torc.gain_p = dapm_vctm_cfg->torc_cfg.gain_p;
        temp_config_vctm.lat_cfg.torc.gain_i = dapm_vctm_cfg->torc_cfg.gain_i;
        temp_config_vctm.lat_cfg.torc.gain_d = dapm_vctm_cfg->torc_cfg.gain_d;
        temp_config_vctm.lat_cfg.torc.forward_gain_acc = dapm_vctm_cfg->torc_cfg.forward_gain_acc;
        temp_config_vctm.lat_cfg.torc.forward_gain_vel = dapm_vctm_cfg->torc_cfg.forward_gain_vel;
        temp_config_vctm.lat_cfg.torc.forward_gain_ang = dapm_vctm_cfg->torc_cfg.forward_gain_ang;
        temp_config_vctm.lat_cfg.torc.limit_torque_output_100th_nm = dapm_vctm_cfg->torc_cfg.limit_torque_output_100th_nm;
        temp_config_vctm.lat_cfg.torc.limit_torque_change_nm_s = dapm_vctm_cfg->torc_cfg.limit_torque_change_nm_s;
        temp_config_vctm.lat_cfg.torc.filt_fac_d_gain_1000th = dapm_vctm_cfg->torc_cfg.filt_fac_d_gain_1000th;
        temp_config_vctm.lat_cfg.torc.filt_fac_forward_acc_1000th = dapm_vctm_cfg->torc_cfg.filt_fac_forward_acc_1000th;
        temp_config_vctm.lat_cfg.torc.filt_fac_forward_vel_1000th = dapm_vctm_cfg->torc_cfg.filt_fac_forward_vel_1000th;
        temp_config_vctm.lat_cfg.torc.torque_scal_fac = dapm_vctm_cfg->torc_cfg.torque_scal_fac;
        temp_config_vctm.lat_cfg.torc.gain_i_standstill = dapm_vctm_cfg->torc_cfg.gain_i_standstill;
        temp_config_vctm.lat_cfg.torc.tol_wa_standstill_perc = dapm_vctm_cfg->torc_cfg.tol_wa_standstill_perc;
        temp_config_vctm.lat_cfg.torc.i_part_standstill_release_dist_mm = dapm_vctm_cfg->torc_cfg.i_part_standstill_release_dist_mm;
        temp_config_vctm.lat_cfg.torc.torque_finish_rate_100th_nm_s = dapm_vctm_cfg->torc_cfg.torque_finish_rate_100th_nm_s;
#  endif

        /***********************/
        /* 2.6 VHAC Config Part*/
        /***********************/
#  if (F_DAS_HITCH_ANGLE_CTRL_1 == F_DAS_ON)
        for (temp_idx = 0; temp_idx < XVHAC_VELOCITY_TABLE; temp_idx++)
        {
            temp_config_vctm.lat_cfg.vhac_vel_table_100th_km_h_u16[temp_idx] =
                    dapm_vctm_cfg->vhac_cfg.vel_table_100th_km_h_u16[temp_idx];

            temp_config_vctm.lat_cfg.vhac_gain_table_ha_1000th[temp_idx] =
                    dapm_vctm_cfg->vhac_cfg.gain_table_1000th[temp_idx];

            temp_config_vctm.lat_cfg.vhac_gain_table_tra_1000th[temp_idx] =
                    dapm_vctm_cfg->vhac_cfg.gain_table_tra_1000th[temp_idx];

            temp_config_vctm.lat_cfg.vhac_rwa_bp_ha_u16f[temp_idx] = dapm_cfg->rws_bp_ha_u16f[temp_idx];
        }

        temp_config_vctm.lat_cfg.vhac_rear_axle_to_rear_mm =
                dapm_cfg->vehicle_cfg.length_mm - dapm_cfg->vehicle_cfg.wheel_base_mm - dapm_cfg->vehicle_cfg.front_axle_to_front_mm;
        temp_config_vctm.lat_cfg.vhac_rws_error_thresh_u16f = dapm_cfg->rws_error_thresh_u16f;
        /* If F_DAS_TRAILER_ASSIST_1 == F_DAS_OFF, VHAC will take the default value via
         * VCTM_GetModuleParameters */
#   if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
        temp_config_vctm.lat_cfg.enable_trailer_rear_axis_steer = dapm_cfg->enable_rear_axis_steering_tang;
#   endif
#  endif

        /***********************/
        /* 2.7 WYPP Config Part*/
        /***********************/
#  if (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
        temp_config_vctm.wypp_cfg.a_max_mm_s2 = dapm_vctm_cfg->a_max_mm_s2;
        for (temp_idx = 0U; temp_idx < (u8)VCTC_NUMBER_OF_MOVE_OFF_ELEMENTS; ++temp_idx)
        {
            temp_config_vctm.wypp_cfg.move_off_acceleration_mm_s2[temp_idx] = dapm_vctm_cfg->move_off_acceleration_mm_s2[temp_idx];
            temp_config_vctm.wypp_cfg.move_off_velocity_mm_s[temp_idx] = dapm_cfg->move_off_velocity_mm_s[temp_idx];
        }
        temp_config_vctm.wypp_cfg.tol_to_stop_mm = temp_config_vctm.lot_cfg.tol_to_stop_mm;
        temp_config_vctm.wypp_cfg.wheelbase_mm = temp_config_vctm.lat_cfg.wheel_base_mm;
        temp_config_vctm.wypp_cfg.max_front_wheel_angle_u16f = temp_config_vctm.lat_cfg.max_front_wheel_ang_u16f;
        temp_config_vctm.wypp_cfg.max_rear_wheel_angle_u16f = temp_config_vctm.lat_cfg.max_rear_wheel_ang_u16f;
        temp_config_vctm.wypp_cfg.max_front_wheel_ang_vel_u16f_s = temp_config_vctm.lat_cfg.max_front_wheel_ang_vel_u16f_s;
        temp_config_vctm.wypp_cfg.standstill_front_wheel_ang_vel_u16f_s = temp_config_vctm.lat_cfg.standstill_front_wheel_ang_vel_u16f_s;
        temp_config_vctm.wypp_cfg.max_rear_wheel_ang_vel_u16f_s = temp_config_vctm.lat_cfg.max_rear_wheel_ang_vel_u16f_s;
        temp_config_vctm.wypp_cfg.max_lateral_acc_mm_s2 = temp_config_vctm.lat_cfg.max_lateral_acc_mm_s2;
        temp_config_vctm.wypp_cfg.max_wa_diff_for_acc_u16f = temp_config_vctm.lat_cfg.max_wa_diff_for_acc_u16f;
        temp_config_vctm.wypp_cfg.dv_ds_1000th = temp_config_vctm.lot_cfg.dv_ds_1000th;
#  endif /* (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) */

    /******************************/
    /* 3. VCTL Generic Config Part*/
    /******************************/
        temp_config_vctm.cycle_time_ms = dapm_cfg->vct_cycle_time;

        VCTM_SetModuleParameters(&temp_config_vctm);
        VCTM_Init();

        ret_val = (bool_T)(VCTM_GetState() == CAPP_STATE_STANDBY);
    }

    return ret_val;
}

/**
 * \brief Converts/Negates longitudinal acceleration w.r.t. driving direction if ISO8855 conversion is enabled.
 * \param[in] acc_mm_per_s2 Input longitudinal acceleration in mm/s^2.
 * \param[in] driving_dir Vehicle driving direction.
 * \return Processed longitudinal acceleration.
 */
static si16 HandleLongAccDrivingDirection(si16 acc_mm_per_s2, enum CAPP_dr_dir_E driving_dir)
{
    si16 ret_acc = acc_mm_per_s2;

    if (st_dapm_vct_intern.enable_iso8855_conversion == TRUE)
    {
        if (driving_dir == CAPP_DD_BACKWARD)
        {
            if (acc_mm_per_s2 < 0)
            {
                ret_acc = MTLI_NegateSatSi16(acc_mm_per_s2);
            }
        }
    }

    return ret_acc;
}

/**
 * fills the VCTM input buffer with results of MOPL / FILA / COLA and depending on the parking state and mode.
 * Also maneuver modes are considered.
 */
static void UpdateVctl(const struct DAPM_vct_input_S *vctl_input)
{
    si16 temp_veh_speed_100th_kmh;
    struct VCTM_input_S temp_input_vctm;
    struct VCTC_lat_ctrl_data_S temp_lat_vctm;
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
    bool_T ramp_down_finished = FALSE;
#endif
    (void) memset(&temp_input_vctm, 0, sizeof(temp_input_vctm));

#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    /* init vehicle position */
    temp_input_vctm.veh_pos32 = st_dapm_vct_intern.odom_instance_output->veh_pos_si32;
    /* Current wheel angle */
    temp_input_vctm.wheel_ang_u16f = st_dapm_vct_intern.odom_instance_output->front_wheel_angle_u16f;
    /* Driving direction */
    temp_input_vctm.driving_direction = st_dapm_vct_intern.odom_instance_output->driving_dir;
    /* Speed input is signed! positive if moving forward / negative if moving backward */
    temp_veh_speed_100th_kmh = (si16) st_dapm_vct_intern.odom_instance_output->veh_speed_100thkph;
    if (temp_input_vctm.driving_direction == CAPP_DD_BACKWARD)
    {
        temp_veh_speed_100th_kmh *= (-1);
    }
    temp_input_vctm.veh_vel_100th_kph = temp_veh_speed_100th_kmh;
    temp_input_vctm.is_slow_standstill = st_dapm_vct_intern.odom_instance_output->slow_standstill;

    temp_input_vctm.veh_acc_mm_per_s2 = HandleLongAccDrivingDirection(
        st_dapm_vct_intern.odom_instance_common_input->accelerations.long_acc.acc_mm_per_s2,
        temp_input_vctm.driving_direction);
    temp_input_vctm.is_veh_acc_valid = st_dapm_vct_intern.odom_instance_common_input->accelerations.long_acc.is_valid;

    temp_input_vctm.rear_wheel_ang_u16f = st_dapm_vct_intern.odom_instance_common_input->rear_axle_angle.angle_si16f;

    /* Current Steering wheel torque */
    temp_input_vctm.steering_moment_10th_nm = st_dapm_vct_intern.odom_instance_common_input->steering_moment.steering_moment_10th_nm;
    temp_input_vctm.gear_lever_position = st_dapm_vct_intern.odom_instance_common_input->gear_lever_pos;
#  endif

    temp_input_vctm.max_vel_10th_kph = st_dapm_vct_intern.max_man_velo_10th_kph;

#  if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
    temp_input_vctm.gas_pedal_curr_ratio_perc = vctl_input->veh_in->gas_pedal_inp.current_gas_pedal_ratio_percent;
    temp_input_vctm.gas_pedal_curr_vel_ratio_perc_s = vctl_input->veh_in->gas_pedal_inp.gas_pedal_vel_si16f_s;
#  endif

    temp_input_vctm.is_lat_ctrl_active = vctl_input->veh_in->is_lat_ctrl_active;
    temp_input_vctm.is_lot_ctrl_active = vctl_input->veh_in->is_lot_ctrl_active;
    temp_input_vctm.is_rear_axle_ctrl_active = vctl_input->veh_in->is_rear_axle_ctrl_active;
    temp_input_vctm.is_odometrie_valid = st_dapm_vct_intern.odom_instance_output->is_reliable;

    temp_input_vctm.use_2nd_steering_mode = st_dapm_vct_intern.active_steering_mode;

    temp_input_vctm.cycle_counter = st_dapm_vct_intern.cyc_count_fun_out_vct_in_old;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if (vctl_input->fun_in->is_data_valid == TRUE)
    {
      VCTM_Update(&vctl_input->fun_in->lat_ctrl_data, &vctl_input->fun_in->lot_ctrl_data, &temp_input_vctm);
    }
#  endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.is_emergency_brake_imminent = p_outdata->p_braking_flags_data->emergency_braking.is_braking_imminent;
    st_dapm_vct_intern.output_obj.is_emergency_brake_requested = p_outdata->p_braking_flags_data->emergency_braking.is_braking_required;
#endif
    st_dapm_vct_intern.output_obj.abort_criterion = p_outdata->p_generic_data->abort_criterion;
/**
 * The following parameter will be overwritten by the lateral controler output
 * when both the lateral controller and waypoint profiler modules are on.
*/
#if (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.stt_reached = p_outdata->p_lateral_data->steer_to_target_reached;
#endif
#  if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.stt_reached = p_outdata->p_lateral_data->strf_data.steer_to_target_target_reached;
#  endif
#if ((F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON) || (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON))
    st_dapm_vct_intern.output_obj.cmd_transmission_dir = p_outdata->p_generic_data->cmd_transmission_dir;
#  endif
#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    st_dapm_vct_intern.vel_constr_DistToObjPath = p_outdata->p_longitudinal_data->vel_obj_based_constr_data;
#  else
    st_dapm_vct_intern.vel_constr_DistToObjPath = vctl_input->fun_in->lot_ctrl_data.vel_constr_data;
#  endif
#endif
#if ((F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON) && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON))
    ramp_down_finished = TORC_GetIsTorqueRampedDownFinished();
    if (ramp_down_finished == TRUE)
    {
        st_dapm_vct_intern.output_obj.is_torque_request_idl = TRUE;
    }
    else
    {
        st_dapm_vct_intern.output_obj.is_torque_request_idl = FALSE;
    }
#endif


}

#  if (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
/**
 * \brief DAPM_GetWaypointProfilerData Fills the waypoint profiler data.
 *
 * Collects the output from the waypoint profiler module, WYPP, which is used as the input for the
 * external controllers.
 */
void DAPM_GetWaypointProfilerData(struct VCTC_waypoint_profile_data_S* p_waypoint_profile_data)
{
    XDAPM_VCT_ERRT(p_waypoint_profile_data != NULL, ERRT_ASSERT);
    VCTM_FillWaypointProfilerData(p_waypoint_profile_data);
}
#  endif /* F_DAS_WAYPOINT_PROFILER_1 */
#endif /*(F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) */

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
/**
 * converts the wheel angle output front to the steering output front format respecting the configured
 * steering wheel offset if odometry SWOF module is enabled.
 */
static void UpdateCmdSteeringOutputFront(const struct DAPM_vct_input_S *dapm_vct_input)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    si16 vctm_cmd_wheel_ang_si16f;

    if (dapm_vct_input->veh_in->is_lat_ctrl_active != FALSE)
    {
        vctm_cmd_wheel_ang_si16f = MTLI_ConvAngU16ToSi16(VCTC_GetCmdWheelAngleFront(p_outdata->p_lateral_data));
        if (st_dapm_vct_intern.swa_ipo_data.state == SWA_IPO_IDLE)
        {
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_FORWARD)
            {
                st_dapm_vct_intern.cmd_steering_output =
                        ODOC_StrConvWheelToSteerAngle(
                                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_fwd),
                                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                                vctm_cmd_wheel_ang_si16f);
            }
            else if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_BACKWARD)
            {
                st_dapm_vct_intern.cmd_steering_output =
                        ODOC_StrConvWheelToSteerAngle(
                                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_bwd),
                                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                                vctm_cmd_wheel_ang_si16f);
            }
            else
#  endif
            {
                XDAPM_VCT_ERRT(FALSE, ERRT_ASSERT);
            }
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            if (st_dapm_vct_intern.swa_ipo_data.old_dr_dir != st_dapm_vct_intern.odom_instance_output->driving_dir)
            {
                /* st_dapm_vct_intern.cmd_steering_output can't be directly taken because of steering jump =>
                 * interpolate and correct in state #SWA_IPO */
                st_dapm_vct_intern.swa_ipo_data.target_dr_dir = st_dapm_vct_intern.odom_instance_output->driving_dir;
                st_dapm_vct_intern.swa_ipo_data.curr_ipo_perc = 0;
                st_dapm_vct_intern.swa_ipo_data.state = SWA_IPO;
            }
#  endif
        }
        if (st_dapm_vct_intern.swa_ipo_data.state == SWA_IPO)
        {
            const struct ODOC_cfg_str_polynome_S *src_poly = NULL;
            const struct ODOC_cfg_str_polynome_S *dst_poly = NULL;
            si16 src_swa;
            si16 dst_swa;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            if (st_dapm_vct_intern.swa_ipo_data.target_dr_dir == CAPP_DD_FORWARD)
            {
                dst_poly = &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_fwd);
                src_poly = &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_bwd);
            }
            else
            {

                dst_poly = &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_bwd);
                src_poly = &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_fwd);
            }
            dst_swa =
                    ODOC_StrConvWheelToSteerAngle(dst_poly,
                            st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                            vctm_cmd_wheel_ang_si16f);
            src_swa =
                    ODOC_StrConvWheelToSteerAngle(src_poly,
                            st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                            vctm_cmd_wheel_ang_si16f);
#  endif
            st_dapm_vct_intern.cmd_steering_output = (((dst_swa - src_swa) *
                    st_dapm_vct_intern.swa_ipo_data.curr_ipo_perc) / 100) + src_swa;

            if (st_dapm_vct_intern.swa_ipo_data.curr_ipo_perc >= 100)
            {
                st_dapm_vct_intern.swa_ipo_data.state = SWA_IPO_IDLE;
            }
            st_dapm_vct_intern.swa_ipo_data.curr_ipo_perc += 5;
        }
    }
    else
    {
        if (st_dapm_vct_intern.swa_ipo_data.curr_ipo_perc > 0)
        {
            (void) memset(&st_dapm_vct_intern.swa_ipo_data, 0, sizeof(st_dapm_vct_intern.swa_ipo_data));
        }
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        st_dapm_vct_intern.cmd_steering_output = st_dapm_vct_intern.odom_instance_common_input->steer_wheel_angle.angle;
#  endif
    }
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_dapm_vct_intern.swa_ipo_data.old_dr_dir = st_dapm_vct_intern.odom_instance_output->driving_dir;
#  endif
}

/**
 * sets the steering mode flag to select the right limit wheel angle velocity and acceleration tables from configuration.
 */
void DAPM_SetSteeringMode(bool_T steering_mode)
{
    st_dapm_vct_intern.active_steering_mode = steering_mode;
}

/**
 * gets the current active steering mode or the configured limit wheel angle velocity and acceleration tables.
 */
bool_T DAPM_GetSteeringMode(void)
{
    return st_dapm_vct_intern.active_steering_mode;
}

#endif

#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
void DAPM_VctGetDapmZpyVctData(struct DAPM_zpy_vct_data_S* zpy_vct_data)
{
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    struct RUTM_result_S temp_runtime;
#  endif

    (void) memset(zpy_vct_data, 0, sizeof(*zpy_vct_data));
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    /* first VCT cycle var_1 */
    if(st_dapm_vct_intern.output_obj.cycle_counter % 2 != 0)
    {
        FillVctZpyDataCycle1(zpy_vct_data);
    }
    /* second VCT cycle var_2*/
    else
    {
        FillVctZpyDataCycle2(zpy_vct_data);
    }
#  endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_GetRuntime(&temp_runtime, XRUTM_VCTM_RUNTIME);
        zpy_vct_data->vctl_runtime = temp_runtime.current;
#  endif
    zpy_vct_data->dapm_vct_state = st_dapm_vct_intern.state_obj;

#  if (F_DAS_ERRT_1 == F_DAS_ON)
    DAPM_SvcFillZpyErrtData(&zpy_vct_data->errt_data, &st_dapm_vct_intern.errt_data.errt_instance_zpy);
#  endif
}

void DAPM_VctGetVctcZpyData(struct VCTC_zpy_data_S* vctc_zpy_data)
{
    VCTM_FillDevIdsAndZpyData(vctc_zpy_data, &st_dapm_vct_intern.zpy_path_index_cnt);
}

static void FillVctZpyDataCycle1(struct DAPM_zpy_vct_data_S *p_zpy_vct_data)
{
    /* Update the data in vct var_1 */
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    struct RUTM_result_S temp_runtime;
    struct RUTM_result_S temp_calltime;
#  endif
    p_zpy_vct_data->uls_meas_timestamp_2us_1 = st_dapm_vct_intern.uls_meas_timestamp_2us;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_zpy_vct_data->vct_odom_timestamp_2us_1 = st_dapm_vct_intern.odom_instance_output->veh_pos_si32.timestamp_2us;
#  endif
    p_zpy_vct_data->fun_out_vct_in_data_counter_1 = st_dapm_vct_intern.cyc_count_fun_out_vct_in_old + 1;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    p_zpy_vct_data->vct_out_fun_in_data_counter_1 = st_dapm_vct_intern.output_obj.cycle_counter;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_DAPM_VCT_RUNTIME);
    p_zpy_vct_data->vct_runtime_1 = temp_runtime.current;
    RUTM_GetCalltime(&temp_calltime, XRUTM_DAPM_VCT_RUNTIME);
    p_zpy_vct_data->vct_calltime_1 = temp_calltime.current;

    p_zpy_vct_data->vct_exec_start_timestamp_2us_1 = st_dapm_vct_intern.vct_start_timestamp_2us;
#  endif

    /* Copy the data in vct from st_zpy_vct_data_old to vct var_2 */
    p_zpy_vct_data->uls_meas_timestamp_2us_2 = st_zpy_vct_data_old.uls_meas_timestamp_2us;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_zpy_vct_data->vct_odom_timestamp_2us_2 = st_zpy_vct_data_old.vct_odom_timestamp_2us;
#  endif
    p_zpy_vct_data->fun_out_vct_in_data_counter_2 = st_zpy_vct_data_old.fun_out_vct_in_data_counter;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    p_zpy_vct_data->vct_out_fun_in_data_counter_2 = st_zpy_vct_data_old.vct_out_fun_in_data_counter;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    p_zpy_vct_data->vct_runtime_2 = st_zpy_vct_data_old.vct_runtime;
    p_zpy_vct_data->vct_calltime_2 = st_zpy_vct_data_old.vct_calltime;
    p_zpy_vct_data->vct_exec_start_timestamp_2us_2 = st_zpy_vct_data_old.vct_exec_start_timestamp_2us;
#  endif

    /* Copy the data in vct to st_zpy_vct_data_old */
    st_zpy_vct_data_old.uls_meas_timestamp_2us = p_zpy_vct_data->uls_meas_timestamp_2us_1;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_zpy_vct_data_old.vct_odom_timestamp_2us = p_zpy_vct_data->vct_odom_timestamp_2us_1;
#  endif
    st_zpy_vct_data_old.fun_out_vct_in_data_counter = p_zpy_vct_data->fun_out_vct_in_data_counter_1;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_zpy_vct_data_old.vct_out_fun_in_data_counter = p_zpy_vct_data->vct_out_fun_in_data_counter_1;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    st_zpy_vct_data_old.vct_runtime = p_zpy_vct_data->vct_runtime_1;
    st_zpy_vct_data_old.vct_calltime = p_zpy_vct_data->vct_calltime_1;
    st_zpy_vct_data_old.vct_exec_start_timestamp_2us = p_zpy_vct_data->vct_exec_start_timestamp_2us_1;
#  endif
}

static void FillVctZpyDataCycle2(struct DAPM_zpy_vct_data_S *p_zpy_vct_data)
{
    /* Update the data in vct var_2 */
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    struct RUTM_result_S temp_runtime;
    struct RUTM_result_S temp_calltime;
#  endif
    p_zpy_vct_data->uls_meas_timestamp_2us_2 = st_dapm_vct_intern.uls_meas_timestamp_2us;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_zpy_vct_data->vct_odom_timestamp_2us_2 = st_dapm_vct_intern.odom_instance_output->veh_pos_si32.timestamp_2us;
#  endif
    p_zpy_vct_data->fun_out_vct_in_data_counter_2 = st_dapm_vct_intern.cyc_count_fun_out_vct_in_old + 1;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    p_zpy_vct_data->vct_out_fun_in_data_counter_2 = st_dapm_vct_intern.output_obj.cycle_counter;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_DAPM_VCT_RUNTIME);
    p_zpy_vct_data->vct_runtime_2 = temp_runtime.current;
    RUTM_GetCalltime(&temp_calltime, XRUTM_DAPM_VCT_RUNTIME);
    p_zpy_vct_data->vct_calltime_2 = temp_calltime.current;

    p_zpy_vct_data->vct_exec_start_timestamp_2us_2 = st_dapm_vct_intern.vct_start_timestamp_2us;
#  endif

    /* Copy the data in vct from st_zpy_vct_data_old to vct var_1 */
    p_zpy_vct_data->uls_meas_timestamp_2us_1 = st_zpy_vct_data_old.uls_meas_timestamp_2us;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_zpy_vct_data->vct_odom_timestamp_2us_1 = st_zpy_vct_data_old.vct_odom_timestamp_2us;
#  endif
    p_zpy_vct_data->fun_out_vct_in_data_counter_1 = st_zpy_vct_data_old.fun_out_vct_in_data_counter;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    p_zpy_vct_data->vct_out_fun_in_data_counter_1 = st_zpy_vct_data_old.vct_out_fun_in_data_counter;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    p_zpy_vct_data->vct_runtime_1 = st_zpy_vct_data_old.vct_runtime;
    p_zpy_vct_data->vct_calltime_1 = st_zpy_vct_data_old.vct_calltime;
    p_zpy_vct_data->vct_exec_start_timestamp_2us_1 = st_zpy_vct_data_old.vct_exec_start_timestamp_2us;
#  endif

    /* Copy the data in vct to st_zpy_vct_data_old */
    st_zpy_vct_data_old.uls_meas_timestamp_2us = p_zpy_vct_data->uls_meas_timestamp_2us_2;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_zpy_vct_data_old.vct_odom_timestamp_2us = p_zpy_vct_data->vct_odom_timestamp_2us_2;
#  endif
    st_zpy_vct_data_old.fun_out_vct_in_data_counter = p_zpy_vct_data->fun_out_vct_in_data_counter_2;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_zpy_vct_data_old.vct_out_fun_in_data_counter = p_zpy_vct_data->vct_out_fun_in_data_counter_2;
#   endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    st_zpy_vct_data_old.vct_runtime = p_zpy_vct_data->vct_runtime_2;
    st_zpy_vct_data_old.vct_calltime = p_zpy_vct_data->vct_calltime_2;
    st_zpy_vct_data_old.vct_exec_start_timestamp_2us = p_zpy_vct_data->vct_exec_start_timestamp_2us_2;
#  endif
}
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
/**
 * ZPY interface that fills IEBM & VCT zpyc data for CANFD and append the data into canfd_vct_buffer
 */
static void GenerateVctZpyData2(void)
{
    struct ZPYC_vctl_data_S vctl_zpyc_data;
    struct ZPYC_iebm_data_S iebm_zpyc_data;
    (void *) memset(&vctl_zpyc_data,0,sizeof(vctl_zpyc_data));
    VCTM_FillZpyData2(&vctl_zpyc_data, &iebm_zpyc_data, &st_dapm_vct_intern.zpyc_path_index_cnt);
    DAPM_CanfdAddIebmData(&iebm_zpyc_data);
    DAPM_CanfdAddVctlData(&vctl_zpyc_data);
}
#endif

void GenerateVctDevId(void)
{
    struct ZPYC_vct_devids_S devid;
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    enum CAPP_dr_dir_E out_used_direction;
    si16 steering_output;

    memset(&devid,0,sizeof(devid));
#if ((F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON))
    devid.cmd_gear_dir = DAPM_GetCmdTransmissionDir();
#endif
    if(IEBM_IsEmergencyBrakeInhibited())
    {
        devid.emergency_brake_state = 0;
    }
    else if (IEBM_IsEmergencyBrakeImminent())
    {
        devid.emergency_brake_state = 2;
    }
    else if (IEBM_IsEmergencyBrakeRequired())
    {
        devid.emergency_brake_state = 3;
    }
    else
    {
        devid.emergency_brake_state = 1;
    }
    devid.time_delay_2ms = 0;
    devid.compensated_dtc_2cm = DAPM_GetDistToCollision(&out_used_direction)/20;
#if ((F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON))
    devid.cmd_front_wheel_angle_10thdeg = (si32)(DAPM_GetCmdSteeringOutputFront()*10)/182;
#endif
#if ((F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON))
    DAPM_GetCmdSteeringOutputRear(&steering_output);
    devid.cmd_rear_wheel_angle_10thdeg = (si32)((steering_output)*10)/182;
#endif
#if ((F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON) || (F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON))
    devid.frenet_frame_x_cm = p_outdata->p_lateral_data->ipo_data.frenet_frame.frame.p.x/10;
    devid.frenet_frame_y_cm = p_outdata->p_lateral_data->ipo_data.frenet_frame.frame.p.y/10;
    devid.seg_wheel_angle_10thdeg = (si32)(MTLI_ConvAngU16ToSi16Inl(p_outdata->p_lateral_data->ipo_data.seg_wheel_ang_u16f)*10)/182;
#endif
    devid.orientation_control_lag_10thdeg = (si32)(p_outdata->p_lateral_data->current_orientation_control_lag*10)/182;
    devid.position_control_lag_cm = p_outdata->p_lateral_data->current_position_control_lag/10;
    devid.target_wheel_angle_10thdeg = (si32)((p_outdata->p_lateral_data->diff_to_target_wa +
            MTLI_ConvAngU16ToSi16(st_dapm_vct_intern.odom_instance_output->front_wheel_angle_u16f))*10)/182;
    DAPM_CanfdSendVctDevIds(&devid);
}
/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 * initializes the module. Has to be called at system startup.
 */
void DAPM_VctInit(void)
{
    (void)memset(&st_dapm_vct_intern, 0, sizeof(struct loc_dapm_vct_intern_data_S));
    (void)memset(&st_zpy_vct_data_old, 0, sizeof(struct loc_zpy_vct_data_S));
    st_dapm_vct_intern.state_obj.error_code = CAPP_ERR_NONE;
    st_dapm_vct_intern.cyc_count_fun_out_vct_in_old = U8_MAX;
    st_dapm_vct_intern.max_man_velo_10th_kph = U8_MAX;

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    VCTM_Reset();
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_VCTM_RUNTIME);
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.is_data_valid = TRUE;
#endif

    /*Init the intern or external odometry output*/
#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
    /*At this point we don't know which odometry we will use, we just init to a valid pointer*/
      st_dapm_vct_intern.odom_instance_output = &(st_dapm_vct_intern.odom_instance.output);
      st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg = &(st_dapm_vct_intern.odom_cfg_instance.veh_cfg.veh_common_cfg);
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
      st_dapm_vct_intern.odom_instance_output = &(st_dapm_vct_intern.odom_ext_instance.output);
      st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg = &(st_dapm_vct_intern.odom_ext_cfg_instance.veh_cfg.veh_common_cfg);
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
      st_dapm_vct_intern.odom_instance_output = &(st_dapm_vct_intern.odom_instance.output);
      st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg = &(st_dapm_vct_intern.odom_cfg_instance.veh_cfg.veh_common_cfg);
#endif
}

/**
 * executes the update of the VCTL subsystem. Has to be called cyclically.
 * \param[in] dapm_vct_input a pointer to a buffer containing the input data necessary to execute an update.
 */
void DAPM_VctUpdate(const struct DAPM_vct_input_S *dapm_vct_input)
{
    XDAPM_VCT_ERRT(dapm_vct_input != NULL, ERRT_ASSERT);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    st_dapm_vct_intern.vct_start_timestamp_2us = XDAPM_GetSystemTime2Us();
#endif

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.ext_or_int_odom == DAPM_OM_EXTERNAL)
    {
        st_dapm_vct_intern.odom_instance_common_input = &dapm_vct_input->odot_ext_in->common_input;
    }
    else
    {
        st_dapm_vct_intern.odom_instance_common_input = &dapm_vct_input->odot_in->common_input;
    }
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    st_dapm_vct_intern.odom_instance_common_input = &dapm_vct_input->odot_ext_in->common_input;
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    st_dapm_vct_intern.odom_instance_common_input = &dapm_vct_input->odot_in->common_input;
#endif

    DAPM_SvcSwitchStatePre(&st_dapm_vct_intern.state_obj, &dapm_vct_input->update_info);
    /*reset safety flags at beginning of the cycle*/
    st_dapm_vct_intern.state_obj.safety_flag = FALSE;

    /* execute module actions according to engaged state */
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    st_dapm_vct_intern.uls_meas_timestamp_2us = dapm_vct_input->fun_in->uls_meas_timestamp_2us;
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    /* SM_DAPM_Block_Communication_Delay (SM_64) */
    if (st_dapm_vct_intern.cyc_count_fun_out_vct_in_old == dapm_vct_input->fun_in->cycle_counter)
    {
        st_dapm_vct_intern.cyc_count_vct_delta++;
    }
    else
    {
        st_dapm_vct_intern.cyc_count_vct_delta = 0;
    }

    if (st_dapm_vct_intern.cyc_count_vct_delta >= 5U)
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }
    st_dapm_vct_intern.cyc_count_fun_out_vct_in_old = dapm_vct_input->fun_in->cycle_counter;
#endif

  /* Save the safety token generated */
  st_dapm_vct_intern.safety_token = dapm_vct_input->fun_in->safety_token;

    /*safety check for inputs*/
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    if (FALSE == DAPM_SvcVehInSafetyCheck(dapm_vct_input->veh_in, &(dapm_vct_input->odot_ext_in->common_input)))
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    if (FALSE == DAPM_SvcVehInSafetyCheck(dapm_vct_input->veh_in, &(dapm_vct_input->odot_in->common_input)))
#else
    /* no check */
#endif
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }

    switch (st_dapm_vct_intern.state_obj.state)
    {
    case DAPM_STATE_OFF:
    case DAPM_STATE_ERROR:
    case DAPM_STATE_STANDBY:
        break;
    case DAPM_STATE_UPDATING:
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_VCTM_RUNTIME);
#endif

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.ext_or_int_odom == 1)
    {
        ODOM_ExtUpdate(&st_dapm_vct_intern.odom_ext_instance, &st_dapm_vct_intern.odom_ext_cfg_instance, dapm_vct_input->odot_ext_in);
    }
    else
    {
        ODOM_Update(&st_dapm_vct_intern.odom_instance, &st_dapm_vct_intern.odom_cfg_instance, dapm_vct_input->odot_in);
    }
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        ODOM_ExtUpdate(&st_dapm_vct_intern.odom_ext_instance, &st_dapm_vct_intern.odom_ext_cfg_instance, dapm_vct_input->odot_ext_in);
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
        ODOM_Update(&st_dapm_vct_intern.odom_instance, &st_dapm_vct_intern.odom_cfg_instance, dapm_vct_input->odot_in);
#endif


#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
        UpdateVctl(dapm_vct_input);
#endif
#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
        UpdateCmdSteeringOutputFront(dapm_vct_input);
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_VCTM_RUNTIME);
#endif
        break;
    case DAPM_STATE_SHUTDOWN:
        DAPM_VctInit();
        break;
    default:
        XDAPM_VCT_ERRT(FALSE, ERRT_ASSERT);
        break;
    }
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    DAPM_SvcSwitchStatePost(&st_dapm_vct_intern.state_obj, VCTM_GetState(), VCTM_GetError(),
                            VCTM_IsSafetyFaultDetected());
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.odom_instance_output == &(st_dapm_vct_intern.odom_instance.output))
    {
        DAPM_SvcSwitchStatePost(&st_dapm_vct_intern.state_obj, st_dapm_vct_intern.odom_instance.state,
                                st_dapm_vct_intern.odom_instance.err_code, FALSE);
    }
    else
    {
        DAPM_SvcSwitchStatePost(&st_dapm_vct_intern.state_obj, st_dapm_vct_intern.odom_ext_instance.state,
                                   st_dapm_vct_intern.odom_ext_instance.err_code, FALSE);
    }

#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    DAPM_SvcSwitchStatePost(&st_dapm_vct_intern.state_obj, st_dapm_vct_intern.odom_instance.state,
                            st_dapm_vct_intern.odom_instance.err_code, FALSE);
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    DAPM_SvcSwitchStatePost(&st_dapm_vct_intern.state_obj, st_dapm_vct_intern.odom_ext_instance.state,
                               st_dapm_vct_intern.odom_ext_instance.err_code, FALSE);
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.is_data_valid = (st_dapm_vct_intern.state_obj.state == DAPM_STATE_UPDATING);
#endif
    GenerateVctDevId();
    /* SM_DAPM_Block_Communication_Delay (SM_64) */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_dapm_vct_intern.output_obj.cycle_counter++;
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.odom_instance_output->sw_fault_detected != FALSE)
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
    }

#endif
    if (DAPM_SvcUpdateSafetyFlag(&st_dapm_vct_intern.state_obj, NULL, 0) != FALSE)
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }
}

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
bool_T DAPM_VctSetCfg(const struct DAPM_vctm_cfg_S *vctl_cfg, const struct DAPM_odom_cfg_S *odot_cfg,
                      const struct DAPM_iebm_cfg_S *iebm_cfg,
                      const struct DAPM_dapm_cfg_S *dapm_cfg)
{
    bool_T ret_val = TRUE;

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    XDAPM_VCT_ERRT(vctl_cfg != NULL, ERRT_ASSERT);
    XDAPM_VCT_ERRT(odot_cfg != NULL, ERRT_ASSERT);
    XDAPM_VCT_ERRT(iebm_cfg != NULL, ERRT_ASSERT);
    XDAPM_VCT_ERRT(dapm_cfg != NULL, ERRT_ASSERT);
#  endif

    /*Init the intern or external odometry output, can be done only during or after DAPM_VctSetCfg*/
#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
        st_dapm_vct_intern.ext_or_int_odom = (enum DAPM_odom_mode_E)dapm_cfg->odom_mode;

    if (st_dapm_vct_intern.ext_or_int_odom == DAPM_OM_EXTERNAL)
    {
        st_dapm_vct_intern.odom_instance_output = &(st_dapm_vct_intern.odom_ext_instance.output);
        st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg = &(st_dapm_vct_intern.odom_ext_cfg_instance.veh_cfg.veh_common_cfg);
    }
    else
    {
        st_dapm_vct_intern.odom_instance_output = &(st_dapm_vct_intern.odom_instance.output);
        st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg = &(st_dapm_vct_intern.odom_cfg_instance.veh_cfg.veh_common_cfg);
    }
#endif

    if (st_dapm_vct_intern.state_obj.state == DAPM_STATE_OFF)
    {

#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
        (void) memset(&(st_dapm_vct_intern.odom_cfg_instance), 0, sizeof(st_dapm_vct_intern.odom_cfg_instance));
        DAPM_SvcFillCommonOdomCfg(&(st_dapm_vct_intern.odom_cfg_instance.veh_cfg.veh_common_cfg),
                &(st_dapm_vct_intern.odom_cfg_instance.cast_cfg.cast_common_cfg), odot_cfg, dapm_cfg);
        DAPM_SvcFillInternalOdomCfg(&st_dapm_vct_intern.odom_cfg_instance, odot_cfg, dapm_cfg);
        ODOM_Init(&st_dapm_vct_intern.odom_instance, &st_dapm_vct_intern.odom_cfg_instance);
        if (st_dapm_vct_intern.odom_instance.state == CAPP_STATE_ERROR)
        {
            ret_val = FALSE;
        }
#  endif

#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        (void) memset(&(st_dapm_vct_intern.odom_ext_cfg_instance), 0, sizeof(st_dapm_vct_intern.odom_ext_cfg_instance));
        DAPM_SvcFillCommonOdomCfg(&(st_dapm_vct_intern.odom_ext_cfg_instance.veh_cfg.veh_common_cfg),
                &(st_dapm_vct_intern.odom_ext_cfg_instance.cast_cfg.cast_common_cfg), odot_cfg, dapm_cfg);
        DAPM_SvcFillExternalOdomCfg(&st_dapm_vct_intern.odom_ext_cfg_instance, odot_cfg);
        ODOM_ExtInit(&st_dapm_vct_intern.odom_ext_instance, &st_dapm_vct_intern.odom_ext_cfg_instance);
        if (st_dapm_vct_intern.odom_ext_instance.state == CAPP_STATE_ERROR)
        {
            ret_val = FALSE;
        }
#  endif

        if (ret_val != FALSE)
        {
            ret_val = InitVctl(dapm_cfg, vctl_cfg, iebm_cfg);
        }
        if (ret_val == FALSE)
        {
            st_dapm_vct_intern.state_obj.error_code = CAPP_ERR_CFG_FAILED;
            st_dapm_vct_intern.state_obj.state = DAPM_STATE_ERROR;
        }
        else
        {
            st_dapm_vct_intern.state_obj.error_code = CAPP_ERR_NONE;
            st_dapm_vct_intern.state_obj.state = DAPM_STATE_STANDBY;
        }
    }
    else
    {
        ret_val = FALSE;
        /* only allow configuration in state DAPM_STATE_OFF!! */
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }
    return ret_val;
}
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * provides access to dapm_vct and VCTLs output object.
 * \param[out] dapm_vct_obj pointer to a pointer-buffer to be filled with the address of the dapm vct output object.
 */
void DAPM_VctGetOutputObjPtrs(const struct DAPM_vct_output_obj_S **dapm_vct_obj)
{
    if (dapm_vct_obj != NULL)
    {
        *dapm_vct_obj = &st_dapm_vct_intern.output_obj;
    }
    else
    {
        /* NULL is an invalid pointer address */
        XDAPM_VCT_ERRT(FALSE, ERRT_ASSERT);
    }
}
#endif

const struct DAPM_state_data_S *DAPM_VctGetStateData(void)
{
    return &st_dapm_vct_intern.state_obj;
}

#if (F_DAS_ERRT_1 == F_DAS_ON)
void DAPM_VctErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8 *p_filename, const u16 line)
{
    ERRT_Trigger(&st_dapm_vct_intern.errt_data.errt_instance, expr, level, p_filename, line);
#  if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
    ERRT_Trigger(&st_dapm_vct_intern.errt_data.errt_instance_zpy, expr, level, p_filename, line);
#  endif
}
#endif

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
/**
 * returns the commanded steering output for front.
 *
 * The unit is defined by the parameter table #DAPM_dapm_cfg_S::steer_in_out_front_tbl. The system expects steering
 * angles from the bus, does a transformation into wheel angles, does its calculations based on wheel angles and
 * transforms the wheel angles back into steering angles.
 *
 * \return commanded steering output to be sent
 */
si16 DAPM_GetCmdSteeringOutputFront(void)
{
    return st_dapm_vct_intern.cmd_steering_output;
}

/**
 * returns the commanded steering wheel angle rear. To be send to the steering ECU.
 *
 * param[out] p_steering_output Pointer to the target value for the steering system (resolution: u16format).
 *
 * \return \li \c TRUE if the target value (p_steering_output) is valid, \li \c FALSE otherwise.
 */
bool_T DAPM_GetCmdSteeringOutputRear(si16 *p_steering_output)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    bool_T ret_value = TRUE;

    if (p_steering_output == NULL)
    {
        /* pointer has to point to a valid memory location. */
        XDAPM_VCT_ERRT(FALSE, ERRT_ASSERT);
        ret_value = FALSE;
    }
    else
    {
        /* get target wheel angle of the rear wheels */
        *p_steering_output = MTLI_ConvAngU16ToSi16(VCTC_GetCmdWheelAngleRear(p_outdata->p_lateral_data));
    }
    return ret_value;
}
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * returns the commanded transmission direction.
 *
 * \return the requested transmission direction: #CAPP_DD_FORWARD or #CAPP_DD_BACKWARD
 */
enum CAPP_dr_dir_E DAPM_GetCmdTransmissionDir(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_GetCmdTransDirection(p_outdata->p_generic_data);
}
#endif

#if ((F_DAS_LONGI_ACC_CTRL_3 == F_DAS_ON) || (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
/**
 * returns the commanded acceleration.
 *
 * \return the acceleration command value (res.: 1 mm/(s^2)). Range: [-32768..32767]
 */
si16 DAPM_GetCmdAcceleration(void)
{
  si16 cmd_acc;
  const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
if(st_dapm_vct_intern.enable_comfort_braking_logic == TRUE)
{
  if (p_outdata->p_braking_flags_data->emergency_braking.is_braking_required == TRUE)
  {
    cmd_acc = VCTC_GetCmdAcceleration(p_outdata->p_longitudinal_data);
  }
  else if (IEBM_IsComfortBrakeRequired() == TRUE)
  {
    cmd_acc = IEBM_GetComfortBrakeRelativeAccCmd();
  }
  else
  {
    cmd_acc = VCTC_GetCmdAcceleration(p_outdata->p_longitudinal_data);
  }
}
else
{
  cmd_acc = VCTC_GetCmdAcceleration(p_outdata->p_longitudinal_data);
}
  return cmd_acc;
#else
  return VCTC_GetCmdAcceleration(p_outdata->p_longitudinal_data);
#endif
}
#endif


#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
/**
 * returns the commanded steering torque front, is output to EPS.
 *
 * \return the target torque for front steering in [1/100 Nm] resolution
 */
si16 DAPM_GetCmdSteeringTorqueFront(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_GetCmdSteeringTorque(p_outdata->p_lateral_data);
}
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
/**
 * returns the current longitudal control action during active longitudal maneuver.
 * \return the current longitudal control action
 */
enum VCTC_lot_ctrl_action_E DAPM_GetLotCtrlAction(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_GetLotCtrlAction(p_outdata->p_generic_data);
}

/**
 * DAPM_GetDistToHint
 *
 * \param[out] out_used_direction   enumeration for driving direction
 *
 * \return the distance to hint in Mm from VCTL
 */
si16 DAPM_GetDistToHint(enum CAPP_dr_dir_E *out_used_direction)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    si16 temp_dist_to_hint = SI16_MAX;
    XDAPM_VCT_ERRT(out_used_direction != NULL, ERRT_ASSERT);

    VCTC_GetDistToHint(p_outdata->p_generic_data, &temp_dist_to_hint, out_used_direction);

    return temp_dist_to_hint;
}

/**
 * DAPM_GetDistToCollision
 *
 * \param[out] out_used_direction   enumeration for driving direction
 *
 * \return the distance to collision in Mm for comfort braking (from VCTL)
 */
si16 DAPM_GetDistToCollision(enum CAPP_dr_dir_E *out_used_direction)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    si16 temp_dist_to_coll = SI16_MAX;
    XDAPM_VCT_ERRT(out_used_direction != NULL, ERRT_ASSERT);

    VCTC_GetDistToCollision(p_outdata->p_generic_data, &temp_dist_to_coll, out_used_direction);

    /* SM_DAPM_DTC_Valid */
    if (((temp_dist_to_coll < LOC_DTC_MIN) || (temp_dist_to_coll > LOC_DTC_MAX)) && (temp_dist_to_coll != SI16_MAX))
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }

    return temp_dist_to_coll;
}

/**
 * DAPM_GetDistToStop
 *
 * \return the distance to stop in Mm for longitudinal control
 */
si16 DAPM_GetDistToStop(enum CAPP_dr_dir_E *out_used_direction)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    si16 temp_dist_to_stop = SI16_MAX;
    VCTC_GetDistToStop(p_outdata->p_generic_data, &temp_dist_to_stop, out_used_direction);

    /* SM_DAPM_DTC_Valid */
    if (((temp_dist_to_stop < LOC_DTC_MIN) || (temp_dist_to_stop > LOC_DTC_MAX)) && (temp_dist_to_stop != SI16_MAX))
    {
        st_dapm_vct_intern.state_obj.safety_flag = TRUE;
        XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
    }

    return temp_dist_to_stop;
}

/**
 * returns the information steering in standstill is finished
 *
 * \return TRUE if steering in standstill is finished and the vehicle can drive on
 */
bool_T DAPM_IsStandstillSteerFinished(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_IsStandstillSteerFinished(p_outdata->p_generic_data);
}

/**
 * returns the difference of the commanded and current wheel angle in u16_f format as signed value.
 *
 * \return The difference of the required and current wheel angle in u16_f format as signed value
 */
si16 DAPM_GetWheelAngControlLag(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_GetWheelAngControlLag(p_outdata->p_lateral_data);
}

/**
 * provides the difference between the target wheel angle and the odometry wheel angle.
 *
 * Uses VCTM_GetDiffToTargetWA to calculate the return value.
 *
 * \return difference between the target wheel angle and the odometry in u16format (as signed value).
 */
si16 DAPM_GetDiffToTargetWA(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_GetDiffToTargetWA(p_outdata->p_lateral_data);
}

/**
 * provide the velocity constraints dependent on path
 *
 * \param[out]   p_vel_constr_path pointer to velocity constraints array with size
    VCTC_MAX_VEL_CONSTR
 *
 *
 * \return number of velocity constraints.
 */
u8 DAPM_GetVelConstrPath(struct VCTC_vel_constr_data_S *p_vel_constr_path)
{
    u8 ret_val = 0;
    u8 const_index;
    const struct VCTC_vel_constr_S invalid_vel_constr = VCTC_VEL_CONSTR_INVALID;
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    XDAPM_VCT_ERRT(p_vel_constr_path != NULL, ERRT_ASSERT);
#  if (F_DAS_PARKING_PATH_IPO_1 == F_DAS_ON || F_DAS_WAYPOINT_PATH_IPO_1 == F_DAS_ON)
    VCTC_GetNextPathVelConstraints(p_outdata->p_longitudinal_data,p_vel_constr_path);
    for (const_index =0; const_index < VCTC_MAX_VEL_CONSTR; const_index++)
    {
        if ((p_vel_constr_path->vel_constr[const_index].end_pos_mm == invalid_vel_constr.end_pos_mm)&&
                (p_vel_constr_path->vel_constr[const_index].start_pos_mm == invalid_vel_constr.start_pos_mm)&&
                (p_vel_constr_path->vel_constr[const_index].vel_mm_s == invalid_vel_constr.vel_mm_s))
        {
            ret_val++;
        }
    }
    ret_val = VCTC_MAX_VEL_CONSTR - ret_val;
#  endif
    return ret_val;
}
/**
 * provide the velocity constraints distance dependent on path
 *
 * \param[out]   p_vel_constr_path pointer to velocity constraints array with size
    VCTC_MAX_VEL_CONSTR
 *
 *
 * \return number of velocity constraints.
 */
u8 DAPM_GetVelConstrDistToObjPath(struct VCTC_vel_constr_data_S *p_vel_constr_DistToObjPath)
{
    u8 ret_val = 0;
    u8 const_index;
    const struct VCTC_vel_constr_S invalid_vel_constr = VCTC_VEL_CONSTR_INVALID;
    XDAPM_VCT_ERRT(p_vel_constr_DistToObjPath != NULL, ERRT_ASSERT);

    *p_vel_constr_DistToObjPath = st_dapm_vct_intern.vel_constr_DistToObjPath;

#  if (F_DAS_FOLLW_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)
    for (const_index =0; const_index < VCTC_MAX_VEL_CONSTR; const_index++)
    {
        if ((p_vel_constr_DistToObjPath->vel_constr[const_index].end_pos_mm == invalid_vel_constr.end_pos_mm)&&
                (p_vel_constr_DistToObjPath->vel_constr[const_index].start_pos_mm == invalid_vel_constr.start_pos_mm)&&
                (p_vel_constr_DistToObjPath->vel_constr[const_index].vel_mm_s == invalid_vel_constr.vel_mm_s))
        {
            ret_val++;
        }
    }
    ret_val = VCTC_MAX_VEL_CONSTR - ret_val;
#  endif
    return ret_val;
}

#endif
/**
 * \return
 *  with index selected maximal velocity sample
 *
 * \param   p_vel_max pointer to velocity constraints array with size
    DAPM_MAX_VEL_DATA
 *
 */
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
u8 DAPM_GetVelMaxData(struct VCTC_vmax_data_S * p_vel_max)
{
    u8 ret_val = 0;
    u8 index;
    const struct VCTC_vmax_data_S invalid_vel_max_data = {0,0};
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    XDAPM_VCT_ERRT(p_vel_max != NULL, ERRT_ASSERT);
#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    for (index =0; index < DAPM_MAX_VEL_DATA; index++)
    {
        VCTC_GetVelMaxData(p_outdata->p_longitudinal_data, p_vel_max, index);
        if ((p_vel_max->pos_mm == invalid_vel_max_data.pos_mm)&&
                (p_vel_max->vel_mm_s == invalid_vel_max_data.vel_mm_s))
        {
            ret_val++;
        }
    }
    ret_val = DAPM_MAX_VEL_DATA - ret_val;
#  endif
    return ret_val;
}
/**
 * sets the maximal allowed velocity during longitudinal controlled maneuver.
 *
 * \param[in] max_maneuver_velo_10th_kph maximal allowed velocity in 10th km/h
 */
void DAPM_SetMaxManVelo10thKph(u8 max_maneuver_velo_10th_kph)
{
    st_dapm_vct_intern.max_man_velo_10th_kph = max_maneuver_velo_10th_kph;
}
#endif
/**
 * \return
 * with index selected target velocity sample
 *
 * \param   p_vel_max pointer to velocity constraints array with size
    DAPM_MAX_VEL_DATA
 *
 */
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
u8 DAPM_GetVelTargetData(struct VCTC_vtarget_data_S * p_vel_target)
{
    u8 ret_val = 0;
    u8 index;
    const struct VCTC_vtarget_data_S invalid_vel_tar_data = {0,0,0};
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    XDAPM_VCT_ERRT(p_vel_target != NULL, ERRT_ASSERT);


    for (index =0; index < DAPM_MAX_VEL_DATA; index++)
    {
        VCTC_GetVelTargetData(p_outdata->p_longitudinal_data, p_vel_target, index);
        if ((p_vel_target->pos_mm == invalid_vel_tar_data.pos_mm)&&
                (p_vel_target->vel_mm_s == invalid_vel_tar_data.vel_mm_s)&&
                (p_vel_target->acc_mm_s2 == invalid_vel_tar_data.acc_mm_s2))
        {
            ret_val++;
        }
    }
    ret_val = DAPM_MAX_VEL_DATA - ret_val;


    return ret_val;
}
#endif

#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
bool_T DAPM_IsComfortBrakeRequired(void){
  return IEBM_IsComfortBrakeRequired();
}
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
/**
 * indicates if emergency braking is required. If braking is enabled the information is provided by VCTM.
 *
 * \return \li \c TRUE if emergency braking is required, \li \c FALSE otherwise.
 */
bool_T DAPM_IsEmergencyBrakeRequired(void)
{
    return VCTM_IsEmergencyBrakeRequired();
}

/**
 * indicates if emergency braking is imminent. Use this interface to check if the braking system needs to be prepared
 * for emergency braking. If braking is enabled the information
 * is provided by COLM/IEBM. Otherwise the interface returns FALSE.
 *
 * \return \li \c TRUE if emergency braking is imminent, \li \c FALSE otherwise.
 */
bool_T DAPM_IsEmergencyBrakeImminent(void)
{
    return VCTM_IsEmergencyBrakeImminent();
}

/**
 * indicates if emergency braking is inhibited. If braking is enabled the information is provided by COLM/IEBM.
 * Otherwise the interface returns FALSE.
 *
 * \return \li \c TRUE if emergency braking is inhibited, \li \c FALSE otherwise.
 */
bool_T DAPM_IsEmergencyBrakeInhibited(void)
{
    return VCTM_IsEmergencyBrakeInhibited();
}

bool_T DAPM_IsBrakePrefillRequired(void)
{
       return VCTM_IsBrakePrefillRequired();
}
#endif
/**
 * @brief Set the deceleration value for the braking formula.
 *
 * @param[in] deceleration_mm_s2 The new deceleration value in mm/s^2.
 */
void DAPM_SetBrakingFormulaDeceleration(const u16 deceleration_mm_s2)
{
    VCTM_SetBrakingFormulaDeceleration(deceleration_mm_s2);
}

/**
 * @brief Get the deceleration value used in the braking formula.
 *
 * @return The current deceleration value in mm/s^2.
 */
u16 DAPM_GetBrakingFormulaDeceleration(void)
{
    return VCTM_GetBrakingFormulaDeceleration();
}



#ifdef XDAPM_DBG_ENABLE
si16 DAPM_GetDTCThreshold(void)
{
    return IEBM_GetDTCThreshold();
}
si16 DAPM_GetCurrentAcceleration(void)
{
    return IEBM_GetCurrentAcceleration();
}
#endif
#endif

#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
/**
 * \brief Reconfigure some braking parameters wrapper.
 * \param[in] p_recfg       Pointer to new configuration parameters.
 * \return Returns TRUE in case of valid configuration, FALSE otherwise.
 */
bool_T DAPM_SetReconfigureBraking(const struct VCTC_recfg_braking_S* const p_recfg)
{
    return VCTC_SetReconfigureBraking(p_recfg);
}

/**
 * \brief Get braking reconfigurable parameters wrapper.
 * \return Returns a copy of the reconfigurable parameters values.
 */
struct VCTC_recfg_braking_S DAPM_GetReconfigureBraking(void)
{
    return VCTC_GetReconfigureBraking();
}
#endif

#if (F_DAS_LATERAL_CONTROLLER_2 == F_DAS_ON)
/**
 * indicates if the steering is in the mode steer to target(center) or not.
 *
 * Uses VCTM_IsSteerToTargetActive to calculate the return value.
 *
 * \return \li \c TRUE if steer to target mode is active, \li \c FALSE otherwise.
 */
bool_T DAPM_IsSteerToTargetActive(void)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    return VCTC_IsSteerToTargetActive(p_outdata->p_lateral_data);
}

/**
 * reports a fresh calculated steer-to-target steer time to the application.
 *
 * \param[out] target_steer_time_100ms a pointer to a buffer to be filled with the steer-to-target steer time in units
 *                                      100ms.
 * \return \li \c TRUE if a new steer-to-target steer time was calculated, \li \c FALSE otherwise.
 */
bool_T DAPM_GetTargetSteerTime(u16 *target_steer_time_100ms)
{
    const struct VCTM_output_S* p_outdata = VCTM_GetOutputPtr();
    bool_T ret_val;
    XDAPM_VCT_ERRT(target_steer_time_100ms != NULL, ERRT_ASSERT);
    ret_val = VCTC_GetTargetSteerTime(p_outdata->p_lateral_data, target_steer_time_100ms);

    return ret_val;
}
#endif


#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#  if (F_DPL_DAS_FUN == F_DAS_OFF)
void DAPM_VctGetOdomOutput(struct ODOC_output_S *odom_instance)
{
     *odom_instance = *(st_dapm_vct_intern.odom_instance_output);
}
#  endif

si16 DAPM_ConvSwaToWa(si16 swa)
{
    si16 ret_val;

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_BACKWARD)
    {
        ret_val = ODOC_StrConvSteerToWheelAngle(
                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_bwd),
                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                swa);
    }
    else if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_FORWARD)
    {
        ret_val = ODOC_StrConvSteerToWheelAngle(
                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_fwd),
                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                swa);
    }
    else
#endif
    {
        ret_val = 0;
    }

    return ret_val;
}

si16 DAPM_ConvWaToSwa(si16 wa_si16f)
{
    si16 ret_val;

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_BACKWARD)
    {
        ret_val = ODOC_StrConvWheelToSteerAngle(
                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_bwd),
                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                wa_si16f);
    }
    else if (st_dapm_vct_intern.odom_instance_output->driving_dir == CAPP_DD_FORWARD)
    {
        ret_val = ODOC_StrConvWheelToSteerAngle(
                &(st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swa_fwa_fwd),
                st_dapm_vct_intern.odom_cfg_inst_veh_common_cfg->steer_fwa_conv.swof_si16f,
                wa_si16f);
    }
    else
#endif
    {
        ret_val = 0;
    }

    return ret_val;
}
#endif

u8 DAPM_GetControlOutputToken(void)
{
  return st_dapm_vct_intern.safety_token;
}

#if (F_DAS_PEDAL_MISAPPLICATION_1 == F_DAS_ON)
/**
 * Return whether an engine cut off is needed.
 */
bool_T DAPM_IsAcceleratorPedalInhibitionRequired(void)
{
    return VCTM_IsAcceleratorPedalInhibitionRequired();
}
#endif

/**
 * Return the FUSA status of dapm Vct block.
 *
 * \return \li \c TRUE if Safety fault is detected / Safety is compromised, \li \c FALSE No safety fault / Safety is ok.
 */
bool_T DAPM_VctIsSafetyFaultDetected(void)
{
    return st_dapm_vct_intern.state_obj.safety_flag;
}


#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
void DAPM_VctCollectZipyData(
#  if ((F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON))
        enum DAPM_zipy_mode_E zipy_mode
#  else
        void
#  endif
    )
{
#  if ((F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON))
    switch (zipy_mode)
    {
        case DAPM_ZIPY_1_2:
            DAPM_LsmZpyCollectVctData();
            GenerateVctZpyData2();
            break;
        case DAPM_ZIPY_1:
            DAPM_LsmZpyCollectVctData();
            break;
        case DAPM_ZIPY_2:
            GenerateVctZpyData2();
            break;
        default:
            XDAPM_VCT_ERRT(FALSE, ERRT_HIGH);
            break;
    }
#  else
#    if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON)
    DAPM_LsmZpyCollectVctData();
#    endif
#    if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
    GenerateVctZpyData2();
#    endif
#  endif
}
#endif
