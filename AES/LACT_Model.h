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
 *  \file LACT_Model.h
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

#ifndef LACT_Model_h_
#define LACT_Model_h_
#ifndef LACT_Model_COMMON_INCLUDES_
#define LACT_Model_COMMON_INCLUDES_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#endif                                 /* LACT_Model_COMMON_INCLUDES_ */

#include "LACT_Model_types.h"
#include "LACT_Core.h"
#include "LACT_llc.h"
#include "sim_casp_fun.h"
#include "sim_lact_dbg.h"
#include "sim_casp_ctl.h"
#include "sim_casp_ext.h"
#include <string.h>
#include "zero_crossing_types.h"

/* Includes for objects with custom storage classes */
#include "LACT_common.h"

/* Block signals and states (default storage) for system '<S11>/rate_limiter_with_reset' */
typedef struct
{
    f32 ResettableDelay_DSTATE;        /* '<S14>/Resettable Delay' */
    bool_T icLoad;                     /* '<S14>/Resettable Delay' */
}
DW_rate_limiter_with_reset_LACT_Model_T;

/* Block signals and states (default storage) for system '<S43>/debouncing' */
typedef struct
{
    u8 UnitDelay_DSTATE;               /* '<S51>/Unit Delay' */
}
DW_debouncing_LACT_Model_T;

/* Block signals and states (default storage) for system '<S43>/simple_flip_flop_E' */
typedef struct
{
    bool_T UnitDelay_DSTATE;           /* '<S53>/Unit Delay' */
}
DW_simple_flip_flop_E_LACT_Model_T;

/* Block signals and states (default storage) for system '<S65>/first_order_IIR_filter_w_reset' */
typedef struct
{
    f32 Delay_DSTATE;                  /* '<S68>/Delay' */
    bool_T UnitDelay_DSTATE;           /* '<S68>/Unit Delay' */
    bool_T icLoad;                     /* '<S68>/Delay' */
}
DW_first_order_IIR_filter_w_reset_LACT_Model_T;

/* Block signals and states (default storage) for system '<S62>/first_order_low_pass_with_reset1' */
typedef struct
{
    DW_first_order_IIR_filter_w_reset_LACT_Model_T first_order_IIR_filter_w_reset;/* '<S65>/first_order_IIR_filter_w_reset' */
}
DW_first_order_low_pass_with_reset1_LACT_Model_T;

/* Block signals and states (default storage) for system '<S6>/lateral_controller_ess' */
typedef struct
{
    DW_rate_limiter_with_reset_LACT_Model_T rate_limiter_with_reset;/* '<S67>/rate_limiter_with_reset' */
    DW_first_order_low_pass_with_reset1_LACT_Model_T first_order_low_pass_with_reset1;/* '<S62>/first_order_low_pass_with_reset1' */
    MdlrefDW_LACT_Core_T LACT_Core_InstanceData;/* '<S22>/LACT_Core' */
    MdlrefDW_LACT_llc_T LACT_llc_InstanceData;/* '<S22>/LACT_llc' */
    LACT_core_debug_T core_debug;      /* '<S22>/LACT_Core' */
    LACT_llc_debug_T llc_debug;        /* '<S22>/LACT_llc' */
    f32 LC_core_wheel_angle_cmd;       /* '<S22>/LACT_Core' */
    f32 LACT_Core_o3;                  /* '<S22>/LACT_Core' */
    f32 control_torque;                /* '<S22>/LACT_llc' */
    f32 wheel_angle_ay_limit;          /* '<S69>/Saturation' */
    f32 cmd_fw_angle_unfilt;           /* '<S62>/Add1' */
    f32 Sum2;                          /* '<S68>/Sum2' */
    bool_T lateral_controller_ess_MODE;/* '<S6>/lateral_controller_ess' */
    bool_T wheel_angle_cmd_filter_MODE;/* '<S22>/wheel_angle_cmd_filter' */
}
DW_lateral_controller_ess_LACT_Model_T;

