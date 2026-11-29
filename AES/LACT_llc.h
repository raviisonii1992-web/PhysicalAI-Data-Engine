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
 *  \file LACT_llc.h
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

#ifndef LACT_llc_h_
#define LACT_llc_h_
#ifndef LACT_llc_COMMON_INCLUDES_
#define LACT_llc_COMMON_INCLUDES_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#endif                                 /* LACT_llc_COMMON_INCLUDES_ */

#include "LACT_llc_types.h"
#include "sim_lact_cfg.h"
#include <string.h>

/* Block signals and states (default storage) for system '<S1>/simple_flip_flop_E' */
typedef struct
{
    bool_T UnitDelay_DSTATE;           /* '<S8>/Unit Delay' */
}
DW_simple_flip_flop_E_LACT_llc_T;

/* Block signals and states (default storage) for model 'LACT_llc' */
typedef struct
{
    DW_simple_flip_flop_E_LACT_llc_T simple_flip_flop_E;/* '<S1>/simple_flip_flop_E' */
    f32 Filter1_DSTATE;                /* '<S13>/Filter1' */
    f32 Filter_DSTATE;                 /* '<S12>/Filter' */
    f32 Delay_DSTATE;                  /* '<S15>/Delay' */
    f32 Delay1_DSTATE;                 /* '<S2>/Delay1' */
    f32 PrevY;                         /* '<S18>/Backlash' */
    u8 Filter1_IC_LOADING;             /* '<S13>/Filter1' */
    u8 Filter_IC_LOADING;              /* '<S12>/Filter' */
    bool_T TmpModelReferenceSubsystem_MODE;/* synthesized block */
}
DW_LACT_llc_f_T;

typedef struct
{
    DW_LACT_llc_f_T rtdw;
}
MdlrefDW_LACT_llc_T;

/* Model reference registration function */
extern void LACT_llc_initialize(DW_LACT_llc_f_T *localDW);
extern void LACT_llc_simple_flip_flop_E_Init(DW_simple_flip_flop_E_LACT_llc_T *localDW);
extern void LACT_llc_simple_flip_flop_E_Reset(DW_simple_flip_flop_E_LACT_llc_T *localDW);
extern bool_T LACT_llc_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, DW_simple_flip_flop_E_LACT_llc_T *localDW);
extern void LACT_llc_Init(DW_LACT_llc_f_T *localDW);
extern void LACT_llc_Reset(DW_LACT_llc_f_T *localDW);
extern void LACT_llc_Disable(DW_LACT_llc_f_T *localDW);
extern void LACT_llc(const LACT_internal_bus_T *rtu_internal_bus, f32 rtu_wheel_angle_cmd, const LACT_veh_data_T
                     *rtu_vehicle_data, const LACT_llc_config_T *rtu_param_bus, bool_T rtu_Enable, f32
                     *rty_control_torque, LACT_llc_debug_T *rty_llc_debug, DW_LACT_llc_f_T *localDW);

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
 * '<Root>' : 'LACT_llc'
 * '<S1>'   : 'LACT_llc/enable_integrator'
 * '<S2>'   : 'LACT_llc/limit_lateral_acc_torque'
 * '<S3>'   : 'LACT_llc/pd_controller'
 * '<S4>'   : 'LACT_llc/write_debug'
 * '<S5>'   : 'LACT_llc/enable_integrator/Compare To Constant'
 * '<S6>'   : 'LACT_llc/enable_integrator/Compare To Constant1'
 * '<S7>'   : 'LACT_llc/enable_integrator/mps2kph'
 * '<S8>'   : 'LACT_llc/enable_integrator/simple_flip_flop_E'
 * '<S9>'   : 'LACT_llc/limit_lateral_acc_torque/determin_torque_raw_reducing'
 * '<S10>'  : 'LACT_llc/limit_lateral_acc_torque/determin_torque_raw_reducing/Compare To Zero'
 * '<S11>'  : 'LACT_llc/limit_lateral_acc_torque/determin_torque_raw_reducing/Compare To Zero1'
 * '<S12>'  : 'LACT_llc/pd_controller/calc_llc_d_term'
 * '<S13>'  : 'LACT_llc/pd_controller/calc_llc_ffwd_d_term'
 * '<S14>'  : 'LACT_llc/pd_controller/calc_llc_ffwd_p_term'
 * '<S15>'  : 'LACT_llc/pd_controller/calc_llc_i_term'
 * '<S16>'  : 'LACT_llc/pd_controller/calc_llc_p_term'
 * '<S17>'  : 'LACT_llc/pd_controller/ffwd_switch'
 * '<S18>'  : 'LACT_llc/pd_controller/calc_llc_ffwd_d_term/decide_curve_entry'
 * '<S19>'  : 'LACT_llc/pd_controller/calc_llc_ffwd_d_term/decide_curve_entry/Compare To Zero'
 * '<S20>'  : 'LACT_llc/pd_controller/calc_llc_i_term/minMax'
 * '<S21>'  : 'LACT_llc/pd_controller/calc_llc_i_term/minMax/Saturation Dynamic4'
 */

/*-
 * Requirements for '<Root>': LACT_llc

 */
#endif                                 /* LACT_llc_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
