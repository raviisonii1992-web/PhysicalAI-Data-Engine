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
 *  \file LACT_Model.c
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
#include "LACT_Model.h"
#include "LACT_Model_types.h"
#include "replacement_bool_type.h"
#include "dfloat.h"
#include "dstdint.h"
#include "LACT_Model_private.h"
#include "ADSP_mtli.h"
#include "sim_lact_cfg.h"
#include "sim_DADI_full_cfg_S.h"
#include "sim_casp_fun.h"
#include <string.h>
#include <math.h>
#include "lact_internal.h"
#include "sim_lact_nvm.h"
#include "sim_casp_ext.h"
#include "sim_lact_dbg.h"
#include "sim_casp_ego.h"
#include "sim_casp_ctl.h"
#include "LACT_common.h"
#include "look1_ifbu8lftu8DfIf_binlca.h"
#include "look1_iu16bu8lftu8DfIf_binlca.h"
#include "plook_u32fu16f_bincpa.h"
#include "zero_crossing_types.h"
#include "intrp1d_fu32fla.h"
#include "LACT_out.h"
#include "LACT_llc.h"
#include "LACT_Core.h"

/* Exported block parameters */
u16 LACT_SPEED_BP_KPH[10] =
{
    0U, 20U, 40U, 60U, 80U, 100U, 120U, 140U, 160U, 180U
} ;                                    /* Variable: LACT_SPEED_BP_KPH
                                        * Referenced by: '<S139>/Constant'
                                        * Speed array used for parameter lookup
                                        */

/* Block signals and states (default storage) */
DW_LACT_Model_T LACT_Model_DW;

/* Previous zero-crossings (trigger) states */
PrevZCX_LACT_Model_T LACT_Model_PrevZCX;

/*
 * System initialize for atomic system:
 *    '<S11>/rate_limiter_with_reset'
 *    '<S67>/rate_limiter_with_reset'
 *    '<S99>/rate_limiter_with_reset'
 *    '<S122>/rate_limiter_with_reset'
 *    '<S145>/rate_limiter_with_reset'
 */
void LACT_Model_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_Model_T *localDW)
{
    /* InitializeConditions for Delay: '<S14>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/*
 * System reset for atomic system:
 *    '<S11>/rate_limiter_with_reset'
 *    '<S67>/rate_limiter_with_reset'
 *    '<S99>/rate_limiter_with_reset'
 *    '<S122>/rate_limiter_with_reset'
 *    '<S145>/rate_limiter_with_reset'
 */
void LACT_Model_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_Model_T *localDW)
{
    /* InitializeConditions for Delay: '<S14>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/*
 * Output and update for atomic system:
 *    '<S11>/rate_limiter_with_reset'
 *    '<S67>/rate_limiter_with_reset'
 *    '<S99>/rate_limiter_with_reset'
 *    '<S122>/rate_limiter_with_reset'
 *    '<S145>/rate_limiter_with_reset'
 */
void LACT_Model_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32
    rtu_timestep, f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_Model_T *localDW)
{
    f32 rtb_UkYk1_h;
    f32 rtb_deltafalllimit_b;
    f32 rtb_deltariselimit_m;
    f32 tmp;

    /* Product: '<S14>/delta rise limit' */
    rtb_deltariselimit_m = rtu_up * rtu_timestep;

    /* Delay: '<S14>/Resettable Delay' */
    localDW->icLoad = (rtu_reset || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->ResettableDelay_DSTATE = rtu_IC;
    }

    /* Sum: '<S14>/Difference Inputs1' incorporates:
     *  Delay: '<S14>/Resettable Delay'
     */
    rtb_UkYk1_h = rtu_u - localDW->ResettableDelay_DSTATE;

    /* Product: '<S14>/delta fall limit' */
    rtb_deltafalllimit_b = rtu_lo * rtu_timestep;

    /* Switch: '<S16>/Switch2' incorporates:
     *  RelationalOperator: '<S16>/LowerRelop1'
     *  RelationalOperator: '<S16>/UpperRelop'
     *  Switch: '<S16>/Switch'
     */
    if (rtb_UkYk1_h > rtb_deltariselimit_m)
    {
        tmp = rtb_deltariselimit_m;
    }
    else if (rtb_UkYk1_h < rtb_deltafalllimit_b)
    {
        /* Switch: '<S16>/Switch' */
        tmp = rtb_deltafalllimit_b;
    }
    else
    {
        tmp = rtb_UkYk1_h;
    }

    /* Sum: '<S14>/Difference Inputs2' incorporates:
     *  Delay: '<S14>/Resettable Delay'
     *  Switch: '<S16>/Switch2'
     */
    *rty_out = tmp + localDW->ResettableDelay_DSTATE;

    /* RelationalOperator: '<S15>/Compare' incorporates:
     *  Abs: '<S14>/Abs'
     *  Constant: '<S15>/Constant'
     *  Sum: '<S14>/Difference Inputs3'
     */
    *rty_filter_active = (MTLI_AbsF32(rtu_u - (*rty_out)) <= 2.22044605E-16F);

    /* Update for Delay: '<S14>/Resettable Delay' */
    localDW->icLoad = FALSE;
    localDW->ResettableDelay_DSTATE = *rty_out;
}

