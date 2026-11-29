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

/** \file ebpl.h
 * \ingroup ebpl
 * \brief Emergency Brake Planning Worker
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    ebpl.h
 * Architect: Tobias Schwalb
 * Owner:     Andrew Azmy
 * User:      dlenk
 * Date:      2020-01-23 14:54:51
 *
 */

#ifndef I_EBPL_H
#define I_EBPL_H

/******************************************************************************
** Includes
******************************************************************************/
#include "dstdbool.h"

#include "cafc.h"

#include "ebpl_cfg.h"
#include "ebpl_types.h"
#if (defined (XEBPL_DBG_ENABLE))
#include "ebpl_dbg.h"
#endif /* (defined (XEBPL_DBG_ENABLE)) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ebpl
 * \{
 */

/*****************************************************************************
** Declaration of exported variables
******************************************************************************/
/**
 * Standard input structure containing pointers to input buffers
 */
struct EBPL_input_S
{
    /**
     * Possible Collision Target
     */
    const struct CAFC_collision_target_list_S* collision_targets;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    /**
     * Possible Collision Target originating from (external) cv tracker
     */
    const struct CAFC_collision_target_list_S* collision_targets_cv;
#endif
    /**
     * Timestamp of the position
     * Unit: microseconds
     * Resolution: 2us
     * Range: [0, 2*U32_MAX]
     */
    u32 timestamp_2us;
    /**
     * Current speed of the vehicle.
     * Unit: km/h
     * Resolution: 1/100
     * Range: [0, 300]
     */
    u16 veh_speed_100thkmh;
    /** \brief Yaw velocity of the vehicle.
     * Unit: deg/s
     * Resolution: 360/65536 (U16F)
     * Range: [-180, 180[
     */
    si16 yaw_rate_u16f_s;
    /** \brief acceleration in units of 1mm/s*s */
    si16 long_acc_mm_per_s2;
    /**
     * Current driving direction of the vehicle.
     * Unit: -
     * Resolution: -
     * Range: CAPP_DD_BACKWARD - CAPP_DD_UNKNOWN - FORWARD
     */
    enum CAPP_dr_dir_E veh_driving_dir;
    /**
     * Sensitivity level of forward colliwion warning.
     * Unit: -
     * Resolution: -
     * Range: EBPL_FCW_SENSITIVITY_LOW, EBPL_FCW_SENSITIVITY_MID,EBPL_FCW_SENSITIVITY_HIGH
     */
    enum CAFC_fcw_sensitivity_E fcw_sensitivity;
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct EBPL_output_S
{
    /**
     * Brake control commend to be respected
     */
    struct CAFC_brake_control_S* brake_control;
    u8 brake_target_idx;
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    u8 brake_target_idx_cv;
#endif
};

/******************************************************************************
** Declaration of exported function prototypes
******************************************************************************/
/**
 * Update function of the module. The p_output data is derived from the given input data.
 *
 * It is required to set all worker configuration types and to call MODU_Reset() before the first call of this
 * function.
 * It is required that the worker is in state CAPP_STATE_STANDBY before the call of this function.
 * It is required to call MODU_GetState() and MODU_GetError() afterwards to check if an error occurred during execution
 * of the function.
 * It is required to call MODU_Reset() in case the worker goes into state CAPP_STATE_ERROR with error code
 * CAPP_ERR_CRITICAL after the call of this function.
 *
 * \param[in] p_input Input data for the worker
 * \param[in] p_output Output data of the worker
 */
void EBPL_Update(const struct EBPL_input_S* const p_input, struct EBPL_output_S* p_output);

/**
 * This function performs the complete reset of the module.
 *
 * All stored data is erased and set to a defined state. The configuration parameters are set to the default
 * configuration values. The default configuration can be changed by calling COMP_SetConfig() afterwards.
 */
void EBPL_Init(void);

/**
 * This function performs the complete reset of the module.
 *
 * This function sets all worker internal variables to initial default values (except for variables related to the
 * initialization data).
 *
 * It is required to call this function at startup before the first call of MODU_Update() or when the system shall be
 * reset.
 * It is required that all worker initialization data (module configuration, non-volatile data, variant configuration)
 * is set and valid before the this function is called. If this function fails it will not be possible to call
 * MODU_Update().
 */
void EBPL_Reset(void);

/**
 * This function performs the reset of the module config.
 * The vehicle config of the module not unchanged.
 */
void EBPL_ResetModuConfig(void);

/**
 * Set the vehicle configuration.
 * \param[in] p_vehicle_cfg A pointer to the vehicle configuration.
 */
void EBPL_SetVehicleCfg(
    const struct CAPP_vehicle_geometry_S* const p_vehicle_cfg);
/**
 * Set the worker configuration.
 *
 * If this function is not called a default configuration is used that is set during the initialization of the worker.
 *
 * \return TRUE if config was set successfully, FALSE if one or more config values are inside the wrong range.
 * \param[in] p_config Pointer to worker configuration structure.
 */
void EBPL_SetConfig(const struct EBPL_cfg_S* p_config);

/**
 * Get the worker state.
 *
 * \return The state of the worker.
 */
enum CAPP_state_E EBPL_GetState(void);

/**
 * Get the worker error code.
 *
 * An error is returned only once. After the call of this function the error code is reset to CAPP_ERR_NONE. The error
 * code will only be unequal to CAPP_ERR_NONE if the same error happens again or another error occurs.
 *
 * \return The worker error code.
 */
enum CAPP_error_code_E EBPL_GetError(void);
/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EBPL_H */
