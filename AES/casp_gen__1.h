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
 * \file casp_gen.h
 * \ingroup CASP
 * \brief Generic Definitions of the Platform
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_gen.h
 * Architect: Dominik Lenk
 * Owner:     Dominik Lenk
 * User:      maly
 * Date:      2024-03-04 13:14:10
 *
 */

#ifndef I_CASP_GEN_H
#define I_CASP_GEN_H

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
enum CASP_cruise_brake_pattern_E
{
    /**
     */
    CASP_CBP_WO_BRAKE = 0,
    /**
     */
    CASP_CBP_TAP_DOWN = 1,
    /**
     */
    CASP_CBP_W_BRAKE = 2
};

/**
 */
enum CASP_market_country_E
{
    /**
     */
    CASP_MC_JAPAN = 0,
    /**
     */
    CASP_MC_NAFTA = 1,
    /**
     */
    CASP_MC_EU = 2,
    /**
     */
    CASP_MC_CHINA = 3,
    /**
     */
    CASP_MC_UK = 4,
    /**
     */
    CASP_MC_OTHERS = 5
};

/**
 */
enum CASP_steer_wheel_pos_E
{
    /**
     */
    CASP_SWP_LH = 0,
    /**
     */
    CASP_SWP_RH = 1
};

/**
 */
enum CASP_transmission_type_E
{
    /**
     */
    CASP_TT_UNKNOWN = 0,
    /**
     */
    CASP_TT_CVT = 1,
    /**
     */
    CASP_TT_AT = 2,
    /**
     */
    CASP_TT_MT = 3
};

/**
 * Generic side enum, containing only LEFT, RIGHT and UNKNOWN.
 */
enum CASP_side_E
{
    /**
     * Side unknown.
     */
    CASP_SIDE_UNKNOWN = 0,
    /**
     * Left side.
     */
    CASP_SIDE_LEFT = 1,
    /**
     * Right side.
     */
    CASP_SIDE_RIGHT = 2,
    /**
     * side is not determined
     */
    CASP_SIDE_NONE = 3
};

/**
 * Enumeration to indicate a side relative to the driving side.
 */
enum CASP_vehicle_side_E
{
    /**
     */
    CASP_VSI_NONE = 0,
    /**
     */
    CASP_VSI_DRIVER = 1,
    /**
     */
    CASP_VSI_PASSENGER = 2,
    /**
     */
    CASP_VSI_BOTH = 3
};

/**
 * Enumeration defining Worker Error States
 */
enum CASP_error_code_E
{
    /**
     * A critical error has occurred inside the module.
     */
    CASP_EC_CRITICAL = 0,
    /**
     * No error, module is running in normal mode.
     */
    CASP_EC_NONE = 1,
    /**
     * One or more of the required worker configuration sets are not valid (parameters are not inside the required
     * range or required interface has not been called).
     */
    CASP_EC_CONFIG_INVALID = 2,
    /**
     * This error is set after the call of MODU_Init(). It will stay until all config types are set and MODU_Reset() is
     * called.
     */
    CASP_EC_SETUP_INCOMPLETE = 3,
    /**
     * This error is set if MODU_Update() was called while the worker state is not CASP_SC_STANDBY.
     */
    CASP_EC_NOT_IN_STANDBY = 4,
    /**
     * One or several MODU_Update() mandatory input values are null.
     */
    CASP_EC_INPUT_NULL = 5,
    /**
     * One or several MODU_Update() available input values are not in the specified range or are corrupted (only for
     * additional checks, range checks against min/max of CASP elements are already done by MW/WCTL).
     */
    CASP_EC_INPUT_INVALID = 6,
    /**
     * One or several MODU_Update() output values are null.
     */
    CASP_EC_OUTPUT_NULL = 7,
    /**
     * One or several MODU_Update() output values are not in the specified range or are corrupted (only for additional
     * checks, range checks against min/max of CASP elements are already done by MW/WCTL).
     */
    CASP_EC_OUTPUT_INVALID = 8
};

/**
 * Enumeration defining worker states.
 */
enum CASP_status_code_E
{
    /**
     * Worker is in error state. Details about the error can be found by calling MODU_GetError(). 
     * 
     * ATTENTION: It is required to call MODU_Reset() before further processing can be done and to get a valid output
     * again.
     */
    CASP_SC_ERROR = 0,
    /**
     * Standby state of the module. Everything is set up correctly but no data is processed currently.
     */
    CASP_SC_STANDBY = 1,
    /**
     * Module is currently generating output data from input data.
     */
    CASP_SC_UPDATING = 2
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_GEN_H */
