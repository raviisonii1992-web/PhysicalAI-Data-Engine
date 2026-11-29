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
 *  \file LACT_out.h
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

#ifndef LACT_out_h_
#define LACT_out_h_
#ifndef LACT_out_COMMON_INCLUDES_
#define LACT_out_COMMON_INCLUDES_
#include "dfloat.h"
#include "dstdint.h"
#include "replacement_bool_type.h"
#endif                                 /* LACT_out_COMMON_INCLUDES_ */

#include "LACT_out_types.h"
#include <string.h>

/* Includes for objects with custom storage classes */
#include "LACT_common.h"

extern void LACT_out_Init(void);
extern void LACT_out_Disable(void);
extern void LACT_out(const LACT_internal_bus_T *rtu_internal_bus, const LACT_veh_data_T *rtu_vehicle_bus, f32
                     rtu_pre_control_value, f32 rtu_control_torque, f32 *rty_torque_request, u8
                     *rty_steering_control_factor);

/* Model reference registration function */
extern void LACT_out_initialize(void);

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
 * '<Root>' : 'LACT_out'
 * '<S1>'   : 'LACT_out/add_torque_request_components'
 * '<S2>'   : 'LACT_out/bridging_gradual_rate'
 * '<S3>'   : 'LACT_out/driver_torque_based_ratio_reduction'
 * '<S4>'   : 'LACT_out/driver_torque_rampdown'
 * '<S5>'   : 'LACT_out/final_torque_request_generation'
 * '<S6>'   : 'LACT_out/freeze_control_torque'
 * '<S7>'   : 'LACT_out/hold_control_mode'
 * '<S8>'   : 'LACT_out/sign_based_rate_limit'
 * '<S9>'   : 'LACT_out/write_debug'
 * '<S10>'  : 'LACT_out/bridging_gradual_rate/Subsystem2'
 * '<S11>'  : 'LACT_out/bridging_gradual_rate/activate_rate1'
 * '<S12>'  : 'LACT_out/bridging_gradual_rate/gradual_rate_logic1'
 * '<S13>'  : 'LACT_out/bridging_gradual_rate/rate_limiter'
 * '<S14>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant'
 * '<S15>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant1'
 * '<S16>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant10'
 * '<S17>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant11'
 * '<S18>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant12'
 * '<S19>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant2'
 * '<S20>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant3'
 * '<S21>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant4'
 * '<S22>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant5'
 * '<S23>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant6'
 * '<S24>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant7'
 * '<S25>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant8'
 * '<S26>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Compare To Constant9'
 * '<S27>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/Detect Increase'
 * '<S28>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/IsNegative'
 * '<S29>'  : 'LACT_out/bridging_gradual_rate/activate_rate1/IsNegative1'
 * '<S30>'  : 'LACT_out/bridging_gradual_rate/gradual_rate_logic1/Compare To Constant1'
 * '<S31>'  : 'LACT_out/bridging_gradual_rate/gradual_rate_logic1/Detect Decrease'
 * '<S32>'  : 'LACT_out/bridging_gradual_rate/rate_limiter/rate_limiter_with_reset'
 * '<S33>'  : 'LACT_out/bridging_gradual_rate/rate_limiter/rate_limiter_with_reset/Compare To Constant'
 * '<S34>'  : 'LACT_out/bridging_gradual_rate/rate_limiter/rate_limiter_with_reset/Saturation Dynamic'
 * '<S35>'  : 'LACT_out/driver_torque_based_ratio_reduction/Compare To Zero'
 * '<S36>'  : 'LACT_out/driver_torque_based_ratio_reduction/Compare To Zero1'
 * '<S37>'  : 'LACT_out/driver_torque_based_ratio_reduction/Detect Change'
 * '<S38>'  : 'LACT_out/driver_torque_based_ratio_reduction/IsNegative1'
 * '<S39>'  : 'LACT_out/driver_torque_based_ratio_reduction/cm 2 m'
 * '<S40>'  : 'LACT_out/driver_torque_based_ratio_reduction/driver_torque_ratio'
 * '<S41>'  : 'LACT_out/driver_torque_based_ratio_reduction/first_order_low_pass_with_cut_off_freq_and_reset'
 * '<S42>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode'
 * '<S43>'  : 'LACT_out/driver_torque_based_ratio_reduction/rate_limiter_with_reset'
 * '<S44>'  : 'LACT_out/driver_torque_based_ratio_reduction/first_order_low_pass_with_cut_off_freq_and_reset/first_order_IIR_filter_w_reset'
 * '<S45>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant1'
 * '<S46>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant3'
 * '<S47>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant4'
 * '<S48>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant5'
 * '<S49>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant6'
 * '<S50>'  : 'LACT_out/driver_torque_based_ratio_reduction/is_lka_control_mode/Compare To Constant7'
 * '<S51>'  : 'LACT_out/driver_torque_based_ratio_reduction/rate_limiter_with_reset/Compare To Constant'
 * '<S52>'  : 'LACT_out/driver_torque_based_ratio_reduction/rate_limiter_with_reset/Saturation Dynamic'
 * '<S53>'  : 'LACT_out/driver_torque_rampdown/Nm 2 mNm'
 * '<S54>'  : 'LACT_out/driver_torque_rampdown/mNm 2 Nm'
 * '<S55>'  : 'LACT_out/driver_torque_rampdown/min_max'
 * '<S56>'  : 'LACT_out/driver_torque_rampdown/min_max2'
 * '<S57>'  : 'LACT_out/driver_torque_rampdown/min_max3'
 * '<S58>'  : 'LACT_out/driver_torque_rampdown/min_max4'
 * '<S59>'  : 'LACT_out/driver_torque_rampdown/min_max/minMax'
 * '<S60>'  : 'LACT_out/driver_torque_rampdown/min_max/minMax/Saturation Dynamic4'
 * '<S61>'  : 'LACT_out/driver_torque_rampdown/min_max2/minMax'
 * '<S62>'  : 'LACT_out/driver_torque_rampdown/min_max2/minMax/Saturation Dynamic4'
 * '<S63>'  : 'LACT_out/driver_torque_rampdown/min_max3/minMax'
 * '<S64>'  : 'LACT_out/driver_torque_rampdown/min_max3/minMax/Saturation Dynamic4'
 * '<S65>'  : 'LACT_out/driver_torque_rampdown/min_max4/minMax'
 * '<S66>'  : 'LACT_out/driver_torque_rampdown/min_max4/minMax/Saturation Dynamic4'
 * '<S67>'  : 'LACT_out/freeze_control_torque/Compare To Constant'
 * '<S68>'  : 'LACT_out/freeze_control_torque/Compare To Constant1'
 * '<S69>'  : 'LACT_out/freeze_control_torque/Compare To Zero'
 * '<S70>'  : 'LACT_out/freeze_control_torque/Compare To Zero1'
 * '<S71>'  : 'LACT_out/freeze_control_torque/simple_flip_flop_E'
 * '<S72>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant1'
 * '<S73>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant2'
 * '<S74>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant3'
 * '<S75>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant4'
 * '<S76>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant5'
 * '<S77>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant6'
 * '<S78>'  : 'LACT_out/sign_based_rate_limit/Compare To Constant7'
 * '<S79>'  : 'LACT_out/sign_based_rate_limit/Dynamic_absolute_rate_limit'
 * '<S80>'  : 'LACT_out/write_debug/debug_off'
 * '<S81>'  : 'LACT_out/write_debug/debug_on'
 * '<S82>'  : 'LACT_out/write_debug/debug_on/Nm 2 mNm'
 * '<S83>'  : 'LACT_out/write_debug/debug_on/Nm 2 mNm1'
 */

/*-
 * Requirements for '<Root>': LACT_out

 */
#endif                                 /* LACT_out_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
