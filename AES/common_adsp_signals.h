/**
*	@file common_adsp_signals.h
*	Shared signals for ADSP FRTs, from SyGLO and SRS
*/
#ifndef I_COMMON_ADSP_SIGNALS_H
#define I_COMMON_ADSP_SIGNALS_H

#include <map>
#include "mtli.h"
#include "mtliinle.h"
#include "mtlifloat.h"
#include "mtli_types.h"
#include "mtlisiconv.h"
#include "mtlipolyfit.h"
#include "mtlifloat_types.h"
#include "mtlipolyfit_types.h"
#ifdef F_DAS_ADSP_PLATFORM_1
    #include "adsm.h"
    #include "objm.h"
#endif
#include "adsp_dbg_signals.h"
#include "adsp_signals.h"
#include "common_adsp_types.h"

/*Common Utils*/
struct DADI_full_cfg_S g_worker_cfg;

#ifdef F_DAS_ADSP_PLATFORM_1
    #define DASTE_EXECUTION_TIME_S            0.04F
    #define DASTE_EXECUTION_TIME_MS           40.0F
    #define DAS_ADDITIONAL_20MS_EXEC_STEP     1
    
#else
    #define DASTE_EXECUTION_TIME_S            0.02F
    #define DASTE_EXECUTION_TIME_MS           20.0F
    #define DAS_ADDITIONAL_20MS_EXEC_STEP     0
#endif
#define G_TO_MPS2                 9.80665F
#define G_100TH_TO_MPS2           (9.80665f / 100.0f)
#define DASTE_TARGET_CAR_WIDTH_MM 1754

/*AL_ACC signals*/
/*ACCF output signals*/
#define O_ACC_STATE getACC_INFO()->acc_state_info
#define O_ACC_ACTIVATED getACCF_GEN_OUTPUT()->acc_state_composite.acc_active
#define O_ACC_FOLLOW getACCF_GEN_OUTPUT()->acc_state_composite.acc_follow
#define O_TARGET_LOST getACC_INFO()->is_lost
#define O_ACC_CONTROL_ACTIVE getACC_STATE_HMI()->acc_control_active
#define O_DRIVER_OVERRIDE getACC_INFO()->driver_accel_pressed
#define O_LIMIT_ACCEL_AUTOREST getACC_INFO()->limit_accel_ext_autorest
#define O_ACCEL_COMMAND_MPS2 (getLONGITUD_CONTROL()->acc_accel_request_cmps2 * MTLI_CM_TO_M_F32)
#define O_ACCEL_COMMAND_RAW_MPS2 (getLONGITUD_CONTROL()->acc_accel_request_raw_cmps2 * MTLI_CM_TO_M_F32)
#define O_SET_SPEED_KPH (getDRV_STATUS()->acc_set_speed_cmps * MTLI_CMPS_TO_KPH_F32)
#define O_JERK_LEVEL getLOCT_INFO()->jerk_level
#define O_ACCEL_REQUEST_REASON getLOCT_INFO()->accel_request_reason
#define O_ACCEL_COMMAND_CMPS2 (getLONGITUD_CONTROL()->acc_accel_request_cmps2)

#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
    /* LOTQ Output Signals */
    #define O_IS_PWT_CTRL_REQ getLOT_TORQUE_CONTROL()->is_pwt_ctrl_req
    #define O_REQ_WHL_PWT_TRQ_NM getLOT_TORQUE_CONTROL()->req_whl_pwt_trq_nm
    #define O_IS_BRK_CTRL_REQ getLOT_TORQUE_CONTROL()->is_brk_ctrl_req
    #define O_REQ_WHL_BRK_TRQ_NM getLOT_TORQUE_CONTROL()->req_whl_brk_trq_nm
    #define O_HOLD_STATUS_REQUEST getLOT_TORQUE_CONTROL()->hold_status_request
    #define O_CREEPING_WHEEL_TORQUE_NM getLOT_TORQUE_CONTROL()->req_whl_creeping_trq_nm
    /* LOTQ input buffer */
    #define I_EST_PWT_WHL_TRQ_NM getLOT_TORQUE_INPUT()->est_pwt_whl_trq_nm
    #define I_BRK_WHL_TRQ_EST_NM getLOT_TORQUE_INPUT()->brk_whl_trq_est_nm
    #define I_MIN_PWT_WHL_TRQ_NM getLOT_TORQUE_INPUT()->min_pwt_whl_trq_nm
    #define I_MAX_PWT_WHL_TRQ_NM getLOT_TORQUE_INPUT()->max_pwt_whl_trq_nm
    #define I_MINIMUM_RELEASE_TORQUE_NM getLOT_TORQUE_INPUT()->min_whl_trq_for_release_nm
    /* RLES Output Signals */
    #define O_COAST_ACCELERATION_MPS2 (getROAD_LOAD_ESTIMATION()->coast_acceleration_mmpss * MTLI_MM_TO_M_F32)
    #define O_ESTIMATED_SLOPE_PCNT (getROAD_ANGLE_ESTIMATION()->estimated_gradient_100thperc * 0.01F)
    #define O_ESTIMATED_VEHICLE_MASS_KG getROAD_LOAD_ESTIMATION()->estimated_vehicle_mass_kg
#endif

/*TRAC output signals*/

#if (F_AD_LONG_CONTROL == F_DAS_ON)
    #define O_RIGHT_LANE_CHANGE_TRGT_DESIRED_DISTANCE_M \
        (getLONG_PLANNING_OUTPUT()->des_dist_right_lane_change_trgt.desired_dist_cm * MTLI_CM_TO_M_F32)
    #define O_LEFT_LANE_CHANGE_TRGT_DESIRED_DISTANCE_M \
        (getLONG_PLANNING_OUTPUT()->des_dist_left_lane_change_trgt.desired_dist_cm * MTLI_CM_TO_M_F32)
    #define O_IS_ACCEL_REQ_FROM_LC_TRGT getLONG_PLANNING_OUTPUT()->is_accel_req_from_lc_trgt
    #define O_IS_LEFT_LC_TARGET_CONSIDERED getLONG_PLANNING_OUTPUT()->is_left_lc_target_considered
    #define O_IS_RIGHT_LC_TARGET_CONSIDERED getLONG_PLANNING_OUTPUT()->is_right_lc_target_considered
    #define O_CONTROL_SPEED_KPH (getLONG_PLANNING_OUTPUT()->goal_speed_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_GOAL_ACCEL_COMMAND_MPS2 getLONG_PLANNING_OUTPUT()->final_goal_accel_mps2
    #define O_PLANNING_STRATEGY getLONG_PLANNING_OUTPUT()->planning_strategy
    #define O_SELECTED_TIMEGAP getLONG_PLANNING_OUTPUT()->selected_timegap
    #define O_DESIRED_DISTANCE_M (getLONG_PLANNING_OUTPUT()->des_dist_primary_trgt.desired_dist_cm * MTLI_CM_TO_M_F32)
    #define O_IS_UNDERTAKE_PREVENTION_ACTIVE getLONG_PLANNING_OUTPUT()->is_undertake_prevention_active
    #define O_IS_BRAKING_NOT_SUFFICIENT getLONG_PLANNING_OUTPUT()->is_braking_not_sufficient
    #define O_PED_DESIRED_DISTANCE_M \  
    (getLONG_PLANNING_OUTPUT()->des_dist_pedestrian_trgt.desired_dist_cm * MTLI_CM_TO_M_F32)
    #define P_ACCEL_STEADY_LIMIT_MPS2                    (g_worker_cfg.cfg_trac.accel_steady_10th_mpss * 0.1F)
    #define O_CNSTR_OBJ_DESIRED_DISTANCE_M \
        (getLONG_PLANNING_OUTPUT()->des_dist_construction_area_trgt.desired_dist_cm * MTLI_CM_TO_M_F32)
    #define O_DESIRED_DISTANCE_CM \
    (getLONG_PLANNING_OUTPUT()->des_dist_primary_trgt.desired_dist_cm)
    #define O_MAX_LAT_ACCEL_MPS2 getLONG_PLANNING_OUTPUT()->max_lat_accel_mps2
#endif /* (F_AD_LONG_CONTROL == F_DAS_ON) */

/*EGOW output signals*/
#define O_HOST_SPEED_KPH (getHOST_STATE_GEN()->velocity_long_mps * MTLI_MPS_TO_KPH_F32)
#define O_HOST_SPEED_MPS (getHOST_STATE_GEN()->velocity_long_mps)
#define O_HOST_SPEED_LAT_MPS getHOST_STATE_GEN()->velocity_lat_mps
#define O_STEER_WHEEL_ANGLE_DDEG getHOST_STATE_GEN()->steer_wheel_angle_ddeg
#define O_STEER_WHEEL_ANGLE_OFFSET_DDEG getHOST_STATE_GEN()->steer_wheel_angle_offset_ddeg
#define O_STEER_WHEEL_ANGLE_VEL_DDEGPS getHOST_STATE_GEN()->steer_wheel_angle_vel_ddegps
#define O_YAW_RATE_DDEGPS (getHOST_STATE_GEN()->yaw_rate_degps * MTLI_DEG_TO_DDEG_F32)
#define O_YAW_RATE_OFFSET_DDEG (getHOST_STATE_GEN()->yaw_rate_degps * MTLI_DEG_TO_DDEG_F32)
#define O_STEER_WHEEL_TORQUE_MNM getHOST_STATE_GEN()->steer_wheel_torque_mnm
#define O_ACCELERATION_LONG_MPS (getHOST_STATE_GEN()->acceleration_long_mmpss * MTLI_MM_TO_M_F32)
#define O_ACCELERATION_LAT_MPS (getHOST_STATE_GEN()->acceleration_lat_mmpss * MTLI_MM_TO_M_F32)
#define O_HANDS_OFF_TIME_S (getHOST_STATE_GEN()->hands_off_time_10th_s * 0.1F)
#define O_DRIVING_DIRECTION getHOST_STATE_GEN()->driving_direction
#define O_HOST_STANDSTILL getHOST_STATE_GEN()->standstill
#define O_STEER_WHEEL_OFFSET_ABNORMAL getHOST_STATE_GEN()->steer_wheel_offset_abnormal
#define O_YAW_RATE_ABNORMAL getHOST_STATE_GEN()->yaw_rate_abnormal
#define O_YAW_RATE_OFFSET_ABNORMAL getHOST_STATE_GEN()->yaw_rate_offset_abnormal
/*HODL*/
#if (HODL_W_ENABLE == F_DAS_ON)
#define P_ENTRY_HOD_TIME_S      (static_cast<f32>(g_worker_cfg.cfg_hodl.low_control_config.low_control_entry_time_ms) * MTLI_MSEC_TO_SEC_F32)
#define P_EXIT_HOD_TIME_S       (static_cast<f32>(g_worker_cfg.cfg_hodl.low_control_config.low_control_exit_time_ms) * MTLI_MSEC_TO_SEC_F32)
#define O_HANDS_OFF_TIME_HODL_S (getHANDS_OFF_INFO()->hands_off_time_10th_s * 0.1F)
#define D_HODL_FRICTION_SOURCE_E  (getHANDS_OFF_INFO()->online_calib_status.friction_source_status)
#define D_CASP_FRICTION_SOURCE_STATUS_E (getHANDS_OFF_INFO()->online_calib_status.friction_source_status)
#define D_IS_ONLINE_HANDS_ON      (getHANDS_OFF_INFO()->online_calib_status.is_online_hands_on)
#define O_FRICTION_CORRECTED_TORQUE_NM  (getHANDS_OFF_INFO()->online_calib_status.corrected_torque)
#define O_FRICTION_CORRECTED_TORQUE_MNM (getHANDS_OFF_INFO()->online_calib_status.corrected_torque * MTLI_M_TO_MM_F32)
#define D_ESTIMATED_OFFSET_NM     getHODL_DBG_DATA().estimated_offset_nm
#define D_ESTIMATED_FRICTION_NM   getHODL_DBG_DATA().estimated_friction_nm
#define D_COVARIANCE_OFFSET       getHODL_DBG_DATA().covariance_offset
#define D_COVARIANCE_FRICTION     getHODL_DBG_DATA().covariance_friction
#define D_FILTERED_TORQUE_NM      getHODL_DBG_DATA().filtered_torque_nm
#define D_FILTERED_TORQUE_MNM     (getHODL_DBG_DATA().filtered_torque_nm * MTLI_M_TO_MM_F32)

#endif

/*HODN*/
#if (HODN_W_ENABLE == F_DAS_ON)
#define O_HANDS_OFF_TIME_NN_10TH_S    (getHANDS_OFF_INFO_NN()->hands_off_time_nn_10th_s)
#define O_HANDS_OFF_TIME_NN_S         (static_cast<f32>(getHANDS_OFF_INFO_NN()->hands_off_time_nn_10th_s) * 0.1F)
#define O_HANDS_OFF_INFO_NN_VALID     (getHANDS_OFF_INFO_NN()->valid)
#define O_HANDS_OFF_INFO_NN_TIMESTAMP (getHANDS_OFF_INFO_NN()->timestamp_us)
#define O_HANDS_OFF_INFO_NN_UPDATE_CNT (getHANDS_OFF_INFO_NN()->update_count)

#define D_HODN_PREDICTION_PROB        (getHODN_DBG_DATA().hod_prediction_prob)
#define D_HODN_SMOOTHED_PROB          (getHODN_DBG_DATA().smoothed_prob)

#define P_HANDS_OFF_DECISION_TIME_NN_MS (g_worker_cfg.cfg_hodn.hands_off_decision_time_ms)
#define P_HANDS_OFF_DECISION_TIME_NN_S  (static_cast<f32>(g_worker_cfg.cfg_hodn.hands_off_decision_time_ms) * MTLI_MSEC_TO_SEC_F32)
#define P_HANDS_ON_DECISION_TIME_NN_MS  (g_worker_cfg.cfg_hodn.hands_on_decision_time_ms)
#define P_HANDS_ON_DECISION_TIME_NN_S   (static_cast<f32>(g_worker_cfg.cfg_hodn.hands_on_decision_time_ms) * MTLI_MSEC_TO_SEC_F32)
#define P_PROB_HANDS_OFF_THR            (static_cast<f32>(g_worker_cfg.cfg_hodn.prob_hands_off_thr_100th) * 0.01F)
#define P_PROB_HANDS_ON_THR             (static_cast<f32>(g_worker_cfg.cfg_hodn.prob_hands_on_thr_100th) * 0.01F)
#define P_HODN_SMOOTHING_WINDOW_CYCLES  (g_worker_cfg.cfg_hodn.smoothing_window_cycles)
#define P_HODN_SKIP_CYCLES              (g_worker_cfg.cfg_hodn.skip_cycles)
#endif
/*ELMO output signals*/
#define O_ACC_LOOKAHEAD_DATA getACC_EGO_MODEL_INFO()->acc_lookahead_data
#define O_ACC_SPEED_LIMIT_LIST_EGO_LANE getACC_EGO_MODEL_INFO()->speed_limit_list_ego_lane

#define O_CURVE_RADIUS_M getCOMMON_LAT_ACT_DATA()->curve_radius_m
#define O_CURVE_RADIUS_ABS_M static_cast<u16>(MTLI_AbsSatSi16Inl(getCOMMON_LAT_ACT_DATA()->curve_radius_m))
#define O_LANE_WIDTH_M (getCOMMON_LAT_ACT_DATA()->stable_lane_width_cm * MTLI_CM_TO_M_F32)
#define O_LANE_WIDTH_CM getCOMMON_LAT_ACT_DATA()->stable_lane_width_cm
#define O_LANE_WIDTH_ACTUAL_CM getCOMMON_LAT_ACT_DATA()->actual_lane_width_cm
#define O_LANE_DEPARTURE_STATUS getCOMMON_LAT_ACT_DATA()->lane_departure_status
#define O_LCS_LANE_INFO getCOMMON_LAT_ACT_DATA()->lcs_lane_info
#define O_EGO_LINE_CROSSING_STATUS getCOMMON_LAT_ACT_DATA()->ego_line_crossing_status

#define O_LCS_ACTIVATION_STATUS getLCS_ACTIVATION_DATA()->activation_status
#define O_LANE_RECOGNITION_STATUS getLCS_ACTIVATION_DATA()->lane_recognition_status
#define O_HEADING_ANGLE_DEG (MTLI_ConvRadTo180Deg(getLCS_ACTIVATION_DATA()->heading_angle_10th_mrad * 0.1 * MTLI_MRAD_TO_RAD_F32))

#if (F_AD_ONCD_INFO == F_DAS_ON)
    /*ONCD output signals*/
    #define O_ONCOMING_VEH_IN_ADJ_LANE_LEFT getONCOMING_VEHICLE_INFO()->oncoming_left_lane.oncoming_veh_in_adjacent_lane
    #define O_ONCOMING_VEHICLE_WILL_COLIDE_LEFT getONCOMING_VEHICLE_INFO()->oncoming_left_lane.oncoming_vehicle_will_colide
    #define O_ONCOMING_VEHICLE_TTC_MS_LEFT getONCOMING_VEHICLE_INFO()->oncoming_left_lane.oncoming_vehicle_ttc_ms
    #define O_ONCOMING_VEHICLE_ID_LEFT getONCOMING_VEHICLE_INFO()->oncoming_left_lane.id_oncoming_veh
    #define O_ONCOMING_VEH_IN_ADJ_LANE_RIGHT getONCOMING_VEHICLE_INFO()->oncoming_right_lane.oncoming_veh_in_adjacent_lane
    #define O_ONCOMING_VEHICLE_WILL_COLID_RIGHT getONCOMING_VEHICLE_INFO()->oncoming_right_lane.oncoming_vehicle_will_colide
    #define O_ONCOMING_VEHICLE_TTC_MS_RIGHT getONCOMING_VEHICLE_INFO()->oncoming_right_lane.oncoming_vehicle_ttc_ms
    /*ESHIL Target Info*/
    #define O_LKA_ESHIL_TARGET_EXISTS getESHIL_TARGET_INFO()->valid
    #define O_LKA_ESHIL_TARGET_ID getESHIL_TARGET_INFO()->id_veh
    #define O_LKA_ESHIL_TARGET_OVERLAP getESHIL_TARGET_INFO()->encroachment_info.host_overlap_perc
    #define O_LKA_ESHIL_HOST_LANE_CLEARANCE getESHIL_TARGET_INFO()->encroachment_info.host_lane_clearance_cm
    #define O_LKA_ESHIL_CLEARANCE_CLASS getESHIL_TARGET_INFO()->encroachment_info.clearance_classification
    #define O_LKA_ESHIL_TTC_100TH_SEC getESHIL_TARGET_INFO()->vehicle_ttc_100th_s
    #define O_LKA_ESHIL_TARGET_CLASSIFICATION getESHIL_TARGET_INFO()->vehicle_classification
#endif

/* ELCH output signals */
#define O_EGO_LANE_CHANGE_STATUS getEGO_LANE_CHANGE()->status

/*ACCF input signals*/
#define I_ACC_INHIBIT_OFF getACCF_GEN_INPUT()->inhibit_flags.inhibit_off
#define I_ACC_INHIBIT_FAILURE getACCF_GEN_INPUT()->inhibit_flags.inhibit_failure
#define I_ACC_INHIBIT_WAITING getACCF_GEN_INPUT()->inhibit_flags.inhibit_waiting
#define I_ACC_INHIBIT_SUSPENDED getACCF_GEN_INPUT()->inhibit_flags.inhibit_suspended
#define I_ACC_INHIBIT_FALLBACK getACCF_GEN_INPUT()->inhibit_flags.inhibit_fallback
#define I_ACC_INHIBIT_SHORT_AUTOREST getACCF_GEN_INPUT()->inhibit_flags.inhibit_short_autorest
#define I_ACC_INHIBIT_EXT_AUTOREST getACCF_GEN_INPUT()->inhibit_flags.inhibit_ext_autorest
#define I_ACC_ALLOW_RTS_W_BRAKE_PEDAL getACCF_GEN_INPUT()->inhibit_flags.allow_rts_w_brake_pedal
#define I_ACC_TRANSITION_FLAGS getACCF_GEN_INPUT()->transition_flags

/*HMI Inputs*/
#define I_DRIVER_ACC_MAIN_ACTIVATION getHMI_INPUT()->acc_input.is_enabled
#define I_SET_SPEED_INCR_BIG_REQ getHMI_INPUT()->acc_input.set_speed_incr_big_req
#define I_SET_SPEED_INCR_SMALL_REQ getHMI_INPUT()->acc_input.set_speed_incr_small_req
#define I_SET_SPEED_DECR_BIG_REQ getHMI_INPUT()->acc_input.set_speed_decr_big_req
#define I_SET_SPEED_DECR_SMALL_REQ getHMI_INPUT()->acc_input.set_speed_decr_small_req
#define I_EXT_SET_SPEED_REQ getHMI_INPUT()->acc_input.ext_set_speed_req
#define I_EXT_SET_SPEED_KPH getHMI_INPUT()->acc_input.ext_set_speed_value
#define I_MAX_SET_SPEED_KPH getHMI_INPUT()->acc_input.max_set_speed
#define I_MIN_SET_SPEED_KPH getHMI_INPUT()->acc_input.min_set_speed
#define I_METER_SPEED_KPH (getHMI_INPUT()->displayed_speed_100th * 0.01F)
#define I_POSSIBLE_FASTER_LANE_SIDE getHMI_INPUT()->acc_input.possible_faster_lane_side
#define I_ACC_INHIBIT_PREBOOST getHMI_INPUT()->acc_input.inhibit_preboost
#define I_ACC_INHIBIT_CURVE_CTRL_NO_PRED getHMI_INPUT()->acc_input.inhibit_curve_ctrl_no_pred
#define I_ACC_INHIBIT_UNDER_TAKE_PREV getHMI_INPUT()->acc_input.inhibit_undertake_prev
#define I_IS_LKA_LANES_ENABLED getHMI_INPUT()->lat_input.lka.is_lanes_enabled
#define I_IS_LKA_VCM_ENABLED getHMI_INPUT()->lat_input.lka.is_vcm_enabled
#define I_LKA_VEH_OVERTAKE_ENABLED getHMI_INPUT()->lat_input.lka.is_veh_overtake_enabled
#define I_LKA_BIKE_OVERTAKE_ENABLED getHMI_INPUT()->lat_input.lka.is_bike_overtake_enabled
#define I_LKA_ROAD_EDGE_ENABLED getHMI_INPUT()->lat_input.lka.is_road_edge_enabled
#define I_IS_ELK_VEH_STAT_ENABLED getHMI_INPUT()->lat_input.lka.is_elk_veh_stat_w_offs_enabled
#define I_IS_SLCA_ACTIVE getHMI_INPUT()->lat_input.alca.is_active
#define I_IS_SLCA_LC_FINISHED getHMI_INPUT()->lat_input.alca.ext_transitions.is_lc_finished
#define I_ACC_OVERRIDE_UNDERTAKE_PREV getHMI_INPUT()->acc_input.override_undertake_prev
// pACC
#define PACC_SPEED_LIMIT_CONFIRM_MODE getHMI_INPUT()->pacc_input.speed_limit_confirm_mode
#define PACC_SPEED_LIMIT_CONFIRMATION_STATUS getHMI_INPUT()->pacc_input.speed_limit_confirmation_status
#define PACC_CONST_SPEED_OFFSET getHMI_INPUT()->pacc_input.const_speed_offset
#define PACC_SPEED_LIM_UNLIMITED getHMI_INPUT()->pacc_input.speed_lim_unlimited
#define PACC_DRIVER_MODE_CURVE getHMI_INPUT()->pacc_input.driver_mode_curve
#define PACC_IS_PRED_CURVE_ENABLED getHMI_INPUT()->pacc_input.is_pred_curve_enabled
#define PACC_IS_PRED_INTERSECTION_ENABLED getHMI_INPUT()->pacc_input.is_pred_intersection_enabled
#define PACC_IS_PRED_HIGHWAY_EXIT_ENABLED getHMI_INPUT()->pacc_input.is_pred_highway_exit_enabled
#define PACC_INHIBIT_NEXT_EVENT getHMI_INPUT()->pacc_input.inhibit_next_event
#define PACC_INHIBIT_CURVE_CTRL_PRED getHMI_INPUT()->pacc_input.inhibit_curve_ctrl_pred

/*Vehicle input signals*/
#define I_DRIVER_SEATBELT_STATUS getVEH_INPUT_SIGNALS()->ext_veh_input_signals.driver_seatbelt_status
#define I_BLINKER_INFO getVEH_INPUT_SIGNALS()->ext_veh_input_signals.blinker_info
#define I_ABS_CONTROL_ACTIVE getVEH_INPUT_SIGNALS()->ext_veh_input_signals.abs_control_active

#define I_PARK_BRAKE_OPERATION_STATUS getVEH_INPUT_SIGNALS()->brake_system_input.park_brake_operation_status
#define I_BRAKE_PEDAL_PRESSED getVEH_INPUT_SIGNALS()->brake_system_input.brake_pedal_pressed
#define I_BRAKE_IN_ERROR getVEH_INPUT_SIGNALS()->brake_in_error
#define I_BRAKE_PEDAL_POS_DPCNT (getVEH_INPUT_SIGNALS()->brake_system_input.brake_pedal_pos_pcnt * 10U)

#define I_ENGINE_SPEED_RPM getVEH_INPUT_SIGNALS()->powertrain_input.engine_speed_rpm
#define I_THROTTLE_POS_DPCNT getVEH_INPUT_SIGNALS()->powertrain_input.throttle_pos_dpcnt
#define I_CLUTCH_PEDAL_PRESSED getVEH_INPUT_SIGNALS()->powertrain_input.clutch_pedal_pressed
#define I_GEAR_POS_CURRENT getVEH_INPUT_SIGNALS()->powertrain_input.gear_pos_current
#define I_GEAR_LEVER_POS getVEH_INPUT_SIGNALS()->powertrain_input.gear_lever_pos
#define I_GEAR_SHIFT_REQUEST getVEH_INPUT_SIGNALS()->powertrain_input.gear_shift_request

#define I_STEER_WHEEL_ANGLE_DDEG getVEH_INPUT_SIGNALS()->steering_sensor_input.steer_wheel_angle_ddeg
#define I_STEER_WHEEL_TORQUE_MNM getVEH_INPUT_SIGNALS()->steering_sensor_input.steer_wheel_torque_mnm
#define I_STEER_WHEEL_VEL_DDEGPS getVEH_INPUT_SIGNALS()->steering_sensor_input.steer_wheel_vel_ddegps
#define I_DRIVER_HANDS_OFF_WHL getVEH_INPUT_SIGNALS()->driver_hands_off_whl

#define I_FRONT_LEFT_WHEEL_VEL_RPM (getVEH_INPUT_SIGNALS()->speed_sensor_input.front_left_wheel_vel_10th_rpm * 0.1F)
#define I_FRONT_RIGHT_WHEEL_VEL_RPM (getVEH_INPUT_SIGNALS()->speed_sensor_input.front_right_wheel_vel_10th_rpm * 0.1F)
#define I_REAR_LEFT_WHEEL_VEL_RPM (getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_left_wheel_vel_10th_rpm * 0.1F)
#define I_REAR_RIGHT_WHEEL_VEL_RPM (getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_right_wheel_vel_10th_rpm * 0.1F)
#define I_VEHICLE_SPEED_CMPS (getVEH_INPUT_SIGNALS()->speed_sensor_input.vehicle_speed_cmps * MTLI_CMPS_TO_KPH_F32)
#define I_FRONT_LEFT_WHEEL_PULSE_COUNT getVEH_INPUT_SIGNALS()->speed_sensor_input.front_left_wheel_pulse_count
#define I_FRONT_RIGHT_WHEEL_PULSE_COUNT getVEH_INPUT_SIGNALS()->speed_sensor_input.front_right_wheel_pulse_count
#define I_REAR_LEFT_WHEEL_PULSE_COUNT getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_left_wheel_pulse_count
#define I_REAR_RIGHT_WHEEL_PULSE_COUNT getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_right_wheel_pulse_count
#define I_FRONT_LEFT_WHL_SPEED_SENS_FAIL getVEH_INPUT_SIGNALS()->speed_sensor_input.front_left_whl_speed_sens_fail
#define I_FRONT_right_WHL_SPEED_SENS_FAIL getVEH_INPUT_SIGNALS()->speed_sensor_input.front_right_whl_speed_sens_fail
#define I_REAR_LEFT_WHL_SPEED_SENS_FAIL getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_left_whl_speed_sens_fail
#define I_REAR_right_WHL_SPEED_SENS_FAIL getVEH_INPUT_SIGNALS()->speed_sensor_input.rear_right_whl_speed_sens_fail

#define I_LAT_ACCEL_MPS2 (getVEH_INPUT_SIGNALS()->gyro_sensor_input.lat_accel_cmps2 * MTLI_CM_TO_M_F32)
#define I_LONGITUD_ACCEL_MPS2 (getVEH_INPUT_SIGNALS()->gyro_sensor_input.longitud_accel_cmps2 * MTLI_CM_TO_M_F32)
#define I_YAW_RATE_DDEGPS (MTLI_ConvRadToDeg(getVEH_INPUT_SIGNALS()->gyro_sensor_input.yaw_rate_mradps * MTLI_MM_TO_M_F32) * MTLI_DEG_TO_DDEG_F32)
#define I_YAW_RATE_SENSOR_IN_ERROR (getVEH_INPUT_SIGNALS()->gyro_sensor_input.yaw_rate_sensor_in_error)

