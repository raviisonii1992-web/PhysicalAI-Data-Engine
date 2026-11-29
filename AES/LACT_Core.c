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
 *  \file LACT_Core.c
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

#include "tmp_pdf.h"
#include "LACT_Core.h"
#include "replacement_bool_type.h"
#include "dfloat.h"
#include "LACT_Core_types.h"
#include "sim_lact_cfg.h"
#include "ADSP_mtli.h"
#include "LACT_Core_private.h"
#include "dstdint.h"
#include "sim_DADI_full_cfg_S.h"
#include "intrp1d_fu32fla.h"
#include "LACT_common.h"
#include <string.h>

/*
 * System initialize for atomic system:
 *    '<S12>/rate_limiter_with_reset'
 *    '<S35>/rate_limiter_with_reset'
 */
void LACT_Core_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_Core_T *localDW)
{
    /* InitializeConditions for Delay: '<S15>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/*
 * System reset for atomic system:
 *    '<S12>/rate_limiter_with_reset'
 *    '<S35>/rate_limiter_with_reset'
 */
void LACT_Core_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_Core_T *localDW)
{
    /* InitializeConditions for Delay: '<S15>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/*
 * Output and update for atomic system:
 *    '<S12>/rate_limiter_with_reset'
 *    '<S35>/rate_limiter_with_reset'
 */
void LACT_Core_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32 rtu_timestep,
    f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_Core_T *localDW)
{
    f32 rtb_UkYk1;
    f32 rtb_deltafalllimit;
    f32 rtb_deltariselimit;
    f32 tmp;

    /* Delay: '<S15>/Resettable Delay' */
    localDW->icLoad = (rtu_reset || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->ResettableDelay_DSTATE = rtu_IC;
    }

    /* Product: '<S15>/delta rise limit' */
    rtb_deltariselimit = rtu_up * rtu_timestep;

    /* Sum: '<S15>/Difference Inputs1' incorporates:
     *  Delay: '<S15>/Resettable Delay'
     */
    rtb_UkYk1 = rtu_u - localDW->ResettableDelay_DSTATE;

    /* Product: '<S15>/delta fall limit' */
    rtb_deltafalllimit = rtu_lo * rtu_timestep;

    /* Switch: '<S17>/Switch2' incorporates:
     *  RelationalOperator: '<S17>/LowerRelop1'
     *  RelationalOperator: '<S17>/UpperRelop'
     *  Switch: '<S17>/Switch'
     */
    if (rtb_UkYk1 > rtb_deltariselimit)
    {
        tmp = rtb_deltariselimit;
    }
    else if (rtb_UkYk1 < rtb_deltafalllimit)
    {
        /* Switch: '<S17>/Switch' */
        tmp = rtb_deltafalllimit;
    }
    else
    {
        tmp = rtb_UkYk1;
    }

    /* Sum: '<S15>/Difference Inputs2' incorporates:
     *  Delay: '<S15>/Resettable Delay'
     *  Switch: '<S17>/Switch2'
     */
    *rty_out = tmp + localDW->ResettableDelay_DSTATE;

    /* RelationalOperator: '<S16>/Compare' incorporates:
     *  Abs: '<S15>/Abs'
     *  Constant: '<S16>/Constant'
     *  Sum: '<S15>/Difference Inputs3'
     */
    *rty_filter_active = (MTLI_AbsF32(rtu_u - (*rty_out)) <= 2.22044605E-16F);

    /* Update for Delay: '<S15>/Resettable Delay' */
    localDW->icLoad = FALSE;
    localDW->ResettableDelay_DSTATE = *rty_out;
}

/*
 * System initialize for atomic system:
 *    '<S19>/hold_value'
 *    '<S19>/hold_value1'
 *    '<S19>/hold_value2'
 */
void LACT_Core_hold_value_Init(DW_hold_value_LACT_Core_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S25>/Unit Delay' */
    localDW->UnitDelay_DSTATE = 0.0F;
}

/*
 * System reset for atomic system:
 *    '<S19>/hold_value'
 *    '<S19>/hold_value1'
 *    '<S19>/hold_value2'
 */
void LACT_Core_hold_value_Reset(DW_hold_value_LACT_Core_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S25>/Unit Delay' */
    localDW->UnitDelay_DSTATE = 0.0F;
}

/*
 * Output and update for atomic system:
 *    '<S19>/hold_value'
 *    '<S19>/hold_value1'
 *    '<S19>/hold_value2'
 */
