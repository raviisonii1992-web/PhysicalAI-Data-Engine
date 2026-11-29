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
 *  \file LACT_llc.c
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
#include "LACT_llc.h"
#include "replacement_bool_type.h"
#include "LACT_llc_types.h"
#include "dfloat.h"
#include "sim_lact_cfg.h"
#include "ADSP_mtli.h"
#include "dstdint.h"
#include "intrp1d_u16ffu32fla.h"
#include "LACT_llc_private.h"
#include <string.h>

/* System initialize for atomic system: '<S1>/simple_flip_flop_E' */
void LACT_llc_simple_flip_flop_E_Init(DW_simple_flip_flop_E_LACT_llc_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S8>/Unit Delay' */
    localDW->UnitDelay_DSTATE = FALSE;
}

/* System reset for atomic system: '<S1>/simple_flip_flop_E' */
void LACT_llc_simple_flip_flop_E_Reset(DW_simple_flip_flop_E_LACT_llc_T *localDW)
{
    /* InitializeConditions for UnitDelay: '<S8>/Unit Delay' */
    localDW->UnitDelay_DSTATE = FALSE;
}

/* Output and update for atomic system: '<S1>/simple_flip_flop_E' */
bool_T LACT_llc_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, DW_simple_flip_flop_E_LACT_llc_T *localDW)
{
    bool_T rty_flag_0;

    /* Logic: '<S8>/Logical Operator6' incorporates:
     *  Logic: '<S8>/Logical Operator2'
     *  Logic: '<S8>/Logical Operator3'
     *  UnitDelay: '<S8>/Unit Delay'
     */
    rty_flag_0 = (rtu_E_prior || ((!rtu_R) && (localDW->UnitDelay_DSTATE)));

    /* Update for UnitDelay: '<S8>/Unit Delay' */
    localDW->UnitDelay_DSTATE = rty_flag_0;
    return rty_flag_0;
}

/* System initialize for referenced model: 'LACT_llc' */
void LACT_llc_Init(DW_LACT_llc_f_T *localDW)
{
    /* InitializeConditions for DiscreteIntegrator: '<S13>/Filter1' */
    localDW->Filter1_IC_LOADING = 1U;

    /* InitializeConditions for Backlash: '<S18>/Backlash' */
    localDW->PrevY = 0.0F;

    /* InitializeConditions for DiscreteIntegrator: '<S12>/Filter' */
    localDW->Filter_IC_LOADING = 1U;

    /* InitializeConditions for Delay: '<S15>/Delay' */
    localDW->Delay_DSTATE = 0.0F;

    /* InitializeConditions for Delay: '<S2>/Delay1' */
    localDW->Delay1_DSTATE = 0.0F;

    /* SystemInitialize for Atomic SubSystem: '<S1>/simple_flip_flop_E' */
    LACT_llc_simple_flip_flop_E_Init(&localDW->simple_flip_flop_E);

    /* End of SystemInitialize for SubSystem: '<S1>/simple_flip_flop_E' */
}

/* System reset for referenced model: 'LACT_llc' */
void LACT_llc_Reset(DW_LACT_llc_f_T *localDW)
{
    /* InitializeConditions for DiscreteIntegrator: '<S13>/Filter1' */
    localDW->Filter1_IC_LOADING = 1U;

    /* InitializeConditions for Backlash: '<S18>/Backlash' */
    localDW->PrevY = 0.0F;

    /* InitializeConditions for DiscreteIntegrator: '<S12>/Filter' */
    localDW->Filter_IC_LOADING = 1U;

    /* InitializeConditions for Delay: '<S15>/Delay' */
    localDW->Delay_DSTATE = 0.0F;

    /* InitializeConditions for Delay: '<S2>/Delay1' */
    localDW->Delay1_DSTATE = 0.0F;

    /* SystemReset for Atomic SubSystem: '<S1>/simple_flip_flop_E' */
    LACT_llc_simple_flip_flop_E_Reset(&localDW->simple_flip_flop_E);

    /* End of SystemReset for SubSystem: '<S1>/simple_flip_flop_E' */
}

/* Disable for referenced model: 'LACT_llc' */
void LACT_llc_Disable(DW_LACT_llc_f_T *localDW)
{
    localDW->TmpModelReferenceSubsystem_MODE = FALSE;
}