#if (ACCF_W_ENABLE == F_DAS_ON)
    /*ACCF debug data*/
    #define D_PRIMARY_TARGET_STARTED getACCF_DBG_DATA().start_to_follow
#endif

#if (LOTQ_W_ENABLE == F_DAS_ON)
    /*LOTQ debug data*/
    #define D_GRADIENT_TRQ_NM getLOTQ_DBG_DATA().gradient_trq_nm
#endif

#if (TRAC_W_ENABLE == F_DAS_ON)
    /*TRAC debug data*/
    #define D_ACC_TARGET_MODE (static_cast<TRAC_acc_target_mode_E>(getTRAC_DBG_DATA().acc_trg_mode))
    #define D_TRAC_CURVE_CTRL_PRED_ACTIVE (static_cast<u8>(getTRAC_DBG_DATA().curve.active_curve_idx))
    #define D_TRAC_SPEED_CURVE_PREDICTED_KPH (static_cast<f32>(getTRAC_DBG_DATA().curve.curve_speeds_10th_kph[0] * 0.1F))
    #define D_TRAC_MIN_DIST_M (static_cast<f32>(getTRAC_DBG_DATA().veh_plan.min_dist_m))
    #define D_TRAC_CURVE_STATE (static_cast<TRAC_curve_state_E>(getTRAC_DBG_DATA().curve.states[0]))
    #define D_UTP_MODE (getTRAC_DBG_DATA().undertake_prevention.utp_mode)
    #define D_TRG_ACCEL_MPS2 (getTRAC_DBG_DATA().trgt_accel_10th_mpss)
    #define D_IS_UNDER_TAKE_OVERRIDE getTRAC_DBG_DATA().undertake_prevention.is_utp_override
    #define D_PRECONDITION_UNDERTAKE getTRAC_DBG_DATA().undertake_prevention.is_precondition_utp
    #define D_TRAC_PRE_BOOST_STATE getTRAC_DBG_DATA().pre_boost.out_state
    #define D_TRAC_IS_SPEED_LIM_PLN_ACT getTRAC_DBG_DATA().plans_operating_flgs.is_speed_lim_pln_act
    #define D_TRAC_HOST_DRIVING_IN_ROUNDABOUT getTRAC_DBG_DATA().predictive_acc.host_driving_in_roundabout
    #define D_TRAC_CROSSING_TARGET_STATE getTRAC_DBG_DATA().cross_target.state
    #define D_TRAC_HWE_PLAN_STATE               getTRAC_DBG_DATA().predictive_acc.hwe_plan_state
    #define D_TRAC_UNDERTAKE_DESIRED_DISTANCE_M     (MTLI_AbsF32(getTRAC_DBG_DATA().undertake_prevention.desired_dist_cm) * MTLI_CM_TO_M_F32)
    #define D_TRAC_REQUESTED_ACCEL              getTRAC_DBG_DATA().accel_req
#endif

/*LOCT debug data*/
#define D_CONTROL_SPEED_CURVE_MPS (static_cast<f32>(getLOCT_DBG_DATA().cuct_dbg_data.control_speed_curve_mps))

/*LOCT conf data*/
#define P_MRM_ENABLE_FLAG             g_worker_cfg.cfg_loct.sfct_config.enbl_mrm_acc_flg
#define P_MIN_CNTRLJERK_100TH_MPSS    g_worker_cfg.cfg_loct.trfl.min_cntrljerk_100th_mpss
#define P_EGO_V_MIN_CNTRL_JERK_KPH_BP g_worker_cfg.cfg_loct.trfl.ego_v_min_cntrl_jerk_kph_bp

/*TRAC Parameters*/
#define P_TIME_BRAKE_CURVE_AHEAD_STEPS MTLI_ConvCeilF32ToU32(1.5f / DASTE_EXECUTION_TIME_S)
#define P_TIME_ACCEL_CURVE_AHEAD_STEPS MTLI_ConvCeilF32ToU32(1.2f / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_DECEL_CURVE_AHEAD_STEPS MTLI_ConvCeilF32ToU32(1.5f / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_ACCEL_CURVE_AHEAD_STEPS MTLI_ConvCeilF32ToU32(1.5f / DASTE_EXECUTION_TIME_S)
#define T_TIME_BEFORE_START_CURVE_AHEAD_OSHOOT_STEPS MTLI_ConvCeilF32ToU32(2.0f / DASTE_EXECUTION_TIME_S)
#define T_EGO_METER_SPD_OSHOOT_KMPH (0.2f * MTLI_MPS_TO_KPH_F32)
#define P_ENGINE_BRAKE_CMPS2 \
    (-g_worker_cfg.cfg_trac.engine_brake_100th_mpss * 0.01 * 100)  // previously from loct, SyGLO_2969
#define P_PACC_MAX_DECEL_MPS2 \
    (g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.speed_in_dist_cfg.max_abs_decel_10th_mpss * 0.1F)
#define P_ACCEL_ARR_KPH g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.speed_in_dist_cfg.v_arr_for_accel_kph
#define P_MIN_ABS_DECEL_MPS2 \
    (g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.speed_in_dist_cfg.min_abs_decel_arr_10th_mpss[0] * 0.1F)
