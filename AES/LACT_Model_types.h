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
 *  \file LACT_Model_types.h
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

#ifndef LACT_Model_types_h_
#define LACT_Model_types_h_
#include "sim_casp_fun.h"
#include "sim_lact_cfg.h"
#include "sim_casp_ext.h"
#include "sim_DADI_full_cfg_S.h"
#include "sim_casp_ego.h"
#include "sim_lact_nvm.h"
#include "dstdint.h"
#include "dfloat.h"
#include "replacement_bool_type.h"
#include "sim_lact_dbg.h"
#include "sim_casp_ctl.h"

/* Includes for objects with custom storage classes */
#include "lact_internal.h"

/*
 * Check that imported macros with storage class "ImportedDefine" are defined
 */
#ifndef LACT_DEBUG_EMB
#error The value of parameter "LACT_DEBUG_EMB" is not defined
#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_pre_lookup_T_
#define DEFINED_TYPEDEF_FOR_LACT_pre_lookup_T_

typedef struct
{
    u32 index;
    f32 fraction;
}
LACT_pre_lookup_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_internal_bus_T_
#define DEFINED_TYPEDEF_FOR_LACT_internal_bus_T_

typedef struct
{
    /* Pre lookup for speed array */
    LACT_pre_lookup_T speed_pre_lookup;
    f32 err_pos_lah;
    f32 err_pos;

    /* Current angular orientation of the host vehicles steering wheel angle originis defined by the orientation of the steering wheel when driving straight.Defined as positive if the steering wheel is turned with the meaning to drivea left turn in forward direction. */
    f32 err_cap;
    f32 curvature;
    f32 lane_width;
    f32 lat_speed_left_boundary;
    f32 lat_speed_right_boundary;
    f32 open_loop_wheel_angle;
    CASP_lat_control_mode_T control_mode;
    CASP_ego_lane_departure_stat_T departure_status;
    u8 torque_ratio;
    bool_T is_curve;
    f32 lah_curvature;
    f32 lat_acc_limit;
    f32 ffwd_jerk_limit;
    f32 cap_jerk_limit;
    f32 road_angle;
    f32 dyn_est_understeer_grad;
    f32 applied_pos_err_lim;
    f32 err_pos_rate;
    f32 lcs_ratio_ramp_up_rate;
    f32 applied_cap_err_lim;
    f32 ffwd_acc_limit;
}
LACT_internal_bus_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_veh_data_T_
#define DEFINED_TYPEDEF_FOR_LACT_veh_data_T_

typedef struct
{
    f32 speed;
    f32 yaw_rate;
    f32 lateral_acceleration;
    f32 wheel_angle;
    f32 steer_wheel_torque_mnm;
    f32 hands_off_time_ms;
    bool_T is_standstill;
    f32 wheel_angle_offset;
}
LACT_veh_data_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_err_multiplier_T_
#define DEFINED_TYPEDEF_FOR_LACT_err_multiplier_T_

typedef struct
{
    /* extra multiplier for position error */
    f32 multi_pos_err;

    /* extra multiplier for cap error */
    f32 multi_cap_err;
}
LACT_err_multiplier_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_core_debug_T_
#define DEFINED_TYPEDEF_FOR_LACT_core_debug_T_

typedef struct
{
    /* Contribution of the position term to the steering wheel angle request */
    f32 lc_wa_pos_term_rad;

    /* Contribution of the cap term to the steering wheel angle request */
    f32 lc_wa_cap_term_rad;

    /* Contribution of the curve integral to the steering wheel angle request */
    f32 lc_wa_intcurv_term_rad;

    /* Contribution of the feedforward to the steering wheel angle request */
    f32 lc_wa_ffwd_term_rad;

    /* Contribution of the yaw rate to the steering wheel angle request */
    f32 lc_wa_yawrate_term_rad;

    /* Contribution of the road banking to the steering wheel angle request */
    f32 lc_swa_rbanking_term_rad;
}
LACT_core_debug_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_llc_debug_T_
#define DEFINED_TYPEDEF_FOR_LACT_llc_debug_T_

typedef struct
{
    /* Feedforward derivative of the open loop wheel angle value in the low level controller */
    f32 llc_ffwd_d_term_nm;

    /* Feedforward proportial to the open loop wheel angle value in the low level controller */
    f32 llc_ffwd_p_term_nm;

    /* Propoertional term based on the wheel angle error */
    f32 llc_p_term_nm;

    /* Derivative term based on the wheel angle error */
    f32 llc_d_term_nm;

    /* integral term based on the wheel angle error */
    f32 llc_i_term_nm;

    /* Torque request without lateral acceleration saturation */
    f32 llc_control_torque_raw_nm;
}
LACT_llc_debug_T;

#endif

#ifndef DEFINED_TYPEDEF_FOR_LACT_core_filter_debug_T_
#define DEFINED_TYPEDEF_FOR_LACT_core_filter_debug_T_

typedef struct
{
    /* Wheel angle request as input to the low level feedback controller */
    f32 wa_unfilt_cmd_rad;

    /* Steering wheel angle stay below the maximum lateral acceleration */
    f32 wa_ay_limit_rad;
}
LACT_core_filter_debug_T;

#endif
#endif                                 /* LACT_Model_types_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
