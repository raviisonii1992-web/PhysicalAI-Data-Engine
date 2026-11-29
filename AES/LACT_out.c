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
 *  \file LACT_out.c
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
#include "LACT_out.h"
#include "LACT_out_types.h"
#include "LACT_out_private.h"
#include "replacement_bool_type.h"
#include "dfloat.h"
#include "dstdint.h"
#include "sim_casp_fun.h"
#include "ADSP_mtli.h"
#include "sim_lact_cfg.h"
#include "sim_DADI_full_cfg_S.h"
#include <math.h>
#include "sim_lact_dbg.h"
#include "zero_crossing_types.h"
#include "LACT_common.h"
#include "lact_internal.h"
#include <string.h>

/* Block states (default storage) */
DW_LACT_out_f_T LACT_out_DW;

/* Previous zero-crossings (trigger) states */
ZCE_LACT_out_T LACT_out_PrevZCX;

/* Declare global variables for system: model 'LACT_out' */
const LACT_internal_bus_T *LACT_out_rtu_internal_bus;/* '<Root>/internal_bus' */
f32 LACT_out_rtu_pre_control_value;    /* '<Root>/pre_control_value' */
f32 LACT_out_rtu_control_torque;       /* '<Root>/control_torque' */
f32 *LACT_out_rty_torque_request;      /* '<Root>/torque_request' */
u8 *LACT_out_rty_steering_control_factor;/* '<Root>/steering_control_factor' */

/* Output and update for atomic system: '<Root>/add_torque_request_components' */
void LACT_out_add_torque_request_components(void)
{
    /* MultiPortSwitch: '<S1>/Multiport Switch2' */
    switch (LACT_out_rtu_internal_bus->control_mode)
    {
      case CASP_LCM_LKA_PRE_CONTROL:
        /* MultiPortSwitch: '<S1>/Multiport Switch2' */
        LACT_out_DW.torque_request_raw = LACT_out_rtu_pre_control_value;
        break;

      case CASP_LCM_LKA_HAPTIC_INFO_1:
      case CASP_LCM_LKA_HAPTIC_INFO_2:
      case CASP_LCM_LKA_HAPTIC_INFO_3:
      case CASP_LCM_LKA_STEER_ASSIST:
      case CASP_LCM_LKA_ESHIL:
      case CASP_LCM_LCS_HIGH:
      case CASP_LCM_LCS_LDW:
      case CASP_LCM_LCS_VF:
      case CASP_LCM_LCS_LOW:
      case CASP_LCM_EMERGENCY_STEER:
        /* MultiPortSwitch: '<S1>/Multiport Switch2' */
        LACT_out_DW.torque_request_raw = LACT_out_DW.control_torque_filtered;
        break;

      default:
        /* MultiPortSwitch: '<S1>/Multiport Switch2' incorporates:
         *  Constant: '<S1>/Constant1'
         */
        LACT_out_DW.torque_request_raw = 0.0F;
        break;
    }

    /* End of MultiPortSwitch: '<S1>/Multiport Switch2' */
}