/* Block signals and states (default storage) for system '<S23>/wheel_angle_cmd_filter' */
typedef struct
{
    DW_rate_limiter_with_reset_LACT_Model_T rate_limiter_with_reset;/* '<S99>/rate_limiter_with_reset' */
    DW_first_order_low_pass_with_reset1_LACT_Model_T first_order_low_pass_with_reset1;/* '<S79>/first_order_low_pass_with_reset1' */
    bool_T wheel_angle_cmd_filter_MODE;/* '<S23>/wheel_angle_cmd_filter' */
}
DW_wheel_angle_cmd_filter_LACT_Model_T;

/* Block signals and states (default storage) for system '<S6>/lateral_controller_lcs' */
typedef struct
{
    DW_wheel_angle_cmd_filter_LACT_Model_T wheel_angle_cmd_filter;/* '<S23>/wheel_angle_cmd_filter' */
    MdlrefDW_LACT_Core_T LACT_Core_InstanceData;/* '<S23>/LACT_Core' */
    MdlrefDW_LACT_llc_T LACT_llc_InstanceData;/* '<S23>/LACT_llc' */
    LACT_core_debug_T core_debug;      /* '<S23>/LACT_Core' */
    LACT_llc_debug_T llc_debug;        /* '<S23>/LACT_llc' */
    f32 LC_core_wheel_angle_cmd;       /* '<S23>/LACT_Core' */
    f32 LACT_Core_o3;                  /* '<S23>/LACT_Core' */
    f32 control_torque;                /* '<S23>/LACT_llc' */
    f32 wheel_angle_ay_limit;          /* '<S101>/Saturation' */
    f32 cmd_fw_angle_unfilt;           /* '<S79>/Add1' */
    f32 Sum2;                          /* '<S100>/Sum2' */
    bool_T lateral_controller_lcs_MODE;/* '<S6>/lateral_controller_lcs' */
}
DW_lateral_controller_lcs_LACT_Model_T;

/* Block signals and states (default storage) for system '<S6>/lateral_controller_lka' */
typedef struct
{
    DW_wheel_angle_cmd_filter_LACT_Model_T wheel_angle_cmd_filter;/* '<S24>/wheel_angle_cmd_filter' */
    MdlrefDW_LACT_Core_T LACT_Core_InstanceData;/* '<S24>/LACT_Core' */
    MdlrefDW_LACT_llc_T LACT_llc_InstanceData;/* '<S24>/LACT_llc' */
    LACT_core_debug_T core_debug;      /* '<S24>/LACT_Core' */
    LACT_llc_debug_T llc_debug;        /* '<S24>/LACT_llc' */
    f32 LC_core_wheel_angle_cmd;       /* '<S24>/LACT_Core' */
    f32 LACT_Core_o3;                  /* '<S24>/LACT_Core' */
    f32 control_torque;                /* '<S24>/LACT_llc' */
    f32 wheel_angle_ay_limit;          /* '<S124>/Saturation' */
    f32 cmd_fw_angle_unfilt;           /* '<S110>/Add1' */
    f32 Sum2;                          /* '<S123>/Sum2' */
    bool_T lateral_controller_lka_MODE;/* '<S6>/lateral_controller_lka' */
}
DW_lateral_controller_lka_LACT_Model_T;

/* Block signals and states (default storage) for system '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */
typedef struct
{
    DW_first_order_IIR_filter_w_reset_LACT_Model_T first_order_IIR_filter_w_reset;/* '<S157>/first_order_IIR_filter_w_reset' */
}
DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T;

