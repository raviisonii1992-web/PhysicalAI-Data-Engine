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
 *  \file LACT_out_private.h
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

#ifndef LACT_out_private_h_
#define LACT_out_private_h_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#include "zero_crossing_types.h"
#include "LACT_out_types.h"
#include "sim_casp_fun.h"
#include "sim_lact_dbg.h"
#include "sim_lact_cfg.h"
#include "sim_DADI_full_cfg_S.h"

/* Includes for objects with custom storage classes */
#include "lact_internal.h"

/* Block signals and states (default storage) for system '<S13>/rate_limiter_with_reset' */
typedef struct
{
    f32 ResettableDelay_DSTATE;        /* '<S32>/Resettable Delay' */
    bool_T icLoad;                     /* '<S32>/Resettable Delay' */
}
DW_rate_limiter_with_reset_LACT_out_T;

/* Block signals and states (default storage) for system '<S3>/rate_limiter_with_reset' */
typedef struct
{
    f32 ResettableDelay_DSTATE;        /* '<S43>/Resettable Delay' */
    bool_T icLoad;                     /* '<S43>/Resettable Delay' */
}
DW_rate_limiter_with_reset_LACT_out_k_T;

/* Block signals and states (default storage) for system '<S6>/simple_flip_flop_E' */
typedef struct
{
    bool_T UnitDelay_DSTATE;           /* '<S71>/Unit Delay' */
}
DW_simple_flip_flop_E_LACT_out_T;

/* Block signals and states (default storage) for model 'LACT_out' */
typedef struct
{
    DW_simple_flip_flop_E_LACT_out_T simple_flip_flop_E;/* '<S6>/simple_flip_flop_E' */
    DW_rate_limiter_with_reset_LACT_out_k_T rate_limiter_with_reset_o;/* '<S3>/rate_limiter_with_reset' */
    DW_rate_limiter_with_reset_LACT_out_T rate_limiter_with_reset;/* '<S13>/rate_limiter_with_reset' */
    f32 control_torque_filtered;       /* '<S8>/Dynamic_absolute_rate_limit' */
    f32 control_torque_freezed;        /* '<S6>/Switch' */
    f32 UnitConversion;                /* '<S54>/Unit Conversion' */
    f32 Switch2;                       /* '<S3>/Switch2' */
    f32 torque_request_bridged;        /* '<S10>/Switch' */
    f32 DifferenceInputs2;             /* '<S32>/Difference Inputs2' */
    f32 torque_request_raw;            /* '<S1>/Multiport Switch2' */
    f32 UnitDelay2_DSTATE;             /* '<S8>/Unit Delay2' */
    f32 Delay1_DSTATE;                 /* '<S6>/Delay1' */
    f32 Delay_DSTATE;                  /* '<S44>/Delay' */
    f32 Delay1_DSTATE_d;               /* '<S2>/Delay1' */
    CASP_lat_control_mode_T saved_control_mode;/* '<S7>/Switch' */
    CASP_lat_control_mode_T Delay_DSTATE_h;/* '<S7>/Delay' */
    CASP_lat_control_mode_T DelayInput1_DSTATE;/* '<S37>/Delay Input1' */
    si16 Delay_DSTATE_c;               /* '<S6>/Delay' */
    bool_T LogicalOperator6;           /* '<S71>/Logical Operator6' */
    bool_T UnitDelay_DSTATE;           /* '<S44>/Unit Delay' */
    bool_T Delay_DSTATE_b;             /* '<S2>/Delay' */
    bool_T UnitDelay_DSTATE_b;         /* '<S11>/Unit Delay' */
    bool_T UnitDelay1_DSTATE;          /* '<S11>/Unit Delay1' */
    bool_T UnitDelay2_DSTATE_i;        /* '<S11>/Unit Delay2' */
    bool_T UnitDelay3_DSTATE;          /* '<S11>/Unit Delay3' */
    bool_T DelayInput1_DSTATE_i;       /* '<S27>/Delay Input1' */
    bool_T DelayInput1_DSTATE_c;       /* '<S31>/Delay Input1' */
    bool_T Delay_DSTATE_p;             /* '<S12>/Delay' */
    bool_T icLoad;                     /* '<S44>/Delay' */
    bool_T icLoad_a;                   /* '<S12>/Delay' */
    bool_T rate_limiter_MODE;          /* '<S2>/rate_limiter' */
}
DW_LACT_out_f_T;