f32 LACT_Core_hold_value(f32 rtu_value_in, bool_T rtu_update, bool_T rtu_reset, DW_hold_value_LACT_Core_T *localDW)
{
    f32 rty_hold_value_0;

    /* Switch: '<S25>/Switch' incorporates:
     *  Logic: '<S25>/Logical Operator'
     *  UnitDelay: '<S25>/Unit Delay'
     */
    if (rtu_reset || rtu_update)
    {
        /* Switch: '<S25>/Switch1' incorporates:
         *  Constant: '<S25>/const2'
         */
        if (rtu_reset)
        {
            rty_hold_value_0 = 0.0F;
        }
        else
        {
            rty_hold_value_0 = rtu_value_in;
        }

        /* End of Switch: '<S25>/Switch1' */
    }
    else
    {
        rty_hold_value_0 = localDW->UnitDelay_DSTATE;
    }

    /* End of Switch: '<S25>/Switch' */

    /* Update for UnitDelay: '<S25>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rty_hold_value_0;
    return rty_hold_value_0;
}

/* System initialize for atomic system: '<S19>/rate_limiter_with_reset' */
void LACT_Core_rate_limiter_with_reset_j_Init(DW_rate_limiter_with_reset_LACT_Core_i_T *localDW)
{
    /* InitializeConditions for Delay: '<S28>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/* System reset for atomic system: '<S19>/rate_limiter_with_reset' */
void LACT_Core_rate_limiter_with_reset_i_Reset(DW_rate_limiter_with_reset_LACT_Core_i_T *localDW)
{
    /* InitializeConditions for Delay: '<S28>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/* Output and update for atomic system: '<S19>/rate_limiter_with_reset' */
void LACT_Core_rate_limiter_with_reset_b(bool_T rtu_reset, f32 rtu_u, f32 rtu_IC, f32 *rty_out, bool_T
    *rty_filter_active, const ConstB_rate_limiter_with_reset_LACT_Core_p_T *localC,
    DW_rate_limiter_with_reset_LACT_Core_i_T *localDW)
{
    f32 rtb_UkYk1;
    f32 tmp;

    /* Delay: '<S28>/Resettable Delay' */
    localDW->icLoad = (rtu_reset || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->ResettableDelay_DSTATE = rtu_IC;
    }

    /* Sum: '<S28>/Difference Inputs1' incorporates:
     *  Delay: '<S28>/Resettable Delay'
     */
    rtb_UkYk1 = rtu_u - localDW->ResettableDelay_DSTATE;

    /* Switch: '<S30>/Switch2' incorporates:
     *  RelationalOperator: '<S30>/LowerRelop1'
     *  RelationalOperator: '<S30>/UpperRelop'
     *  Switch: '<S30>/Switch'
     */
    if (rtb_UkYk1 > localC->deltariselimit)
    {
        tmp = localC->deltariselimit;
    }
    else if (rtb_UkYk1 < localC->deltafalllimit)
    {
        /* Switch: '<S30>/Switch' */
        tmp = localC->deltafalllimit;
    }
    else
    {
        tmp = rtb_UkYk1;
    }

    /* Sum: '<S28>/Difference Inputs2' incorporates:
     *  Delay: '<S28>/Resettable Delay'
     *  Switch: '<S30>/Switch2'
     */
    *rty_out = tmp + localDW->ResettableDelay_DSTATE;

    /* RelationalOperator: '<S29>/Compare' incorporates:
     *  Abs: '<S28>/Abs'
     *  Constant: '<S29>/Constant'
     *  Sum: '<S28>/Difference Inputs3'
     */
    *rty_filter_active = (MTLI_AbsF32(rtu_u - (*rty_out)) <= 2.22044605E-16F);

    /* Update for Delay: '<S28>/Resettable Delay' */
    localDW->icLoad = FALSE;
    localDW->ResettableDelay_DSTATE = *rty_out;
}

/* System initialize for referenced model: 'LACT_Core' */
void LACT_Core_Init(DW_LACT_Core_f_T *localDW)
{
    /* InitializeConditions for DiscreteIntegrator: '<S18>/Discrete-Time Integrator1' */
    localDW->DiscreteTimeIntegrator1_DSTATE = 0.0F;
    localDW->DiscreteTimeIntegrator1_PrevResetState = 2;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay1' */
    localDW->UnitDelay1_DSTATE = 0.0F;

    /* InitializeConditions for UnitDelay: '<S23>/Delay Input1'
     *
     * Block description for '<S23>/Delay Input1':
     *
     *  Store in Global RAM
     */
    localDW->DelayInput1_DSTATE_d = FALSE;

    /* InitializeConditions for UnitDelay: '<S22>/Delay Input1'
     *
     * Block description for '<S22>/Delay Input1':
     *
     *  Store in Global RAM
     */
    localDW->DelayInput1_DSTATE = 0;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay3' */
    localDW->UnitDelay3_DSTATE = 0.0F;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay4' */
    localDW->UnitDelay4_DSTATE = 0.0F;

    /* SystemInitialize for Atomic SubSystem: '<S12>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_Init(&localDW->rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S12>/rate_limiter_with_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S19>/hold_value' */
    LACT_Core_hold_value_Init(&localDW->hold_value);

    /* End of SystemInitialize for SubSystem: '<S19>/hold_value' */

    /* SystemInitialize for Atomic SubSystem: '<S19>/hold_value1' */
    LACT_Core_hold_value_Init(&localDW->hold_value1);

    /* End of SystemInitialize for SubSystem: '<S19>/hold_value1' */

    /* SystemInitialize for Atomic SubSystem: '<S19>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_j_Init(&localDW->rate_limiter_with_reset_b);

    /* End of SystemInitialize for SubSystem: '<S19>/rate_limiter_with_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S19>/hold_value2' */
    LACT_Core_hold_value_Init(&localDW->hold_value2);

    /* End of SystemInitialize for SubSystem: '<S19>/hold_value2' */

    /* SystemInitialize for Atomic SubSystem: '<S35>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_Init(&localDW->rate_limiter_with_reset_g);

    /* End of SystemInitialize for SubSystem: '<S35>/rate_limiter_with_reset' */
}

/* System reset for referenced model: 'LACT_Core' */
void LACT_Core_Reset(DW_LACT_Core_f_T *localDW)
{
    /* InitializeConditions for DiscreteIntegrator: '<S18>/Discrete-Time Integrator1' */
    localDW->DiscreteTimeIntegrator1_DSTATE = 0.0F;
    localDW->DiscreteTimeIntegrator1_PrevResetState = 2;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay1' */
    localDW->UnitDelay1_DSTATE = 0.0F;

    /* InitializeConditions for UnitDelay: '<S23>/Delay Input1'
     *
     * Block description for '<S23>/Delay Input1':
     *
     *  Store in Global RAM
     */
    localDW->DelayInput1_DSTATE_d = FALSE;

    /* InitializeConditions for UnitDelay: '<S22>/Delay Input1'
     *
     * Block description for '<S22>/Delay Input1':
     *
     *  Store in Global RAM
     */
    localDW->DelayInput1_DSTATE = 0;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay3' */
    localDW->UnitDelay3_DSTATE = 0.0F;

    /* InitializeConditions for UnitDelay: '<S19>/Unit Delay4' */
    localDW->UnitDelay4_DSTATE = 0.0F;

    /* SystemReset for Atomic SubSystem: '<S12>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_Reset(&localDW->rate_limiter_with_reset);

    /* End of SystemReset for SubSystem: '<S12>/rate_limiter_with_reset' */

    /* SystemReset for Atomic SubSystem: '<S19>/hold_value' */
    LACT_Core_hold_value_Reset(&localDW->hold_value);

    /* End of SystemReset for SubSystem: '<S19>/hold_value' */

    /* SystemReset for Atomic SubSystem: '<S19>/hold_value1' */
    LACT_Core_hold_value_Reset(&localDW->hold_value1);

    /* End of SystemReset for SubSystem: '<S19>/hold_value1' */

    /* SystemReset for Atomic SubSystem: '<S19>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_i_Reset(&localDW->rate_limiter_with_reset_b);

    /* End of SystemReset for SubSystem: '<S19>/rate_limiter_with_reset' */

    /* SystemReset for Atomic SubSystem: '<S19>/hold_value2' */
    LACT_Core_hold_value_Reset(&localDW->hold_value2);

    /* End of SystemReset for SubSystem: '<S19>/hold_value2' */

    /* SystemReset for Atomic SubSystem: '<S35>/rate_limiter_with_reset' */
    LACT_Core_rate_limiter_with_reset_Reset(&localDW->rate_limiter_with_reset_g);

    /* End of SystemReset for SubSystem: '<S35>/rate_limiter_with_reset' */
}

/* Disable for referenced model: 'LACT_Core' */
void LACT_Core_Disable(f32 *rty_LC_core_wheel_angle_cmd, f32 *rty_lc_err_pos_gain, DW_LACT_Core_f_T *localDW)
{
    if (localDW->TmpModelReferenceSubsystem_MODE)
    {
        /* Outputs for Enabled SubSystem: '<Root>/TmpModelReferenceSubsystem' incorporates:
         *  EnablePort: '<Root>/Enable'
         */
        /* Disable for Outport: '<Root>/LC_core_wheel_angle_cmd' */
        *rty_LC_core_wheel_angle_cmd = 0.0F;

        /* Disable for Outport: '<Root>/lc_err_pos_gain' */
        *rty_lc_err_pos_gain = 0.0F;
        localDW->TmpModelReferenceSubsystem_MODE = FALSE;
    }
}

/* Output and update for referenced model: 'LACT_Core' */
void LACT_Core(const LACT_internal_bus_T *rtu_internal_bus, const LACT_veh_data_T *rtu_vehicle_data, f32
               rtu_multiplier_multi_pos_err, f32 rtu_multiplier_multi_cap_err, const LACT_core_parameters_T
               *rtu_param_bus, bool_T rtu_Enable, f32 *rty_LC_core_wheel_angle_cmd, LACT_core_debug_T *rty_core_debug,
               f32 *rty_lc_err_pos_gain, DW_LACT_Core_f_T *localDW)
{
    f32 tmp[10];
    f32 tmpForInput[6];
    f32 rtb_Abs;
    f32 rtb_Add2;
    f32 rtb_DifferenceInputs2;
    f32 rtb_DifferenceInputs2_e;
    f32 rtb_DifferenceInputs2_j;
    f32 rtb_MinMax_tmp;
    f32 rtb_Product;
    f32 rtb_Switch1;
    f32 rtb_Switch2;
    f32 rtb_Switch6;
    f32 rtb_Switch_k;
    f32 rtb_Switch_l;
    f32 rtb_Switch_o;
    f32 rtb_UnitConversion_h;
    f32 rtb_angle_term;
    f32 rtb_feedforward_term;
    f32 rtb_pos_term;
    f32 rtb_road_banking_term;
    f32 rtb_wheel_angle_cmd_ay_limited;
    f32 rtb_wheel_angle_vel_limit;
    f32 rtb_wheel_angle_vel_limit_l;
    f32 rtb_wheel_angle_vel_limit_tmp;
    f32 rtb_wheel_angle_vel_limit_tmp_tmp;
    f32 rtb_yaw_rate_term;
    f32 tmp_0;
    si32 i;
    si32 y;
    u16 tmp_1;
    u16 tmp_2;
    bool_T rtb_Compare_d;
    bool_T rtb_Compare_ds;
    bool_T rtb_Compare_i;
    bool_T rtb_FixPtRelationalOperator;
    bool_T rtb_is_curve_integration_on;

    /* Outputs for Enabled SubSystem: '<Root>/TmpModelReferenceSubsystem' incorporates:
     *  EnablePort: '<Root>/Enable'
     */
    if (rtu_Enable)
    {
        if (!localDW->TmpModelReferenceSubsystem_MODE)
        {
            LACT_Core_Reset(localDW);
            localDW->TmpModelReferenceSubsystem_MODE = TRUE;
        }

        /* Interpolation_n-D: '<S6>/lc_banking_gain' */
        rtb_MinMax_tmp = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            rtb_MinMax_tmp = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            rtb_MinMax_tmp = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Gain: '<S6>/Gain' incorporates:
         *  DataTypeConversion: '<S6>/Data Type Conversion'
         */
        for (i = 0; i < 10; i++)
        {
            tmp[i] = -0.001F * ((f32)rtu_param_bus->lc_road_banking_gain_lut[i]);
        }

        /* End of Gain: '<S6>/Gain' */

        /* Product: '<S6>/Product' incorporates:
         *  Interpolation_n-D: '<S6>/lc_banking_gain'
         */
        rtb_road_banking_term = rtu_internal_bus->road_angle * intrp1d_fu32fla(rtu_internal_bus->speed_pre_lookup.index,
            rtb_MinMax_tmp, tmp, 9U);

        /* Interpolation_n-D: '<S5>/lc_err_pos_gain_LUT' incorporates:
         *  Interpolation_n-D: '<S6>/lc_banking_gain'
         */
        rtb_MinMax_tmp = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            rtb_MinMax_tmp = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            rtb_MinMax_tmp = 1.0F;
        }
        else
        {
            /* no actions */
        }

        *rty_lc_err_pos_gain = intrp1d_fu32fla(rtu_internal_bus->speed_pre_lookup.index, rtb_MinMax_tmp,
            rtu_param_bus->lc_err_pos_gain_lut, 9U);

        /* End of Interpolation_n-D: '<S5>/lc_err_pos_gain_LUT' */

        /* Product: '<S5>/Product1' */
        rtb_pos_term = (rtu_internal_bus->err_pos_lah * rtu_multiplier_multi_pos_err) * (*rty_lc_err_pos_gain);

        /* MinMax: '<S14>/MinMax' incorporates:
         *  Constant: '<S14>/Constant1'
         *  MinMax: '<S37>/MinMax'
         *  MinMax: '<S41>/MinMax'
         */
        /* Unit Conversion - from: m/s^3 to: cm/s^3
           Expression: output = (100*input) + (0) */
        /* Unit Conversion - from: cm/s^3 to: m/s^3
           Expression: output = (0.01*input) + (0) */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_MinMax_tmp = MTLI_MaxF32(rtu_vehicle_data->speed, 0.1F);

        /* Product: '<S14>/Divide' incorporates:
         *  Constant: '<S14>/ke_wheelbase'
         *  Math: '<S14>/Math Function'
         *  MinMax: '<S14>/MinMax'
         *  Product: '<S41>/Divide'
         *  UnitConversion: '<S14>/Unit Conversion2'
         */
        rtb_wheel_angle_vel_limit_tmp_tmp = (0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm)) /
            (rtb_MinMax_tmp * rtb_MinMax_tmp);

        /* Sum: '<S14>/Add1' incorporates:
         *  Constant: '<S14>/ke_ssg'
         *  Constant: '<S14>/ke_ssg1'
         *  Product: '<S14>/Divide'
         *  Product: '<S14>/Divide2'
         *  Sum: '<S37>/Add1'
         */
        rtb_wheel_angle_vel_limit_tmp = ((*gp_lact_cfg).lact_understeer_gradient / LACT_GRAV_ACC_MPS2) +
            rtb_wheel_angle_vel_limit_tmp_tmp;

        /* Product: '<S14>/Divide1' incorporates:
         *  Sum: '<S14>/Add1'
         *  UnitConversion: '<S13>/Unit Conversion'
         *  UnitConversion: '<S14>/Unit Conversion1'
         */
        rtb_wheel_angle_vel_limit = (0.01F * (100.0F * rtu_internal_bus->cap_jerk_limit)) *
            rtb_wheel_angle_vel_limit_tmp;

        /* Interpolation_n-D: '<S2>/lc_err_angle_gain' incorporates:
         *  Interpolation_n-D: '<S6>/lc_banking_gain'
         */
        rtb_MinMax_tmp = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            rtb_MinMax_tmp = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            rtb_MinMax_tmp = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S2>/Product' incorporates:
         *  Interpolation_n-D: '<S2>/lc_err_angle_gain'
         */
        rtb_angle_term = (rtu_internal_bus->err_cap * rtu_multiplier_multi_cap_err) * intrp1d_fu32fla
            (rtu_internal_bus->speed_pre_lookup.index, rtb_MinMax_tmp, rtu_param_bus->lc_err_angle_gain_lut, 9U);

        /* Outputs for Atomic SubSystem: '<S12>/rate_limiter_with_reset' */
        /* Constant: '<S12>/Constant5' incorporates:
         *  Constant: '<S12>/Constant3'
         *  SignalConversion generated from: '<S12>/rate_limiter_with_reset'
         *  UnaryMinus: '<S12>/Unary Minus'
         */
        LACT_Core_rate_limiter_with_reset(FALSE, rtb_wheel_angle_vel_limit, rtb_angle_term, -rtb_wheel_angle_vel_limit,
            rtb_angle_term, 0.02F, &rtb_DifferenceInputs2_e, &rtb_Compare_d, &localDW->rate_limiter_with_reset);

        /* End of Outputs for SubSystem: '<S12>/rate_limiter_with_reset' */

        /* UnitConversion: '<S20>/Unit Conversion' incorporates:
         *  DataTypeConversion: '<S4>/Data Type Conversion1'
         */
        /* Unit Conversion - from: mrad to: rad
           Expression: output = (0.001*input) + (0) */
        rtb_UnitConversion_h = 0.001F * ((f32)rtu_param_bus->lc_integral_curve_max_mrad);

        /* DataTypeConversion: '<S8>/Data Type Conversion2' incorporates:
         *  Abs: '<S8>/Abs'
         *  UnitConversion: '<S8>/Unit Conversion1'
         */
        /* Unit Conversion - from: m to: cm
           Expression: output = (100*input) + (0) */
        /* Unit Conversion - from: rad to: mrad
           Expression: output = (1000*input) + (0) */
        rtb_MinMax_tmp = MTLI_AbsF32(100.0F * rtu_internal_bus->err_pos);

        /* DataTypeConversion: '<S8>/Data Type Conversion1' incorporates:
         *  Abs: '<S8>/Abs2'
         *  UnitConversion: '<S8>/Unit Conversion2'
         */
        tmp_0 = MTLI_AbsF32(1000.0F * rtu_internal_bus->err_cap);

        /* DataTypeConversion: '<S8>/Data Type Conversion2' */
        if (rtb_MinMax_tmp < 65536.0F)
        {
            tmp_1 = (u16)rtb_MinMax_tmp;
        }
        else
        {
            tmp_1 = U16_MAX;
        }

        /* DataTypeConversion: '<S8>/Data Type Conversion1' */
        if (tmp_0 < 65536.0F)
        {
            tmp_2 = (u16)tmp_0;
        }
        else
        {
            tmp_2 = U16_MAX;
        }

        /* Logic: '<S8>/Logical Operator5' incorporates:
         *  Constant: '<S31>/Constant'
         *  Constant: '<S32>/Constant'
         *  Constant: '<S33>/Constant'
         *  Constant: '<S34>/Constant'
         *  DataTypeConversion: '<S8>/Data Type Conversion1'
         *  DataTypeConversion: '<S8>/Data Type Conversion2'
         *  Logic: '<S8>/Logical Operator'
         *  Logic: '<S8>/Logical Operator2'
         *  RelationalOperator: '<S31>/Compare'
         *  RelationalOperator: '<S32>/Compare'
         *  RelationalOperator: '<S33>/Compare'
         *  RelationalOperator: '<S34>/Compare'
         */
        rtb_is_curve_integration_on = (((((rtu_vehicle_data->hands_off_time_ms >= ((f32)(*gp_lact_cfg).
            lc_int_hands_off_limit_ms)) && (rtu_internal_bus->torque_ratio >= (*gp_lact_cfg).lc_int_inst_value_ratio_min))
            && (tmp_1 < (*gp_lact_cfg).lc_int_curve_dist_limit_cm)) && (tmp_2 < (*gp_lact_cfg).
            lc_int_curve_angle_limit_mrad)) && (rtu_internal_bus->is_curve));

        /* DiscreteIntegrator: '<S18>/Discrete-Time Integrator1' */
        if (rtb_is_curve_integration_on && (localDW->DiscreteTimeIntegrator1_PrevResetState <= 0))
        {
            localDW->DiscreteTimeIntegrator1_DSTATE = 0.0F;
        }

        /* Outputs for Atomic SubSystem: '<S19>/hold_value' */
        /* UnitDelay: '<S19>/Unit Delay1' incorporates:
         *  Constant: '<S19>/ZERO2'
         *  Logic: '<S19>/Logical Operator1'
         */
        rtb_Switch_l = LACT_Core_hold_value(localDW->UnitDelay1_DSTATE, !rtb_is_curve_integration_on, FALSE,
            &localDW->hold_value);

        /* End of Outputs for SubSystem: '<S19>/hold_value' */

        /* Sum: '<S19>/Add2' incorporates:
         *  DiscreteIntegrator: '<S18>/Discrete-Time Integrator1'
         */
        rtb_Add2 = localDW->DiscreteTimeIntegrator1_DSTATE + rtb_Switch_l;

        /* RelationalOperator: '<S23>/FixPt Relational Operator' incorporates:
         *  UnitDelay: '<S23>/Delay Input1'
         *
         * Block description for '<S23>/Delay Input1':
         *
         *  Store in Global RAM
         */
        rtb_FixPtRelationalOperator = (((si32)(rtb_is_curve_integration_on ? 1 : 0)) < ((si32)
            (localDW->DelayInput1_DSTATE_d ? 1 : 0)));

        /* Signum: '<S19>/Sign' */
        if (rtu_internal_bus->curvature < 0.0F)
        {
            y = -1;
        }
        else
        {
            y = (rtu_internal_bus->curvature > 0.0F) ? ((si32)1) : ((si32)0);
        }

        /* End of Signum: '<S19>/Sign' */

        /* Abs: '<S19>/Abs' */
        rtb_Abs = MTLI_AbsF32(rtu_internal_bus->curvature);

        /* Outputs for Atomic SubSystem: '<S19>/hold_value1' */
        /* UnitDelay: '<S19>/Unit Delay3' incorporates:
         *  Constant: '<S19>/ZERO4'
         */
        rtb_Switch_k = LACT_Core_hold_value(localDW->UnitDelay3_DSTATE, rtb_FixPtRelationalOperator, FALSE,
            &localDW->hold_value1);

        /* End of Outputs for SubSystem: '<S19>/hold_value1' */

        /* Switch: '<S19>/Switch1' incorporates:
         *  Constant: '<S19>/ZERO5'
         *  Constant: '<S19>/ZERO6'
         *  DataTypeConversion: '<S19>/Data Type Conversion5'
         *  MinMax: '<S19>/MinMax'
         *  Product: '<S19>/Divide'
         *  RelationalOperator: '<S22>/FixPt Relational Operator'
         *  UnitDelay: '<S22>/Delay Input1'
         *
         * Block description for '<S22>/Delay Input1':
         *
         *  Store in Global RAM
         */
        if (y != ((si32)localDW->DelayInput1_DSTATE))
        {
            rtb_Switch1 = 0.0F;
        }
        else
        {
            rtb_Switch1 = rtb_Abs / MTLI_MaxF32(rtb_Switch_k, 0.0001F);
        }

        /* End of Switch: '<S19>/Switch1' */

        /* Outputs for Atomic SubSystem: '<S19>/rate_limiter_with_reset' */
        /* SignalConversion generated from: '<S19>/rate_limiter_with_reset' */
        LACT_Core_rate_limiter_with_reset_b(rtb_FixPtRelationalOperator, rtb_Switch1, rtb_Switch1,
            &rtb_DifferenceInputs2_j, &rtb_Compare_i, &LACT_Core_ConstB.rate_limiter_with_reset_b,
            &localDW->rate_limiter_with_reset_b);

        /* End of Outputs for SubSystem: '<S19>/rate_limiter_with_reset' */

        /* Outputs for Atomic SubSystem: '<S19>/hold_value2' */
        /* UnitDelay: '<S19>/Unit Delay4' incorporates:
         *  Constant: '<S19>/ZERO1'
         */
        rtb_Switch_o = LACT_Core_hold_value(localDW->UnitDelay4_DSTATE, rtb_FixPtRelationalOperator, FALSE,
            &localDW->hold_value2);

        /* End of Outputs for SubSystem: '<S19>/hold_value2' */

        /* Product: '<S19>/Product' */
        rtb_Product = rtb_DifferenceInputs2_j * rtb_Switch_o;

        /* Switch: '<S19>/Switch6' */
        if (rtb_is_curve_integration_on)
        {
            rtb_Switch6 = rtb_Add2;
        }
        else
        {
            rtb_Switch6 = rtb_Product;
        }

        /* End of Switch: '<S19>/Switch6' */

        /* Switch: '<S24>/Switch2' incorporates:
         *  RelationalOperator: '<S24>/LowerRelop1'
         *  RelationalOperator: '<S24>/UpperRelop'
         *  Switch: '<S24>/Switch'
         *  UnaryMinus: '<S19>/Unary Minus'
         */
        if (rtb_Switch6 > rtb_UnitConversion_h)
        {
            rtb_Switch2 = rtb_UnitConversion_h;
        }
        else if (rtb_Switch6 < (-rtb_UnitConversion_h))
        {
            /* Switch: '<S24>/Switch' incorporates:
             *  UnaryMinus: '<S19>/Unary Minus'
             */
            rtb_Switch2 = -rtb_UnitConversion_h;
        }
        else
        {
            rtb_Switch2 = rtb_Switch6;
        }

        /* End of Switch: '<S24>/Switch2' */

        /* Product: '<S37>/Divide1' incorporates:
         *  UnitConversion: '<S36>/Unit Conversion'
         *  UnitConversion: '<S37>/Unit Conversion1'
         */
        /* Unit Conversion - from: m/s^3 to: cm/s^3
           Expression: output = (100*input) + (0) */
        /* Unit Conversion - from: cm/s^3 to: m/s^3
           Expression: output = (0.01*input) + (0) */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_wheel_angle_vel_limit_l = (0.01F * (100.0F * rtu_internal_bus->ffwd_jerk_limit)) *
            rtb_wheel_angle_vel_limit_tmp;

        /* Interpolation_n-D: '<S3>/lc_feedforward_gain' incorporates:
         *  Interpolation_n-D: '<S6>/lc_banking_gain'
         */
        rtb_MinMax_tmp = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            rtb_MinMax_tmp = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            rtb_MinMax_tmp = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S3>/Product' incorporates:
         *  Interpolation_n-D: '<S3>/lc_feedforward_gain'
         */
        rtb_feedforward_term = rtu_internal_bus->open_loop_wheel_angle * intrp1d_fu32fla
            (rtu_internal_bus->speed_pre_lookup.index, rtb_MinMax_tmp, rtu_param_bus->lc_feedforward_gain_lut, 9U);

        /* Product: '<S41>/Divide1' incorporates:
         *  Constant: '<S41>/ke_ssg1'
         *  Product: '<S41>/Divide2'
         *  Sum: '<S41>/Add1'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_MinMax_tmp = rtu_internal_bus->ffwd_acc_limit * ((rtu_internal_bus->dyn_est_understeer_grad /
            LACT_GRAV_ACC_MPS2) + rtb_wheel_angle_vel_limit_tmp_tmp);

        /* Signum: '<S42>/Sign' */
        if (rtb_feedforward_term < 0.0F)
        {
            i = -1;
        }
        else
        {
            i = (rtb_feedforward_term > 0.0F) ? ((si32)1) : ((si32)0);
        }

        /* Saturate: '<S41>/Saturation' */
        if (rtb_MinMax_tmp > 0.785398185F)
        {
            rtb_MinMax_tmp = 0.785398185F;
        }
        else if (rtb_MinMax_tmp < 8.72664605E-5F)
        {
            rtb_MinMax_tmp = 8.72664605E-5F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S42>/Product' incorporates:
         *  Abs: '<S42>/Abs3'
         *  MinMax: '<S42>/MinMax'
         *  Saturate: '<S41>/Saturation'
         *  Signum: '<S42>/Sign'
         */
        rtb_wheel_angle_cmd_ay_limited = ((f32)i) * MTLI_MinF32(MTLI_AbsF32(rtb_feedforward_term), rtb_MinMax_tmp);

        /* Outputs for Atomic SubSystem: '<S35>/rate_limiter_with_reset' */
        /* Constant: '<S35>/Constant5' incorporates:
         *  Constant: '<S35>/Constant3'
         *  SignalConversion generated from: '<S35>/rate_limiter_with_reset'
         *  UnaryMinus: '<S35>/Unary Minus'
         */
        LACT_Core_rate_limiter_with_reset(FALSE, rtb_wheel_angle_vel_limit_l, rtb_wheel_angle_cmd_ay_limited,
            -rtb_wheel_angle_vel_limit_l, rtb_wheel_angle_cmd_ay_limited, 0.02F, &rtb_DifferenceInputs2, &rtb_Compare_ds,
            &localDW->rate_limiter_with_reset_g);

        /* End of Outputs for SubSystem: '<S35>/rate_limiter_with_reset' */

        /* Interpolation_n-D: '<S7>/lc_yaw_rate_err_gain' incorporates:
         *  Interpolation_n-D: '<S6>/lc_banking_gain'
         */
        rtb_MinMax_tmp = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            rtb_MinMax_tmp = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            rtb_MinMax_tmp = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S7>/Product19' incorporates:
         *  Interpolation_n-D: '<S7>/lc_yaw_rate_err_gain'
         *  Product: '<S7>/Product18'
         *  Sum: '<S7>/Sum'
         */
        rtb_yaw_rate_term = ((rtu_internal_bus->curvature * rtu_vehicle_data->speed) - rtu_vehicle_data->yaw_rate) *
            intrp1d_fu32fla(rtu_internal_bus->speed_pre_lookup.index, rtb_MinMax_tmp,
                            rtu_param_bus->lc_yaw_rate_err_gain_lut, 9U);

        /* Sum: '<Root>/Add1' */
        tmpForInput[0] = rtb_pos_term;
        tmpForInput[1] = rtb_DifferenceInputs2_e;
        tmpForInput[2] = rtb_Switch2;
        tmpForInput[3] = rtb_DifferenceInputs2;
        tmpForInput[4] = rtb_yaw_rate_term;
        tmpForInput[5] = rtb_road_banking_term;
        rtb_MinMax_tmp = -0.0F;
        for (i = 0; i < 6; i++)
        {
            rtb_MinMax_tmp += tmpForInput[i];
        }

        *rty_LC_core_wheel_angle_cmd = rtb_MinMax_tmp;

        /* End of Sum: '<Root>/Add1' */

        /* BusAssignment: '<S11>/Bus Assignment' */
        rty_core_debug->lc_wa_pos_term_rad = rtb_pos_term;
        rty_core_debug->lc_wa_cap_term_rad = rtb_DifferenceInputs2_e;
        rty_core_debug->lc_wa_intcurv_term_rad = rtb_Switch2;
        rty_core_debug->lc_wa_ffwd_term_rad = rtb_DifferenceInputs2;
        rty_core_debug->lc_wa_yawrate_term_rad = rtb_yaw_rate_term;
        rty_core_debug->lc_swa_rbanking_term_rad = rtb_road_banking_term;

        /* Switch: '<S18>/Switch2' incorporates:
         *  Constant: '<S18>/ZERO5'
         */
        /* Unit Conversion - from: ms to: s
           Expression: output = (0.001*input) + (0) */
        if (rtb_is_curve_integration_on)
        {
            rtb_MinMax_tmp = rtu_internal_bus->err_pos;
        }
        else
        {
            rtb_MinMax_tmp = 0.0F;
        }

        /* Update for DiscreteIntegrator: '<S18>/Discrete-Time Integrator1' incorporates:
         *  DataTypeConversion: '<S4>/Data Type Conversion'
         *  Product: '<S18>/Product1'
         *  Product: '<S4>/Divide'
         *  Switch: '<S18>/Switch2'
         *  UnitConversion: '<S21>/Unit Conversion'
         */
        localDW->DiscreteTimeIntegrator1_DSTATE += 0.02F * (rtb_MinMax_tmp * ((*rty_lc_err_pos_gain) / (0.001F * ((f32)
            rtu_param_bus->lc_integral_curve_time_ms))));
        localDW->DiscreteTimeIntegrator1_PrevResetState = (si8)(rtb_is_curve_integration_on ? 1 : 0);

        /* Update for UnitDelay: '<S19>/Unit Delay1' */
        localDW->UnitDelay1_DSTATE = rtb_Product;

        /* Update for UnitDelay: '<S23>/Delay Input1'
         *
         * Block description for '<S23>/Delay Input1':
         *
         *  Store in Global RAM
         */
        localDW->DelayInput1_DSTATE_d = rtb_is_curve_integration_on;

        /* Update for UnitDelay: '<S22>/Delay Input1' incorporates:
         *  DataTypeConversion: '<S19>/Data Type Conversion5'
         *
         * Block description for '<S22>/Delay Input1':
         *
         *  Store in Global RAM
         */
        localDW->DelayInput1_DSTATE = (si8)y;

        /* Update for UnitDelay: '<S19>/Unit Delay3' */
        localDW->UnitDelay3_DSTATE = rtb_Abs;

        /* Update for UnitDelay: '<S19>/Unit Delay4' */
        localDW->UnitDelay4_DSTATE = rtb_Add2;
    }
    else
    {
        LACT_Core_Disable(rty_LC_core_wheel_angle_cmd, rty_lc_err_pos_gain, localDW);
    }
}

/* Model initialize function */
void LACT_Core_initialize(DW_LACT_Core_f_T *localDW)
{
    /* Registration code */

    /* states (dwork) */
    (void) memset((void *)localDW, 0,
                  sizeof(DW_LACT_Core_f_T));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
