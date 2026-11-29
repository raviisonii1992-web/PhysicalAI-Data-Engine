/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file cafm.h
 *
 * \ingroup cafm
 * \brief   CAFM configurations.
 *
 */
 
#ifndef I_CAFM_H
#define I_CAFM_H

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"

#include "capp.h"

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
#include "colt_cfg.h"
#include "ebpl_cfg.h"
#include "ebpl_types.h"
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
#include "dgaf_cfg.h"
#endif
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
#include "rcwm_cfg.h"
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
#include "lcam_loc.h"
#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
#include "dowm_loc.h"
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
#include "mois_types.h"
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
#include "bsis_cfg.h"
#endif

#include "cafc.h"
#include "cafc_zpy.h"

#include "odoc.h"

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/******************************************************************************/
/*                       Static module configuration                          */
/******************************************************************************/

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

struct CAFM_cfg_S
{
#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
    /**
     * Collision target selection configuration structure.
     */
    struct COLT_cfg_S colt_cfg;
    /**
     * Emergency brake planning configuration structure.
     */
    struct EBPL_cfg_S ebpl_cfg;
#if (F_DAS_CAFS_DGAF_AEB_1 == F_DAS_ON)
    /**
     * Definitive Ground Truth Assessment Framework configuration structure.
     */
    struct DGAF_cfg_S dgaf_cfg;
#endif
#endif
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
    /**
     * Rear collsision mitigation configuration structure.
     */
    struct RCWM_cfg_S rcwm_cfg;
#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
    /**
     * Moving off info configuration structure.
     */
    struct MOIS_mod_cfg_S mois_cfg;
#endif

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
    /**
     * Door Opening Warning configuration structure
     */
    struct DOWM_cfg_S dows_cfg;
#endif

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
    /**
     * Lane Change (Blind Spot and Close Vehicle) alert configuration structure
     */
    struct idtLcasData lcas_cfg;
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
    /**
     * Collision Forward Side Control Functional alert configuration structure
     */
    struct BSIS_cfg_S bsis_cfg;
#endif
};

struct CAFM_input_S
{
    /**
     * Vehicle's common input signals
     */
    const struct ODOC_common_input_S* p_odoc_common_input;
    /**
     * Pointer to the Odometry output
     */
    const struct ODOC_output_S* p_odoc_output;
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

/******************************************************************************/
/*                        Module configuration                                */
/******************************************************************************/

/**
 * \brief Reset the cafs with its submodules.
 */
void CAFM_Reset(void);

/**
 * \brief Get the configuration parameters of the cafs workers.
 *        If configuration not set yet, it sets the default config
 *        values of the submodules.
 *        Has to be called after CAFM_SetVehCfg(), since some config
 *        values depend on the vehicle configuration.
 * \param[out] config Pointer to the cafs configuration structure.
 */
void CAFM_GetCfg(
    struct CAFM_cfg_S* const p_module_cfg);

/**
 * \brief Sets the vehicle configuration parameters of the cafs modules.
 *        Decoupled from CAFM_SetCfg() since some module configurations
 *        depend on the vehicle configuration, so it has to be set first.
 *        Has to be called before CAFM_GetCfg().
 * \param[in] config Pointer to cafs configuration structure.
 */
void CAFM_SetVehCfg(
    const struct CAPP_vehicle_geometry_S* const p_vehicle_cfg);

/**
 * \brief Set the cafs workers configurations.
 * \param[in] config Pointer to cafs configuration structure.
 */
void CAFM_SetCfg(
    const struct CAFM_cfg_S* const p_module_cfg);

/**
 * \brief Initialize the cafs with its submodules.
 */
void CAFM_Init(void);

/**
 * \brief Update function of the collision avoidance functions system.
 *
 * \param[in] Input data for cafs.
 */
void CAFM_Update(
    const struct CAFM_input_S* const p_input);

/******************************************************************************/
/*                              Module output                                 */
/******************************************************************************/

/******************************************************************************/
/*                               Module status                                */
/******************************************************************************/
enum DAPM_state_E CAFM_GetState(void);
enum CAPP_error_code_E CAFM_GetError(void);
void CAFM_GetStateData(struct DAPM_state_data_S* state_data);

/******************************************************************************/
/*                                    Debug                                   */
/******************************************************************************/

#ifdef __cplusplus
}
#endif

#endif  /* I_CAFM_H */
