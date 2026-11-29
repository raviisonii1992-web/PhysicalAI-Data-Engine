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
 *  \file LACT_Core.h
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

#ifndef LACT_Core_h_
#define LACT_Core_h_
#ifndef LACT_Core_COMMON_INCLUDES_
#define LACT_Core_COMMON_INCLUDES_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#endif                                 /* LACT_Core_COMMON_INCLUDES_ */

#include "LACT_Core_types.h"
#include "sim_lact_cfg.h"
#include <string.h>

/* Includes for objects with custom storage classes */
#include "LACT_common.h"

/* Block signals and states (default storage) for system '<S12>/rate_limiter_with_reset' */
typedef struct
{
    f32 ResettableDelay_DSTATE;        /* '<S15>/Resettable Delay' */
    bool_T icLoad;                     /* '<S15>/Resettable Delay' */
}
DW_rate_limiter_with_reset_LACT_Core_T;

/* Block signals and states (default storage) for system '<S19>/hold_value' */
typedef struct
{
    f32 UnitDelay_DSTATE;              /* '<S25>/Unit Delay' */
}
DW_hold_value_LACT_Core_T;

/* Block signals and states (default storage) for system '<S19>/rate_limiter_with_reset' */
typedef struct
{
    f32 ResettableDelay_DSTATE;        /* '<S28>/Resettable Delay' */
    bool_T icLoad;                     /* '<S28>/Resettable Delay' */
}
DW_rate_limiter_with_reset_LACT_Core_i_T;

/* Block signals and states (default storage) for model 'LACT_Core' */
typedef struct
{
    DW_rate_limiter_with_reset_LACT_Core_T rate_limiter_with_reset_g;/* '<S35>/rate_limiter_with_reset' */
    DW_rate_limiter_with_reset_LACT_Core_i_T rate_limiter_with_reset_b;/* '<S19>/rate_limiter_with_reset' */
    DW_hold_value_LACT_Core_T hold_value2;/* '<S19>/hold_value2' */
    DW_hold_value_LACT_Core_T hold_value1;/* '<S19>/hold_value1' */
    DW_hold_value_LACT_Core_T hold_value;/* '<S19>/hold_value' */
    DW_rate_limiter_with_reset_LACT_Core_T rate_limiter_with_reset;/* '<S12>/rate_limiter_with_reset' */
    f32 DiscreteTimeIntegrator1_DSTATE;/* '<S18>/Discrete-Time Integrator1' */
    f32 UnitDelay1_DSTATE;             /* '<S19>/Unit Delay1' */
    f32 UnitDelay3_DSTATE;             /* '<S19>/Unit Delay3' */
    f32 UnitDelay4_DSTATE;             /* '<S19>/Unit Delay4' */
    si8 DelayInput1_DSTATE;            /* '<S22>/Delay Input1' */
    si8 DiscreteTimeIntegrator1_PrevResetState;/* '<S18>/Discrete-Time Integrator1' */
    bool_T DelayInput1_DSTATE_d;       /* '<S23>/Delay Input1' */
    bool_T TmpModelReferenceSubsystem_MODE;/* synthesized block */
}
DW_LACT_Core_f_T;

/* Invariant block signals for system '<S19>/rate_limiter_with_reset' */
typedef struct
{
    const f32 deltafalllimit;          /* '<S28>/delta fall limit' */
    const f32 deltariselimit;          /* '<S28>/delta rise limit' */
}
ConstB_rate_limiter_with_reset_LACT_Core_p_T;

/* Invariant block signals for model 'LACT_Core' */
typedef struct
{
    ConstB_rate_limiter_with_reset_LACT_Core_p_T rate_limiter_with_reset_b;/* '<S19>/rate_limiter_with_reset' */
}
ConstB_LACT_Core_h_T;

typedef struct
{
    DW_LACT_Core_f_T rtdw;
}
MdlrefDW_LACT_Core_T;

/* Model reference registration function */
extern void LACT_Core_initialize(DW_LACT_Core_f_T *localDW);
extern void LACT_Core_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_Core_T *localDW);
extern void LACT_Core_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_Core_T *localDW);
extern void LACT_Core_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32
    rtu_timestep, f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_Core_T *localDW);
extern void LACT_Core_hold_value_Init(DW_hold_value_LACT_Core_T *localDW);
extern void LACT_Core_hold_value_Reset(DW_hold_value_LACT_Core_T *localDW);
extern f32 LACT_Core_hold_value(f32 rtu_value_in, bool_T rtu_update, bool_T rtu_reset, DW_hold_value_LACT_Core_T
    *localDW);