#define P_PACC_SL_LIMIT_DECEL_DURATION_S (g_worker_cfg.cfg_trac.speed_lim_cfg.pre_decel_time_10th_s * 0.1F)
#define P_HWE_GOAL_SPEED_KPH g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.v_goal_kph
#define P_ROUNDABOUT_GOAL_SPEED_KPH g_worker_cfg.cfg_trac.roundabout_cfg.pred_acc_cfg.v_goal_kph
#define P_GIVEWAY_INTERSECTION_GOAL_SPEED_KPH g_worker_cfg.cfg_trac.giveway_intersect_cfg.pred_acc_cfg.v_goal_kph
#define P_TOLL_BOOTH_GOAL_SPEED_KPH g_worker_cfg.cfg_trac.toll_booth_intersect_cfg.pred_acc_cfg.v_goal_kph
#define P_ROAD_DISTANCE_OFFSET g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.offset_dist
#define P_PACC_T_RISE_HW_EXIT_S \
    (g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_T_FALL_HW_EXIT_S \
    (g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_HWE_PERC_SL_OFFSET_STEP1 g_worker_cfg.cfg_trac.hwe_cfg.speed_offset_perc_step_1
#define P_PACC_DECEL_HWE_STEP1_MPS2 g_worker_cfg.cfg_trac.hwe_cfg.pred_acc_cfg.pre_decel_value_10th_mpss * 0.1F
#define P_PACC_T_RISE_GIVEWAY_INTERSECTION_S \
    (g_worker_cfg.cfg_trac.giveway_intersect_cfg.pred_acc_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_T_FALL_GIVEWAY_INTERSECTION_S \
    (g_worker_cfg.cfg_trac.giveway_intersect_cfg.pred_acc_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_PACC_T_RISE_ROUNDABOUT_S \
    (g_worker_cfg.cfg_trac.roundabout_cfg.pred_acc_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_T_FALL_ROUNDABOUT_S \
    (g_worker_cfg.cfg_trac.roundabout_cfg.pred_acc_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_ACC_ROUNDABOUT_ENTERED_DIST_THR_M g_worker_cfg.cfg_trac.roundabout_cfg.roundabout_entered_dist_thr
#define P_ACC_ALLOW_ROUNDABOUT_RETRIGGER_TIMEOUT_S \
    (g_worker_cfg.cfg_trac.roundabout_cfg.t_retrigger_timeout_10th_s * 0.1F)
#define P_PACC_T_RISE_TOLL_BOOTH_S \
    (g_worker_cfg.cfg_trac.toll_booth_intersect_cfg.pred_acc_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_T_FALL_TOLL_BOOTH_S \
    (g_worker_cfg.cfg_trac.toll_booth_intersect_cfg.pred_acc_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_PACC_T_RISE_SPEED_LIM_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_T_FALL_SPEED_LIM_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_PACC_SL_T_RISE_ACCEL_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_rise_accel_10th_s * 0.1F)
#define P_PACC_SL_T_FALL_ACCEL_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_fall_accel_10th_s * 0.1F)
#define P_PACC_SL_T_RISE_DECEL_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_rise_decel_10th_s * 0.1F)
#define P_PACC_SL_T_FALL_DECEL_S (g_worker_cfg.cfg_trac.speed_lim_cfg.speed_in_dist_cfg.t_fall_decel_10th_s * 0.1F)
#define P_APPLY_DELAY_PB_DURING_SLCA g_worker_cfg.cfg_trac.pre_boost_cfg.apply_delay_pd_during_slca
#define P_ADJ_LANE_PLAN_ENABLE g_worker_cfg.cfg_trac.enable_adj_lne_trgt_planning
#define P_ADJ_LANE_MIN_TTC_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.min_ttc_to_act_10th_s * 0.1F)
#define P_FINAL_ACCEL_ARR_CMPSS (g_worker_cfg.cfg_trac.veh_plan_cfg.final_accel_arr_cmpss)
#define P_NEW_TRG_ACT_DIFF_DIST_M (g_worker_cfg.cfg_trac.veh_plan_cfg.new_trg_act_diff_dist_m)
#define P_SPD_NEW_TRG_ACT_DIFF_DIST (g_worker_cfg.cfg_trac.veh_plan_cfg.spd_new_trg_act_diff_dist)
#define P_T_FALL_ACCEL_NORMAL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_fall_accel_normal_10th_s * 0.1F)
#define P_T_FALL_DECEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_fall_decel_10th_s * 0.1F)
#define P_T_RISE_DECEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_rise_decel_10th_s * 0.1F)
#define P_T_RISE_FINAL_ACCEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_rise_final_accel_10th_s * 0.1F)
#define P_T_FALL_FINAL_ACCEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_fall_final_accel_10th_s * 0.1F)
#define P_T_FALL_INIT_DECEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_fall_init_decel_10th_s * 0.1F)
#define P_TIME_TO_RECOVER_DIST_S (g_worker_cfg.cfg_trac.veh_plan_cfg.time_to_recover_dist_s)
#define P_MIN_V_REL_FAST_CUTIN_KPH (g_worker_cfg.cfg_trac.veh_plan_cfg.min_v_rel_fast_cutin_kph)
#define P_MIN_ALLOWED_ELAST_DIST_M (g_worker_cfg.cfg_trac.veh_plan_cfg.min_allowed_elast_dist_m)
#define P_MAX_V_REL_DIST_RECOV_KPH (g_worker_cfg.cfg_trac.veh_plan_cfg.max_v_rel_dist_recov_kph)
#define P_MIN_V_REL_DIST_RECOV_KPH (g_worker_cfg.cfg_trac.veh_plan_cfg.min_v_rel_dist_recov_kph)
#define P_T_MIN_DECEL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.t_min_decel_10th_s * 0.1F)
#define P_TIMEGAP_CHANGE_ACCEL_CMPSS (g_worker_cfg.cfg_trac.veh_plan_cfg.timegap_change_accel_cmpss)
#define P_MAX_T_STRT_AFTER_STNDSTL_S (g_worker_cfg.cfg_trac.veh_plan_cfg.max_t_strt_after_stndstl_10th_s * 0.1F)
#define P_ADJ_LANE_FINAL_ACCEL_ARR_CMPSS (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.final_accel_arr_cmpss)
#define P_ADJ_LANE_NEW_TRG_ACT_DIFF_DIST_M (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.new_trg_act_diff_dist_m)
#define P_ADJ_LANE_SPD_NEW_TRG_ACT_DIFF_DIST (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.spd_new_trg_act_diff_dist)
#define P_ADJ_LANE_T_FALL_ACCEL_NORMAL_S \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_fall_accel_normal_10th_s * 0.1F)
#define P_ADJ_LANE_T_FALL_DECEL_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_fall_decel_10th_s * 0.1F)
#define P_ADJ_LANE_T_RISE_DECEL_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_rise_decel_10th_s * 0.1F)
#define P_ADJ_LANE_T_RISE_FINAL_ACCEL_S \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_rise_final_accel_10th_s * 0.1F)
#define P_ADJ_LANE_T_FALL_FINAL_ACCEL_S \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_fall_final_accel_10th_s * 0.1F)
#define P_ADJ_LANE_T_FALL_INIT_DECEL_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_fall_init_decel_10th_s * 0.1F)
#define P_ADJ_LANE_TIME_TO_RECOVER_DIST_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.time_to_recover_dist_s)
#define P_ADJ_LANE_MIN_V_REL_FAST_CUTIN_KPH (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.min_v_rel_fast_cutin_kph)
#define P_ADJ_LANE_MIN_ALLOWED_ELAST_DIST_M (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.min_allowed_elast_dist_m)
#define P_ADJ_LANE_MAX_V_REL_DIST_RECOV_KPH (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.max_v_rel_dist_recov_kph)
#define P_ADJ_LANE_MIN_V_REL_DIST_RECOV_KPH (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.min_v_rel_dist_recov_kph)
#define P_ADJ_LANE_T_MIN_DECEL_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.t_min_decel_10th_s * 0.1F)
#define P_ADJ_LANE_TIMEGAP_CHANGE_ACCEL_CMPSS \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.timegap_change_accel_cmpss)
#define P_ADJ_LANE_MAX_T_STRT_AFTER_STNDSTL_S \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.max_t_strt_after_stndstl_10th_s * 0.1F)
#define P_MAX_DECEL_CRUISE_MPS2 -0.7F                                                               // SyGLO_3032
#define P_DECEL_CC_BRAKE_DELTA_SPEED_KPH 15                                                         // SyGLO_3034
#define P_DECEL_CC_BIG_DELTA_SPEED_KPH 5                                                            // SyGLO_3383
#define P_ACCEL_CC_BIG_DELTA_SPEED_KPH 5                                                            // SyGLO_3384
#define P_TIME_ACCEL_CC_S (g_worker_cfg.cfg_trac.set_speed_cfg.t_rise_accel_10th_s * 0.1F)          // SyGLO_3363
#define P_TIME_RELEASE_ACCEL_CC_S (g_worker_cfg.cfg_trac.set_speed_cfg.t_fall_accel_10th_s * 0.1F)  // SyGLO_3364
#define P_JERK_CC_MPS3 (0.05F * G_TO_MPS2)                                                          // SyGLO_2987
#define P_JERK_BRAKE_DDF_MPS3 (-0.255F * G_TO_MPS2)                                                 // SyGLO_2988
#define P_BRK_JERK_INC_MAX_MPS3 (500.0F * MTLI_CM_TO_M_F32)                                         // SyGLO_3422
#define P_FINAL_STOP_BRK_CMPSS \
    (g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.final_stop_brk_cmpss)  // SyGLO_3266
#define P_TIME_FINAL_STOP_BRK_BEFORE_SSTILL_S \
    (g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.final_stop_time_10th_s * 0.1F)   // SyGLO_3061
#define P_MAX_ACCEL_STEADY_MPS2 (0.07 * G_TO_MPS2)                                         // SyGLO_2994
#define P_MIN_ACCEL_STEADY_MPS2 -0.5F                                                      // SyGLO_3022
#define P_MIN_ACCEL_PREBOOST_TIME_S 1.5F                                                   // SyGLO_4064
#define P_FASTER_LANE_BOOST_TIMEOUT_S 1.0F                                                 // SyGLO_4076
#define P_SETSPD_ACC_MIN_KPH 30                                                            // SyGLO_3038
#define P_STOPPING_TIME_MS \
    (g_worker_cfg.cfg_lotq.stopping_time_ms)                                               // SyGLO_3547

/* Stopping mode activation parameters (Sys_17065, Sys_17089) */
#define P_MIN_SPEED_STOPNG_MPS \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_act.min_speed_stopng_10th_mps) * 0.1F) // SyGLO_3430, SyGLO_5124
#define P_MIN_SPEED_STOPNG P_MIN_SPEED_STOPNG_MPS                                          // SyGLO_3430
#define P_MIN_SPEED_STOPNG_KPH (P_MIN_SPEED_STOPNG_MPS * MTLI_MPS_TO_KPH_F32)              // SyGLO_3430

#define P_REL_SPEED_LOW_STOPNG_MPS \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_act.max_rel_speed_act_stopng_10th_mps) * 0.1F) // SyGLO_3433, SyGLO_5132
#define P_REL_SPEED_LOW_STOPNG P_REL_SPEED_LOW_STOPNG_MPS                                  // SyGLO_3433
#define P_REL_SPEED_LOW_STOPNG_KPH (P_REL_SPEED_LOW_STOPNG_MPS * MTLI_MPS_TO_KPH_F32)      // SyGLO_3433

#define P_MAX_TARGET_SPEED_STOPNG_MPS \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_trgt_stop_act.max_trgt_speed_stopng_10th_mps) * 0.1F) // SyGLO_3431, SyGLO_5133
#define P_MAX_TARGET_SPEED_STOPNG P_MAX_TARGET_SPEED_STOPNG_MPS                            // SyGLO_3431
#define P_MAX_TARGET_SPEED_STOPNG_KPH (P_MAX_TARGET_SPEED_STOPNG_MPS * MTLI_MPS_TO_KPH_F32) // SyGLO_3431

#define P_INIT_STOPPING_BRAKE_MPS2 \
    (-static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.inital_deceleration_cmps) * MTLI_CM_TO_M_F32) // SyGLO_3658, SyGLO_5119
#define P_INIT_STOPPING_BRAKE P_INIT_STOPPING_BRAKE_MPS2                                   // SyGLO_3658

#define P_TIME_TO_REACH_MIN_ACC_STOPPING_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_trgt_stop_behavior.t_rise_brake_trgt_10th_s) * 0.1F) // SyGLO_3658, SyGLO_5142
#define P_TIME_TO_REACH_MIN_ACC_STOPPING P_TIME_TO_REACH_MIN_ACC_STOPPING_S                // SyGLO_3658

#define P_TIME_RELEASE_MIN_ACC_STOPPING_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_trgt_stop_behavior.t_fall_brake_trgt_10th_s) * 0.1F) // SyGLO_3075, SyGLO_5140
#define P_TIME_RELEASE_MIN_ACC_STOPPING P_TIME_RELEASE_MIN_ACC_STOPPING_S                  // SyGLO_3075
#define P_TIME_RELEASE_MIN_ACC_STOPPING_CYCLE (P_TIME_RELEASE_MIN_ACC_STOPPING_S / DASTE_EXECUTION_TIME_S)

/* Maximum Target Acceleration to Activate/Deactivate Stopping Mode Table (SyGLO_3432, SyGLO_5126) */
#define P_TRGT_V_FOR_MAX_TRGT_A_10TH_MPS \
    (g_worker_cfg.cfg_trac.stopping_cfg.non_stat_trgt_stop_act.trgt_v_for_max_trgt_a_10th_mps) // SyGLO_3432, SyGLO_5126
#define P_TRGT_MAX_ACCEL_ARR_10TH_MPSS \
    (g_worker_cfg.cfg_trac.stopping_cfg.non_stat_trgt_stop_act.trgt_max_accel_arr_10th_mpss)   // SyGLO_3432, SyGLO_5126
#define P_MAX_TARGET_ACCEL_STOPNG_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_TRGT_V_FOR_MAX_TRGT_A_10TH_MPS[0]) * 0.1F, static_cast<f32>(P_TRGT_MAX_ACCEL_ARR_10TH_MPSS[0]) * 0.1F}, \
    {static_cast<f32>(P_TRGT_V_FOR_MAX_TRGT_A_10TH_MPS[1]) * 0.1F, static_cast<f32>(P_TRGT_MAX_ACCEL_ARR_10TH_MPSS[1]) * 0.1F}, \
    {static_cast<f32>(P_TRGT_V_FOR_MAX_TRGT_A_10TH_MPS[2]) * 0.1F, static_cast<f32>(P_TRGT_MAX_ACCEL_ARR_10TH_MPSS[2]) * 0.1F}, \
    {static_cast<f32>(P_TRGT_V_FOR_MAX_TRGT_A_10TH_MPS[3]) * 0.1F, static_cast<f32>(P_TRGT_MAX_ACCEL_ARR_10TH_MPSS[3]) * 0.1F}  \
})

/* Stopping mode deactivation parameters (Sys_17089, Sys_17065, Sys_17590 TC_01 -> TC_09) */
#define P_REL_SPEED_HIGH_STOPNG_MPS \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.max_rel_speed_stopng_10th_mps) * 0.1F) // SyGLO_3434, SyGLO_5125
#define P_REL_SPEED_HIGH_STOPNG P_REL_SPEED_HIGH_STOPNG_MPS                                // SyGLO_3434
#define P_REL_SPEED_HIGH_STOPNG_KPH (P_REL_SPEED_HIGH_STOPNG_MPS * MTLI_MPS_TO_KPH_F32)    // SyGLO_3434

#define P_TIME_FOR_DIST_CHECK_DEACT_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.t_min_dist_for_trg_accel_10th_s) * 0.1F) // SyGLO_5560
#define P_T_DIST_CHECK_DEACT_MIN_S (P_TIME_FOR_DIST_CHECK_DEACT_S * 0.7F)                 // SyGLO_5560 (-30% margin)
#define P_T_DIST_CHECK_DEACT_MAX_S (P_TIME_FOR_DIST_CHECK_DEACT_S * 1.3F)                 // SyGLO_5560 (+30% margin)
#define P_TIME_FOR_DIST_CHECK_DEACT_CYCLE (P_TIME_FOR_DIST_CHECK_DEACT_S / DASTE_EXECUTION_TIME_S)

#define P_MIN_PREDICT_DIST_STOPPING_M \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.min_d_dist_for_trg_accel_10th_m) * 0.1F) // SyGLO_5559
#define P_MIN_PREDICT_DIST_STOPPING P_MIN_PREDICT_DIST_STOPPING_M

#define P_STOP_MAX_DIST_TRG_SPD_DEACT_M \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.max_dist_deact_stop_on_v_trg_m)) // SyGLO_4020, SyGLO_5134
#define P_STOP_MAX_DIST_TRG_SPD_DEACT P_STOP_MAX_DIST_TRG_SPD_DEACT_M

#define P_STOP_DEACT_TRG_SPD_THRSH_KPH \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.deact_stop_on_v_trg_hyst_kph)) // SyGLO_4021, SyGLO_5135
#define P_STOP_DEACT_TRG_SPD_THRSH_MPS (P_STOP_DEACT_TRG_SPD_THRSH_KPH * MTLI_KPH_TO_MPS_F32)
#define P_STOP_DEACT_TRG_SPD_THRSH P_STOP_DEACT_TRG_SPD_THRSH_MPS

#define P_STOP_T_TRG_SPD_DEACT_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.t_deact_stop_on_v_trg_100th_s) * 0.01F) // SyGLO_4022, SyGLO_5136
#define P_STOP_T_TRG_SPD_DEACT P_STOP_T_TRG_SPD_DEACT_S
#define P_STOP_T_TRG_SPD_DEACT_CYCLE (P_STOP_T_TRG_SPD_DEACT_S / DASTE_EXECUTION_TIME_S)

#define P_MIN_DIST_DEACT_STOP_TIME_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.t_deact_stop_on_dist_10th_s) * 0.1F) // SyGLO_4059, SyGLO_5131
#define P_MIN_DIST_DEACT_STOP_TIME P_MIN_DIST_DEACT_STOP_TIME_S
#define P_MIN_DIST_DEACT_STOP_TIME_CYCLE (P_MIN_DIST_DEACT_STOP_TIME_S / DASTE_EXECUTION_TIME_S)

#define P_TRG_ACCEL_HYST_STOPNG_MPS2 \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.target_accel_hyst_cmpss) * MTLI_CM_TO_M_F32) // SyGLO_3435, SyGLO_5127
#define P_TRG_ACCEL_HYST_STOPNG P_TRG_ACCEL_HYST_STOPNG_MPS2

#define P_STOP_T_TRG_ACCEL_DEACT_S \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.t_deact_stop_on_a_trg_100th_s) * 0.01F) // SyGLO_4409, SyGLO_5128
#define P_STOP_T_TRG_ACCEL_DEACT P_STOP_T_TRG_ACCEL_DEACT_S
#define P_STOP_T_TRG_ACCEL_DEACT_CYCLE (P_STOP_T_TRG_ACCEL_DEACT_S / DASTE_EXECUTION_TIME_S)

#define P_REL_SPEED_DEACT_STOPNG_MPS \
    (static_cast<f32>(g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.min_dv_deact_stop_10th_mps) * 0.1F) // SyGLO_3436, SyGLO_5129
#define P_REL_SPEED_DEACT_STOPNG P_REL_SPEED_DEACT_STOPNG_MPS
#define P_REL_SPEED_DEACT_STOPNG_KPH (P_REL_SPEED_DEACT_STOPNG_MPS * MTLI_MPS_TO_KPH_F32)

#define P_STOP_DEACT_ON_DIST_VEL_KPH \
    (g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.stop_deact_on_dist_vel_kph) // SyGLO_4060, SyGLO_5027
#define P_STOP_DEACT_ON_DIST_M \
    (g_worker_cfg.cfg_trac.stopping_cfg.non_stat_stop_deact.stop_deact_on_dist_m)       // SyGLO_4060, SyGLO_5027, SyGLO_5130

#define P_NEW_TRG_ACT_DIFF_DIST_M \
    (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.gen_cfg.new_trg_act_diff_dist_m)           // SyGLO_3552, SyGLO_5137, SyGLO_5264
#define P_MIN_DIST_FOLLOW_TRG_NEWTRG P_NEW_TRG_ACT_DIFF_DIST_M
#define P_TIME_BRAKE_NEWTRG_S 1.5F                                                         // SyGLO_3531
#define P_TIME_RELEASE_ACCEL_NEWTRG_S 1.2                                                  // SyGLO_3540
#define P_REL_SPD_AFTER_BRK_NEWTRG_MIN_KPH 3                                               // SyGLO_3642
#define P_REL_SPD_AFTER_BRK_NEWTRG_MAX_KPH 7                                               // SyGLO_3641
#define P_RELEASING_TIME_NEWTRG_S 15                                                       // SyGLO_3640
#define P_SETSPD_CHANGE_BIG_KPH g_worker_cfg.cfg_diva.set_speed_cfg.big_incr_size_kph      // SyGLO_3078
#define P_SETSPD_CHANGE_SMALL_KPH g_worker_cfg.cfg_diva.set_speed_cfg.small_incr_size_kph  // SyGLO_3651
#define P_TRG_MAX_INITIAL_RELSPD_STATIC_KPH 80                                             // SyGLO_2938
#define P_JERK_ACCEL_PHASE_COUT_MPS3 0.1F * G_TO_MPS2                                      // SyGLO_2990
#define P_TIME_RELEASE_INITIAL_DECEL_CC_COUT_S 0.8                                         // SyGLO_4056
#define P_MIN_JERK_REL_MPS3 0.08 * G_TO_MPS2                                               // SyGLO_4057
#define P_JERK_STRONG_REL_TO_ENG_BRK_MPS3   (g_worker_cfg.cfg_trac.release_accel_jerk_10th_mpsss * 0.1F) // SyGLO_3533
#define P_TIME_TO_REACH_MIN_ACC_STOPPING_CYCLE (P_TIME_TO_REACH_MIN_ACC_STOPPING_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_ACCEL_NEWTRG_CYCLE (P_TIME_RELEASE_ACCEL_NEWTRG_S / DASTE_EXECUTION_TIME_S)
#define P_RELEASING_TIME_NEWTRG_CYCLE (P_RELEASING_TIME_NEWTRG_S / DASTE_EXECUTION_TIME_S)
#define P_STOPPING_TIME_CYCLE (P_STOPPING_TIME_MS / DASTE_EXECUTION_TIME_MS)
#define P_TIME_ACCEL_CC_CYCLE (P_TIME_ACCEL_CC_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_ACCEL_CC_CYCLE (P_TIME_RELEASE_ACCEL_CC_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_BRAKE_NEWTRG_CYCLE (P_TIME_BRAKE_NEWTRG_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_INITIAL_DECEL_CC_COUT_CYCLE (P_TIME_RELEASE_INITIAL_DECEL_CC_COUT_S / DASTE_EXECUTION_TIME_S)
#define P_MIN_ACCEL_PREBOOST_TIME_CYCLE (P_MIN_ACCEL_PREBOOST_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_FASTER_LANE_BOOST_TIMEOUT_CYCLE (P_FASTER_LANE_BOOST_TIMEOUT_S / DASTE_EXECUTION_TIME_S)
#define P_AVOID_CC_ACCEL_ACTIVE g_worker_cfg.cfg_trac.set_speed_cfg.enable_avoid_cc_accel
#define P_AVOID_CC_ACCEL_MIN_SPEED_KPH g_worker_cfg.cfg_trac.set_speed_cfg.min_v_host_avd_accl_cc_kph
#define P_TIMEOUT_SLOWER_OBJ_AHEAD_S (g_worker_cfg.cfg_trac.set_speed_cfg.avoid_cc_accel_timeout_10th_s * 0.1F)
#define P_AVOID_INCREASE_CC g_worker_cfg.cfg_trac.set_speed_cfg.avoid_cc_accel_incr_flg
#define P_HOST_SPD_FOR_JERK_KPH g_worker_cfg.cfg_trac.set_speed_cfg.host_spd_for_jerk
#define P_JERK_ACCEL_DRV_MODE_1_100TH_GPS g_worker_cfg.cfg_trac.set_speed_cfg.jerk_accel_drv_mode_1_100th_Gps
#define P_NEWTRG_HOST_SPD_FOR_JERK_KPH g_worker_cfg.cfg_trac.veh_plan_cfg.host_speed_for_jerk
#define P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS g_worker_cfg.cfg_trac.veh_plan_cfg.jerk_accel_drv_mode_1_100th_Gps
#define P_JERK_RELEASE_ACCEL_AVOID_CC_ACCEL_MPS3 0.04 * G_TO_MPS2
#define P_TIME_RELEASE_ACCEL_SHIFTUP_MS \
    ((static_cast<f32>(g_worker_cfg.cfg_trac.t_release_shiftup_10th_s) / 10.0) * 1000.0)
#define P_MAX_CONTROLLABLE_ACCEL_FOLLOW_MMPS2 g_worker_cfg.cfg_trac.max_accel_acc_idx1_mmpss
#define P_MAX_SPEED_ARRAY_TABLE_KPH g_worker_cfg.cfg_trac.speed_arr_for_accel_kph
#define P_MINIMUM_HOST_SPEED_ENABLE_UNDER_TAKE_PREV g_worker_cfg.cfg_trac.undertake_prev_cfg.min_ego_speed_act_kph
#define P_MINIMUM_HOST_SPEED_ENABLE_UNDER_TAKE_PREV_OFFSET \
    g_worker_cfg.cfg_trac.undertake_prev_cfg.min_ego_speed_offset_kph
#define P_MINIMUM_TARGET_SPEED_ENABLE_UNDER_TAKE_PREV g_worker_cfg.cfg_trac.undertake_prev_cfg.min_trgt_speed_kph
#define P_MINIMUM_TARGET_SPEED_ENABLE_UNDER_TAKE_PREV_OFFSET \
    g_worker_cfg.cfg_trac.undertake_prev_cfg.min_trgt_speed_offset_kph
#define P_MIN_TTC_ACTIVE_UNDERTAKE_PREV_S (g_worker_cfg.cfg_trac.undertake_prev_cfg.ttc_min_for_act_10th_s * 0.1F)
#define P_AVOID_BRAKE_IF_NOT_ENOUGH g_worker_cfg.cfg_trac.undertake_prev_cfg.avd_utp_if_no_brk_in_time_posbl
#define P_ENABLE_UNDER_TAKE_PREV g_worker_cfg.cfg_trac.enable_undertake_prev
#define P_ELC_PREBOOST_MIN_SPEED g_worker_cfg.cfg_trac.pre_boost_cfg.min_speed_kph
#define P_MARGIN_ACTIVATE_PREBOOST_M (g_worker_cfg.cfg_trac.pre_boost_cfg.min_act_dist_margin_m)
#define P_TIME_RELEASE_MIN_ACC_STATIC_STEP \
    ((g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.t_fall_stat_trgt_10th_s * 0.1F) / DASTE_EXECUTION_TIME_S)
#define P_FINAL_STOP_BRK (-g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.final_stop_brk_cmpss * MTLI_CM_TO_M_F32)
#define P_FINAL_STOP_BRK_MPS2 (MTLI_AbsF32(P_FINAL_STOP_BRK))
#define P_FINAL_STOP_BRK_MAX_MPS2_STOPPING_MODE (P_FINAL_STOP_BRK_MPS2 * 1.4)
#define P_FINAL_STOP_BRK_MIN_MPS2_STOPPING_MODE (P_FINAL_STOP_BRK_MPS2 * 0.6)
#define V_GOAL_KPH_MAX_STOPPING_MODE (P_FINAL_STOP_BRK_MAX_MPS2_STOPPING_MODE * P_TIME_FINAL_STOP_BRK_BEFORE_SSTILL_S) * MTLI_MPS_TO_KPH_F32
#define V_GOAL_KPH_MIN_STOPPING_MODE (P_FINAL_STOP_BRK_MIN_MPS2_STOPPING_MODE * P_TIME_FINAL_STOP_BRK_BEFORE_SSTILL_S) * MTLI_MPS_TO_KPH_F32
#define P_FINAL_STOP_BRK_MAX_MPS2_APPROACH_STATIC (P_FINAL_STOP_BRK_MPS2 * 1.2)
#define P_FINAL_STOP_BRK_MIN_MPS2_APPROACH_STATIC (P_FINAL_STOP_BRK_MPS2 * 0.8)
#define V_GOAL_KPH_MAX_APPROACH_STATIC (P_FINAL_STOP_BRK_MAX_MPS2_APPROACH_STATIC * P_TIME_FINAL_STOP_BRK_BEFORE_SSTILL_S) * MTLI_MPS_TO_KPH_F32
#define V_GOAL_KPH_MIN_APPROACH_STATIC (P_FINAL_STOP_BRK_MIN_MPS2_APPROACH_STATIC * P_TIME_FINAL_STOP_BRK_BEFORE_SSTILL_S) * MTLI_MPS_TO_KPH_F32

#define P_TIME_STRONG_REL_TO_ENGBRK_S (g_worker_cfg.cfg_trac.stopping_cfg.gen_stop_behavior.t_release_to_eng_brk_10th_s * 0.1F)
#define P_TIME_STRONG_REL_TO_ENGBRK_CYCLE (P_TIME_STRONG_REL_TO_ENGBRK_S / DASTE_EXECUTION_TIME_S)
#define P_ENABLE_INIT_OVERRIDE g_worker_cfg.cfg_trac.undertake_prev_cfg.enable_override_logic
#define P_ENABLE_OVERRIDE_AFTER_REACT g_worker_cfg.cfg_trac.undertake_prev_cfg.enable_override_after_react

// pedestrian target
#define T_PED_ERROR_FINAL_STOP_BRK                0.4F
#define O_PED_DESIRED_STOPPING_DISTANCE_M \
    (g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.stop_dist_cm * MTLI_CM_TO_M_F32)
#define P_PED_FINAL_STOP_BRK (-g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.final_stop_brk_cmpss * MTLI_CM_TO_M_F32)
#define P_PED_FINAL_STOP_BRK_MPS2 (MTLI_AbsF32(P_PED_FINAL_STOP_BRK))
#define P_PED_FINAL_STOP_BRK_MAX_MPS2_STOPPING_MODE (P_PED_FINAL_STOP_BRK_MPS2 * 1.4f)
#define P_PED_FINAL_STOP_BRK_MIN_MPS2_STOPPING_MODE (P_PED_FINAL_STOP_BRK_MPS2 * 0.6f)
#define V_PED_GOAL_KPH_MAX_STOPPING_MODE (P_PED_FINAL_STOP_BRK_MAX_MPS2_STOPPING_MODE * P_PED_TIME_FINAL_STOP_BRK_BEFORE_SSTILL) * MTLI_MPS_TO_KPH_F32
#define V_PED_GOAL_KPH_MIN_STOPPING_MODE (P_PED_FINAL_STOP_BRK_MIN_MPS2_STOPPING_MODE * P_PED_TIME_FINAL_STOP_BRK_BEFORE_SSTILL) * MTLI_MPS_TO_KPH_F32
#define P_PED_FINAL_STOP_BRK_MAX_MPS2_APPROACH_STATIC (P_PED_FINAL_STOP_BRK_MPS2 * 1.2f)
#define P_PED_FINAL_STOP_BRK_MIN_MPS2_APPROACH_STATIC (P_PED_FINAL_STOP_BRK_MPS2 * 0.8f)
#define V_PED_GOAL_KPH_MAX_APPROACH_STATIC (P_PED_FINAL_STOP_BRK_MAX_MPS2_APPROACH_STATIC * P_PED_TIME_FINAL_STOP_BRK_BEFORE_SSTILL) * MTLI_MPS_TO_KPH_F32
#define V_PED_GOAL_KPH_MIN_APPROACH_STATIC (P_PED_FINAL_STOP_BRK_MIN_MPS2_APPROACH_STATIC * P_PED_TIME_FINAL_STOP_BRK_BEFORE_SSTILL) * MTLI_MPS_TO_KPH_F32

#define P_TIME_PED_FINAL_STOP_BRK_BEFORE_SSTILL_STEP ((g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.final_stop_time_10th_s * 0.1F) / DASTE_EXECUTION_TIME_S)
#define P_PED_TIME_FINAL_STOP_BRK_BEFORE_SSTILL \
    ((g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.final_stop_time_10th_s * 0.1F))     
#define P_PED_TIME_TO_REACH_MIN_ACC_STOPPING_S \
    (g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.t_rise_stat_trgt_10th_s * 0.1F)
#define P_PED_TIME_TO_REACH_MIN_ACC_STOPPING_CYCLE (P_PED_TIME_TO_REACH_MIN_ACC_STOPPING_S / DASTE_EXECUTION_TIME_S)
#define P_PED_TIME_STRONG_REL_TO_ENG_BRK \
    ((g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.t_release_to_eng_brk_10th_s * 0.1F) \
     / DASTE_EXECUTION_TIME_S)
#define P_TIME_PED_REL_MIN_ACC_STATIC_STEP \
    ((g_worker_cfg.cfg_trac.pedestrian_stopping_cfg.gen_behavior.t_fall_stat_trgt_10th_s * 0.1F) \
     / DASTE_EXECUTION_TIME_S)
// Conste zone
#define O_CNSTR_OBJ_DESIRED_STOPPING_DISTANCE_M \
    (g_worker_cfg.cfg_trac.construction_area_cfg.stop_dist_cm * MTLI_CM_TO_M_F32)
#define P_CNSTR_OBJ_FINAL_STOP_BRK (-g_worker_cfg.cfg_trac.construction_area_cfg.behavior.final_stop_brk_cmpss * MTLI_CM_TO_M_F32)
#define P_TIME_CNSTR_OBJ_FINAL_STOP_BRK_BEFORE_SSTILL_STEP \
    ((g_worker_cfg.cfg_trac.construction_area_cfg.behavior.final_stop_time_10th_s * 0.1F) / DASTE_EXECUTION_TIME_S)
#define P_CNSTR_OBJ_TIME_TO_REACH_MIN_ACC_STOPPING_S \
    (g_worker_cfg.cfg_trac.construction_area_cfg.behavior.t_rise_stat_trgt_10th_s * 0.1F)
#define P_CNSTR_OBJ_TIME_TO_REACH_MIN_ACC_STOPPING_CYCLE \
    (P_CNSTR_OBJ_TIME_TO_REACH_MIN_ACC_STOPPING_S / DASTE_EXECUTION_TIME_S)
#define P_CNSTR_OBJ_TIME_STRONG_REL_TO_ENG_BRK \
    ((g_worker_cfg.cfg_trac.construction_area_cfg.behavior.t_release_to_eng_brk_10th_s * 0.1F) / DASTE_EXECUTION_TIME_S)
#define P_TIME_CNSTR_OBJ_REL_MIN_ACC_STATIC_STEP \
    ((g_worker_cfg.cfg_trac.construction_area_cfg.behavior.t_fall_stat_trgt_10th_s * 0.1F) / DASTE_EXECUTION_TIME_S)
#define P_CROSSING_TIME_TO_RISE \
(g_worker_cfg.cfg_trac.crossing_target_cfg.t_rise_brake_cross_trgt_10th_s * 0.1F)

#define P_CROSSING_TIME_TO_FALL \
(g_worker_cfg.cfg_trac.crossing_target_cfg.t_fall_brake_cross_trgt_10th_s * 0.1F)

#define P_CROSSING_MAX_HOST_SPEED_KPH \
(g_worker_cfg.cfg_trac.crossing_target_cfg.max_ego_spd_kph)

#define P_MAX_DECEL_ACC_MMPS2 (g_worker_cfg.cfg_trac.max_decel_acc_mmpss)
#define P_ADJ_LANE_MIN_ELCH_TIMER_S (g_worker_cfg.cfg_trac.adj_lane_trgt_cfg.min_t_no_elc_to_act_10th_s * 0.1F)
#define P_JERK_REL_AFTER_UNDERTAKE_MPS2                          ( g_worker_cfg.cfg_trac.undertake_prev_cfg.j_release_after_abort_100th_Gps * G_100TH_TO_MPS2)
#define P_JERK_ACCEL_AFTER_UNDERTAKE_MPS2                    (g_worker_cfg.cfg_trac.undertake_prev_cfg.j_pos_after_abort_100th_Gps *G_100TH_TO_MPS2)
#define P_UNDERTAKE_TARGET_DIST_DESELECT                       g_worker_cfg.cfg_trac.undertake_prev_cfg.deselect_dist_10th_m
#define P_JERK_RELEASE_ACCEL_AVOID_ACC_ACCEL_MPS3 g_worker_cfg.cfg_trac.veh_plan_cfg.j_avd_accl_acc_rel_pos_100th_Gps*G_100TH_TO_MPS2
#define P_JERK_RELEASE_DECCEL_AVOID_ACC_ACCEL_MPS3 g_worker_cfg.cfg_trac.veh_plan_cfg.j_avd_accl_acc_rel_neg_100th_Gps*G_100TH_TO_MPS2
#define P_MIN_BRAKE_MPS2 -0.2  // SyGLO_4564
#define P_PACC_STRONG_ACCEL_T_RISE_AFTER_EVENT_S g_worker_cfg.cfg_trac.t_rise_cc_accl_aftr_pacc_10th_s * 0.1F
#define P_JERK_ACCEL_CC_MPS2                    0.05f * G_TO_MPS2      // SyGLO_4017
#define P_TIME_RELEASE_INITIAL_DECEL_CC_S       2.5
#define P_TIME_RELEASE_INITIAL_DECEL_CC_CYCLE   (P_TIME_RELEASE_INITIAL_DECEL_CC_S / DASTE_EXECUTION_TIME_S)
#define T_PED_TIME_TO_SSTILL_FROM_3KPH_S 3.0F
#define T_TIME_TO_SSTILL_FROM_3KPH_S 1.6
#define T_ERROR_STOP_DIST_CM 65  // SyGLO_5001
#define P_PED_MAX_EGO_TO_STOP_SPEED_KPH 30  // SyGLO_5004
#define T_MAX_INITIAL_RELSPD_STATIC_KPH 80  // SyGLO_2938
#define P_TIME_BRAKE_CC_S 1.2 //SyGLO_3365
#define P_TIME_BRAKE_CC_CYCLES (P_TIME_BRAKE_CC_S / DASTE_EXECUTION_TIME_S)
#define P_MAX_DECEL_TAPDOWN_MPS2 1.5f  // SyGLO_3029
#define P_DRIVE_OFF_BRK_RELEASE_JERK 2.2 // SyGLO_3419: Converted to m/s^3 and with 10% tolerance applied
#define P_JERK_ACCEL_PHASE_ELC_MPS3 (0.23 * G_TO_MPS2)
#define P_SETSPD_ACC_UNAVAILABLE 0U
#define P_EXT_AUTOREST_TIME_LIM_ACC_MPS2 2.0f
#define P_MIX_JERK_INC_MAX_CMPS3 200
#define P_BRK_JERK_REL_MAX_CMPS3 10
#define P_MAX_PREBOOST_ELC_TIME_S 12 // SyGLO_3027
#define P_MAX_PREBOOST_ELC_TIME_CYCLES (P_MAX_PREBOOST_ELC_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_MAX_TTC_CANCEL_PREBOOST_S 8 // SyGLO_3024
#define P_FINAL_RELSPEED_PREBOOST_MIN_KPH  g_worker_cfg.cfg_trac.pre_boost_cfg.min_rel_speed_dist_recov_kph //SyGLO_3638
#define P_FINAL_RELSPEED_PREBOOST_MAX_KPH  g_worker_cfg.cfg_trac.pre_boost_cfg.max_rel_speed_dist_recov_kph //SyGLO_3637
#define P_SETSPD_AVAILABLE_IN_FAILURE FALSE // TODO: check SyGLO
#define P_SETSPD_AVAILABLE_IN_OFF FALSE     // TODO: check SyGLO
#define P_SETSPD_AVAILABLE_IN_WAITING FALSE // TODO: check SyGLO
#define  P_TIME_RELEASE_INITIAL_DECEL_UNDERTAKE_TRG_S g_worker_cfg.cfg_trac.undertake_prev_cfg.t_fall_init_decel_10th_s * 0.1
#define P_TIME_TO_REACH_DES_DIST_UNDERTAKE_TRG_S g_worker_cfg.cfg_trac.undertake_prev_cfg.max_t_catchup_low_spd_10th_s * 0.1
#define P_TIME_TO_REACH_DES_DIST_NEWTRG_S (g_worker_cfg.cfg_trac.veh_plan_cfg.max_t_catchup_low_spd_10th_s * 0.1)
#define P_MIN_V_HOST_CATCHUP_ARR_KPH g_worker_cfg.cfg_trac.veh_plan_cfg.min_v_host_catchup_arr_kph
#define P_DIST_MIN_V_HOST_CATCHUP_ARR_M g_worker_cfg.cfg_trac.veh_plan_cfg.dist_min_v_host_catchup_arr_m
#define P_D_DIST_CATCHUP_ARR_M g_worker_cfg.cfg_trac.veh_plan_cfg.d_dist_catchup_arr_m
#define P_MAX_REL_SPD_CATCHUP_KPH g_worker_cfg.cfg_trac.veh_plan_cfg.v_rel_catchup_arr_kph_idx1
#define P_REL_SPD_NEWTRG_MODE_ARB_KPH g_worker_cfg.cfg_trac.veh_plan_cfg.min_v_rel_fast_cutin_kph // SyGLO_3782
#define P_DELTA_V_ARR_KPH g_worker_cfg.cfg_trac.curve_cfg.delta_v_arr_kph
#define P_MAX_ACCEL_PREDICT_CURVE_10TH_MPS2 g_worker_cfg.cfg_trac.curve_cfg.accel_idx_1_10th_mpss
#define P_OFFSET_START_ACCEL_CURVE_LIMIT_S (g_worker_cfg.cfg_trac.curve_cfg.t_react_curve_start_end_10th_s * 0.1f)
#define P_OFFSET_START_ACCEL_CURVE_LIMIT_STEPS MTLI_ConvCeilF32ToU32(P_OFFSET_START_ACCEL_CURVE_LIMIT_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_INITIAL_DECEL_NEWTRG  1.0f

/*ACCF performance parameters*/
#define T_EGO_METER_SPD_STEADY_OSHOOT_KPH (0.22F * MTLI_MPS_TO_KPH_F32)  // SyGLO_2927
#define T_EGO_METER_SPD_STEADY_USHOOT_KPH (0.22F * MTLI_MPS_TO_KPH_F32)  // SyGLO_2926
#define T_EGO_METER_SPD_OSHOOT_KPH (0.2F * MTLI_MPS_TO_KPH_F32)          // SyGLO_3403
#define T_SPD_OSHOOT_STEADY_KPH 0.75F                                    // SyGLO_2933
#define T_SPD_USHOOT_STEADY_KPH -0.75F                                   // SyGLO_2948
#define T_MAX_INITIAL_UNDERTAKE_RELSPD_LONG_APPROACH   50                              //SyGLO_4480
#define T_DIST_USHOOT_STEADY_UNDERTAKE                 0.02                            //SyGLO_4487
#define T_DIST_OSHOOT_STEADY_UNDERTAKE                 0.04                            //SyGLO_4488
#define T_MAX_REL_SPD_APPROACH                         50.0F
#define T_DIST_USHOOT_DDF_LIMIT                        0.15F
#define T_DIST_OSHOOT_DDF_LIMIT                        0.04F 
#define T_EGO_METER_SPD_RES_USHOOT_MPS 0.2  // SyGLO_2931
#define T_EGO_METER_SPD_RES_OSHOOT_MPS 0.25  // SyGLO_2931
#define P_JERK_STEADY_MPS2 0.03f * G_TO_MPS2
#define P_DRIVE_OFF_PWT_JERK_CMPS3 2.5  // SyGLO_3418

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    /*ALFU output signals*/
    #define O_LCS_STATE getLATERAL_FUNCTION_STATUS()->lcs.state
    #define O_LKA_STATE getLATERAL_FUNCTION_STATUS()->lka.state
    #define O_ELK_TERMINATION_MODE getLATERAL_FUNCTION_STATUS()->elk_termination_mode
    #define O_EGO_LANE_DEPARTURE_STATUS getLATERAL_FUNCTION_STATUS()->common.ego_lane_departure_status
    #define O_CONTROL_MODE getLATERAL_FUNCTION_STATUS()->common.control_mode_comfort
    #define O_ARBITRATION_MODE getLATERAL_FUNCTION_STATUS()->common.arbitration_mode
    #define O_LCS_HANDS_OFF_LEVEL getLATERAL_FUNCTION_STATUS()->lcs.hands_off_level
    #define O_LCS_CANCEL_REASON getLATERAL_FUNCTION_STATUS()->lcs.cancel_reason
    #define O_MRM_TRIGGER getLATERAL_FUNCTION_STATUS()->lcs.mrm_trigger
    #define O_LCS_IS_DRIVER_OVERRULED getLATERAL_FUNCTION_STATUS()->lcs.driver_overruled
    #define O_LAT_FUNC_REQUESTED_MODE getLATERAL_FUNCTION_STATUS()->common.latfunc_requested_mode
    #define O_SLCA_FUNC_STATE getLATERAL_FUNCTION_STATUS()->alca.func_state
    #define O_SLCA_LANE_CHANGE_AVAILABILITY getLATERAL_FUNCTION_STATUS()->slca_lane_change_availability
    #define O_STEER_WHEEL_VIBRATION_REQ getLATERAL_FUNCTION_STATUS()->ldw.steer_wheel_vibration_req
    #define O_LDW_STATE getLATERAL_FUNCTION_STATUS()->ldw.state
    #define O_LDW_CANCEL_REASON getLATERAL_FUNCTION_STATUS()->ldw.cancel_reason
    #define O_LKA_MODE_OF_OPERATION getLATERAL_FUNCTION_STATUS()->lka.info.mode_of_operation
    #define O_LKA_DEPARTURE_STATUS getLATERAL_FUNCTION_STATUS()->lka.info.departure_status
    #define O_LKA_PEDESTRIAN_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.pedestrian_flag
    #define O_LKA_RUN_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.run_flag
    #define O_LKA_STR_ASSIST_OPERATION_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.str_assist_operation_flag
    #define O_LKA_STR_ASSIST_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.str_assist_flag
    #define O_LKA_STR_INFO_REQ_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.str_info_req_flag
    #define O_LKA_HAPTIC_INFO_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.haptic_info_flag
    #define O_LKA_PRE_CONTROL_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.pre_control_flag
    #define O_LKA_ONCOMING_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.oncoming_flag
    #define O_LKA_LANE_MARKER_LOST_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.lane_marker_lost_flag
    #define O_LKA_LDW_START_FLAG getLATERAL_FUNCTION_STATUS()->ldw.ldw_start_flag
    #define O_LKA_LDW_START_RE_FLAG getLATERAL_FUNCTION_STATUS()->ldw.ldw_start_re_flag
    #define O_LKA_ESHIL_WARN_REQ_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.eshil_warning_request_flag
    #define O_LKA_READY_FLAG getLATERAL_FUNCTION_STATUS()->lka.info.lka_ready_flag
    #define O_LCS_TRANSITION_TO_SUSPEND getLATERAL_FUNCTION_STATUS()->lcs_info.transition_flags.to_suspend
    #define O_LCS_TRANSITION_TO_RUN getLATERAL_FUNCTION_STATUS()->lcs_info.transition_flags.to_run
    #define O_LCS_TRANSITION_TO_OPERATION getLATERAL_FUNCTION_STATUS()->lcs_info.transition_flags.to_operation
    #define O_LCS_OPERATION_FINISH_COND getLATERAL_FUNCTION_STATUS()->lcs_info.transition_flags.operation_finish_cond
    #define O_LCS_RETURN_TO_OPERATION_COND getLATERAL_FUNCTION_STATUS()->lcs_info.transition_flags.return_to_operation_cond
    #define O_LCS_INHIBIT_OPERATION_BY_LAT_ARB getLATERAL_FUNCTION_STATUS()->lcs_info.inhibit_operation_by_lat_arb
    #define O_LKA_LANE_MARKER_PLAN_TO_CENTRE getLATERAL_FUNCTION_STATUS()->lka.info.plan_to_centre
    #define O_LAT_CONTROL_REQUEST getLAT_DECEL_REQ()->control_request
    #define O_LAT_DESIRED_DECEL_MPS2 (getLAT_DECEL_REQ()->desired_decel_cmps2 * MTLI_CM_TO_M_F32)
    #define O_LAT_FINAL_DESIRED_SPEED_KPH (getLAT_DECEL_REQ()->final_desired_speed_100th_kph * 0.01F)
    #define O_ADJ_LANE_USABILITY_LEFT getSLCA_ACTIVATION_DATA()->adj_lane_usability_left
    #define O_ADJ_LANE_USABILITY_RIGHT getSLCA_ACTIVATION_DATA()->adj_lane_usability_right
    #define O_ALL_WHEELS_INSIDE_EGO_LANE getSLCA_ACTIVATION_DATA()->all_wheels_inside_ego_lane
    /*LAAP output signals*/
    #define O_LAT_SHIL_SHIFT_IN_LANE_STATUS getLAT_PLANNING_OUTPUT()->shil_shift_in_lane_status
    #define O_LAT_SHIL_SHIFT_REASON getLAT_PLANNING_OUTPUT()->shil_shift_reason
    #define O_ARBITRATED_REFERENCE_POLY getLAT_PLANNING_OUTPUT()->arbitrated_reference_poly.coeffs[0]
    #define O_SECONDARY_REFERENCE_POLY getLAT_PLANNING_OUTPUT()->secondary_reference_poly.coeffs[0]
    #define O_CAP_ANGLE_DDEG (MTLI_ConvRadTo180Deg(getLAT_PLANNING_OUTPUT()->cap_angle_10th_mrad * 0.1 * MTLI_MRAD_TO_RAD_F32) * MTLI_DEG_TO_DDEG_F32)
    #define O_LAAP_CURVE_RADIUS_M getLAT_PLANNING_OUTPUT()->curve_radius_m
    #define O_CAP_ANGLE_LAH_DDEG (MTLI_ConvRadTo180Deg(getLAT_PLANNING_OUTPUT()->cap_angle_lah_10th_mrad * 0.1 * MTLI_MRAD_TO_RAD_F32) * MTLI_DEG_TO_DDEG_F32)
    #define O_CURVE_RADIUS_LAH_M getLAT_PLANNING_OUTPUT()->curve_radius_lah_m
    #define O_DIST_TO_REFERENCE_LAH_M (getLAT_PLANNING_OUTPUT()->dist_to_reference_lah_cm * MTLI_CM_TO_M_F32)
    #define O_LAAP_LANE_WIDTH_M (getLAT_PLANNING_OUTPUT()->lane_width_cm * MTLI_CM_TO_M_F32)
    #define O_CURVE_DETECTED getLAT_PLANNING_OUTPUT()->curve_detected
    #define O_HOLD_REFERENCE getLAT_PLANNING_OUTPUT()->hold_reference
    #define O_DEACTIVATE_POS_CTRL getLAT_PLANNING_OUTPUT()->deactivate_pos_ctrl
    #define O_IS_NEW_PATH_SET getLAT_PLANNING_OUTPUT()->is_new_path_set
    #define O_SHIL_CANCELLATION_RATE getLAT_PLANNING_OUTPUT()->shil_cancellation_rate
    #define O_SHIL_SHIFT_IN_LANE_STATUS getLAT_PLANNING_OUTPUT()->shil_shift_in_lane_status
    #define O_SHIL_SHIFT_REASON getLAT_PLANNING_OUTPUT()->shil_shift_reason
    #define O_LKA_IS_MANEUVER_COMPLETED getLKA_TRAJECT_PLAN_STATUS()->is_manoeuvre_complete
    #define O_IS_SLCA_MANEUVER_COMPLETED getLANE_CHANGE_PLAN_STATUS()->is_maneuver_complete
    #define O_IS_HEADING_CORRECTION_COMPLETE getLANE_CHANGE_PLAN_STATUS()->is_heading_correction_complete
    /*ELMO02 output signals*/
    #define O_DIST_TO_LEFT_LINE_BUMPER_CM getELK_ACTIVATION_DATA()->dist_to_left_line_bumper_cm
    #define O_DIST_TO_RIGHT_LINE_BUMPER_CM getELK_ACTIVATION_DATA()->dist_to_right_line_bumper_cm
    #define O_LAT_SPEED_TO_LEFT_BOUND_CMPS getELK_ACTIVATION_DATA()->lat_speed_to_left_bound_cmps
    #define O_LAT_SPEED_TO_RIGHT_BOUND_CMPS getELK_ACTIVATION_DATA()->lat_speed_to_right_bound_cmps
    #define O_TIME_TO_BOUND_CROSSING_LEFT_MS getELK_ACTIVATION_DATA()->time_to_bound_crossing_left_ms
    #define O_TIME_TO_BOUND_CROSSING_RIGHT_MS getELK_ACTIVATION_DATA()->time_to_bound_crossing_right_ms
    #define O_BOUNDARY_TYPE_LEFT getELK_ACTIVATION_DATA()->boundary_type_left
    #define O_BOUNDARY_TYPE_RIGHT getELK_ACTIVATION_DATA()->boundary_type_right
    #define O_DISTANCE_TO_LEFT_LINE_BUMPER_CM getELK_ACTIVATION_DATA()->dist_to_left_line_bumper_cm
    #define O_DISTANCE_TO_RIGHT_LINE_BUMPER_CM getELK_ACTIVATION_DATA()->dist_to_right_line_bumper_cm
    #define O_IS_RB_PRESENT_NEXT_TO_LEFT_LINE getELK_ACTIVATION_DATA()->is_rb_present_next_to_left_line
    #define O_IS_RB_PRESENT_NEXT_TO_RIGHT_LINE getELK_ACTIVATION_DATA()->is_rb_present_next_to_right_line
    #define O_LEFT_ADJ_REF_POLY_D getELMO_REF_POLYNOMIALS()->left_adj_reference_polynomial.d
    #define O_LCS_REFERENCE_POLYNOMIAL getELMO_REF_POLYNOMIALS()->lcs_reference_polynomial.d
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    /*LACT output signals*/
    #define O_LATERAL_TORQUE_REQUEST_MNM getLAT_CONTROL()->lateral_torque_request_mnm
    #define O_STEERING_WHL_ANG_REQ_DDEG (getLAT_CONTROL()->steering_whl_ang_req_100thdeg * 0.01F * MTLI_DEG_TO_DDEG_F32)
    #define O_STEERING_CONTROL_FACTOR getLAT_CONTROL()->steering_control_factor
    /*ESAB output signals*/
    #define O_DISTANCE_TO_REFERENCE_M (getLAT_STATUS()->dist_to_reference_cm * MTLI_CM_TO_M_F32)
    #define O_DIST_TO_REF_CM (static_cast<f32>(getLAT_STATUS()->dist_to_reference_cm))
    #define O_LAT_CURVE_RADIUS_M getLAT_STATUS()->curve_radius_m
    #define O_CAP_ANGLE_10TH_MRAD getLAT_STATUS()->cap_angle_10th_mrad
    #define O_CAP_ANGLE_10TH_MRAD_0 getLAT_STATUS(0)->cap_angle_10th_mrad
    #define O_DISTANCE_TO_LANE_CENTER_CM getLAT_STATUS()->y_dist_to_lane_center_cm
    #define O_ESAB_LANE_WIDTH_CM         getLAT_STATUS()->lane_width_cm
    #define O_LOOK_AHEAD_DISTANCE        getLAT_STATUS()->look_ahead_y_dist_cm
#endif

#if (LAAP_W_ENABLE == F_DAS_ON)
    /* LAAP debug signals*/
    #define D_LAAP_SHIL_REFERENCE_CM getLAAP_DBG_DATA().shil_reference_cm
    #define D_LAAP_DSHIL_STATE getLAAP_DBG_DATA().dshil_state
    #define D_LAAP_DSHIL_REFERENCE_CM getLAAP_DBG_DATA().dshil_reference_cm
#endif

/*SHIL parameters*/
#define P_SHIL_ACTIVATION_DELAY_TIME_S g_worker_cfg.cfg_laap.shil_specific_cfg.activation_delay_time_s
#define P_SHIL_LANE_CENTER_OFFSET_M g_worker_cfg.cfg_laap.shil_specific_cfg.lane_center_offset_m
#define P_SHIL_REF_OFFSET_LUT_CM g_worker_cfg.cfg_laap.shil_specific_cfg.shil_ref_offset_lut_cm
#define P_SHIL_REF_OFFSET_LWIDTH_BP_CM g_worker_cfg.cfg_laap.shil_specific_cfg.shil_ref_offset_lwidth_bp_cm
#define P_SHIL_RAMPUP_RATE_MPS g_worker_cfg.cfg_laap.shil_specific_cfg.rampup_rate_mps
#define P_SHIL_SLOW_RAMPDOWN_RATE_MPS g_worker_cfg.cfg_laap.shil_specific_cfg.slow_rampdown_rate_mps
#define P_SHIL_FAST_RAMPDOWN_RATE_MPS g_worker_cfg.cfg_laap.shil_specific_cfg.fast_rampdown_rate_mps
#define P_SHIL_REACTIVATION_DELAY_TIME_S g_worker_cfg.cfg_laap.shil_specific_cfg.reactivation_delay_time_s
#define P_LAAP_steer_ratio_filt_10th_hz g_worker_cfg.cfg_laap.dshil_specific_cfg.steer_ratio_filt_10th_hz
#define P_SHIL_STEER_WHEEL_TRQ_EXCEED_TIME_S g_worker_cfg.cfg_laap.shil_specific_cfg.steer_wheel_trq_exceed_time_s
#define P_SHIL_BOUND_STANDBY_TIME_10TH_S g_worker_cfg.cfg_shil.general_cfg.shil_standby_time_10th_s
#define P_SHIL_IS_SHIL_CARS_ENABLED g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.is_shil_cars_enabled
#define P_SHIL_HOST_SPD_BP_KMPH g_worker_cfg.cfg_shil.general_cfg.shil_host_spd_bp_kmh
#define P_SHIL_LANEWIDTH_MIN_IN_CM g_worker_cfg.cfg_shil.general_cfg.lane_width_min_in_cm
#define P_SHIL_HOST_MIN_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_min_speed_in_kmph
#define P_SHIL_HOST_MAX_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_max_speed_in_kmph
#define P_SHIL_VEH_ACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_veh_act_radius_m
#define P_SHIL_HOST_LAT_DIST_TO_TARGET_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_lat_dist_to_target_cm
#define P_SHIL_TARGET_LAT_DIST_TO_LINE_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.target_lat_dist_to_line_cm
#define P_SHIL_HOST_LAT_DIST_TO_OPP_LINE_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_lat_dist_to_opp_line_cm
#define P_SHIL_HOST_TO_TARGET_TTC_IN_MS g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_host_to_target_ttc_in_ms
#define P_SHIL_MIN_OBJECT_AGE_MS g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.min_object_age_ms
#define P_SHIL_TARGET_MIN_SPEED_KMPH g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.target_min_speed_kmph
#define P_SHIL_LANEWIDTH_MIN_OUT_CM g_worker_cfg.cfg_shil.general_cfg.lane_width_min_out_cm
#define P_SHIL_HOST_MIN_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_min_speed_out_kmph
#define P_SHIL_HOST_MAX_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_max_speed_out_kmph
#define P_SHIL_VEH_DEACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_veh_deact_radius_m
#define P_SHIL_HOST_LAT_DIST_TO_TARGET_EXIT_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_lat_dist_to_target_exit_cm
#define P_SHIL_HOST_LAT_DIST_TO_OPP_LINE_EXIT_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.host_lat_dist_to_opp_line_exit_cm
#define P_SHIL_HOST_TO_TARGET_TTC_OUT_MS g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_host_to_target_ttc_out_ms
#define P_SHIL_TARGET_LAT_DIST_TO_LINE_EXIT_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.target_lat_dist_to_line_exit_cm
#define P_SHIL_EXIT_RELATIVE_DIST_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_veh_exit_relative_dist_cm
#define P_SHIL_EXIT_TIME_MAX_MS g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_veh_exit_time_max_ms
#define P_SHIL_OVRLTRQ g_worker_cfg.cfg_laap.shil_specific_cfg.steer_wheel_trq_exceed_th_nm
#define P_SHIL_LONG_DIST_START_TIMEOUT_CM g_worker_cfg.cfg_shil.shift_for_vehicle_cfg.shil_long_dist_start_timeout_cm
#define P_SHIL_BOUNDARY_HOST_MIN_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_boundary_cfg.host_min_speed_in_kmph
#define P_SHIL_BOUNDARY_HOST_MAX_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_boundary_cfg.host_max_speed_in_kmph
#define P_SHIL_BOUND_ACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_boundary_cfg.shil_bound_act_radius_m
#define P_SHIL_DIST_LINE_TO_BOUND_ACT_CM g_worker_cfg.cfg_shil.shift_for_boundary_cfg.dist_line_to_bound_act_cm
#define P_SHIL_BOUNDARY_HOST_MIN_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_boundary_cfg.host_min_speed_out_kmph
#define P_SHIL_BOUNDARY_HOST_MAX_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_boundary_cfg.host_max_speed_out_kmph
#define P_SHIL_BOUND_DEACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_boundary_cfg.shil_bound_deact_radius_m
#define P_SHIL_DIST_LINE_TO_BOUND_DEACT_CM g_worker_cfg.cfg_shil.shift_for_boundary_cfg.dist_line_to_bound_deact_cm
#define P_SHIL_INNER_BOUND_QUAL_NOK_DBNC_MS g_worker_cfg.cfg_shil.shift_for_boundary_cfg.inner_bound_qual_nok_dbnc_ms
#define P_IS_SHIL_OBSTACLES_ENABLED g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.is_shil_obstacles_enabled
#define P_MIN_CLEARANCE_DIST_IN_CM g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.min_clearance_dist_in_cm
#define P_MIN_CLEARANCE_DIST_OUT_CM g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.min_clearance_dist_out_cm
#define P_SHIL_OBST_HOST_MIN_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.host_min_speed_in_kmph
#define P_SHIL_OBST_HOST_MAX_SPEED_IN_KMPH g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.host_max_speed_in_kmph
#define P_SHIL_OBST_HOST_MIN_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.host_min_speed_out_kmph
#define P_SHIL_OBST_HOST_MAX_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.host_max_speed_out_kmph
#define P_SHIL_OBST_ACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.shil_obst_act_radius_m
#define P_STABLE_DETECT_DIST_IN_M g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.stable_detect_dist_in_m
#define P_STABLE_DETECT_DIST_OUT_M g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.stable_detect_dist_out_m
#define P_ABS_OBSTACLE_LAT_DIST_TO_LINE_IN_CM g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.abs_obstacle_lat_dist_to_line_in_cm
#define P_ABS_OBSTACLE_LAT_DIST_TO_LINE_OUT_CM g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.abs_obstacle_lat_dist_to_line_out_cm
#define P_SHIL_OFS_CM g_worker_cfg.cfg_laap.shil_specific_cfg.pshil_ofs_cm
#define P_SHIL_HOST_TO_OBST_TTC_IN_MS g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.shil_host_to_obstacle_ttc_in_ms
#define P_SHIL_HOST_TO_OBST_TTC_OUT_MS g_worker_cfg.cfg_shil.shift_for_obstacles_cfg.shil_host_to_obstacle_ttc_out_ms
#define P_SHIL_DRV_HOST_SPEED_MIN_IN_KPH g_worker_cfg.cfg_laap.dshil_specific_cfg.act_min_vel_kph
#define P_SHIL_DRV_HOST_SPEED_MAX_IN_KPH g_worker_cfg.cfg_laap.dshil_specific_cfg.act_max_vel_kph
#define P_SHIL_DRV_DEACT_LAT_ACCEL (g_worker_cfg.cfg_laap.dshil_specific_cfg.limits_lat_acc_dmpss[1])
#define P_SHIL_IS_SHIL_DRV_ENABLED g_worker_cfg.cfg_laap.dshil_specific_cfg.enable_driver_shil
#define P_SHIL_DRV_HEADING_DEC_TIME_S (g_worker_cfg.cfg_laap.dshil_specific_cfg.ofs_detect_time_10th_s * 0.1F)
#define P_SHIL_DRV_CENTRAL_ZONE_CM (g_worker_cfg.cfg_laap.dshil_specific_cfg.ofs_detect_min_shift_cm)
#define P_SHIL_STEER_RATIO_ACT g_worker_cfg.cfg_laap.dshil_specific_cfg.steer_ratio_act_100th * 0.01F
#define P_SHIL_STEER_WHEEL_TRQ_EXCEED_TIME_S g_worker_cfg.cfg_laap.shil_specific_cfg.steer_wheel_trq_exceed_time_s
#define P_TIME_INHIBIT_SHIL g_worker_cfg.cfg_alfu.lka_cfg.maneuver_cfg.time_inhibit_shil_s
#define P_SHIL_DRV_limits_ctrl_margin_vel_kph_x g_worker_cfg.cfg_laap.dshil_specific_cfg.limits_ctrl_margin_vel_kph_x
#define P_SHIL_DRV_limits_ctrl_margin_perc_y g_worker_cfg.cfg_laap.dshil_specific_cfg.limits_ctrl_margin_perc_y
#define P_SHIL_DRV_MIN_RB_DIST_MM g_worker_cfg.cfg_laap.dshil_specific_cfg.limits_dist_to_road_edge_cm * 10.0f
#define P_SHIL_STEER_RATIO_ACT g_worker_cfg.cfg_laap.dshil_specific_cfg.steer_ratio_act_100th * 0.01F
#define P_SHIL_STEER_RATIO_ACT_100TH g_worker_cfg.cfg_laap.dshil_specific_cfg.steer_ratio_act_100th
#define P_STEER_WHEEL_TRQ_EXCEED_TIME_S g_worker_cfg.cfg_laap.shil_specific_cfg.steer_wheel_trq_exceed_time_s
// Wide Roads
#define P_IS_SHIL_WIDE_RD_ENABLED g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.is_shil_wide_rd_enabled
#define P_SHIL_WIDE_RD_ACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.shil_wide_rd_act_radius_m
#define P_SHIL_WIDE_RD_ACT_LANE_WIDTH_CM g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.wide_rd_lane_width_min_in_cm
#define P_SHIL_WIDE_RD_MIN_SPEED_IN_KPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_min_speed_in_kmph
#define P_SHIL_WIDE_RD_MAX_SPEED_IN_KPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_max_speed_in_kmph
#define P_SHIL_WIDE_RD_DEACT_LANE_WIDTH_CM g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.wide_rd_lane_width_min_out_cm
#define P_SHIL_WIDE_RD_DEACT_RADIUS_M g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.shil_wide_rd_deact_radius_m
#define P_SHIL_WIDE_RD_MIN_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_min_speed_out_kmph
#define P_SHIL_WIDE_RD_MAX_SPEED_OUT_KMPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_max_speed_out_kmph
#define P_SHIL_WIDE_RD_DEBOUNCE_TIME_S g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.relevant_bound_qual_nok_dbnc_ms *MTLI_MM_TO_M_F32
#define P_SHIL_WIDE_RD_MIN_SPEED_OUT_KPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_min_speed_out_kmph
#define P_SHIL_WIDE_RD_MAX_SPEED_OUT_KPH g_worker_cfg.cfg_shil.shift_for_wide_rd_cfg.host_max_speed_out_kmph
#define P_SHIL_WIDE_RD_DEBOUNCE_STEP MTLI_ConvCeilF32ToU32(P_SHIL_WIDE_RD_DEBOUNCE_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_SHIL_WIDE_RD_MIN_OFFSET_CM g_worker_cfg.cfg_laap.shil_specific_cfg.min_boundary_margin_cm
#define P_SHIL_REAR_OBJ_HLD_DTC_FAR_M ((g_worker_cfg.cfg_alcd.lcs_rear_shil_active_dtc_cm) / 100)
#define P_SHIL_REAR_OBJ_HLD_DTC_NEAR_M abs(((g_worker_cfg.cfg_alcd.threshold_x_rear_dist_cm) / 100))
#define P_SHIL_FRONT_OBJ_HLD_DTC_NEAR_M ((g_worker_cfg.cfg_alcd.threshold_x_front_dist_cm) / 100)
#define P_SHIL_FRONT_OBJ_HLD_TTC_MS g_worker_cfg.cfg_alcd.lcs_front_shil_active_ttc_ms
#define P_SHIL_FRONT_OBJ_HLD_DTC_FAR_M ((g_worker_cfg.cfg_alcd.lcs_front_shil_active_dtc_cm) / 100)

#define P_SHIL_DEACTIVATION_CONFIRM_TIME_S g_worker_cfg.cfg_shil.general_cfg.shil_deactivation_confirm_time_ms * MTLI_MSEC_TO_SEC_F32
#define P_SHIL_DEACTIVATION_CONFIRM_STEPS (P_SHIL_DEACTIVATION_CONFIRM_TIME_S / DASTE_EXECUTION_TIME_S)

#if (ALCD_W_ENABLE == F_DAS_ON)
    #define P_SHIL_REAR_OBJ_HLD_DTC_FAR_M ((g_worker_cfg.cfg_alcd.lcs_rear_shil_active_dtc_cm) / 100)
    #define P_SHIL_REAR_OBJ_HLD_DTC_NEAR_M abs(((g_worker_cfg.cfg_alcd.threshold_x_rear_dist_cm) / 100))
    #define P_SHIL_FRONT_OBJ_HLD_DTC_NEAR_M ((g_worker_cfg.cfg_alcd.threshold_x_front_dist_cm) / 100)
    #define P_SHIL_FRONT_OBJ_HLD_TTC_MS g_worker_cfg.cfg_alcd.lcs_front_shil_active_ttc_ms
    #define P_SHIL_FRONT_OBJ_HLD_DTC_FAR_M ((g_worker_cfg.cfg_alcd.lcs_front_shil_active_dtc_cm) / 100)
#endif

#if (F_AD_SHIFT_IN_LANE == F_DAS_ON)
/* SHIL output signals */
#define O_SHIL_STATUS getSHIL_STATUS()->shil_shift_in_lane_status
#define O_shil_cancellation_rate getSHIL_STATUS()->shil_cancellation_rate
#endif

#if (SHIL_W_ENABLE == F_DAS_ON)
/* SHIL debug signals*/
#define D_SHIL_TRUCK_LEFT_TIMEOUT_START getSHIL_DBG_DATA().flag_list.truck_left.truck_start_timeout
#define D_SHIL_CONE_R getSHIL_DBG_DATA().flag_list.cone_right.cone_on
#define D_SHIL_CONE_L getSHIL_DBG_DATA().flag_list.cone_left.cone_on
#define D_SHIL_WALL_R getSHIL_DBG_DATA().flag_list.wall_right.wall_on
#define D_SHIL_WALL_L getSHIL_DBG_DATA().flag_list.wall_left.wall_on
#define D_SHIL_TRUCK_R getSHIL_DBG_DATA().flag_list.truck_right.truck_on
#define D_SHIL_TRUCK_L getSHIL_DBG_DATA().flag_list.truck_left.truck_on
#endif

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
/*ALCD output signals*/
#define O_SHIL_IS_REAR_OBJECT_LEFT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_rear_object_left_hold
#define O_SHIL_IS_REAR_OBJECT_RIGHT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_rear_object_right_hold
#define O_SHIL_IS_SIDE_OBJECT_LEFT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_side_object_left_hold
#define O_SHIL_IS_SIDE_OBJECT_RIGHT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_side_object_right_hold
#define I_SHIL_IS_REAR_OBJECT_LEFT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_rear_object_left_hold
#define I_SHIL_IS_REAR_OBJECT_RIGHT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_rear_object_right_hold
#define I_SHIL_IS_SIDE_OBJECT_LEFT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_side_object_left_hold
#define I_SHIL_IS_SIDE_OBJECT_RIGHT_HOLD getADJ_LANE_OBJ_INFO()->shil_adjacent_lane_info.is_side_object_right_hold
#define O_IS_REAR_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_rear_obj_present
#define O_REAR_OBJECT_LEFT_CRITICAL_DISTANCE_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_critical_distance_cm * MTLI_CM_TO_M_F32)
#define O_REAR_OBJECT_LEFT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_obj_ttc_ms
#define O_REAR_OBJECT_LEFT_DTC_M (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define O_IS_FRONT_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_front_obj_present
#define O_FRONT_OBJECT_LEFT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.front_obj_ttc_ms
#define O_FRONT_OBJECT_LEFT_DTC_M (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.front_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define O_IS_SIDE_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_side_object_present
#define O_IS_REAR_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_rear_obj_present
#define O_REAR_OBJECT_RIGHT_CRITICAL_DISTANCE_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_critical_distance_cm * MTLI_CM_TO_M_F32)
#define O_REAR_OBJECT_RIGHT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_obj_ttc_ms
#define O_REAR_OBJECT_RIGHT_DTC_M (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define O_IS_FRONT_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_front_obj_present
#define O_FRONT_OBJECT_RIGHT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.front_obj_ttc_ms
#define O_FRONT_OBJECT_RIGHT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.front_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define O_IS_SIDE_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_side_object_present
#define O_EGO_LANE_OBJECT_REAR_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.obj_ttc_ms
#define O_EGO_LANE_OBJECT_REAR_DTC_M (getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.obj_dtc_cm * MTLI_CM_TO_M_F32)
#define O_EGO_LANE_OBJECT_REAR_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.is_obj_present
#define O_IS_REAR_OBJECT_CAR getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_obj_classification
#define O_IS_SIDE_OBJECT_CAR getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.side_obj_classification
#define I_IS_LKA_OVERTAKING_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_rear_obj_present
#define I_LKA_OVERTAKING_OBJECT_LEFT_CRITICAL_DISTANCE_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_critical_distance_cm * MTLI_CM_TO_M_F32)
#define I_LKA_OVERTAKING_OBJECT_LEFT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_obj_ttc_ms
#define I_LKA_OVERTAKING_OBJECT_LEFT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.rear_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_IS_LKA_ONCOMING_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_front_obj_present
#define I_LKA_ONCOMING_OBJECT_LEFT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.front_obj_ttc_ms
#define I_LKA_ONCOMING_OBJECT_LEFT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.front_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_IS_LKA_SIDE_OBJECT_LEFT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_left_lane.is_side_object_present
#define I_IS_LKA_OVERTAKING_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_rear_obj_present
#define I_LKA_OVERTAKING_OBJECT_RIGHT_CRITICAL_DISTANCE_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_critical_distance_cm * MTLI_CM_TO_M_F32)
#define I_LKA_OVERTAKING_OBJECT_RIGHT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_obj_ttc_ms
#define I_LKA_OVERTAKING_OBJECT_RIGHT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.rear_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_IS_LKA_ONCOMING_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_front_obj_present
#define I_LKA_ONCOMING_OBJECT_RIGHT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.front_obj_ttc_ms
#define I_LKA_ONCOMING_OBJECT_RIGHT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.front_obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_IS_LKA_SIDE_OBJECT_RIGHT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_right_lane.is_side_object_present
#define I_EGO_LANE_OBJECT_REAR_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.obj_ttc_ms
#define I_EGO_LANE_OBJECT_REAR_DTC_M (getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_EGO_LANE_OBJECT_REAR_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_rear_ego_lane.is_obj_present
#define I_EGO_LANE_OBJECT_FRONT_TTC_MS getADJ_LANE_OBJ_INFO()->obj_coll_info_front_ego_lane.obj_ttc_ms
#define I_EGO_LANE_OBJECT_FRONT_DTC_M \
    (getADJ_LANE_OBJ_INFO()->obj_coll_info_front_ego_lane.obj_dtc_cm * MTLI_CM_TO_M_F32)
#define I_EGO_LANE_OBJECT_FRONT_SELECTED getADJ_LANE_OBJ_INFO()->obj_coll_info_front_ego_lane.is_obj_present
#endif

/*Lateral input signals*/
#define I_LCS_INHIBIT_TO_FAIL getHMI_INPUT()->lat_input.lcs.inhibits.inhibit_to_fail
#define I_LCS_INHIBIT_TO_SUSPEND getHMI_INPUT()->lat_input.lcs.inhibits.inhibit_to_suspend
#define I_LKA_INHIBIT_TO_FAIL getHMI_INPUT()->lat_input.lka.inhibits.inhibit_to_fail
#define I_LKA_INHIBIT_TO_SUSPEND getHMI_INPUT()->lat_input.lka.inhibits.inhibit_to_suspend
#define I_SLCA_INHIBIT_TO_FAIL getHMI_INPUT()->lat_input.alca.inhibits.inhibit_to_fail
#define I_SLCA_INHIBIT_TO_SUSPEND getHMI_INPUT()->lat_input.slca_inhibits.inhibit_to_suspend
#define I_ESS_INHIBIT_TO_FAIL getHMI_INPUT()->lat_input.ess.inhibits.inhibit_to_fail
#define I_ESS_INHIBIT_TO_SUSPEND getHMI_INPUT()->lat_input.ess.inhibits.inhibit_to_suspend
#define I_ESS_INHIBIT_TO_HEADING_ALIGNMENT getHMI_INPUT()->lat_input.ess.inhibit_to_heading_alignment
#define I_EPS_STATUS getHMI_INPUT()->lat_input.common.eps_status
#define I_LKA_MODE getHMI_INPUT()->lat_input.lka_mode
#define I_LDW_MODE getHMI_INPUT()->lat_input.ldw_mode
#define I_SHIL_EXT_CANCELLATION_RATE getHMI_INPUT()->lat_input.lcs.shil_ext_cancellation_rate
#define I_SLCA_LANE_CHANGE_REQUEST getHMI_INPUT()->lat_input.alca.lane_change_request
#define I_STEER_MODE_CHANGING getHMI_INPUT()->lat_input.steer_mode_changing
#define I_IS_LKA_ACTIVE getHMI_INPUT()->lat_input.lka.is_active
#define I_IS_LCS_ACTIVE getHMI_INPUT()->lat_input.is_lcs_active
#define I_IS_LKA_ACTIVE getHMI_INPUT()->lat_input.lka.is_active
#define I_IS_LKA_SWITCH_ON getHMI_INPUT()->lat_input.lka.is_switch_on
#define I_IS_LCS_SWITCH_ON getHMI_INPUT()->lat_input.lcs.is_switch_on
#define I_IS_ESS_SWITCH_ON getHMI_INPUT()->lat_input.ess.is_active
#define I_IS_LKA_ONCOMING_ENABLED getHMI_INPUT()->lat_input.is_lka_oncoming_enabled
#define I_IS_LKA_ROAD_EDGE_ENABLED getHMI_INPUT()->lat_input.lka.is_road_edge_enabled
#define I_IS_LKA_OVERTAKE_ENABLED getHMI_INPUT()->lat_input.lka.is_overtake_enabled
#define I_IS_LKA_PCM_ENABLED getHMI_INPUT()->lat_input.is_lka_pcm_enabled
#define I_SHIL_INHIBIT getHMI_INPUT()->lat_input.lcs.shil_inhibit
#define I_IS_LDW_ACTIVE getHMI_INPUT()->lat_input.ldw.is_active

#if (ALFU_W_ENABLE == F_DAS_ON)
    /*ALFU debug data*/
    #define D_ARB_LKAS_INSTRUCTION_RATIO_INTERNAL getALFU_DBG_DATA().arb.lkas_instruction_ratio_internal
    #define D_ARB_RDM_INSTRUCTION_RATIO_INTERNAL getALFU_DBG_DATA().arb.rdm_instruction_ratio_internal
    #define D_ARB_TJA_ACTIVE getALFU_DBG_DATA().arb.tja_active
    #define D_ARB_CONTROL_MODE_BEFORE_ARBITRATION getALFU_DBG_DATA().arb.control_mode_before_arbitration
    #define D_LKA_HMI_STATE getALFU_DBG_DATA().lka.hmi_state_machine.hmi_state
    #define D_LKA_HMI_STATUS_INFO getALFU_DBG_DATA().lka.hmi_state_machine.status_info
    #define D_LKA_ON getALFU_DBG_DATA().lka.lka_on
    #define D_LCS_VEHICLE_SPEED_RANGE getALFU_DBG_DATA().lcs.preproc.vehicle_speed_range
    #define D_LCS_HANDS_OFF_LEVEL getALFU_DBG_DATA().lcs.preproc.hands_off_level
    #define D_LCS_ACC_ACTIVE getALFU_DBG_DATA().lcs.preproc.acc_active
    #define D_LCS_ACC_GIVE_UP_WARNING getALFU_DBG_DATA().lcs.preproc.acc_give_up_warning
    #define D_LCS_ACTIVATION_STATUS getALFU_DBG_DATA().lcs.preproc.activation_status
    #define D_LCS_BRAKE_CANCEL getALFU_DBG_DATA().lcs.preproc.brake_cancel
    #define D_LCS_BRAKE_PRESSED getALFU_DBG_DATA().lcs.preproc.brake_pressed
    #define D_LCS_DRIVING_DIRECTION_VALID getALFU_DBG_DATA().lcs.preproc.driving_direction_valid
    #define D_LCS_LANE_CENTER_DRIVE_FLAG getALFU_DBG_DATA().lcs.preproc.lane_center_drive_flag
    #define D_LCS_LANE_RECOGNITION getALFU_DBG_DATA().lcs.preproc.lane_recognition
    #define D_LCS_LANE_WIDTH_IN_RANGE getALFU_DBG_DATA().lcs.preproc.lane_width_in_range
    #define D_LCS_LATFACE_DEPARTURE_STATUS getALFU_DBG_DATA().lcs.preproc.latface_departure_status
    #define D_STR_ANGLE_IN_RANGE getALFU_DBG_DATA().lcs.preproc.str_angle_in_range
    #define D_STR_SPEED_CANCEL_FLAG getALFU_DBG_DATA().lcs.preproc.str_speed_cancel_flag
    #define D_STR_TRQ_CANCEL_FLAG getALFU_DBG_DATA().lcs.preproc.str_trq_cancel_flag
    #define D_STR_TRQ_SPEED_CANCEL_FLAG getALFU_DBG_DATA().lcs.preproc.str_trq_speed_cancel_flag
    #define D_WINKER_OFF_STATUS_FLAG getALFU_DBG_DATA().lcs.preproc.winker_off_status_flag
    #define D_LCS_OPERATION_BASE getALFU_DBG_DATA().lcs.transitions.operation_base
    #define D_LCS_OPERATION_LOW getALFU_DBG_DATA().lcs.transitions.operation_low
    #define D_LCS_OPERATION_HIGH getALFU_DBG_DATA().lcs.transitions.operation_high
    #define D_LCS_OPERATION getALFU_DBG_DATA().lcs.transitions.operation
    #define D_LCS_FAIL getALFU_DBG_DATA().lcs.transitions.fail
    #define D_LCS_OPERATION_FINISH getALFU_DBG_DATA().lcs.transitions.operation_finish
    #define D_LCS_SUSPEND getALFU_DBG_DATA().lcs.transitions.suspend
    #define D_LCS_RUN getALFU_DBG_DATA().lcs.transitions.run
    #define D_LCS_EPS_FORCED_ALLOWED getALFU_DBG_DATA().lcs.transitions.eps_forced_allowed
    #define D_LCS_BEEP_OFF_ALLOWED getALFU_DBG_DATA().lcs.transitions.beep_off_allowed
    #define D_LCS_RETURN_TO_OPERATION getALFU_DBG_DATA().lcs.transitions.return_to_operation
    #define D_LCS_ALLOWED_BY_LKA getALFU_DBG_DATA().lcs.transitions.allowed_by_lka
    #define D_LCS_SWITCH_ON getALFU_DBG_DATA().lcs.transitions.switch_on
    #define D_LCS_FILTERED_EPS_STEER_TORQUE_MNM getALFU_DBG_DATA().lcs.filtered_eps_steer_torque_mnm
    #define D_LCS_FILTERED_STEER_SPEED_DDEGPS getALFU_DBG_DATA().lcs.filtered_steer_speed_ddegps
    #define D_LCS_HMI_STATE getALFU_DBG_DATA().lcs.lcs_hmi_state
    #define D_LCS_STATE getALFU_DBG_DATA().lcs.lcs_state
    #define D_LCS_BEEP_OFF_FLAG getALFU_DBG_DATA().lcs.beep_off_flag
    #define D_LCS_EPS_FORCED_TRANSITION getALFU_DBG_DATA().lcs.eps_forced_transition
    #define D_LCS_ACTIVATE getALFU_DBG_DATA().lcs.lcs_activate
    #define D_LCS_LOW_CONTROL_DISPLAY_FLAG getALFU_DBG_DATA().lcs.preproc.low_control_display_flag
    #define D_LCS_BUZZER_NOT_ENABLED getALFU_DBG_DATA().lcs.buzzer_not_enabled
    #define D_SLCA_VEHICLE_SPEED_IN_RANGE getALFU_DBG_DATA().slca.vehicle_speed_in_range
    #define D_SLCA_COV_PNT_PASSED getALFU_DBG_DATA().slca.cov_pnt_passed
    #define D_SLCA_HANDS_OFF_FLAG getALFU_DBG_DATA().slca.hands_off_flag
    #define D_SLCA_LAMP_BULB_CHECK_PASSED getALFU_DBG_DATA().slca.lamp_bulb_check_passed
    #define D_SLCA_SWITCH_ON getALFU_DBG_DATA().slca.switch_on
    #define D_SLCA_FAIL getALFU_DBG_DATA().slca.fail
    #define D_SLCA_AVAILABLE getALFU_DBG_DATA().slca.available
    #define D_SLCA_CONTROL_REQUEST getALFU_DBG_DATA().slca.control_request
    #define D_SLCA_START_LAT_MVT getALFU_DBG_DATA().slca.start_lat_mvt
    #define D_SLCA_START_MANUEVER getALFU_DBG_DATA().slca.start_manoeuvre
    #define D_SLCA_END_MANUEVER getALFU_DBG_DATA().slca.end_manoeuvre
    #define D_SLCA_END_PROCEDURE getALFU_DBG_DATA().slca.end_procedure
    #define D_SLCA_REQUEST_REJECTED getALFU_DBG_DATA().slca.request_rejected
    #define D_SLCA_RETURN_TO_EGO getALFU_DBG_DATA().slca.return_to_ego
    #define D_SLCA_TAKEOVER_BEFORE_PNR getALFU_DBG_DATA().slca.takeover_before_pnr
    #define D_SLCA_TAKEOVER_AFTER_PNR getALFU_DBG_DATA().slca.takeover_after_pnr
    #define D_SLCA_STDBY_AFTER_REJECTED getALFU_DBG_DATA().slca.stdby_after_rejected
    #define D_SLCA_STDBY_AFTER_RETURN getALFU_DBG_DATA().slca.stdby_after_return
    #define D_SLCA_STDBY_AFTER_TAKEOVER getALFU_DBG_DATA().slca.stdby_after_takeover
    #define D_LDW_OFF_TO_ON_FLAG getALFU_DBG_DATA().lka.state_evaluation.ldw_off_to_on_flg
    #define D_LDW_SUSPEND_TO_ACTIVE getALFU_DBG_DATA().ldw.suspend_to_active
    #define D_LDW_POS_ON_TH_M getALFU_DBG_DATA().ldw.ldw_pos_on_th_m
    #define D_LDW_INHIBIT getALFU_DBG_DATA().ldw.inhibit
    #define D_LKA_ONCOMING_FLAG getALFU_DBG_DATA().lka.preprocessing.assistance_conditions_bus.oncoming_pre_control_assist_start_flg
    #define D_LKA_ONCOMING_PRE_CTRL_POS_M getALFU_DBG_DATA().lka.preprocessing.assistance_conditions_bus.oncoming_pre_control_position_th_m
    #define D_LKA_HOST_IN_LANE_ONC_FLG getALFU_DBG_DATA().lka.preprocessing.environment_bus.host_in_lane_onc_flg
    #define D_LKA_INHIBIT_FLAG getALFU_DBG_DATA().lka.state_evaluation.inhibit_flg
    #define D_LKA_INHIBIT_LEFT_FLAG getALFU_DBG_DATA().lka.preprocessing.lka_maneuver.inhibit_lka_left
    #define D_LKA_INHIBIT_RIGHT_FLAG getALFU_DBG_DATA().lka.preprocessing.lka_maneuver.inhibit_lka_right
    #define O_Y_FL_TIRE_M getALFU_DBG_DATA().lka.preprocessing.vehicle_status_bus.y_fl_tire_m
#endif

/*Lateral calibration parameters*/
#define P_HOD_LEVEL1_THRESHOLD_S 20.0F                                  // SyGLO_3669
#define P_HOD_LEVEL1_THRESHOLD_MARGINS_S 0.5F                           // SyGLO_3669
#define P_HOD_LEVEL2_THRESHOLD_S 20.0F                                  // SyGLO_3670
#define P_HOD_LEVEL2_THRESHOLD_MARGINS_S 0.5F                           // SyGLO_3670
#define P_HOD_LEVEL3_THRESHOLD_S 20.0F                                  // SyGLO_3671
#define P_HOD_LEVEL3_THRESHOLD_MARGINS_S 0.5F                           // SyGLO_3671
#define P_HOD_LEVEL4_THRESHOLD_S 80.0F                                  // SyGLO_3672
#define P_HOD_LEVEL4_THRESHOLD_MARGINS_S 0.5F                           // SyGLO_3672
#define P_MRM_STAGE1_THRESHOLD_S 5.0F                                   // SyGLO_3673
#define P_MRM_SIL_ACC_REQUEST_MPS2 -1.5F                                // SyGLO_3839
#define P_TIME_RELEASE_ACCEL_EXT_S 0.0F                                 // SyGLO_3847
#define P_TIME_RELEASE_DEC_CC_S 1.5F                                    // SyGLO_3848
#define P_TIME_RELEASE_DEC_CC_CYCLE (P_TIME_RELEASE_DEC_CC_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_BRAKE_EXT_S 1.5F                                         // SyGLO_3855
#define P_LKA_NON_ASSIST_TIME_S 4.0F                                    // SyGLO_3281
#define P_LKA_INNER_LANE_DIST_CM (0.15F * MTLI_M_TO_CM_F32)             // SyGLO_3288
#define P_LKA_INNER_LANE_TIME_S 0.1F                                    // SyGLO_3290
#define P_LKA_LANE_WIDTH_MIN_M 2.3F                                     // SyGLO_3273
#define P_LKA_MAX_ASSIST_TIME_S 4.0F                                    // SyGLO_3275
#define P_LKA_LOWER_VEL_KPH 65.0F                                       // SyGLO_3278
#define P_ELKA_LOWER_VEL_KPH 30.0F                                      // SyGLO_3866
#define P_ELKA_PED_LOWER_VEL_KPH 10.0F                                  // SyGLO_3867
#define P_ELKA_OFFSET_SPEED_DECEL_REQUEST_KPH 0.0F                      // SyGLO_3886
#define P_OVRT_VEH_MIN_REL_SPEED_KPH 60                                 // SyGLO_3902
#define P_OVRT_VEH_MAX_REL_SPEED_KPH 200                                // SyGLO_3903
#define P_OVRT_VEH_MIN_SPEED_KPH 60                                     // SyGLO_3900
#define P_OVRT_VEH_MAX_SPEED_KPH 200                                    // SyGLO_3901
#define P_OVRT_TTC_s 10                                                 // SyGLO_3904
#define P_OVRT_DTC_m 100                                                // SyGLO_3905
#define P_LKA_HIGHER_VEL_KPH 180.0F                                     // SyGLO_3279
#define P_LKA_MAX_OUTLANE_DISPLACEMENT_CM (0.9F * MTLI_M_TO_CM_F32)     // SyGLO_3284
#define P_LKA_MIN_STABLE_VEL_KPH (-1.2F * MTLI_MPS_TO_KPH_F32)          // SyGLO_3285
#define P_LKA_MAX_STABLE_VEL_KPH (-0.02F * MTLI_MPS_TO_KPH_F32)         // SyGLO_3286
#define P_LKA_MIN_STABLE_DIST_CM (0.5 * MTLI_M_TO_CM_F32)               // SyGLO_3287
#define P_LKA_OVRL_STRTRQ_MNM (1.8F * MTLI_M_TO_MM_F32)                 // SyGLO_3194
#define P_LKA_OVRL_STRSPD_DDEGPS (120.0F * MTLI_DEG_TO_DDEG_F32)        // SyGLO_3195
#define P_LKA_OVRL_STRTRQ_DECISION_TIME_S 0.2F                          // SyGLO_3196
#define P_LKA_OVRL_STRSPD_DECISION_TIME_S 0.2F                          // SyGLO_3202
#define P_LKA_OVRL_STRTRQ_SB_TIME_S 3.0F                                // SyGLO_3197
#define P_LKA_OVRL_STRSPD_SB_TIME_S 3.0F                                // SyGLO_3203
#define P_LKA_OVRL_ACPEDAL_POS_DPCNT (67.0 * MTLI_DEG_TO_DDEG_F32)      // SyGLO_3198
#define P_LKA_OVRL_ACPEDAL_SB_TIME_S 3.0F                               // SyGLO_3201
#define P_LKA_OVRL_BRKPRESSED_SB_TIME_S 3.0F                            // SyGLO_3204
#define P_LKA_LATERAL_DEPARTURE_SPEED_MPS 0.3F
#define P_LKA_OVRL_TURNSIG_DECISION_TIME_S 0.2F                          // SyGLO_3205
#define P_LKA_OVRL_TURNSIG_SB_TIME_S 3.0F                               // SyGLO_3206
#define T_NUM_OF_ACTIVATION_RESET_TIME_CYCLE 2U                         // SyGLO_3742
#define P_LKA_TIMER_RESET_STRTRQ_MNM (0.0F * MTLI_M_TO_MM_F32)          // SyGLO_3743
#define P_LKA_TIMER_RESET_STRSPD_DDEGPS (12.0F * MTLI_DEG_TO_DDEG_F32)  // SyGLO_3745
#define P_CRITICAL_MODES_DESIRED_SPEED_REDUCTION_KPH 15.0F              // SyGLO_3835
#define P_CRITICAL_MODES_DESIRED_DECELERATION_MPS2 1.5F                 // SyGLO_3836
#define P_LCS_OVRL_STRTRQ_MNM 3500
#define P_LCS_OVRL_STRSPD_DDEGPS (100U * MTLI_DEG_TO_DDEG_F32)          // SyGLO_3164
#define P_LCS_OVRL_DECISION_TIME_MSEC (2U * 0.1F * MTLI_M_TO_MM_F32)    // SyGLO_3166
#define P_LCS_OVRL_SB_TIME_MSEC (20U * 0.1F * MTLI_M_TO_MM_F32)         // SyGLO_3165
#define P_LCS_OVRL_STRTRQ_MNM (35U * 0.1F * MTLI_M_TO_MM_F32)           // SyGLO_3163
#define P_LCS_INIT_TRAN_TIME_S 2.0F                                     // SyGLO_3175
#define P_LCS_CNCL_TRAN_TIME_S 2.0F                                     // SyGLO_3176
#define P_LCS_HANDSOFF_CNCL_TIME_MSEC 500U                              // SyGLO_3178
#define P_SLCA_LOWERIN 60                                               // SYGLO_4002
#define P_SLCA_HIGHEROUT 130                                            // SYGLO_4005
#define P_SLCA_HOD_TIME_LEVEL1_S 1                                      // SYGLO_3856
#define P_SLCA_HOD_TIME 60000 //ms
#define P_SLCA_MIN_LANE_WIDTH_M 2.7F
#define P_SLCA_MAX_LANE_WIDTH_M 5.7F
#define P_SLCA_MIN_LINE_DETECT_LENGTH_M 40                              // SYGLO_3870
#define P_SLCA_MAX_POS_ERROR_MM 2                                       // SYGLO_3281
#define P_LDW_ON_TIME_S 1.5                                             // SYGLO_3853
#define P_LDW_OFF_TIME_S 0.5                                            // SYGLO_3854
#define P_LDW_DSHIL_OFFSET_MAX_CM 200.0F                                // defined inside alfw_ldw.c(the max value of ldw dshil offset)
#define T_SLCA_MIN_FRONT_TG_S 2                                         // SYGLO_3817
#define T_SLCA_MIN_FRONT_TTC_S 5                                        // SYGLO_3816
#define T_SLCA_MIN_REAR_TG_S 2                                          // SYGLO_3865
#define T_SLCA_MIN_REAR_TTC_S 5                                         // SYGLO_3864
#define T_SLCA_MIN_TIME_TO_LAT_MOVEMENT_S 1U                            // SygLO_3797
#define T_SLCA_MIN_TIME_TO_CROSS_LINE_S 3U                              // SygLO_3798
#define T_SLCA_MAX_TIME_TO_CROSS_LINE_S 5U                              // SygLO_3800
#define T_SLCA_MAX_MANOEUVRE_DURATION_S 5U                              // SYGLO_3799
#define T_SLCA_MAX_PROCEDURE_DURATION_S 12U
#define T_SLCA_MAX_RETURN_DURATION_S 5U                                 // SYGLO_3813
#define T_SLCA_OVRRL_INDICATE 5U                                        // SYGLO_3858
#define T_SLCA_MAX_WAIT_BEF_REJECT_DURATION_S 2.5F                      // SYGLO_3874
#define T_SLCA_MIN_REJECT_DURATION 0.5F                                 // SYGLO_3824
#define T_SLCA_MAX_ACCEL_LAT_ABS_MPS2 3                                 // SYGLO_3804
#define T_SLCA_MAX_ACCEL_LAT_REL_MPS2 1                                 // SYGLO_3803
#define T_SLCA_MAX_JERK_LAT_DURATION_S 0.5                              // SYGLO_3806
#define T_SLCA_MAX_JERK_LAT_ABS_MPS3 5                                  // SYGLO_3805
#define T_SLCA_MAX_POS_OVERSHOOT_CM 20                                  // SYGLO_3822
#define T_MAX_WAIT_BEF_REJECT_DUR_MS g_worker_cfg.cfg_alfu.slca_cfg.max_wait_bef_reject_dur_ms
#define T_MAX_PROCEDURE_DUR_MS       g_worker_cfg.cfg_alfu.slca_cfg.max_procedure_dur_ms
#define T_MIN_TIME_TO_LAT_MVT_MS     g_worker_cfg.cfg_alfu.slca_cfg.min_time_to_lat_mvt_ms
#define T_MAX_TIME_TO_CROSS_LINE_MS  g_worker_cfg.cfg_alfu.slca_cfg.max_time_to_cross_line_ms
#define T_OVERTAKING_OBJ_TTC_MS      g_worker_cfg.cfg_alfu.slca_cfg.overtaking_obj_ttc_ms
#define T_SIDE_OBJ_DTC_CM            g_worker_cfg.cfg_alfu.slca_cfg.side_obj_dtc_cm
#define T_MAX_RETURN_DUR_MS          g_worker_cfg.cfg_alfu.slca_cfg.max_return_dur_ms
#define T_MAX_MANOEUVRE_DUR_MS       g_worker_cfg.cfg_alfu.slca_cfg.max_manoeuvre_dur_ms
#define T_MIN_REJECT_DUR_MS          g_worker_cfg.cfg_alfu.slca_cfg.min_reject_dur_ms
#define T_ADJ_LANE_USABILITY_DEC_MS  g_worker_cfg.cfg_alfu.slca_cfg.adj_lane_usability_dec_ms
#define T_HOD_LEVEL1_TH_S            (g_worker_cfg.cfg_alfu.slca_cfg.hod_level1_th_10th_s * 0.1)
#define T_HOD_LEVEL2_TH_S            (g_worker_cfg.cfg_alfu.slca_cfg.hod_level2_th_10th_s * 0.1)
#define P_LANEWIDTH_MAX_IN_CM        g_worker_cfg.cfg_alfu.slca_cfg.lanewidth_max_in_cm
#define P_LANEWIDTH_MAX_OUT_CM       g_worker_cfg.cfg_alfu.slca_cfg.lanewidth_max_out_cm
#define P_LANEWIDTH_MIN_IN_CM        g_worker_cfg.cfg_alfu.slca_cfg.lanewidth_min_in_cm
#define P_LANEWIDTH_MIN_OUT_CM       g_worker_cfg.cfg_alfu.slca_cfg.lanewidth_min_out_cm

#define P_LDW_DSHIL_OFFSET_CM g_worker_cfg.cfg_alfu.lka_cfg.assistance.ldw.dshil_ldw_offset_cm
#define P_LDW_DSHIL_GAIN_100TH g_worker_cfg.cfg_alfu.lka_cfg.assistance.ldw.dshil_ldw_gain_100th
#define P_LKA_DEFAULT_ASSIST_TIME_S \
    ((g_worker_cfg.cfg_alfu.lka_cfg.vehicle_status.operation_time.assist_time_th_10th_s) / 10)
#define P_LKA_LIGHT_ASSIST_TIME_S ((g_worker_cfg.cfg_alfu.lka_cfg.assistance.assist_time_th_light_10th_s) / 10)
#define P_ASSTLOW_LCS_LOWERIN g_worker_cfg.cfg_alfu.lcs_cfg.preproc.speed_thresh.lower_in_kmph      // SyGLO_3991
#define P_ASSTLOW_LCS_HIGHERIN g_worker_cfg.cfg_alfu.lcs_cfg.preproc.speed_thresh.higher_in_kmph    // SyGLO_3992
#define P_LCS_LOW_SPEED g_worker_cfg.cfg_alfu.lcs_cfg.enable_low_speed                              // SyGLO_3992
#define P_ENABLE_BRAKE_PEDAL_DEPENDENCY g_worker_cfg.cfg_alfu.lcs_cfg.preproc.enable_brake_pressed  // SyGLO_4074
#define P_ENABLE_ACC_DEPENDENCY g_worker_cfg.cfg_alfu.lcs_cfg.preproc.enable_acc_active             // SyGLO_4075
#define P_LCS_AFTER_WINKER_OFF_DUR_S g_worker_cfg.cfg_alfu.lcs_cfg.preproc.after_winker_off_dur_10th_s * 0.1F
#define P_LCS_ENABLE_HOD_CHECK_TURN_IND g_worker_cfg.cfg_alfu.lcs_cfg.enable_hod_check_turn_ind
#define P_ELKA_SHIL_LOWER_OVLP_PERC_CAR g_worker_cfg.cfg_oncd.eshil_cfg.drv_tube_min_overlap_veh_pcnt
#define P_ELKA_SHIL_LOWER_OVLP_PERC_VRU g_worker_cfg.cfg_oncd.eshil_cfg.drv_tube_min_overlap_vru_pcnt
#define P_ELKA_SHIL_MIN_TTC_MS g_worker_cfg.cfg_oncd.eshil_cfg.min_ttc_ms
#define P_ELK_SHIL_MAX_TRGT_RELATIVE_ANGLE_THRS_DEG g_worker_cfg.cfg_oncd.eshil_cfg.trgt_abs_rel_angle_max_th_deg
#define P_ELKA_SHIL_LOWER_OVLP_PERC_CA g_worker_cfg.cfg_oncd.ca_eshil_cfg.drv_tube_min_overlap_ca_pcnt
#define P_ELKA_SHIL_MIN_TTC_MS_CA g_worker_cfg.cfg_oncd.ca_eshil_cfg.ca_min_ttc_ms
/* LKA ESHiL Configuration Parameters (g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg) */
#define P_ESHIL_ACC_PARTIAL_BRAKE_MODE g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.enable_acc_partial_brake_mode
#define P_ESHIL_ACC_SPEED_REDUCTION_TH_KMPH g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.acc_speed_reduction_th_kmph
#define P_ESHIL_ACC_SPEED_REDUCTION g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.acc_speed_reduction_th_kmph
#define P_BRAKE_INSUFF_D_TIME_MS g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.brake_insuff_d_time_ms
#define P_BRAKE_INSUFF_D_TIME_S (static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.brake_insuff_d_time_ms) * 0.001F)
#define P_ELKA_SHIL_LATERAL_OFFSET_FACTOR_MAX_PCNT g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.lateral_offset_factor_max_pcnt
#define P_ELKA_SHIL_LATERAL_OFFSET_FACTOR_MAX (P_ELKA_SHIL_LATERAL_OFFSET_FACTOR_MAX_PCNT * 0.01F)
#define P_ELKA_SHIL_LANE_WIDTH_MAX_CM g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.lanewidth_max_in_cm
#define P_ELKA_SHIL_LANE_WIDTH_MIN_CM g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.lanewidth_min_in_cm
#define P_ELKA_SHIL_HIGHER_VEL_KMPH g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.higher_in_kmph
#define P_ELKA_SHIL_LOWER_VEL_KMPH g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.lower_in_kmph
#define P_ESHIL_SPEED_BP_KMPH g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_speed_bp_kmph
#define P_ELK_SHIL_SAFETY_DIST_SIDE_VRU_CM 100
#define P_ELKA_SHIL_TARGET_PASSED_TIME_S 0.0
#define T_ELKA_SHIL_MAX_ACCEL_LAT_ABS_MPS2 3
#define T_ELKA_SHIL_MAX_ACCEL_LAT_REL_MPS2 1.0
#define T_ELKA_SHIL_MAX_JERK_LAT_ABS_MPS3 4.5
#define P_ELK_SHIL_SAFETY_DIST_SIDE_VEHICLE_CM 50
#define P_LKA_OVRL_TURNSIG_DECISION_TIME_CYCLE (P_LKA_OVRL_TURNSIG_DECISION_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL1_THRESHOLD_CYCLE (P_HOD_LEVEL1_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL1_THRESHOLD_MARGINS_CYCLE (P_HOD_LEVEL1_THRESHOLD_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL2_THRESHOLD_CYCLE (P_HOD_LEVEL2_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL2_THRESHOLD_MARGINS_CYCLE (P_HOD_LEVEL2_THRESHOLD_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL3_THRESHOLD_CYCLE (P_HOD_LEVEL3_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL3_THRESHOLD_MARGINS_CYCLE (P_HOD_LEVEL3_THRESHOLD_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL4_THRESHOLD_CYCLE (P_HOD_LEVEL4_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_HOD_LEVEL4_THRESHOLD_MARGINS_CYCLE (P_HOD_LEVEL4_THRESHOLD_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_MRM_STAGE1_THRESHOLD_CYCLE (P_MRM_STAGE1_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_ACCEL_EXT_CYCLE (P_TIME_RELEASE_ACCEL_EXT_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_RELEASE_DEC_EXT_S 1.5F // SyGLO_3848
#define P_TIME_RELEASE_DEC_EXT_CYCLE (P_TIME_RELEASE_DEC_EXT_S / DASTE_EXECUTION_TIME_S)
#define P_TIME_BRAKE_EXT_CYCLE (P_TIME_BRAKE_EXT_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_NON_ASSIST_TIME_CYCLE (P_LKA_NON_ASSIST_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_MAX_ASSIST_TIME_CYCLE (P_LKA_MAX_ASSIST_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_STRTRQ_DECISION_TIME_CYCLE (P_LKA_OVRL_STRTRQ_DECISION_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_STRSPD_DECISION_TIME_CYCLE (P_LKA_OVRL_STRSPD_DECISION_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_STRTRQ_SB_TIME_CYCLE (P_LKA_OVRL_STRTRQ_SB_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_STRSPD_SB_TIME_CYCLE (P_LKA_OVRL_STRSPD_SB_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_ACPEDAL_SB_TIME_CYCLE (P_LKA_OVRL_ACPEDAL_SB_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_BRKPRESSED_SB_TIME_CYCLE (P_LKA_OVRL_BRKPRESSED_SB_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVRL_TURNSIG_SB_TIME_CYCLE (P_LKA_OVRL_TURNSIG_SB_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LCS_OVRL_DECISION_TIME_CYCLE (P_LCS_OVRL_DECISION_TIME_MSEC / DASTE_EXECUTION_TIME_MS)
#define P_LCS_OVRL_SB_TIME_CYCLE (P_LCS_OVRL_SB_TIME_MSEC / DASTE_EXECUTION_TIME_MS)
#define P_LCS_INIT_TRAN_TIME_CYCLE (P_LCS_INIT_TRAN_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LCS_CNCL_TRAN_TIME_CYCLE (P_LCS_CNCL_TRAN_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LCS_HANDSOFF_CNCL_TIME_CYCLE (P_LCS_HANDSOFF_CNCL_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LDW_ON_TIME_CYCLE (P_LDW_ON_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LDW_OFF_TIME_CYCLE (P_LDW_OFF_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_INNER_LANE_TIME_CYCLE (P_LKA_INNER_LANE_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_CNCL_TRAN_TIME (g_worker_cfg.cfg_alfu.arb_cfg.lka_cncl_tran_ti)
#define P_LKA_ACTIVATION_DELAY_MS (g_worker_cfg.cfg_alfu.arb_cfg.lka_activation_delay_ms)
#define P_LKA_ACTIVATION_DELAY_S (static_cast<f32>(g_worker_cfg.cfg_alfu.arb_cfg.lka_activation_delay_ms) * 0.001F)
#define P_LKA_ACTIVATION_DELAY_STEPS MTLI_ConvCeilF32ToU32(P_LKA_ACTIVATION_DELAY_S / DASTE_EXECUTION_TIME_S)
#define P_LKA_OVERL_CNCL_TRAN_TIME 0.2F  // SyGLO_3407
#define P_LKA_DEFAULT_ASSIST_TIME \
    ((g_worker_cfg.cfg_alfu.lka_cfg.vehicle_status.operation_time.assist_time_th_10th_s) / 10) * 1000
#define P_LKA_LIGHT_ASSIST_TIME ((g_worker_cfg.cfg_alfu.lka_cfg.assistance.assist_time_th_light_10th_s) / 10) * 1000
#define P_LKA_PLAN2_DESIRED_OFFSET_HANDS_ON (g_worker_cfg.cfg_laap.lka_specific_cfg.plan2_desired_ref_ofs_cm[0])
#define P_LKA_LATERAL_POSITION_ERROR_TH_HANDS_ON (g_worker_cfg.cfg_laap.lka_specific_cfg.finish_max_pos_error_cm[0])
#define P_LKA_LATERAL_DEVIATION_ERROR_TH_HANDS_ON \
    (g_worker_cfg.cfg_laap.lka_specific_cfg.finish_cap_angle_1s_y_shift_cm[0])
#define P_LKA_PLAN2_DESIRED_OFFSET_HANDS_OFF (g_worker_cfg.cfg_laap.lka_specific_cfg.plan2_desired_ref_ofs_cm[1])
#define P_LKA_LATERAL_POSITION_ERROR_TH_HANDS_OFF (g_worker_cfg.cfg_laap.lka_specific_cfg.finish_max_pos_error_cm[1])
#define P_LKA_LATERAL_DEVIATION_ERROR_TH_HANDS_OFF \
    (g_worker_cfg.cfg_laap.lka_specific_cfg.finish_cap_angle_1s_y_shift_cm[1])
#define P_LKA_MAX_ACCEL_LAT_REL_HIGH ((g_worker_cfg.cfg_laap.lka_specific_cfg.plan1_max_lat_acc_10th_m_s2) * 0.1F)
#define P_LKA_MAX_ACCEL_LAT_REL_LOW ((g_worker_cfg.cfg_laap.lka_specific_cfg.plan3_max_lat_acc_10th_m_s2) * 0.1F)
#define P_ELKA_MAX_ACCEL_LAT_REL_HIGH ((g_worker_cfg.cfg_laap.lka_specific_cfg.plan2_max_lat_acc_10th_m_s2) * 0.1F)
#define P_ELKA_MAX_ACCEL_LAT_REL_LOW ((g_worker_cfg.cfg_laap.lka_specific_cfg.plan4_max_lat_acc_10th_m_s2) * 0.1F)

#define P_LKA_ADDITIONAL_SHIFT_START_TIME_HANDS_OFF \
    (g_worker_cfg.cfg_laap.lka_specific_cfg.plan24_phase2_start_time_10th_s[1])
#define P_LKA_ADDITIONAL_SHIFT_START_TIME_HANDS_ON \
    (g_worker_cfg.cfg_laap.lka_specific_cfg.plan24_phase2_start_time_10th_s[0])

#define P_LKA_ADDITIONAL_SHIFT_CM_HANDS_OFF (g_worker_cfg.cfg_laap.lka_specific_cfg.plan24_phase2_ofs_shift_cm[1])
#define P_LKA_ADDITIONAL_SHIFT_CM_HANDS_ON (g_worker_cfg.cfg_laap.lka_specific_cfg.plan24_phase2_ofs_shift_cm[0])
#define P_LKA_ADDITIONAL_MAX_RAMP_RATE (g_worker_cfg.cfg_laap.lka_specific_cfg.plan24_phase2_ramp_rate_cmps)

#define P_LCS_HANDSOFF_CNCL_TIME_S 5.0F  // SyGLO_3178
#define P_LKA_FRONT_OBJ_TTC_MS g_worker_cfg.cfg_alfu.lka_cfg.environment.front_obj_ttc_ms
#define P_LKA_REAR_OBJ_DTC_CM  g_worker_cfg.cfg_alfu.lka_cfg.environment.rear_obj_dtc_cm
#define P_LKA_ONCOMING_TTC_MS 2500
#define LCS_INDICATION_TIME_MSEC 1800U
#define P_MRM_STAGE_1_LOW_TIME_S          63.5f
#define P_MRM_STAGE_1_HIGH_TIME_S         66.5f
#define P_MRM_STAGE_1_LOW_TIME_CYCLE      (P_MRM_STAGE_1_LOW_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_MRM_STAGE_1_HIGH_TIME_CYCLE     (P_MRM_STAGE_1_HIGH_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_ALLOW_LKA_LM_WITH_LCS g_worker_cfg.cfg_alfu.lka_cfg.assistance.allow_lka_lm_with_lcs
#define P_WAIT_BULB_CHECK_TIME_S g_worker_cfg.cfg_alfu.gen_cfg.wait_bulb_check_time_s
#define P_REACTIVATION_MAX_HEADING_ANGLE_DEG g_worker_cfg.cfg_alfu.lcs_cfg.preproc.reactivation_max_heading_angle_deg

/*ALFU configuration parameters*/
#define P_IS_ROAD_EDGE_MODE_CRITICAL_BOOL TRUE     // SyGLO_3830
#define P_IS_ONCOMING_MODE_CRITICAL_BOOL TRUE      // SyGLO_3830
#define P_IS_OVERTAKING_MODE_CRITICAL_BOOL TRUE    // SyGLO_3832
#define P_IS_PEDESTRIAN_MODE_CRITICAL_BOOL TRUE    // SyGLO_3833
#define P_IS_LANE_MARKER_MODE_CRITICAL_BOOL FALSE  // SyGLO_3834

/*Variant config parameters*/
#define P_VAR_CFG_STEER_WHEEL_POS g_worker_cfg.variant_cfg.veh_wheels.steer_wheel_pos
#define P_VAR_CFG_DIST_CAM_TO_REAR_AXIS_CM g_worker_cfg.variant_cfg.veh_dimensions.dist_cam_to_rear_axis_cm
#define P_VAR_CFG_DIST_CAM_TO_FRONT_BUMPER_CM g_worker_cfg.variant_cfg.veh_dimensions.dist_cam_to_front_bumper_cm
#define P_VAR_CFG_HOST_WIDTH_CM g_worker_cfg.variant_cfg.veh_dimensions.vehicle_width_cm
#define P_VAR_CFG_WHEEL_BASE_CM g_worker_cfg.variant_cfg.veh_dimensions.wheel_base_cm
#define I_TRANSMISSION_TYPE g_worker_cfg.variant_cfg.transmission_type
#define P_IS_LCS_REAR_SHIL_ENABLED g_worker_cfg.variant_cfg.func_cfg.lateral.is_rear_shil_enabled

/*EFUL dbg data*/
#if (EFUL_W_ENABLE == F_DAS_ON)
    #define D_EFUL_COLL_TARGET_LOST_FLAG getEFUL_DBG_DATA().coll_target_lost_flag
    #define D_EFUL_DRIVER_OVRL_STR getEFUL_DBG_DATA().driver_ovrl_str
    #define D_EFUL_DRIVER_OVRL_BRAKING_PRESSED getEFUL_DBG_DATA().driver_ovrl_braking_pressed
    #define D_EFUL_DRIVER_OVRL_GAS_PEDAL getEFUL_DBG_DATA().driver_ovrl_gas_pedal
    #define D_EFUL_INHIBIT_FLAG getEFUL_DBG_DATA().inhibit_flag
    #define D_EFUL_VEHICLE_SENSOR_FAIL_CONDITION getEFUL_DBG_DATA().vehicle_sensor_fail_condition
    #define D_EFUL_DRIVING_DIRECTION_INVALID getEFUL_DBG_DATA().driving_direction_invalid
    #define D_EFUL_HANDS_OFF_FLAG getEFUL_DBG_DATA().hands_off_flag
    #define D_EFUL_ESS_SCENARIO_VALID getEFUL_DBG_DATA().ess_scenario_valid
    #define D_EFUL_POT_COLL_DETECTED_ADJ_LANE getEFUL_DBG_DATA().pot_coll_detected_adj_lane
    #define D_EFUL_COLL_TARGET_CHANGE getEFUL_DBG_DATA().coll_target_change
    #define D_EFUL_ADJACENT_LANE_INVALID getEFUL_DBG_DATA().adjacent_lane_invalid
    #define D_EFUL_MAX_PROCEDURE_TIME_OVER getEFUL_DBG_DATA().max_procedure_time_over
    #define D_EFUL_IS_RETURN_PATH_ALLOWED getEFUL_DBG_DATA().is_return_path_allowed
    #define D_EFUL_IS_WAIT_TIME_EXCEEDED getEFUL_DBG_DATA().is_wait_time_exceeded
    #define D_EFUL_FAIL_FLAG getEFUL_DBG_DATA().fail_flag
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    /*EFUL output signals*/
    #define O_EMERGENCY_OPERATION_MODE getEMER_FUNC_PLAN_INPUT()->operation_mode
    /*ESPL output Signals*/
    #define O_MANEUVER_EXECUTED getESS_PLANNING_STATE()->maneuver_executed
    #define O_ESS_ACTIVE getESS_PLANNING_STATE()->ess_active
    #define O_ESS_HEADING_ALIGNEMENT_COMPLETE getESS_PLANNING_STATE()->heading_alignment_complete
    #define O_ESS_HEADING_ALIGNEMENT_COMPLETE_0 getESS_PLANNING_STATE(0)->heading_alignment_complete
    #define O_EMER_FUNC_ESS_IS_ACTIVE getEMERGENCY_FUNCTION_STATUS()->ess_state.is_active
    #define O_ESS_HMI_STATE getEMERGENCY_FUNCTION_STATUS()->ess_state_info
    #define O_ESS_HMI_STATE_0 getEMERGENCY_FUNCTION_STATUS(0)->ess_state_info
    #define O_ESS_CANCEL_REASON getEMERGENCY_FUNCTION_STATUS()->ess_cancel_reason
    #define O_ESS_CANCEL_REASON_0 getEMERGENCY_FUNCTION_STATUS(0)->ess_cancel_reason
    #define O_IS_MANEUVER_COMPLETED getEMERGENCY_FUNCTION_STATUS()->is_maneuver_completed
    #define O_IS_MANEUVER_COMPLETED_0 getEMERGENCY_FUNCTION_STATUS(0)->is_maneuver_completed
    #define O_DRIVER_EVASION_DIRECTION getEMERGENCY_FUNCTION_STATUS()->evasion_direction
    #define O_IS_HEADON_TARGET getEMER_FUNC_PLAN_INPUT()->is_headon_target
    /*AEB external input signals*/
    #define I_ESS_IS_AEB_WARNING getAEB_ESS_INPUT()->is_aeb_warning
    #define I_ESS_IS_AEB_BRAKING getAEB_ESS_INPUT()->is_aeb_braking
    #define I_ESS_AEB_STATE getAEB_ESS_INPUT()->aeb_state
    #define I_ESS_AEB_TARGET_ID getAEB_ESS_INPUT()->aeb_target_id
    #define I_ESS_IS_AEB_AVAILABLE getAEB_ESS_INPUT()->is_aeb_available
    /*ELMO02 ESS Activation Data*/
    #define I_ESS_IS_LEFT_LANE_BOUND_CROSSABLE getESS_ACTIVATION_DATA()->is_left_lane_bound_crossable
    #define I_ESS_IS_LEFT_LANE_DRIVABLE getESS_ACTIVATION_DATA()->is_left_lane_drivable
    #define I_ESS_IS_RIGHT_LANE_BOUND_CROSSABLE getESS_ACTIVATION_DATA()->is_right_lane_bound_crossable
    #define I_ESS_IS_RIGHT_LANE_DRIVABLE getESS_ACTIVATION_DATA()->is_right_lane_drivable
    #define I_ESS_ADJ_LANE_TYPE_LEFT getESS_ACTIVATION_DATA()->adj_lane_type_left
    #define I_ESS_ADJ_LANE_TYPE_RIGHT getESS_ACTIVATION_DATA()->adj_lane_type_right
    #define I_ESS_LEFT_LANE_RADIUS_BUMP_M getESS_ACTIVATION_DATA()->left_lane_curve_radius_bump_m
    #define I_ESS_RIGHT_LANE_RADIUS_BUMP_M getESS_ACTIVATION_DATA()->right_lane_curve_radius_bump_m
    #define I_ESS_LEFT_LANE_RADIUS_LOOKA_M getESS_ACTIVATION_DATA()->left_lane_curve_radius_looka_m
    #define I_ESS_RIGHT_LANE_RADIUS_LOOKA_M getESS_ACTIVATION_DATA()->right_lane_curve_radius_looka_m
    #define I_ESS_EGO_CURVE_RADIUS_BUMP_M getESS_ACTIVATION_DATA()->ego_curve_radius_bump_m
    #define I_ESS_EGO_CURVE_RADIUS_LOOKA_M getESS_ACTIVATION_DATA()->ego_curve_radius_looka_m
    #define I_ESS_DISTANCE_TO_LEFT_RE_CM getESS_ACTIVATION_DATA()->dist_left_re_cm
    #define I_ESS_DISTANCE_TO_RIGHT_RE_CM getESS_ACTIVATION_DATA()->dist_right_re_cm
    /*OBEN Collision Target*/
    #define O_COLLISION_TARGET_CLASSIFICATION getCOLLISION_TARGET_INFO()->classification
    #define O_COLLISION_TARGET_TRACK_ID getCOLLISION_TARGET_INFO()->track_id
    #define O_IS_SEEN_BY_FRONT_CAMERA getCOLLISION_TARGET_INFO()->is_seen_by_front_camera
    #define O_COLLISION_TARGET_LENGTH_CM getCOLLISION_TARGET_INFO()->box.length_cm
    #define O_COLLISION_TARGET_REL_HEADING_ANGLE_RAD getCOLLISION_TARGET_INFO()->box.orientation_mrad * MTLI_MRAD_TO_RAD_F32
    #define O_IS_COLLISION_TARGET_LOST getCOLLISION_TARGET_INFO()->is_collision_target_lost
    #define O_DISTANCE_TO_COLLISION_CM getCOLLISION_TARGET_INFO()->distance_to_collision_cm
    #define O_TIME_TO_COLLISION getCOLLISION_TARGET_INFO()->time_to_collision_ms
    #define O_COLLISION_TARGET_LAT_SPEED_CMPS getCOLLISION_TARGET_INFO()->lat_speed_cmps
    #define O_COLLISION_TARGET_OVERLAP_LEFT_CM getCOLLISION_TARGET_INFO()->overlap_left_cm
    #define O_COLLISION_TARGET_OVERLAP_RIGHT_CM getCOLLISION_TARGET_INFO()->overlap_right_cm

    /*Free path data*/
    #define I_TIME_TO_COLLISION_MS getAES_ESS_FREE_PATH()->time_to_collision_ms
    #define I_TRGT_LAT_DST_TO_LEFT_AT_EGO_CM getAES_ESS_FREE_PATH()->trgt_lat_dst_to_left_at_ego_cm
    #define I_TRGT_LAT_DST_TO_RIGHT_AT_EGO_CM getAES_ESS_FREE_PATH()->trgt_lat_dst_to_right_at_ego_cm
    #define I_TRGT_LAT_DST_TO_LEFT_AT_COL_CM getAES_ESS_FREE_PATH()->trgt_lat_dst_to_left_at_col_cm
    #define I_TRGT_LAT_DST_TO_RIGHT_AT_COL_CM getAES_ESS_FREE_PATH()->trgt_lat_dst_to_right_at_col_cm
    #define I_STEERING_OFFSET_TO_LEFT_CM getAES_ESS_FREE_PATH()->steering_offset_to_left_cm
    #define I_STEERING_OFFSET_TO_RIGHT_CM getAES_ESS_FREE_PATH()->steering_offset_to_right_cm
    #define I_FREE_PATH_TO_LEFT_CM getAES_ESS_FREE_PATH()->free_path_to_left_cm
    #define I_FREE_PATH_TO_RIGHT_CM getAES_ESS_FREE_PATH()->free_path_to_right_cm
    #define I_TARGET_CLASSIFICATION getAES_ESS_FREE_PATH()->target_classification
    #define I_STEERING_ALLOWED_IN_LANE getAES_ESS_FREE_PATH()->steering_allowed_in_lane
#endif

/*EFUL parameters*/
#define P_ESS_VEH_LOWER_IN_KMPH g_worker_cfg.cfg_eful.veh_lower_in_kmph
#define P_ESS_VEH_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.veh_higher_in_kmph
#define P_ESS_BIKE_LOWER_IN_KMPH g_worker_cfg.cfg_eful.bike_lower_in_kmph
#define P_ESS_BIKE_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.bike_higher_in_kmph
#define P_ESS_VRU_LOWER_IN_KMPH g_worker_cfg.cfg_eful.vru_lower_in_kmph
#define P_ESS_VRU_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.vru_higher_in_kmph
#define P_ESS_VEH_REL_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.veh_rel_higher_in_kmph
#define P_ESS_BIKE_REL_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.bike_rel_higher_in_kmph
#define P_ESS_PD_ABS_REL_ANGLE_DEG g_worker_cfg.cfg_eful.pd_abs_rel_angle_max_th_deg
#define P_ESS_BICYCLE_ABS_REL_ANGLE_DEG g_worker_cfg.cfg_eful.bicyc_abs_rel_angle_max_th_deg
#define P_ESS_TARGET_PASSED_TIME_MS g_worker_cfg.cfg_eful.time_since_dtc_zero_thresh_ms
#define P_ESS_OVRL_STRTRQ_NM g_worker_cfg.cfg_eful.ovrl_str_trq_th_10th_Nm * 0.1F
#define P_ESS_OVRL_THROTTLE_POS_PCNT g_worker_cfg.cfg_eful.ovrl_throttle_pos_th_dpcnt * 0.1F
#define P_ESS_HANDSOFF_MAX_THRS_MS g_worker_cfg.cfg_eful.handsoff_max_thrs_ms
#define P_ESS_OVRL_BRAKE_PEDAL_POS_PCNT g_worker_cfg.cfg_eful.ovrl_brake_pedal_pos_th_pcnt
#define P_ESS_COLL_TRGT_LOST_STBY_TIME_MS g_worker_cfg.cfg_eful.coll_trgt_lost_stby_time_ms
#define P_ESS_AES_MIN_REAR_TG_MS g_worker_cfg.cfg_eful.rear_adj_obj_time_gap_min_ms
#define P_ESS_AES_MIN_REAR_TTC_MS g_worker_cfg.cfg_eful.rear_adj_obj_ttc_min_ms
#define P_ESS_AES_MIN_FRONT_TG_MS g_worker_cfg.cfg_eful.front_adj_obj_time_gap_min_ms
#define P_ESS_AES_MIN_FRONT_TTC_MS g_worker_cfg.cfg_eful.front_adj_obj_ttc_min_ms
#define P_ESS_AES_ONCOMING_ADJ_LANE_OBJ_TTC_MS g_worker_cfg.cfg_eful.oncoming_adj_lane_obj_ttc_ms
#define P_DEC_TIME_DRIVER_OVERRULE_MS g_worker_cfg.cfg_eful.dec_time_driver_overrule_ms
// Head On
#define P_ESS_AES_HEAD_ON_VEH_LOWER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_lower_in_kmph
#define P_ESS_AES_HEAD_ON_VEH_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_higher_in_kmph
#define P_ESS_AES_HEAD_ON_VEH_STABLE_DTC_IN_M g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_stable_dtc_in_m
#define P_ESS_AES_HEAD_ON_VEH_STABLE_DTC_OUT_M g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_stable_dtc_out_m
#define P_ESS_AES_HEAD_ON_VEH_HEADING_ANGLE_IN_DEG g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_angle_in_deg
#define P_ESS_AES_HEAD_ON_VEH_LAT_VEL_IN_MPS g_worker_cfg.cfg_eful.headon_cfg.head_on_veh_lat_vel_in_mps
#define P_ESS_AES_HEAD_ON_BIKE_LOWER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_bike_lower_in_kmph
#define P_ESS_AES_HEAD_ON_BIKE_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_bike_higher_in_kmph
#define P_ESS_AES_HEAD_ON_BIKE_STABLE_DTC_IN_M g_worker_cfg.cfg_eful.headon_cfg.head_on_bike_stable_dtc_in_m
#define P_ESS_AES_HEAD_ON_VRU_LOWER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_vru_lower_in_kmph
#define P_ESS_AES_HEAD_ON_VRU_HIGHER_IN_KMPH g_worker_cfg.cfg_eful.headon_cfg.head_on_vru_higher_in_kmph
#define P_ESS_AES_HEAD_ON_PD_STABLE_DTC_IN_M g_worker_cfg.cfg_eful.headon_cfg.head_on_pd_stable_dtc_in_m
#define P_ESS_AES_HEAD_ON_BICYCLE_STABLE_DTC_IN_M g_worker_cfg.cfg_eful.headon_cfg.head_on_bicyc_stable_dtc_in_m
#define P_ESS_AES_HEADON_PD_ABS_REL_ANGLE_DEG g_worker_cfg.cfg_eful.headon_cfg.pd_abs_rel_angle_max_th_deg
#define P_ESS_AES_MAX_HEADING_ALIGN_THRS_10th_SEC g_worker_cfg.cfg_eful.aes_max_heading_align_thrs_10th_sec

/*ESPL parameters*/
#define P_AES_MAX_LAT_ACC_CMPS2 g_worker_cfg.cfg_eful.cfg_espl.aes_max_lat_acc_dmps2
#define P_AES_DIST_TO_BD_TRHRS_CM g_worker_cfg.cfg_eful.cfg_espl.adj_lane_safety_margin_dm
#define P_AES_HEADING_ANGLE_TOLERENCE_10TH_MRAD g_worker_cfg.cfg_espl.aes_cap_angle_tol_10th_mrad
#define P_AES_LATERAL_OFFSET_PLAN_TRAJ_CM g_worker_cfg.cfg_espl.aes_lat_offset_plan_traj_tol_cm
#define P_ESS_HEADING_ANGLE_TOLERENCE_10TH_MRAD g_worker_cfg.cfg_espl.ess_cap_angle_tol_10th_mrad
#define P_ESS_LATERAL_OFFSET_PLAN_TRAJ_CM g_worker_cfg.cfg_espl.ess_lat_offset_plan_traj_tol_cm
#define P_AES_MAX_LAT_ACC_MPS2            g_worker_cfg.cfg_espl.aes_max_lat_acc_dmps2 * 0.1F
#define P_AES_DIST_TO_BD_TRHRS_CM         g_worker_cfg.cfg_espl.adj_lane_safety_margin_dm * 10.0F
#define P_AES_HEADING_ALIGN_DTC_CM        g_worker_cfg.cfg_eful.aes_heading_align_dtc_cm
#define P_AES_HEADING_ALIGN_LAT_DIST_CM        g_worker_cfg.cfg_eful.aes_heading_align_lat_dist_cm
#define P_AES_TTC_STEER_MAX_LAT_ACC_MPS2  g_worker_cfg.cfg_eful.aes_ttc_steer_max_lat_accl_mps2
#define P_AES_MAX_JERK_MPS3               g_worker_cfg.cfg_eful.aes_ttc_steer_max_jerk_mps3
#define P_AES_DRIVER_OPPORTUNITY_BUFFER_S g_worker_cfg.cfg_eful.aes_max_silent_buffer_time_s
#define P_AES_Safety_Distance_VRU_CM      g_worker_cfg.cfg_eful.safety_dist_vru_cm
#define P_AES_Safety_Distance_VEH_CM      g_worker_cfg.cfg_eful.safety_dist_veh_cm
#define P_AES_Safety_Distance_BIKE_CM     g_worker_cfg.cfg_eful.safety_dist_bike_cm

/*ESS calibration parameters*/
#define P_ESS_OVRL_STRTRQ_MNM 2500                               // SyGLO_3626
#define P_ESS_OVRL_TRHOTTLE_POS_DPCNT 500                        // SyGLO_3690
#define P_ESS_OVRL_BRAKING_PEDAL_POS_DPCNT 850                   // SyGLO_3841
#define P_ESS_DRIVER_DIRECTION_ANGLE_THRESHOLD_DDEG 100          // SyGLO_3755
#define P_ESS_DRIVER_DIRECTION_STEER_SPEED_THRESHOLD_DDEGPS 800  // SyGLO_3756
#define P_ESS_TARGET_PASSED_TIME_S 0.5                           // SyGLO_3627
#define P_ESS_VEL_LOWERIN_KPH 50                                 // SyGLO_3628
#define P_ESS_VEL_LOWEROUT_KPH 48                                // SyGLO_3783
#define P_ESS_VEL_HIGHERIN_KPH 80                                // SyGLO_3629
#define P_ESS_VEL_HIGHEROUT_KPH 82                               // SyGLO_3784
#define P_ESS_MIN_LANE_WIDTH_MM 3700                             // SyGLO_3630
#define P_ESS_MIN_LANE_WIDTH_OUT_MM (g_worker_cfg.cfg_eful.lanewidth_min_out_cm * MTLI_CM_TO_MM_F32) // SyGLO_3785
#define P_ESS_MAX_LANE_WIDTH_MM 5300                             // SyGLO_3631
#define P_ESS_MAX_LANE_WIDTH_OUT_MM (g_worker_cfg.cfg_eful.lanewidth_max_in_cm * MTLI_CM_TO_MM_F32) // SyGLO_3786
#define P_MIN_CURVE_RADIUS_OUT_M 475                             // SyGLO_3787
#define P_ESS_EVASIVE_PATH_OVERSHOOT_MM 300                      // SyGLO_3632
#define P_ESS_HEADING_ANGLE_TOLERANCE_MRAD 87.3                  // SyGLO_3704
#define P_ESS_LATERAL_OFFSET_PLAN_TRAJ_MM 2000                   // SyGLO_3705
#define P_ESS_HANDSOFF_MAX_THRESHOLD_S 5                         // SyGLO_3840
#define P_KEEP_COLLISION_TARGET_POS_TIME_S 1                     // SyGLO_3850
#define P_ESS_LANE_SAFETY_MARGIN_CM -30                          // SyGLO_3851
#define T_ESS_MIN_FRONT_TTC_S 5                                  // SYGLO_3893
#define T_ESS_MIN_REAR_TTC_S 5                                   // SYGLO_3894
#define T_ESS_MIN_FRONT_TG_S 2                                   // SYGLO_3895
#define T_ESS_MIN_REAR_TG_S 2                                    // SYGLO_3896
#define T_ESS_SUPPORT_START_MAX_S 5                              // SYGLO_3906
#define P_ESS_TARGET_PASSED_TIME_CYCLE (P_ESS_TARGET_PASSED_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_ESS_HANDSOFF_MAX_THRESHOLD_CYCLE (P_ESS_HANDSOFF_MAX_THRESHOLD_S / DASTE_EXECUTION_TIME_S)
#define P_KEEP_COLLISION_TARGET_POS_TIME_CYCLE (P_KEEP_COLLISION_TARGET_POS_TIME_S / DASTE_EXECUTION_TIME_S)
#define P_ELMO_ESS_MIN_DRV_LANE_WIDTH_THRS_CM g_worker_cfg.cfg_elmo02.ess_specific_cfg.min_drivable_lane_width_thrs_cm

/*ROMO Signals*/
#define O_ADJ_LANE_TYPE_LEFT getROAD_MODEL()->adj_lane_type_left
#define O_ADJ_LANE_TYPE_RIGHT getROAD_MODEL()->adj_lane_type_right
#define O_ROMO_STABLE_EGO_LANE_WIDTH_CM getROAD_MODEL()->stable_ego_lane_width_cm
#define O_DRIVING_SIDE getROAD_MODEL()->driving_side
#define O_HOST_LANE_TYPE getROAD_MODEL()->host_lane_type
#define O_FASTER_LANE_SIDE getROAD_MODEL()->faster_lane_side
// Road Barrier Left
#define O_LANE_MARKER_TYPE_RBL getROAD_MODEL()->boundaries[0].type
#define O_LANE_MARKER_ORIGIN_RBL getROAD_MODEL()->boundaries[0].origin
#define O_LANE_MARKER_LatPos_RBL getROAD_MODEL()->boundaries[0].polynomial.d
// Left Left Boundary
#define O_LANE_MARKER_TYPE_LL getROAD_MODEL()->boundaries[2].type
#define O_DETECT_END_LL getROAD_MODEL()->boundaries[2].detect_end_m
#define O_DETECT_START_LL getROAD_MODEL()->boundaries[2].detect_start_m
#define O_LANE_QUALITY_LL getROAD_MODEL()->boundaries[2].quality
#define O_LANE_MARKER_ORIGIN_LL getROAD_MODEL()->boundaries[2].origin
#define O_LANE_MARKER_LatPos_LL getROAD_MODEL()->boundaries[2].polynomial.d
// Left Boundary
#define O_LANE_MARKER_TYPE_L getROAD_MODEL()->boundaries[3].type
#define O_LANE_MARKER_ORIGIN_L getROAD_MODEL()->boundaries[3].origin
#define O_LANE_MARKER_LatPos_L getROAD_MODEL()->boundaries[3].polynomial.d
#define O_DETECT_END_L getROAD_MODEL()->boundaries[3].detect_end_m
#define O_DETECT_START_L getROAD_MODEL()->boundaries[3].detect_start_m
#define O_LANE_QUALITY_L getROAD_MODEL()->boundaries[3].quality
// Right Boundary
#define O_LANE_MARKER_TYPE_R getROAD_MODEL()->boundaries[4].type
#define O_LANE_MARKER_ORIGIN_R getROAD_MODEL()->boundaries[4].origin
#define O_LANE_MARKER_LatPos_R getROAD_MODEL()->boundaries[4].polynomial.d
#define O_DETECT_END_R getROAD_MODEL()->boundaries[4].detect_end_m
#define O_DETECT_START_R getROAD_MODEL()->boundaries[4].detect_start_m
#define O_LANE_QUALITY_R getROAD_MODEL()->boundaries[4].quality
// Right Right Boundary
#define O_LANE_MARKER_TYPE_RR getROAD_MODEL()->boundaries[5].type
#define O_DETECT_END_RR getROAD_MODEL()->boundaries[5].detect_end_m
#define O_DETECT_START_RR getROAD_MODEL()->boundaries[5].detect_start_m
#define O_LANE_QUALITY_RR getROAD_MODEL()->boundaries[5].quality
#define O_LANE_MARKER_LatPos_RR getROAD_MODEL()->boundaries[5].polynomial.d
#define O_LANE_MARKER_ORIGIN_RR getROAD_MODEL()->boundaries[5].origin
// Road Barrier Right
#define O_LANE_MARKER_TYPE_RBR getROAD_MODEL()->boundaries[7].type
#define O_LANE_MARKER_ORIGIN_RBR getROAD_MODEL()->boundaries[7].origin
#define O_LANE_MARKER_LatPos_RBR getROAD_MODEL()->boundaries[7].polynomial.d
// Road Events
#define O_EXIT_START_M getROAD_MODEL()->road_event_list.highway_exit_ahead.exit_start_m
#define O_EXIT_DIRECTION getROAD_MODEL()->road_event_list.highway_exit_ahead.exit_direction
#define O_INTERSECTION_AHEAD_TYPE getROAD_MODEL()->road_event_list.intersection_ahead.intersection_ahead_type
#define O_INTERSECTION_START_M getROAD_MODEL()->road_event_list.intersection_ahead.intersection_start_m
#define O_EXIT_START (static_cast<u16>(getROAD_MODEL()->road_event_list.highway_exit_ahead.exit_start_m))
#define D_TRAC_CURVE_START_M (static_cast<u16>(getROAD_MODEL()->road_event_list.curves_ahead[0].curve_start_m))
#define D_TRAC_CURVE_END_M (static_cast<u16>(getROAD_MODEL()->road_event_list.curves_ahead[0].curve_end_m))
#define O_EXIT_SPEED_LIMIT getROAD_MODEL()->road_event_list.highway_exit_ahead.speed_limit_data.speed_limit
#define O_EXIT_CURVE_CURVATURE getROAD_MODEL()->road_event_list.highway_exit_ahead.curve.curvature
#define O_EXIT_CURVE_START_M getROAD_MODEL()->road_event_list.highway_exit_ahead.curve.curve_start_m
#define O_EXIT_CURVE_END_M getROAD_MODEL()->road_event_list.highway_exit_ahead.curve.curve_end_m
#define O_EXIT_IS_CALCULATED_ROUTE getROAD_MODEL()->road_event_list.highway_exit_ahead.is_calculated_route
#define O_ROAD_MODEL_CURVE_COUNT getROAD_MODEL()->road_event_list.curve_count

/*ROMO params*/
#define P_ROMO_MIN_LANEWIDTH g_worker_cfg.cfg_romo.lane_width_check_config.min_lane_width_cm
#define P_ROMO_MAX_LANEWIDTH g_worker_cfg.cfg_romo.lane_width_check_config.max_lane_width_cm
#define P_PACC_MAX_SL_INTERSECTION_KPH g_worker_cfg.cfg_romo.road_events_config.max_sl_for_intersections_kph
// #define P_ROMO_VIRTUAL_LINE_OFFSET g_worker_cfg.cfg_romo.lane_reconstruct_config.min_offset_of_virtual_cm
#define P_ROMO_VIRTUAL_LINE_OFFSET 0.2   // SyGLO_4073, meters
#define P_ROMO_BOUNDARY_TO_HOST_POS 0.4  // SyGLO_4079, meters
#define P_ROMO_WIDE_RD_MIN_WDTH_CM      g_worker_cfg.cfg_romo.lane_reconstruct_config.wide_rd_min_wdth_cm
#define P_ROMO_WIDE_RD_MAX_WDTH_CM      g_worker_cfg.cfg_romo.lane_reconstruct_config.wide_rd_max_wdth_cm
#define P_ROMO_WIDE_RD_ENTER_MIN_WDTH_CM g_worker_cfg.cfg_romo.lane_reconstruct_config.wide_rd_enter_min_wdth_cm
#define P_ROMO_WIDE_RD_ENTER_MAX_WDTH_CM g_worker_cfg.cfg_romo.lane_reconstruct_config.wide_rd_enter_max_wdth_cm
#define P_ROMO_ENABLE_WIDE_RD_DET g_worker_cfg.cfg_romo.lane_reconstruct_config.enable_wide_rd_det
#define P_ELONG_THRS_PCNT g_worker_cfg.cfg_romo.lane_reconstruct_config.elongate_thrs_pcnt
#define P_STRAIGHT_ROAD_RADIUS_M g_worker_cfg.cfg_romo.lane_reconstruct_config.straight_road_min_radius_m

/* ROMO debug signals*/
#if (ROMO_W_ENABLE == F_DAS_ON)
    #define D_INTERSECTION_CONDITIONS_FULLFILLED getROMO_DBG_DATA().intersection_conditions_fulfilled
#endif

/*VEFO Params*/                      
#define P_VEH_FOLLOW_MAX_IN_KPH                   g_worker_cfg.cfg_elmo02.lcs_specific_cfg.max_speed_vehi_follow_act_kph
#define P_VEH_FOLLOW_MAX_KPH                  g_worker_cfg.cfg_alfu.lcs_cfg.preproc.lane_recognition.vefo_speed_deact_thresh_kmph
#define P_VEH_FOLLOW_OVRLTRQ_NM               3U
#define P_VEH_FOLLOW_STR_WHEEL_ANG_DEG        55U
#define P_LONG_LANEENRICH_WITH_LANES_M        70U
#define P_LAT_LANEENRICH_ENTRY_TARGET_POS_M   1.0F
#define P_LAT_LANEENRICH_ENTRY_TARGET_VEL_KPH 1.08F

/*BOFU Signals*/
#define O_HIGHWAY_EXIT_POSITION getLANE_BOUNDARIES()->highway_exit_location

/*OBEN Signals*/
#define O_TRG_REL_SPEED_CMPS getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].rel_speed_cmps
#define O_TRG2_REL_SPEED_CMPS getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].rel_speed_cmps
#define O_TRG_REAR_CENTER_POINT_X_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].rear_center_point.x_cm
#define O_TRG_REAR_CENTER_POINT_Y_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].rear_center_point.y_cm
#define O_TRG2_REAR_CENTER_POINT_X_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].rear_center_point.x_cm
#define O_TRG2_REAR_CENTER_POINT_Y_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].rear_center_point.y_cm
#define O_TRG_ANGLE_ORIENTATION_EGO_PATH_DDEC \
    getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].angle_orientation_ego_path_ddeg
#define O_TRG_DIST_TO_EGO_LANE_LEFT_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].dist_to_ego_lane_left_line_cm
#define O_TRG_DIST_TO_EGO_LANE_RIGHT_CM \
    getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].dist_to_ego_lane_right_line_cm
#define O_TRG2_ANGLE_ORIENTATION_EGO_PATH_DDEC \
    getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].angle_orientation_ego_path_ddeg
#define O_TRG2_DIST_TO_EGO_LANE_LEFT_CM getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].dist_to_ego_lane_left_line_cm
#define O_TRG2_DIST_TO_EGO_LANE_RIGHT_CM \
    getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].dist_to_ego_lane_right_line_cm