/* System initialize for atomic system: '<S13>/rate_limiter_with_reset' */
void LACT_out_rate_limiter_with_reset_Init(DW_rate_limiter_with_reset_LACT_out_T *localDW)
{
    /* InitializeConditions for Delay: '<S32>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/* System reset for atomic system: '<S13>/rate_limiter_with_reset' */
void LACT_out_rate_limiter_with_reset_Reset(DW_rate_limiter_with_reset_LACT_out_T *localDW)
{
    /* InitializeConditions for Delay: '<S32>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/* Output and update for atomic system: '<S13>/rate_limiter_with_reset' */
void LACT_out_rate_limiter_with_reset(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_lo, f32 rtu_IC, f32 rtu_timestep,
    f32 *rty_out, bool_T *rty_filter_active, DW_rate_limiter_with_reset_LACT_out_T *localDW)
{
    f32 rtb_UkYk1;
    f32 rtb_deltafalllimit;
    f32 rtb_deltariselimit;
    f32 tmp;

    /* Product: '<S32>/delta rise limit' */
    rtb_deltariselimit = rtu_up * rtu_timestep;

    /* Delay: '<S32>/Resettable Delay' */
    localDW->icLoad = (rtu_reset || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->ResettableDelay_DSTATE = rtu_IC;
    }

    /* Sum: '<S32>/Difference Inputs1' incorporates:
     *  Delay: '<S32>/Resettable Delay'
     */
    rtb_UkYk1 = rtu_u - localDW->ResettableDelay_DSTATE;

    /* Product: '<S32>/delta fall limit' */
    rtb_deltafalllimit = rtu_lo * rtu_timestep;

    /* Switch: '<S34>/Switch2' incorporates:
     *  RelationalOperator: '<S34>/LowerRelop1'
     *  RelationalOperator: '<S34>/UpperRelop'
     *  Switch: '<S34>/Switch'
     */
    if (rtb_UkYk1 > rtb_deltariselimit)
    {
        tmp = rtb_deltariselimit;
    }
    else if (rtb_UkYk1 < rtb_deltafalllimit)
    {
        /* Switch: '<S34>/Switch' */
        tmp = rtb_deltafalllimit;
    }
    else
    {
        tmp = rtb_UkYk1;
    }

    /* Sum: '<S32>/Difference Inputs2' incorporates:
     *  Delay: '<S32>/Resettable Delay'
     *  Switch: '<S34>/Switch2'
     */
    *rty_out = tmp + localDW->ResettableDelay_DSTATE;

    /* RelationalOperator: '<S33>/Compare' incorporates:
     *  Abs: '<S32>/Abs'
     *  Constant: '<S33>/Constant'
     *  Sum: '<S32>/Difference Inputs3'
     */
    *rty_filter_active = (MTLI_AbsF32(rtu_u - (*rty_out)) <= 2.22044605E-16F);

    /* Update for Delay: '<S32>/Resettable Delay' */
    localDW->icLoad = FALSE;
    localDW->ResettableDelay_DSTATE = *rty_out;
}

/* System initialize for atomic system: '<Root>/bridging_gradual_rate' */
void LACT_out_bridging_gradual_rate_Init(void)
{
    /* InitializeConditions for Delay: '<S12>/Delay' */
    LACT_out_DW.icLoad_a = TRUE;

    /* SystemInitialize for Enabled SubSystem: '<S2>/rate_limiter' */
    /* SystemInitialize for Atomic SubSystem: '<S13>/rate_limiter_with_reset' */
    LACT_out_rate_limiter_with_reset_Init(&LACT_out_DW.rate_limiter_with_reset);

    /* End of SystemInitialize for SubSystem: '<S13>/rate_limiter_with_reset' */
    /* End of SystemInitialize for SubSystem: '<S2>/rate_limiter' */
}

/* Disable for atomic system: '<Root>/bridging_gradual_rate' */
void LACT_out_bridging_gradual_rate_Disable(void)
{
    /* Disable for Enabled SubSystem: '<S2>/rate_limiter' */
    LACT_out_DW.rate_limiter_MODE = FALSE;

    /* End of Disable for SubSystem: '<S2>/rate_limiter' */
}

/* Output and update for atomic system: '<Root>/bridging_gradual_rate' */
void LACT_out_bridging_gradual_rate(void)
{
    f32 rtb_Gain;
    bool_T rtb_Compare_fb;
    bool_T rtb_Compare_ln;
    bool_T rtb_Compare_o4;
    bool_T rtb_FixPtRelationalOperator;
    bool_T rtb_FixPtRelationalOperator_l;
    bool_T rtb_LogicalOperator;
    bool_T rtb_LogicalOperator1;
    bool_T rtb_LogicalOperator2;
    bool_T rtb_graduate_rate_active;
    bool_T rtb_is_mode_changed;

    /* Logic: '<S11>/Logical Operator2' incorporates:
     *  Constant: '<S11>/ke_wheelbase6'
     *  Constant: '<S15>/Constant'
     *  Constant: '<S18>/Constant'
     *  Constant: '<S19>/Constant'
     *  Constant: '<S23>/Constant'
     *  Constant: '<S24>/Constant'
     *  Constant: '<S29>/Constant'
     *  Logic: '<S11>/AND2'
     *  RelationalOperator: '<S15>/Compare'
     *  RelationalOperator: '<S18>/Compare'
     *  RelationalOperator: '<S19>/Compare'
     *  RelationalOperator: '<S23>/Compare'
     *  RelationalOperator: '<S24>/Compare'
     *  RelationalOperator: '<S29>/Compare'
     */
    rtb_LogicalOperator2 = (((((LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_3) ||
        (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_2)) ||
        (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_1)) ||
        (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_STEER_ASSIST)) ||
                            ((LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_ESHIL) && ((*gp_lact_cfg).
        use_lcs_cfg_for_eshil == 0U)));

    /* Logic: '<S11>/Logical Operator1' incorporates:
     *  Constant: '<S11>/ke_wheelbase1'
     *  Constant: '<S16>/Constant'
     *  Constant: '<S17>/Constant'
     *  Constant: '<S20>/Constant'
     *  Constant: '<S21>/Constant'
     *  Constant: '<S22>/Constant'
     *  Constant: '<S26>/Constant'
     *  Constant: '<S28>/Constant'
     *  Logic: '<S11>/AND1'
     *  RelationalOperator: '<S16>/Compare'
     *  RelationalOperator: '<S17>/Compare'
     *  RelationalOperator: '<S20>/Compare'
     *  RelationalOperator: '<S21>/Compare'
     *  RelationalOperator: '<S22>/Compare'
     *  RelationalOperator: '<S26>/Compare'
     *  RelationalOperator: '<S28>/Compare'
     */
    rtb_LogicalOperator1 = ((((((LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LCS_VF) ||
        (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LCS_HIGH)) || (LACT_out_rtu_internal_bus->control_mode ==
        CASP_LCM_LCS_LDW)) || (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LCS_LOW)) ||
        (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_EMERGENCY_STEER)) ||
                            ((LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_ESHIL) && ((*gp_lact_cfg).
        use_lcs_cfg_for_eshil != 0U)));

    /* RelationalOperator: '<S25>/Compare' incorporates:
     *  Constant: '<S25>/Constant'
     */
    rtb_Compare_ln = (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_PRE_CONTROL);

    /* RelationalOperator: '<S14>/Compare' incorporates:
     *  Constant: '<S14>/Constant'
     */
    rtb_Compare_o4 = (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_NONE);

    /* Logic: '<S11>/Logical Operator' incorporates:
     *  RelationalOperator: '<S11>/NotEqual'
     *  RelationalOperator: '<S11>/NotEqual1'
     *  RelationalOperator: '<S11>/NotEqual2'
     *  RelationalOperator: '<S11>/NotEqual3'
     *  UnitDelay: '<S11>/Unit Delay'
     *  UnitDelay: '<S11>/Unit Delay1'
     *  UnitDelay: '<S11>/Unit Delay2'
     *  UnitDelay: '<S11>/Unit Delay3'
     */
    rtb_is_mode_changed = ((((rtb_LogicalOperator2 != LACT_out_DW.UnitDelay_DSTATE_b) || (rtb_LogicalOperator1 !=
        LACT_out_DW.UnitDelay1_DSTATE)) || (rtb_Compare_ln != LACT_out_DW.UnitDelay2_DSTATE_i)) || (rtb_Compare_o4 !=
                            LACT_out_DW.UnitDelay3_DSTATE));

    /* RelationalOperator: '<S27>/FixPt Relational Operator' incorporates:
     *  UnitDelay: '<S27>/Delay Input1'
     *
     * Block description for '<S27>/Delay Input1':
     *
     *  Store in Global RAM
     */
    rtb_FixPtRelationalOperator = (((si32)(rtb_is_mode_changed ? 1 : 0)) > ((si32)(LACT_out_DW.DelayInput1_DSTATE_i ? 1 :
        0)));

    /* Outputs for Enabled SubSystem: '<S2>/rate_limiter' incorporates:
     *  EnablePort: '<S13>/Enable'
     */
    /* Logic: '<S2>/OR' incorporates:
     *  Constant: '<S13>/Constant3'
     *  Constant: '<S13>/Constant5'
     *  Delay: '<S2>/Delay'
     *  Delay: '<S2>/Delay1'
     *  UnaryMinus: '<S13>/Unary Minus'
     */
    if (rtb_FixPtRelationalOperator || (LACT_out_DW.Delay_DSTATE_b))
    {
        if (!LACT_out_DW.rate_limiter_MODE)
        {
            /* SystemReset for Atomic SubSystem: '<S13>/rate_limiter_with_reset' */
            LACT_out_rate_limiter_with_reset_Reset(&LACT_out_DW.rate_limiter_with_reset);

            /* End of SystemReset for SubSystem: '<S13>/rate_limiter_with_reset' */
            LACT_out_DW.rate_limiter_MODE = TRUE;
        }

        /* Gain: '<S13>/Gain' incorporates:
         *  Constant: '<S13>/Constant'
         */
        rtb_Gain = 0.999F * ((f32)(*gp_lact_cfg).out_elka_steer_assist_rate_lim);

        /* Outputs for Atomic SubSystem: '<S13>/rate_limiter_with_reset' */
        LACT_out_rate_limiter_with_reset(FALSE, rtb_Gain, LACT_out_DW.torque_request_raw, -rtb_Gain,
            LACT_out_DW.Delay1_DSTATE_d, 0.02F, &LACT_out_DW.DifferenceInputs2, &rtb_Compare_fb,
            &LACT_out_DW.rate_limiter_with_reset);

        /* End of Outputs for SubSystem: '<S13>/rate_limiter_with_reset' */
    }
    else
    {
        LACT_out_DW.rate_limiter_MODE = FALSE;
    }

    /* End of Logic: '<S2>/OR' */
    /* End of Outputs for SubSystem: '<S2>/rate_limiter' */

    /* Logic: '<S12>/Logical Operator' incorporates:
     *  Abs: '<S12>/Abs'
     *  Constant: '<S30>/Constant'
     *  RelationalOperator: '<S30>/Compare'
     *  Sum: '<S12>/Add'
     */
    rtb_LogicalOperator = (rtb_FixPtRelationalOperator || (MTLI_AbsF32(LACT_out_DW.torque_request_raw -
        LACT_out_DW.DifferenceInputs2) > 0.0F));

    /* RelationalOperator: '<S31>/FixPt Relational Operator' incorporates:
     *  UnitDelay: '<S31>/Delay Input1'
     *
     * Block description for '<S31>/Delay Input1':
     *
     *  Store in Global RAM
     */
    rtb_FixPtRelationalOperator_l = (((si32)(rtb_LogicalOperator ? 1 : 0)) < ((si32)(LACT_out_DW.DelayInput1_DSTATE_c ?
        1 : 0)));

    /* Delay: '<S12>/Delay' */
    LACT_out_DW.icLoad_a = ((rtb_FixPtRelationalOperator_l && (((u32)LACT_out_PrevZCX.Delay_Reset_ZCE) != POS_ZCSIG)) ||
                            (LACT_out_DW.icLoad_a));
    LACT_out_PrevZCX.Delay_Reset_ZCE = rtb_FixPtRelationalOperator_l ? ((ZCSigState)1) : ((ZCSigState)0);
    LACT_out_DW.Delay_DSTATE_p = ((!LACT_out_DW.icLoad_a) && (LACT_out_DW.Delay_DSTATE_p));

    /* Switch: '<S12>/Switch1' incorporates:
     *  Delay: '<S12>/Delay'
     */
    rtb_graduate_rate_active = (rtb_FixPtRelationalOperator || (LACT_out_DW.Delay_DSTATE_p));

    /* Switch: '<S10>/Switch' */
    if (rtb_graduate_rate_active)
    {
        /* Switch: '<S10>/Switch' */
        LACT_out_DW.torque_request_bridged = LACT_out_DW.DifferenceInputs2;
    }
    else
    {
        /* Switch: '<S10>/Switch' */
        LACT_out_DW.torque_request_bridged = LACT_out_DW.torque_request_raw;
    }

    /* End of Switch: '<S10>/Switch' */

    /* Update for Delay: '<S2>/Delay' */
    LACT_out_DW.Delay_DSTATE_b = rtb_graduate_rate_active;

    /* Update for Delay: '<S2>/Delay1' */
    LACT_out_DW.Delay1_DSTATE_d = LACT_out_DW.torque_request_raw;

    /* Update for UnitDelay: '<S11>/Unit Delay' */
    LACT_out_DW.UnitDelay_DSTATE_b = rtb_LogicalOperator2;

    /* Update for UnitDelay: '<S11>/Unit Delay1' */
    LACT_out_DW.UnitDelay1_DSTATE = rtb_LogicalOperator1;

    /* Update for UnitDelay: '<S11>/Unit Delay2' */
    LACT_out_DW.UnitDelay2_DSTATE_i = rtb_Compare_ln;

    /* Update for UnitDelay: '<S11>/Unit Delay3' */
    LACT_out_DW.UnitDelay3_DSTATE = rtb_Compare_o4;

    /* Update for UnitDelay: '<S27>/Delay Input1'
     *
     * Block description for '<S27>/Delay Input1':
     *
     *  Store in Global RAM
     */
    LACT_out_DW.DelayInput1_DSTATE_i = rtb_is_mode_changed;

    /* Update for UnitDelay: '<S31>/Delay Input1'
     *
     * Block description for '<S31>/Delay Input1':
     *
     *  Store in Global RAM
     */
    LACT_out_DW.DelayInput1_DSTATE_c = rtb_LogicalOperator;

    /* Update for Delay: '<S12>/Delay' */
    LACT_out_DW.icLoad_a = FALSE;
    LACT_out_DW.Delay_DSTATE_p = rtb_graduate_rate_active;
}

/* System initialize for atomic system: '<S3>/rate_limiter_with_reset' */
void LACT_out_rate_limiter_with_reset_o_Init(DW_rate_limiter_with_reset_LACT_out_k_T *localDW)
{
    /* InitializeConditions for Delay: '<S43>/Resettable Delay' */
    localDW->icLoad = TRUE;
}

/* Output and update for atomic system: '<S3>/rate_limiter_with_reset' */
void LACT_out_rate_limiter_with_reset_o(bool_T rtu_reset, f32 rtu_up, f32 rtu_u, f32 rtu_IC, f32 rtu_timestep, f32
    *rty_out, bool_T *rty_filter_active, const ConstB_rate_limiter_with_reset_LACT_out_n_T *localC,
    DW_rate_limiter_with_reset_LACT_out_k_T *localDW)
{
    f32 rtb_UkYk1;
    f32 rtb_deltariselimit;
    f32 tmp;

    /* Product: '<S43>/delta rise limit' */
    rtb_deltariselimit = rtu_up * rtu_timestep;

    /* Delay: '<S43>/Resettable Delay' */
    localDW->icLoad = (rtu_reset || (localDW->icLoad));
    if (localDW->icLoad)
    {
        localDW->ResettableDelay_DSTATE = rtu_IC;
    }

    /* Sum: '<S43>/Difference Inputs1' incorporates:
     *  Delay: '<S43>/Resettable Delay'
     */
    rtb_UkYk1 = rtu_u - localDW->ResettableDelay_DSTATE;

    /* Switch: '<S52>/Switch2' incorporates:
     *  RelationalOperator: '<S52>/LowerRelop1'
     *  RelationalOperator: '<S52>/UpperRelop'
     *  Switch: '<S52>/Switch'
     */
    if (rtb_UkYk1 > rtb_deltariselimit)
    {
        tmp = rtb_deltariselimit;
    }
    else if (rtb_UkYk1 < localC->deltafalllimit)
    {
        /* Switch: '<S52>/Switch' */
        tmp = localC->deltafalllimit;
    }
    else
    {
        tmp = rtb_UkYk1;
    }

    /* Sum: '<S43>/Difference Inputs2' incorporates:
     *  Delay: '<S43>/Resettable Delay'
     *  Switch: '<S52>/Switch2'
     */
    *rty_out = tmp + localDW->ResettableDelay_DSTATE;

    /* RelationalOperator: '<S51>/Compare' incorporates:
     *  Abs: '<S43>/Abs'
     *  Constant: '<S51>/Constant'
     *  Sum: '<S43>/Difference Inputs3'
     */
    *rty_filter_active = (MTLI_AbsF32(rtu_u - (*rty_out)) <= 2.22044605E-16F);

    /* Update for Delay: '<S43>/Resettable Delay' */
    localDW->icLoad = FALSE;
    localDW->ResettableDelay_DSTATE = *rty_out;
}

/* System initialize for atomic system: '<Root>/driver_torque_based_ratio_reduction' */
void LACT_out_driver_torque_based_ratio_reduction_Init(void)
{
    /* SystemInitialize for Atomic SubSystem: '<S3>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* SystemInitialize for Atomic SubSystem: '<S41>/first_order_IIR_filter_w_reset' */
    /* InitializeConditions for Delay: '<S44>/Delay' */
    LACT_out_DW.icLoad = TRUE;

    /* End of SystemInitialize for SubSystem: '<S41>/first_order_IIR_filter_w_reset' */
    /* End of SystemInitialize for SubSystem: '<S3>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* SystemInitialize for Atomic SubSystem: '<S3>/rate_limiter_with_reset' */
    LACT_out_rate_limiter_with_reset_o_Init(&LACT_out_DW.rate_limiter_with_reset_o);

    /* End of SystemInitialize for SubSystem: '<S3>/rate_limiter_with_reset' */
}

/* Output and update for atomic system: '<Root>/driver_torque_based_ratio_reduction' */
void LACT_out_driver_torque_based_ratio_reduction(CASP_lat_control_mode_T rtu_control_mode, f32 rtu_control_torque, f32
    rtu_steer_wheel_torque, f32 rtu_veh_vel, const LACT_internal_bus_T *rtu_internal_bus, f32 *rty_torque_based_ratio)
{
    f32 vel_lut_x[4];
    f32 max_torq_shift1;
    f32 max_torq_start1;
    f32 ref_mag;
    f32 rtb_DifferenceInputs2;
    f32 rtb_MathFunction;
    f32 rtb_Sum2;
    f32 rtb_driver_torque_ratio;
    f32 rtb_driver_torque_ratio_raw;
    f32 st_whl_abs_torq;
    f32 vel_fac;
    f32 vel_mag_fac;
    si32 max_mag_delta;
    si32 vel_idx;
    u32 qY;
    si16 lim_fac_vel_lut_100th_z[4];
    u16 tmp;
    bool_T exitg1;
    bool_T rtb_Compare_f0;
    bool_T rtb_FixPtRelationalOperator;
    bool_T rtb_OR_lu;

    /* RelationalOperator: '<S37>/FixPt Relational Operator' incorporates:
     *  UnitDelay: '<S37>/Delay Input1'
     *
     * Block description for '<S37>/Delay Input1':
     *
     *  Store in Global RAM
     */
    rtb_FixPtRelationalOperator = (rtu_control_mode != LACT_out_DW.DelayInput1_DSTATE);

    /* Logic: '<S42>/OR' incorporates:
     *  Constant: '<S45>/Constant'
     *  Constant: '<S46>/Constant'
     *  Constant: '<S47>/Constant'
     *  Constant: '<S48>/Constant'
     *  Constant: '<S49>/Constant'
     *  Constant: '<S50>/Constant'
     *  RelationalOperator: '<S45>/Compare'
     *  RelationalOperator: '<S46>/Compare'
     *  RelationalOperator: '<S47>/Compare'
     *  RelationalOperator: '<S48>/Compare'
     *  RelationalOperator: '<S49>/Compare'
     *  RelationalOperator: '<S50>/Compare'
     */
    rtb_OR_lu = ((((((rtu_control_mode == CASP_LCM_LKA_STEER_ASSIST) || (rtu_control_mode == CASP_LCM_LKA_HAPTIC_INFO_1))
                    || (rtu_control_mode == CASP_LCM_LKA_HAPTIC_INFO_2)) || (rtu_control_mode ==
                    CASP_LCM_LKA_HAPTIC_INFO_3)) || (rtu_control_mode == CASP_LCM_LKA_PRE_CONTROL)) || (rtu_control_mode
                  == CASP_LCM_LKA_ESHIL));

    /* MATLAB Function: '<S3>/driver_torque_ratio' incorporates:
     *  Constant: '<S3>/config3'
     *  Constant: '<S3>/core_params2'
     *  UnitConversion: '<S39>/Unit Conversion'
     */
    /* Unit Conversion - from: cm to: m
       Expression: output = (0.01*input) + (0) */
    /* driver_torque_ratio = determineDriverTorqueRatio(st_whl_torq,veh_vel,lat_acc_limit_fac,cfg); */
    /* MATLAB Function 'driver_torque_based_ratio_reduction/driver_torque_ratio': '<S40>:1' */
    /* '<S40>:1:4' driver_torque_ratio = determineDriverTorqueRatio(st_whl_torq,veh_vel,pos_err,lane_width,veh_width,cfg,is_lka); */
    /* Info: */
    /*  required strict monotonic increasing: cfg.ref_magnitude_lut_100th_nm_x  */
    /*  required strict monotonic increasing: cfg.vel_lut_kph_x */
    /*  required strict monotonic increasing: lane_lim_margin_pos_lut_perc_x */
    /* 'determineDriverTorqueRatio:9' delta_max_ratio = single(cfg.ref_ratio_lut_100th_y(1)) - single(cfg.ref_ratio_lut_100th_y(5)); */
    /*  check if driver rampdown is configured */
    /* 'determineDriverTorqueRatio:12' if delta_max_ratio > 0 */
    if ((((si32)(*gp_lact_cfg).driver_torque_ratio.ref_ratio_lut_100th_y[0]) - ((si32)(*gp_lact_cfg).
            driver_torque_ratio.ref_ratio_lut_100th_y[4])) > 0)
    {
        /* 'determineDriverTorqueRatio:12' , */
        /* 'determineDriverTorqueRatio:14' nb_vel_configs = 4; */
        /* 'determineDriverTorqueRatio:15' nb_pos_configs = 4; */
        /* 'determineDriverTorqueRatio:16' min_ctrl_margin = single(0.1); */
        /* 'determineDriverTorqueRatio:17' min_torque_mag_delta = single(10); */
        /* 'determineDriverTorqueRatio:18' lim_fac_vel_lut_100th_z = single([0,0,0,0]); */
        /*         %% determine from current speed: driver torque shift start point(y0), last point(y1) and limit increasing factor(lane_limit_spd_fac_lut_100th_y) */
        /* 'determineDriverTorqueRatio:21' vel_lut_x = single(cfg.vel_lut_kph_x)*0.2777778; */
        /* 'determineDriverTorqueRatio:22' vel_idx=0; */
        vel_idx = -1;

        /* 'determineDriverTorqueRatio:23' for iX=1:nb_vel_configs */
        vel_fac = ((f32)(*gp_lact_cfg).driver_torque_ratio.vel_lut_kph_x[0]) * 0.277777791F;
        vel_lut_x[0] = vel_fac;

        /* 'determineDriverTorqueRatio:23' , */
        /* 'determineDriverTorqueRatio:24' if veh_vel_ms>vel_lut_x(iX) */
        if (rtu_veh_vel > vel_fac)
        {
            /* 'determineDriverTorqueRatio:24' , */
            /* 'determineDriverTorqueRatio:25' vel_idx = vel_idx + 1; */
            vel_idx = 0;
        }

        /*  calculate factor for lka */
        /* 'determineDriverTorqueRatio:28' if is_lka_mode */
        if (rtb_OR_lu)
        {
            /* 'determineDriverTorqueRatio:28' , */
            /* 'determineDriverTorqueRatio:29' lim_fac_vel_lut_100th_z(iX) = single(cfg.lka_shift_ratio_vel_lut_y1(iX)); */
            lim_fac_vel_lut_100th_z[0] = (si16)(*gp_lact_cfg).driver_torque_ratio.lka_shift_ratio_vel_lut_y1[0];

            /*  (single(cfg.lka_shift_ratio_vel_lut_y1(iX)) + single(cfg.lane_lim_ratio_pos_lut_100th_y(1))) / single(cfg.lane_lim_ratio_pos_lut_100th_y(1))*100; */
        }
        else
        {
            /* 'determineDriverTorqueRatio:30' else */
            /* 'determineDriverTorqueRatio:31' lim_fac_vel_lut_100th_z(iX) = single(cfg.lane_lim_fac_vel_lut_100th_z(iX)); */
            lim_fac_vel_lut_100th_z[0] = (si16)(*gp_lact_cfg).driver_torque_ratio.lane_lim_fac_vel_lut_100th_z[0];
        }

        vel_fac = ((f32)(*gp_lact_cfg).driver_torque_ratio.vel_lut_kph_x[1]) * 0.277777791F;
        vel_lut_x[1] = vel_fac;

        /* 'determineDriverTorqueRatio:23' , */
        /* 'determineDriverTorqueRatio:24' if veh_vel_ms>vel_lut_x(iX) */
        if (rtu_veh_vel > vel_fac)
        {
            /* 'determineDriverTorqueRatio:24' , */
            /* 'determineDriverTorqueRatio:25' vel_idx = vel_idx + 1; */
            vel_idx++;
        }

        /*  calculate factor for lka */
        /* 'determineDriverTorqueRatio:28' if is_lka_mode */
        if (rtb_OR_lu)
        {
            /* 'determineDriverTorqueRatio:28' , */
            /* 'determineDriverTorqueRatio:29' lim_fac_vel_lut_100th_z(iX) = single(cfg.lka_shift_ratio_vel_lut_y1(iX)); */
            lim_fac_vel_lut_100th_z[1] = (si16)(*gp_lact_cfg).driver_torque_ratio.lka_shift_ratio_vel_lut_y1[1];

            /*  (single(cfg.lka_shift_ratio_vel_lut_y1(iX)) + single(cfg.lane_lim_ratio_pos_lut_100th_y(1))) / single(cfg.lane_lim_ratio_pos_lut_100th_y(1))*100; */
        }
        else
        {
            /* 'determineDriverTorqueRatio:30' else */
            /* 'determineDriverTorqueRatio:31' lim_fac_vel_lut_100th_z(iX) = single(cfg.lane_lim_fac_vel_lut_100th_z(iX)); */
            lim_fac_vel_lut_100th_z[1] = (si16)(*gp_lact_cfg).driver_torque_ratio.lane_lim_fac_vel_lut_100th_z[1];
        }

        vel_fac = ((f32)(*gp_lact_cfg).driver_torque_ratio.vel_lut_kph_x[2]) * 0.277777791F;
        vel_lut_x[2] = vel_fac;

        /* 'determineDriverTorqueRatio:23' , */
        /* 'determineDriverTorqueRatio:24' if veh_vel_ms>vel_lut_x(iX) */
        if (rtu_veh_vel > vel_fac)
        {
            /* 'determineDriverTorqueRatio:24' , */
            /* 'determineDriverTorqueRatio:25' vel_idx = vel_idx + 1; */
            vel_idx++;
        }

        /*  calculate factor for lka */
        /* 'determineDriverTorqueRatio:28' if is_lka_mode */
        if (rtb_OR_lu)
        {
            /* 'determineDriverTorqueRatio:28' , */
            /* 'determineDriverTorqueRatio:29' lim_fac_vel_lut_100th_z(iX) = single(cfg.lka_shift_ratio_vel_lut_y1(iX)); */
            lim_fac_vel_lut_100th_z[2] = (si16)(*gp_lact_cfg).driver_torque_ratio.lka_shift_ratio_vel_lut_y1[2];

            /*  (single(cfg.lka_shift_ratio_vel_lut_y1(iX)) + single(cfg.lane_lim_ratio_pos_lut_100th_y(1))) / single(cfg.lane_lim_ratio_pos_lut_100th_y(1))*100; */
        }
        else
        {
            /* 'determineDriverTorqueRatio:30' else */
            /* 'determineDriverTorqueRatio:31' lim_fac_vel_lut_100th_z(iX) = single(cfg.lane_lim_fac_vel_lut_100th_z(iX)); */
            lim_fac_vel_lut_100th_z[2] = (si16)(*gp_lact_cfg).driver_torque_ratio.lane_lim_fac_vel_lut_100th_z[2];
        }

        vel_fac = ((f32)(*gp_lact_cfg).driver_torque_ratio.vel_lut_kph_x[3]) * 0.277777791F;
        vel_lut_x[3] = vel_fac;

        /* 'determineDriverTorqueRatio:23' , */
        /* 'determineDriverTorqueRatio:24' if veh_vel_ms>vel_lut_x(iX) */
        if (rtu_veh_vel > vel_fac)
        {
            /* 'determineDriverTorqueRatio:24' , */
            /* 'determineDriverTorqueRatio:25' vel_idx = vel_idx + 1; */
            vel_idx++;
        }

        /*  calculate factor for lka */
        /* 'determineDriverTorqueRatio:28' if is_lka_mode */
        if (rtb_OR_lu)
        {
            /* 'determineDriverTorqueRatio:28' , */
            /* 'determineDriverTorqueRatio:29' lim_fac_vel_lut_100th_z(iX) = single(cfg.lka_shift_ratio_vel_lut_y1(iX)); */
            lim_fac_vel_lut_100th_z[3] = (si16)(*gp_lact_cfg).driver_torque_ratio.lka_shift_ratio_vel_lut_y1[3];

            /*  (single(cfg.lka_shift_ratio_vel_lut_y1(iX)) + single(cfg.lane_lim_ratio_pos_lut_100th_y(1))) / single(cfg.lane_lim_ratio_pos_lut_100th_y(1))*100; */
        }
        else
        {
            /* 'determineDriverTorqueRatio:30' else */
            /* 'determineDriverTorqueRatio:31' lim_fac_vel_lut_100th_z(iX) = single(cfg.lane_lim_fac_vel_lut_100th_z(iX)); */
            lim_fac_vel_lut_100th_z[3] = (si16)(*gp_lact_cfg).driver_torque_ratio.lane_lim_fac_vel_lut_100th_z[3];
        }

        /* 'determineDriverTorqueRatio:34' if vel_idx < 1 */
        if ((vel_idx + 1) < 1)
        {
            /* 'determineDriverTorqueRatio:34' , */
            /* 'determineDriverTorqueRatio:35' max_torq_start1 = single(cfg.shift_mag_vel_lut_100th_nm_y0(1)); */
            max_torq_start1 = (f32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y0[0];

            /* 'determineDriverTorqueRatio:36' max_torq_shift1 = single(cfg.shift_mag_vel_lut_100th_nm_y1(1)); */
            max_torq_shift1 = (f32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y1[0];

            /* 'determineDriverTorqueRatio:37' limit_spd_fac = lim_fac_vel_lut_100th_z(1); */
            vel_fac = (f32)lim_fac_vel_lut_100th_z[0];
        }
        else if ((vel_idx + 1) > 3)
        {
            /* 'determineDriverTorqueRatio:38' elseif vel_idx > (nb_vel_configs-1) */
            /* 'determineDriverTorqueRatio:38' , */
            /* 'determineDriverTorqueRatio:39' max_torq_start1 = single(cfg.shift_mag_vel_lut_100th_nm_y0(nb_vel_configs)); */
            max_torq_start1 = (f32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y0[3];

            /* 'determineDriverTorqueRatio:40' max_torq_shift1 = single(cfg.shift_mag_vel_lut_100th_nm_y1(nb_vel_configs)); */
            max_torq_shift1 = (f32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y1[3];

            /* 'determineDriverTorqueRatio:41' limit_spd_fac = lim_fac_vel_lut_100th_z(nb_vel_configs); */
            vel_fac = (f32)lim_fac_vel_lut_100th_z[3];
        }
        else
        {
            /* 'determineDriverTorqueRatio:42' else */
            /* 'determineDriverTorqueRatio:43' vel_fac = (veh_vel_ms - vel_lut_x(vel_idx))/(vel_lut_x(vel_idx+1) -vel_lut_x(vel_idx)); */
            vel_fac = (rtu_veh_vel - vel_lut_x[vel_idx]) / (vel_lut_x[vel_idx + 1] - vel_lut_x[vel_idx]);

            /* 'determineDriverTorqueRatio:44' max_torq_start1 = vel_fac * single(cfg.shift_mag_vel_lut_100th_nm_y0(vel_idx+1) - cfg.shift_mag_vel_lut_100th_nm_y0(vel_idx)) + single(cfg.shift_mag_vel_lut_100th_nm_y0(vel_idx)); */
            max_mag_delta = ((si32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y0[vel_idx + 1]) -
                ((si32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y0[(vel_idx)]);
            if (max_mag_delta > 127)
            {
                max_mag_delta = 127;
            }
            else if (max_mag_delta < -128)
            {
                max_mag_delta = -128;
            }
            else
            {
                /* no actions */
            }

            max_torq_start1 = (vel_fac * ((f32)max_mag_delta)) + ((f32)(*gp_lact_cfg).
                driver_torque_ratio.shift_mag_vel_lut_100th_nm_y0[(vel_idx)]);

            /* 'determineDriverTorqueRatio:45' max_torq_shift1 = vel_fac * single(cfg.shift_mag_vel_lut_100th_nm_y1(vel_idx+1) - cfg.shift_mag_vel_lut_100th_nm_y1(vel_idx)) + single(cfg.shift_mag_vel_lut_100th_nm_y1(vel_idx)); */
            max_mag_delta = ((si32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y1[vel_idx + 1]) -
                ((si32)(*gp_lact_cfg).driver_torque_ratio.shift_mag_vel_lut_100th_nm_y1[(vel_idx)]);
            if (max_mag_delta > 127)
            {
                max_mag_delta = 127;
            }
            else if (max_mag_delta < -128)
            {
                max_mag_delta = -128;
            }
            else
            {
                /* no actions */
            }

            max_torq_shift1 = (vel_fac * ((f32)max_mag_delta)) + ((f32)(*gp_lact_cfg).
                driver_torque_ratio.shift_mag_vel_lut_100th_nm_y1[(vel_idx)]);

            /* 'determineDriverTorqueRatio:46' limit_spd_fac = vel_fac * (lim_fac_vel_lut_100th_z(vel_idx+1) - lim_fac_vel_lut_100th_z(vel_idx)) + lim_fac_vel_lut_100th_z(vel_idx); */
            vel_fac = (vel_fac * ((f32)((si32)(((si32)lim_fac_vel_lut_100th_z[vel_idx + 1]) - ((si32)
                           lim_fac_vel_lut_100th_z[vel_idx]))))) + ((f32)lim_fac_vel_lut_100th_z[vel_idx]);
        }

        /*         %% search ratio from driver torque */
        /* 'determineDriverTorqueRatio:50' max_torq_start = max_torq_start1; */
        /* 'determineDriverTorqueRatio:51' max_mag_delta = single(cfg.ref_magnitude_lut_100th_nm_x(5)-cfg.ref_magnitude_lut_100th_nm_x(1)); */
        qY = ((u32)(*gp_lact_cfg).driver_torque_ratio.ref_magnitude_lut_100th_nm_x[4]) -
            /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/ /*MW:OvSatOk*/ ((u32)
            (*gp_lact_cfg).driver_torque_ratio.ref_magnitude_lut_100th_nm_x[0]);
        if (qY > ((u32)(*gp_lact_cfg).driver_torque_ratio.ref_magnitude_lut_100th_nm_x[4]))
        {
            qY = 0U;
        }

        /* 'determineDriverTorqueRatio:52' st_whl_abs_torq = abs(st_whl_torq_mnm) - (single(cfg.ref_magnitude_lut_100th_nm_x(1))*10 + max_torq_start*10); */
        st_whl_abs_torq = MTLI_AbsF32(rtu_steer_wheel_torque) - ((((f32)(*gp_lact_cfg).
            driver_torque_ratio.ref_magnitude_lut_100th_nm_x[0]) * 10.0F) + (max_torq_start1 * 10.0F));

        /*         %% sum different maximal torque shifts + limit maximal possilbe shift */
        /* 'determineDriverTorqueRatio:55' max_torq_shift = max_torq_shift1 - max_torq_start1; */
        /* 'determineDriverTorqueRatio:56' max_torq_shift = max([max_torq_shift,-(max_mag_delta-min_torque_mag_delta)]); */
        vel_mag_fac = max_torq_shift1 - max_torq_start1;

        /*         %% determine ratio based on given lookup tables and shift torque */
        /* 'determineDriverTorqueRatio:59' if st_whl_abs_torq > single(0) */
        if (st_whl_abs_torq > 0.0F)
        {
            /* 'determineDriverTorqueRatio:59' , */
            /* 'determineDriverTorqueRatio:60' prev_ref_mag = single(0); */
            max_torq_shift1 = 0.0F;

            /* 'determineDriverTorqueRatio:61' vel_mag_fac = (single(1) + max_torq_shift / max_mag_delta)*single(10); */
            if (vel_mag_fac < (-(((f32)qY) - 10.0F)))
            {
                vel_mag_fac = -(((f32)qY) - 10.0F);
            }

            vel_mag_fac = ((vel_mag_fac / ((f32)qY)) + 1.0F) * 10.0F;

            /*  set to minimum ratio when driver torque is higher as last magnitude table entry */
            /* 'determineDriverTorqueRatio:63' dtorque_ratio_perc = single(cfg.ref_ratio_lut_100th_y(5)); */
            max_torq_start1 = (f32)(*gp_lact_cfg).driver_torque_ratio.ref_ratio_lut_100th_y[4];

            /* 'determineDriverTorqueRatio:64' for iX=2:5 */
            max_mag_delta = 0;
            exitg1 = FALSE;
            while (((exitg1 ? ((u32)1U) : ((u32)0U)) == FALSE) && (max_mag_delta < 4))
            {
                /* 'determineDriverTorqueRatio:64' , */
                /*  determine next torque magnitude threshold with considering of velocity based shift */
                /* 'determineDriverTorqueRatio:66' ref_mag = single(cfg.ref_magnitude_lut_100th_nm_x(iX)-(cfg.ref_magnitude_lut_100th_nm_x(1)))*vel_mag_fac; */
                vel_idx = (si32)(*gp_lact_cfg).driver_torque_ratio.ref_magnitude_lut_100th_nm_x[max_mag_delta + 1];
                qY = ((u32)vel_idx) - /*MW:operator MISRA2012:D4.1 CERT-C:INT30-C 'Justifying MISRA C rule violation'*/
                    /*MW:OvSatOk*/ ((u32)(*gp_lact_cfg).driver_torque_ratio.ref_magnitude_lut_100th_nm_x[0]);
                if (qY > ((u32)vel_idx))
                {
                    qY = 0U;
                }

                ref_mag = ((f32)qY) * vel_mag_fac;

                /*  when driver torque range is found determine ratio factor with interpolation */
                /* 'determineDriverTorqueRatio:68' if st_whl_abs_torq < ref_mag */
                if (st_whl_abs_torq < ref_mag)
                {
                    /* 'determineDriverTorqueRatio:68' , */
                    /* 'determineDriverTorqueRatio:69' ref_mag_fac = (st_whl_abs_torq - prev_ref_mag)/(ref_mag - prev_ref_mag); */
                    max_torq_start1 = (st_whl_abs_torq - max_torq_shift1) / (ref_mag - max_torq_shift1);

                    /* 'determineDriverTorqueRatio:70' dtorque_ratio_perc =  single(cfg.ref_ratio_lut_100th_y(iX))*ref_mag_fac + single(cfg.ref_ratio_lut_100th_y(iX-1))*(1-ref_mag_fac); */
                    max_torq_start1 = (((f32)(*gp_lact_cfg).driver_torque_ratio.ref_ratio_lut_100th_y[max_mag_delta + 1])
                                       * max_torq_start1) + (((f32)(*gp_lact_cfg).
                        driver_torque_ratio.ref_ratio_lut_100th_y[(max_mag_delta)]) * (1.0F - max_torq_start1));
                    exitg1 = TRUE;
                }
                else
                {
                    /* 'determineDriverTorqueRatio:73' prev_ref_mag = ref_mag; */
                    max_torq_shift1 = ref_mag;
                    max_mag_delta++;
                }
            }
        }
        else
        {
            /* 'determineDriverTorqueRatio:75' else */
            /*  if driver torque below the first value - no rampdown */
            /* 'determineDriverTorqueRatio:77' dtorque_ratio_perc = single(cfg.ref_ratio_lut_100th_y(1)); */
            max_torq_start1 = (f32)(*gp_lact_cfg).driver_torque_ratio.ref_ratio_lut_100th_y[0];
        }

        /*         %% limit rampdown with respect to control margin(distance lane center to lane border) */
        /* 'determineDriverTorqueRatio:81' if is_lka_mode */
        if (rtb_OR_lu)
        {
            /* 'determineDriverTorqueRatio:81' , */
            /* 'determineDriverTorqueRatio:82' ratio_min_limit_fac_perc = single(100); */
            max_torq_shift1 = 100.0F;
        }
        else
        {
            /* 'determineDriverTorqueRatio:83' else */
            /*  determine perc margin relative to lane border */
            /* 'determineDriverTorqueRatio:85' dist_to_border = (lane_width - veh_width)*single(0.5); */
            st_whl_abs_torq = (rtu_internal_bus->lane_width - (0.01F * ((f32)(*gp_lact_var_config).
                                 veh_dimensions.vehicle_width_cm))) * 0.5F;

            /* 'determineDriverTorqueRatio:86' ctrl_margin = min([max([dist_to_border,min_ctrl_margin]), single(cfg.lane_lim_max_ctrl_margin_cm)*0.01]); */
            if (st_whl_abs_torq < 0.1F)
            {
                vel_mag_fac = 0.1F;
            }
            else
            {
                vel_mag_fac = st_whl_abs_torq;
            }

            max_torq_shift1 = ((f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_max_ctrl_margin_cm) * 0.01F;

            /* 'determineDriverTorqueRatio:87' margin_rel_to_border_perc = ( abs(pos_err_m) - dist_to_border)/ctrl_margin *single(100); */
            if (vel_mag_fac > max_torq_shift1)
            {
                vel_mag_fac = max_torq_shift1;
            }

            st_whl_abs_torq = ((MTLI_AbsF32(rtu_internal_bus->err_pos) - st_whl_abs_torq) / vel_mag_fac) * 100.0F;

            /*  check relevant value in lookup */
            /* 'determineDriverTorqueRatio:89' prev_lut_x = single(cfg.lane_lim_margin_pos_lut_perc_x(1)); */
            max_mag_delta = (si32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_margin_pos_lut_perc_x[0];

            /* 'determineDriverTorqueRatio:90' if (margin_rel_to_border_perc > prev_lut_x) */
            if (st_whl_abs_torq > ((f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_margin_pos_lut_perc_x[0]))
            {
                /*  init limit value to last value */
                /* 'determineDriverTorqueRatio:92' ratio_min_limit_fac_perc = single(cfg.lane_lim_ratio_pos_lut_100th_y(4)); */
                max_torq_shift1 = (f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_ratio_pos_lut_100th_y[3];

                /* 'determineDriverTorqueRatio:93' for iX=2:nb_pos_configs */
                vel_idx = 1;
                exitg1 = FALSE;
                while (((exitg1 ? ((u32)1U) : ((u32)0U)) == FALSE) && ((vel_idx - 1) < 3))
                {
                    /* 'determineDriverTorqueRatio:93' , */
                    /* 'determineDriverTorqueRatio:94' curr_lut_x = single(cfg.lane_lim_margin_pos_lut_perc_x(iX)); */
                    /*  check if between two values */
                    /* 'determineDriverTorqueRatio:96' if margin_rel_to_border_perc < single(cfg.lane_lim_margin_pos_lut_perc_x(iX)) */
                    if (st_whl_abs_torq < ((f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_margin_pos_lut_perc_x
                                           [(vel_idx)]))
                    {
                        /* 'determineDriverTorqueRatio:96' , */
                        /* 'determineDriverTorqueRatio:97' tmp_lut_fac = (margin_rel_to_border_perc - prev_lut_x) / (curr_lut_x - prev_lut_x); */
                        st_whl_abs_torq = (st_whl_abs_torq - ((f32)max_mag_delta)) / ((f32)((si32)(((si32)(*gp_lact_cfg)
                            .driver_torque_ratio.lane_lim_margin_pos_lut_perc_x[(vel_idx)]) - max_mag_delta)));

                        /* 'determineDriverTorqueRatio:98' ratio_min_limit_fac_perc = single(cfg.lane_lim_ratio_pos_lut_100th_y(iX))*tmp_lut_fac +  single(cfg.lane_lim_ratio_pos_lut_100th_y(iX-1))*(1- tmp_lut_fac); */
                        max_torq_shift1 = (((f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_ratio_pos_lut_100th_y
                                            [(vel_idx)]) * st_whl_abs_torq) + (((f32)(*gp_lact_cfg).
                            driver_torque_ratio.lane_lim_ratio_pos_lut_100th_y[vel_idx - 1]) * (1.0F - st_whl_abs_torq));
                        exitg1 = TRUE;
                    }
                    else
                    {
                        /* 'determineDriverTorqueRatio:101' prev_lut_x = curr_lut_x; */
                        max_mag_delta = (si32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_margin_pos_lut_perc_x[(vel_idx)];
                        vel_idx++;
                    }
                }
            }
            else
            {
                /* 'determineDriverTorqueRatio:103' else */
                /* 'determineDriverTorqueRatio:104' ratio_min_limit_fac_perc = single(cfg.lane_lim_ratio_pos_lut_100th_y(1)); */
                max_torq_shift1 = (f32)(*gp_lact_cfg).driver_torque_ratio.lane_lim_ratio_pos_lut_100th_y[0];
            }
        }

        /*  add speed dependent factor to ratio limit */
        /* 'determineDriverTorqueRatio:108' ratio_min_limit_fac_perc2 = min(ratio_min_limit_fac_perc * limit_spd_fac *single(0.01),100); */
        /*  consider when lateral acceleration limit is reached, here limitation will be deactivated */
        /* 'determineDriverTorqueRatio:110' ratio_min_limit_fac = ratio_min_limit_fac_perc2*single(0.01); */
        /*         %% determine ration with considering of ratio rampdown limiting */
        /* 'determineDriverTorqueRatio:113' driver_torque_ratio = max([dtorque_ratio_perc*0.01,ratio_min_limit_fac]); */
        vel_mag_fac = max_torq_start1 * 0.01F;
        max_torq_shift1 = MTLI_MinF32((max_torq_shift1 * vel_fac) * 0.01F, 100.0F) * 0.01F;
        if (vel_mag_fac < max_torq_shift1)
        {
            rtb_driver_torque_ratio = max_torq_shift1;
        }
        else
        {
            rtb_driver_torque_ratio = vel_mag_fac;
        }
    }
    else
    {
        /* 'determineDriverTorqueRatio:115' else */
        /*  in case config is set to deactivate the function */
        /* 'determineDriverTorqueRatio:117' driver_torque_ratio = single(1); */
        rtb_driver_torque_ratio = 1.0F;
    }

    /* End of MATLAB Function: '<S3>/driver_torque_ratio' */

    /* Switch: '<S3>/Switch' incorporates:
     *  Constant: '<S35>/Constant'
     *  Constant: '<S36>/Constant'
     *  Constant: '<S3>/Constant'
     *  Constant: '<S3>/core_params1'
     *  Logic: '<S3>/Logical Operator'
     *  Product: '<S3>/Multiply2'
     *  RelationalOperator: '<S35>/Compare'
     *  RelationalOperator: '<S36>/Compare'
     */
    if (((rtu_steer_wheel_torque * rtu_control_torque) < 0.0F) || ((*gp_lact_cfg).use_torque_ratio_ramp_down_mode2 > 0U))
    {
        rtb_driver_torque_ratio_raw = rtb_driver_torque_ratio;
    }
    else
    {
        rtb_driver_torque_ratio_raw = 1.0F;
    }

    /* End of Switch: '<S3>/Switch' */

    /* Outputs for Atomic SubSystem: '<S3>/first_order_low_pass_with_cut_off_freq_and_reset' */
    /* Math: '<S41>/Math Function' incorporates:
     *  Constant: '<S3>/config4'
     *  Constant: '<S41>/Constant'
     *  Constant: '<S41>/TIMESTEP'
     *  Product: '<S41>/Product'
     *
     * About '<S41>/Math Function':
     *  Operator: exp
     */
    MTLI_ExpF32Wrap(&rtb_MathFunction, ((*gp_lact_cfg).out_1order_filter_torq_ratio_hz * 0.02F) * -6.28318548F);

    /* Outputs for Atomic SubSystem: '<S41>/first_order_IIR_filter_w_reset' */
    /* Delay: '<S44>/Delay' incorporates:
     *  RelationalOperator: '<S44>/Relational Operator'
     *  UnitDelay: '<S44>/Unit Delay'
     */
    LACT_out_DW.icLoad = ((((si32)(rtb_FixPtRelationalOperator ? 1 : 0)) > ((si32)(LACT_out_DW.UnitDelay_DSTATE ? 1 : 0)))
                          || (LACT_out_DW.icLoad));
    if (LACT_out_DW.icLoad)
    {
        LACT_out_DW.Delay_DSTATE = rtb_driver_torque_ratio_raw;
    }

    /* Sum: '<S44>/Sum2' incorporates:
     *  Delay: '<S44>/Delay'
     *  Fcn: '<S44>/Fcn'
     *  Product: '<S44>/Product'
     *  Product: '<S44>/Product1'
     */
    rtb_Sum2 = (rtb_driver_torque_ratio_raw * (1.0F - rtb_MathFunction)) + (rtb_MathFunction * LACT_out_DW.Delay_DSTATE);

    /* Update for UnitDelay: '<S44>/Unit Delay' */
    LACT_out_DW.UnitDelay_DSTATE = rtb_FixPtRelationalOperator;

    /* Update for Delay: '<S44>/Delay' */
    LACT_out_DW.icLoad = FALSE;
    LACT_out_DW.Delay_DSTATE = rtb_Sum2;

    /* End of Outputs for SubSystem: '<S41>/first_order_IIR_filter_w_reset' */
    /* End of Outputs for SubSystem: '<S3>/first_order_low_pass_with_cut_off_freq_and_reset' */

    /* Switch: '<S3>/Switch3' incorporates:
     *  Constant: '<S3>/config2'
     *  DataTypeConversion: '<S3>/Data Type Conversion'
     *  Gain: '<S3>/Gain2'
     */
    if (rtb_OR_lu)
    {
        vel_fac = 0.1F * ((f32)(*gp_lact_cfg).lka_torq_ratio_up_lim_10th_ps);
    }
    else
    {
        vel_fac = rtu_internal_bus->lcs_ratio_ramp_up_rate;
    }

    /* Outputs for Atomic SubSystem: '<S3>/rate_limiter_with_reset' */
    /* Constant: '<S3>/Constant1' incorporates:
     *  Constant: '<S3>/TIMESTEP'
     *  SignalConversion generated from: '<S3>/rate_limiter_with_reset'
     *  Switch: '<S3>/Switch3'
     */
    LACT_out_rate_limiter_with_reset_o(FALSE, vel_fac, rtb_Sum2, rtb_Sum2, 0.02F, &rtb_DifferenceInputs2,
        &rtb_Compare_f0, &LACT_out_ConstB.rate_limiter_with_reset_o, &LACT_out_DW.rate_limiter_with_reset_o);

    /* End of Outputs for SubSystem: '<S3>/rate_limiter_with_reset' */

    /* Switch: '<S3>/Switch1' incorporates:
     *  Constant: '<S3>/config1'
     *  Constant: '<S3>/config2'
     *  DataTypeConversion: '<S3>/Data Type Conversion1'
     */
    if (rtb_OR_lu)
    {
        tmp = (u16)(*gp_lact_cfg).lka_torq_ratio_up_lim_10th_ps;
    }
    else
    {
        tmp = (*gp_lact_cfg).driver_torque_ratio.adv_ramp_up_freeze_cfg.default_up_rate_limit_100th_ps;
    }

    /* Switch: '<S3>/Switch2' incorporates:
     *  Constant: '<S38>/Constant'
     *  RelationalOperator: '<S38>/Compare'
     *  Switch: '<S3>/Switch1'
     */
    if (tmp > 0U)
    {
        *rty_torque_based_ratio = rtb_DifferenceInputs2;
    }
    else
    {
        *rty_torque_based_ratio = rtb_Sum2;
    }

    /* End of Switch: '<S3>/Switch2' */

    /* Update for UnitDelay: '<S37>/Delay Input1'
     *
     * Block description for '<S37>/Delay Input1':
     *
     *  Store in Global RAM
     */
    LACT_out_DW.DelayInput1_DSTATE = rtu_control_mode;
}

/*
 * Output and update for atomic system:
 *    '<S4>/min_max'
 *    '<S4>/min_max2'
 *    '<S4>/min_max3'
 *    '<S4>/min_max4'
 */
f32 LACT_out_min_max(f32 rtu_In, u16 rtp_max_abs)
{
    f32 rty_Out_0;

    /* Switch: '<S60>/Switch2' incorporates:
     *  Constant: '<S55>/max'
     *  DataTypeConversion: '<S55>/Data Type Conversion'
     *  RelationalOperator: '<S60>/LowerRelop1'
     *  RelationalOperator: '<S60>/UpperRelop'
     *  Switch: '<S60>/Switch'
     *  UnaryMinus: '<S59>/Unary Minus4'
     */
    if (rtu_In > ((f32)rtp_max_abs))
    {
        rty_Out_0 = (f32)rtp_max_abs;
    }
    else if (rtu_In < (-((f32)rtp_max_abs)))
    {
        /* Switch: '<S60>/Switch' incorporates:
         *  UnaryMinus: '<S59>/Unary Minus4'
         */
        rty_Out_0 = -((f32)rtp_max_abs);
    }
    else
    {
        rty_Out_0 = rtu_In;
    }

    /* End of Switch: '<S60>/Switch2' */
    return rty_Out_0;
}

/* Output and update for atomic system: '<Root>/driver_torque_rampdown' */
void LACT_out_driver_torque_rampdown(void)
{
    f32 rtb_Multiply2_b;
    f32 rtb_MultiportSwitch2;
    f32 rtb_Switch2;
    f32 rtb_Switch2_b3;
    f32 rtb_Switch2_f;
    f32 rtb_Switch2_o;
    f32 rtb_UnitConversion_ni;

    /* UnitConversion: '<S53>/Unit Conversion' */
    /* Unit Conversion - from: N*m to: mN*m
       Expression: output = (1000*input) + (0) */
    rtb_UnitConversion_ni = 1000.0F * LACT_out_DW.control_torque_freezed;

    /* Outputs for Atomic SubSystem: '<S4>/min_max3' */
    rtb_Switch2_o = LACT_out_min_max(rtb_UnitConversion_ni, (*gp_lact_cfg).out_vhf_torque_lim_mnm);

    /* End of Outputs for SubSystem: '<S4>/min_max3' */

    /* Outputs for Atomic SubSystem: '<S4>/min_max4' */
    rtb_Switch2 = LACT_out_min_max(rtb_UnitConversion_ni, (*gp_lact_cfg).out_tja_torque_lim_mnm);

    /* End of Outputs for SubSystem: '<S4>/min_max4' */

    /* Outputs for Atomic SubSystem: '<S4>/min_max2' */
    rtb_Switch2_b3 = LACT_out_min_max(rtb_UnitConversion_ni, (*gp_lact_cfg).out_lcs_torque_lim_mnm);

    /* End of Outputs for SubSystem: '<S4>/min_max2' */

    /* Product: '<S4>/Multiply2' */
    rtb_Multiply2_b = rtb_Switch2_b3 * LACT_out_DW.Switch2;

    /* Outputs for Atomic SubSystem: '<S4>/min_max' */
    rtb_Switch2_f = LACT_out_min_max(rtb_UnitConversion_ni, (*gp_lact_cfg).out_elka_torque_lim_mnm);

    /* End of Outputs for SubSystem: '<S4>/min_max' */

    /* MultiPortSwitch: '<S4>/Multiport Switch2' incorporates:
     *  Constant: '<S4>/Constant1'
     *  Product: '<S4>/Multiply'
     *  Product: '<S4>/Multiply1'
     *  Product: '<S4>/Multiply3'
     */
    switch (LACT_out_DW.saved_control_mode)
    {
      case CASP_LCM_LKA_PRE_CONTROL:
      case CASP_LCM_LKA_HAPTIC_INFO_1:
      case CASP_LCM_LKA_HAPTIC_INFO_2:
      case CASP_LCM_LKA_HAPTIC_INFO_3:
      case CASP_LCM_LKA_STEER_ASSIST:
      case CASP_LCM_EMERGENCY_STEER:
      case CASP_LCM_LKA_ESHIL:
        rtb_MultiportSwitch2 = rtb_Switch2_f * LACT_out_DW.Switch2;
        break;

      case CASP_LCM_LCS_LDW:
        rtb_MultiportSwitch2 = rtb_Multiply2_b;
        break;

      case CASP_LCM_LCS_HIGH:
        rtb_MultiportSwitch2 = rtb_Multiply2_b;
        break;

      case CASP_LCM_LCS_VF:
        rtb_MultiportSwitch2 = rtb_Switch2_o * LACT_out_DW.Switch2;
        break;

      case CASP_LCM_LCS_LOW:
        rtb_MultiportSwitch2 = rtb_Switch2 * LACT_out_DW.Switch2;
        break;

      default:
        rtb_MultiportSwitch2 = 0.0F;
        break;
    }

    /* End of MultiPortSwitch: '<S4>/Multiport Switch2' */

    /* UnitConversion: '<S54>/Unit Conversion' */
    /* Unit Conversion - from: mN*m to: N*m
       Expression: output = (0.001*input) + (0) */
    LACT_out_DW.UnitConversion = 0.001F * rtb_MultiportSwitch2;
}

/* Output and update for atomic system: '<Root>/final_torque_request_generation' */
void LACT_out_final_torque_request_generation(void)
{
    f32 u0;

    /* Product: '<S5>/Product1' incorporates:
     *  DataTypeConversion: '<S5>/Data Type Conversion1'
     */
    u0 = ((f32)LACT_out_rtu_internal_bus->torque_ratio) * LACT_out_DW.Switch2;

    /* Saturate: '<S5>/Saturation' */
    if (u0 > 100.0F)
    {
        u0 = 100.0F;
    }
    else if (u0 < 0.0F)
    {
        u0 = 0.0F;
    }
    else
    {
        /* no actions */
    }

    /* DataTypeConversion: '<S5>/Data Type Conversion2' incorporates:
     *  Saturate: '<S5>/Saturation'
     */
    *LACT_out_rty_steering_control_factor = (u8)MTLI_RoundF32(u0);

    /* Product: '<S5>/Product3' incorporates:
     *  Constant: '<S5>/Constant'
     *  DataTypeConversion: '<S5>/Data Type Conversion1'
     */
    *LACT_out_rty_torque_request = (LACT_out_DW.torque_request_bridged * ((f32)LACT_out_rtu_internal_bus->torque_ratio))
        * LACT_PERC2FAC;
}

/* Output and update for atomic system: '<S6>/simple_flip_flop_E' */
void LACT_out_simple_flip_flop_E(bool_T rtu_E_prior, bool_T rtu_R, bool_T *rty_flag, DW_simple_flip_flop_E_LACT_out_T
    *localDW)
{
    /* Logic: '<S71>/Logical Operator6' incorporates:
     *  Logic: '<S71>/Logical Operator2'
     *  Logic: '<S71>/Logical Operator3'
     *  UnitDelay: '<S71>/Unit Delay'
     */
    *rty_flag = (rtu_E_prior || ((!rtu_R) && (localDW->UnitDelay_DSTATE)));

    /* Update for UnitDelay: '<S71>/Unit Delay' */
    localDW->UnitDelay_DSTATE = *rty_flag;
}

/* Output and update for atomic system: '<Root>/freeze_control_torque' */
void LACT_out_freeze_control_torque(void)
{
    si16 rtb_Subtract;

    /* Sum: '<S6>/Subtract' incorporates:
     *  DataTypeConversion: '<S6>/Data Type Conversion2'
     *  Delay: '<S6>/Delay'
     */
    rtb_Subtract = (si16)(((si32)LACT_out_rtu_internal_bus->torque_ratio) - ((si32)LACT_out_DW.Delay_DSTATE_c));

    /* Outputs for Atomic SubSystem: '<S6>/simple_flip_flop_E' */
    /* RelationalOperator: '<S69>/Compare' incorporates:
     *  Constant: '<S67>/Constant'
     *  Constant: '<S68>/Constant'
     *  Constant: '<S69>/Constant'
     *  Constant: '<S70>/Constant'
     *  DataTypeConversion: '<S6>/Data Type Conversion2'
     *  Logic: '<S6>/Logical Operator'
     *  RelationalOperator: '<S67>/Compare'
     *  RelationalOperator: '<S68>/Compare'
     *  RelationalOperator: '<S70>/Compare'
     */
    LACT_out_simple_flip_flop_E((rtb_Subtract < 0), (((rtb_Subtract > 0) || (LACT_out_rtu_internal_bus->torque_ratio ==
        100U)) || (LACT_out_rtu_internal_bus->torque_ratio == 0U)), &LACT_out_DW.LogicalOperator6,
        &LACT_out_DW.simple_flip_flop_E);

    /* End of Outputs for SubSystem: '<S6>/simple_flip_flop_E' */

    /* Switch: '<S6>/Switch' incorporates:
     *  Delay: '<S6>/Delay1'
     */
    if (LACT_out_DW.LogicalOperator6)
    {
        LACT_out_DW.control_torque_freezed = LACT_out_DW.Delay1_DSTATE;
    }
    else
    {
        LACT_out_DW.control_torque_freezed = LACT_out_rtu_control_torque;
    }

    /* End of Switch: '<S6>/Switch' */

    /* Update for Delay: '<S6>/Delay' incorporates:
     *  DataTypeConversion: '<S6>/Data Type Conversion2'
     */
    LACT_out_DW.Delay_DSTATE_c = (si16)LACT_out_rtu_internal_bus->torque_ratio;

    /* Update for Delay: '<S6>/Delay1' */
    LACT_out_DW.Delay1_DSTATE = LACT_out_DW.control_torque_freezed;
}

/* Output and update for atomic system: '<Root>/sign_based_rate_limit' */
void LACT_out_sign_based_rate_limit(void)
{
    f32 e;
    f32 e_dec;
    f32 e_inc;
    f32 rtb_Gain;
    f32 rtb_Gain1;
    f32 rtb_UnitDelay2_g;
    f32 x_idx_1;
    si32 iindx;
    u16 rtb_Switch1_g_out_rate_rampdown_nmps;
    u16 rtb_Switch1_g_out_rate_rampup_nmps;

    /* Switch: '<S8>/Switch1' incorporates:
     *  Constant: '<S72>/Constant'
     *  Constant: '<S73>/Constant'
     *  Constant: '<S74>/Constant'
     *  Constant: '<S75>/Constant'
     *  Constant: '<S76>/Constant'
     *  Constant: '<S77>/Constant'
     *  Constant: '<S78>/Constant'
     *  Constant: '<S8>/Constant1'
     *  Logic: '<S8>/OR'
     *  RelationalOperator: '<S72>/Compare'
     *  RelationalOperator: '<S73>/Compare'
     *  RelationalOperator: '<S74>/Compare'
     *  RelationalOperator: '<S75>/Compare'
     *  RelationalOperator: '<S76>/Compare'
     *  RelationalOperator: '<S77>/Compare'
     *  RelationalOperator: '<S78>/Compare'
     *  Switch: '<S8>/Switch'
     */
    if (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_EMERGENCY_STEER)
    {
        rtb_Switch1_g_out_rate_rampup_nmps = (*gp_lact_cfg).out_rate_limit_ess.out_rate_rampup_nmps;
        rtb_Switch1_g_out_rate_rampdown_nmps = (*gp_lact_cfg).out_rate_limit_ess.out_rate_rampdown_nmps;
    }
    else if ((((((LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_STEER_ASSIST) ||
                 (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_1)) ||
                (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_2)) ||
               (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_HAPTIC_INFO_3)) ||
              (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_PRE_CONTROL)) ||
             (LACT_out_rtu_internal_bus->control_mode == CASP_LCM_LKA_ESHIL))
    {
        /* Switch: '<S8>/Switch1' incorporates:
         *  Constant: '<S8>/Constant2'
         *  Switch: '<S8>/Switch'
         */
        rtb_Switch1_g_out_rate_rampup_nmps = (*gp_lact_cfg).out_rate_limit_elka.out_rate_rampup_nmps;
        rtb_Switch1_g_out_rate_rampdown_nmps = (*gp_lact_cfg).out_rate_limit_elka.out_rate_rampdown_nmps;
    }
    else
    {
        /* Switch: '<S8>/Switch1' incorporates:
         *  Constant: '<S8>/Constant3'
         *  Switch: '<S8>/Switch'
         */
        rtb_Switch1_g_out_rate_rampup_nmps = (*gp_lact_cfg).out_rate_limit_lcs.out_rate_rampup_nmps;
        rtb_Switch1_g_out_rate_rampdown_nmps = (*gp_lact_cfg).out_rate_limit_lcs.out_rate_rampdown_nmps;
    }

    /* End of Switch: '<S8>/Switch1' */

    /* Gain: '<S8>/Gain' incorporates:
     *  DataTypeConversion: '<S8>/Data Type Conversion1'
     *  Switch: '<S8>/Switch1'
     */
    rtb_Gain = 0.02F * ((f32)rtb_Switch1_g_out_rate_rampup_nmps);

    /* Gain: '<S8>/Gain1' incorporates:
     *  DataTypeConversion: '<S8>/Data Type Conversion2'
     *  Switch: '<S8>/Switch1'
     */
    rtb_Gain1 = 0.02F * ((f32)rtb_Switch1_g_out_rate_rampdown_nmps);

    /* UnitDelay: '<S8>/Unit Delay2' */
    rtb_UnitDelay2_g = LACT_out_DW.UnitDelay2_DSTATE;

    /* MATLAB Function: '<S8>/Dynamic_absolute_rate_limit' */
    /*  error between output and input */
    /* MATLAB Function 'sign_based_rate_limit/Dynamic_absolute_rate_limit': '<S79>:1' */
    /* '<S79>:1:4' e = u-y_p; */
    e = LACT_out_DW.UnitConversion - rtb_UnitDelay2_g;

    /* '<S79>:1:5' e_inc = min(e,up); */
    /* '<S79>:1:6' e_inc = max(e_inc,-up); */
    e_inc = MTLI_MaxF32(MTLI_MinF32(e, rtb_Gain), -rtb_Gain);

    /* '<S79>:1:7' e_dec = min(e,lo); */
    /* '<S79>:1:8' e_dec = max(e_dec,-lo); */
    e_dec = MTLI_MaxF32(MTLI_MinF32(e, rtb_Gain1), -rtb_Gain1);

    /*  if sign of error and previous output are the same, determine increase. */
    /*  Otherwise determine decrease; */
    /*  sign(y_p) == sign(e)   */
    /* '<S79>:1:13' if (y_p * e >= 0) */
    if ((rtb_UnitDelay2_g * e) >= 0.0F)
    {
        /* '<S79>:1:14' y = y_p+e_inc; */
        e = rtb_UnitDelay2_g + e_inc;
    }
    else
    {
        /* '<S79>:1:15' else */
        /* '<S79>:1:16' y = y_p+e_dec; */
        e = rtb_UnitDelay2_g + e_dec;
    }

    /*  if a zero crossing, take the minimum of both rate limit */
    /* sign(y) ~= sign(y_p) */
    /* '<S79>:1:20' if ( (y * y_p) < 0 ) */
    if ((e * rtb_UnitDelay2_g) < 0.0F)
    {
        /* '<S79>:1:21' [e_min,idx] = min([abs(e_inc),abs(e_dec)]); */
        e = MTLI_AbsF32(e_inc);
        x_idx_1 = MTLI_AbsF32(e_dec);
        if (e > x_idx_1)
        {
            e = x_idx_1;
            iindx = 2;
        }
        else
        {
            iindx = 1;
        }

        /* '<S79>:1:22' if idx == 1 */
        if (iindx == 1)
        {
            /* '<S79>:1:23' e_min = e_min*sign(e_inc); */
            if (e_inc < 0.0F)
            {
                iindx = -1;
            }
            else
            {
                iindx = (e_inc > 0.0F) ? ((si32)1) : ((si32)0);
            }

            e_inc = e * ((f32)iindx);
        }
        else
        {
            /* '<S79>:1:24' else */
            /* '<S79>:1:25' e_min = e_min*sign(e_dec); */
            if (e_dec < 0.0F)
            {
                iindx = -1;
            }
            else
            {
                iindx = (e_dec > 0.0F) ? ((si32)1) : ((si32)0);
            }

            e_inc = e * ((f32)iindx);
        }

        /* '<S79>:1:27' y = y_p+e_min; */
        e = rtb_UnitDelay2_g + e_inc;
    }

    /* '<S79>:1:30' control_torque_filtered = y; */
    LACT_out_DW.control_torque_filtered = e;

    /* End of MATLAB Function: '<S8>/Dynamic_absolute_rate_limit' */

    /* Update for UnitDelay: '<S8>/Unit Delay2' */
    LACT_out_DW.UnitDelay2_DSTATE = LACT_out_DW.control_torque_filtered;
}

/* System initialize for referenced model: 'LACT_out' */
void LACT_out_Init(void)
{
    /* SystemInitialize for Atomic SubSystem: '<Root>/driver_torque_based_ratio_reduction' */
    LACT_out_driver_torque_based_ratio_reduction_Init();

    /* End of SystemInitialize for SubSystem: '<Root>/driver_torque_based_ratio_reduction' */

    /* SystemInitialize for Atomic SubSystem: '<Root>/bridging_gradual_rate'
     *
     * Block requirements for '<Root>/bridging_gradual_rate':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_949
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_133
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_139
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_140
     *  5. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_141
     *  6. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_143
     */
    LACT_out_bridging_gradual_rate_Init();

    /* End of SystemInitialize for SubSystem: '<Root>/bridging_gradual_rate' */
}

/* Disable for referenced model: 'LACT_out' */
void LACT_out_Disable(void)
{
    /* Disable for Atomic SubSystem: '<Root>/bridging_gradual_rate'
     *
     * Block requirements for '<Root>/bridging_gradual_rate':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_949
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_133
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_139
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_140
     *  5. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_141
     *  6. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_143
     */
    LACT_out_bridging_gradual_rate_Disable();

    /* End of Disable for SubSystem: '<Root>/bridging_gradual_rate' */
}

/* Output and update for referenced model: 'LACT_out' */
void LACT_out(const LACT_internal_bus_T *rtu_internal_bus, const LACT_veh_data_T *rtu_vehicle_bus, f32
              rtu_pre_control_value, f32 rtu_control_torque, f32 *rty_torque_request, u8 *rty_steering_control_factor)
{

#if LACT_DEBUG_EMB == 1

    f32 tmp;

#endif

    LACT_out_rtu_internal_bus = rtu_internal_bus;
    LACT_out_rtu_pre_control_value = rtu_pre_control_value;
    LACT_out_rtu_control_torque = rtu_control_torque;
    LACT_out_rty_torque_request = rty_torque_request;
    LACT_out_rty_steering_control_factor = rty_steering_control_factor;

    /* Outputs for Atomic SubSystem: '<Root>/freeze_control_torque'
     *
     * Block requirements for '<Root>/freeze_control_torque':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_176
     */
    LACT_out_freeze_control_torque();

    /* End of Outputs for SubSystem: '<Root>/freeze_control_torque' */

    /* Switch: '<S7>/Switch' incorporates:
     *  Delay: '<S7>/Delay'
     */
    if (LACT_out_DW.LogicalOperator6)
    {
        LACT_out_DW.saved_control_mode = LACT_out_DW.Delay_DSTATE_h;
    }
    else
    {
        LACT_out_DW.saved_control_mode = rtu_internal_bus->control_mode;
    }

    /* End of Switch: '<S7>/Switch' */

    /* Outputs for Atomic SubSystem: '<Root>/driver_torque_based_ratio_reduction' */
    LACT_out_driver_torque_based_ratio_reduction(LACT_out_DW.saved_control_mode, LACT_out_DW.control_torque_freezed,
        rtu_vehicle_bus->steer_wheel_torque_mnm, rtu_vehicle_bus->speed, rtu_internal_bus, &LACT_out_DW.Switch2);

    /* End of Outputs for SubSystem: '<Root>/driver_torque_based_ratio_reduction' */

    /* Outputs for Atomic SubSystem: '<Root>/driver_torque_rampdown'
     *
     * Block requirements for '<Root>/driver_torque_rampdown':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_155
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_156
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_157
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_159
     *  5. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_132
     */
    LACT_out_driver_torque_rampdown();

    /* End of Outputs for SubSystem: '<Root>/driver_torque_rampdown' */

    /* Outputs for Atomic SubSystem: '<Root>/sign_based_rate_limit'
     *
     * Block requirements for '<Root>/sign_based_rate_limit':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_160
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_162
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_163
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_164
     *  5. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_165
     *  6. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_166
     *  7. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_167
     *  8. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_168
     */
    LACT_out_sign_based_rate_limit();

    /* End of Outputs for SubSystem: '<Root>/sign_based_rate_limit' */

    /* Outputs for Atomic SubSystem: '<Root>/add_torque_request_components'
     *
     * Block requirements for '<Root>/add_torque_request_components':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_182
     */
    LACT_out_add_torque_request_components();

    /* End of Outputs for SubSystem: '<Root>/add_torque_request_components' */

    /* Outputs for Atomic SubSystem: '<Root>/write_debug' */
#if LACT_DEBUG_EMB == 1

    /* Outputs for Atomic SubSystem: '<S9>/debug_on' */
    /* DataTypeConversion: '<S81>/Data Type Conversion' incorporates:
     *  UnitConversion: '<S82>/Unit Conversion'
     */
    /* Unit Conversion - from: N*m to: mN*m
       Expression: output = (1000*input) + (0) */
    tmp = floorf(1000.0F * LACT_out_DW.torque_request_raw);
    if (tmp < 32768.0F)
    {
        if (tmp >= -32768.0F)
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_torque_request_raw_mnm = (si16)tmp;
        }
        else
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_torque_request_raw_mnm = SI16_MIN;
        }
    }
    else
    {
        /* DataStoreWrite: '<S81>/Data Store Write1' */
        (*gp_lact_dbg_data).out_torque_request_raw_mnm = SI16_MAX;
    }

    /* End of DataTypeConversion: '<S81>/Data Type Conversion' */

    /* DataTypeConversion: '<S81>/Data Type Conversion1' incorporates:
     *  UnitConversion: '<S83>/Unit Conversion'
     */
    tmp = floorf(1000.0F * LACT_out_DW.control_torque_filtered);
    if (tmp < 32768.0F)
    {
        if (tmp >= -32768.0F)
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_control_torque_filt_mnm = (si16)tmp;
        }
        else
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_control_torque_filt_mnm = SI16_MIN;
        }
    }
    else
    {
        /* DataStoreWrite: '<S81>/Data Store Write1' */
        (*gp_lact_dbg_data).out_control_torque_filt_mnm = SI16_MAX;
    }

    /* End of DataTypeConversion: '<S81>/Data Type Conversion1' */

    /* DataTypeConversion: '<S81>/Data Type Conversion2' incorporates:
     *  Gain: '<S81>/Gain'
     */
    tmp = 100.0F * LACT_out_DW.Switch2;
    if (tmp < 256.0F)
    {
        if (tmp >= 0.0F)
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_torque_based_ratio_perc = (u8)tmp;
        }
        else
        {
            /* DataStoreWrite: '<S81>/Data Store Write1' */
            (*gp_lact_dbg_data).out_torque_based_ratio_perc = 0U;
        }
    }
    else
    {
        /* DataStoreWrite: '<S81>/Data Store Write1' */
        (*gp_lact_dbg_data).out_torque_based_ratio_perc = U8_MAX;
    }

    /* End of DataTypeConversion: '<S81>/Data Type Conversion2' */
    /* End of Outputs for SubSystem: '<S9>/debug_on' */
#endif

    /* End of Outputs for SubSystem: '<Root>/write_debug' */

    /* Outputs for Atomic SubSystem: '<Root>/bridging_gradual_rate'
     *
     * Block requirements for '<Root>/bridging_gradual_rate':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_949
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_133
     *  3. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_139
     *  4. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_140
     *  5. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_141
     *  6. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_143
     */
    LACT_out_bridging_gradual_rate();

    /* End of Outputs for SubSystem: '<Root>/bridging_gradual_rate' */

    /* Outputs for Atomic SubSystem: '<Root>/final_torque_request_generation'
     *
     * Block requirements for '<Root>/final_torque_request_generation':
     *  1. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_174
     *  2. Implements 30190_SWReqSpec_ADSP_Motion_Control: SwReq_644
     */
    LACT_out_final_torque_request_generation();

    /* End of Outputs for SubSystem: '<Root>/final_torque_request_generation' */

    /* Update for Delay: '<S7>/Delay' */
    LACT_out_DW.Delay_DSTATE_h = LACT_out_DW.saved_control_mode;
}

/* Model initialize function */
void LACT_out_initialize(void)
{
    /* Registration code */

    /* states (dwork) */
    (void) memset((void *)&LACT_out_DW, 0,
                  sizeof(DW_LACT_out_f_T));

    {
        LACT_out_DW.saved_control_mode = CASP_LCM_NONE;
    }

    LACT_out_PrevZCX.Delay_Reset_ZCE = POS_ZCSIG;
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
