/*
 *  ============================================================================
 *
 *     Valeo Schalter und Sensoren GmbH
 *     Laiernstrasse 12
 *     74321 Bietigheim-Bissingen
 *
 *     All rights reserved. Distribution or duplication without previous
 *     written agreement of the owner prohibited.
 *
 *  ============================================================================
 *
 *
 *  \file LACT_Model_private.h
 *
 *   Owner:                  see wrapper file
 *   TARGET:                 Platform
 *   Simulink Coder version: 24.2 (R2024b) 21-Jun-2024
 *
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Custom Processor->Custom
 * Code generation objectives:
 *    1. Safety precaution
 *    2. Traceability
 *    3. Execution efficiency
 *    4. ROM efficiency
 *    5. RAM efficiency
 *    6. MISRA C:2012 guidelines
 * Validation result: Not run
 */

#ifndef LACT_Model_private_h_
#define LACT_Model_private_h_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#include "zero_crossing_types.h"
#include "LACT_Model.h"
#include "LACT_Model_types.h"
#include "sim_lact_cfg.h"
#include "sim_DADI_full_cfg_S.h"

/* Includes for objects with custom storage classes */
#include "lact_internal.h"

extern void LACT_Model_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_Model_T *localDW);
extern void LACT_Model_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_Model_T *localDW);
extern void LACT_Model_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32
    rtu_timestep, f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_Model_T *localDW);
extern bool_T LACT_Model_debouncing(bool_T rtu_value_flg, u16 rtu_steps, DW_debouncing_LACT_Model_T *localDW);
extern bool_T LACT_Model_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, DW_simple_flip_flop_E_LACT_Model_T
    *localDW);
extern void LACT_Model_first_order_IIR_filter_w_reset_Init(DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW);
extern void LACT_Model_first_order_IIR_filter_w_reset_Reset(DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW);
extern void LACT_Model_first_order_IIR_filter_w_reset(f32 rtu_in, f32 rtu_coef, bool_T rtu_reset, f32 *rty_out,
    DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW);
extern void LACT_Model_first_order_low_pass_with_reset1_Init(DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW);
extern void LACT_Model_first_order_low_pass_with_reset1_Reset(DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW);
extern void LACT_Model_first_order_low_pass_with_reset1(f32 rtu_u, bool_T rtu_R, f32 *rty_y, u16 rtp_F_cut_off_100th_hz,
    DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW);
extern void LACT_Model_write_debug(f32 rtu_cmd_fw_angle_unfilt, f32 rtu_wheel_angle_ay_limit, LACT_core_filter_debug_T
    *rty_lc_core_filter_debug);