#define O_TRG_TTC_MS (getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].time_to_collision_s * MTLI_SEC_TO_MSEC_F32)
#define O_TRG2_TTC_MS (getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].time_to_collision_s * MTLI_SEC_TO_MSEC_F32)
#define O_IS_TRG_ONCOMING getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].is_oncoming
#define O_IS_TRG_ONCOMING_LATERAL getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].is_oncoming_lateral
#define O_TRG_LANE_ASSIGNMENT getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[0].lane_assignment
#define O_IS_TRG2_ONCOMING getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].is_oncoming
#define O_IS_TRG2_ONCOMING_LATERAL getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].is_oncoming_lateral
#define O_TRG2_LANE_ASSIGNMENT getDYN_OBJ_ENRICHMENT_LIST()->object_enrichment[1].lane_assignment

bool isAnyTargetOncomingLateralEgo();
#define O_IS_ANY_TRG_ONCOMING_LATERAL_EGO isAnyTargetOncomingLateralEgo()
#define O_IS_ONCOMING_OBJ_PRESENT isAnyTargetOncomingLateralEgo()
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
#define O_OBST_TTC_MS getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].time_to_collision_s *MTLI_SEC_TO_MSEC_F32
#define O_OBST_POS_X_CM getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].ca_pos.x_cm
#define O_OBST_POS_Y_CM getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].ca_pos.y_cm
#define O_OBST_DIST_TO_EGO_LANE_LEFT_CM getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].dist_to_ego_lane_left_line_cm
#define O_OBST_DIST_TO_EGO_LANE_RIGHT_CM \
    getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].dist_to_ego_lane_right_line_cm