/* Output and update for referenced model: 'LACT_llc' */
void LACT_llc(const LACT_internal_bus_T *rtu_internal_bus, f32 rtu_wheel_angle_cmd, const LACT_veh_data_T
              *rtu_vehicle_data, const LACT_llc_config_T *rtu_param_bus, bool_T rtu_Enable, f32 *rty_control_torque,
              LACT_llc_debug_T *rty_llc_debug, DW_LACT_llc_f_T *localDW)
{
    f32 Backlash;
    f32 fractionTmp_0d;
    f32 rtb_Product;
    f32 rtb_SumD3_tmp;
    f32 rtb_Switch;
    f32 rtb_Switch2;
    f32 rtb_Switch2_p;
    f32 rtb_UnitConversion1;
    f32 rtb_control_torque_raw;
    f32 rtb_llc_d_term;
    f32 rtb_llc_ffwd_d_term;
    f32 rtb_llc_ffwd_p_term;
    f32 rtb_llc_i_term;
    f32 rtb_llc_inst_value_d_gain_filter;
    f32 rtb_llc_inst_value_ff_derivative_fil;
    f32 rtb_llc_p_term;
    si32 i;
    u16 rtb_Compare_0[10];
    u8 rtb_speed_kph_u8_0;
    bool_T rtb_Compare;
    bool_T rtb_LogicalOperator6;

    /* Outputs for Enabled SubSystem: '<Root>/TmpModelReferenceSubsystem' incorporates:
     *  EnablePort: '<Root>/Enable'
     */
    if (rtu_Enable)
    {
        if (!localDW->TmpModelReferenceSubsystem_MODE)
        {
            LACT_llc_Reset(localDW);
            localDW->TmpModelReferenceSubsystem_MODE = TRUE;
        }

        /* Switch: '<S17>/Switch' incorporates:
         *  Constant: '<S17>/core_params2'
         */
        if ((*gp_lact_cfg).use_llc_ffwd_mode2 != 0U)
        {
            rtb_Switch = rtu_wheel_angle_cmd;
        }
        else
        {
            rtb_Switch = rtu_internal_bus->open_loop_wheel_angle;
        }

        /* End of Switch: '<S17>/Switch' */

        /* DiscreteIntegrator: '<S13>/Filter1' */
        if (localDW->Filter1_IC_LOADING != 0U)
        {
            localDW->Filter1_DSTATE = rtb_Switch;
        }

        /* Gain: '<S13>/llc_inst_value_ff_derivative_fil' incorporates:
         *  DiscreteIntegrator: '<S13>/Filter1'
         *  Sum: '<S13>/SumD4'
         */
        rtb_llc_inst_value_ff_derivative_fil = (*gp_lact_cfg).llc_inst_value_ff_derivative_fil * (rtb_Switch -
            localDW->Filter1_DSTATE);

        /* Signum: '<S18>/Sign' */
        if (rtu_internal_bus->lah_curvature < 0.0F)
        {
            i = -1;
        }
        else
        {
            i = (rtu_internal_bus->lah_curvature > 0.0F) ? ((si32)1) : ((si32)0);
        }

        /* Product: '<S18>/Product' incorporates:
         *  Signum: '<S18>/Sign'
         */
        rtb_Product = ((f32)i) * rtb_llc_inst_value_ff_derivative_fil;

        /* Backlash: '<S18>/Backlash' */
        if (rtb_Product < (localDW->PrevY - 0.0001F))
        {
            /* Backlash: '<S18>/Backlash' */
            Backlash = rtb_Product + 0.0001F;
        }
        else if (rtb_Product <= (localDW->PrevY + 0.0001F))
        {
            /* Backlash: '<S18>/Backlash' */
            Backlash = localDW->PrevY;
        }
        else
        {
            /* Backlash: '<S18>/Backlash' */
            Backlash = rtb_Product - 0.0001F;
        }

        /* End of Backlash: '<S18>/Backlash' */

        /* RelationalOperator: '<S19>/Compare' incorporates:
         *  Constant: '<S19>/Constant'
         */
        rtb_Compare = (Backlash >= 0.0F);

        /* Interpolation_n-D: '<S13>/Interpolation Using Prelookup' */
        fractionTmp_0d = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            fractionTmp_0d = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            fractionTmp_0d = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Switch: '<S13>/Switch' */
        for (i = 0; i < 10; i++)
        {
            if (rtb_Compare)
            {
                rtb_Compare_0[i] = rtu_param_bus->llc_inst_value_ff_derivative_entry[i];
            }
            else
            {
                rtb_Compare_0[i] = rtu_param_bus->llc_inst_value_ff_derivative_exit[i];
            }
        }

        /* End of Switch: '<S13>/Switch' */

        /* Product: '<S13>/Product1' incorporates:
         *  Interpolation_n-D: '<S13>/Interpolation Using Prelookup'
         */
        rtb_llc_ffwd_d_term = ((f32)((u16)intrp1d_u16ffu32fla(rtu_internal_bus->speed_pre_lookup.index, fractionTmp_0d,
            rtb_Compare_0, 9U))) * rtb_llc_inst_value_ff_derivative_fil;

        /* Interpolation_n-D: '<S14>/llc_inst_value_ff_speed' incorporates:
         *  Interpolation_n-D: '<S13>/Interpolation Using Prelookup'
         */
        fractionTmp_0d = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            fractionTmp_0d = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            fractionTmp_0d = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S14>/Product2' incorporates:
         *  Interpolation_n-D: '<S14>/llc_inst_value_ff_speed'
         */
        rtb_llc_ffwd_p_term = rtb_Switch * ((f32)((u16)intrp1d_u16ffu32fla(rtu_internal_bus->speed_pre_lookup.index,
            fractionTmp_0d, rtu_param_bus->llc_inst_value_ff_speed_lut, 9U)));

        /* Sum: '<S12>/SumD3' incorporates:
         *  Sum: '<S15>/SumD3'
         *  Sum: '<S16>/SumD3'
         *  Switch: '<S15>/Switch2'
         */
        rtb_SumD3_tmp = rtu_wheel_angle_cmd - rtu_vehicle_data->wheel_angle;

        /* DiscreteIntegrator: '<S12>/Filter' incorporates:
         *  Sum: '<S12>/SumD3'
         */
        if (localDW->Filter_IC_LOADING != 0U)
        {
            localDW->Filter_DSTATE = rtb_SumD3_tmp;
        }

        /* Gain: '<S12>/llc_inst_value_d_gain_filter' incorporates:
         *  DiscreteIntegrator: '<S12>/Filter'
         *  Sum: '<S12>/SumD'
         *  Sum: '<S12>/SumD3'
         */
        rtb_llc_inst_value_d_gain_filter = (*gp_lact_cfg).llc_inst_value_d_gain_filter * (rtb_SumD3_tmp -
            localDW->Filter_DSTATE);

        /* Interpolation_n-D: '<S12>/llc_inst_value_d_gain' incorporates:
         *  Interpolation_n-D: '<S13>/Interpolation Using Prelookup'
         */
        fractionTmp_0d = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            fractionTmp_0d = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            fractionTmp_0d = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S12>/Product' incorporates:
         *  Interpolation_n-D: '<S12>/llc_inst_value_d_gain'
         */
        rtb_llc_d_term = rtb_llc_inst_value_d_gain_filter * ((f32)((u16)intrp1d_u16ffu32fla
            (rtu_internal_bus->speed_pre_lookup.index, fractionTmp_0d, rtu_param_bus->llc_inst_value_d_gain_lut, 9U)));

        /* Interpolation_n-D: '<S16>/llc_inst_val_p_gain' incorporates:
         *  Interpolation_n-D: '<S13>/Interpolation Using Prelookup'
         */
        fractionTmp_0d = rtu_internal_bus->speed_pre_lookup.fraction;
        if (rtu_internal_bus->speed_pre_lookup.fraction < 0.0F)
        {
            fractionTmp_0d = 0.0F;
        }
        else if (rtu_internal_bus->speed_pre_lookup.fraction > 1.0F)
        {
            fractionTmp_0d = 1.0F;
        }
        else
        {
            /* no actions */
        }

        /* Product: '<S16>/Product' incorporates:
         *  Interpolation_n-D: '<S16>/llc_inst_val_p_gain'
         */
        rtb_llc_p_term = rtb_SumD3_tmp * ((f32)((u16)intrp1d_u16ffu32fla(rtu_internal_bus->speed_pre_lookup.index,
            fractionTmp_0d, rtu_param_bus->llc_inst_val_p_gain_lut, 9U)));

        /* UnitConversion: '<S15>/Unit Conversion1' incorporates:
         *  DataTypeConversion: '<S15>/Data Type Conversion1'
         */
        /* Unit Conversion - from: cN*m to: N*m
           Expression: output = (0.01*input) + (0) */
        rtb_UnitConversion1 = 0.01F * ((f32)rtu_param_bus->llc_inst_val_i_torq_lim_100th_nm);

        /* DataTypeConversion: '<S7>/Data Type Conversion1' incorporates:
         *  UnitConversion: '<S7>/Unit Conversion1'
         */
        /* Unit Conversion - from: m/s to: km/hr
           Expression: output = (3.6*input) + (0) */
        fractionTmp_0d = 3.6F * rtu_vehicle_data->speed;
        if (fractionTmp_0d < 256.0F)
        {
            if (fractionTmp_0d >= 0.0F)
            {
                rtb_speed_kph_u8_0 = (u8)fractionTmp_0d;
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

        /* Outputs for Atomic SubSystem: '<S1>/simple_flip_flop_E' */
        /* RelationalOperator: '<S1>/Relational Operator4' incorporates:
         *  Constant: '<S1>/klc_integration_switch_off_speed'
         *  Constant: '<S1>/klc_integration_switch_on_speed'
         *  DataTypeConversion: '<S7>/Data Type Conversion1'
         *  RelationalOperator: '<S1>/Relational Operator6'
         */
        rtb_LogicalOperator6 = LACT_llc_simple_flip_flop_E((rtb_speed_kph_u8_0 > (*gp_lact_cfg).
            lc_int_switch_on_speed_kph), (rtb_speed_kph_u8_0 < (*gp_lact_cfg).lc_int_switch_off_speed_kph),
            &localDW->simple_flip_flop_E);

        /* End of Outputs for SubSystem: '<S1>/simple_flip_flop_E' */

        /* Switch: '<S15>/Switch2' incorporates:
         *  Constant: '<S15>/Constant'
         *  Constant: '<S5>/Constant'
         *  Constant: '<S6>/Constant'
         *  DataTypeConversion: '<S15>/Data Type Conversion'
         *  Gain: '<S15>/Gain'
         *  Logic: '<S1>/Logical Operator'
         *  Logic: '<S1>/Logical Operator2'
         *  Product: '<S15>/Product'
         *  RelationalOperator: '<S5>/Compare'
         *  RelationalOperator: '<S6>/Compare'
         */
        if (rtb_LogicalOperator6 && ((rtu_vehicle_data->hands_off_time_ms >= ((f32)(*gp_lact_cfg).
                lc_int_hands_off_limit_ms)) && (rtu_internal_bus->torque_ratio >= (*gp_lact_cfg).
                lc_int_inst_value_ratio_min)))
        {
            rtb_Switch2 = 0.02F * (rtb_SumD3_tmp * ((f32)rtu_param_bus->llc_inst_val_i_gain));
        }
        else
        {
            rtb_Switch2 = 0.0F;
        }

        /* Sum: '<S15>/Add' incorporates:
         *  Delay: '<S15>/Delay'
         */
        rtb_llc_i_term = rtb_Switch2 + localDW->Delay_DSTATE;

        /* Switch: '<S21>/Switch2' incorporates:
         *  RelationalOperator: '<S21>/LowerRelop1'
         *  RelationalOperator: '<S21>/UpperRelop'
         *  Switch: '<S21>/Switch'
         *  UnaryMinus: '<S20>/Unary Minus4'
         */
        if (rtb_llc_i_term > rtb_UnitConversion1)
        {
            rtb_Switch2_p = rtb_UnitConversion1;
        }
        else if (rtb_llc_i_term < (-rtb_UnitConversion1))
        {
            /* Switch: '<S21>/Switch' incorporates:
             *  UnaryMinus: '<S20>/Unary Minus4'
             */
            rtb_Switch2_p = -rtb_UnitConversion1;
        }
        else
        {
            rtb_Switch2_p = rtb_llc_i_term;
        }

        /* End of Switch: '<S21>/Switch2' */

        /* BusAssignment: '<S3>/Bus Assignment' incorporates:
         *  BusAssignment: '<S4>/Bus Assignment'
         */
        rty_llc_debug->llc_ffwd_d_term_nm = rtb_llc_ffwd_d_term;
        rty_llc_debug->llc_ffwd_p_term_nm = rtb_llc_ffwd_p_term;
        rty_llc_debug->llc_d_term_nm = rtb_llc_d_term;
        rty_llc_debug->llc_p_term_nm = rtb_llc_p_term;
        rty_llc_debug->llc_i_term_nm = rtb_Switch2_p;

        /* Sum: '<S3>/Add' */
        rtb_control_torque_raw = (((rtb_llc_ffwd_d_term + rtb_llc_ffwd_p_term) + rtb_llc_d_term) + rtb_llc_p_term) +
            rtb_Switch2_p;

        /* BusAssignment: '<S4>/Bus Assignment' */
        rty_llc_debug->llc_control_torque_raw_nm = rtb_control_torque_raw;

        /* Switch: '<S2>/Switch3' incorporates:
         *  Abs: '<S2>/Abs'
         *  DataTypeConversion: '<S2>/Data Type  Conversion'
         *  RelationalOperator: '<S2>/Relational Operator'
         */
        if (rtu_internal_bus->lat_acc_limit <= MTLI_AbsF32(rtu_vehicle_data->lateral_acceleration))
        {
            /* Switch: '<S2>/Switch1' incorporates:
             *  Constant: '<S10>/Constant'
             *  Constant: '<S11>/Constant'
             *  Delay: '<S2>/Delay1'
             *  Logic: '<S2>/Logical Operator3'
             *  Logic: '<S9>/Logical Operator'
             *  Logic: '<S9>/Logical Operator1'
             *  Logic: '<S9>/Logical Operator2'
             *  RelationalOperator: '<S10>/Compare'
             *  RelationalOperator: '<S11>/Compare'
             *  RelationalOperator: '<S9>/Relational Operator1'
             *  RelationalOperator: '<S9>/Relational Operator2'
             */
            if (((rtb_control_torque_raw <= localDW->Delay1_DSTATE) || (localDW->Delay1_DSTATE >= 0.0F)) &&
                    ((rtb_control_torque_raw >= localDW->Delay1_DSTATE) || (localDW->Delay1_DSTATE <= 0.0F)))
            {
                /* Switch: '<S2>/Switch2' */
                *rty_control_torque = localDW->Delay1_DSTATE;
            }
            else
            {
                *rty_control_torque = rtb_control_torque_raw;
            }

            /* End of Switch: '<S2>/Switch1' */
        }
        else
        {
            *rty_control_torque = rtb_control_torque_raw;
        }

        /* End of Switch: '<S2>/Switch3' */

        /* Update for DiscreteIntegrator: '<S13>/Filter1' */
        localDW->Filter1_IC_LOADING = 0U;
        localDW->Filter1_DSTATE += 0.02F * rtb_llc_inst_value_ff_derivative_fil;

        /* Update for Backlash: '<S18>/Backlash' */
        localDW->PrevY = Backlash;

        /* Update for DiscreteIntegrator: '<S12>/Filter' */
        localDW->Filter_IC_LOADING = 0U;
        localDW->Filter_DSTATE += 0.02F * rtb_llc_inst_value_d_gain_filter;

        /* Update for Delay: '<S15>/Delay' */
        localDW->Delay_DSTATE = rtb_Switch2_p;

        /* Update for Delay: '<S2>/Delay1' */
        localDW->Delay1_DSTATE = *rty_control_torque;
    }
    else
    {
        LACT_llc_Disable(localDW);
    }
}

/* Model initialize function */
void LACT_llc_initialize(DW_LACT_llc_f_T *localDW)
{
    /* Registration code */

    /* states (dwork) */
    (void) memset((void *)localDW, 0,
                  sizeof(DW_LACT_llc_f_T));
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
