/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file lact_dbg.h
 * \ingroup LACT
 * \brief
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    lact_dbg.h
 * Architect: Dominik Lenk
 * Owner:     Gerald Koudijs
 * User:      rbensema
 * Date:      2024-10-18 12:50:54
 *
 */

#ifndef I_LACT_DBG_H
#define I_LACT_DBG_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup LACT
 * \{
 */

/**
 */
struct LACT_dbg_data_S
{
    /**
     * Calcuated ideal steering wheel angle based on the curvature
     * 
     * Unit: 100th degree
     */
    si16 lact_swa_open_loop_100th_deg;
    /**
     * Steering  wheel angle request to a vehicle wheel angle interface
     * 
     * Unit: 100th degree
     */
    si16 lact_swa_cmd_out_100th_deg;
    /**
     * Straight integral contribution to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lact_swa_intstraight_term_100th_deg;
    /**
     * pre control torque request
     * 
     * Unit: mN*m
     */
    si16 lact_precontrol_torque_mnm;
    /**
     * haptic info torque request
     * 
     * Unit: mN*m
     */
    si16 lact_haptic_info_torque_mnm;
    /**
     * Torque request from the feedback controller
     * 
     * Unit: mN*m
     */
    si16 lact_control_torque_mnm;
    /**
     * Total torque request, without scaling factor
     * 
     * Unit: mN*m
     */
    si16 lact_torque_request_out_mnm;
    /**
     * Contribution of the position term to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_pos_term_100th_deg;
    /**
     * Contribution of the cap term to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_cap_term_100th_deg;
    /**
     * Contribution of the curve integral to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_intcurv_term_100th_deg;
    /**
     * Contribution of the feedforward to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_ffwd_term_100th_deg;
    /**
     * Contribution of the yaw rate to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_yawrate_term_100th_deg;
    /**
     * Contribution of the road banking to the steering wheel angle request
     * 
     * Unit: 100th degree
     */
    si16 lc_swa_rbanking_term_100th_deg;
    /**
     * Feedforward derivative of the open loop wheel angle value in the low level controller
     * 
     * Unit: mN*m
     */
    si16 llc_ffwd_d_term_mnm;
    /**
     * Feedforward proportial to the open loop wheel angle value in the low level controller
     * 
     * Unit: mN*m
     */
    si16 llc_ffwd_p_term_mnm;
    /**
     * Propoertional term based on the wheel angle error
     * 
     * Unit: mN*m
     */
    si16 llc_p_term_mnm;
    /**
     * Derivative term based on the wheel angle error
     * 
     * Unit: mN*m
     */
    si16 llc_d_term_mnm;
    /**
     * integral term based on the wheel angle error
     * 
     * Unit: mN*m
     */
    si16 llc_i_term_mnm;
    /**
     * Wheel angle request as input to the low level feedback controller
     * 
     * Unit: 100th degree
     */
    si16 swa_unfilt_cmd_100th_deg;
    /**
     * Steering wheel angle stay below the maximum lateral acceleration
     * 
     * Unit: 100th degree
     */
    si16 swa_ay_limit_100th_deg;
    /**
     * Torque request without lateral acceleration saturation
     * 
     * Unit: mN*m
     */
    si16 llc_control_torque_raw_mnm;
    /**
     * The filtered control torque before mergin with haptic and pre control.
     * 
     * Unit: mN*m
     */
    si16 out_control_torque_filt_mnm;
    /**
     * The raw merged torque request, before scaling with instruction value ratio and bridging tha gaps between pre
     * control, haptic and steer assist.
     * 
     * Unit: mN*m
     */
    si16 out_torque_request_raw_mnm;
	 /**
     * current dynamic estimated understeer gradient which used for steering wheel angle limitation
     * 
     * Unit: -
     */
    u16 dyn_understeer_gradient_1000th;
    /**
    * current ratio up rate limit for advanced Steering ratio ramp up freezing
    * 
    * Unit: 1/s
    */
    u16 lcs_ratio_up_rate_limit_100th_ps;
    /**
     * Ratio for driver torque based ramp down
     * 
     * Range: [0, 100]
     * Unit: %
     */
    u8 out_torque_based_ratio_perc;
    /**
     * position error limitation which is applied to the input position error
     * 
     * Range: [0, 255]
     * Unit: cm
     */
    u8 applied_pos_err_limit_cm;
    /**
     * cap error limitation which is applied to the input cap error
     * 
     * Range: [0, 255]
     * Unit: mrad
     */
    u8 applied_cap_err_limit_mrad;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_LACT_DBG_H */