/* Output and update for atomic system: '<S43>/debouncing' */
bool_T LACT_Model_debouncing(bool_T rtu_value_flg, u16 rtu_steps, DW_debouncing_LACT_Model_T *localDW)
{
    bool_T rty_debounced_value_flg_0;
    u8 rtb_Add_kj;
    u8 tmp;

    /* Switch: '<S51>/Switch' incorporates:
     *  Constant: '<S51>/const3'
     *  UnitDelay: '<S51>/Unit Delay'
     */
    if (rtu_value_flg)
    {
        tmp = localDW->UnitDelay_DSTATE;
    }
    else
    {
        tmp = 0U;
    }

    /* Sum: '<S51>/Add' incorporates:
     *  Logic: '<S51>/Logical Operator'
     *  RelationalOperator: '<S51>/Relational Operator2'
     *  Switch: '<S51>/Switch'
     *  UnitDelay: '<S51>/Unit Delay'
     */
    rtb_Add_kj = (u8)(((u32)((rtu_value_flg && (((u16)localDW->UnitDelay_DSTATE) < rtu_steps)) ? ((si32)1) : ((si32)0)))
                      + ((u32)tmp));

    /* RelationalOperator: '<S51>/Relational Operator1' */
    rty_debounced_value_flg_0 = (((u16)rtb_Add_kj) >= rtu_steps);

    /* Update for UnitDelay: '<S51>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rtb_Add_kj;
    return rty_debounced_value_flg_0;
}

/* Output and update for atomic system: '<S43>/simple_flip_flop_E' */
bool_T LACT_Model_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, DW_simple_flip_flop_E_LACT_Model_T *localDW)
{
    bool_T rty_flag_0;

    /* Logic: '<S53>/Logical Operator6' incorporates:
     *  Logic: '<S53>/Logical Operator2'
     *  Logic: '<S53>/Logical Operator3'
     *  UnitDelay: '<S53>/Unit Delay'
     */
    rty_flag_0 = (rtu_E_prior || ((!rtu_R) && (localDW->UnitDelay_DSTATE)));

    /* Update for UnitDelay: '<S53>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rty_flag_0;
    return rty_flag_0;
}

/* System initialize for atomic system: '<S6>/integral_term_straight' */
void LACT_Model_integral_term_straight_Init(void)
{
    /* InitializeConditions for DiscreteIntegrator: '<S42>/Discrete-Time Integrator1' */
    LACT_Model_DW.DiscreteTimeIntegrator1_PrevResetState = 0;
    LACT_Model_DW.DiscreteTimeIntegrator1_IC_LOADING = 1U;

    /* InitializeConditions for Delay: '<S46>/Delay' */
    LACT_Model_DW.icLoad = TRUE;
}

/* Disable for atomic system: '<S6>/integral_term_straight' */
void LACT_Model_integral_term_straight_Disable(void)
{
    /* Disable for Enabled and Triggered SubSystem: '<S45>/trigger_nv_save' */
    if (LACT_Model_DW.trigger_nv_save_MODE)
    {
        /* Disable for SignalConversion generated from: '<S56>/is_saving' incorporates:
         *  Outport: '<S56>/is_saving'
         */
        LACT_Model_DW.OutportBufferForis_saving = FALSE;
        LACT_Model_DW.trigger_nv_save_MODE = FALSE;
    }

    /* End of Disable for SubSystem: '<S45>/trigger_nv_save' */
}

/* Output and update for atomic system: '<S6>/integral_term_straight' */
void LACT_Model_integral_term_straight(void)
{
    f32 rtb_Switch_d;
    f32 rtb_UkYk1;
    f32 rtb_UkYk1_a;
    f32 rtb_deltafalllimit;
    f32 rtb_deltariselimit;
    f32 rtb_init_integrator;
    f32 rtb_int_used_rate_limit;
    f32 tmp_1;
    si32 tmp;
    u16 rtb_counter;
    u16 rtb_lact_nv_write_steps;
    u16 tmp_0;
    u8 rtb_speed_kph_u8_0;
    bool_T rtb_Compare;
    bool_T rtb_LogicalOperator;
    bool_T rtb_LogicalOperator6;
    bool_T rtb_RelationalOperator1_h;

    /* Product: '<S55>/Product' incorporates:
     *  Constant: '<S55>/Constant3'
     *  Constant: '<S55>/Constant4'
     */
    rtb_lact_nv_write_steps = (u16)(((u32)LACT_NV_WRITE_TIME_S) * ((u32)LACT_SAMPLING_FREQ_HZ));

    /* Switch: '<S55>/Switch' incorporates:
     *  Constant: '<S55>/Constant'
     *  RelationalOperator: '<S55>/Relational Operator1'
     *  Sum: '<S55>/Add'
     *  UnitDelay: '<S45>/reset'
     *  UnitDelay: '<S55>/reset1'
     */
    if (LACT_Model_DW.reset_DSTATE)
    {
        rtb_counter = 0U;
    }
    else
    {
        rtb_counter = (u16)(((u32)((LACT_Model_DW.reset1_DSTATE <= rtb_lact_nv_write_steps) ? ((si32)1) : ((si32)0))) +
                            ((u32)LACT_Model_DW.reset1_DSTATE));
    }

    /* End of Switch: '<S55>/Switch' */

    /* RelationalOperator: '<S54>/Compare' incorporates:
     *  Constant: '<S44>/config2'
     *  Constant: '<S54>/Constant'
     */
    /* Unit Conversion - from: mrad to: rad
       Expression: output = (0.001*input) + (0) */
    rtb_Compare = ((*gp_lact_cfg).lc_int_ramp_down_time_10th_s != 0U);

    /* Switch: '<S46>/Switch' incorporates:
     *  Constant: '<S46>/ZERO5'
     *  Constant: '<S46>/config'
     */
    if (rtb_Compare)
    {
        tmp = (si32)(*gp_lact_cfg).lc_int_ramp_down_time_10th_s;
    }
    else
    {
        tmp = 1;
    }

    /* Product: '<S46>/Divide' incorporates:
     *  Constant: '<S46>/config1'
     *  DataTypeConversion: '<S46>/Data Type Conversion'
     *  Gain: '<S46>/Gain'
     *  Switch: '<S46>/Switch'
     *  UnitConversion: '<S57>/Unit Conversion'
     */
    rtb_int_used_rate_limit = (0.001F * ((f32)(*gp_lact_cfg).lc_int_max_mrad)) / (0.1F * ((f32)tmp));

    /* Product: '<S58>/delta rise limit' incorporates:
     *  Constant: '<S46>/TIMESTEP'
     */
    rtb_deltariselimit = rtb_int_used_rate_limit * 0.02F;

    /* Logic: '<S21>/Logical Operator' incorporates:
     *  Logic: '<S21>/Logical Operator1'
     */
    rtb_LogicalOperator = (rtb_Compare && (!LACT_Model_DW.lcs_active));

    /* Switch: '<S21>/Switch1' incorporates:
     *  Delay: '<S21>/Delay'
     *  Inport: '<Root>/nv_data'
     */
    if (rtb_Compare)
    {
        rtb_init_integrator = LACT_Model_DW.Delay_DSTATE;
    }
    else
    {
        rtb_init_integrator = (*gp_lact_nv_data).lact_lc_init_integrator;
    }

    /* End of Switch: '<S21>/Switch1' */

    /* DiscreteIntegrator: '<S42>/Discrete-Time Integrator1' */
    if (LACT_Model_DW.DiscreteTimeIntegrator1_IC_LOADING != 0U)
    {
        LACT_Model_DW.LC_Integrator_State = rtb_init_integrator;
        tmp_1 = ((f32)(*gp_lact_cfg).lc_int_max_mrad) / 1000.0F;
        if (LACT_Model_DW.LC_Integrator_State > tmp_1)
        {
            LACT_Model_DW.LC_Integrator_State = tmp_1;
        }
        else
        {
            tmp_1 = (-((f32)(*gp_lact_cfg).lc_int_max_mrad)) / 1000.0F;
            if (LACT_Model_DW.LC_Integrator_State < tmp_1)
            {
                LACT_Model_DW.LC_Integrator_State = tmp_1;
            }
        }
    }

    if (rtb_LogicalOperator || (LACT_Model_DW.DiscreteTimeIntegrator1_PrevResetState != 0))
    {
        LACT_Model_DW.LC_Integrator_State = rtb_init_integrator;
        if (LACT_Model_DW.LC_Integrator_State > (((f32)(*gp_lact_cfg).lc_int_max_mrad) / 1000.0F))
        {
            LACT_Model_DW.LC_Integrator_State = ((f32)(*gp_lact_cfg).lc_int_max_mrad) / 1000.0F;
        }
        else if (LACT_Model_DW.LC_Integrator_State < ((-((f32)(*gp_lact_cfg).lc_int_max_mrad)) / 1000.0F))
        {
            LACT_Model_DW.LC_Integrator_State = (-((f32)(*gp_lact_cfg).lc_int_max_mrad)) / 1000.0F;
        }
        else
        {
            /* no actions */
        }
    }

    /* Switch: '<S21>/Switch' incorporates:
     *  Constant: '<S21>/ZERO5'
     *  DiscreteIntegrator: '<S42>/Discrete-Time Integrator1'
     */
    if (LACT_Model_DW.lcs_active)
    {
        rtb_Switch_d = LACT_Model_DW.LC_Integrator_State;
    }
    else
    {
        rtb_Switch_d = 0.0F;
    }

    /* End of Switch: '<S21>/Switch' */

    /* Delay: '<S46>/Delay' */
    if (LACT_Model_DW.icLoad)
    {
        LACT_Model_DW.Delay_DSTATE_n = rtb_Switch_d;
    }

    /* Sum: '<S58>/Difference Inputs1' incorporates:
     *  Delay: '<S46>/Delay'
     */
    rtb_UkYk1 = rtb_Switch_d - LACT_Model_DW.Delay_DSTATE_n;

    /* Product: '<S58>/delta fall limit' incorporates:
     *  Constant: '<S46>/TIMESTEP'
     *  UnaryMinus: '<S46>/Unary Minus'
     */
    rtb_deltafalllimit = (-rtb_int_used_rate_limit) * 0.02F;

    /* Switch: '<S59>/Switch2' incorporates:
     *  RelationalOperator: '<S59>/LowerRelop1'
     *  RelationalOperator: '<S59>/UpperRelop'
     *  Switch: '<S59>/Switch'
     */
    if (rtb_UkYk1 > rtb_deltariselimit)
    {
        tmp_1 = rtb_deltariselimit;
    }
    else if (rtb_UkYk1 < rtb_deltafalllimit)
    {
        /* Switch: '<S59>/Switch' */
        tmp_1 = rtb_deltafalllimit;
    }
    else
    {
        tmp_1 = rtb_UkYk1;
    }

    /* Sum: '<S58>/Difference Inputs2' incorporates:
     *  Delay: '<S46>/Delay'
     *  Switch: '<S59>/Switch2'
     */
    rtb_UkYk1_a = tmp_1 + LACT_Model_DW.Delay_DSTATE_n;

    /* Switch: '<S21>/Switch2' */
    if (rtb_Compare)
    {
        /* Switch: '<S21>/Switch2' */
        LACT_Model_DW.Switch2 = rtb_UkYk1_a;
    }
    else
    {
        /* Switch: '<S21>/Switch2' incorporates:
         *  DiscreteIntegrator: '<S42>/Discrete-Time Integrator1'
         */
        LACT_Model_DW.Switch2 = LACT_Model_DW.LC_Integrator_State;
    }

    /* End of Switch: '<S21>/Switch2' */

    /* Outputs for Enabled and Triggered SubSystem: '<S45>/trigger_nv_save' incorporates:
     *  EnablePort: '<S56>/Enable'
     *  TriggerPort: '<S56>/Trigger'
     */
    /* RelationalOperator: '<S55>/Relational Operator' */
    if (rtb_counter > rtb_lact_nv_write_steps)
    {
        LACT_Model_DW.trigger_nv_save_MODE = TRUE;
        if ((LACT_Model_DW.vehicle_data.is_standstill) && (((u32)LACT_Model_PrevZCX.trigger_nv_save_Trig_ZCE) !=
                POS_ZCSIG))
        {
            /* DataStoreWrite: '<S56>/Data Store Write' */
            LACT_store_nvm_data(LACT_Model_DW.Switch2);

            /* SignalConversion generated from: '<S56>/is_saving' incorporates:
             *  Constant: '<S56>/Constant'
             */
            LACT_Model_DW.OutportBufferForis_saving = TRUE;
        }

        LACT_Model_PrevZCX.trigger_nv_save_Trig_ZCE = LACT_Model_DW.vehicle_data.is_standstill ? ((ZCSigState)1) :
            ((ZCSigState)0);
    }
    else
    {
        if (LACT_Model_DW.trigger_nv_save_MODE)
        {
            /* Disable for SignalConversion generated from: '<S56>/is_saving' incorporates:
             *  Outport: '<S56>/is_saving'
             */
            LACT_Model_DW.OutportBufferForis_saving = FALSE;
            LACT_Model_DW.trigger_nv_save_MODE = FALSE;
        }

        LACT_Model_PrevZCX.trigger_nv_save_Trig_ZCE = LACT_Model_DW.vehicle_data.is_standstill ? ((ZCSigState)1) :
            ((ZCSigState)0);
    }

    /* End of RelationalOperator: '<S55>/Relational Operator' */
    /* End of Outputs for SubSystem: '<S45>/trigger_nv_save' */

    /* DataTypeConversion: '<S52>/Data Type Conversion1' incorporates:
     *  UnitConversion: '<S52>/Unit Conversion1'
     */
    /* Unit Conversion - from: ms to: s
       Expression: output = (0.001*input) + (0) */
    /* Unit Conversion - from: m/s to: km/hr
       Expression: output = (3.6*input) + (0) */
    tmp_1 = 3.6F * LACT_Model_DW.vehicle_data.speed;
    if (tmp_1 < 256.0F)
    {
        if (tmp_1 >= 0.0F)
        {
            rtb_speed_kph_u8_0 = (u8)tmp_1;
        }
        else
        {
            rtb_speed_kph_u8_0 = 0U;
        }
    }
    else
    {
        rtb_speed_kph_u8_0 = U8_MAX;
    }

    /* Outputs for Atomic SubSystem: '<S43>/simple_flip_flop_E' */
    /* RelationalOperator: '<S43>/Relational Operator4' incorporates:
     *  Constant: '<S43>/klc_integration_switch_off_speed'
     *  Constant: '<S43>/klc_integration_switch_on_speed'
     *  DataTypeConversion: '<S52>/Data Type Conversion1'
     *  RelationalOperator: '<S43>/Relational Operator6'
     */
    rtb_LogicalOperator6 = LACT_Model_simple_flip_flop_E((rtb_speed_kph_u8_0 > (*gp_lact_cfg).lc_int_switch_on_speed_kph),
        (rtb_speed_kph_u8_0 < (*gp_lact_cfg).lc_int_switch_off_speed_kph), &LACT_Model_DW.simple_flip_flop_E);

    /* End of Outputs for SubSystem: '<S43>/simple_flip_flop_E' */

    /* Outputs for Atomic SubSystem: '<S43>/debouncing' */
    /* Logic: '<S43>/Logical Operator1' incorporates:
     *  Constant: '<S43>/Constant4'
     *  Constant: '<S43>/lc_int_delay_time_s'
     *  Product: '<S43>/Product'
     */
    /* Unit Conversion - from: m to: cm
       Expression: output = (100*input) + (0) */
    rtb_RelationalOperator1_h = LACT_Model_debouncing(!LACT_Model_DW.internal_bus_i.is_curve, (u16)(((u32)(*gp_lact_cfg)
        .lc_int_delay_time_s) * ((u32)LACT_SAMPLING_FREQ_HZ)), &LACT_Model_DW.debouncing);

    /* End of Outputs for SubSystem: '<S43>/debouncing' */

    /* Update for UnitDelay: '<S45>/reset' */
    LACT_Model_DW.reset_DSTATE = LACT_Model_DW.OutportBufferForis_saving;

    /* Update for UnitDelay: '<S55>/reset1' */
    LACT_Model_DW.reset1_DSTATE = rtb_counter;

    /* Update for Delay: '<S21>/Delay' */
    LACT_Model_DW.Delay_DSTATE = LACT_Model_DW.Switch2;

    /* Update for DiscreteIntegrator: '<S42>/Discrete-Time Integrator1' */
    LACT_Model_DW.DiscreteTimeIntegrator1_IC_LOADING = 0U;

    /* DataTypeConversion: '<S43>/Data Type Conversion2' incorporates:
     *  Abs: '<S43>/Abs'
     *  UnitConversion: '<S43>/Unit Conversion1'
     */
    tmp_1 = MTLI_AbsF32(100.0F * LACT_Model_DW.internal_bus_i.err_pos);
    if (tmp_1 < 65536.0F)
    {
        tmp_0 = (u16)tmp_1;
    }
    else
    {
        tmp_0 = U16_MAX;
    }

    /* Switch: '<S42>/Switch2' incorporates:
     *  Constant: '<S42>/ZERO5'
     *  Constant: '<S48>/Constant'
     *  Constant: '<S49>/Constant'
     *  Constant: '<S50>/Constant'
     *  DataTypeConversion: '<S43>/Data Type Conversion2'
     *  Logic: '<S43>/Logical Operator'
     *  Logic: '<S43>/Logical Operator3'
     *  RelationalOperator: '<S48>/Compare'
     *  RelationalOperator: '<S49>/Compare'
     *  RelationalOperator: '<S50>/Compare'
     */
    if (((rtb_LogicalOperator6 && ((LACT_Model_DW.vehicle_data.hands_off_time_ms >= ((f32)(*gp_lact_cfg).
             lc_int_hands_off_limit_ms)) && (LACT_Model_DW.internal_bus_i.torque_ratio >= (*gp_lact_cfg).
            lc_int_inst_value_ratio_min))) && (tmp_0 <= (*gp_lact_cfg).lc_int_dist_limit_cm)) &&
            rtb_RelationalOperator1_h)
    {
        tmp_1 = LACT_Model_DW.internal_bus_i.err_pos;
    }
    else
    {
        tmp_1 = 0.0F;
    }

    /* Update for DiscreteIntegrator: '<S42>/Discrete-Time Integrator1' incorporates:
     *  Constant: '<S42>/lc_integral_straight_time_ms'
     *  DataTypeConversion: '<S42>/Data Type Conversion'
     *  Product: '<S42>/Divide'
     *  Switch: '<S42>/Switch2'
     *  UnitConversion: '<S47>/Unit Conversion'
     */
    LACT_Model_DW.LC_Integrator_State += 0.02F * (((1.0F / (0.001F * ((f32)(*gp_lact_cfg).lc_int_straight_time_ms))) *
        LACT_Model_DW.lc_err_pos_gain) * tmp_1);
    if (LACT_Model_DW.LC_Integrator_State > (((f32)(*gp_lact_cfg).lc_int_max_mrad) / 1000.0F))
    {
        LACT_Model_DW.LC_Integrator_State = ((f32)(*gp_lact_cfg).lc_int_max_mrad) / 1000.0F;
    }
    else if (LACT_Model_DW.LC_Integrator_State < ((-((f32)(*gp_lact_cfg).lc_int_max_mrad)) / 1000.0F))
    {
        LACT_Model_DW.LC_Integrator_State = (-((f32)(*gp_lact_cfg).lc_int_max_mrad)) / 1000.0F;
    }
    else
    {
        /* no actions */
    }

    LACT_Model_DW.DiscreteTimeIntegrator1_PrevResetState = (si8)(rtb_LogicalOperator ? 1 : 0);

    /* Update for Delay: '<S46>/Delay' */
    LACT_Model_DW.icLoad = FALSE;
    LACT_Model_DW.Delay_DSTATE_n = rtb_UkYk1_a;
}

/*
 * System initialize for atomic system:
 *    '<S65>/first_order_IIR_filter_w_reset'
 *    '<S97>/first_order_IIR_filter_w_reset'
 *    '<S120>/first_order_IIR_filter_w_reset'
 *    '<S157>/first_order_IIR_filter_w_reset'
 *    '<S199>/first_order_IIR_filter_w_reset'
 *    '<S201>/first_order_IIR_filter_w_reset'
 *    '<S235>/first_order_IIR_filter_w_reset'
 */
void LACT_Model_first_order_IIR_filter_w_reset_Init(DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S68>/Unit Delay' */
    localDW->UnitDelay_DSTATE = FALSE;

    /* InitializeConditions for Delay: '<S68>/Delay' */
    localDW->icLoad = TRUE;
}

/*
 * System reset for atomic system:
 *    '<S65>/first_order_IIR_filter_w_reset'
 *    '<S97>/first_order_IIR_filter_w_reset'
 *    '<S120>/first_order_IIR_filter_w_reset'
 *    '<S157>/first_order_IIR_filter_w_reset'
 *    '<S199>/first_order_IIR_filter_w_reset'
 *    '<S201>/first_order_IIR_filter_w_reset'
 *    '<S235>/first_order_IIR_filter_w_reset'
 */
void LACT_Model_first_order_IIR_filter_w_reset_Reset(DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S68>/Unit Delay' */
    localDW->UnitDelay_DSTATE = FALSE;

    /* InitializeConditions for Delay: '<S68>/Delay' */
    localDW->icLoad = TRUE;
}

/*
 * Output and update for atomic system:
 *    '<S65>/first_order_IIR_filter_w_reset'
 *    '<S97>/first_order_IIR_filter_w_reset'
 *    '<S120>/first_order_IIR_filter_w_reset'
 *    '<S157>/first_order_IIR_filter_w_reset'
 *    '<S199>/first_order_IIR_filter_w_reset'
 *    '<S201>/first_order_IIR_filter_w_reset'
 *    '<S235>/first_order_IIR_filter_w_reset'
 */
void LACT_Model_first_order_IIR_filter_w_reset(f32 rtu_in, f32 rtu_coef, bool_T rtu_reset, f32 *rty_out,
    DW_first_order_IIR_filter_w_reset_LACT_Model_T *localDW)
{
    /* Delay: '<S68>/Delay' incorporates:
     *  RelationalOperator: '<S68>/Relational Operator'
     *  UnitDelay: '<S68>/Unit Delay'
     */
    localDW->icLoad = ((((si32)(rtu_reset ? 1 : 0)) > ((si32)(localDW->UnitDelay_DSTATE ? 1 : 0))) || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->Delay_DSTATE = rtu_in;
    }

    /* Sum: '<S68>/Sum2' incorporates:
     *  Delay: '<S68>/Delay'
     *  Fcn: '<S68>/Fcn'
     *  Product: '<S68>/Product'
     *  Product: '<S68>/Product1'
     */
    *rty_out = (rtu_in * (1.0F - rtu_coef)) + (rtu_coef * localDW->Delay_DSTATE);

    /* Update for UnitDelay: '<S68>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rtu_reset;

    /* Update for Delay: '<S68>/Delay' */
    localDW->icLoad = FALSE;
    localDW->Delay_DSTATE = *rty_out;
}

/*
 * System initialize for atomic system:
 *    '<S62>/first_order_low_pass_with_reset1'
 *    '<S79>/first_order_low_pass_with_reset1'
 *    '<S110>/first_order_low_pass_with_reset1'
 */
void LACT_Model_first_order_low_pass_with_reset1_Init(DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW)
{
    /* SystemInitialize for Atomic SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
    LACT_Model_first_order_IIR_filter_w_reset_Init(&localDW->first_order_IIR_filter_w_reset);

    /* End of SystemInitialize for SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
}

/*
 * System reset for atomic system:
 *    '<S62>/first_order_low_pass_with_reset1'
 *    '<S79>/first_order_low_pass_with_reset1'
 *    '<S110>/first_order_low_pass_with_reset1'
 */
void LACT_Model_first_order_low_pass_with_reset1_Reset(DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW)
{
    /* SystemReset for Atomic SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
    LACT_Model_first_order_IIR_filter_w_reset_Reset(&localDW->first_order_IIR_filter_w_reset);

    /* End of SystemReset for SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
}

/*
 * Output and update for atomic system:
 *    '<S62>/first_order_low_pass_with_reset1'
 *    '<S79>/first_order_low_pass_with_reset1'
 *    '<S110>/first_order_low_pass_with_reset1'
 */
void LACT_Model_first_order_low_pass_with_reset1(f32 rtu_u, bool_T rtu_R, f32 *rty_y, u16 rtp_F_cut_off_100th_hz,
    DW_first_order_low_pass_with_reset1_LACT_Model_T *localDW)
{
    f32 rtb_MathFunction_oe;

    /* Math: '<S65>/Math Function' incorporates:
     *  Constant: '<S65>/Constant'
     *  Constant: '<S65>/TIMESTEP'
     *  Constant: '<S65>/llc_1order_filter_cut_off_hz'
     *  Gain: '<S65>/Gain'
     *  Product: '<S65>/Product'
     *
     * About '<S65>/Math Function':
     *  Operator: exp
     */
    MTLI_ExpF32Wrap(&rtb_MathFunction_oe, ((0.01F * ((f32)rtp_F_cut_off_100th_hz)) * 0.02F) * -6.28318548F);

    /* Outputs for Atomic SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
    LACT_Model_first_order_IIR_filter_w_reset(rtu_u, rtb_MathFunction_oe, rtu_R, rty_y,
        &localDW->first_order_IIR_filter_w_reset);

    /* End of Outputs for SubSystem: '<S65>/first_order_IIR_filter_w_reset' */
}

/*
 * Output and update for atomic system:
 *    '<S22>/write_debug'
 *    '<S23>/write_debug'
 *    '<S24>/write_debug'
 */
void LACT_Model_write_debug(f32 rtu_cmd_fw_angle_unfilt, f32 rtu_wheel_angle_ay_limit, LACT_core_filter_debug_T
    *rty_lc_core_filter_debug)
{
    /* BusAssignment: '<S63>/Bus Assignment' */
    rty_lc_core_filter_debug->wa_ay_limit_rad = rtu_wheel_angle_ay_limit;
    rty_lc_core_filter_debug->wa_unfilt_cmd_rad = rtu_cmd_fw_angle_unfilt;
}

/* System initialize for enable system: '<S6>/lateral_controller_ess' */
void LACT_Model_lateral_controller_ess_Init(DW_lateral_controller_ess_LACT_Model_T *localDW)
{
    /* SystemInitialize for ModelReference generated from: '<S22>/LACT_Core' */
    LACT_Core_Init(&(localDW->LACT_Core_InstanceData.rtdw));

    /* SystemInitialize for Enabled SubSystem: '<S22>/wheel_angle_cmd_filter' */
    /* SystemInitialize for Atomic SubSystem: '<S67>/rate_limiter_with_reset' */
    LACT_Model_rate_limiter_with_reset_Init(&localDW->rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S67>/rate_limiter_with_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S62>/first_order_low_pass_with_reset1' */
    LACT_Model_first_order_low_pass_with_reset1_Init(&localDW->first_order_low_pass_with_reset1);

    /* End of SystemInitialize for SubSystem: '<S62>/first_order_low_pass_with_reset1' */
    /* End of SystemInitialize for SubSystem: '<S22>/wheel_angle_cmd_filter' */

    /* SystemInitialize for ModelReference: '<S22>/LACT_llc' */
    LACT_llc_Init(&(localDW->LACT_llc_InstanceData.rtdw));
}

/* Disable for enable system: '<S6>/lateral_controller_ess' */
void LACT_Model_lateral_controller_ess_Disable(DW_lateral_controller_ess_LACT_Model_T *localDW)
{
    /* Disable for ModelReference generated from: '<S22>/LACT_Core' */
    LACT_Core_Disable(&localDW->LC_core_wheel_angle_cmd, &localDW->LACT_Core_o3, &(localDW->LACT_Core_InstanceData.rtdw));

    /* Disable for Enabled SubSystem: '<S22>/wheel_angle_cmd_filter' */
    localDW->wheel_angle_cmd_filter_MODE = FALSE;

    /* End of Disable for SubSystem: '<S22>/wheel_angle_cmd_filter' */

    /* Disable for ModelReference: '<S22>/LACT_llc' */
    LACT_llc_Disable(&(localDW->LACT_llc_InstanceData.rtdw));
    localDW->lateral_controller_ess_MODE = FALSE;
}

/* Output and update for enable system: '<S6>/lateral_controller_ess' */
void LACT_Model_lateral_controller_ess(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 *rty_ctrl_out, f32 *rty_ctrl_out_l, LACT_llc_debug_T *rty_ctrl_out_a,
    LACT_core_filter_debug_T *rty_ctrl_out_i, LACT_core_debug_T *rty_ctrl_out_k, f32 *rty_ctrl_out_lx, const
    ConstB_lateral_controller_ess_LACT_Model_T *localC, DW_lateral_controller_ess_LACT_Model_T *localDW)
{
    f32 rtb_DifferenceInputs2_d;
    f32 rtb_MinMax_a_tmp;
    f32 rtb_wheel_angle_vel_limit_l;
    f32 u0;
    si32 tmp;
    bool_T rtb_Compare_lo;

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_ess' incorporates:
     *  EnablePort: '<S22>/Enable'
     */
    if (rtu_Enable)
    {
        localDW->lateral_controller_ess_MODE = TRUE;

        /* ModelReference generated from: '<S22>/LACT_Core' incorporates:
         *  Constant: '<S22>/core_params'
         *  SignalConversion: '<S22>/Signal Copy'
         */
        LACT_Core(rtu_internal_bus, rtu_vehicle_data, localC->BusAssignment.multi_pos_err,
                  localC->BusAssignment.multi_cap_err, &(*gp_lact_cfg).lc_core_params_ESS, rtu_Enable,
                  &localDW->LC_core_wheel_angle_cmd, &localDW->core_debug, &localDW->LACT_Core_o3,
                  &(localDW->LACT_Core_InstanceData.rtdw));

        /* Outputs for Enabled SubSystem: '<S22>/wheel_angle_cmd_filter' incorporates:
         *  EnablePort: '<S62>/Enable'
         */
        /* Unit Conversion - from: m/s^3 to: cm/s^3
           Expression: output = (100*input) + (0) */
        if (!localDW->wheel_angle_cmd_filter_MODE)
        {
            /* SystemReset for Atomic SubSystem: '<S67>/rate_limiter_with_reset' */
            LACT_Model_rate_limiter_with_reset_Reset(&localDW->rate_limiter_with_reset);

            /* End of SystemReset for SubSystem: '<S67>/rate_limiter_with_reset' */

            /* SystemReset for Atomic SubSystem: '<S62>/first_order_low_pass_with_reset1' */
            LACT_Model_first_order_low_pass_with_reset1_Reset(&localDW->first_order_low_pass_with_reset1);

            /* End of SystemReset for SubSystem: '<S62>/first_order_low_pass_with_reset1' */
            localDW->wheel_angle_cmd_filter_MODE = TRUE;
        }

        /* MinMax: '<S69>/MinMax' incorporates:
         *  Constant: '<S69>/Constant1'
         *  MinMax: '<S71>/MinMax'
         */
        /* Unit Conversion - from: cm/s^2 to: m/s^2
           Expression: output = (0.01*input) + (0) */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_MinMax_a_tmp = MTLI_MaxF32(rtu_vehicle_data->speed, 0.1F);

        /* Product: '<S69>/Divide' incorporates:
         *  Constant: '<S69>/ke_wheelbase'
         *  Math: '<S69>/Math Function'
         *  MinMax: '<S69>/MinMax'
         *  Product: '<S71>/Divide'
         *  UnitConversion: '<S69>/Unit Conversion2'
         */
        rtb_MinMax_a_tmp = (0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm)) / (rtb_MinMax_a_tmp *
            rtb_MinMax_a_tmp);

        /* Product: '<S69>/Divide1' incorporates:
         *  Constant: '<S69>/ke_ssg1'
         *  Product: '<S69>/Divide'
         *  Product: '<S69>/Divide2'
         *  Sum: '<S69>/Add1'
         *  UnitConversion: '<S61>/Unit Conversion'
         *  UnitConversion: '<S64>/Unit Conversion'
         */
        u0 = (0.01F * (100.0F * rtu_internal_bus->lat_acc_limit)) * ((rtu_internal_bus->dyn_est_understeer_grad /
            LACT_GRAV_ACC_MPS2) + rtb_MinMax_a_tmp);

        /* Saturate: '<S69>/Saturation' */
        if (u0 > 0.785398185F)
        {
            /* Saturate: '<S69>/Saturation' */
            localDW->wheel_angle_ay_limit = 0.785398185F;
        }
        else if (u0 < 8.72664605E-5F)
        {
            /* Saturate: '<S69>/Saturation' */
            localDW->wheel_angle_ay_limit = 8.72664605E-5F;
        }
        else
        {
            /* Saturate: '<S69>/Saturation' */
            localDW->wheel_angle_ay_limit = u0;
        }

        /* End of Saturate: '<S69>/Saturation' */

        /* Signum: '<S70>/Sign' */
        if (localDW->LC_core_wheel_angle_cmd < 0.0F)
        {
            tmp = -1;
        }
        else
        {
            tmp = (localDW->LC_core_wheel_angle_cmd > 0.0F) ? ((si32)1) : ((si32)0);
        }

        /* Sum: '<S62>/Add1' incorporates:
         *  Abs: '<S70>/Abs3'
         *  MinMax: '<S70>/MinMax'
         *  Product: '<S70>/Product'
         *  Signum: '<S70>/Sign'
         */
        localDW->cmd_fw_angle_unfilt = localC->integral_wheel_angle + (((f32)tmp) * MTLI_MinF32(MTLI_AbsF32
            (localDW->LC_core_wheel_angle_cmd), localDW->wheel_angle_ay_limit));

        /* Product: '<S71>/Divide1' incorporates:
         *  Constant: '<S71>/ke_ssg'
         *  Constant: '<S71>/ke_ssg1'
         *  Product: '<S71>/Divide2'
         *  Sum: '<S71>/Add1'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_wheel_angle_vel_limit_l = localC->UnitConversion1 * (((*gp_lact_cfg).lact_understeer_gradient /
            LACT_GRAV_ACC_MPS2) + rtb_MinMax_a_tmp);

        /* Outputs for Atomic SubSystem: '<S67>/rate_limiter_with_reset' */
        /* Constant: '<S67>/Constant5' incorporates:
         *  Constant: '<S67>/Constant3'
         *  SignalConversion generated from: '<S67>/rate_limiter_with_reset'
         *  UnaryMinus: '<S67>/Unary Minus'
         */
        LACT_Model_rate_limiter_with_reset(FALSE, rtb_wheel_angle_vel_limit_l, localDW->cmd_fw_angle_unfilt,
            -rtb_wheel_angle_vel_limit_l, localDW->cmd_fw_angle_unfilt, 0.02F, &rtb_DifferenceInputs2_d, &rtb_Compare_lo,
            &localDW->rate_limiter_with_reset);

        /* End of Outputs for SubSystem: '<S67>/rate_limiter_with_reset' */

        /* Outputs for Atomic SubSystem: '<S62>/first_order_low_pass_with_reset1' */
        /* Constant: '<S62>/Constant1' */
        LACT_Model_first_order_low_pass_with_reset1(rtb_DifferenceInputs2_d, FALSE, &localDW->Sum2, (*gp_lact_cfg).
            wa_ess_filter_cut_off_100th_hz, &localDW->first_order_low_pass_with_reset1);

        /* End of Outputs for SubSystem: '<S62>/first_order_low_pass_with_reset1' */
        /* End of Outputs for SubSystem: '<S22>/wheel_angle_cmd_filter' */

        /* SignalConversion generated from: '<S22>/ctrl_out' */
        *rty_ctrl_out = localDW->Sum2;

        /* ModelReference: '<S22>/LACT_llc' incorporates:
         *  Constant: '<S22>/core_params1'
         *  SignalConversion: '<S22>/Signal Copy1'
         */
        LACT_llc(rtu_internal_bus, localDW->Sum2, rtu_vehicle_data, &(*gp_lact_cfg).llc_cfg_ess, rtu_Enable,
                 &localDW->control_torque, &localDW->llc_debug, &(localDW->LACT_llc_InstanceData.rtdw));

        /* SignalConversion generated from: '<S22>/ctrl_out' */
        *rty_ctrl_out_l = localDW->control_torque;

        /* SignalConversion generated from: '<S22>/ctrl_out' */
        *rty_ctrl_out_a = localDW->llc_debug;

        /* Outputs for Atomic SubSystem: '<S22>/write_debug' */
        /* SignalConversion generated from: '<S22>/ctrl_out' */
        LACT_Model_write_debug(localDW->cmd_fw_angle_unfilt, localDW->wheel_angle_ay_limit, rty_ctrl_out_i);

        /* End of Outputs for SubSystem: '<S22>/write_debug' */

        /* SignalConversion generated from: '<S22>/ctrl_out' */
        *rty_ctrl_out_k = localDW->core_debug;

        /* SignalConversion generated from: '<S22>/ctrl_out' */
        *rty_ctrl_out_lx = localC->integral_wheel_angle;
    }
    else if (localDW->lateral_controller_ess_MODE)
    {
        LACT_Model_lateral_controller_ess_Disable(localDW);
    }
    else
    {
        /* no actions */
    }

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_ess' */
}

/*
 * System initialize for enable system:
 *    '<S23>/wheel_angle_cmd_filter'
 *    '<S24>/wheel_angle_cmd_filter'
 */
void LACT_Model_wheel_angle_cmd_filter_Init(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW)
{
    /* SystemInitialize for Atomic SubSystem: '<S99>/rate_limiter_with_reset' */
    LACT_Model_rate_limiter_with_reset_Init(&localDW->rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S99>/rate_limiter_with_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S79>/first_order_low_pass_with_reset1' */
    LACT_Model_first_order_low_pass_with_reset1_Init(&localDW->first_order_low_pass_with_reset1);

    /* End of SystemInitialize for SubSystem: '<S79>/first_order_low_pass_with_reset1' */
}

/*
 * System reset for enable system:
 *    '<S23>/wheel_angle_cmd_filter'
 *    '<S24>/wheel_angle_cmd_filter'
 */
void LACT_Model_wheel_angle_cmd_filter_Reset(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW)
{
    /* SystemReset for Atomic SubSystem: '<S99>/rate_limiter_with_reset' */
    LACT_Model_rate_limiter_with_reset_Reset(&localDW->rate_limiter_with_reset);

    /* End of SystemReset for SubSystem: '<S99>/rate_limiter_with_reset' */

    /* SystemReset for Atomic SubSystem: '<S79>/first_order_low_pass_with_reset1' */
    LACT_Model_first_order_low_pass_with_reset1_Reset(&localDW->first_order_low_pass_with_reset1);

    /* End of SystemReset for SubSystem: '<S79>/first_order_low_pass_with_reset1' */
}

/*
 * Disable for enable system:
 *    '<S23>/wheel_angle_cmd_filter'
 *    '<S24>/wheel_angle_cmd_filter'
 */
void LACT_Model_wheel_angle_cmd_filter_Disable(DW_wheel_angle_cmd_filter_LACT_Model_T *localDW)
{
    localDW->wheel_angle_cmd_filter_MODE = FALSE;
}

/*
 * Output and update for enable system:
 *    '<S23>/wheel_angle_cmd_filter'
 *    '<S24>/wheel_angle_cmd_filter'
 */
void LACT_Model_wheel_angle_cmd_filter(bool_T rtu_Enable, const LACT_veh_data_T *rtu_veh_data, const LACT_internal_bus_T
    *rtu_internal_bus, f32 rtu_LC_core_wheel_angle_cmd, f32 rtu_integral_wheel_angle, f32 rtu_lat_acc_limit_cmpss, f32
    rtu_lat_jerk_limit_cmpsss, f32 *rty_cmd_fw_angle, f32 *rty_cmd_fw_angle_unfilt, f32 *rty_wheel_angle_ay_limit, u16
    rtp_F_cut_off_100th_hz, u8 rtp_is_ofs_comp_on, DW_wheel_angle_cmd_filter_LACT_Model_T *localDW)
{
    f32 rtb_DifferenceInputs2_f;
    f32 rtb_MinMax_o_tmp;
    f32 rtb_MinMax_o_tmp_tmp;
    f32 rtb_wheel_angle_vel_limit_f;
    si32 tmp;
    bool_T rtb_Compare_ew;

    /* Outputs for Enabled SubSystem: '<S23>/wheel_angle_cmd_filter' incorporates:
     *  EnablePort: '<S79>/Enable'
     */
    if (rtu_Enable)
    {
        if (!localDW->wheel_angle_cmd_filter_MODE)
        {
            LACT_Model_wheel_angle_cmd_filter_Reset(localDW);
            localDW->wheel_angle_cmd_filter_MODE = TRUE;
        }

        /* MinMax: '<S101>/MinMax' incorporates:
         *  Constant: '<S101>/Constant1'
         *  MinMax: '<S103>/MinMax'
         */
        /* Unit Conversion - from: cm/s^2 to: m/s^2
           Expression: output = (0.01*input) + (0) */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_MinMax_o_tmp_tmp = MTLI_MaxF32(rtu_veh_data->speed, 0.1F);

        /* Product: '<S101>/Divide1' incorporates:
         *  Constant: '<S101>/ke_ssg1'
         *  Constant: '<S101>/ke_wheelbase'
         *  DataTypeConversion: '<S79>/Data Type Conversion'
         *  Math: '<S101>/Math Function'
         *  MinMax: '<S101>/MinMax'
         *  Product: '<S101>/Divide'
         *  Product: '<S101>/Divide2'
         *  Sum: '<S101>/Add1'
         *  UnitConversion: '<S101>/Unit Conversion2'
         *  UnitConversion: '<S96>/Unit Conversion'
         */
        rtb_MinMax_o_tmp = (0.01F * rtu_lat_acc_limit_cmpss) * ((rtu_internal_bus->dyn_est_understeer_grad /
            LACT_GRAV_ACC_MPS2) + ((0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm)) /
            (rtb_MinMax_o_tmp_tmp * rtb_MinMax_o_tmp_tmp)));

        /* Saturate: '<S101>/Saturation' */
        if (rtb_MinMax_o_tmp > 0.785398185F)
        {
            *rty_wheel_angle_ay_limit = 0.785398185F;
        }
        else if (rtb_MinMax_o_tmp < 8.72664605E-5F)
        {
            *rty_wheel_angle_ay_limit = 8.72664605E-5F;
        }
        else
        {
            *rty_wheel_angle_ay_limit = rtb_MinMax_o_tmp;
        }

        /* End of Saturate: '<S101>/Saturation' */

        /* Switch: '<S79>/Switch' incorporates:
         *  Constant: '<S79>/Constant4'
         *  Constant: '<S79>/time_ms1'
         */
        if (rtp_is_ofs_comp_on > 0U)
        {
            rtb_MinMax_o_tmp = rtu_veh_data->wheel_angle_offset;
        }
        else
        {
            rtb_MinMax_o_tmp = 0.0F;
        }

        /* Signum: '<S102>/Sign' */
        if (rtu_LC_core_wheel_angle_cmd < 0.0F)
        {
            tmp = -1;
        }
        else
        {
            tmp = (rtu_LC_core_wheel_angle_cmd > 0.0F) ? ((si32)1) : ((si32)0);
        }

        /* Sum: '<S79>/Add1' incorporates:
         *  Abs: '<S102>/Abs3'
         *  MinMax: '<S102>/MinMax'
         *  Product: '<S102>/Product'
         *  Signum: '<S102>/Sign'
         *  Switch: '<S79>/Switch'
         */
        *rty_cmd_fw_angle_unfilt = (rtb_MinMax_o_tmp + rtu_integral_wheel_angle) + (((f32)tmp) * MTLI_MinF32(MTLI_AbsF32
            (rtu_LC_core_wheel_angle_cmd), *rty_wheel_angle_ay_limit));

        /* Product: '<S103>/Divide1' incorporates:
         *  Constant: '<S103>/ke_ssg'
         *  Constant: '<S103>/ke_ssg1'
         *  Constant: '<S103>/ke_wheelbase'
         *  DataTypeConversion: '<S79>/Data Type Conversion1'
         *  Math: '<S103>/Math Function'
         *  Product: '<S103>/Divide'
         *  Product: '<S103>/Divide2'
         *  Sum: '<S103>/Add1'
         *  UnitConversion: '<S103>/Unit Conversion1'
         *  UnitConversion: '<S103>/Unit Conversion2'
         */
        /* Unit Conversion - from: cm/s^3 to: m/s^3
           Expression: output = (0.01*input) + (0) */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_wheel_angle_vel_limit_f = (0.01F * rtu_lat_jerk_limit_cmpsss) * (((*gp_lact_cfg).lact_understeer_gradient /
            LACT_GRAV_ACC_MPS2) + ((0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm)) /
            (rtb_MinMax_o_tmp_tmp * rtb_MinMax_o_tmp_tmp)));

        /* Outputs for Atomic SubSystem: '<S99>/rate_limiter_with_reset' */
        /* Constant: '<S99>/Constant5' incorporates:
         *  Constant: '<S99>/Constant3'
         *  UnaryMinus: '<S99>/Unary Minus'
         */
        LACT_Model_rate_limiter_with_reset(FALSE, rtb_wheel_angle_vel_limit_f, *rty_cmd_fw_angle_unfilt,
            -rtb_wheel_angle_vel_limit_f, *rty_cmd_fw_angle_unfilt, 0.02F, &rtb_DifferenceInputs2_f, &rtb_Compare_ew,
            &localDW->rate_limiter_with_reset);

        /* End of Outputs for SubSystem: '<S99>/rate_limiter_with_reset' */

        /* Outputs for Atomic SubSystem: '<S79>/first_order_low_pass_with_reset1' */
        /* Constant: '<S79>/Constant1' */
        LACT_Model_first_order_low_pass_with_reset1(rtb_DifferenceInputs2_f, FALSE, rty_cmd_fw_angle,
            rtp_F_cut_off_100th_hz, &localDW->first_order_low_pass_with_reset1);

        /* End of Outputs for SubSystem: '<S79>/first_order_low_pass_with_reset1' */
    }
    else if (localDW->wheel_angle_cmd_filter_MODE)
    {
        LACT_Model_wheel_angle_cmd_filter_Disable(localDW);
    }
    else
    {
        /* no actions */
    }

    /* End of Outputs for SubSystem: '<S23>/wheel_angle_cmd_filter' */
}

/* System initialize for enable system: '<S6>/lateral_controller_lcs' */
void LACT_Model_lateral_controller_lcs_Init(DW_lateral_controller_lcs_LACT_Model_T *localDW)
{
    /* SystemInitialize for ModelReference generated from: '<S23>/LACT_Core' */
    LACT_Core_Init(&(localDW->LACT_Core_InstanceData.rtdw));

    /* SystemInitialize for Enabled SubSystem: '<S23>/wheel_angle_cmd_filter' */
    LACT_Model_wheel_angle_cmd_filter_Init(&localDW->wheel_angle_cmd_filter);

    /* End of SystemInitialize for SubSystem: '<S23>/wheel_angle_cmd_filter' */

    /* SystemInitialize for ModelReference: '<S23>/LACT_llc' */
    LACT_llc_Init(&(localDW->LACT_llc_InstanceData.rtdw));
}

/* Disable for enable system: '<S6>/lateral_controller_lcs' */
void LACT_Model_lateral_controller_lcs_Disable(DW_lateral_controller_lcs_LACT_Model_T *localDW)
{
    /* Disable for ModelReference generated from: '<S23>/LACT_Core' */
    LACT_Core_Disable(&localDW->LC_core_wheel_angle_cmd, &localDW->LACT_Core_o3, &(localDW->LACT_Core_InstanceData.rtdw));

    /* Disable for Enabled SubSystem: '<S23>/wheel_angle_cmd_filter' */
    if (localDW->wheel_angle_cmd_filter.wheel_angle_cmd_filter_MODE)
    {
        LACT_Model_wheel_angle_cmd_filter_Disable(&localDW->wheel_angle_cmd_filter);
    }

    /* End of Disable for SubSystem: '<S23>/wheel_angle_cmd_filter' */

    /* Disable for ModelReference: '<S23>/LACT_llc' */
    LACT_llc_Disable(&(localDW->LACT_llc_InstanceData.rtdw));
    localDW->lateral_controller_lcs_MODE = FALSE;
}

/* Output and update for enable system: '<S6>/lateral_controller_lcs' */
void LACT_Model_lateral_controller_lcs(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 rtu_integral_wheel_angle, f32 *rty_ctrl_out, f32 *rty_ctrl_out_m,
    LACT_llc_debug_T *rty_ctrl_out_o, LACT_core_filter_debug_T *rty_ctrl_out_g, LACT_core_debug_T *rty_ctrl_out_d, f32
    *rty_ctrl_out_l, DW_lateral_controller_lcs_LACT_Model_T *localDW)
{
    LACT_internal_bus_T rtb_BusAssignment;
    LACT_internal_bus_T rtb_internal_bus;
    f32 rtb_BusAssignment_tmp;
    f32 rtb_Gain2_j;
    f32 rtb_Gain4;
    f32 rtb_Switch_d;
    f32 rtb_Switch_ld;
    f32 tmp;
    bool_T rtb_Compare_ax;

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_lcs' incorporates:
     *  EnablePort: '<S23>/Enable'
     */
    if (rtu_Enable)
    {
        /* BusAssignment: '<S76>/Bus Assignment' */
        rtb_BusAssignment = *rtu_internal_bus;
        localDW->lateral_controller_lcs_MODE = TRUE;

        /* UnitConversion: '<S86>/Unit Conversion' incorporates:
         *  UnitConversion: '<S87>/Unit Conversion'
         *  UnitConversion: '<S88>/Unit Conversion'
         *  UnitConversion: '<S94>/Unit Conversion'
         *  UnitConversion: '<S95>/Unit Conversion'
         */
        /* Unit Conversion - from: m/s to: km/h
           Expression: output = (3.6*input) + (0) */
        /* Unit Conversion - from: dm/s^3 to: m/s^3
           Expression: output = (0.1*input) + (0) */
        /* Unit Conversion - from: m/s to: km/h
           Expression: output = (3.6*input) + (0) */
        /* Unit Conversion - from: dm/s^3 to: m/s^3
           Expression: output = (0.1*input) + (0) */
        /* Unit Conversion - from: m/s to: km/h
           Expression: output = (3.6*input) + (0) */
        /* Unit Conversion - from: dm/s^2 to: m/s^2
           Expression: output = (0.1*input) + (0) */
        rtb_BusAssignment_tmp = 3.6F * rtu_vehicle_data->speed;

        /* BusAssignment: '<S76>/Bus Assignment' incorporates:
         *  Lookup_n-D: '<S76>/lat_acc_limit_lut'
         *  Lookup_n-D: '<S76>/out_torque_based_ratio_lut'
         *  Lookup_n-D: '<S76>/out_torque_based_ratio_lut1'
         *  UnitConversion: '<S83>/Unit Conversion'
         *  UnitConversion: '<S84>/Unit Conversion'
         *  UnitConversion: '<S85>/Unit Conversion'
         *  UnitConversion: '<S86>/Unit Conversion'
         */
        rtb_BusAssignment.ffwd_jerk_limit = 0.1F * look1_ifbu8lftu8DfIf_binlca(rtb_BusAssignment_tmp, &(*gp_lact_cfg).
            lcs_curv_based_limits.lut_x_kph[0], &(*gp_lact_cfg).lcs_curv_based_limits.lat_jerk_ffwd_lut_j_dmpsss[0], 5U);
        rtb_BusAssignment.cap_jerk_limit = 0.1F * look1_ifbu8lftu8DfIf_binlca(rtb_BusAssignment_tmp, &(*gp_lact_cfg).
            lcs_curv_based_limits.lut_x_kph[0], &(*gp_lact_cfg).lcs_curv_based_limits.lat_jerk_cap_lut_j_dmpsss[0], 5U);
        rtb_BusAssignment.ffwd_acc_limit = 0.1F * look1_ifbu8lftu8DfIf_binlca(rtb_BusAssignment_tmp, &(*gp_lact_cfg).
            lcs_curv_based_limits.lut_x_kph[0], &(*gp_lact_cfg).lcs_curv_based_limits.lat_acc_ffwd_lut_a_dmpss[0], 5U);

        /* RelationalOperator: '<S89>/Compare' incorporates:
         *  Constant: '<S89>/Constant'
         */
        /* Unit Conversion - from: dm/s^2 to: cm/s^2
           Expression: output = (10*input) + (0) */
        rtb_Compare_ax = (rtu_internal_bus->control_mode == CASP_LCM_LKA_ESHIL);

        /* BusAssignment: '<S23>/Bus Assignment' */
        /* Unit Conversion - from: m/s to: km/h
           Expression: output = (3.6*input) + (0) */
        /* Unit Conversion - from: dm/s^2 to: cm/s^2
           Expression: output = (10*input) + (0) */
        rtb_internal_bus = rtb_BusAssignment;

        /* Switch: '<S78>/Switch' incorporates:
         *  Constant: '<S78>/ke_wheelbase1'
         *  DataTypeConversion: '<S78>/Data Type  Conversion1'
         *  Lookup_n-D: '<S78>/lat_acc_limit_lut'
         *  UnitConversion: '<S90>/Unit Conversion'
         *  UnitConversion: '<S91>/Unit Conversion'
         */
        if (rtb_Compare_ax)
        {
            rtb_Switch_d = 10.0F * ((f32)(*gp_lact_cfg).eshil_lat_acc_limit_dmpss);
        }
        else
        {
            rtb_Switch_d = 10.0F * look1_ifbu8lftu8DfIf_binlca(rtb_BusAssignment_tmp, &(*gp_lact_cfg).
                lcs_curv_based_limits.lut_x_kph[0], &(*gp_lact_cfg).lcs_curv_based_limits.lat_acc_lut_a_dmpss[0], 5U);
        }

        /* End of Switch: '<S78>/Switch' */

        /* BusAssignment: '<S23>/Bus Assignment' incorporates:
         *  UnitConversion: '<S77>/Unit Conversion'
         */
        /* Unit Conversion - from: cm/s^2 to: m/s^2
           Expression: output = (0.01*input) + (0) */
        rtb_internal_bus.lat_acc_limit = 0.01F * rtb_Switch_d;

        /* Switch: '<S75>/Switch1' incorporates:
         *  Constant: '<S75>/core_params1'
         *  Constant: '<S75>/ke_wheelbase1'
         *  Sum: '<S75>/Add'
         *  UnitConversion: '<S81>/Unit Conversion'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        if ((*gp_lact_cfg).use_lc_err_pos_ratio_mode2 != 0U)
        {
            tmp = rtu_internal_bus->lane_width - (0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.vehicle_width_cm));
        }
        else
        {
            tmp = rtu_internal_bus->lane_width;
        }

        /* Gain: '<S75>/Gain4' incorporates:
         *  Switch: '<S75>/Switch1'
         */
        rtb_Gain4 = 0.5F * tmp;

        /* Switch: '<S82>/Switch' incorporates:
         *  Constant: '<S82>/Constant1'
         *  RelationalOperator: '<S82>/Relational Operator'
         */
        if (rtb_Gain4 >= 0.01F)
        {
            tmp = rtb_Gain4;
        }
        else
        {
            tmp = 0.01F;
        }

        /* Gain: '<S75>/Gain2' incorporates:
         *  Abs: '<S75>/Abs'
         *  Gain: '<S75>/Gain3'
         *  Lookup_n-D: '<S75>/lc_err_pos_ratio'
         *  Product: '<S82>/Divide'
         *  Switch: '<S82>/Switch'
         */
        rtb_Gain2_j = 0.01F * look1_iu16bu8lftu8DfIf_binlca((u16)((f32)(100.0F * (MTLI_AbsF32(rtu_internal_bus->err_pos)
            / tmp))), &(*gp_lact_cfg).lc_err_pos_ratio_lut_100th_x[0], &(*gp_lact_cfg).lc_err_pos_ratio_lut_100th_z[0],
            3U);

        /* Switch: '<S75>/Switch' incorporates:
         *  Constant: '<S75>/Constant'
         *  Constant: '<S75>/core_params1'
         */
        if ((*gp_lact_cfg).use_lc_err_pos_ratio_mode2 != 0U)
        {
            rtb_Switch_ld = rtb_Gain2_j;
        }
        else
        {
            rtb_Switch_ld = 1.0F;
        }

        /* End of Switch: '<S75>/Switch' */

        /* ModelReference generated from: '<S23>/LACT_Core' incorporates:
         *  BusAssignment: '<S75>/Bus Assignment'
         *  Constant: '<S23>/core_params'
         *  SignalConversion: '<S23>/Signal Copy'
         */
        LACT_Core(&rtb_BusAssignment, rtu_vehicle_data, rtb_Gain2_j, rtb_Switch_ld, &(*gp_lact_cfg).lc_core_params_LCS,
                  rtu_Enable, &localDW->LC_core_wheel_angle_cmd, &localDW->core_debug, &localDW->LACT_Core_o3,
                  &(localDW->LACT_Core_InstanceData.rtdw));

        /* Switch: '<S78>/Switch1' incorporates:
         *  Constant: '<S78>/ke_wheelbase2'
         *  DataTypeConversion: '<S78>/Data Type  Conversion2'
         *  Lookup_n-D: '<S78>/lat_jerk_limit_lut'
         *  UnitConversion: '<S92>/Unit Conversion'
         *  UnitConversion: '<S93>/Unit Conversion'
         */
        /* Unit Conversion - from: dm/s^3 to: cm/s^3
           Expression: output = (10*input) + (0) */
        /* Unit Conversion - from: m/s to: km/h
           Expression: output = (3.6*input) + (0) */
        /* Unit Conversion - from: dm/s^3 to: cm/s^3
           Expression: output = (10*input) + (0) */
        if (rtb_Compare_ax)
        {
            tmp = 10.0F * ((f32)(*gp_lact_cfg).eshil_lat_jerk_limit_dmpsss);
        }
        else
        {
            tmp = 10.0F * look1_ifbu8lftu8DfIf_binlca(rtb_BusAssignment_tmp, &(*gp_lact_cfg).
                lcs_curv_based_limits.lut_x_kph[0], &(*gp_lact_cfg).lcs_curv_based_limits.lat_jerk_lut_j_dmpsss[0], 5U);
        }

        /* Outputs for Enabled SubSystem: '<S23>/wheel_angle_cmd_filter' */
        LACT_Model_wheel_angle_cmd_filter(TRUE, rtu_vehicle_data, &rtb_BusAssignment, localDW->LC_core_wheel_angle_cmd,
            rtu_integral_wheel_angle, rtb_Switch_d, tmp, &localDW->Sum2, &localDW->cmd_fw_angle_unfilt,
            &localDW->wheel_angle_ay_limit, (*gp_lact_cfg).wa_filter_cut_off_100th_hz, (*gp_lact_cfg).
            use_req_swa_ofs_compensation, &localDW->wheel_angle_cmd_filter);

        /* End of Switch: '<S78>/Switch1' */
        /* End of Outputs for SubSystem: '<S23>/wheel_angle_cmd_filter' */

        /* SignalConversion generated from: '<S23>/ctrl_out' */
        *rty_ctrl_out = localDW->Sum2;

        /* ModelReference: '<S23>/LACT_llc' incorporates:
         *  Constant: '<S23>/core_params1'
         *  SignalConversion: '<S23>/Signal Copy1'
         */
        LACT_llc(&rtb_internal_bus, localDW->Sum2, rtu_vehicle_data, &(*gp_lact_cfg).llc_cfg_lcs, rtu_Enable,
                 &localDW->control_torque, &localDW->llc_debug, &(localDW->LACT_llc_InstanceData.rtdw));

        /* SignalConversion generated from: '<S23>/ctrl_out' */
        *rty_ctrl_out_m = localDW->control_torque;

        /* SignalConversion generated from: '<S23>/ctrl_out' */
        *rty_ctrl_out_o = localDW->llc_debug;

        /* Outputs for Atomic SubSystem: '<S23>/write_debug' */
        /* SignalConversion generated from: '<S23>/ctrl_out' */
        LACT_Model_write_debug(localDW->cmd_fw_angle_unfilt, localDW->wheel_angle_ay_limit, rty_ctrl_out_g);

        /* End of Outputs for SubSystem: '<S23>/write_debug' */

        /* SignalConversion generated from: '<S23>/ctrl_out' */
        *rty_ctrl_out_d = localDW->core_debug;

        /* SignalConversion generated from: '<S23>/ctrl_out' */
        *rty_ctrl_out_l = rtu_integral_wheel_angle;
    }
    else if (localDW->lateral_controller_lcs_MODE)
    {
        LACT_Model_lateral_controller_lcs_Disable(localDW);
    }
    else
    {
        /* no actions */
    }

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_lcs' */
}

/* System initialize for enable system: '<S6>/lateral_controller_lka' */
void LACT_Model_lateral_controller_lka_Init(DW_lateral_controller_lka_LACT_Model_T *localDW)
{
    /* SystemInitialize for ModelReference generated from: '<S24>/LACT_Core' */
    LACT_Core_Init(&(localDW->LACT_Core_InstanceData.rtdw));

    /* SystemInitialize for Enabled SubSystem: '<S24>/wheel_angle_cmd_filter' */
    LACT_Model_wheel_angle_cmd_filter_Init(&localDW->wheel_angle_cmd_filter);

    /* End of SystemInitialize for SubSystem: '<S24>/wheel_angle_cmd_filter' */

    /* SystemInitialize for ModelReference: '<S24>/LACT_llc' */
    LACT_llc_Init(&(localDW->LACT_llc_InstanceData.rtdw));
}

/* Disable for enable system: '<S6>/lateral_controller_lka' */
void LACT_Model_lateral_controller_lka_Disable(DW_lateral_controller_lka_LACT_Model_T *localDW)
{
    /* Disable for ModelReference generated from: '<S24>/LACT_Core' */
    LACT_Core_Disable(&localDW->LC_core_wheel_angle_cmd, &localDW->LACT_Core_o3, &(localDW->LACT_Core_InstanceData.rtdw));

    /* Disable for Enabled SubSystem: '<S24>/wheel_angle_cmd_filter' */
    if (localDW->wheel_angle_cmd_filter.wheel_angle_cmd_filter_MODE)
    {
        LACT_Model_wheel_angle_cmd_filter_Disable(&localDW->wheel_angle_cmd_filter);
    }

    /* End of Disable for SubSystem: '<S24>/wheel_angle_cmd_filter' */

    /* Disable for ModelReference: '<S24>/LACT_llc' */
    LACT_llc_Disable(&(localDW->LACT_llc_InstanceData.rtdw));
    localDW->lateral_controller_lka_MODE = FALSE;
}

/* Output and update for enable system: '<S6>/lateral_controller_lka' */
void LACT_Model_lateral_controller_lka(bool_T rtu_Enable, const LACT_internal_bus_T *rtu_internal_bus, const
    LACT_veh_data_T *rtu_vehicle_data, f32 *rty_ctrl_out, f32 *rty_ctrl_out_e, LACT_llc_debug_T *rty_ctrl_out_ec,
    LACT_core_filter_debug_T *rty_ctrl_out_m, LACT_core_debug_T *rty_ctrl_out_f, f32 *rty_ctrl_out_c, const
    ConstB_lateral_controller_lka_LACT_Model_T *localC, DW_lateral_controller_lka_LACT_Model_T *localDW)
{
    LACT_internal_bus_T rtb_internal_bus;
    f32 rtb_Gain2_e;
    f32 rtb_Gain4;
    f32 rtb_Switch_j1;
    f32 tmp;
    si32 rtb_Switch_lq;
    bool_T rtb_Compare_au;

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_lka' incorporates:
     *  EnablePort: '<S24>/Enable'
     */
    if (rtu_Enable)
    {
        /* BusAssignment: '<S24>/Bus Assignment' */
        rtb_internal_bus = *rtu_internal_bus;
        localDW->lateral_controller_lka_MODE = TRUE;

        /* RelationalOperator: '<S114>/Compare' incorporates:
         *  Constant: '<S114>/Constant'
         */
        /* Unit Conversion - from: dm/s^2 to: cm/s^2
           Expression: output = (10*input) + (0) */
        rtb_Compare_au = (rtu_internal_bus->control_mode == CASP_LCM_LKA_ESHIL);

        /* Switch: '<S109>/Switch' incorporates:
         *  Constant: '<S109>/core_params'
         *  Constant: '<S109>/core_params2'
         *  DataTypeConversion: '<S109>/Data Type  Conversion'
         *  DataTypeConversion: '<S109>/Data Type  Conversion2'
         *  UnitConversion: '<S115>/Unit Conversion'
         *  UnitConversion: '<S116>/Unit Conversion'
         */
        /* Unit Conversion - from: dm/s^2 to: cm/s^2
           Expression: output = (10*input) + (0) */
        if (rtb_Compare_au)
        {
            rtb_Switch_lq = 10 * ((si32)(*gp_lact_cfg).eshil_lat_acc_limit_dmpss);
        }
        else
        {
            rtb_Switch_lq = 10 * ((si32)(*gp_lact_cfg).lka_lat_acc_limit_dmpss);
        }

        /* End of Switch: '<S109>/Switch' */

        /* BusAssignment: '<S24>/Bus Assignment' incorporates:
         *  UnitConversion: '<S108>/Unit Conversion'
         */
        /* Unit Conversion - from: cm/s^2 to: m/s^2
           Expression: output = (0.01*input) + (0) */
        rtb_internal_bus.lat_acc_limit = 0.01F * ((f32)rtb_Switch_lq);

        /* Switch: '<S107>/Switch1' incorporates:
         *  Constant: '<S107>/core_params1'
         *  Constant: '<S107>/ke_wheelbase1'
         *  Sum: '<S107>/Add'
         *  UnitConversion: '<S112>/Unit Conversion'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        if ((*gp_lact_cfg).use_lc_err_pos_ratio_mode2 != 0U)
        {
            tmp = rtu_internal_bus->lane_width - (0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.vehicle_width_cm));
        }
        else
        {
            tmp = rtu_internal_bus->lane_width;
        }

        /* Gain: '<S107>/Gain4' incorporates:
         *  Switch: '<S107>/Switch1'
         */
        rtb_Gain4 = 0.5F * tmp;

        /* Switch: '<S113>/Switch' incorporates:
         *  Constant: '<S113>/Constant1'
         *  RelationalOperator: '<S113>/Relational Operator'
         */
        if (rtb_Gain4 >= 0.01F)
        {
            tmp = rtb_Gain4;
        }
        else
        {
            tmp = 0.01F;
        }

        /* Gain: '<S107>/Gain2' incorporates:
         *  Abs: '<S107>/Abs'
         *  Gain: '<S107>/Gain3'
         *  Lookup_n-D: '<S107>/lc_err_pos_ratio'
         *  Product: '<S113>/Divide'
         *  Switch: '<S113>/Switch'
         */
        rtb_Gain2_e = 0.01F * look1_iu16bu8lftu8DfIf_binlca((u16)((f32)(100.0F * (MTLI_AbsF32(rtu_internal_bus->err_pos)
            / tmp))), &(*gp_lact_cfg).lc_err_pos_ratio_lut_100th_x[0], &(*gp_lact_cfg).lc_err_pos_ratio_lut_100th_z[0],
            3U);

        /* Switch: '<S107>/Switch' incorporates:
         *  Constant: '<S107>/Constant'
         *  Constant: '<S107>/core_params1'
         */
        if ((*gp_lact_cfg).use_lc_err_pos_ratio_mode2 != 0U)
        {
            rtb_Switch_j1 = rtb_Gain2_e;
        }
        else
        {
            rtb_Switch_j1 = 1.0F;
        }

        /* End of Switch: '<S107>/Switch' */

        /* ModelReference generated from: '<S24>/LACT_Core' incorporates:
         *  BusAssignment: '<S107>/Bus Assignment'
         *  Constant: '<S24>/core_params'
         *  SignalConversion: '<S24>/Signal Copy'
         */
        LACT_Core(rtu_internal_bus, rtu_vehicle_data, rtb_Gain2_e, rtb_Switch_j1, &(*gp_lact_cfg).lc_core_params_ELKA,
                  rtu_Enable, &localDW->LC_core_wheel_angle_cmd, &localDW->core_debug, &localDW->LACT_Core_o3,
                  &(localDW->LACT_Core_InstanceData.rtdw));

        /* Switch: '<S109>/Switch1' incorporates:
         *  Constant: '<S109>/core_params1'
         *  Constant: '<S109>/core_params3'
         *  DataTypeConversion: '<S109>/Data Type  Conversion1'
         *  DataTypeConversion: '<S109>/Data Type  Conversion3'
         *  UnitConversion: '<S117>/Unit Conversion'
         *  UnitConversion: '<S118>/Unit Conversion'
         */
        /* Unit Conversion - from: dm/s^3 to: m/s^3
           Expression: output = (0.1*input) + (0) */
        /* Unit Conversion - from: dm/s^3 to: cm/s^3
           Expression: output = (10*input) + (0) */
        if (rtb_Compare_au)
        {
            tmp = 0.1F * ((f32)(*gp_lact_cfg).eshil_lat_jerk_limit_dmpsss);
        }
        else
        {
            tmp = 10.0F * ((f32)(*gp_lact_cfg).lka_lat_jerk_limit_dmpsss);
        }

        /* Outputs for Enabled SubSystem: '<S24>/wheel_angle_cmd_filter' */
        LACT_Model_wheel_angle_cmd_filter(TRUE, rtu_vehicle_data, rtu_internal_bus, localDW->LC_core_wheel_angle_cmd,
            localC->integral_wheel_angle, (f32)rtb_Switch_lq, tmp, &localDW->Sum2, &localDW->cmd_fw_angle_unfilt,
            &localDW->wheel_angle_ay_limit, (*gp_lact_cfg).wa_filter_cut_off_100th_hz, (*gp_lact_cfg).
            use_req_swa_ofs_compensation, &localDW->wheel_angle_cmd_filter);

        /* End of Switch: '<S109>/Switch1' */
        /* End of Outputs for SubSystem: '<S24>/wheel_angle_cmd_filter' */

        /* SignalConversion generated from: '<S24>/ctrl_out' */
        *rty_ctrl_out = localDW->Sum2;

        /* ModelReference: '<S24>/LACT_llc' incorporates:
         *  Constant: '<S24>/core_params1'
         *  SignalConversion: '<S24>/Signal Copy1'
         */
        LACT_llc(&rtb_internal_bus, localDW->Sum2, rtu_vehicle_data, &(*gp_lact_cfg).llc_cfg_elka, rtu_Enable,
                 &localDW->control_torque, &localDW->llc_debug, &(localDW->LACT_llc_InstanceData.rtdw));

        /* SignalConversion generated from: '<S24>/ctrl_out' */
        *rty_ctrl_out_e = localDW->control_torque;

        /* SignalConversion generated from: '<S24>/ctrl_out' */
        *rty_ctrl_out_ec = localDW->llc_debug;

        /* Outputs for Atomic SubSystem: '<S24>/write_debug' */
        /* SignalConversion generated from: '<S24>/ctrl_out' */
        LACT_Model_write_debug(localDW->cmd_fw_angle_unfilt, localDW->wheel_angle_ay_limit, rty_ctrl_out_m);

        /* End of Outputs for SubSystem: '<S24>/write_debug' */

        /* SignalConversion generated from: '<S24>/ctrl_out' */
        *rty_ctrl_out_f = localDW->core_debug;

        /* SignalConversion generated from: '<S24>/ctrl_out' */
        *rty_ctrl_out_c = localC->integral_wheel_angle;
    }
    else if (localDW->lateral_controller_lka_MODE)
    {
        LACT_Model_lateral_controller_lka_Disable(localDW);
    }
    else
    {
        /* no actions */
    }

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_lka' */
}

/* Output and update for enable system: '<S6>/lateral_controller_off' */
void LACT_Model_lateral_controller_off(bool_T rtu_Enable, const LACT_veh_data_T *rtu_vehicle_data, f32 *rty_ctrl_out,
    f32 *rty_ctrl_out_d, LACT_llc_debug_T *rty_ctrl_out_n, LACT_core_filter_debug_T *rty_ctrl_out_k, LACT_core_debug_T
    *rty_ctrl_out_g, f32 *rty_ctrl_out_m)
{
    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_off' incorporates:
     *  EnablePort: '<S25>/Enable'
     */
    if (rtu_Enable)
    {
        (void)memset(rty_ctrl_out_g, 0, sizeof(LACT_core_debug_T));
        (void)memset(rty_ctrl_out_n, 0, sizeof(LACT_llc_debug_T));
        (void)memset(rty_ctrl_out_k, 0, sizeof(LACT_core_filter_debug_T));

        /* DataTypeConversion: '<S25>/Data Type Conversion' */
        *rty_ctrl_out = rtu_vehicle_data->wheel_angle;

        /* SignalConversion generated from: '<S25>/Constant4' incorporates:
         *  Constant: '<S25>/Constant4'
         */
        *rty_ctrl_out_m = 0.0F;

        /* SignalConversion generated from: '<S25>/Constant' incorporates:
         *  Constant: '<S25>/Constant'
         */
        *rty_ctrl_out_d = 0.0F;
    }

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_off' */
}

/* System initialize for atomic system: '<S1>/feedback_controller' */
void LACT_Model_feedback_controller_Init(void)
{
    /* SystemInitialize for Enabled SubSystem: '<S6>/lateral_controller_lka' */
    LACT_Model_lateral_controller_lka_Init(&LACT_Model_DW.lateral_controller_lka);

    /* End of SystemInitialize for SubSystem: '<S6>/lateral_controller_lka' */

    /* SystemInitialize for Atomic SubSystem: '<S6>/integral_term_straight' */
    LACT_Model_integral_term_straight_Init();

    /* End of SystemInitialize for SubSystem: '<S6>/integral_term_straight' */

    /* SystemInitialize for Enabled SubSystem: '<S6>/lateral_controller_lcs' */
    LACT_Model_lateral_controller_lcs_Init(&LACT_Model_DW.lateral_controller_lcs);

    /* End of SystemInitialize for SubSystem: '<S6>/lateral_controller_lcs' */

    /* SystemInitialize for Enabled SubSystem: '<S6>/lateral_controller_ess' */
    LACT_Model_lateral_controller_ess_Init(&LACT_Model_DW.lateral_controller_ess);

    /* End of SystemInitialize for SubSystem: '<S6>/lateral_controller_ess' */

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    LACT_Model_DW.integral_wheel_angle = 0.0F;

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    LACT_Model_DW.cmd_fw_angle = 0.0F;

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    LACT_Model_DW.control_torque = 0.0F;

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    (void)memset(&LACT_Model_DW.llc_debug, 0, sizeof(LACT_llc_debug_T));

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    (void)memset(&LACT_Model_DW.core_filter_debug, 0, sizeof(LACT_core_filter_debug_T));

    /* SystemInitialize for Merge generated from: '<S6>/Merge2' */
    (void)memset(&LACT_Model_DW.core_debug, 0, sizeof(LACT_core_debug_T));
}

/* Disable for atomic system: '<S1>/feedback_controller' */
void LACT_Model_feedback_controller_Disable(void)
{
    /* Disable for Enabled SubSystem: '<S6>/lateral_controller_lka' */
    if (LACT_Model_DW.lateral_controller_lka.lateral_controller_lka_MODE)
    {
        LACT_Model_lateral_controller_lka_Disable(&LACT_Model_DW.lateral_controller_lka);
    }

    /* End of Disable for SubSystem: '<S6>/lateral_controller_lka' */

    /* Disable for Atomic SubSystem: '<S6>/integral_term_straight' */
    LACT_Model_integral_term_straight_Disable();

    /* End of Disable for SubSystem: '<S6>/integral_term_straight' */

    /* Disable for Enabled SubSystem: '<S6>/lateral_controller_lcs' */
    if (LACT_Model_DW.lateral_controller_lcs.lateral_controller_lcs_MODE)
    {
        LACT_Model_lateral_controller_lcs_Disable(&LACT_Model_DW.lateral_controller_lcs);
    }

    /* End of Disable for SubSystem: '<S6>/lateral_controller_lcs' */

    /* Disable for Enabled SubSystem: '<S6>/lateral_controller_ess' */
    if (LACT_Model_DW.lateral_controller_ess.lateral_controller_ess_MODE)
    {
        LACT_Model_lateral_controller_ess_Disable(&LACT_Model_DW.lateral_controller_ess);
    }

    /* End of Disable for SubSystem: '<S6>/lateral_controller_ess' */
}

/* Output and update for atomic system: '<S1>/feedback_controller' */
void LACT_Model_feedback_controller(void)
{
    f32 fractionTmp_0d;

    /* SignalConversion generated from: '<S24>/Enable' incorporates:
     *  Constant: '<S20>/ke_wheelbase1'
     *  Constant: '<S36>/Constant'
     *  Constant: '<S37>/Constant'
     *  Constant: '<S38>/Constant'
     *  Constant: '<S39>/Constant'
     *  Constant: '<S40>/Constant'
     *  Constant: '<S41>/Constant'
     *  Logic: '<S20>/AND'
     *  Logic: '<S20>/AND1'
     *  RelationalOperator: '<S36>/Compare'
     *  RelationalOperator: '<S37>/Compare'
     *  RelationalOperator: '<S38>/Compare'
     *  RelationalOperator: '<S39>/Compare'
     *  RelationalOperator: '<S40>/Compare'
     *  RelationalOperator: '<S41>/Compare'
     */
    LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_lka_at_inport_2 =
        (((((LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_STEER_ASSIST) ||
            (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_HAPTIC_INFO_3)) ||
           (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_HAPTIC_INFO_2)) ||
          (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_HAPTIC_INFO_1)) ||
         ((LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_ESHIL) && ((*gp_lact_cfg).use_lcs_cfg_for_eshil ==
           0U)));

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_lka' */
    LACT_Model_lateral_controller_lka(LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_lka_at_inport_2,
        &LACT_Model_DW.internal_bus_i, &LACT_Model_DW.vehicle_data, &LACT_Model_DW.cmd_fw_angle,
        &LACT_Model_DW.control_torque, &LACT_Model_DW.llc_debug, &LACT_Model_DW.core_filter_debug,
        &LACT_Model_DW.core_debug, &LACT_Model_DW.integral_wheel_angle, &LACT_Model_ConstB.lateral_controller_lka,
        &LACT_Model_DW.lateral_controller_lka);

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_lka' */

    /* Logic: '<S19>/AND' incorporates:
     *  Constant: '<S19>/ke_wheelbase1'
     *  Constant: '<S30>/Constant'
     *  Constant: '<S31>/Constant'
     *  Constant: '<S32>/Constant'
     *  Constant: '<S33>/Constant'
     *  Constant: '<S34>/Constant'
     *  Constant: '<S35>/Constant'
     *  Logic: '<S19>/AND1'
     *  RelationalOperator: '<S30>/Compare'
     *  RelationalOperator: '<S31>/Compare'
     *  RelationalOperator: '<S32>/Compare'
     *  RelationalOperator: '<S33>/Compare'
     *  RelationalOperator: '<S34>/Compare'
     *  RelationalOperator: '<S35>/Compare'
     */
    LACT_Model_DW.lcs_active = (((((LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LCS_HIGH) ||
        (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LCS_LDW)) || (LACT_Model_DW.internal_bus_i.control_mode ==
        CASP_LCM_LCS_VF)) || (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LCS_LOW)) ||
        ((LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_ESHIL) && ((*gp_lact_cfg).use_lcs_cfg_for_eshil !=
        0U)));

    /* Interpolation_n-D: '<S130>/lc_err_pos_gain_LUT' incorporates:
     *  Constant: '<S26>/core_params'
     *  SignalConversion: '<S26>/Signal Copy'
     */
    fractionTmp_0d = LACT_Model_DW.internal_bus_i.speed_pre_lookup.fraction;
    if (LACT_Model_DW.internal_bus_i.speed_pre_lookup.fraction < 0.0F)
    {
        fractionTmp_0d = 0.0F;
    }
    else if (LACT_Model_DW.internal_bus_i.speed_pre_lookup.fraction > 1.0F)
    {
        fractionTmp_0d = 1.0F;
    }
    else
    {
        /* no actions */
    }

    LACT_Model_DW.lc_err_pos_gain = intrp1d_fu32fla(LACT_Model_DW.internal_bus_i.speed_pre_lookup.index, fractionTmp_0d,
        &(*gp_lact_cfg).lc_core_params_LCS.lc_err_pos_gain_lut[0], 9U);

    /* End of Interpolation_n-D: '<S130>/lc_err_pos_gain_LUT' */

    /* Outputs for Atomic SubSystem: '<S6>/integral_term_straight' */
    LACT_Model_integral_term_straight();

    /* End of Outputs for SubSystem: '<S6>/integral_term_straight' */

    /* SignalConversion generated from: '<S23>/Enable' */
    LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_lcs_at_inport_3 = LACT_Model_DW.lcs_active;

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_lcs' */
    LACT_Model_lateral_controller_lcs(LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_lcs_at_inport_3,
        &LACT_Model_DW.internal_bus_i, &LACT_Model_DW.vehicle_data, LACT_Model_DW.Switch2, &LACT_Model_DW.cmd_fw_angle,
        &LACT_Model_DW.control_torque, &LACT_Model_DW.llc_debug, &LACT_Model_DW.core_filter_debug,
        &LACT_Model_DW.core_debug, &LACT_Model_DW.integral_wheel_angle, &LACT_Model_DW.lateral_controller_lcs);

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_lcs' */

    /* SignalConversion generated from: '<S22>/Enable' incorporates:
     *  Constant: '<S27>/Constant'
     *  RelationalOperator: '<S27>/Compare'
     */
    LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_ess_at_inport_2 = (LACT_Model_DW.internal_bus_i.control_mode ==
        CASP_LCM_EMERGENCY_STEER);

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_ess' */
    LACT_Model_lateral_controller_ess(LACT_Model_DW.HiddenBuf_InsertedFor_lateral_controller_ess_at_inport_2,
        &LACT_Model_DW.internal_bus_i, &LACT_Model_DW.vehicle_data, &LACT_Model_DW.cmd_fw_angle,
        &LACT_Model_DW.control_torque, &LACT_Model_DW.llc_debug, &LACT_Model_DW.core_filter_debug,
        &LACT_Model_DW.core_debug, &LACT_Model_DW.integral_wheel_angle, &LACT_Model_ConstB.lateral_controller_ess,
        &LACT_Model_DW.lateral_controller_ess);

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_ess' */

    /* Outputs for Enabled SubSystem: '<S6>/lateral_controller_off' */
    /* Logic: '<S18>/AND' incorporates:
     *  Constant: '<S28>/Constant'
     *  Constant: '<S29>/Constant'
     *  RelationalOperator: '<S28>/Compare'
     *  RelationalOperator: '<S29>/Compare'
     */
    LACT_Model_lateral_controller_off(((LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_NONE) ||
        (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_PRE_CONTROL)), &LACT_Model_DW.vehicle_data,
        &LACT_Model_DW.cmd_fw_angle, &LACT_Model_DW.control_torque, &LACT_Model_DW.llc_debug,
        &LACT_Model_DW.core_filter_debug, &LACT_Model_DW.core_debug, &LACT_Model_DW.integral_wheel_angle);

    /* End of Outputs for SubSystem: '<S6>/lateral_controller_off' */

    /* SignalConversion generated from: '<S6>/Bus Selector1' */
    LACT_Model_DW.integral_wheel_angle_p = LACT_Model_DW.integral_wheel_angle;
}

/* Disable for atomic system: '<S1>/pre_control' */
void LACT_Model_pre_control_Disable(void)
{
    /* Disable for Enabled SubSystem: '<S7>/precontrol_enable' */
    if (LACT_Model_DW.precontrol_enable_MODE)
    {
        /* Disable for Product: '<S132>/Product' incorporates:
         *  Outport: '<S132>/pre_control'
         */
        LACT_Model_DW.pre_control = 0.0F;
        LACT_Model_DW.precontrol_enable_MODE = FALSE;
    }

    /* End of Disable for SubSystem: '<S7>/precontrol_enable' */
}

/* Output and update for atomic system: '<S1>/pre_control' */
void LACT_Model_pre_control(void)
{
    si32 tmp;

    /* Outputs for Enabled SubSystem: '<S7>/precontrol_enable' incorporates:
     *  EnablePort: '<S132>/Enable'
     */
    /* RelationalOperator: '<S133>/Compare' incorporates:
     *  Constant: '<S133>/Constant'
     */
    if (LACT_Model_DW.internal_bus_i.control_mode == CASP_LCM_LKA_PRE_CONTROL)
    {
        LACT_Model_DW.precontrol_enable_MODE = TRUE;

        /* Switch: '<S132>/Switch1' incorporates:
         *  Constant: '<S132>/keep value to steer to the left'
         *  Constant: '<S132>/reverse side to steer to the right'
         *  Constant: '<S134>/Constant'
         *  RelationalOperator: '<S134>/Compare'
         */
        if (LACT_Model_DW.internal_bus_i.departure_status == CASP_ELDS_DEPARTING_TO_LEFT)
        {
            tmp = -1;
        }
        else
        {
            tmp = 1;
        }

        /* Product: '<S132>/Product' incorporates:
         *  Constant: '<S132>/krdm_preControlOutputVal'
         *  Switch: '<S132>/Switch1'
         */
        LACT_Model_DW.pre_control = (f32)((si32)(((si32)(*gp_lact_cfg).elka_pre_control_output_val) * tmp));
    }
    else if (LACT_Model_DW.precontrol_enable_MODE)
    {
        /* Disable for Product: '<S132>/Product' incorporates:
         *  Outport: '<S132>/pre_control'
         */
        LACT_Model_DW.pre_control = 0.0F;
        LACT_Model_DW.precontrol_enable_MODE = FALSE;
    }
    else
    {
        /* no actions */
    }

    /* End of RelationalOperator: '<S133>/Compare' */
    /* End of Outputs for SubSystem: '<S7>/precontrol_enable' */
}

/*
 * System initialize for atomic system:
 *    '<S137>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S193>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S194>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S231>/first_order_low_pass_with_cut_off_freq_and_reset'
 */
void LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
    (DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T *localDW)
{
    /* SystemInitialize for Atomic SubSystem: '<S157>/first_order_IIR_filter_w_reset' */
    LACT_Model_first_order_IIR_filter_w_reset_Init(&localDW->first_order_IIR_filter_w_reset);

    /* End of SystemInitialize for SubSystem: '<S157>/first_order_IIR_filter_w_reset' */
}

/*
 * Output and update for atomic system:
 *    '<S137>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S193>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S194>/first_order_low_pass_with_cut_off_freq_and_reset'
 *    '<S231>/first_order_low_pass_with_cut_off_freq_and_reset'
 */
f32 LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset(f32 rtu_u, bool_T rtu_R, f32 rtu_F_cut_off,
    DW_first_order_low_pass_with_cut_off_freq_and_reset_LACT_Mod_T *localDW)
{
    f32 rty_y_0;
    f32 rtb_MathFunction_ah;

    /* Math: '<S157>/Math Function' incorporates:
     *  Constant: '<S157>/Constant'
     *  Constant: '<S157>/TIMESTEP'
     *  Product: '<S157>/Product'
     *
     * About '<S157>/Math Function':
     *  Operator: exp
     */
    MTLI_ExpF32Wrap(&rtb_MathFunction_ah, (rtu_F_cut_off * 0.02F) * -6.28318548F);

    /* Outputs for Atomic SubSystem: '<S157>/first_order_IIR_filter_w_reset' */
    LACT_Model_first_order_IIR_filter_w_reset(rtu_u, rtb_MathFunction_ah, rtu_R, &rty_y_0,
        &localDW->first_order_IIR_filter_w_reset);

    /* End of Outputs for SubSystem: '<S157>/first_order_IIR_filter_w_reset' */
    return rty_y_0;
}

/* System initialize for atomic system: '<S1>/pre_processing' */
void LACT_Model_pre_processing_Init(DW_pre_processing_LACT_Model_T *localDW)
{
    /* InitializeConditions for Delay: '<S142>/Delay' */
    localDW->icLoad = TRUE;

    /* SystemInitialize for Atomic SubSystem: '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */
    LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
        (&localDW->first_order_low_pass_with_cut_off_freq_and_reset);

    /* End of SystemInitialize for SubSystem: '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S145>/rate_limiter_with_reset' */
    LACT_Model_rate_limiter_with_reset_Init(&localDW->rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S145>/rate_limiter_with_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S193>/first_order_low_pass_with_cut_off_freq_and_reset' */
    LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
        (&localDW->first_order_low_pass_with_cut_off_freq_and_reset_o);

    /* End of SystemInitialize for SubSystem: '<S193>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S194>/first_order_low_pass_with_cut_off_freq_and_reset' */
    LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
        (&localDW->first_order_low_pass_with_cut_off_freq_and_reset_d);

    /* End of SystemInitialize for SubSystem: '<S194>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */
    /* SystemInitialize for Atomic SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* InitializeConditions for Delay: '<S203>/Delay' */
    localDW->icLoad_o = TRUE;

    /* End of SystemInitialize for SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* End of SystemInitialize for SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */
}

/* Output and update for atomic system: '<S1>/pre_processing' */
void LACT_Model_pre_processing(const LACT_internal_bus_T *rtu_internal_bus_in, const LACT_veh_data_T *rtu_vehicle_data,
    LACT_internal_bus_T *rty_internal_bus_out, DW_pre_processing_LACT_Model_T *localDW)
{
    f32 ctrl_margin_fac;
    f32 delta_pos_in_1sec;
    f32 lat_acc;
    f32 rtb_Abs4;
    f32 rtb_Abs4_l;
    f32 rtb_Abs_c;
    f32 rtb_DifferenceInputs2_n;
    f32 rtb_Divide1;
    f32 rtb_Divide1_f;
    f32 rtb_Divide2_a;
    f32 rtb_Divide3;
    f32 rtb_Divide_n;
    f32 rtb_MathFunction_mw;
    f32 rtb_Product1;
    f32 rtb_Product_ej;
    f32 rtb_Sum2_ee;
    f32 rtb_Sum2_i;
    f32 rtb_Sum2_o;
    f32 rtb_Sum2_p;
    f32 rtb_Switch1_e;
    f32 rtb_Switch1_ge;
    f32 rtb_Switch1_kt;
    f32 rtb_Switch2_ct;
    f32 rtb_Switch2_d;
    f32 rtb_Switch2_e;
    f32 rtb_Switch2_kh;
    f32 rtb_Switch2_my;
    f32 rtb_UnitConversion_az;
    f32 rtb_UnitConversion_b2;
    f32 rtb_applied_cap_err_lim;
    f32 rtb_applied_pos_err_lim;
    f32 rtb_cap_err_limit;
    f32 rtb_deltafalllimit_m;
    f32 rtb_deltafalllimit_n;
    f32 rtb_deltariselimit_b;
    f32 rtb_deltariselimit_p;
    f32 rtb_err_pos_rate;
    f32 rtb_is_hands_on_for_pos_limit_tmp;
    f32 rtb_pos_err_limit;
    f32 rtb_ramp_up_rate;
    f32 rtb_up_rate_limit;
    f32 rtb_yaw_rate_based_lat_acc;
    f32 tmp_1;
    si32 tmp;
    u32 qY;
    u32 rtb_prelookup_speed_index;
    u16 u0;
    bool_T rtb_Compare_ch;
    bool_T rtb_is_hands_on_for_pos_limit;
    bool_T rtb_is_hands_on_logic_limit_active;
    bool_T rtb_is_hands_on_logic_limit_active_n;
    bool_T rtb_llc_lka_active;
    bool_T rtb_reset_estimator;
    bool_T tmp_0;

    /* Outputs for Atomic SubSystem: '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* Constant: '<S137>/Constant1' incorporates:
     *  Constant: '<S137>/ke_wheelbase1'
     *  DataTypeConversion: '<S137>/Data Type Conversion'
     *  Gain: '<S137>/Gain'
     */
    rtb_Sum2_ee = LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset(rtu_internal_bus_in->err_pos_lah, FALSE,
        0.01F * ((f32)(*gp_lact_cfg).pos_err_rate_filt_freq_100th_hz),
        &localDW->first_order_low_pass_with_cut_off_freq_and_reset);

    /* End of Outputs for SubSystem: '<S137>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* Product: '<S137>/Divide' incorporates:
     *  Constant: '<S137>/TIMESTEP1'
     *  Delay: '<S137>/Delay1'
     *  Sum: '<S137>/Add1'
     */
    rtb_Divide_n = (rtb_Sum2_ee - localDW->Delay1_DSTATE) / 0.02F;

    /* Abs: '<S164>/Abs1' incorporates:
     *  Abs: '<S196>/Abs'
     *  Switch: '<S196>/Switch2'
     */
    rtb_is_hands_on_for_pos_limit_tmp = MTLI_AbsF32(rtu_vehicle_data->steer_wheel_torque_mnm);

    /* RelationalOperator: '<S164>/Relational Operator' incorporates:
     *  Abs: '<S164>/Abs1'
     *  Constant: '<S164>/ke_wheelbase1'
     *  Gain: '<S164>/Gain1'
     */
    rtb_is_hands_on_for_pos_limit = (rtb_is_hands_on_for_pos_limit_tmp > (10.0F * ((f32)(*gp_lact_cfg).
        driver_torq_pos_err_lim.dtorq_threshold_100th_nm)));

    /* Abs: '<S170>/Abs2' */
    /* Unit Conversion - from: cm/s to: m/s
       Expression: output = (0.01*input) + (0) */
    rtb_err_pos_rate = MTLI_AbsF32(rtb_Divide_n);

    /* Switch: '<S141>/Switch3' incorporates:
     *  Constant: '<S141>/Constant1'
     *  Constant: '<S170>/Constant3'
     *  Constant: '<S170>/ke_wheelbase2'
     *  RelationalOperator: '<S180>/LowerRelop1'
     *  Sum: '<S170>/Add'
     *  Switch: '<S180>/Switch2'
     *  UnitConversion: '<S181>/Unit Conversion'
     */
    if (rtb_is_hands_on_for_pos_limit)
    {
        rtb_up_rate_limit = 0.0F;
    }
    else
    {
        if (rtb_err_pos_rate > 100.0F)
        {
            /* Switch: '<S180>/Switch2' incorporates:
             *  Constant: '<S170>/Constant3'
             */
            ctrl_margin_fac = 100.0F;
        }
        else
        {
            /* Switch: '<S180>/Switch2' incorporates:
             *  Switch: '<S180>/Switch'
             */
            ctrl_margin_fac = rtb_err_pos_rate;
        }

        rtb_up_rate_limit = (0.01F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.hoff_up_limiter_cmps)) +
            ctrl_margin_fac;
    }

    /* End of Switch: '<S141>/Switch3' */

    /* Product: '<S173>/delta rise limit' incorporates:
     *  Constant: '<S141>/TIMESTEP2'
     */
    rtb_deltariselimit_b = rtb_up_rate_limit * 0.02F;

    /* UnitConversion: '<S183>/Unit Conversion' incorporates:
     *  Constant: '<S172>/ke_wheelbase6'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    rtb_UnitConversion_az = 0.01F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.min_pos_limit_cm);

    /* Switch: '<S172>/Switch2' incorporates:
     *  Constant: '<S141>/Constant8'
     */
    if (rtb_is_hands_on_for_pos_limit)
    {
        rtb_Switch2_my = rtb_UnitConversion_az;
    }
    else
    {
        rtb_Switch2_my = 2.0F;
    }

    /* End of Switch: '<S172>/Switch2' */

    /* Abs: '<S172>/Abs4' */
    rtb_Abs4 = MTLI_AbsF32(rtu_internal_bus_in->err_pos_lah);

    /* Switch: '<S182>/Switch2' incorporates:
     *  RelationalOperator: '<S182>/LowerRelop1'
     *  RelationalOperator: '<S182>/UpperRelop'
     *  Switch: '<S182>/Switch'
     */
    if (rtb_Abs4 > rtb_Switch2_my)
    {
        rtb_Switch2_kh = rtb_Switch2_my;
    }
    else if (rtb_Abs4 < rtb_UnitConversion_az)
    {
        /* Switch: '<S182>/Switch' */
        rtb_Switch2_kh = rtb_UnitConversion_az;
    }
    else
    {
        rtb_Switch2_kh = rtb_Abs4;
    }

    /* End of Switch: '<S182>/Switch2' */

    /* Sum: '<S173>/Difference Inputs1' incorporates:
     *  Delay: '<S141>/Delay2'
     *  Sum: '<S171>/Add2'
     */
    lat_acc = rtb_Switch2_kh - localDW->Delay2_DSTATE;

    /* Switch: '<S141>/Switch4' incorporates:
     *  Constant: '<S141>/Constant4'
     *  Constant: '<S141>/ke_wheelbase5'
     *  UnaryMinus: '<S141>/Unary Minus1'
     *  UnitConversion: '<S163>/Unit Conversion'
     */
    /* Unit Conversion - from: cm/s to: m/s
       Expression: output = (0.01*input) + (0) */
    if (rtb_is_hands_on_for_pos_limit)
    {
        ctrl_margin_fac = -(0.01F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.hon_down_limiter_cmps));
    }
    else
    {
        ctrl_margin_fac = 0.0F;
    }

    /* Product: '<S173>/delta fall limit' incorporates:
     *  Constant: '<S141>/TIMESTEP2'
     *  Switch: '<S141>/Switch4'
     */
    rtb_deltafalllimit_n = ctrl_margin_fac * 0.02F;

    /* Logic: '<S171>/Logical Operator' incorporates:
     *  Abs: '<S171>/Abs5'
     *  Constant: '<S171>/Constant6'
     *  Delay: '<S171>/Delay'
     *  Logic: '<S171>/Logical Operator1'
     *  RelationalOperator: '<S171>/Relational Operator1'
     */
    rtb_is_hands_on_logic_limit_active = (rtb_is_hands_on_for_pos_limit || ((MTLI_AbsF32(lat_acc) > 0.01F) &&
        (localDW->Delay_DSTATE_b)));

    /* Switch: '<S141>/Switch1' incorporates:
     *  Delay: '<S141>/Delay2'
     *  Sum: '<S173>/Difference Inputs2'
     *  Switch: '<S184>/Switch2'
     */
    if (rtb_is_hands_on_logic_limit_active)
    {
        /* Switch: '<S184>/Switch2' incorporates:
         *  RelationalOperator: '<S184>/LowerRelop1'
         *  RelationalOperator: '<S184>/UpperRelop'
         *  Sum: '<S173>/Difference Inputs1'
         *  Switch: '<S184>/Switch'
         */
        if (lat_acc > rtb_deltariselimit_b)
        {
            ctrl_margin_fac = rtb_deltariselimit_b;
        }
        else if (lat_acc < rtb_deltafalllimit_n)
        {
            /* Switch: '<S184>/Switch' */
            ctrl_margin_fac = rtb_deltafalllimit_n;
        }
        else
        {
            ctrl_margin_fac = lat_acc;
        }

        rtb_pos_err_limit = ctrl_margin_fac + localDW->Delay2_DSTATE;
    }
    else
    {
        rtb_pos_err_limit = rtb_Switch2_kh;
    }

    /* End of Switch: '<S141>/Switch1' */

    /* Switch: '<S141>/Switch5' incorporates:
     *  Constant: '<S141>/Constant8'
     *  Constant: '<S141>/ke_wheelbase3'
     *  Logic: '<S141>/Logical Operator2'
     *  Logic: '<S141>/Logical Operator3'
     */
    if (rtb_is_hands_on_logic_limit_active && ((*gp_lact_cfg).driver_torq_pos_err_lim.is_disabled == 0U))
    {
        rtb_applied_pos_err_lim = rtb_pos_err_limit;
    }
    else
    {
        rtb_applied_pos_err_lim = 2.0F;
    }

    /* End of Switch: '<S141>/Switch5' */

    /* Switch: '<S141>/Switch2' incorporates:
     *  Constant: '<S141>/Constant2'
     *  Constant: '<S141>/ke_wheelbase2'
     *  UnitConversion: '<S168>/Unit Conversion'
     */
    /* Unit Conversion - from: mrad to: rad
       Expression: output = (0.001*input) + (0) */
    if (rtb_is_hands_on_for_pos_limit)
    {
        ctrl_margin_fac = 0.0F;
    }
    else
    {
        ctrl_margin_fac = 0.001F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.hoff_up_ang_limiter_mradps);
    }

    /* Product: '<S162>/delta rise limit' incorporates:
     *  Constant: '<S141>/TIMESTEP1'
     *  Switch: '<S141>/Switch2'
     */
    rtb_deltariselimit_p = ctrl_margin_fac * 0.02F;

    /* UnitConversion: '<S175>/Unit Conversion' incorporates:
     *  Constant: '<S161>/config'
     */
    /* Unit Conversion - from: mrad to: rad
       Expression: output = (0.001*input) + (0) */
    rtb_UnitConversion_b2 = 0.001F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.min_ang_limit_mrad);

    /* Switch: '<S161>/Switch2' incorporates:
     *  Constant: '<S141>/Constant5'
     */
    if (rtb_is_hands_on_for_pos_limit)
    {
        rtb_Switch2_d = rtb_UnitConversion_b2;
    }
    else
    {
        rtb_Switch2_d = 0.52359879F;
    }

    /* End of Switch: '<S161>/Switch2' */

    /* Abs: '<S161>/Abs4' */
    rtb_Abs4_l = MTLI_AbsF32(rtu_internal_bus_in->err_cap);

    /* Switch: '<S174>/Switch2' incorporates:
     *  RelationalOperator: '<S174>/LowerRelop1'
     *  RelationalOperator: '<S174>/UpperRelop'
     *  Switch: '<S174>/Switch'
     */
    if (rtb_Abs4_l > rtb_Switch2_d)
    {
        rtb_Switch2_e = rtb_Switch2_d;
    }
    else if (rtb_Abs4_l < rtb_UnitConversion_b2)
    {
        /* Switch: '<S174>/Switch' */
        rtb_Switch2_e = rtb_UnitConversion_b2;
    }
    else
    {
        rtb_Switch2_e = rtb_Abs4_l;
    }

    /* End of Switch: '<S174>/Switch2' */

    /* Sum: '<S162>/Difference Inputs1' incorporates:
     *  Delay: '<S141>/Delay1'
     *  Sum: '<S160>/Add2'
     */
    lat_acc = rtb_Switch2_e - localDW->Delay1_DSTATE_a;

    /* Switch: '<S141>/Switch6' incorporates:
     *  Constant: '<S141>/Constant3'
     *  Constant: '<S141>/ke_wheelbase1'
     *  UnaryMinus: '<S141>/Unary Minus2'
     *  UnitConversion: '<S169>/Unit Conversion'
     */
    /* Unit Conversion - from: mrad to: rad
       Expression: output = (0.001*input) + (0) */
    if (rtb_is_hands_on_for_pos_limit)
    {
        ctrl_margin_fac = -(0.001F * ((f32)(*gp_lact_cfg).driver_torq_pos_err_lim.hon_down_ang_limiter_mradps));
    }
    else
    {
        ctrl_margin_fac = 0.0F;
    }

    /* Product: '<S162>/delta fall limit' incorporates:
     *  Constant: '<S141>/TIMESTEP1'
     *  Switch: '<S141>/Switch6'
     */
    rtb_deltafalllimit_m = ctrl_margin_fac * 0.02F;

    /* Logic: '<S160>/Logical Operator' incorporates:
     *  Abs: '<S160>/Abs5'
     *  Constant: '<S160>/Constant6'
     *  Delay: '<S160>/Delay'
     *  Logic: '<S160>/Logical Operator1'
     *  RelationalOperator: '<S160>/Relational Operator1'
     */
    rtb_is_hands_on_logic_limit_active_n = (rtb_is_hands_on_for_pos_limit || ((MTLI_AbsF32(lat_acc) > 0.001F) &&
        (localDW->Delay_DSTATE_j)));

    /* Switch: '<S141>/Switch8' incorporates:
     *  Delay: '<S141>/Delay1'
     *  Sum: '<S162>/Difference Inputs2'
     *  Switch: '<S176>/Switch2'
     */
    if (rtb_is_hands_on_logic_limit_active_n)
    {
        /* Switch: '<S176>/Switch2' incorporates:
         *  RelationalOperator: '<S176>/LowerRelop1'
         *  RelationalOperator: '<S176>/UpperRelop'
         *  Sum: '<S162>/Difference Inputs1'
         *  Switch: '<S176>/Switch'
         */
        if (lat_acc > rtb_deltariselimit_p)
        {
            ctrl_margin_fac = rtb_deltariselimit_p;
        }
        else if (lat_acc < rtb_deltafalllimit_m)
        {
            /* Switch: '<S176>/Switch' */
            ctrl_margin_fac = rtb_deltafalllimit_m;
        }
        else
        {
            ctrl_margin_fac = lat_acc;
        }

        rtb_cap_err_limit = ctrl_margin_fac + localDW->Delay1_DSTATE_a;
    }
    else
    {
        rtb_cap_err_limit = rtb_Switch2_e;
    }

    /* End of Switch: '<S141>/Switch8' */

    /* Switch: '<S141>/Switch7' incorporates:
     *  Constant: '<S141>/Constant5'
     *  Constant: '<S141>/ke_wheelbase4'
     *  Constant: '<S141>/ke_wheelbase6'
     *  Constant: '<S159>/Constant'
     *  Logic: '<S141>/Logical Operator1'
     *  Logic: '<S141>/Logical Operator4'
     *  RelationalOperator: '<S159>/Compare'
     */
    if ((((*gp_lact_cfg).driver_torq_pos_err_lim.min_ang_limit_mrad != 255U) && ((*gp_lact_cfg).
            driver_torq_pos_err_lim.is_disabled == 0U)) && rtb_is_hands_on_logic_limit_active_n)
    {
        rtb_applied_cap_err_lim = rtb_cap_err_limit;
    }
    else
    {
        rtb_applied_cap_err_lim = 0.52359879F;
    }

    /* End of Switch: '<S141>/Switch7' */

    /* Logic: '<S143>/AND' incorporates:
     *  Constant: '<S143>/ke_wheelbase1'
     *  Constant: '<S147>/Constant'
     *  Constant: '<S148>/Constant'
     *  Constant: '<S149>/Constant'
     *  Constant: '<S150>/Constant'
     *  Constant: '<S151>/Constant'
     *  Constant: '<S152>/Constant'
     *  Logic: '<S143>/AND1'
     *  RelationalOperator: '<S147>/Compare'
     *  RelationalOperator: '<S148>/Compare'
     *  RelationalOperator: '<S149>/Compare'
     *  RelationalOperator: '<S150>/Compare'
     *  RelationalOperator: '<S151>/Compare'
     *  RelationalOperator: '<S152>/Compare'
     */
    rtb_llc_lka_active = (((((rtu_internal_bus_in->control_mode == CASP_LCM_LCS_HIGH) ||
        (rtu_internal_bus_in->control_mode == CASP_LCM_LCS_LDW)) || (rtu_internal_bus_in->control_mode ==
        CASP_LCM_LCS_VF)) || (rtu_internal_bus_in->control_mode == CASP_LCM_LCS_LOW)) ||
                          ((rtu_internal_bus_in->control_mode == CASP_LCM_LKA_ESHIL) && ((*gp_lact_cfg).
                            use_lcs_cfg_for_eshil != 0U)));

    /* Saturate: '<S145>/Saturation' incorporates:
     *  Constant: '<S145>/ke_wheelbase2'
     *  Product: '<S145>/Product1'
     */
    u0 = (u16)((u32)(((u32)(*gp_lact_cfg).torq_ratio_up_limiter_10th_ps) << 2U));
    if (u0 < 1U)
    {
        u0 = 1U;
    }

    /* Product: '<S145>/Divide2' incorporates:
     *  Saturate: '<S145>/Saturation'
     */
    rtb_Divide2_a = 1.0F / ((f32)u0);

    /* Product: '<S146>/Divide1' incorporates:
     *  Constant: '<S146>/ke_wheelbase1'
     */
    rtb_Divide1 = 1.0F / ((f32)(*gp_lact_cfg).lcs_curv_based_limits.min_limit_radius_for_ffwd_m);

    /* Switch: '<S156>/Switch2' incorporates:
     *  RelationalOperator: '<S156>/LowerRelop1'
     *  RelationalOperator: '<S156>/UpperRelop'
     *  Switch: '<S156>/Switch'
     *  UnaryMinus: '<S146>/Unary Minus'
     */
    if (rtu_internal_bus_in->lah_curvature > rtb_Divide1)
    {
        rtb_Switch2_ct = rtb_Divide1;
    }
    else if (rtu_internal_bus_in->lah_curvature < (-rtb_Divide1))
    {
        /* Switch: '<S156>/Switch' incorporates:
         *  UnaryMinus: '<S146>/Unary Minus'
         */
        rtb_Switch2_ct = -rtb_Divide1;
    }
    else
    {
        rtb_Switch2_ct = rtu_internal_bus_in->lah_curvature;
    }

    /* End of Switch: '<S156>/Switch2' */

    /* Outputs for Atomic SubSystem: '<S145>/rate_limiter_with_reset' */
    /* Logic: '<S135>/Logical Operator' incorporates:
     *  Constant: '<S145>/Constant3'
     *  Product: '<S145>/Product'
     *  SignalConversion generated from: '<S145>/rate_limiter_with_reset'
     *  UnaryMinus: '<S145>/Unary Minus1'
     */
    LACT_Model_rate_limiter_with_reset(!rtb_llc_lka_active, rtb_Divide2_a, rtb_Switch2_ct, -rtb_Divide2_a,
        rtb_Switch2_ct, 0.02F * rtu_vehicle_data->speed, &rtb_DifferenceInputs2_n, &rtb_Compare_ch,
        &localDW->rate_limiter_with_reset);

    /* End of Outputs for SubSystem: '<S145>/rate_limiter_with_reset' */

    /* Product: '<S142>/Product' incorporates:
     *  Constant: '<S142>/Constant2'
     *  Constant: '<S142>/ke_wheelbase10'
     *  Constant: '<S142>/ke_wheelbase8'
     *  DataTypeConversion: '<S142>/Data Type Conversion'
     *  Gain: '<S142>/Gain'
     *  Sum: '<S142>/Add'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    rtb_Product_ej = (*gp_lact_cfg).lact_understeer_gradient * ((0.01F * ((f32)(*gp_lact_cfg).
        usg_estimator.usg_max_margin_perc)) + 1.0F);

    /* Product: '<S142>/Divide1' */
    rtb_yaw_rate_based_lat_acc = rtu_vehicle_data->yaw_rate * rtu_vehicle_data->speed;

    /* Outputs for Atomic SubSystem: '<S193>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* Constant: '<S193>/Constant7' incorporates:
     *  Constant: '<S193>/ke_wheelbase7'
     *  DataTypeConversion: '<S193>/Data Type Conversion1'
     *  Gain: '<S193>/Gain1'
     */
    rtb_Sum2_o = LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset(rtb_yaw_rate_based_lat_acc, FALSE, 0.1F *
        ((f32)(*gp_lact_cfg).usg_estimator.lat_acc_filt_freq_10th_hz),
        &localDW->first_order_low_pass_with_cut_off_freq_and_reset_o);

    /* End of Outputs for SubSystem: '<S193>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* Switch: '<S193>/Switch1' incorporates:
     *  Constant: '<S193>/ke_wheelbase7'
     */
    if ((*gp_lact_cfg).usg_estimator.lat_acc_filt_freq_10th_hz != 0U)
    {
        rtb_Switch1_kt = rtb_Sum2_o;
    }
    else
    {
        rtb_Switch1_kt = rtb_yaw_rate_based_lat_acc;
    }

    /* End of Switch: '<S193>/Switch1' */

    /* MinMax: '<S191>/MinMax' incorporates:
     *  Constant: '<S191>/Constant3'
     *  MinMax: '<S192>/MinMax'
     */
    /* Unit Conversion - from: cm/s^2 to: m/s^2
       Expression: output = (0.01*input) + (0) */
    lat_acc = MTLI_MaxF32(rtu_vehicle_data->speed, 0.1F);

    /* Abs: '<S191>/Abs4' incorporates:
     *  Abs: '<S196>/Abs1'
     */
    ctrl_margin_fac = MTLI_AbsF32(rtb_Switch1_kt);

    /* Switch: '<S191>/Switch1' incorporates:
     *  Constant: '<S191>/Constant5'
     *  Constant: '<S191>/Constant6'
     *  Constant: '<S197>/Constant'
     *  RelationalOperator: '<S197>/Compare'
     */
    if (rtb_Switch1_kt > 0.0F)
    {
        tmp = 1;
    }
    else
    {
        tmp = -1;
    }

    /* Product: '<S191>/Divide' incorporates:
     *  Constant: '<S191>/ke_wheelbase'
     *  DataTypeConversion: '<S191>/Data Type Conversion'
     *  Math: '<S191>/Math Function'
     *  MinMax: '<S191>/MinMax'
     *  Product: '<S192>/Divide'
     *  UnitConversion: '<S198>/Unit Conversion'
     */
    lat_acc = (0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm)) / (lat_acc * lat_acc);

    /* Product: '<S191>/Divide3' incorporates:
     *  Abs: '<S191>/Abs4'
     *  Constant: '<S191>/Constant4'
     *  Constant: '<S191>/ke_ssg1'
     *  MinMax: '<S191>/MinMax1'
     *  Product: '<S191>/Divide'
     *  Product: '<S191>/Divide2'
     *  Product: '<S191>/Divide6'
     *  Sum: '<S191>/Add2'
     *  Switch: '<S191>/Switch1'
     */
    rtb_Divide3 = ((rtu_vehicle_data->wheel_angle / (((f32)tmp) * MTLI_MaxF32(ctrl_margin_fac, 0.01F))) - lat_acc) *
        LACT_GRAV_ACC_MPS2;

    /* Product: '<S142>/Product1' incorporates:
     *  Constant: '<S142>/Constant8'
     *  Constant: '<S142>/ke_wheelbase1'
     *  Constant: '<S142>/ke_wheelbase10'
     *  DataTypeConversion: '<S142>/Data Type Conversion1'
     *  Gain: '<S142>/Gain1'
     *  Sum: '<S142>/Add1'
     */
    rtb_Product1 = (*gp_lact_cfg).lact_understeer_gradient * (1.0F - (0.01F * ((f32)(*gp_lact_cfg).
        usg_estimator.usg_min_margin_perc)));

    /* Product: '<S192>/Divide1' incorporates:
     *  Constant: '<S192>/ke_ssg'
     *  Constant: '<S192>/ke_ssg1'
     *  Product: '<S192>/Divide2'
     *  Sum: '<S192>/Add1'
     */
    /* Unit Conversion - from: km/h to: m/s
       Expression: output = (0.277778*input) + (0) */
    /* Unit Conversion - from: dm/s^3 to: m/s^3
       Expression: output = (0.1*input) + (0) */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    rtb_Divide1_f = rtu_vehicle_data->wheel_angle / (((*gp_lact_cfg).lact_understeer_gradient / LACT_GRAV_ACC_MPS2) +
        lat_acc);

    /* Outputs for Atomic SubSystem: '<S194>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* Constant: '<S194>/Constant7' incorporates:
     *  Constant: '<S194>/ke_wheelbase7'
     *  DataTypeConversion: '<S194>/Data Type Conversion1'
     *  Gain: '<S194>/Gain1'
     */
    rtb_Sum2_i = LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset(rtb_Divide1_f, FALSE, 0.1F * ((f32)
        (*gp_lact_cfg).usg_estimator.lat_acc_filt_freq_10th_hz),
        &localDW->first_order_low_pass_with_cut_off_freq_and_reset_d);

    /* End of Outputs for SubSystem: '<S194>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* BusAssignment: '<S8>/Bus Assignment' */
    *rty_internal_bus_out = *rtu_internal_bus_in;

    /* Switch: '<S194>/Switch1' incorporates:
     *  Constant: '<S194>/ke_wheelbase7'
     */
    if ((*gp_lact_cfg).usg_estimator.lat_acc_filt_freq_10th_hz != 0U)
    {
        rtb_Switch1_e = rtb_Sum2_i;
    }
    else
    {
        rtb_Switch1_e = rtb_Divide1_f;
    }

    /* End of Switch: '<S194>/Switch1' */

    /* Delay: '<S142>/Delay' incorporates:
     *  Constant: '<S142>/ke_ssg'
     */
    if (localDW->icLoad)
    {
        localDW->Delay_DSTATE = (*gp_lact_cfg).lact_understeer_gradient;
    }

    /* Logic: '<S142>/Logical Operator' incorporates:
     *  Constant: '<S142>/ke_wheelbase3'
     *  Constant: '<S185>/Constant'
     *  Constant: '<S187>/Constant'
     *  RelationalOperator: '<S185>/Compare'
     *  RelationalOperator: '<S187>/Compare'
     */
    rtb_reset_estimator = ((rtu_internal_bus_in->control_mode == CASP_LCM_NONE) && ((*gp_lact_cfg).
                            usg_estimator.estimator_mode == 2U));

    /* Outputs for Atomic SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */
    /* Math: '<S195>/Math Function' incorporates:
     *  Constant: '<S142>/ke_wheelbase5'
     *  Constant: '<S195>/Constant'
     *  Constant: '<S195>/TIMESTEP'
     *  DataTypeConversion: '<S142>/Data Type Conversion2'
     *  Gain: '<S142>/Gain2'
     *  Product: '<S195>/Product'
     *
     * About '<S195>/Math Function':
     *  Operator: exp
     */
    MTLI_ExpF32Wrap(&rtb_MathFunction_mw, ((0.01F * ((f32)(*gp_lact_cfg).usg_estimator.usg_filt_freq_100th_hz)) * 0.02F)
                    * -6.28318548F);

    /* Outputs for Atomic SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* Delay: '<S203>/Delay' incorporates:
     *  Constant: '<S142>/ke_ssg3'
     *  RelationalOperator: '<S203>/Relational Operator'
     *  UnitDelay: '<S203>/Unit Delay'
     */
    localDW->icLoad_o = ((((si32)(rtb_reset_estimator ? 1 : 0)) > ((si32)(localDW->UnitDelay_DSTATE ? 1 : 0))) ||
                         (localDW->icLoad_o));
    if (localDW->icLoad_o)
    {
        localDW->Delay_DSTATE_i = (*gp_lact_cfg).lact_understeer_gradient;
    }

    /* End of Outputs for SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* End of Outputs for SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */

    /* Switch: '<S196>/Switch2' incorporates:
     *  Constant: '<S196>/Constant'
     *  Constant: '<S196>/ke_wheelbase3'
     *  Gain: '<S196>/Gain3'
     *  RelationalOperator: '<S196>/Relational Operator2'
     */
    if ((*gp_lact_cfg).usg_estimator.max_dtorq_10th_Nm != 0U)
    {
        tmp_0 = (rtb_is_hands_on_for_pos_limit_tmp < (100.0F * ((f32)(*gp_lact_cfg).usg_estimator.max_dtorq_10th_Nm)));
    }
    else
    {
        tmp_0 = TRUE;
    }

    /* Switch: '<S142>/Switch2' incorporates:
     *  Abs: '<S196>/Abs2'
     *  Abs: '<S196>/Abs3'
     *  Constant: '<S196>/TIMESTEP'
     *  Constant: '<S196>/TIMESTEP1'
     *  Constant: '<S196>/ke_wheelbase1'
     *  Constant: '<S196>/ke_wheelbase2'
     *  Constant: '<S196>/ke_wheelbase4'
     *  Constant: '<S196>/ke_wheelbase6'
     *  DataTypeConversion: '<S196>/Data Type Conversion'
     *  DataTypeConversion: '<S196>/Data Type Conversion1'
     *  DataTypeConversion: '<S196>/Data Type Conversion2'
     *  Delay: '<S142>/Delay'
     *  Delay: '<S196>/Delay2'
     *  Delay: '<S196>/Delay3'
     *  Gain: '<S196>/Gain1'
     *  Logic: '<S196>/Logical Operator'
     *  Product: '<S196>/Divide4'
     *  Product: '<S196>/Divide5'
     *  RelationalOperator: '<S196>/Relational Operator'
     *  RelationalOperator: '<S196>/Relational Operator1'
     *  RelationalOperator: '<S196>/Relational Operator3'
     *  RelationalOperator: '<S196>/Relational Operator4'
     *  RelationalOperator: '<S196>/Relational Operator5'
     *  Sum: '<S196>/Add1'
     *  Sum: '<S196>/Add3'
     *  Switch: '<S196>/Switch2'
     *  UnitConversion: '<S204>/Unit Conversion'
     *  UnitConversion: '<S205>/Unit Conversion'
     */
    if ((((((rtu_vehicle_data->speed > (0.277777791F * ((f32)(*gp_lact_cfg).usg_estimator.min_vel_kph))) &&
            (ctrl_margin_fac > (0.1F * ((f32)(*gp_lact_cfg).usg_estimator.min_lat_acc_dmpss)))) && tmp_0) &&
            (rtu_internal_bus_in->torque_ratio > (*gp_lact_cfg).usg_estimator.min_steer_ctrl_fac_perc)) && (MTLI_AbsF32
            ((rtb_Switch1_kt - localDW->Delay2_DSTATE_l) / 0.02F) < (0.1F * ((f32)(*gp_lact_cfg).
            usg_estimator.max_jerk_dmpsss)))) && (MTLI_AbsF32((rtb_Switch1_e - localDW->Delay3_DSTATE) / 0.02F) < ((f32)
            (*gp_lact_cfg).usg_estimator.max_jerk_dmpsss)))
    {
        /* Switch: '<S189>/Switch2' incorporates:
         *  RelationalOperator: '<S189>/LowerRelop1'
         *  RelationalOperator: '<S189>/UpperRelop'
         *  Switch: '<S189>/Switch'
         */
        if (rtb_Divide3 > rtb_Product_ej)
        {
            ctrl_margin_fac = rtb_Product_ej;
        }
        else if (rtb_Divide3 < rtb_Product1)
        {
            /* Switch: '<S189>/Switch' */
            ctrl_margin_fac = rtb_Product1;
        }
        else
        {
            ctrl_margin_fac = rtb_Divide3;
        }

        /* End of Switch: '<S189>/Switch2' */
    }
    else
    {
        ctrl_margin_fac = localDW->Delay_DSTATE;
    }

    /* Outputs for Atomic SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */
    /* Outputs for Atomic SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* Sum: '<S203>/Sum2' incorporates:
     *  Delay: '<S203>/Delay'
     *  Fcn: '<S203>/Fcn'
     *  Product: '<S203>/Product'
     *  Product: '<S203>/Product1'
     *  Switch: '<S142>/Switch2'
     */
    rtb_Sum2_p = (ctrl_margin_fac * (1.0F - rtb_MathFunction_mw)) + (rtb_MathFunction_mw * localDW->Delay_DSTATE_i);

    /* Update for UnitDelay: '<S203>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rtb_reset_estimator;

    /* Update for Delay: '<S203>/Delay' */
    localDW->icLoad_o = FALSE;
    localDW->Delay_DSTATE_i = rtb_Sum2_p;

    /* End of Outputs for SubSystem: '<S195>/first_order_IIR_filter_w_reset' */
    /* End of Outputs for SubSystem: '<S142>/first_order_low_pass_with_cut_off_freq_and_reset1' */

    /* Switch: '<S142>/Switch1' incorporates:
     *  Constant: '<S142>/ke_ssg1'
     *  Constant: '<S142>/ke_wheelbase3'
     */
    if ((*gp_lact_cfg).usg_estimator.estimator_mode != 0U)
    {
        rtb_Switch1_ge = rtb_Sum2_p;
    }
    else
    {
        rtb_Switch1_ge = (*gp_lact_cfg).lact_understeer_gradient;
    }

    /* End of Switch: '<S142>/Switch1' */

    /* Switch: '<S138>/Switch' incorporates:
     *  Constant: '<S138>/Constant1'
     */
    if ((*gp_lact_cfg).use_lah_curv_for_curve_detection > 0U)
    {
        ctrl_margin_fac = rtu_internal_bus_in->lah_curvature;
    }
    else
    {
        ctrl_margin_fac = rtu_internal_bus_in->curvature;
    }

    /* Abs: '<S138>/Abs' incorporates:
     *  Switch: '<S138>/Switch'
     */
    rtb_Abs_c = MTLI_AbsF32(ctrl_margin_fac);

    /* PreLookup: '<S139>/Prelookup' incorporates:
     *  Constant: '<S139>/Constant'
     *  UnitConversion: '<S139>/Unit Conversion'
     */
    /* Unit Conversion - from: m/s^2 to: cm/s^2
       Expression: output = (100*input) + (0) */
    /* Unit Conversion - from: m/s to: km/h
       Expression: output = (3.6*input) + (0) */
    rtb_prelookup_speed_index = plook_u32fu16f_bincpa(3.6F * rtu_vehicle_data->speed, LACT_SPEED_BP_KPH, 9U,
        &rtb_is_hands_on_for_pos_limit_tmp, &localDW->Prelookup_DWORK1);

    /* MATLAB Function: '<S8>/dynamic_ramp_up_rate' incorporates:
     *  Constant: '<S8>/core_params3'
     *  Constant: '<S8>/ke_wheelbase1'
     *  UnitConversion: '<S136>/Unit Conversion'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    /* ramp_up_rate = single(0); */
    /* MATLAB Function 'pre_processing/dynamic_ramp_up_rate': '<S140>:1' */
    /* '<S140>:1:4' ramp_up_rate = determineDynRampUpRate(pos_err, pos_err_rate, cap_ang_err, lane_width,veh_width, veh_vel, curv,  cfg); */
    /* u16 default_up_rate_limit_100th_ps = 0 [0 3000] --> 'Default up rate limit of steering ratio factor. If set to Zero ramp up function is deactivated' [replace existing config: lact_cfg.torq_ratio_up_limiter_10th_ps] */
    /* u16 min_up_rate_limit_100th_ps = 30 [0 3000] --> 'Mimimum up rate limit' */
    /* u8 default_delta_1s_lah_pos_cm = 30 [0 250] -> Delta lookahead postion above default up rate limit is used (zero deactivates the advanced dynamic ramp up adaption) */
    /* u8 min_delta_1s_lah_pos_cm = 1 [0 250] -> Delta lookahead position below the minimum up rate limit can be used */
    /* u8 ctrl_margin_for_min_up_limiter_perc = 50 [0 100] -> Control margin threshold where the minimum up rate Limit is used */
    /* u8 max_lat_acc_thres_dmpss = 10 [0 30] -> Lateral acceleration above Default up rate Limit is used  */
    /* u8 min_lat_acc_thres_dmpss = 2 [0 30] -> Lateral acceleration below Minimum up rate Limit can be used */
    /* 'determineDynRampUpRate:11' if ((cfg.default_up_rate_limit_100th_ps > 0) && (cfg.default_delta_1s_lah_pos_cm > cfg.min_delta_1s_lah_pos_cm)) */
    if (((*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps > 0U) &&
            ((*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_delta_1s_lah_pos_cm > (*gp_lact_cfg).
             driver_torque_ratio.adv_ramp_up_freeze_cfg.min_delta_1s_lah_pos_cm))
    {
        /* determine lateral acceleration based rate factor limit */
        /* 'determineDynRampUpRate:14' if (cfg.max_lat_acc_thres_dmpss > cfg.min_lat_acc_thres_dmpss) */
        if ((*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.max_lat_acc_thres_dmpss > (*gp_lact_cfg).
                driver_torque_ratio.adv_ramp_up_freeze_cfg.min_lat_acc_thres_dmpss)
        {
            /* 'determineDynRampUpRate:16' lat_acc = single(vel*vel*abs(curv)); */
            lat_acc = (rtu_vehicle_data->speed * rtu_vehicle_data->speed) * MTLI_AbsF32
                (rtu_internal_bus_in->lah_curvature);

            /* 'determineDynRampUpRate:17' if lat_acc > single(cfg.max_lat_acc_thres_dmpss)*single(0.1) */
            if (lat_acc > (((f32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.max_lat_acc_thres_dmpss) *
                           0.1F))
            {
                /* 'determineDynRampUpRate:18' lat_fac = single(1); */
                lat_acc = 1.0F;
            }
            else
            {
                tmp_1 = ((f32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_lat_acc_thres_dmpss) * 0.1F;
                if (lat_acc < tmp_1)
                {
                    /* 'determineDynRampUpRate:19' elseif lat_acc < single(cfg.min_lat_acc_thres_dmpss)*single(0.1) */
                    /* 'determineDynRampUpRate:20' lat_fac = single(0); */
                    lat_acc = 0.0F;
                }
                else
                {
                    /* 'determineDynRampUpRate:21' else */
                    /* 'determineDynRampUpRate:22' lat_fac = (lat_acc - single(cfg.min_lat_acc_thres_dmpss)*single(0.1)) / (single(cfg.max_lat_acc_thres_dmpss - cfg.min_lat_acc_thres_dmpss)*single(0.1)); */
                    qY = ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.max_lat_acc_thres_dmpss) -
                        /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/ /*MW:OvSatOk*/
                        ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_lat_acc_thres_dmpss);
                    if (qY > ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.max_lat_acc_thres_dmpss))
                    {
                        qY = 0U;
                    }

                    lat_acc = (lat_acc - tmp_1) / (((f32)qY) * 0.1F);
                }
            }
        }
        else
        {
            /* 'determineDynRampUpRate:24' else */
            /* 'determineDynRampUpRate:25' lat_fac = single(1); */
            lat_acc = 1.0F;
        }

        /* determine control margin based rate factor limit */
        /* 'determineDynRampUpRate:29' dist_to_border = single((lane_width - veh_width))*single(0.5); */
        /* 'determineDynRampUpRate:30' ctrl_margin_fac = single(abs(pos_err)/dist_to_border); */
        ctrl_margin_fac = MTLI_AbsF32(rtu_internal_bus_in->err_pos) / ((rtu_internal_bus_in->lane_width - (0.01F * ((f32)
            (*gp_lact_var_config).veh_dimensions.vehicle_width_cm))) * 0.5F);

        /* 'determineDynRampUpRate:31' if ctrl_margin_fac > single(cfg.ctrl_margin_for_min_up_limiter_perc)*single(0.01) */
        tmp_1 = ((f32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.ctrl_margin_for_min_up_limiter_perc) *
            0.01F;
        if (ctrl_margin_fac > tmp_1)
        {
            /* 'determineDynRampUpRate:32' cm_fac = single(0); */
            ctrl_margin_fac = 0.0F;
        }
        else
        {
            /* 'determineDynRampUpRate:33' else */
            /* 'determineDynRampUpRate:34' cm_fac = (single(cfg.ctrl_margin_for_min_up_limiter_perc)*single(0.01) - ctrl_margin_fac) / (single(cfg.ctrl_margin_for_min_up_limiter_perc)*single(0.01)); */
            ctrl_margin_fac = (tmp_1 - ctrl_margin_fac) / tmp_1;
        }

        /* determine delta pos based rate factor limit */
        /* 'determineDynRampUpRate:38' norm_cap_ang_err = single(cap_ang_err*sign(pos_err)); */
        /* 'determineDynRampUpRate:39' delta_pos_in_1sec = max(single(pos_err_rate*sign(pos_err)), single(vel*sin(norm_cap_ang_err))); */
        if (rtu_internal_bus_in->err_pos < 0.0F)
        {
            delta_pos_in_1sec = -1.0F;
        }
        else
        {
            delta_pos_in_1sec = (f32)((rtu_internal_bus_in->err_pos > 0.0F) ? ((si32)1) : ((si32)0));
        }

        delta_pos_in_1sec = MTLI_MaxF32(rtb_Divide_n * delta_pos_in_1sec, rtu_vehicle_data->speed * MTLI_SinF32Rad
            (rtu_internal_bus_in->err_cap * delta_pos_in_1sec));

        /* 'determineDynRampUpRate:40' if delta_pos_in_1sec > single(cfg.default_delta_1s_lah_pos_cm)*single(0.01) */
        if (delta_pos_in_1sec > (((f32)(*gp_lact_cfg).
                                  driver_torque_ratio.adv_ramp_up_freeze_cfg.default_delta_1s_lah_pos_cm) * 0.01F))
        {
            /* 'determineDynRampUpRate:41' ratio_fac = single(1); */
            delta_pos_in_1sec = 1.0F;
        }
        else
        {
            tmp_1 = ((f32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_delta_1s_lah_pos_cm) * 0.01F;
            if (delta_pos_in_1sec < tmp_1)
            {
                /* 'determineDynRampUpRate:42' elseif delta_pos_in_1sec < single(cfg.min_delta_1s_lah_pos_cm)*single(0.01) */
                /* 'determineDynRampUpRate:43' ratio_fac = single(0); */
                delta_pos_in_1sec = 0.0F;
            }
            else
            {
                /* 'determineDynRampUpRate:44' else */
                /* 'determineDynRampUpRate:45' ratio_fac = (delta_pos_in_1sec - single(cfg.min_delta_1s_lah_pos_cm)*single(0.01)) / (single(cfg.default_delta_1s_lah_pos_cm - cfg.min_delta_1s_lah_pos_cm)*single(0.01)); */
                qY = ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_delta_1s_lah_pos_cm) -
                    /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/ /*MW:OvSatOk*/
                    ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_delta_1s_lah_pos_cm);
                if (qY > ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_delta_1s_lah_pos_cm))
                {
                    qY = 0U;
                }

                delta_pos_in_1sec = (delta_pos_in_1sec - tmp_1) / (((f32)qY) * 0.01F);
            }
        }

        /* determine ramp up rate */
        /* 'determineDynRampUpRate:49' limit_fac = single(max(lat_fac,cm_fac)); */
        /* 'determineDynRampUpRate:50' ratio_fac = single(max(limit_fac,ratio_fac)); */
        /* 'determineDynRampUpRate:51' ramp_up_rate = single((ratio_fac*single(cfg.default_up_rate_limit_100th_ps - cfg.min_up_rate_limit_100th_ps) + single(cfg.min_up_rate_limit_100th_ps))*0.01); */
        qY = ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps) -
            /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/ /*MW:OvSatOk*/ ((u32)
            (*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_up_rate_limit_100th_ps);
        if (qY > ((u32)(*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps))
        {
            qY = 0U;
        }

        rtb_ramp_up_rate = ((MTLI_MaxF32(MTLI_MaxF32(lat_acc, ctrl_margin_fac), delta_pos_in_1sec) * ((f32)qY)) + ((f32)
                             (*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.min_up_rate_limit_100th_ps)) *
            0.01F;
    }
    else
    {
        /* 'determineDynRampUpRate:53' else */
        /* 'determineDynRampUpRate:54' ramp_up_rate = single(max(1,cfg.default_up_rate_limit_100th_ps))*single(0.01); */
        if ((*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps >= 1U)
        {
            u0 = (*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps;
        }
        else
        {
            u0 = 1U;
        }

        rtb_ramp_up_rate = ((f32)u0) * 0.01F;
    }

    /* End of MATLAB Function: '<S8>/dynamic_ramp_up_rate' */

    /* BusAssignment: '<S8>/Bus Assignment' */
    /*  single(1.0);% */
    rty_internal_bus_out->err_pos_rate = rtb_Divide_n;

    /* Switch: '<S177>/Switch2' incorporates:
     *  RelationalOperator: '<S177>/LowerRelop1'
     *  RelationalOperator: '<S177>/UpperRelop'
     *  Switch: '<S177>/Switch'
     *  UnaryMinus: '<S165>/Unary Minus4'
     */
    if (rtu_internal_bus_in->err_pos_lah > rtb_applied_pos_err_lim)
    {
        /* BusAssignment: '<S8>/Bus Assignment' */
        rty_internal_bus_out->err_pos_lah = rtb_applied_pos_err_lim;
    }
    else if (rtu_internal_bus_in->err_pos_lah < (-rtb_applied_pos_err_lim))
    {
        /* Switch: '<S177>/Switch' incorporates:
         *  BusAssignment: '<S8>/Bus Assignment'
         *  UnaryMinus: '<S165>/Unary Minus4'
         */
        rty_internal_bus_out->err_pos_lah = -rtb_applied_pos_err_lim;
    }
    else
    {
        /* BusAssignment: '<S8>/Bus Assignment' incorporates:
         *  Switch: '<S177>/Switch'
         */
        rty_internal_bus_out->err_pos_lah = rtu_internal_bus_in->err_pos_lah;
    }

    /* End of Switch: '<S177>/Switch2' */

    /* Switch: '<S178>/Switch2' incorporates:
     *  RelationalOperator: '<S178>/LowerRelop1'
     *  RelationalOperator: '<S178>/UpperRelop'
     *  Switch: '<S178>/Switch'
     *  UnaryMinus: '<S166>/Unary Minus4'
     */
    if (rtu_internal_bus_in->err_pos > rtb_applied_pos_err_lim)
    {
        /* BusAssignment: '<S8>/Bus Assignment' */
        rty_internal_bus_out->err_pos = rtb_applied_pos_err_lim;
    }
    else if (rtu_internal_bus_in->err_pos < (-rtb_applied_pos_err_lim))
    {
        /* Switch: '<S178>/Switch' incorporates:
         *  BusAssignment: '<S8>/Bus Assignment'
         *  UnaryMinus: '<S166>/Unary Minus4'
         */
        rty_internal_bus_out->err_pos = -rtb_applied_pos_err_lim;
    }
    else
    {
        /* BusAssignment: '<S8>/Bus Assignment' incorporates:
         *  Switch: '<S178>/Switch'
         */
        rty_internal_bus_out->err_pos = rtu_internal_bus_in->err_pos;
    }

    /* End of Switch: '<S178>/Switch2' */

    /* Switch: '<S179>/Switch2' incorporates:
     *  RelationalOperator: '<S179>/LowerRelop1'
     *  RelationalOperator: '<S179>/UpperRelop'
     *  Switch: '<S179>/Switch'
     *  UnaryMinus: '<S167>/Unary Minus4'
     */
    if (rtu_internal_bus_in->err_cap > rtb_applied_cap_err_lim)
    {
        /* BusAssignment: '<S8>/Bus Assignment' */
        rty_internal_bus_out->err_cap = rtb_applied_cap_err_lim;
    }
    else if (rtu_internal_bus_in->err_cap < (-rtb_applied_cap_err_lim))
    {
        /* Switch: '<S179>/Switch' incorporates:
         *  BusAssignment: '<S8>/Bus Assignment'
         *  UnaryMinus: '<S167>/Unary Minus4'
         */
        rty_internal_bus_out->err_cap = -rtb_applied_cap_err_lim;
    }
    else
    {
        /* BusAssignment: '<S8>/Bus Assignment' incorporates:
         *  Switch: '<S179>/Switch'
         */
        rty_internal_bus_out->err_cap = rtu_internal_bus_in->err_cap;
    }

    /* End of Switch: '<S179>/Switch2' */

    /* BusAssignment: '<S8>/Bus Assignment' */
    rty_internal_bus_out->applied_pos_err_lim = rtb_applied_pos_err_lim;
    rty_internal_bus_out->applied_cap_err_lim = rtb_applied_cap_err_lim;

    /* Switch: '<S135>/Switch' */
    if (rtb_llc_lka_active)
    {
        /* Switch: '<S145>/Switch' incorporates:
         *  Constant: '<S145>/ke_wheelbase2'
         */
        if ((*gp_lact_cfg).torq_ratio_up_limiter_10th_ps != 0U)
        {
            ctrl_margin_fac = rtb_DifferenceInputs2_n;
        }
        else
        {
            ctrl_margin_fac = rtb_Switch2_ct;
        }

        /* End of Switch: '<S145>/Switch' */
    }
    else
    {
        ctrl_margin_fac = rtu_internal_bus_in->lah_curvature;
    }

    /* Switch: '<S142>/Switch4' incorporates:
     *  Constant: '<S142>/ke_ssg2'
     *  Constant: '<S142>/ke_wheelbase3'
     *  Constant: '<S186>/Constant'
     *  Constant: '<S188>/Constant'
     *  Gain: '<S190>/Gain3'
     *  RelationalOperator: '<S186>/Compare'
     *  RelationalOperator: '<S188>/Compare'
     *  Sum: '<S190>/Add2'
     *  Switch: '<S142>/Switch3'
     */
    if ((*gp_lact_cfg).usg_estimator.estimator_mode == 4U)
    {
        delta_pos_in_1sec = 0.5F * (rtb_Switch1_ge + (*gp_lact_cfg).lact_understeer_gradient);
    }
    else if ((*gp_lact_cfg).usg_estimator.estimator_mode == 3U)
    {
        /* Switch: '<S142>/Switch3' */
        delta_pos_in_1sec = rtb_Switch1_ge;
    }
    else
    {
        delta_pos_in_1sec = (*gp_lact_cfg).lact_understeer_gradient;
    }

    /* Math: '<S135>/Math Function' incorporates:
     *  Math: '<S138>/Math Function'
     */
    lat_acc = rtu_vehicle_data->speed * rtu_vehicle_data->speed;

    /* BusAssignment: '<S8>/Bus Assignment' incorporates:
     *  Constant: '<S135>/ke_ssg1'
     *  Constant: '<S135>/ke_wheelbase'
     *  DataTypeConversion: '<S144>/Data Type Conversion5'
     *  Math: '<S135>/Math Function'
     *  Product: '<S135>/Divide'
     *  Product: '<S135>/Product2'
     *  Product: '<S135>/Product3'
     *  Sum: '<S135>/Add'
     *  Switch: '<S135>/Switch'
     *  Switch: '<S142>/Switch4'
     *  UnitConversion: '<S144>/Unit Conversion1'
     */
    rty_internal_bus_out->open_loop_wheel_angle = ctrl_margin_fac * ((0.01F * ((f32)(*gp_lact_var_config).
        veh_dimensions.wheel_base_cm)) + (lat_acc * (delta_pos_in_1sec / LACT_GRAV_ACC_MPS2)));

    /* DataTypeConversion: '<S138>/Data Type Conversion1' incorporates:
     *  Product: '<S138>/Multiply'
     *  UnitConversion: '<S138>/Unit Conversion2'
     */
    ctrl_margin_fac = 100.0F * (rtb_Abs_c * lat_acc);
    if (ctrl_margin_fac < 65536.0F)
    {
        if (ctrl_margin_fac >= 0.0F)
        {
            u0 = (u16)ctrl_margin_fac;
        }
        else
        {
            u0 = 0U;
        }
    }
    else
    {
        u0 = U16_MAX;
    }

    /* BusAssignment: '<S8>/Bus Assignment' incorporates:
     *  Constant: '<S138>/Constant'
     *  Constant: '<S138>/Constant2'
     *  Constant: '<S138>/Constant3'
     *  Constant: '<S138>/Constant4'
     *  Constant: '<S8>/Constant'
     *  Constant: '<S8>/Constant1'
     *  Constant: '<S8>/Constant2'
     *  Constant: '<S8>/Constant3'
     *  DataTypeConversion: '<S138>/Data Type Conversion'
     *  DataTypeConversion: '<S138>/Data Type Conversion1'
     *  Logic: '<S138>/Logical Operator'
     *  Logic: '<S138>/Logical Operator1'
     *  Logic: '<S138>/Logical Operator2'
     *  PreLookup: '<S139>/Prelookup'
     *  Product: '<S138>/Divide'
     *  RelationalOperator: '<S138>/Relational Operator'
     *  RelationalOperator: '<S138>/Relational Operator1'
     */
    rty_internal_bus_out->is_curve = (((rtb_Abs_c > (1.0F / ((f32)(*gp_lact_cfg).curve_detect_radius_m))) || (u0 >
        (*gp_lact_cfg).curve_detect_lat_acc_cmps)) && ((*gp_lact_cfg).use_only_lc_int == 0U));
    rty_internal_bus_out->speed_pre_lookup.index = rtb_prelookup_speed_index;
    rty_internal_bus_out->speed_pre_lookup.fraction = rtb_is_hands_on_for_pos_limit_tmp;
    rty_internal_bus_out->lat_acc_limit = 5.0F;
    rty_internal_bus_out->ffwd_acc_limit = 5.0F;
    rty_internal_bus_out->ffwd_jerk_limit = 5.0F;
    rty_internal_bus_out->cap_jerk_limit = 5.0F;
    rty_internal_bus_out->dyn_est_understeer_grad = rtb_Switch1_ge;
    rty_internal_bus_out->lcs_ratio_ramp_up_rate = rtb_ramp_up_rate;

    /* Update for Delay: '<S137>/Delay1' */
    localDW->Delay1_DSTATE = rtb_Sum2_ee;

    /* Update for Delay: '<S141>/Delay2' */
    localDW->Delay2_DSTATE = rtb_pos_err_limit;

    /* Update for Delay: '<S171>/Delay' */
    localDW->Delay_DSTATE_b = rtb_is_hands_on_logic_limit_active;

    /* Update for Delay: '<S141>/Delay1' */
    localDW->Delay1_DSTATE_a = rtb_cap_err_limit;

    /* Update for Delay: '<S160>/Delay' */
    localDW->Delay_DSTATE_j = rtb_is_hands_on_logic_limit_active_n;

    /* Update for Delay: '<S196>/Delay2' */
    localDW->Delay2_DSTATE_l = rtb_Switch1_kt;

    /* Update for Delay: '<S196>/Delay3' */
    localDW->Delay3_DSTATE = rtb_Switch1_e;

    /* Update for Delay: '<S142>/Delay' */
    localDW->icLoad = FALSE;
    localDW->Delay_DSTATE = rtb_Sum2_p;
}

/*
 * Output and update for atomic system:
 *    '<S207>/wa_rad_2_swa_100th_deg'
 *    '<S207>/wa_rad_2_swa_100th_deg1'
 *    '<S207>/wa_rad_2_swa_100th_deg10'
 *    '<S207>/wa_rad_2_swa_100th_deg11'
 *    '<S207>/wa_rad_2_swa_100th_deg12'
 *    '<S207>/wa_rad_2_swa_100th_deg13'
 *    '<S207>/wa_rad_2_swa_100th_deg14'
 *    '<S207>/wa_rad_2_swa_100th_deg15'
 *    '<S207>/wa_rad_2_swa_100th_deg2'
 *    '<S207>/wa_rad_2_swa_100th_deg8'
 *    ...
 */
si16 LACT_Model_wa_rad_2_swa_100th_deg(f32 rtu_In, u8 rtp_steer_ratio_10th)
{
    si16 rty_Out_0;
    f32 tmp;

    /* DataTypeConversion: '<S219>/Data Type Conversion1' incorporates:
     *  Constant: '<S219>/Constant1'
     *  Constant: '<S219>/Constant2'
     *  DataTypeConversion: '<S219>/Data Type Conversion'
     *  Product: '<S219>/Product'
     *  UnitConversion: '<S219>/Unit Conversion1'
     */
    /* Unit Conversion - from: rad to: deg
       Expression: output = (57.2958*input) + (0) */
    tmp = floorf(((57.2957802F * rtu_In) * ((f32)rtp_steer_ratio_10th)) * 10.0F);
    if (tmp < 32768.0F)
    {
        if (tmp >= -32768.0F)
        {
            rty_Out_0 = (si16)tmp;
        }
        else
        {
            rty_Out_0 = SI16_MIN;
        }
    }
    else
    {
        rty_Out_0 = SI16_MAX;
    }

    /* End of DataTypeConversion: '<S219>/Data Type Conversion1' */
    return rty_Out_0;
}

/* System initialize for enable system: '<Root>/Controller' */
void LACT_Model_Controller_Init(void)
{
    /* SystemInitialize for Atomic SubSystem: '<S1>/pre_processing' */
    LACT_Model_pre_processing_Init(&LACT_Model_DW.pre_processing);

    /* End of SystemInitialize for SubSystem: '<S1>/pre_processing' */

    /* SystemInitialize for Atomic SubSystem: '<S1>/feedback_controller' */
    LACT_Model_feedback_controller_Init();

    /* End of SystemInitialize for SubSystem: '<S1>/feedback_controller' */

    /* SystemInitialize for ModelReference: '<S1>/LACT_out' */
    LACT_out_Init();

    /* SystemInitialize for Atomic SubSystem: '<S11>/rate_limiter_with_reset' */
    LACT_Model_rate_limiter_with_reset_Init(&LACT_Model_DW.rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S11>/rate_limiter_with_reset' */
}

/* Disable for enable system: '<Root>/Controller' */
void LACT_Model_Controller_Disable(void)
{
    /* Disable for Atomic SubSystem: '<S1>/pre_control' */
    LACT_Model_pre_control_Disable();

    /* End of Disable for SubSystem: '<S1>/pre_control' */

    /* Disable for Atomic SubSystem: '<S1>/feedback_controller' */
    LACT_Model_feedback_controller_Disable();

    /* End of Disable for SubSystem: '<S1>/feedback_controller' */

    /* Disable for ModelReference: '<S1>/LACT_out' */
    LACT_out_Disable();

    /* Disable for ModelReference: '<S1>/LACT_out' incorporates:
     *  Outport: '<S1>/torque_request'
     */
    LACT_Model_DW.torque_request = 0.0F;

    /* Disable for Switch: '<S5>/Switch' incorporates:
     *  Outport: '<S1>/cmd_fw_angle'
     */
    LACT_Model_DW.Switch = 0.0F;

    /* Disable for ModelReference: '<S1>/LACT_out' incorporates:
     *  Outport: '<S1>/steering_control_factor'
     */
    LACT_Model_DW.steering_control_factor = 0U;

    /* Disable for Product: '<S10>/Divide1' incorporates:
     *  Outport: '<S1>/cmd_fw_curvature'
     */
    LACT_Model_DW.Divide1 = 0.0F;
    LACT_Model_DW.Controller_MODE = FALSE;
}

/* Output and update for enable system: '<Root>/Controller' */
void LACT_Model_Controller(void)
{
    f32 rtb_DifferenceInputs2;
    f32 rtb_MinMax;
    f32 rtb_wheel_angle_vel_limit;
    f32 rtb_wheel_angle_vel_limit_tmp;
    f32 rtb_wheel_angle_vel_limit_tmp_0;
    bool_T rtb_Compare;

    /* Outputs for Enabled SubSystem: '<Root>/Controller' incorporates:
     *  EnablePort: '<S1>/Enable'
     *
     * Block requirements for '<Root>/Controller':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_123
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_124
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_122
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_559
     */
    if (LACT_Model_DW.valid)
    {
        LACT_Model_DW.Controller_MODE = TRUE;

        /* Outputs for Atomic SubSystem: '<S1>/pre_processing' */
        LACT_Model_pre_processing(&LACT_Model_DW.internal_bus, &LACT_Model_DW.vehicle_data,
            &LACT_Model_DW.internal_bus_i, &LACT_Model_DW.pre_processing);

        /* End of Outputs for SubSystem: '<S1>/pre_processing' */

        /* Outputs for Atomic SubSystem: '<S1>/pre_control' */
        LACT_Model_pre_control();

        /* End of Outputs for SubSystem: '<S1>/pre_control' */

        /* Outputs for Atomic SubSystem: '<S1>/feedback_controller' */
        LACT_Model_feedback_controller();

        /* End of Outputs for SubSystem: '<S1>/feedback_controller' */

        /* ModelReference: '<S1>/LACT_out' */
        LACT_out(&LACT_Model_DW.internal_bus_i, &LACT_Model_DW.vehicle_data, LACT_Model_DW.pre_control,
                 LACT_Model_DW.control_torque, &LACT_Model_DW.torque_request, &LACT_Model_DW.steering_control_factor);

        /* Outputs for Atomic SubSystem: '<S1>/write_debug' */
#if LACT_DEBUG_EMB == 1

        /* Outputs for Atomic SubSystem: '<S9>/debug_on' */
        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg' */
        /* DataStoreWrite: '<S207>/Data Store Write1' */
        (*gp_lact_dbg_data).lact_swa_open_loop_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.internal_bus_i.open_loop_wheel_angle, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg1' */
        /* Unit Conversion - from: m to: cm
           Expression: output = (100*input) + (0) */
        /* Unit Conversion - from: rad to: mrad
           Expression: output = (1000*input) + (0) */
        (*gp_lact_dbg_data).lact_swa_cmd_out_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg(LACT_Model_DW.cmd_fw_angle, (*
            gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg1' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg8' */
        /* Unit Conversion - from: N*m to: mN*m
           Expression: output = (1000*input) + (0) */
        (*gp_lact_dbg_data).lc_swa_pos_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_wa_pos_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg8' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg9' */
        (*gp_lact_dbg_data).lc_swa_cap_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_wa_cap_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg9' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg10' */
        (*gp_lact_dbg_data).lc_swa_intcurv_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_wa_intcurv_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg10' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg11' */
        (*gp_lact_dbg_data).lc_swa_ffwd_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_wa_ffwd_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg11' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg12' */
        (*gp_lact_dbg_data).lc_swa_yawrate_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_wa_yawrate_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg12' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg13' */
        (*gp_lact_dbg_data).lc_swa_rbanking_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_debug.lc_swa_rbanking_term_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg13' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg14' */
        (*gp_lact_dbg_data).swa_ay_limit_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_filter_debug.wa_ay_limit_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg14' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg2' */
        (*gp_lact_dbg_data).swa_unfilt_cmd_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.core_filter_debug.wa_unfilt_cmd_rad, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg2' */

        /* Outputs for Atomic SubSystem: '<S207>/wa_rad_2_swa_100th_deg15' */
        /* Unit Conversion - from: N*m to: mN*m
           Expression: output = (1000*input) + (0) */
        (*gp_lact_dbg_data).lact_swa_intstraight_term_100th_deg = LACT_Model_wa_rad_2_swa_100th_deg
            (LACT_Model_DW.integral_wheel_angle_p, (*gp_lact_var_config).veh_wheels.steer_ratio_10th);

        /* End of Outputs for SubSystem: '<S207>/wa_rad_2_swa_100th_deg15' */

        /* DataTypeConversion: '<S207>/Data Type Conversion5' incorporates:
         *  Gain: '<S207>/Gain'
         */
        rtb_wheel_angle_vel_limit_tmp = 1000.0F * LACT_Model_DW.internal_bus_i.dyn_est_understeer_grad;
        if (rtb_wheel_angle_vel_limit_tmp < 65536.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= 0.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).dyn_understeer_gradient_1000th = (u16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).dyn_understeer_gradient_1000th = 0U;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).dyn_understeer_gradient_1000th = U16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion5' */

        /* DataTypeConversion: '<S207>/Data Type Conversion11' incorporates:
         *  UnitConversion: '<S217>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = 100.0F * LACT_Model_DW.internal_bus_i.applied_pos_err_lim;
        if (rtb_wheel_angle_vel_limit_tmp < 256.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= 0.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).applied_pos_err_limit_cm = (u8)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).applied_pos_err_limit_cm = 0U;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).applied_pos_err_limit_cm = U8_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion11' */

        /* DataTypeConversion: '<S207>/Data Type Conversion12' incorporates:
         *  UnitConversion: '<S218>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = 1000.0F * LACT_Model_DW.internal_bus_i.applied_cap_err_lim;
        if (rtb_wheel_angle_vel_limit_tmp < 256.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= 0.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).applied_cap_err_limit_mrad = (u8)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).applied_cap_err_limit_mrad = 0U;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).applied_cap_err_limit_mrad = U8_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion12' */

        /* DataTypeConversion: '<S207>/Data Type Conversion13' incorporates:
         *  Gain: '<S207>/Gain1'
         */
        rtb_wheel_angle_vel_limit_tmp = 100.0F * LACT_Model_DW.internal_bus_i.lcs_ratio_ramp_up_rate;
        if (rtb_wheel_angle_vel_limit_tmp < 65536.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= 0.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lcs_ratio_up_rate_limit_100th_ps = (u16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lcs_ratio_up_rate_limit_100th_ps = 0U;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).lcs_ratio_up_rate_limit_100th_ps = U16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion13' */

        /* DataTypeConversion: '<S207>/Data Type Conversion2' incorporates:
         *  UnitConversion: '<S208>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.pre_control);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_precontrol_torque_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_precontrol_torque_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).lact_precontrol_torque_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion2' */

        /* DataTypeConversion: '<S207>/Data Type Conversion3' incorporates:
         *  UnitConversion: '<S210>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.control_torque);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_control_torque_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_control_torque_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).lact_control_torque_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion3' */

        /* DataTypeConversion: '<S207>/Data Type Conversion4' incorporates:
         *  UnitConversion: '<S211>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.torque_request);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_torque_request_out_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).lact_torque_request_out_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).lact_torque_request_out_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion4' */

        /* DataTypeConversion: '<S207>/Data Type Conversion7' incorporates:
         *  UnitConversion: '<S212>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_ffwd_d_term_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_ffwd_d_term_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_ffwd_d_term_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_ffwd_d_term_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion7' */

        /* DataTypeConversion: '<S207>/Data Type Conversion6' incorporates:
         *  UnitConversion: '<S213>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_ffwd_p_term_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_ffwd_p_term_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_ffwd_p_term_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_ffwd_p_term_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion6' */

        /* DataTypeConversion: '<S207>/Data Type Conversion8' incorporates:
         *  UnitConversion: '<S214>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_p_term_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_p_term_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_p_term_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_p_term_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion8' */

        /* DataTypeConversion: '<S207>/Data Type Conversion9' incorporates:
         *  UnitConversion: '<S215>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_d_term_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_d_term_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_d_term_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_d_term_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion9' */

        /* DataTypeConversion: '<S207>/Data Type Conversion1' incorporates:
         *  UnitConversion: '<S209>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_i_term_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_i_term_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_i_term_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_i_term_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion1' */

        /* DataTypeConversion: '<S207>/Data Type Conversion10' incorporates:
         *  UnitConversion: '<S216>/Unit Conversion'
         */
        rtb_wheel_angle_vel_limit_tmp = floorf(1000.0F * LACT_Model_DW.llc_debug.llc_control_torque_raw_nm);
        if (rtb_wheel_angle_vel_limit_tmp < 32768.0F)
        {
            if (rtb_wheel_angle_vel_limit_tmp >= -32768.0F)
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_control_torque_raw_mnm = (si16)rtb_wheel_angle_vel_limit_tmp;
            }
            else
            {
                /* DataStoreWrite: '<S207>/Data Store Write1' */
                (*gp_lact_dbg_data).llc_control_torque_raw_mnm = SI16_MIN;
            }
        }
        else
        {
            /* DataStoreWrite: '<S207>/Data Store Write1' */
            (*gp_lact_dbg_data).llc_control_torque_raw_mnm = SI16_MAX;
        }

        /* End of DataTypeConversion: '<S207>/Data Type Conversion10' */
        /* End of Outputs for SubSystem: '<S9>/debug_on' */
#endif

        /* End of Outputs for SubSystem: '<S1>/write_debug' */

        /* MinMax: '<S13>/MinMax' incorporates:
         *  Constant: '<S13>/Constant1'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        rtb_MinMax = MTLI_MaxF32(LACT_Model_DW.vehicle_data.speed, 0.1F);

        /* Product: '<S13>/Divide2' incorporates:
         *  Constant: '<S13>/ke_ssg'
         *  Constant: '<S13>/ke_ssg1'
         *  Product: '<S10>/Divide'
         */
        rtb_wheel_angle_vel_limit_tmp = (*gp_lact_cfg).lact_understeer_gradient / LACT_GRAV_ACC_MPS2;

        /* UnitConversion: '<S13>/Unit Conversion2' incorporates:
         *  Constant: '<S13>/ke_wheelbase'
         *  UnitConversion: '<S12>/Unit Conversion1'
         */
        rtb_wheel_angle_vel_limit_tmp_0 = 0.01F * ((f32)(*gp_lact_var_config).veh_dimensions.wheel_base_cm);

        /* Product: '<S13>/Divide1' incorporates:
         *  Math: '<S13>/Math Function'
         *  Product: '<S13>/Divide'
         *  Product: '<S13>/Divide2'
         *  Sum: '<S13>/Add1'
         *  UnitConversion: '<S13>/Unit Conversion2'
         */
        rtb_wheel_angle_vel_limit = LACT_Model_ConstB.UnitConversion1 * (rtb_wheel_angle_vel_limit_tmp +
            (rtb_wheel_angle_vel_limit_tmp_0 / (rtb_MinMax * rtb_MinMax)));

        /* Outputs for Atomic SubSystem: '<S11>/rate_limiter_with_reset' */
        /* Constant: '<S11>/Constant5' incorporates:
         *  Constant: '<S11>/Constant3'
         *  SignalConversion generated from: '<S11>/rate_limiter_with_reset'
         *  UnaryMinus: '<S11>/Unary Minus'
         */
        LACT_Model_rate_limiter_with_reset(FALSE, rtb_wheel_angle_vel_limit, LACT_Model_DW.cmd_fw_angle,
            -rtb_wheel_angle_vel_limit, LACT_Model_DW.cmd_fw_angle, 0.02F, &rtb_DifferenceInputs2, &rtb_Compare,
            &LACT_Model_DW.rate_limiter_with_reset);

        /* End of Outputs for SubSystem: '<S11>/rate_limiter_with_reset' */

        /* Switch: '<S5>/Switch' */
        if (LACT_Model_DW.steering_control_factor != 0U)
        {
            /* Switch: '<S5>/Switch' */
            LACT_Model_DW.Switch = rtb_DifferenceInputs2;
        }
        else
        {
            /* Switch: '<S5>/Switch' incorporates:
             *  Constant: '<S5>/Constant'
             */
            LACT_Model_DW.Switch = 0.0F;
        }

        /* End of Switch: '<S5>/Switch' */

        /* Product: '<S10>/Divide1' incorporates:
         *  Math: '<S10>/Math Function'
         *  Product: '<S10>/Product2'
         *  Sum: '<S10>/Add'
         */
        /* Unit Conversion - from: cm to: m
           Expression: output = (0.01*input) + (0) */
        LACT_Model_DW.Divide1 = LACT_Model_DW.Switch / (rtb_wheel_angle_vel_limit_tmp_0 +
            ((LACT_Model_DW.vehicle_data.speed * LACT_Model_DW.vehicle_data.speed) * rtb_wheel_angle_vel_limit_tmp));
    }
    else if (LACT_Model_DW.Controller_MODE)
    {
        LACT_Model_Controller_Disable();
    }
    else
    {
        /* no actions */
    }

    /* End of Outputs for SubSystem: '<Root>/Controller' */
}

/* System initialize for atomic system: '<Root>/convert_host_state' */
void LACT_Model_convert_host_state_Init(void)
{
    /* SystemInitialize for Atomic SubSystem: '<S231>/first_order_low_pass_with_cut_off_freq_and_reset' */
    LACT_Mod_first_order_low_pass_with_cut_off_freq_and_reset_Init
        (&LACT_Model_DW.first_order_low_pass_with_cut_off_freq_and_reset);

    /* End of SystemInitialize for SubSystem: '<S231>/first_order_low_pass_with_cut_off_freq_and_reset' */
}

/* Output and update for atomic system: '<Root>/convert_host_state' */
void LACT_Model_convert_host_state(void)
{
    f32 rtb_Sum2;
    u8 tmp;

    /* Outputs for Atomic SubSystem: '<S231>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* DataTypeConversion: '<S2>/Data Type Conversion2' incorporates:
     *  Constant: '<S231>/ke_wheelbase5'
     *  DataTypeConversion: '<S231>/Data Type Conversion3'
     *  Gain: '<S231>/Gain2'
     *  Inport: '<Root>/host_state'
     *  Inport: '<Root>/lat_status'
     *  RelationalOperator: '<S230>/FixPt Relational Operator'
     *  UnitDelay: '<S230>/Delay Input1'
     *
     * Block description for '<S230>/Delay Input1':
     *
     *  Store in Global RAM
     */
    /* Unit Conversion - from: deg/s to: rad/s
       Expression: output = (0.0174533*input) + (0) */
    /* Unit Conversion - from: mm/s^2 to: m/s^2
       Expression: output = (0.001*input) + (0) */
    /* Unit Conversion - from: deg to: rad
       Expression: output = (0.0174533*input) + (0) */
    rtb_Sum2 = LACT_Model_first_order_low_pass_with_cut_off_freq_and_reset((f32)(*gp_lact_host_state_base).
        steer_wheel_torque_mnm, ((*gp_lact_lat_status).control_mode != LACT_Model_DW.DelayInput1_DSTATE), 0.1F * ((f32)(*
        gp_lact_cfg).driver_torque_ratio.torque_filt_10th_hz),
        &LACT_Model_DW.first_order_low_pass_with_cut_off_freq_and_reset);

    /* End of Outputs for SubSystem: '<S231>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* BusAssignment: '<S2>/Bus Assignment' incorporates:
     *  Constant: '<S2>/Constant'
     *  DataTypeConversion: '<S2>/Data Type Conversion4'
     *  Inport: '<Root>/host_state'
     *  MinMax: '<S2>/MinMax'
     *  UnitConversion: '<S2>/Unit Conversion1'
     *  UnitConversion: '<S2>/Unit Conversion3'
     */
    /* Unit Conversion - from: ds to: ms
       Expression: output = (100*input) + (0) */
    LACT_Model_DW.vehicle_data.speed = MTLI_MaxF32(0.0F, (*gp_lact_host_state_base).velocity_long_mps);
    LACT_Model_DW.vehicle_data.yaw_rate = 0.0174532924F * (*gp_lact_host_state_base).yaw_rate_degps;
    LACT_Model_DW.vehicle_data.lateral_acceleration = 0.001F * ((f32)(*gp_lact_host_state_base).acceleration_lat_mmpss);

    /* MinMax: '<S232>/Min' incorporates:
     *  Constant: '<S232>/Constant'
     */
    if ((*gp_lact_var_config).veh_wheels.steer_ratio_10th >= 1U)
    {
        tmp = (*gp_lact_var_config).veh_wheels.steer_ratio_10th;
    }
    else
    {
        tmp = 1U;
    }

    /* BusAssignment: '<S2>/Bus Assignment' incorporates:
     *  DataTypeConversion: '<S232>/Data Type Conversion1'
     *  DataTypeConversion: '<S232>/Data Type Conversion3'
     *  Inport: '<Root>/host_state'
     *  MinMax: '<S232>/Min'
     *  Product: '<S232>/Divide'
     *  UnitConversion: '<S2>/Unit Conversion4'
     */
    LACT_Model_DW.vehicle_data.wheel_angle = 0.0174532924F * (((f32)(*gp_lact_host_state_base).steer_wheel_angle_ddeg) /
        ((f32)tmp));

    /* MinMax: '<S233>/Min' incorporates:
     *  Constant: '<S233>/Constant'
     */
    if ((*gp_lact_var_config).veh_wheels.steer_ratio_10th >= 1U)
    {
        tmp = (*gp_lact_var_config).veh_wheels.steer_ratio_10th;
    }
    else
    {
        tmp = 1U;
    }

    /* BusAssignment: '<S2>/Bus Assignment' incorporates:
     *  DataTypeConversion: '<S233>/Data Type Conversion1'
     *  DataTypeConversion: '<S233>/Data Type Conversion3'
     *  Inport: '<Root>/host_state'
     *  MinMax: '<S233>/Min'
     *  Product: '<S233>/Divide'
     *  UnitConversion: '<S2>/Unit Conversion5'
     */
    LACT_Model_DW.vehicle_data.wheel_angle_offset = 0.0174532924F * (((f32)(*gp_lact_host_state_base).
        steer_wheel_angle_offset_ddeg) / ((f32)tmp));

    /* Switch: '<S231>/Switch1' incorporates:
     *  Constant: '<S231>/ke_wheelbase5'
     *  Constant: '<S234>/Constant'
     *  RelationalOperator: '<S234>/Compare'
     */
    if ((*gp_lact_cfg).driver_torque_ratio.torque_filt_10th_hz == 0U)
    {
        /* BusAssignment: '<S2>/Bus Assignment' incorporates:
         *  DataTypeConversion: '<S2>/Data Type Conversion2'
         *  Inport: '<Root>/host_state'
         */
        LACT_Model_DW.vehicle_data.steer_wheel_torque_mnm = (f32)(*gp_lact_host_state_base).steer_wheel_torque_mnm;
    }
    else
    {
        /* BusAssignment: '<S2>/Bus Assignment' */
        LACT_Model_DW.vehicle_data.steer_wheel_torque_mnm = rtb_Sum2;
    }

    /* End of Switch: '<S231>/Switch1' */

    /* BusAssignment: '<S2>/Bus Assignment' incorporates:
     *  DataTypeConversion: '<S2>/Data Type Conversion1'
     *  Inport: '<Root>/host_state'
     *  UnitConversion: '<S2>/Unit Conversion2'
     */
    LACT_Model_DW.vehicle_data.hands_off_time_ms = 100.0F * ((f32)(*gp_lact_host_state_base).
        hands_off_time_internal_10th_s);
    LACT_Model_DW.vehicle_data.is_standstill = (*gp_lact_host_state_base).standstill;

    /* SignalConversion generated from: '<S2>/Bus Selector2' incorporates:
     *  Inport: '<Root>/host_state'
     */
    LACT_Model_DW.valid_k = (*gp_lact_host_state_base).valid;

    /* Update for UnitDelay: '<S230>/Delay Input1' incorporates:
     *  Inport: '<Root>/lat_status'
     *
     * Block description for '<S230>/Delay Input1':
     *
     *  Store in Global RAM
     */
    LACT_Model_DW.DelayInput1_DSTATE = (*gp_lact_lat_status).control_mode;
}

/* Output and update for atomic system: '<Root>/convert_lat_status' */
void LACT_Model_convert_lat_status(void)
{
    f32 rtb_LC_Curve;
    f32 rtb_LC_Curve_n;

    /* Switch: '<S237>/Switch1' incorporates:
     *  Constant: '<S237>/Constant2'
     *  Constant: '<S240>/Constant'
     *  Constant: '<S241>/Constant'
     *  Constant: '<S242>/Constant'
     *  DataTypeConversion: '<S237>/Data Type Conversion5'
     *  Inport: '<Root>/lat_status'
     *  Logic: '<S237>/Logical Operator'
     *  Logic: '<S237>/Logical Operator1'
     *  Product: '<S237>/Divide'
     *  RelationalOperator: '<S240>/Compare'
     *  RelationalOperator: '<S241>/Compare'
     *  RelationalOperator: '<S242>/Compare'
     *  Switch: '<S237>/Switch'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    if (((*gp_lact_lat_status).curve_radius_m != 0) && (((*gp_lact_lat_status).curve_radius_m < 32767) &&
            ((*gp_lact_lat_status).curve_radius_m > SI16_MIN)))
    {
        rtb_LC_Curve = 1.0F / ((f32)(*gp_lact_lat_status).curve_radius_m);
    }
    else
    {
        rtb_LC_Curve = 0.0F;
    }

    /* End of Switch: '<S237>/Switch1' */

    /* Switch: '<S238>/Switch1' incorporates:
     *  Constant: '<S238>/Constant2'
     *  Constant: '<S243>/Constant'
     *  Constant: '<S244>/Constant'
     *  Constant: '<S245>/Constant'
     *  DataTypeConversion: '<S238>/Data Type Conversion5'
     *  Inport: '<Root>/lat_status'
     *  Logic: '<S238>/Logical Operator'
     *  Logic: '<S238>/Logical Operator1'
     *  Product: '<S238>/Divide'
     *  RelationalOperator: '<S243>/Compare'
     *  RelationalOperator: '<S244>/Compare'
     *  RelationalOperator: '<S245>/Compare'
     *  Switch: '<S238>/Switch'
     */
    if (((*gp_lact_lat_status).curve_radius_lah_m != 0) && (((*gp_lact_lat_status).curve_radius_lah_m < 32767) &&
            ((*gp_lact_lat_status).curve_radius_lah_m > SI16_MIN)))
    {
        rtb_LC_Curve_n = 1.0F / ((f32)(*gp_lact_lat_status).curve_radius_lah_m);
    }
    else
    {
        rtb_LC_Curve_n = 0.0F;
    }

    /* End of Switch: '<S238>/Switch1' */

    /* BusAssignment: '<S3>/Bus Assignment' incorporates:
     *  DataTypeConversion: '<S3>/Data Type Conversion1'
     *  DataTypeConversion: '<S3>/Data Type Conversion2'
     *  DataTypeConversion: '<S3>/Data Type Conversion3'
     *  DataTypeConversion: '<S3>/Data Type Conversion5'
     *  Gain: '<S3>/MRAD10TH2RAD'
     *  Inport: '<Root>/lat_status'
     *  UnitConversion: '<S3>/Unit Conversion1'
     *  UnitConversion: '<S3>/Unit Conversion3'
     *  UnitConversion: '<S3>/Unit Conversion6'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    /* Unit Conversion - from: mrad to: rad
       Expression: output = (0.001*input) + (0) */
    (void)memset(&LACT_Model_DW.internal_bus, 0, sizeof(LACT_internal_bus_T));
    LACT_Model_DW.internal_bus.err_pos_lah = 0.01F * ((f32)(*gp_lact_lat_status).look_ahead_y_dist_cm);
    LACT_Model_DW.internal_bus.err_pos = 0.01F * ((f32)(*gp_lact_lat_status).dist_to_reference_cm);
    LACT_Model_DW.internal_bus.err_cap = LACT_MRAD10TH2RAD * ((f32)(*gp_lact_lat_status).cap_angle_10th_mrad);
    LACT_Model_DW.internal_bus.curvature = rtb_LC_Curve;
    LACT_Model_DW.internal_bus.lah_curvature = rtb_LC_Curve_n;
    LACT_Model_DW.internal_bus.lane_width = 0.01F * ((f32)(*gp_lact_lat_status).lane_width_cm);
    LACT_Model_DW.internal_bus.control_mode = (*gp_lact_lat_status).control_mode;
    LACT_Model_DW.internal_bus.departure_status = (*gp_lact_lat_status).ego_lane_departure_status;
    LACT_Model_DW.internal_bus.torque_ratio = (*gp_lact_lat_status).control_instruction_factor;

    /* Switch: '<S239>/Switch2' incorporates:
     *  Inport: '<Root>/road_angle'
     */
    if ((*gp_lact_road_angle_estimation).estimated_banking_valid)
    {
        /* BusAssignment: '<S3>/Bus Assignment' incorporates:
         *  DataTypeConversion: '<S239>/Data Type Conversion4'
         *  UnitConversion: '<S239>/Unit Conversion2'
         */
        LACT_Model_DW.internal_bus.road_angle = 0.001F * ((f32)(*gp_lact_road_angle_estimation).estimated_banking_mrad);
    }
    else
    {
        /* BusAssignment: '<S3>/Bus Assignment' incorporates:
         *  Constant: '<S239>/Constant2'
         */
        LACT_Model_DW.internal_bus.road_angle = 0.0F;
    }

    /* End of Switch: '<S239>/Switch2' */

    /* Logic: '<S3>/Logical Operator' incorporates:
     *  Inport: '<Root>/lat_status'
     *  Inport: '<Root>/road_angle'
     */
    LACT_Model_DW.LogicalOperator = (((*gp_lact_lat_status).valid) && ((*gp_lact_road_angle_estimation).valid));

    /* SignalConversion generated from: '<S3>/Bus Selector2' incorporates:
     *  Inport: '<Root>/lat_status'
     */
    LACT_Model_DW.timestamp_us = (*gp_lact_lat_status).timestamp_us;
}

/* System initialize for atomic system: '<Root>/create_output_port' */
void LACT_Model_create_output_port_Init(void)
{
    /* InitializeConditions for Delay: '<S247>/Delay' */
    LACT_Model_DW.Delay_DSTATE_c = 255U;
}

/* Output and update for atomic system: '<Root>/create_output_port' */
void LACT_Model_create_output_port(void)
{
    f32 tmp;
    si16 rtb_DataTypeConversion1_ca;
    u16 rtb_Switch1_eq;

    /* Outputs for Atomic SubSystem: '<S4>/wa_rad_2_swa_100th_deg' */
    /* Unit Conversion - from: N*m to: mN*m
       Expression: output = (1000*input) + (0) */
    rtb_DataTypeConversion1_ca = LACT_Model_wa_rad_2_swa_100th_deg(LACT_Model_DW.Switch, (*gp_lact_var_config).
        veh_wheels.steer_ratio_10th);

    /* End of Outputs for SubSystem: '<S4>/wa_rad_2_swa_100th_deg' */

    /* Switch: '<S247>/Switch1' incorporates:
     *  Constant: '<S247>/Constant6'
     *  Constant: '<S247>/Constant7'
     *  Constant: '<S249>/Constant'
     *  Delay: '<S247>/Delay'
     *  RelationalOperator: '<S249>/Compare'
     *  Sum: '<S247>/Add'
     */
    if (((u16)((si32)(((si32)LACT_Model_DW.Delay_DSTATE_c) + 1))) > 255U)
    {
        rtb_Switch1_eq = 0U;
    }
    else
    {
        rtb_Switch1_eq = (u16)((si32)(((si32)LACT_Model_DW.Delay_DSTATE_c) + 1));
    }

    /* End of Switch: '<S247>/Switch1' */

    /* BusAssignment: '<S4>/Bus Assignment' */
    (*gp_lact_lat_control).timestamp_us = LACT_Model_DW.timestamp_us;

    /* DataTypeConversion: '<S4>/Data Type Conversion2' incorporates:
     *  UnitConversion: '<S246>/Unit Conversion'
     */
    tmp = floorf(1000.0F * LACT_Model_DW.torque_request);
    if (tmp < 32768.0F)
    {
        if (tmp >= -32768.0F)
        {
            /* BusAssignment: '<S4>/Bus Assignment' */
            (*gp_lact_lat_control).lateral_torque_request_mnm = (si16)tmp;
        }
        else
        {
            /* BusAssignment: '<S4>/Bus Assignment' */
            (*gp_lact_lat_control).lateral_torque_request_mnm = SI16_MIN;
        }
    }
    else
    {
        /* BusAssignment: '<S4>/Bus Assignment' */
        (*gp_lact_lat_control).lateral_torque_request_mnm = SI16_MAX;
    }

    /* End of DataTypeConversion: '<S4>/Data Type Conversion2' */

    /* BusAssignment: '<S4>/Bus Assignment' incorporates:
     *  DataTypeConversion: '<S247>/Data Type Conversion'
     */
    (*gp_lact_lat_control).steering_whl_ang_req_100thdeg = rtb_DataTypeConversion1_ca;
    (*gp_lact_lat_control).steering_control_factor = LACT_Model_DW.steering_control_factor;
    (*gp_lact_lat_control).update_count = (u8)rtb_Switch1_eq;
    (*gp_lact_lat_control).curvature_request_pm = LACT_Model_DW.Divide1;
    (*gp_lact_lat_control).valid = LACT_Model_DW.valid;

    /* Update for Delay: '<S247>/Delay' */
    LACT_Model_DW.Delay_DSTATE_c = rtb_Switch1_eq;
}

/* Model step function */
void LACT_Model_step(void)
{
    /* Outputs for Atomic SubSystem: '<Root>/convert_lat_status' */
    LACT_Model_convert_lat_status();

    /* End of Outputs for SubSystem: '<Root>/convert_lat_status' */

    /* Outputs for Atomic SubSystem: '<Root>/convert_host_state' */
    LACT_Model_convert_host_state();

    /* End of Outputs for SubSystem: '<Root>/convert_host_state' */

    /* Logic: '<Root>/Logical Operator' */
    LACT_Model_DW.valid = ((LACT_Model_DW.LogicalOperator) && (LACT_Model_DW.valid_k));

    /* Outputs for Enabled SubSystem: '<Root>/Controller'
     *
     * Block requirements for '<Root>/Controller':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_123
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_124
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_122
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_559
     */
    LACT_Model_Controller();

    /* End of Outputs for SubSystem: '<Root>/Controller' */

    /* Outputs for Atomic SubSystem: '<Root>/create_output_port' */
    LACT_Model_create_output_port();

    /* End of Outputs for SubSystem: '<Root>/create_output_port' */
}

/* Model initialize function */
void LACT_Model_initialize(void)
{
    /* Registration code */

    /* states (dwork) */
    (void) memset((void *)&LACT_Model_DW, 0,
                  sizeof(DW_LACT_Model_T));

    /* Model Initialize function for ModelReference Block: '<S1>/LACT_out' */
    LACT_out_initialize();

    /* Model Initialize function for ModelReference Block: '<S22>/LACT_llc' */
    LACT_llc_initialize(&(LACT_Model_DW.lateral_controller_ess.LACT_llc_InstanceData.rtdw));

    /* Model Initialize function for ModelReference Block: '<S23>/LACT_llc' */
    LACT_llc_initialize(&(LACT_Model_DW.lateral_controller_lcs.LACT_llc_InstanceData.rtdw));

    /* Model Initialize function for ModelReference Block: '<S24>/LACT_llc' */
    LACT_llc_initialize(&(LACT_Model_DW.lateral_controller_lka.LACT_llc_InstanceData.rtdw));

    /* Model Initialize function for ModelReference Block: '<S22>/LACT_Core' */
    LACT_Core_initialize(&(LACT_Model_DW.lateral_controller_ess.LACT_Core_InstanceData.rtdw));

    /* Model Initialize function for ModelReference Block: '<S23>/LACT_Core' */
    LACT_Core_initialize(&(LACT_Model_DW.lateral_controller_lcs.LACT_Core_InstanceData.rtdw));

    /* Model Initialize function for ModelReference Block: '<S24>/LACT_Core' */
    LACT_Core_initialize(&(LACT_Model_DW.lateral_controller_lka.LACT_Core_InstanceData.rtdw));
    LACT_Model_PrevZCX.trigger_nv_save_Trig_ZCE = POS_ZCSIG;

    /* SystemInitialize for Atomic SubSystem: '<Root>/convert_host_state' */
    LACT_Model_convert_host_state_Init();

    /* End of SystemInitialize for SubSystem: '<Root>/convert_host_state' */

    /* SystemInitialize for Enabled SubSystem: '<Root>/Controller'
     *
     * Block requirements for '<Root>/Controller':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_123
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_124
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_122
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_559
     */
    LACT_Model_Controller_Init();

    /* End of SystemInitialize for SubSystem: '<Root>/Controller' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/create_output_port' */
    LACT_Model_create_output_port_Init();

    /* End of SystemInitialize for SubSystem: '<Root>/create_output_port' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