#define CONSTRUCTION_AREA_OBJECT_TYPE getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[0].ca_obj_type
#define O_OBST_TTC_MS_2 getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[1].time_to_collision_s *MTLI_SEC_TO_MSEC_F32
#define O_OBST_POS_X_CM_2 getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[1].ca_pos.x_cm
#define O_OBST_DIST_TO_EGO_LANE_LEFT_CM_2 \
    getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[1].dist_to_ego_lane_left_line_cm
#define O_OBST_DIST_TO_EGO_LANE_RIGHT_CM_2 \
    getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[1].dist_to_ego_lane_right_line_cm
#define CONSTRUCTION_AREA_OBJECT_TYPE_2 getCA_OBJ_ENRICHMENT_LIST()->ca_obj_enrichment[1].ca_obj_type
#endif /*F_AD_CONSTRUCTION_AREA*/

/*T2TF output signals*/
#define O_RIGHT_LANE_CHANGE_REL_SPEED_KPH \
    getDYNAMIC_OBJECT_LIST()->objects[0].vel_with_covar_matrix.rel_x_cmps *MTLI_CMPS_TO_KPH_F32
#define O_RIGHT_LANE_CHANGE_REL_SPEED_KPH_2 \
    getDYNAMIC_OBJECT_LIST()->objects[1].vel_with_covar_matrix.rel_x_cmps *MTLI_CMPS_TO_KPH_F32