extern void LACT_Core_rate_limiter_with_reset_j_Init(DW_rate_limiter_with_reset_LACT_Core_i_T *localDW);
extern void LACT_Core_rate_limiter_with_reset_i_Reset(DW_rate_limiter_with_reset_LACT_Core_i_T *localDW);
extern void LACT_Core_rate_limiter_with_reset_b(bool_T rtu_reset, f32 rtu_u, f32 rtu_IC, f32 *rty_out, bool_T
    *rty_filter_active, const ConstB_rate_limiter_with_reset_LACT_Core_p_T *localC,
    DW_rate_limiter_with_reset_LACT_Core_i_T *localDW);
extern void LACT_Core_Init(DW_LACT_Core_f_T *localDW);
extern void LACT_Core_Reset(DW_LACT_Core_f_T *localDW);
extern void LACT_Core_Disable(f32 *rty_LC_core_wheel_angle_cmd, f32 *rty_lc_err_pos_gain, DW_LACT_Core_f_T *localDW);
extern void LACT_Core(const LACT_internal_bus_T *rtu_internal_bus, const LACT_veh_data_T *rtu_vehicle_data, f32
                      rtu_multiplier_multi_pos_err, f32 rtu_multiplier_multi_cap_err, const LACT_core_parameters_T
                      *rtu_param_bus, bool_T rtu_Enable, f32 *rty_LC_core_wheel_angle_cmd, LACT_core_debug_T
                      *rty_core_debug, f32 *rty_lc_err_pos_gain, DW_LACT_Core_f_T *localDW);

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
 * '<Root>' : 'LACT_Core'
 * '<S1>'   : 'LACT_Core/ang_rate_limiter'
 * '<S2>'   : 'LACT_Core/calc_angle_term'
 * '<S3>'   : 'LACT_Core/calc_feedforward_term'
 * '<S4>'   : 'LACT_Core/calc_integral_curve_term'
 * '<S5>'   : 'LACT_Core/calc_pos_lah_term'
 * '<S6>'   : 'LACT_Core/calc_road_banking_term'
 * '<S7>'   : 'LACT_Core/calc_yaw_rate_term'
 * '<S8>'   : 'LACT_Core/enable_integrator'
 * '<S9>'   : 'LACT_Core/ffwd_rate_limiter'
 * '<S10>'  : 'LACT_Core/lat_acc_wa_limiter'
 * '<S11>'  : 'LACT_Core/write_debug'
 * '<S12>'  : 'LACT_Core/ang_rate_limiter/limit_lateral_jerk_wa'
 * '<S13>'  : 'LACT_Core/ang_rate_limiter/mpsss 2 cmpsss'
 * '<S14>'  : 'LACT_Core/ang_rate_limiter/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S15>'  : 'LACT_Core/ang_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S16>'  : 'LACT_Core/ang_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S17>'  : 'LACT_Core/ang_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S18>'  : 'LACT_Core/calc_integral_curve_term/curve_integrator'
 * '<S19>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit'
 * '<S20>'  : 'LACT_Core/calc_integral_curve_term/mrad 2 rad'
 * '<S21>'  : 'LACT_Core/calc_integral_curve_term/ms 2 s'
 * '<S22>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/Detect Change'
 * '<S23>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/Detect Decrease'
 * '<S24>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/Saturation Dynamic1'
 * '<S25>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/hold_value'
 * '<S26>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/hold_value1'
 * '<S27>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/hold_value2'
 * '<S28>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/rate_limiter_with_reset'
 * '<S29>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/rate_limiter_with_reset/Compare To Constant'
 * '<S30>'  : 'LACT_Core/calc_integral_curve_term/decay_and_limit/rate_limiter_with_reset/Saturation Dynamic'
 * '<S31>'  : 'LACT_Core/enable_integrator/Compare To Constant'
 * '<S32>'  : 'LACT_Core/enable_integrator/Compare To Constant1'
 * '<S33>'  : 'LACT_Core/enable_integrator/Compare To Constant2'
 * '<S34>'  : 'LACT_Core/enable_integrator/Compare To Constant3'
 * '<S35>'  : 'LACT_Core/ffwd_rate_limiter/limit_lateral_jerk_wa'
 * '<S36>'  : 'LACT_Core/ffwd_rate_limiter/mpsss 2 cmpsss'
 * '<S37>'  : 'LACT_Core/ffwd_rate_limiter/limit_lateral_jerk_wa/calc_lateral_jerk_limit'
 * '<S38>'  : 'LACT_Core/ffwd_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset'
 * '<S39>'  : 'LACT_Core/ffwd_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset/Compare To Constant'
 * '<S40>'  : 'LACT_Core/ffwd_rate_limiter/limit_lateral_jerk_wa/rate_limiter_with_reset/Saturation Dynamic'
 * '<S41>'  : 'LACT_Core/lat_acc_wa_limiter/calc_lateral_acc_limit'
 * '<S42>'  : 'LACT_Core/lat_acc_wa_limiter/limit_lateral_acc_wa'
 */

/*-
 * Requirements for '<Root>': LACT_Core

 */
#endif                                 /* LACT_Core_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