/* Block signals and states (default storage) for system '<S1>/pre_processing' */
typedef struct
{
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T first_order_low_pass_with_cut_off_freq_and_reset_d;/* '<S194>/first_order_low_pass_with_cut_off_freq_and_reset' */
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T first_order_low_pass_with_cut_off_freq_and_reset_o;/* '<S193>/first_order_low_pass_with_cut_off_freq_and_reset' */
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T first_order_low_pass_with_cut_off_freq_and_reset;/* '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */
    DW_rate_limiter_with_reset_LACT_Model_T rate_limiter_with_reset;/* '<S145>/rate_limiter_with_reset' */
    f32 Delay1_DSTATE;                 /* '<S137>/Delay1' */
    f32 Delay2_DSTATE;                 /* '<S141>/Delay2' */
    f32 Delay1_DSTATE_a;               /* '<S141>/Delay1' */
    f32 Delay2_DSTATE_l;               /* '<S196>/Delay2' */
    f32 Delay3_DSTATE;                 /* '<S196>/Delay3' */
    f32 Delay_DSTATE;                  /* '<S142>/Delay' */
    f32 Delay_DSTATE_i;                /* '<S203>/Delay' */
    u32 Prelookup_DWORK1;              /* '<S139>/Prelookup' */
    bool_T Delay_DSTATE_b;             /* '<S171>/Delay' */
    bool_T Delay_DSTATE_j;             /* '<S160>/Delay' */
    bool_T UnitDelay_DSTATE;           /* '<S203>/Unit Delay' */
    bool_T icLoad;                     /* '<S142>/Delay' */
    bool_T icLoad_o;                   /* '<S203>/Delay' */
}
DW_pre_processing_LACT_Model_T;

/* Block signals and states (default storage) for system '<Root>' */
typedef struct
{
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T first_order_low_pass_with_cut_off_freq_and_reset;/* '<S231>/first_order_low_pass_with_cut_off_freq_and_reset' */
    DW_pre_processing_LACT_Model_T pre_processing;/* '<S1>/pre_processing' */
    DW_lateral_controller_lka_LACT_Model_T lateral_controller_lka;/* '<S6>/lateral_controller_lka' */
    DW_lateral_controller_lcs_LACT_Model_T lateral_controller_lcs;/* '<S6>/lateral_controller_lcs' */
    DW_lateral_controller_ess_LACT_Model_T lateral_controller_ess;/* '<S6>/lateral_controller_ess' */
    DW_simple_flip_flop_E_LACT_Model_T simple_flip_flop_E;/* '<S43>/simple_flip_flop_E' */
    DW_debouncing_LACT_Model_T debouncing;/* '<S43>/debouncing' */
    DW_rate_limiter_with_reset_LACT_Model_T rate_limiter_with_reset;/* '<S11>/rate_limiter_with_reset' */
    LACT_internal_bus_T internal_bus;  /* '<S3>/Bus Assignment' */
    LACT_internal_bus_T internal_bus_i;/* '<S8>/Bus Assignment' */
    LACT_veh_data_T vehicle_data;      /* '<S2>/Bus Assignment' */
    LACT_core_debug_T core_debug;      /* '<S6>/Merge2' */
    LACT_llc_debug_T llc_debug;        /* '<S6>/Merge2' */
    LACT_core_filter_debug_T core_filter_debug;/* '<S6>/Merge2' */
    f32 torque_request;                /* '<S1>/LACT_out' */
    f32 Switch;                        /* '<S5>/Switch' */
    f32 Divide1;                       /* '<S10>/Divide1' */
    f32 pre_control;                   /* '<S132>/Product' */
    f32 lc_err_pos_gain;               /* '<S130>/lc_err_pos_gain_LUT' */
    f32 integral_wheel_angle;          /* '<S6>/Merge2' */
    f32 integral_wheel_angle_p;        /* '<S6>/BusConversion_InsertedFor_Bus Selector1_at_inport_0' */
    f32 cmd_fw_angle;                  /* '<S6>/Merge2' */
    f32 control_torque;                /* '<S6>/Merge2' */
    f32 Switch2;                       /* '<S21>/Switch2' */
    f32 Delay_DSTATE;                  /* '<S21>/Delay' */
    f32 LC_Integrator_State;           /* '<S42>/Discrete-Time Integrator1' */
    f32 Delay_DSTATE_n;                /* '<S46>/Delay' */
    u32 timestamp_us;
    CASP_lat_control_mode_T DelayInput1_DSTATE;/* '<S230>/Delay Input1' */
    u16 Delay_DSTATE_c;                /* '<S247>/Delay' */
    u16 reset1_DSTATE;                 /* '<S55>/reset1' */
    si8 DiscreteTimeIntegrator1_PrevResetState;/* '<S42>/Discrete-Time Integrator1' */
    u8 steering_control_factor;        /* '<S1>/LACT_out' */
    u8 DiscreteTimeIntegrator1_IC_LOADING;/* '<S42>/Discrete-Time Integrator1' */
    bool_T valid;                      /* '<Root>/Logical Operator' */
    bool_T LogicalOperator;            /* '<S3>/Logical Operator' */
    bool_T valid_k;
    bool_T HiddenBuf_InsertedFor_lateral_controller_lka_at_inport_2;/* '<S6>/activate_lka' */
    bool_T lcs_active;                 /* '<S19>/AND' */
    bool_T HiddenBuf_InsertedFor_lateral_controller_lcs_at_inport_3;/* '<S6>/activate_lcs' */
    bool_T HiddenBuf_InsertedFor_lateral_controller_ess_at_inport_2;/* '<S6>/activate_ess' */
    bool_T OutportBufferForis_saving;  /* '<S56>/Constant' */
    bool_T reset_DSTATE;               /* '<S45>/reset' */
    bool_T icLoad;                     /* '<S46>/Delay' */
    bool_T Controller_MODE;            /* '<Root>/Controller' */
    bool_T precontrol_enable_MODE;     /* '<S7>/precontrol_enable' */
    bool_T trigger_nv_save_MODE;       /* '<S45>/trigger_nv_save' */
}
DW_LACT_Model_T;