#define O_RIGHT_LANE_CHANGE_VELOCITY_KPH \
    getDYNAMIC_OBJECT_LIST()->objects[0].vel_with_covar_matrix.abs_x_cmps *MTLI_CMPS_TO_KPH_F32
#define O_RIGHT_LANE_CHANGE_VELOCITY_KPH_2 \
    getDYNAMIC_OBJECT_LIST()->objects[1].vel_with_covar_matrix.abs_x_cmps *MTLI_CMPS_TO_KPH_F32
#define O_TARGET_CLASSIFICATION getDYNAMIC_OBJECT_LIST()->objects[0].classification_info.classification
#define O_DYN_OBJ_ELEMENT_COUNT getDYNAMIC_OBJECT_LIST()->element_count
#define O_TRG_OBJECT_AGE_MS getDYNAMIC_OBJECT_LIST()->objects[0].track.object_age_ms
#define O_TRG2_OBJECT_AGE_MS getDYNAMIC_OBJECT_LIST()->objects[1].track.object_age_ms
#define O_TRG_POS_LATERAL_CM (u16) MTLI_AbsSatSi16(getDYNAMIC_OBJECT_LIST()->objects[0].box.pos_with_covar_matrix.y_cm)
#define O_TRG_ORIENTATION_RAD getDYNAMIC_OBJECT_LIST()->objects[0].box.orientation_mrad *MTLI_MRAD_TO_RAD_F32
#define O_DYNAMIC_OBJECT_LIST_COUNT getDYNAMIC_OBJECT_LIST()->num_objects

