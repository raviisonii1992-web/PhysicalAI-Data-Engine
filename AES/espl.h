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
 * \file espl.h
 * \ingroup ESPL
 * ESPL = Emergency Steering support planning.
 * ADSP::PLAN subsystem.
 * Language: C.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    espl.h
 * Architect: 
 * Owner:     
 * User:      dlenk
 * Date:      2026-08-26 13:42:44
 *
 */

#ifndef I_ESPL_H
#define I_ESPL_H

#include "dstdbool.h"

#include "tmp_pdf.h"

#if (defined (XESPL_DBG_ENABLE))
#include "espl_dbg.h"
#endif /* (defined (XESPL_DBG_ENABLE)) */

#include "DADI_full_cfg_S.h"

#include "espl_in_out.h"
#include "casp_gen.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ESPL
 * \{
 */

/**
 * \brief Update function of the worker. The output data is derived from the given input data.
 *
 * It is required to set all worker configuration types and to call ESPL_Reset() before the first call of this
 * function.
 * It is required that the worker is in state CASP_SC_STANDBY before the call of this function.
 * It is required to call ESPL_GetState() and ESPL_GetError() afterwards to check if an error occurred during execution
 * of the function.
 * It is required to call ESPL_Reset() in case the worker goes into state CASP_SC_ERROR after the call of this
 * function.
 *
 * \param[in] input: Input data for the worker
 * \param[in] output: Output data of the worker
 */
void ESPL_Update(
    const struct ESPL_input_S input,
    struct ESPL_output_S output);

/**
 * \brief This function initializes the worker.
 *
 * This shall be the very first worker interface called. The worker state is set to the initial value CASP_SC_ERROR.
 * Only the correct sequence (setting required configurations followed by ESPL_Reset()) allows the transition to worker
 * state CASP_SC_STANDBY which allows calling ESPL_Update().
 */
void ESPL_Init(void);

/**
 * \brief This function performs the complete reset of the worker.
 *
 * This function sets all worker internal variables to initial default values (except for variables related to the
 * initialization data).
 *
 * It is required to call this function at startup before the first call of ESPL_Update() or when the system shall be
 * reset.
 * It is required that all worker initialization data (worker configuration, non-volatile data, variant configuration)
 * is set and valid before the this function is called. If this function fails it will not be possible to call
 * ESPL_Update().
 */
void ESPL_Reset(void);

/**
 * \brief Set the worker configuration.
 *
 * It is mandatory to set a valid configuration to the worker.
 *
 * \param[in] p_config: Pointer to worker configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if one or more configuration values are outside the valid
 * range or configuration points to NULL.
 */
bool_T ESPL_SetConfig(
    const struct ESPL_cfg_S* p_config);

/**
 * \brief Get the configuration parameters of the worker.
 *
 * When no configuration parameters are set the default configuration parameters are returned.
 *
 * \param[out] p_config: Pointer to the worker configuration structure.
 */
void ESPL_GetConfig(
    struct ESPL_cfg_S* p_config);

/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 */
enum CASP_status_code_E ESPL_GetState(void);

/**
 * \brief Get the worker error code.
 *
 * An error is returned only once. After the call of this function the error code is reset to CASP_EC_NONE if the
 * worker status is not CASP_SC_ERROR.
 *
 * \return The worker error code.
 */
enum CASP_error_code_E ESPL_GetError(void);

/**
 * \brief Sets the variant dependent configuration parameters of the worker.
 *
 * It is required to set this configuration type at first.
 * It is required to set a valid variant configuration before the first call of ESPL_Update().
 * It is required to call ESPL_Reset() after setting the worker configurations (regard comments at ESPL_Reset()).
 * The worker will just remember the pointer and not store the data. Therefore the provided pointer needs to be always
 * valid, so it should not point to local variables!
 *
 * \param[in] p_config: Pointer to the configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if configuration points to NULL.
 */
bool_T ESPL_SetVariantConfig(
    const struct CASP_variant_cfg_S* p_config);

#if (defined (XESPL_DBG_ENABLE))
/**
 * \brief Get the worker debug information.
 *
 * \param[out] p_dbg_data: Pointer to the worker debug data structure.
 */
void ESPL_GetDebugData(
    struct ESPL_dbg_data_S* p_dbg_data);

#endif /* (defined (XESPL_DBG_ENABLE)) */

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ESPL_H */