extern void LACT_Model_lateral_controller_ess_Init(DW_lateral_controller_ess_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_ess_Disable(DW_lateral_controller_ess_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_ess(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 *rty_ctrl_out, f32 *rty_ctrl_out_l, LACT_llc_debug_T *rty_ctrl_out_a,
    LACT_core_filter_debug_T *rty_ctrl_out_i, LACT_core_debug_T *rty_ctrl_out_k, f32 *rty_ctrl_out_lx, const
    ConstB_lateral_controller_ess_LACT_Model_T *localC, DW_lateral_controller_ess_LACT_Model_T *localDW);
extern void LACT_Model_wheel_angle_cmd_filter_Init(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW);
extern void LACT_Model_wheel_angle_cmd_filter_Reset(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW);
extern void LACT_Model_wheel_angle_cmd_filter_Disable(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW);
extern void LACT_Model_wheel_angle_cmd_filter(bool_T rtu_Enable, const LACT_veh_data_T *rtu_veh_data, const
    LACT_internal_bus_T *rtu_internal_bus, f32 rtu_LC_core_wheel_angle_cmd, f32 rtu_integral_wheel_angle, f32
    rtu_lat_acc_limit_cmpss, f32 rtu_lat_jerk_limit_cmpsss, f32 *rty_cmd_fw_angle, f32 *rty_cmd_fw_angle_unfilt, f32
    *rty_wheel_angle_ay_limit, u16 rtp_F_cut_off_100th_hz, u8 rtp_is_ofs_comp_on, DW_wheel_angle_cmd_filter_LACT_Model_T
    *localDW);
extern void LACT_Model_lateral_controller_lcs_Init(DW_lateral_controller_lcs_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_lcs_Disable(DW_lateral_controller_lcs_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_lcs(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 rtu_integral_wheel_angle, f32 *rty_ctrl_out, f32 *rty_ctrl_out_m,
    LACT_llc_debug_T *rty_ctrl_out_o, LACT_core_filter_debug_T *rty_ctrl_out_g, LACT_core_debug_T *rty_ctrl_out_d, f32
    *rty_ctrl_out_l, DW_lateral_controller_lcs_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_lka_Init(DW_lateral_controller_lka_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_lka_Disable(DW_lateral_controller_lka_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_lka(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 *rty_ctrl_out, f32 *rty_ctrl_out_e, LACT_llc_debug_T *rty_ctrl_out_ec,
    LACT_core_filter_debug_T *rty_ctrl_out_m, LACT_core_debug_T *rty_ctrl_out_f, f32 *rty_ctrl_out_c, const
    ConstB_lateral_controller_lka_LACT_Model_T *localC, DW_lateral_controller_lka_LACT_Model_T *localDW);
extern void LACT_Model_lateral_controller_off(bool_T rtu_Enable, const LACT_veh_data_T *rtu_vehicle_data, f32
    *rty_ctrl_out, f32 *rty_ctrl_out_d, LACT_llc_debug_T *rty_ctrl_out_n, LACT_core_filter_debug_T *rty_ctrl_out_k,
    LACT_core_debug_T *rty_ctrl_out_g, f32 *rty_ctrl_out_m);
extern void LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
    (DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T *localDW);
extern f32 LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset(f32 rtu_u, bool_T rtu_R, f32 rtu_F_cut_off,
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T *localDW);
extern void LACT_Model_pre_processing_Init(DW_pre_processing_LACT_Model_T *localDW);
extern void LACT_Model_pre_processing(const LACT_internal_bus_T *rtu_internal_bus_in, const LACT_veh_data_T
    *rtu_vehicle_data, LACT_internal_bus_T *rty_internal_bus_out, DW_pre_processing_LACT_Model_T *localDW);
extern si16 LACT_Model_wa_rad_2_swa_100th_deg(f32 rtu_In, u8 rtp_steer_ratio_10th);
extern void LACT_Model_integral_term_straight_Init(void);
extern void LACT_Model_integral_term_straight_Disable(void);
extern void LACT_Model_integral_term_straight(void);
extern void LACT_Model_feedback_controller_Init(void);
extern void LACT_Model_feedback_controller_Disable(void);
extern void LACT_Model_feedback_controller(void);
extern void LACT_Model_pre_control_Disable(void);
extern void LACT_Model_pre_control(void);
extern void LACT_Model_Controller_Init(void);
extern void LACT_Model_Controller_Disable(void);
extern void LACT_Model_Controller(void);
extern void LACT_Model_convert_host_state_Init(void);
extern void LACT_Model_convert_host_state(void);
extern void LACT_Model_convert_lat_status(void);
extern void LACT_Model_create_output_port_Init(void);
extern void LACT_Model_create_output_port(void);

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: ExternConstPtr */
extern const LACT_cfg_T *gp_lact_cfg;  /* Referenced by:
                                        * '<S1>/LACT_out'
                                        * '<S8>/core_params3'
                                        * '<S231>/ke_wheelbase5'
                                        * '<S10>/ke_ssg'
                                        * '<S19>/ke_wheelbase1'
                                        * '<S20>/ke_wheelbase1'
                                        * '<S22>/core_params'
                                        * '<S22>/core_params1'
                                        * '<S22>/LACT_llc'
                                        * '<S22>/LACT_Core'
                                        * '<S23>/wheel_angle_cmd_filter'
                                        * '<S23>/core_params'
                                        * '<S23>/core_params1'
                                        * '<S23>/LACT_llc'
                                        * '<S23>/LACT_Core'
                                        * '<S24>/wheel_angle_cmd_filter'
                                        * '<S24>/core_params'
                                        * '<S24>/core_params1'
                                        * '<S24>/LACT_llc'
                                        * '<S24>/LACT_Core'
                                        * '<S26>/core_params'
                                        * '<S132>/krdm_preControlOutputVal'
                                        * '<S137>/ke_wheelbase1'
                                        * '<S138>/Constant1'
                                        * '<S138>/Constant2'
                                        * '<S138>/Constant3'
                                        * '<S138>/Constant4'
                                        * '<S141>/ke_wheelbase1'
                                        * '<S141>/ke_wheelbase2'
                                        * '<S141>/ke_wheelbase3'
                                        * '<S141>/ke_wheelbase4'
                                        * '<S141>/ke_wheelbase5'
                                        * '<S141>/ke_wheelbase6'
                                        * '<S142>/ke_ssg'
                                        * '<S142>/ke_ssg1'
                                        * '<S142>/ke_ssg2'
                                        * '<S142>/ke_ssg3'
                                        * '<S142>/ke_wheelbase1'
                                        * '<S142>/ke_wheelbase10'
                                        * '<S142>/ke_wheelbase3'
                                        * '<S142>/ke_wheelbase5'
                                        * '<S142>/ke_wheelbase8'
                                        * '<S13>/ke_ssg'
                                        * '<S42>/lc_integral_straight_time_ms'
                                        * '<S42>/Discrete-Time Integrator1'
                                        * '<S43>/klc_integration_switch_off_speed'
                                        * '<S43>/klc_integration_switch_on_speed'
                                        * '<S43>/lc_int_delay_time_s'
                                        * '<S44>/config2'
                                        * '<S46>/config'
                                        * '<S46>/config1'
                                        * '<S62>/first_order_low_pass_with_reset1'
                                        * '<S75>/core_params1'
                                        * '<S75>/lc_err_pos_ratio'
                                        * '<S76>/lat_acc_limit_lut'
                                        * '<S76>/out_torque_based_ratio_lut'
                                        * '<S76>/out_torque_based_ratio_lut1'
                                        * '<S78>/ke_wheelbase1'
                                        * '<S78>/ke_wheelbase2'
                                        * '<S78>/lat_acc_limit_lut'
                                        * '<S78>/lat_jerk_limit_lut'
                                        * '<S107>/core_params1'
                                        * '<S107>/lc_err_pos_ratio'
                                        * '<S109>/core_params'
                                        * '<S109>/core_params1'
                                        * '<S109>/core_params2'
                                        * '<S109>/core_params3'
                                        * '<S143>/ke_wheelbase1'
                                        * '<S145>/ke_wheelbase2'
                                        * '<S146>/ke_wheelbase1'
                                        * '<S161>/config'
                                        * '<S164>/ke_wheelbase1'
                                        * '<S170>/ke_wheelbase2'
                                        * '<S172>/ke_wheelbase6'
                                        * '<S192>/ke_ssg'
                                        * '<S193>/ke_wheelbase7'
                                        * '<S194>/ke_wheelbase7'
                                        * '<S196>/ke_wheelbase1'
                                        * '<S196>/ke_wheelbase2'
                                        * '<S196>/ke_wheelbase3'
                                        * '<S196>/ke_wheelbase4'
                                        * '<S196>/ke_wheelbase6'
                                        * '<S48>/Constant'
                                        * '<S49>/Constant'
                                        * '<S50>/Constant'
                                        * '<S71>/ke_ssg'
                                        * '<S103>/ke_ssg'
                                        * '<S126>/ke_ssg'
                                        */

/* Module configuration */
extern const CASP_variant_cfg_T *gp_lact_var_config;/* Referenced by:
                                                     * '<S1>/LACT_out'
                                                     * '<S4>/wa_rad_2_swa_100th_deg'
                                                     * '<S8>/ke_wheelbase1'
                                                     * '<S232>/Constant'
                                                     * '<S233>/Constant'
                                                     * '<S10>/ke_wheelbase'
                                                     * '<S22>/LACT_Core'
                                                     * '<S23>/LACT_Core'
                                                     * '<S24>/LACT_Core'
                                                     * '<S135>/ke_wheelbase'
                                                     * '<S207>/wa_rad_2_swa_100th_deg'
                                                     * '<S207>/wa_rad_2_swa_100th_deg1'
                                                     * '<S207>/wa_rad_2_swa_100th_deg10'
                                                     * '<S207>/wa_rad_2_swa_100th_deg11'
                                                     * '<S207>/wa_rad_2_swa_100th_deg12'
                                                     * '<S207>/wa_rad_2_swa_100th_deg13'
                                                     * '<S207>/wa_rad_2_swa_100th_deg14'
                                                     * '<S207>/wa_rad_2_swa_100th_deg15'
                                                     * '<S207>/wa_rad_2_swa_100th_deg2'
                                                     * '<S207>/wa_rad_2_swa_100th_deg8'
                                                     * '<S207>/wa_rad_2_swa_100th_deg9'
                                                     * '<S13>/ke_wheelbase'
                                                     * '<S75>/ke_wheelbase1'
                                                     * '<S107>/ke_wheelbase1'
                                                     * '<S191>/ke_wheelbase'
                                                     * '<S192>/ke_wheelbase'
                                                     * '<S69>/ke_wheelbase'
                                                     * '<S71>/ke_wheelbase'
                                                     * '<S101>/ke_wheelbase'
                                                     * '<S103>/ke_wheelbase'
                                                     * '<S124>/ke_wheelbase'
                                                     * '<S126>/ke_wheelbase'
                                                     */

/* Variant configuration */
#endif                                 /* LACT_Model_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