/*LOTR Signals*/
#if (F_AD_LONG_TARGETS == F_DAS_ON)
    #define O_PRIMARY_TARGET_CLASSIFICATION getLONG_TARGETS()->primary_target.classification
    #define O_PRIMARY_TARGET_ID getLONG_TARGETS()->primary_target.extended_info.id
    #define O_DETECTION_OBJECT_NOT_YET_SELECTED getLONG_TARGETS()->unselected_slower_obj_ahead
    #define O_DETECTION_OBJECT_IN_EGO_LANE getLONG_TARGETS()->obj_detected_in_ego_lane
    #define O_TRG_ABS_SPEED_LONG_KPH (getLONG_TARGETS()->primary_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_TRG_REL_SPEED_LONG_KPH (getLONG_TARGETS()->primary_target.vel.rel_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_TRG_DIST_LONG_M (getLONG_TARGETS()->primary_target.pos.x_cm * MTLI_CM_TO_M_F32)
    #define O_TRG_DIST_LAT_M (getLONG_TARGETS()->primary_target.pos.y_cm * MTLI_CM_TO_M_F32)
    #define O_TRG_DIST_TO_BUMPER_M (getLONG_TARGETS()->primary_target.distance_to_bumper_cm * MTLI_CM_TO_M_F32)
    #define O_TARGET_SPEED_LONG_KPH (getLONG_TARGETS()->primary_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_TARGET_SPEED_LAT_KPH (getLONG_TARGETS()->primary_target.vel.abs_y_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_PRIMARY_TARGET getLONG_TARGETS()->primary_target.is_selected
    #define O_TRG_MOTION_TYPE getLONG_TARGETS()->primary_target.motion_type
    #define O_TRG_ACCEL_LONG_MPS2 (getLONG_TARGETS()->primary_target.accel.x_cmps2 * MTLI_CM_TO_M_F32)
    #define O_LANE_CHANGE_TARGET getLONG_TARGETS()->lane_change_target.is_selected
    #define O_LANE_CHANGE_TARGET_VEL_ABS_X_KPH (getLONG_TARGETS()->lane_change_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_LANE_CHANGE_TARGET_VEL_REL_X_KPH (getLONG_TARGETS()->lane_change_target.vel.rel_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_UTP_TRG (getLONG_TARGETS()->undertake_target.is_selected)
    #define O_UTP_TRG_ABS_SPEED_LONG_KPH (getLONG_TARGETS()->undertake_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_UTP_TRG_REL_SPEED_LONG_KPH (getLONG_TARGETS()->undertake_target.vel.rel_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_UTP_TRG_DIST_LONG_M (getLONG_TARGETS()->undertake_target.pos.x_cm * MTLI_CM_TO_M_F32)
    #define O_UTP_TRG_DIST_TO_BUMPER_M (getLONG_TARGETS()->undertake_target.distance_to_bumper_cm * MTLI_CM_TO_M_F32)
    #define O_UNDERTAKE_TARGET_TTC_S MTLI_MinF32(20, -getLONG_TARGETS()->undertake_target.distance_to_bumper_cm / MTLI_MinF32(getLONG_TARGETS()->undertake_target.vel.rel_x_cmps, -0.0001))
    #define O_SIMULT_LANE_CHANGE getLONG_TARGETS()->primary_target.simult_lane_change
    #define O_LONG_TARGETS_TIMESTAMP_US getLONG_TARGETS()->timestamp_us
    // Right Lane Change Target
    #define O_IS_RIGHT_LANE_CHANGE_TARGET_SLECTED getLONG_TARGETS()->right_lane_change_target.is_selected
    #define O_RIGHT_LANE_CHANGE_TARGET_TTC_S getLONG_TARGETS()->right_lane_change_target.extended_info.time_to_collision_s
    #define O_RIGHT_LANE_CHANGE_TARGET_SPEED_LONG_KPH \
        getLONG_TARGETS()->right_lane_change_target.vel.abs_x_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_RIGHT_LANE_CHANGE_TARGET_SPEED_LAT_KPH \
        getLONG_TARGETS()->right_lane_change_target.vel.abs_y_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_RIGHT_LANE_CHANGE_TARGET_REL_SPEED_LONG_KPH \
        getLONG_TARGETS()->right_lane_change_target.vel.rel_x_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_RIGHT_LANE_CHANGE_TARGET_REL_SPEED_LAT_KPH \
        getLONG_TARGETS()->right_lane_change_target.vel.rel_y_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_RIGHT_LANE_CHANGE_TARGET_DIST_LONG_M getLONG_TARGETS()->right_lane_change_target.pos.x_cm *MTLI_CM_TO_M_F32
    // Left Lane Change Target
    #define O_IS_LEFT_LANE_CHANGE_TARGET_SLECTED getLONG_TARGETS()->left_lane_change_target.is_selected
    #define O_LEFT_LANE_CHANGE_TARGET_TTC_S getLONG_TARGETS()->left_lane_change_target.extended_info.time_to_collision_s
    #define O_LEFT_LANE_CHANGE_TARGET_SPEED_LONG_KPH \
        getLONG_TARGETS()->left_lane_change_target.vel.abs_x_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_LEFT_LANE_CHANGE_TARGET_SPEED_LAT_KPH \
        getLONG_TARGETS()->left_lane_change_target.vel.abs_y_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_LEFT_LANE_CHANGE_TARGET_REL_SPEED_LONG_KPH \
        getLONG_TARGETS()->left_lane_change_target.vel.rel_x_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_LEFT_LANE_CHANGE_TARGET_REL_SPEED_LAT_KPH \
        getLONG_TARGETS()->left_lane_change_target.vel.rel_y_cmps *MTLI_CMPS_TO_KPH_F32
    #define O_LEFT_LANE_CHANGE_TARGET_DIST_LONG_M getLONG_TARGETS()->left_lane_change_target.pos.x_cm *MTLI_CM_TO_M_F32
    #define O_PED_DIST_TO_BUMPER_M (getLONG_TARGETS()->pedestrian_target.distance_to_bumper_cm * MTLI_CM_TO_M_F32)
    #define O_PED_ABS_SPEED_LONG_KPH (getLONG_TARGETS()->pedestrian_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_PED_REL_SPEED_LONG_KPH (getLONG_TARGETS()->pedestrian_target.vel.rel_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_PED_DIST_LONG_M (getLONG_TARGETS()->pedestrian_target.pos.x_cm * MTLI_CM_TO_M_F32)
    #define O_PED_TRGT_SPEED_LONG_KPH (getLONG_TARGETS()->pedestrian_target.vel.abs_x_cmps * MTLI_CMPS_TO_KPH_F32)
    #define O_PEDESTRIAN_TARGET getLONG_TARGETS()->pedestrian_target.is_selected
    #define O_PED_MOTION_TYPE getLONG_TARGETS()->pedestrian_target.motion_type
    #define O_PED_ACCEL_LONG_MPS2 (getLONG_TARGETS()->pedestrian_target.accel.x_cmps2 * MTLI_CM_TO_M_F32)
    #define O_CNSTR_OBJ_DIST_TO_BUMPER_M \
        (getLONG_TARGETS()->construction_area_target.distance_to_bumper_cm * MTLI_CM_TO_M_F32)
    #define O_CNSTR_OBJ_DIST_LONG_M \
        (getLONG_TARGETS()->construction_area_target.extended_info.ca_pos.x_cm * MTLI_CM_TO_M_F32)
    #define O_CNSTR_OBJECT getLONG_TARGETS()->construction_area_target.is_selected
    #define O_TRG_REL_SPEED_LONG_MPS (getLONG_TARGETS()->primary_target.vel.rel_x_cmps * 0.01F)
    #define O_TRG_REL_SPEED_LONG_CMPS (getLONG_TARGETS()->primary_target.vel.rel_x_cmps)
    #define O_TRG_ABS_SPEED_LONG_MPS (getLONG_TARGETS()->primary_target.vel.abs_x_cmps * 0.01F)
    #define O_TRG_ABS_SPEED_LONG_CMPS (getLONG_TARGETS()->primary_target.vel.abs_x_cmps)
    #define O_TRG_DIST_TO_BUMPER_CM (getLONG_TARGETS()->primary_target.distance_to_bumper_cm)
    #define O_TRG_TTC_S (getLONG_TARGETS()->primary_target.extended_info.time_to_collision_s)
    #define O_LANE_CHANGE_TARGET_TTC_S (getLONG_TARGETS()->left_lane_change_target.extended_info.time_to_collision_s)
#endif /* (F_AD_LONG_TARGETS == F_DAS_ON) */

#if (F_AD_CROSSING_TARGETS == F_DAS_ON)
    // Crossing_target
    #define O_CROSSING_TARGET_SELECTED                      (getCROSSING_TARGET()->track_id != 255)
    #define O_CROSSING_TARGET_PROB                          (getCROSSING_TARGET()->existence_prob_pcnt * 0.01F)
    #define O_CROSSING_TARGET_HAS_COLLISION                 (getEXT_COLLISION_TARGETS()->objects[0].has_collision)
#endif /* (F_AD_CROSSING_TARGETS == F_DAS_ON) */

/*DRSM Signals*/
#define O_RELEVANT_SIDE getDRIVER_STATE_MONITOR()->relevant_side
#define O_DRIVER_MANEUVER_STS getDRIVER_STATE_MONITOR()->driver_maneuver_sts
#define O_MANEUVER_TYPE getDRIVER_STATE_MONITOR()->maneuver_type

/*DRSM pre-overtake Parameters*/
#define P_THR_STR_TRQ_RATE_PREOVT_mNms g_worker_cfg.cfg_drsm.pre_overtake_cfg.str_trq_rate_preovt_thr_mnmps
#define P_THR_DIST_TO_LINE_PREOVT_BLINK_CM g_worker_cfg.cfg_drsm.pre_overtake_cfg.dist_to_line_pre_overtake_thr_cm
#define P_THR_STR_WHL_TRQ_PREOVT_BLINK_mNms g_worker_cfg.cfg_drsm.pre_overtake_cfg.str_whl_trq_pre_overtake_thr_mnm
#define P_PRE_OVT_DEC_TIME_MS g_worker_cfg.cfg_drsm.pre_overtake_cfg.pre_ovt_dec_time_ms
#define P_THR_HANDS_OFF_PREOVT_S g_worker_cfg.cfg_drsm.pre_overtake_cfg.thr_hands_off_preovt_s
#define P_THR_DIST_TO_LINE_PREOVT_NOBLNK_CM \
    g_worker_cfg.cfg_drsm.pre_overtake_cfg.dist_to_line_prev_overtake_no_blinker_thr_cm
#define P_THR_STR_WHL_TRQ_PREOVT_NOBLNKM \
    g_worker_cfg.cfg_drsm.pre_overtake_cfg.str_whl_trq_pre_overtake_no_blinker_thr_mnm
#define P_THR_LAT_SPD_PREOVT_CMPS g_worker_cfg.cfg_drsm.pre_overtake_cfg.lat_spd_pre_overtake_thr_cmps
#define P_TIME_INHIBIT_POST_PRE_OVT_S g_worker_cfg.cfg_alfu.lka_cfg.maneuver_cfg.time_inhibit_post_pre_ovt_s
#define P_TIME_INHIBIT_POST_PRE_OVT_STEPS \
    (MTLI_ConvCeilF32ToU32(static_cast<f32>(P_TIME_INHIBIT_POST_PRE_OVT_S) / DASTE_EXECUTION_TIME_S))
/*DRSM post-overtake Parameters*/
#define P_THR_DIST_TO_LINE_POSTOVT_BLINK_CM \
    g_worker_cfg.cfg_drsm.post_overtake_cfg.dist_to_line_post_overtake_thr_blink_cm
#define P_THR_STR_WHL_TRQ_POSTOVT_BLINK_mNms \
    g_worker_cfg.cfg_drsm.post_overtake_cfg.str_whl_trq_post_overtake_blnk_thr_mnm
#define P_THR_MAX_TIME_NO_OBJ_POSTOVT_S g_worker_cfg.cfg_drsm.post_overtake_cfg.thr_max_time_no_obj_postovt_s
#define P_THR_STR_TRQ_RATE_POSTOVT_mNms g_worker_cfg.cfg_drsm.post_overtake_cfg.str_trq_rate_postovt_thr_mnmps
#define P_POST_OVT_DEC_TIME_MS g_worker_cfg.cfg_drsm.post_overtake_cfg.post_ovt_dec_time_ms
#define P_THR_HANDS_OFF_POSTOVT_S g_worker_cfg.cfg_drsm.post_overtake_cfg.thr_hands_off_postovt_s
#define P_THR_DIST_TO_LINE_POSTOVT_NOBLNK_CM \
    g_worker_cfg.cfg_drsm.post_overtake_cfg.dist_to_line_post_overtake_thr_no_blink_cm
#define P_THR_DIST_TO_LINE_ACTIVATE 30 //SyGLO_5378
#define P_THR_STR_WHL_TRQ_POSTOVT_NOBLNK_mNms g_worker_cfg.cfg_drsm.post_overtake_cfg.str_whl_trq_post_overtake_noblnk_thr_mnm
#define P_THR_LAT_SPD_POSTOVT_CMPS g_worker_cfg.cfg_drsm.post_overtake_cfg.thr_lat_spd_postovt_cmps
#define P_TIME_INHIBIT_POST_POSTOVT_S g_worker_cfg.cfg_alfu.lka_cfg.maneuver_cfg.time_inhibit_post_post_ovt_s
#define P_TIME_INHIBIT_POST_POSTOVT_STEPS \
    (MTLI_ConvCeilF32ToU32(static_cast<f32>(P_TIME_INHIBIT_POST_POSTOVT_S) / DASTE_EXECUTION_TIME_S))
/*DRSM Oncoming Parameters*/
#define P_THR_DIST_TO_LINE_ONC_EVA_BLINK_CM g_worker_cfg.cfg_drsm.oncoming_cfg.thr_dist_to_line_onc_eva_blink_cm
#define P_THR_DIST_TO_LINE_ONC_EVA_NOBLNK_CM g_worker_cfg.cfg_drsm.oncoming_cfg.thr_dist_to_line_onc_eva_noblnk_cm
#define P_THR_HANDS_OFF_ONC_EVA_S g_worker_cfg.cfg_drsm.oncoming_cfg.thr_hands_off_onc_eva_s
#define P_TOLER_PERIOD_ONC_EVA_BLNK_S g_worker_cfg.cfg_drsm.oncoming_cfg.toler_period_onc_eva_blnk_s
#define P_TOLER_PERIOD_ONC_EVA_NOBLNK_S g_worker_cfg.cfg_drsm.oncoming_cfg.toler_period_onc_eva_noblnk_s
#define P_TIME_INHIBIT_POST_ONC_EVA_S g_worker_cfg.cfg_alfu.lka_cfg.maneuver_cfg.time_inhibit_post_onc_eva_s
#define P_TIME_INHIBIT_POST_ONC_EVA_STEPS \
    (MTLI_ConvCeilF32ToU32(static_cast<f32>(P_TIME_INHIBIT_POST_ONC_EVA_S) / DASTE_EXECUTION_TIME_S))

#if (F_AD_MAP_FUSION == F_DAS_ON)
    /*MADE Output Signals*/
    #define O_DISTANCE_TRAVELED_CM                   getDIGITAL_MAP()->distance_traveled_cm
    #define O_OPPOSITE_LANES                         getDIGITAL_MAP()->opposite_lanes
    #define O_TRAFFIC_SIGNS_COUNT                    getDIGITAL_MAP()->traffic_signs_count
    #define O_SPEED_LIMITS_COUNT                     getDIGITAL_MAP()->speed_limits_count
    #define O_STUBS_COUNT                            getDIGITAL_MAP()->stubs_count
    #define O_LANES_SEGMENTS_COUNT                   getDIGITAL_MAP()->lanes_segments_count
    #define O_ROAD_CLASS                             getDIGITAL_MAP()->road_class
    #define O_ROAD_TYPE                              getDIGITAL_MAP()->road_type
    #define O_CURRENT_COUNTRY                        getDIGITAL_MAP()->current_country
    #define O_SPEED_LIMIT_START                      getDIGITAL_MAP()->speed_limit_data[0].speed_limit_start
    #define O_SPEED_LIMIT                            getDIGITAL_MAP()->speed_limit_data[0].speed_limit
    #define O_DIST_TO_START_M                        getDIGITAL_MAP()->lanes_segments[0].dist_to_start_m
    #define O_DIST_TO_END_M                          getDIGITAL_MAP()->lanes_segments[0].dist_to_end_m
    #define O_OUTER_BOUNDARY_TYPE                    getDIGITAL_MAP()->lanes_segments[0].outer_boundary_type
    #define O_NUM_LANES                              getDIGITAL_MAP()->lanes_segments[0].num_lanes
    #define O_STUB_PATH_ID                           getDIGITAL_MAP()->stubs[0].path_id
    #define O_STUB_SUB_PATH_ID                       getDIGITAL_MAP()->stubs[0].sub_path_id
    #define O_STUB_OFFSET_M                          getDIGITAL_MAP()->stubs[0].offset_m
    #define O_STUB_TURN_ANGLE                        getDIGITAL_MAP()->stubs[0].turn_angle
    #define O_STUB_RELATIVE_PROBABILITY              getDIGITAL_MAP()->stubs[0].relative_probability
    #define O_STUB_NO_OF_LANES_IN_DRIVING_DIRECTION  getDIGITAL_MAP()->stubs[0].no_of_lanes_in_driving_direction
    #define O_STUB_NO_OF_LANES_IN_OPPOSITE_DIRECTION getDIGITAL_MAP()->stubs[0].no_of_lanes_in_opposite_direction
    #define O_STUB_FORM_OF_WAY                       getDIGITAL_MAP()->stubs[0].form_of_way
    #define O_STUB_IS_COMPLEX_INTERSECTION           getDIGITAL_MAP()->stubs[0].is_complex_intersection
    #define O_STUB_IS_RIGHT_OF_WAY                   getDIGITAL_MAP()->stubs[0].is_right_of_way
    #define O_STUB_IS_CALCULATED_ROUTE               getDIGITAL_MAP()->stubs[0].is_calculated_route
    #define O_STUB_CLASSIFICATION                    getDIGITAL_MAP()->stubs[0].classification
#endif

// Look Up Tables Parameters
#define P_DIST_USHOOT_ACCEL_PCNT 4
#define P_TIME_BRAKE_CATCHUP_S 1.5F
#define P_MIN_DIST_FOLLOW_TRG_CATCHUP_CM 500

