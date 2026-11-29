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

/** \file ebpl_cfg.h
 * \ingroup ebpl
 * \brief Emergency Brake Planning Worker Configuration
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    ebpl_cfg.h
 * Architect: Tobias Schwalb
 * Owner:     Andrew Azmy
 * User:      dlenk
 * Date:      2020-01-21 16:12:58
 *
 */

#ifndef I_EBPL_CFG_H
#define I_EBPL_CFG_H

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/

#include "dstring.h"
#include "dstdint.h"
#include "dassert.h"

#include "colt_cfg.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ebpl
 * \{
 */

/******************************************************************************
** Definition of exported symbolic constants
******************************************************************************/
/*
 * TET/TIT filtration
 * 0 Disable
 * 1 Enable
 */
#ifndef PERSISTENCE_BRAKING_COMMAND_FILTER
#define PERSISTENCE_BRAKING_COMMAND_FILTER 1
#endif

#ifndef EBPL_LOG_GROUP
#define EBPL_LOG_GROUP (0)
#endif


/* Operational speed range */
#define MIN_ABS_HOST_VEL_CMPS                   0U     /*   0 km/h */
#define MAX_ABS_HOST_VEL_CMPS                   5000U  /* 180 km/h */

/* Applied brake forces */
#define EBPL_MED_BRAKING_DECEL_CMPS2             500U
#define EBPL_DBS_MAX_BRAKING_DECEL_CMPS2        1200U
#define EBPL_DBS_MIN_DRIVER_BRAKING_DECEL_CMPS2  300U

/* Upper and lower bound for full brake ttc threshold */
#define TTC_THRS_LIMIT_LO_MS 500U
#define FB_TTC_THR_LIMIT_HI_MS 1600U

/*
 * Constant ttc threshold increments,
 * i.e. time added to full brake threshold in ms
 */
#define TTC_INCR_FCW1_LATE_MS   1700U
#define TTC_INCR_FCW2_LATE_MS   1300U
#define TTC_INCR_FCW1_STD_MS    1600U
#define TTC_INCR_FCW2_STD_MS    1200U
#define TTC_INCR_FCW1_EARLY_MS  1500U
#define TTC_INCR_FCW2_EARLY_MS  1100U

#define INCR_TTC_PROCESSING_DELAY_FWD_MS 115U
#define INCR_TTC_PROCESSING_DELAY_BWD_MS 300U
#define DECR_TTC_PREFILL_FCW2_MS 500U

/*
 * Safety margin configuration values.
 * The safety margin lineary increases with host speed.
 *
 * Safety margin high speed and low speed */
#define EBPL_DIST_SAFETY_MARGIN_BACKWARD_CM 100U
#define EBPL_DIST_SAFETY_MARGIN_HS_CM       100U
#define EBPL_DIST_SAFETY_MARGIN_LS_CM        20U
/* Host speed Safety margin high speed and low speed */
#define EBPL_SPEED_LIN_SAFETY_MARGIN_START_CMPS  278U  // 12.8 km/h
#define EBPL_SPEED_LIN_SAFETY_MARGIN_END_CMPS    2361U // 108.6 km/h

#define EBPL_MAX_BRAKE_JERK_APPLIED_DMPS3       120U

/* AEB/FCW are disabled by driver brake, i.e. accel_host < 0.
 * Since this is handled by the surrounding state machine, we internally
 * use a (lower) host accel thrs to limit unneeded FP analysis effort */
#define EBPL_INTERNAL_AEB_FCW_HOST_ACCEL_THRS_MPS2    -0.75f

/*
 * TET/TIT filter configuration.
 * Not to be changed from outside.
 */
#if PERSISTENCE_BRAKING_COMMAND_FILTER
    #define NUM_OF_BRAKES 5
    #define NUM_OF_WARNS 4

    #define TET_PREFILL_MS           (100U)
    #define TET_PARTIAL_BRAKE_MS     (100U)
    #define TET_FULL_BRAKE_MS        (100U)
    #define TET_PRIMARY_WARNING_MS   (100U)
    #define TET_SECONDARY_WARNING_MS (100U)

    #define TIT_BRAKE_MIN_MS         (50U)  /* This one must always be the smallest ot the TIT values */
    #define TIT_PREFILL_MS           TIT_BRAKE_MIN_MS
    #define TIT_PARTIAL_BRAKE_MS     TIT_BRAKE_MIN_MS
    #define TIT_FULL_BRAKE_MS        TIT_BRAKE_MIN_MS
    #define TIT_PRIMARY_WARNING_MS   TIT_BRAKE_MIN_MS
    #define TIT_SECONDARY_WARNING_MS TIT_BRAKE_MIN_MS
#endif

/*****************************************************************************
** Definition of local types (typedef, enum, struct)
******************************************************************************/
/**
 * Main EBPL configuration structure.
 */
struct EBPL_cfg_S
{
    /**
     * Operational range: minimum absolute host velocity for AEB activation.
     * Range: [0, 65535]
     * Unit: centimetres per second.
     */
    u16 min_abs_host_vel_cmps;
    /**
     * Operational range: maximum absolute host velocity for AEB activation.
     * Range: [0, 65535]
     * Unit: centimetres per second
     */
    u16 max_abs_host_vel_cmps;
    /**
     * Full brake deceleration while driving forward.
     * Range: [0, 65535]
     * Unit: centimetres per square seconds.
     */
    u16 full_brake_decel_fwd_cmps2;
    /**
     * Full brake deceleration while driving backward.
     * Range: [0, 65535]
     * Unit: centimetres per square seconds.
     */
    u16 full_brake_decel_bwd_cmps2;
    /**
     * Partial brake deceleration.
     * Range: [0, 65535]
     * Unit: centimetres per square seconds.
     */
    u16 partial_brake_decel_cmps2;
    /**
     * Maximum deceleration applied during driver brake support.
     * Range: [0, 65535]
     * Unit: centimetres per square seconds.
     */
    u16 dbs_max_brake_decel_cmps2;
    /**
     * Minimum deceleration applied by the driver to enable dbs.
     * Range: [0, 65535]
     * Unit: centimetres per square seconds.
     */
    u16 dbs_min_driver_brake_decel_cmps2;
    /**
     * Ttc increment to be added to full brake threshold because of processing delay (when driving forward).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_proc_delay_fwd_ms;
    /**
     * Ttc increment to be added to full brake threshold because of processing delay (when driving backward).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_proc_delay_bwd_ms;
    /**
     * Time to be subtracted from fcw secondary warning to apply brake prefill.
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_decr_prefill_fcw2_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw primary warning
     * in mode late (i.e. low sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw1_late_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw primary warning
     * in mode standard (i.e. medium sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw1_std_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw primary warning
     * in mode early (i.e. high sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw1_early_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw secondary warning
     * in mode late (i.e. low sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw2_late_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw secondary warning
     * in mode standard (i.e. medium sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw2_std_ms;
    /**
     * Ttc increment to be added to full brake threshold for fcw secondary warning
     * in mode early (i.e. high sensitivity).
     * Range: [0, 65535]
     * Unit: milliseconds
     */
    u16 ttc_incr_fcw2_early_ms;
    /**
     * Host velocity at which linear increase of safety margin starts.
     * Range: [0, 65535]
     * Unit: centimetres per second
     */
    u16 lin_safety_margin_host_speed_start_cmps;
    /**
     * Host velocity at which linear increase of safety margin stopps.
     * Range: [0, 65535]
     * Unit: centimetres per second
     */
    u16 lin_safety_margin_host_speed_end_cmps;
    /**
     * Safety margin to brake target centimetres.
     * Range: [0, 255]
     * Unit: Centimeters
     */
    u8 safety_margin_backward_cm;
    /**
     * Safety margin to brake target centimetres.
     * Range: [0, 255]
     * Unit: Centimeters
     */
    u8 safety_margin_hs_cm;
    /**
     * Safety margin to brake target for low speed centimetres.
     * Range: [0, 255]
     * Unit: Centimeters
     */
    u8 safety_margin_ls_cm;
    /**
     * Applied jerk till reaching given brake force.
     * Range: [0, 65535]
     * Unit: centimetres per cubed seconds.
     */
    u8 brake_jerk_dmps3;
    /**
     * Limit the maximum brake force for radar only object to this much.
     * Correspondes to enum EBPL_brake_command_type_E
     */
    u8 max_brake_radar_only_obj;
    /**
     * Flag indicating whether driver brake support is enabled.
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T enable_dbs;
};

/**
 * \brief EBPL vehicle configuration structure.
 */
struct EBPL_veh_cfg_S
{
    /**
     * The width of the host vehicle in cm.
     *
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 host_width_cm;
};

/**
 * Get the configuration parameters of the worker.
 *
 * When no configuration parameters are set the default configuration parameters are returned.
 *
 * \param[out] p_config Pointer to the worker configuration structure.
 */
void EBPL_GetConfig(struct EBPL_cfg_S* config);

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EBPL_CFG_H */