/* Zero-crossing (trigger) state */
typedef struct
{
    ZCSigState trigger_nv_save_Trig_ZCE;/* '<S45>/trigger_nv_save' */
}
PrevZCX_LACT_Model_T;

/* Invariant block signals for system '<S6>/lateral_controller_ess' */
typedef struct
{
    const LACT_err_multiplier_T BusAssignment;/* '<S60>/Bus Assignment' */
    const f32 integral_wheel_angle;    /* '<S22>/Constant4' */
    const f32 DataTypeConversion1;     /* '<S62>/Data Type Conversion1' */
    const f32 UnitConversion1;         /* '<S71>/Unit Conversion1' */
}
ConstB_lateral_controller_ess_LACT_Model_T;

/* Invariant block signals for system '<S6>/lateral_controller_lka' */
typedef struct
{
    const f32 integral_wheel_angle;    /* '<S24>/Constant4' */
}
ConstB_lateral_controller_lka_LACT_Model_T;

/* Invariant block signals (default storage) */
typedef struct
{
    const f32 UnitConversion1;         /* '<S13>/Unit Conversion1' */
    ConstB_lateral_controller_lka_LACT_Model_T lateral_controller_lka;/* '<S6>/lateral_controller_lka' */
    ConstB_lateral_controller_ess_LACT_Model_T lateral_controller_ess;/* '<S6>/lateral_controller_ess' */
}
ConstB_LACT_Model_T;

/* Block signals and states (default storage) */
extern DW_LACT_Model_T LACT_Model_DW;

/* Zero-crossing (trigger) state */
extern PrevZCX_LACT_Model_T LACT_Model_PrevZCX;
extern const ConstB_LACT_Model_T LACT_Model_ConstB;/* constant block i/o */

/*
 * Exported Global Parameters
 *
 * Note: Exported global parameters are tunable parameters with an exported
 * global storage class designation.  Code generation will declare the memory for
 * these parameters and exports their symbols.
 *
 */
extern u16 LACT_SPEED_BP_KPH[10];      /* Variable: LACT_SPEED_BP_KPH
                                        * Referenced by: '<S139>/Constant'
                                        * Speed array used for parameter lookup
                                        */

