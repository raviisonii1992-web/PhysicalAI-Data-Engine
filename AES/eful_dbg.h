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
 * \file eful_dbg.h
 * \ingroup EFUL
 * \brief ADSP AEB/ESS Function Logic Worker Configuration
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    eful_dbg.h
 * Architect: Dominik Lenk
 * Owner:     Amjad Elshenawy
 * User:      nmohamed
 * Date:      2025-07-08 17:32:37
 *
 */

#ifndef I_EFUL_DBG_H
#define I_EFUL_DBG_H

#include "dstdbool.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup EFUL
 * \{
 */

/**
 */
struct EFUL_dbg_data_S
{
    /**
     */
    bool_T ess_switch_on;
    /**
     */
    bool_T ess_on;
    /**
     */
    bool_T ess_active;
    /**
     */
    bool_T speed_range_flag;
    /**
     */
    bool_T lane_width_flag;
    /**
     */
    bool_T lateral_acceleration_valid;
    /**
     */
    bool_T driver_overrule_flag;
    /**
     */
    bool_T driver_ovrl_str;
    /**
     */
    bool_T driver_ovrl_gas_pedal;
    /**
     */
    bool_T driver_ovrl_braking_pressed;
    /**
     */
    bool_T maneuver_completed;
    /**
     */
    bool_T inhibit_flag;
    /**
     */
    bool_T vehicle_sensor_fail_condition;
    /**
     */
    bool_T driving_direction_invalid;
    /**
     */
    bool_T hands_off_flag;
    /**
     */
    bool_T ess_scenario_valid;
    /**
     */
    bool_T pot_coll_detected_adj_lane;
    /**
     */
    bool_T coll_target_change;
    /**
     */
    bool_T adjacent_lane_invalid;
    /**
     */
    bool_T max_procedure_time_over;
    /**
     */
    bool_T coll_target_lost_flag;
    /**
     */
    bool_T is_return_path_allowed;
    /**
     */
    bool_T is_wait_time_exceeded;
    /**
     */
    bool_T fail_flag;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EFUL_DBG_H */