/* Zero-crossing (trigger) state for model 'LACT_out' */
typedef struct
{
    ZCSigState Delay_Reset_ZCE;        /* '<S12>/Delay' */
}
ZCE_LACT_out_T;

/* Invariant block signals for system '<S3>/rate_limiter_with_reset' */
typedef struct
{
    const f32 deltafalllimit;          /* '<S43>/delta fall limit' */
}
ConstB_rate_limiter_with_reset_LACT_out_n_T;

/* Invariant block signals for model 'LACT_out' */
typedef struct
{
    const f32 UnaryMinus;              /* '<S3>/Unary Minus' */
    ConstB_rate_limiter_with_reset_LACT_out_n_T rate_limiter_with_reset_o;/* '<S3>/rate_limiter_with_reset' */
}
ConstB_LACT_out_h_T;

extern void LACT_out_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_out_T *localDW);
extern void LACT_out_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_out_T *localDW);
extern void LACT_out_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32
    rtu_timestep, f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_out_T *localDW);
extern void LACT_out_rate_limiter_with_reset_o_Init(DW_rate_limiter_with_reset_LACT_out_k_T *localDW);
extern void LACT_out_rate_limiter_with_reset_o(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_IC, f32 rtu_timestep,
    f32 *rty_out, bool_T *rty_filter_active, const ConstB_rate_limiter_with_reset_LACT_out_n_T *localC,
    DW_rate_limiter_with_reset_LACT_out_k_T *localDW);
extern f32 LACT_out_min_max(f32 rtu_In, u16 rtp_max_abs);
extern void LACT_out_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, bool_T *rty_flag,
    DW_simple_flip_flop_E_LACT_out_T *localDW);
extern void LACT_out_add_torque_request_components(void);
extern void LACT_out_bridging_gradual_rate_Init(void);
extern void LACT_out_bridging_gradual_rate_Disable(void);
extern void LACT_out_bridging_gradual_rate(void);
extern void LACT_out_driver_torque_based_ratio_reduction_Init(void);
extern void LACT_out_driver_torque_based_ratio_reduction(CASP_lat_control_mode_T rtu_control_mode, f32
    rtu_control_torque, f32 rtu_steer_wheel_torque, f32 rtu_veh_vel, const LACT_internal_bus_T *rtu_internal_bus, f32
    *rty_torque_based_ratio);
extern void LACT_out_driver_torque_rampdown(void);
extern void LACT_out_final_torque_request_generation(void);
extern void LACT_out_freeze_control_torque(void);
extern void LACT_out_sign_based_rate_limit(void);

/* Invariant block signals (default storage) */
extern const ConstB_LACT_out_h_T LACT_out_ConstB;

/* Block states (default storage) */
extern DW_LACT_out_f_T LACT_out_DW;

/* Previous zero-crossings (trigger) states */
extern ZCE_LACT_out_T LACT_out_PrevZCX;

/* Declare global variables for system: model 'LACT_out' */
extern const LACT_internal_bus_T *LACT_out_rtu_internal_bus;/* '<Root>/internal_bus' */
extern f32 LACT_out_rtu_pre_control_value;/* '<Root>/pre_control_value' */
extern f32 LACT_out_rtu_control_torque;/* '<Root>/control_torque' */
extern f32 *LACT_out_rty_torque_request;/* '<Root>/torque_request' */
extern u8 *LACT_out_rty_steering_control_factor;/* '<Root>/steering_control_factor' */

/* Exported data declaration */

/* Const memory section */
/* Declaration for custom storage class: ExternConstPtr */
extern const LACT_cfg_T *gp_lact_cfg;  /* Referenced by:
                                        * '<S3>/config1'
                                        * '<S3>/config2'
                                        * '<S3>/config4'
                                        * '<S3>/core_params1'
                                        * '<S3>/core_params2'
                                        * '<S4>/min_max'
                                        * '<S4>/min_max2'
                                        * '<S4>/min_max3'
                                        * '<S4>/min_max4'
                                        * '<S8>/Constant1'
                                        * '<S8>/Constant2'
                                        * '<S8>/Constant3'
                                        * '<S11>/ke_wheelbase1'
                                        * '<S11>/ke_wheelbase6'
                                        * '<S13>/Constant'
                                        */

/* Module configuration */
extern const CASP_variant_cfg_T *gp_lact_var_config;/* Referenced by: '<S3>/config3' */

/* Variant configuration */
#endif                                 /* LACT_out_private_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