/* Model entry point functions */
extern void LACT_Model_initialize(void);
extern void LACT_Model_step(void);

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'LACT_Model'
 * '<S1>'   : 'LACT_Model/Controller'
 * '<S2>'   : 'LACT_Model/convert_host_state'
 * '<S3>'   : 'LACT_Model/convert_lat_status'
 * '<S4>'   : 'LACT_Model/create_output_port'
 * '<S5>'   : 'LACT_Model/Controller/Limit_cmd_fw_angle'
 * '<S6>'   : 'LACT_Model/Controller/feedback_controller'
 * '<S7>'   : 'LACT_Model/Controller/pre_control'
 * '<S8>'   : 'LACT_Model/Controller/pre_processing'
 * '<S9>'   : 'LACT_Model/Controller/write_debug'
 * '<S10>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/convertCmdAng2Curvature'
 * '<S11>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/limit_lateral_jerk_wa'
 * '<S12>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/convertCmdAng2Curvature/cm2m'
 * '<S13>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S14>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S15>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S16>'  : 'LACT_Model/Controller/Limit_cmd_fw_angle/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S17>'  : 'LACT_Model/Controller/feedback_controller/activate_ess'
 * '<S18>'  : 'LACT_Model/Controller/feedback_controller/activate_lateral_controller_off'
 * '<S19>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs'
 * '<S20>'  : 'LACT_Model/Controller/feedback_controller/activate_lka'
 * '<S21>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight'
 * '<S22>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess'
 * '<S23>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs'
 * '<S24>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka'
 * '<S25>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_off'
 * '<S26>'  : 'LACT_Model/Controller/feedback_controller/lcs_err_pos_gain'
 * '<S27>'  : 'LACT_Model/Controller/feedback_controller/activate_ess/Compare To Constant1'
 * '<S28>'  : 'LACT_Model/Controller/feedback_controller/activate_lateral_controller_off/Compare To Constant2'
 * '<S29>'  : 'LACT_Model/Controller/feedback_controller/activate_lateral_controller_off/Compare To Constant3'
 * '<S30>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/Compare To Constant1'
 * '<S31>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/Compare To Constant10'
 * '<S32>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/Compare To Constant2'
 * '<S33>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/Compare To Constant3'
 * '<S34>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/Compare To Constant4'
 * '<S35>'  : 'LACT_Model/Controller/feedback_controller/activate_lcs/IsNegative'
 * '<S36>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/Compare To Constant1'
 * '<S37>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/Compare To Constant2'
 * '<S38>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/Compare To Constant5'
 * '<S39>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/Compare To Constant6'
 * '<S40>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/Compare To Constant7'
 * '<S41>'  : 'LACT_Model/Controller/feedback_controller/activate_lka/IsNegative'
 * '<S42>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/calculate_integral'
 * '<S43>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator'
 * '<S44>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_ramp_down1'
 * '<S45>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/nv_save'
 * '<S46>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/rate_down_limiter'
 * '<S47>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/calculate_integral/ms 2 s'
 * '<S48>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/Compare To Constant'
 * '<S49>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/Compare To Constant1'
 * '<S50>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/Compare To Constant4'
 * '<S51>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/debouncing'
 * '<S52>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/mps2kph'
 * '<S53>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_integrator/simple_flip_flop_E'
 * '<S54>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/enable_ramp_down1/IsNonZero'
 * '<S55>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/nv_save/timer'
 * '<S56>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/nv_save/trigger_nv_save'
 * '<S57>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/rate_down_limiter/mrad 2 rad'
 * '<S58>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/rate_down_limiter/rate_limiter'
 * '<S59>'  : 'LACT_Model/Controller/feedback_controller/integral_term_straight/rate_down_limiter/rate_limiter/Saturation Dynamic'
 * '<S60>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/DetermineLutZ_Multiplier1'
 * '<S61>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/mpsss 2 cmpsss'
 * '<S62>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter'
 * '<S63>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/write_debug'
 * '<S64>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/cmpss 2 mpss'
 * '<S65>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/first_order_low_pass_with_reset1'
 * '<S66>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/lat_acc_wa_limiter'
 * '<S67>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/limit_lateral_jerk_wa'
 * '<S68>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/first_order_low_pass_with_reset1/first_order_IIR_filter_w_reset'
 * '<S69>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/lat_acc_wa_limiter/calc_lateral_acc_limit'
 * '<S70>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/lat_acc_wa_limiter/limit_lateral_acc_wa'
 * '<S71>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S72>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S73>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S74>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_ess/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S75>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/DetermineLutZ_Multiplier1'
 * '<S76>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits'
 * '<S77>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/cmpss 2 mpss'
 * '<S78>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit'
 * '<S79>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter'
 * '<S80>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/write_debug'
 * '<S81>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/DetermineLutZ_Multiplier1/cm 2 m'
 * '<S82>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/DetermineLutZ_Multiplier1/save_div'
 * '<S83>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/dmpss 2 mpss'
 * '<S84>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/dmpsss 2 mpsss'
 * '<S85>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/dmpsss 2 mpsss1'
 * '<S86>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/mps 2 kph'
 * '<S87>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/mps 2 kph1'
 * '<S88>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/add ffwd and cap jerk limits/mps 2 kph2'
 * '<S89>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/Compare To Constant7'
 * '<S90>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/dmpss 2 cmpss'
 * '<S91>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/dmpss 2 cmpss1'
 * '<S92>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/dmpsss 2 cmpsss'
 * '<S93>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/dmpsss 2 cmpsss1'
 * '<S94>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/mps 2 kph'
 * '<S95>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/determine_lat_acc_limit/mps 2 kph1'
 * '<S96>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/cmpss 2 mpss'
 * '<S97>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/first_order_low_pass_with_reset1'
 * '<S98>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/lat_acc_wa_limiter'
 * '<S99>'  : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/limit_lateral_jerk_wa'
 * '<S100>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/first_order_low_pass_with_reset1/first_order_IIR_filter_w_reset'
 * '<S101>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/lat_acc_wa_limiter/calc_lateral_acc_limit'
 * '<S102>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/lat_acc_wa_limiter/limit_lateral_acc_wa'
 * '<S103>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S104>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S105>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S106>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lcs/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S107>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/DetermineLutZ_Multiplier1'
 * '<S108>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/cmpss 2 mpss'
 * '<S109>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit'
 * '<S110>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter'
 * '<S111>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/write_debug'
 * '<S112>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/DetermineLutZ_Multiplier1/cm 2 m'
 * '<S113>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/DetermineLutZ_Multiplier1/save_div'
 * '<S114>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit/Compare To Constant7'
 * '<S115>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit/dmpss 2 cmpss'
 * '<S116>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit/dmpss 2 cmpss1'
 * '<S117>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit/dmpsss 2 cmpsss'
 * '<S118>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/det_lat_acc_limit/dmpsss 2 mpsss'
 * '<S119>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/cmpss 2 mpss'
 * '<S120>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/first_order_low_pass_with_reset1'
 * '<S121>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/lat_acc_wa_limiter'
 * '<S122>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/limit_lateral_jerk_wa'
 * '<S123>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/first_order_low_pass_with_reset1/first_order_IIR_filter_w_reset'
 * '<S124>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/lat_acc_wa_limiter/calc_lateral_acc_limit'
 * '<S125>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/lat_acc_wa_limiter/limit_lateral_acc_wa'
 * '<S126>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S127>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S128>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S129>' : 'LACT_Model/Controller/feedback_controller/lateral_controller_lka/wheel_angle_cmd_filter/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S130>' : 'LACT_Model/Controller/feedback_controller/lcs_err_pos_gain/lc_err_pos_gain_lut'
 * '<S131>' : 'LACT_Model/Controller/pre_control/is_active'
 * '<S132>' : 'LACT_Model/Controller/pre_control/precontrol_enable'
 * '<S133>' : 'LACT_Model/Controller/pre_control/is_active/Compare To Constant1'
 * '<S134>' : 'LACT_Model/Controller/pre_control/precontrol_enable/Compare To Constant'
 * '<S135>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle'
 * '<S136>' : 'LACT_Model/Controller/pre_processing/cm 2 m'
 * '<S137>' : 'LACT_Model/Controller/pre_processing/determine_error_pos_rate'
 * '<S138>' : 'LACT_Model/Controller/pre_processing/determine_is_curve'
 * '<S139>' : 'LACT_Model/Controller/pre_processing/determine_pre_lookup_speed'
 * '<S140>' : 'LACT_Model/Controller/pre_processing/dynamic_ramp_up_rate'
 * '<S141>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain'
 * '<S142>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation'
 * '<S143>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs'
 * '<S144>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/cm2m'
 * '<S145>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_chn_rate_limiter'
 * '<S146>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_limiter'
 * '<S147>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/Compare To Constant1'
 * '<S148>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/Compare To Constant10'
 * '<S149>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/Compare To Constant2'
 * '<S150>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/Compare To Constant3'
 * '<S151>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/Compare To Constant4'
 * '<S152>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/activate_lcs/IsNegative'
 * '<S153>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_chn_rate_limiter/rate_limiter_with_reset'
 * '<S154>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_chn_rate_limiter/rate_limiter_with_reset/Compare To Constant'
 * '<S155>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_chn_rate_limiter/rate_limiter_with_reset/Saturation Dynamic'
 * '<S156>' : 'LACT_Model/Controller/pre_processing/calculate_open_loop_wheel_angle/curvature_limiter/Saturation Dynamic'
 * '<S157>' : 'LACT_Model/Controller/pre_processing/determine_error_pos_rate/first_order_low_pass_with_cut_off_freq_and_reset'
 * '<S158>' : 'LACT_Model/Controller/pre_processing/determine_error_pos_rate/first_order_low_pass_with_cut_off_freq_and_reset/first_order_IIR_filter_w_reset'
 * '<S159>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/Compare To Constant'
 * '<S160>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_hands_on_logic_active'
 * '<S161>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_limiter_request'
 * '<S162>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_rate_limiter'
 * '<S163>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cmps 2 mps1'
 * '<S164>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/hands_on_check'
 * '<S165>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax'
 * '<S166>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax1'
 * '<S167>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax2'
 * '<S168>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/mrad 2 rad'
 * '<S169>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/mrad 2 rad1'
 * '<S170>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_err_rate_based_up_rate_limit'
 * '<S171>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_hands_on_logic_active'
 * '<S172>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_limiter_request'
 * '<S173>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_rate_limiter'
 * '<S174>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_limiter_request/Saturation Dynamic3'
 * '<S175>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_limiter_request/mrad 2 rad'
 * '<S176>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/cap_rate_limiter/Saturation Dynamic'
 * '<S177>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax/Saturation Dynamic4'
 * '<S178>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax1/Saturation Dynamic4'
 * '<S179>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/minMax2/Saturation Dynamic4'
 * '<S180>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_err_rate_based_up_rate_limit/Saturation Dynamic1'
 * '<S181>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_err_rate_based_up_rate_limit/cmps 2 mps'
 * '<S182>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_limiter_request/Saturation Dynamic3'
 * '<S183>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_limiter_request/cm 2 m'
 * '<S184>' : 'LACT_Model/Controller/pre_processing/limit_pos_gain/pos_rate_limiter/Saturation Dynamic'
 * '<S185>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/Compare To Constant'
 * '<S186>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/Compare To Constant1'
 * '<S187>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/Compare To Constant2'
 * '<S188>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/Compare To Constant3'
 * '<S189>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/Saturation Dynamic'
 * '<S190>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/average'
 * '<S191>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/calc_curr_understeer_gradient'
 * '<S192>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/calc_lat_limit_from_model'
 * '<S193>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc'
 * '<S194>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc1'
 * '<S195>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/first_order_low_pass_with_cut_off_freq_and_reset1'
 * '<S196>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/usg_update_conditions'
 * '<S197>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/calc_curr_understeer_gradient/Compare To Zero'
 * '<S198>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/calc_curr_understeer_gradient/cmpss 2 mpss'
 * '<S199>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc/first_order_low_pass_with_cut_off_freq_and_reset'
 * '<S200>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc/first_order_low_pass_with_cut_off_freq_and_reset/first_order_IIR_filter_w_reset'
 * '<S201>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc1/first_order_low_pass_with_cut_off_freq_and_reset'
 * '<S202>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/filt_lat_acc1/first_order_low_pass_with_cut_off_freq_and_reset/first_order_IIR_filter_w_reset'
 * '<S203>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/first_order_low_pass_with_cut_off_freq_and_reset1/first_order_IIR_filter_w_reset'
 * '<S204>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/usg_update_conditions/dmpsss 2 mpsss'
 * '<S205>' : 'LACT_Model/Controller/pre_processing/understeer_grad_estimation/usg_update_conditions/kph 2 mps'
 * '<S206>' : 'LACT_Model/Controller/write_debug/debug_off'
 * '<S207>' : 'LACT_Model/Controller/write_debug/debug_on'
 * '<S208>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm'
 * '<S209>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm1'
 * '<S210>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm2'
 * '<S211>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm3'
 * '<S212>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm5'
 * '<S213>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm6'
 * '<S214>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm7'
 * '<S215>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm8'
 * '<S216>' : 'LACT_Model/Controller/write_debug/debug_on/Nm 2 mNm9'
 * '<S217>' : 'LACT_Model/Controller/write_debug/debug_on/m 2 cm'
 * '<S218>' : 'LACT_Model/Controller/write_debug/debug_on/rad2mrad'
 * '<S219>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg'
 * '<S220>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg1'
 * '<S221>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg10'
 * '<S222>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg11'
 * '<S223>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg12'
 * '<S224>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg13'
 * '<S225>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg14'
 * '<S226>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg15'
 * '<S227>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg2'
 * '<S228>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg8'
 * '<S229>' : 'LACT_Model/Controller/write_debug/debug_on/wa_rad_2_swa_100th_deg9'
 * '<S230>' : 'LACT_Model/convert_host_state/Detect Change'
 * '<S231>' : 'LACT_Model/convert_host_state/Subsystem'
 * '<S232>' : 'LACT_Model/convert_host_state/swa2wa'
 * '<S233>' : 'LACT_Model/convert_host_state/swa2wa1'
 * '<S234>' : 'LACT_Model/convert_host_state/Subsystem/IsNegative'
 * '<S235>' : 'LACT_Model/convert_host_state/Subsystem/first_order_low_pass_with_cut_off_freq_and_reset'
 * '<S236>' : 'LACT_Model/convert_host_state/Subsystem/first_order_low_pass_with_cut_off_freq_and_reset/first_order_IIR_filter_w_reset'
 * '<S237>' : 'LACT_Model/convert_lat_status/R2C'
 * '<S238>' : 'LACT_Model/convert_lat_status/R2C1'
 * '<S239>' : 'LACT_Model/convert_lat_status/road_angle_pre_processing'
 * '<S240>' : 'LACT_Model/convert_lat_status/R2C/Compare To Constant'
 * '<S241>' : 'LACT_Model/convert_lat_status/R2C/Compare To Constant1'
 * '<S242>' : 'LACT_Model/convert_lat_status/R2C/Compare To Zero1'
 * '<S243>' : 'LACT_Model/convert_lat_status/R2C1/Compare To Constant'
 * '<S244>' : 'LACT_Model/convert_lat_status/R2C1/Compare To Constant1'
 * '<S245>' : 'LACT_Model/convert_lat_status/R2C1/Compare To Zero1'
 * '<S246>' : 'LACT_Model/create_output_port/Nm 2 mNm'
 * '<S247>' : 'LACT_Model/create_output_port/update_counter_limited'
 * '<S248>' : 'LACT_Model/create_output_port/wa_rad_2_swa_100th_deg'
 * '<S249>' : 'LACT_Model/create_output_port/update_counter_limited/Compare To Constant'
 */

/*-
 * Requirements for '<Root>': LACT_Model

 *
 * Inherited requirements for '<Root>/Controller':
 *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_123
 *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_124
 *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_122
 *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_559

 */
#endif                                 /* LACT_Model_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