#define  P_LOCK_ON_DIST_TABLE  (std::map<f32, f32> { \
    { (g_worker_cfg.cfg_lotr.lock_on_off_range.ego_speeds_cmps[0] * 0.036f), (g_worker_cfg.cfg_lotr.lock_on_off_range.adp_lock_on_ranges_cm[0] * 0.01f)}, \
    { (g_worker_cfg.cfg_lotr.lock_on_off_range.ego_speeds_cmps[1] * 0.036f), (g_worker_cfg.cfg_lotr.lock_on_off_range.adp_lock_on_ranges_cm[1] * 0.01f)}, \
    { (g_worker_cfg.cfg_lotr.lock_on_off_range.ego_speeds_cmps[2] * 0.036f), (g_worker_cfg.cfg_lotr.lock_on_off_range.adp_lock_on_ranges_cm[2] * 0.01f)}, \
    { (g_worker_cfg.cfg_lotr.lock_on_off_range.ego_speeds_cmps[3] * 0.036f), (g_worker_cfg.cfg_lotr.lock_on_off_range.adp_lock_on_ranges_cm[3] * 0.01f)}, \
    { (g_worker_cfg.cfg_lotr.lock_on_off_range.ego_speeds_cmps[4] * 0.036f), (g_worker_cfg.cfg_lotr.lock_on_off_range.adp_lock_on_ranges_cm[4] * 0.01f)} \
})                                                                 //SyGLO_3384
#define P_LONG_SPD_STEADY_MPS_MAP (std::map<f32, f32> { \
    { g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[0], g_worker_cfg.cfg_trac.v_steady_10th_mps[0] * 0.1}, \
    { g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[1], g_worker_cfg.cfg_trac.v_steady_10th_mps[1] * 0.1}, \
    { g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[2], g_worker_cfg.cfg_trac.v_steady_10th_mps[2] * 0.1}, \
    { g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[3], g_worker_cfg.cfg_trac.v_steady_10th_mps[3] * 0.1}, \
    { g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[4], g_worker_cfg.cfg_trac.v_steady_10th_mps[4] * 0.1}, \
})

#define P_LONG_DISTANCE_STEADY_M_MAP (std::map<f32, f32> { \
    {g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[0], g_worker_cfg.cfg_trac.d_dist_steady_arr_10th_m[0] * 0.1}, \
    {g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[1], g_worker_cfg.cfg_trac.d_dist_steady_arr_10th_m[1] * 0.1}, \
    {g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[2], g_worker_cfg.cfg_trac.d_dist_steady_arr_10th_m[2] * 0.1}, \
    {g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[3], g_worker_cfg.cfg_trac.d_dist_steady_arr_10th_m[3] * 0.1}, \
    {g_worker_cfg.cfg_trac.abs_dist_for_steady_arr_m[4], g_worker_cfg.cfg_trac.d_dist_steady_arr_10th_m[4] * 0.1}, \
})
#if (HODL_W_ENABLE == F_DAS_ON)
#define P_THR_HANDS_OFF_MAP (std::map<f32, u16> { \
    {0.0f,  static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[0] * 10U)}, \
    {10.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[1] * 10U)}, \
    {20.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[2] * 10U)}, \
    {30.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[3] * 10U)}, \
    {40.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[4] * 10U)}, \
    {50.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[5] * 10U)}, \
    {60.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[6] * 10U)}, \
    {70.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[7] * 10U)}, \
    {80.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_off_thrd_lookup_table_100th[8] * 10U)}  \
})
#define P_THR_HANDS_ON_MAP (std::map<f32, u16> { \
    {0.0f,  static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[0] * 10U)}, \
    {10.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[1] * 10U)}, \
    {20.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[2] * 10U)}, \
    {30.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[3] * 10U)}, \
    {40.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[4] * 10U)}, \
    {50.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[5] * 10U)}, \
    {60.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[6] * 10U)}, \
    {70.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[7] * 10U)}, \
    {80.0f, static_cast<u16>(g_worker_cfg.cfg_hodl.low_control_config.hands_on_thrd_lookup_table_100th[8] * 10U)}  \
})
#endif
#define P_REL_SPD_RELEASE_TIMEGAP_NEWTRG_TABLE (std::map<f32, f32> {{0, 7}, {0.2, 7}, {0.3, 7}, {0.4, 5}, {0.5, 5}, {0.7, 5}, {0.9, 3}, {1, 3}})

#define P_MAX_DEC_FAST_NEWTRG_IN_DDIST_TABLE (std::map<f32, f32> {{0, 0.7}, {0.2, 0.7}, {0.3, 0.7}, {0.4, 0.5}, {0.5, 0.4}, {0.7, 0.4}, {0.9, 0.3}, {1, 0.3}})

#define P_FACTOR_DELTA_SPEED_FOLLOW_TABLE (std::map<f32, f32> {{0.0f, 0.5f}, {10.0f, 0.5f}, {20.0f, 0.8f}, {30.0f, 1.0f}, {40.0f, 1.0f}})

#define P_MIN_CONTROLLABLE_ACCEL_FOLLOW_TABLE (std::map<u8, f32> { \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[0], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[0])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[1], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[1])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[2], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[2])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[3], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[3])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[4], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[4])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[5], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[5])}, \
    {P_MAX_SPEED_ARRAY_TABLE_KPH[6], static_cast<f32>(P_MAX_DECEL_ACC_MMPS2[6])}, \
})

#define P_PED_MIN_CONTROLLABLE_ACCEL_FOLLOW_TABLE (std::map<u8, si16> { \
    {0, 3}, {20, 3} , {40, 3},{60, 2}, {80, 2}, {140, 2} , {200, 2}, \
})

#define P_CONTROL_JERK_TABLE (std::map<u8, f32> { \
    {P_EGO_V_MIN_CNTRL_JERK_KPH_BP[0], static_cast<f32>(P_MIN_CNTRLJERK_100TH_MPSS[0])}, \
    {P_EGO_V_MIN_CNTRL_JERK_KPH_BP[1], static_cast<f32>(P_MIN_CNTRLJERK_100TH_MPSS[1])}, \
    {P_EGO_V_MIN_CNTRL_JERK_KPH_BP[2], static_cast<f32>(P_MIN_CNTRLJERK_100TH_MPSS[2])}, \
    {P_EGO_V_MIN_CNTRL_JERK_KPH_BP[3], static_cast<f32>(P_MIN_CNTRLJERK_100TH_MPSS[3])}, \
})

#define P_MAX_ACCEL_CRUISE_TABLE (std::map<f32, f32> {{0.0f, 2.0f}, {20.0f, 2.0f}, {40.0f, 1.55f}, {60.0f, 1.1f}, {80.0f, 0.65f}, {140.0f, 0.45f}, {200.0f, 0.45f}})  // SyGLO_2997

#define P_FACTOR_DELTA_SPEED_CRUISE_TABLE (std::map<f32, f32> {{0.0f, 0.5f}, {10.0f, 0.5f}, {20.0f, 0.8f}, {30.0f, 1.0f}, {40.0f, 1.0f}})  // SyGLO_4016

#define P_REL_SPD_RELEASE_TIMEGAP_PREBOOST_TABLE (std::map<f32, u8> {{0.2, 7}, {0.3, 7}, {0.4, 5}, {0.5, 5}, {0.7, 5}, {0.9, 3}, {1, 3}})

#define P_MAX_CONTROLLABLE_ACCEL_FOLLOW_TABLE (std::map<f32, f32> {{0, 2}, {20, 2}, {40, 1.55}, {60, 1.1}, {80, 0.8}, {140, 0.65}, {200, 0.65}})  // SyGLO_2993

#define P_MAX_ACCEL_PREBOOST_TABLE (std::map<f32, f32> {{70, 1.2}, {80, 1.2}, {90, 1.0}, {100, 0.8}, {100, 0.8}, {110, 0.65}, {120, 0.65}})

#define P_MIN_ALLOWED_DIST_PREBOOST_TABLE (std::map<f32, f32> {{10.0f, 6.0f}, {20.0f, 6.0f}, {40.0f, 9.0f}, {60.0f, 12.0f}, {100.0f, 18.0f}, {140.0f, 24.0f}, {180.0f, 36.0f}}) // SyGLO_3021

#define P_ESHIL_TRIGGER_TIME_TABLE                                                                                   \
    (std::map<u16, f32>{                                                                                              \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[0]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[0]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[1]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[1]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[2]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[2]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[3]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[3]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[4]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[4]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[5]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_10th_s[5]) * 0.1F}})

#define P_ESHIL_TRIGGER_TIME_WITH_ACC_TABLE                                                                                   \
    (std::map<u16, f32>{                                                                                                       \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[0]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[0]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[1]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[1]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[2]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[2]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[3]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[3]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[4]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[4]) * 0.1F}, \
        {static_cast<u16>(P_ESHIL_SPEED_BP_KMPH[5]), static_cast<f32>(g_worker_cfg.cfg_alfu.lka_cfg.lka_eshil_cfg.eshil_trigger_time_with_acc_10th_s[5]) * 0.1F}})

#define P_ESHIL_WARN_TIME_TABLE (std::map<u8, f32> {{30, 4.6f}, {40, 3.7f}, {50, 3.1f}, {60, 2.8f}, {70, 2.5f}, {80, 2.4f}})

#define P_JERK_ACCEL_NEWTRG_HOST_SPD_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[0]), (static_cast<f32>(P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS[0]) * G_100TH_TO_MPS2)}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[1]), (static_cast<f32>(P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS[1]) * G_100TH_TO_MPS2)}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[2]), (static_cast<f32>(P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS[2]) * G_100TH_TO_MPS2)}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[3]), (static_cast<f32>(P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS[3]) * G_100TH_TO_MPS2)}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[4]), (static_cast<f32>(P_NEWTRG_JERK_ACCEL_DRV_MODE_1_100TH_GPS[4]) * G_100TH_TO_MPS2)} \
})

#define P_JERK_DECEL_REL_TO_ZERO_0_7_ACCEL_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[0]), (static_cast<f32>(0.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[1]), (static_cast<f32>(3.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[2]), (static_cast<f32>(2.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[3]), (static_cast<f32>(1.4f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[4]), (static_cast<f32>(0.8f))} \
})

#define P_JERK_DECEL_REL_TO_ZERO_2_0_ACCEL_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[0]), (static_cast<f32>(0.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[1]), (static_cast<f32>(5.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[2]), (static_cast<f32>(3.0f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[3]), (static_cast<f32>(2.2f))}, \
    {static_cast<f32>(P_NEWTRG_HOST_SPD_FOR_JERK_KPH[4]), (static_cast<f32>(1.2f))} \
})

#define P_MAX_REL_SPD_NEWTRG_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_D_DIST_CATCHUP_ARR_M[0]), static_cast<f32>(P_MAX_REL_SPD_CATCHUP_KPH[0])}, \
    {static_cast<f32>(P_D_DIST_CATCHUP_ARR_M[1]), static_cast<f32>(P_MAX_REL_SPD_CATCHUP_KPH[1])}, \
}) // SyGLO_3025

#define P_MIN_HOST_SPD_NEWTRG_TABLE (std::map<f32, f32> { \
    {P_DIST_MIN_V_HOST_CATCHUP_ARR_M[0], P_MIN_V_HOST_CATCHUP_ARR_KPH[0]}, \
    {P_DIST_MIN_V_HOST_CATCHUP_ARR_M[1], P_MIN_V_HOST_CATCHUP_ARR_KPH[1]}, \
}) // SyGLO_3554

#define P_MAX_ACCEL_PREDICT_CURVE_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_DELTA_V_ARR_KPH[0]), static_cast<f32>(P_MAX_ACCEL_PREDICT_CURVE_10TH_MPS2[0]) * 0.1f}, \
    {static_cast<f32>(P_DELTA_V_ARR_KPH[1]), static_cast<f32>(P_MAX_ACCEL_PREDICT_CURVE_10TH_MPS2[1]) * 0.1f}, \
}) // SyGLO_4136

#define P_JERK_ACCEL_CC_HOST_SPD_TABLE (std::map<f32, f32> { \
    {static_cast<f32>(P_HOST_SPD_FOR_JERK_KPH[0]), static_cast<f32>(P_JERK_ACCEL_DRV_MODE_1_100TH_GPS[0]) * G_100TH_TO_MPS2}, \
    {static_cast<f32>(P_HOST_SPD_FOR_JERK_KPH[1]), static_cast<f32>(P_JERK_ACCEL_DRV_MODE_1_100TH_GPS[1]) * G_100TH_TO_MPS2}, \
    {static_cast<f32>(P_HOST_SPD_FOR_JERK_KPH[2]), static_cast<f32>(P_JERK_ACCEL_DRV_MODE_1_100TH_GPS[2]) * G_100TH_TO_MPS2}, \
    {static_cast<f32>(P_HOST_SPD_FOR_JERK_KPH[3]), static_cast<f32>(P_JERK_ACCEL_DRV_MODE_1_100TH_GPS[3]) * G_100TH_TO_MPS2}, \
    {static_cast<f32>(P_HOST_SPD_FOR_JERK_KPH[4]), static_cast<f32>(P_JERK_ACCEL_DRV_MODE_1_100TH_GPS[4]) * G_100TH_TO_MPS2}, \
}) // SyGLO_4737

/*FUSA signals*/
/*FUSA output signals*/
#define O_FUSA_REQ_WHL_PWT_TRQ_NM getLOT_FUSA_OUTPUT()->asil_data.ctrl_output.req_whl_pwt_trq_nm
#define O_FUSA_REQ_WHL_BRK_TRQ_NM getLOT_FUSA_OUTPUT()->asil_data.ctrl_output.req_whl_brk_trq_nm
#define O_FUSA_ACC_ACCEL_REQUEST_MPS2 (getLOT_FUSA_OUTPUT()->asil_data.ctrl_output.acc_accel_request_cmps2 * MTLI_CM_TO_M_F32)
#define O_FUSA_ACC_STATE getLOT_FUSA_OUTPUT()->asil_data.ctrl_output.acc_state
#define O_FUSA_SF_ACC_ACTIVE_WHILE_DRV_BRAKING getLOT_FUSA_OUTPUT()->asil_data.safety_flags.acc_active_while_drv_braking
#define O_FUSA_SF_BRK_WHILE_DRV_OVERRIDE getLOT_FUSA_OUTPUT()->asil_data.safety_flags.brk_while_drv_overide
#define O_FUSA_SF_PTF_FUSA_INTERNAL_FAILURE getLOT_FUSA_OUTPUT()->asil_data.safety_flags.ptf_fusa_internal_failure
#define O_FUSA_SF_ACC_INITIALIZING getLOT_FUSA_OUTPUT()->asil_data.safety_flags.acc_initializing
#define O_FUSA_SF_TARGET_ACCEL_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.target_accel_limit_violation
#define O_FUSA_SF_TARGET_DECEL_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.target_decel_limit_violation
#define O_FUSA_SF_TARGET_JERK_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.target_jerk_limit_violation
#define O_FUSA_SF_CURRENT_ACCEL_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.current_accel_limit_violation
#define O_FUSA_SF_CURRENT_DECEL_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.current_decel_limit_violation
#define O_FUSA_SF_CURRENT_JERK_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.current_jerk_limit_violation
#define O_FUSA_SF_CURRENT_ELKA_MRM_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.current_elka_mrm_lim_violation
#define O_FUSA_SF_TARGET_ELKA_MRM_LIMIT_VIOLATION getLOT_FUSA_OUTPUT()->asil_data.safety_flags.target_elka_mrm_lim_violation

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    /*FUSA output signals*/
    #define O_FUSA_STEERING_TORQUE_REQUEST_MNM getLAT_FUSA_OUTPUT()->asil_data.ctrl_output.lateral_torque_request_mnm
    #define O_FUSA_STEERING_WHL_ANG_REQ_100thdeg getLAT_FUSA_OUTPUT()->asil_data.ctrl_output.steering_whl_ang_req_100thdeg
    #define O_FUSA_STEERING_CONTROL_FACTOR_PERC getLAT_FUSA_OUTPUT()->asil_data.ctrl_output.steering_control_factor
    #define O_FUSA_LCS_STATE getLAT_FUSA_OUTPUT()->asil_data.ctrl_output.lat_func_state
    #define O_FUSA_SF_HANDS_OFF_TIMING_VIOLATION getLAT_FUSA_OUTPUT()->asil_data.safety_flags.hands_off_timing_violation
    #define O_FUSA_SF_DRIVER_TAKE_OVER getLAT_FUSA_OUTPUT()->asil_data.safety_flags.driver_take_over
    #define O_FUSA_SF_LAT_ACC_VIOLATED getLAT_FUSA_OUTPUT()->asil_data.safety_flags.lat_acc_violated
    #define O_FUSA_SF_LAT_JERK_VIOLATED getLAT_FUSA_OUTPUT()->asil_data.safety_flags.lat_jerk_violated
    #define O_FUSA_SF_RAMP_UP_LIMIT_VIOLATION getLAT_FUSA_OUTPUT()->asil_data.safety_flags.ramp_up_limit_violation
    #define O_FUSA_SF_LAT_PTF_FUSA_INTERNAL_FAILURE getLAT_FUSA_OUTPUT()->asil_data.safety_flags.ptf_fusa_internal_failure

    /*FUSA input signals*/
    #define I_FUSA_VEHICLE_SPEED_KPH (getLOT_FUSA_INPUT()->asil_data.vehicle_speed_cmps * MTLI_CMPS_TO_KPH_F32)
    #define I_FUSA_THROTTLE_POS_DPCNT getLOT_FUSA_INPUT()->asil_data.throttle_pos_dpcnt
    #define I_FUSA_LONGITUD_ACCEL_MPS2 (getLOT_FUSA_INPUT()->asil_data.longitud_accel_cmps2 * MTLI_CM_TO_M_F32)
    #define I_FUSA_INHIBIT_BY_BRAKE_BOOL getLOT_FUSA_INPUT()->asil_data.inhibit_by_brake
    #define I_FUSA_DRIVER_STEERING_WHEEL_TORQUE_MNM getLAT_FUSA_INPUT()->asil_data.steer_wheel_torque_mnm
    #define I_FUSA_STEERING_WHEEL_ROTATION_SPEED_DDEGPS getLAT_FUSA_INPUT()->asil_data.steer_wheel_vel_ddegps
    #define I_FUSA_LAT_ACCEL_MPS2 (getLAT_FUSA_INPUT()->asil_data.lat_accel_cmps2 * MTLI_CM_TO_M_F32)
    #define I_FUSA_DRIVER_HANDS_ON_WHEEL_BOOL getLAT_FUSA_INPUT()->asil_data.driver_hands_on_wheel
#endif

#if (FUSA_W_ENABLE == F_DAS_ON)
    /*FUSA debug data*/
    #define D_FUSA_CURRENT_ACCELERATION_MPS2 (getFUSA_DBG_DATA().lot_dbg_data.current_acceleration_cmps2 * MTLI_CM_TO_M_F32)
    #define D_FUSA_CURRENT_DECELERATION_MPS2 (getFUSA_DBG_DATA().lot_dbg_data.current_deceleration_cmps2 * MTLI_CM_TO_M_F32)
    #define D_FUSA_CURRENT_JERK_MPS3 (getFUSA_DBG_DATA().lot_dbg_data.current_jerk_cmps3 * MTLI_CM_TO_M_F32)
    #define D_FUSA_TARGET_JERK_MPS3 (getFUSA_DBG_DATA().lot_dbg_data.target_jerk_cmps3 * MTLI_CM_TO_M_F32)
    #define D_FUSA_ACCELERATION_LIMIT_MPS2 (getFUSA_DBG_DATA().lot_dbg_data.acceleration_limit_cmps2 * MTLI_CM_TO_M_F32)
    #define D_FUSA_DECELERATION_LIMIT_MPS2 (getFUSA_DBG_DATA().lot_dbg_data.deceleration_limit_cmps2 * MTLI_CM_TO_M_F32)
    #define D_FUSA_JERK_LIMIT_MPS3 (getFUSA_DBG_DATA().lot_dbg_data.jerk_limit_cmps3 * MTLI_CM_TO_M_F32)
    #define D_FUSA_ACC_STATE_VALID_BOOL getFUSA_DBG_DATA().lot_dbg_data.is_acc_state_valid
    #define D_FUSA_ELKA_MRM_VALID_BOOL getFUSA_DBG_DATA().lot_dbg_data.is_elka_mrm_dec_active
    #define D_FUSA_ROLLING_DISTANCE_M getFUSA_DBG_DATA().lot_dbg_data.rolling_distance_m
    #define D_FUSA_LAT_JERK_MPS3 (getFUSA_DBG_DATA().lat_dbg_data.lat_current_jerk_cmps3 * MTLI_CM_TO_M_F32)
    #define D_FUSA_LCS_STATE_VALID_BOOL getFUSA_DBG_DATA().lat_dbg_data.is_lcs_state_valid
#endif

/**
 * @brief FUSA critical configuration parameters
 * Defined in 2003_TechnicalSafetyConcept_ADSP
 */
#define P_FUSA_AVG_DEC_VS1_MPS2 5.0F                  // SyRS_TSR_736
#define P_FUSA_AVG_DEC_VS2_MPS2 3.5F                  // SyRS_TSR_736
#define P_FUSA_AVG_JERK_VS1_MPS3 5.0F                 // SyRS_TSR_736
#define P_FUSA_AVG_JERK_VS2_MPS3 2.5F                 // SyRS_TSR_736
#define P_FUSA_AVG_ACC_VS1_MPS2 4.0F                  // SyRS_TSR_736
#define P_FUSA_AVG_ACC_VS2_MPS2 2.0F                  // SyRS_TSR_736
#define P_FUSA_VS1_MPS (18.0F * MTLI_KPH_TO_MPS_F32)  // SyRS_TSR_736
#define P_FUSA_VS2_MPS (72.0F * MTLI_KPH_TO_MPS_F32)  // SyRS_TSR_736
#define P_FUSA_AVG_SLIDING_T1_S 2.0F                  // SyRS_TSR_736
#define P_FUSA_JERK_AVG_SLIDING_T_S 1.0F              // SyRS_TSR_736
#define P_FUSA_CUR_JERK_MON_ENB_BOOL TRUE             // SyRS_TSR_736
#define P_FUSA_CUR_ACC_MON_ENB_BOOL TRUE              // SyRS_TSR_736
#define P_FUSA_CUR_DEC_MON_ENB_BOOL TRUE              // SyRS_TSR_736
#define P_FUSA_TARGET_JERK_MON_ENB_BOOL TRUE          // SyRS_TSR_736
#define P_FUSA_TARGET_ACC_MON_ENB_BOOL TRUE           // SyRS_TSR_736
#define P_FUSA_TARGET_DEC_MON_ENB_BOOL TRUE           // SyRS_TSR_736
#define P_FUSA_FAULT_CONFIRMATION_TIME_CYCLE 3U       // SyRS_TSR_736
#define P_FUSA_MIN_FUSA_BLOCK_FTTI_S 2.02F            // SyRS_TSR_734
#define P_FUSA_AVG_SLIDING_T1_CYCLE (P_FUSA_AVG_SLIDING_T1_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_JERK_AVG_SLIDING_T_CYCLE (P_FUSA_JERK_AVG_SLIDING_T_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_MIN_FUSA_BLOCK_FTTI_CYCLE (P_FUSA_MIN_FUSA_BLOCK_FTTI_S / DASTE_EXECUTION_TIME_S)

#define P_FUSA_DRIVER_STEERING_WHEEL_TORQUE_LIM_MNM 3500         // SyRS_TSR_926
#define P_FUSA_LAT_JERK_AVG_SLIDING_T_S 0.5F                     // SyRS_TSR_926
#define P_FUSA_MAX_ALLOWED_LATERAL_ACCELERATION_LIMIT_MPS2 3.0F  // SyRS_TSR_926
#define P_FUSA_STEERING_WHEEL_ROTATION_SPEED_LIMIT_DDEGPS 1000   // SyRS_TSR_926
#define P_FUSA_MAX_ALLOWED_LATERAL_JERK_LIMIT_MPS3 5.0F          // SyRS_TSR_926
#define P_FUSA_TIME_FOR_RAMP_UP_S 2.0F                           // SyRS_TSR_926
#define P_FUSA_T_1_MS 80.0F                                      // SyRS_TSR_926
#define P_FUSA_DRV_HOD_MON_ENB_BOOL TRUE                         // SyRS_TSR_926
#define P_FUSA_DRV_TAKE_OVER_REQUEST_MON_ENB_BOOL TRUE           // SyRS_TSR_926
#define P_FUSA_STEER_ANG_RAMP_UP_MON_ENB_BOOL TRUE               // SyRS_TSR_926
#define P_FUSA_CUR_LAT_JERK_MON_ENB_BOOL TRUE                    // SyRS_TSR_926
#define P_FUSA_CUR_LAT_ACC_MON_ENB_BOOL TRUE                     // SyRS_TSR_926
#define P_FUSA_MAX_DRIVER_WHEEL_NO_TORQUE_RATION_MNM 400         // SyRS_TSR_926
#define P_FUSA_LEVEL_1_STRAIGHT_TIME_S 20.0F                     // FUSA config input
#define P_FUSA_LEVEL_1_CURVATURE_TIME_S 20.0F                    // FUSA config input
#define P_FUSA_LEVEL_2_STRAIGHT_TIME_S 20.0F                     // FUSA config input
#define P_FUSA_LEVEL_2_CURVATURE_TIME_S 20.0F                    // FUSA config input
#define P_FUSA_LEVEL_3_STRAIGHT_TIME_S 20.0F                     // FUSA config input
#define P_FUSA_LEVEL_3_CURVATURE_TIME_S 20.0F                    // FUSA config input
#define P_FUSA_LEVEL_4_S 80.0F                                   // FUSA config input
#define P_FUSA_MRM_STAGE_1_S 5.0F                                // FUSA config input
#define P_FUSA_LEVEL_1_MARGINS_S 0.5F                            // FUSA config input
#define P_FUSA_LEVEL_2_MARGINS_S 0.5F                            // FUSA config input
#define P_FUSA_LEVEL_3_MARGINS_S 0.5F                            // FUSA config input
#define P_FUSA_LEVEL_4_MARGINS_S 0.5F                            // FUSA config input
#define P_FUSA_LEVEL_1_S MTLI_MaxF32(P_FUSA_LEVEL_1_STRAIGHT_TIME_S, P_FUSA_LEVEL_1_CURVATURE_TIME_S)
#define P_FUSA_LEVEL_2_S MTLI_MaxF32(P_FUSA_LEVEL_2_STRAIGHT_TIME_S, P_FUSA_LEVEL_2_CURVATURE_TIME_S)
#define P_FUSA_LEVEL_3_S MTLI_MaxF32(P_FUSA_LEVEL_3_STRAIGHT_TIME_S, P_FUSA_LEVEL_3_CURVATURE_TIME_S)
#define P_FUSA_LAT_JERK_AVG_SLIDING_T_CYCLE (P_FUSA_LAT_JERK_AVG_SLIDING_T_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_TIME_FOR_RAMP_UP_CYCLE (P_FUSA_TIME_FOR_RAMP_UP_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_T_1_CYCLE (P_FUSA_T_1_MS / DASTE_EXECUTION_TIME_MS)
#define P_FUSA_LEVEL_1_CYCLE (P_FUSA_LEVEL_1_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_2_CYCLE (P_FUSA_LEVEL_2_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_3_CYCLE (P_FUSA_LEVEL_3_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_4_CYCLE (P_FUSA_LEVEL_4_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_MRM_STAGE_1_CYCLE (P_FUSA_MRM_STAGE_1_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_1_MARGINS_CYCLE (P_FUSA_LEVEL_1_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_2_MARGINS_CYCLE (P_FUSA_LEVEL_2_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_3_MARGINS_CYCLE (P_FUSA_LEVEL_3_MARGINS_S / DASTE_EXECUTION_TIME_S)
#define P_FUSA_LEVEL_4_MARGINS_CYCLE (P_FUSA_LEVEL_3_MARGINS_S / DASTE_EXECUTION_TIME_S)

/**
 * @brief FUSA valid input ranges
 * Defined in 30190_SWReqSpec_ADSP_Motion_Control
 * SwReq_978
 */
#define P_FUSA_MIN_VEHICLE_SPEED_CMPS 0
#define P_FUSA_MAX_VEHICLE_SPEED_CMPS 12000
#define P_FUSA_MIN_REQ_WHL_BRK_TRQ_NM 0
#define P_FUSA_MAX_REQ_WHL_BRK_TRQ_NM 20000
#define P_FUSA_MIN_REQ_WHL_PWT_TRQ_NM -20000
#define P_FUSA_MAX_REQ_WHL_PWT_TRQ_NM 32767
#define P_FUSA_MIN_ACC_ACCEL_REQUEST_CMPS2 -2048
#define P_FUSA_MAX_ACC_ACCEL_REQUEST_CMPS2 2047
#define P_FUSA_MIN_LONGITUD_ACCEL_CMPS2 -2450
#define P_FUSA_MAX_LONGITUD_ACCEL_CMPS2 2445
#define P_FUSA_MIN_THROTTLE_POS_DPCNT 0
#define P_FUSA_MAX_THROTTLE_POS_DPCNT 1000

    inline void FRT_UpdateAdspCfgData(void)
{
    (void)memset(&g_worker_cfg, 0, sizeof(DADI_full_cfg_S));
    g_worker_cfg = TLIB_GetTargetConfig()->adsp;
}

#endif /*I_COMMON_ADSP_SIGNALS_H*/