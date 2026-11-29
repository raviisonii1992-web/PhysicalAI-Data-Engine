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
 * \file lact.h
 * \ingroup LACT
 * LACT = Lateral Controller.
 * ADSP::CTRL subsystem.
 * Language: C.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    lact.h
 * Architect: 
 * Owner:     
 * User:      dlenk
 * Date:      2026-08-26 13:42:44
 *
 */

#ifndef I_LACT_H
#define I_LACT_H

#include "dstdbool.h"

#include "tmp_pdf.h"

#if (defined (XLACT_DBG_ENABLE))
#include "lact_dbg.h"
#endif /* (defined (XLACT_DBG_ENABLE)) */

#include "lact_nvm.h"

#include "DADI_full_cfg_S.h"

#include "lact_in_out.h"
#include "casp_gen.h"
#include "mwcr_ids.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup LACT
 * \{
 */

/**
 * \brief Update function of the worker. The output data is derived from the given input data.
 *
 * It is required to set all worker configuration types and to call LACT_Reset() before the first call of this
 * function.
 * It is required that the worker is in state CASP_SC_STANDBY before the call of this function.
 * It is required to call LACT_GetState() and LACT_GetError() afterwards to check if an error occurred during execution
 * of the function.
 * It is required to call LACT_Reset() in case the worker goes into state CASP_SC_ERROR after the call of this
 * function.
 *
 * \param[in] input: Input data for the worker
 * \param[in] output: Output data of the worker
 */
void LACT_Update(
    const struct LACT_input_S input,
    struct LACT_output_S output);

/**
 * \brief This function initializes the worker.
 *
 * This shall be the very first worker interface called. The worker state is set to the initial value CASP_SC_ERROR.
 * Only the correct sequence (setting required configurations followed by LACT_Reset()) allows the transition to worker
 * state CASP_SC_STANDBY which allows calling LACT_Update().
 */
void LACT_Init(void);

/**
 * \brief This function performs the complete reset of the worker.
 *
 * This function sets all worker internal variables to initial default values (except for variables related to the
 * initialization data).
 *
 * It is required to call this function at startup before the first call of LACT_Update() or when the system shall be
 * reset.
 * It is required that all worker initialization data (worker configuration, non-volatile data, variant configuration)
 * is set and valid before the this function is called. If this function fails it will not be possible to call
 * LACT_Update().
 */
void LACT_Reset(void);

/**
 * \brief Set the worker configuration.
 *
 * It is mandatory to set a valid configuration to the worker.
 *
 * \param[in] p_config: Pointer to worker configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if one or more configuration values are outside the valid
 * range or configuration points to NULL.
 */
bool_T LACT_SetConfig(
    const struct LACT_cfg_S* p_config);

/**
 * \brief Get the configuration parameters of the worker.
 *
 * When no configuration parameters are set the default configuration parameters are returned.
 *
 * \param[out] p_config: Pointer to the worker configuration structure.
 */
void LACT_GetConfig(
    struct LACT_cfg_S* p_config);

/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 */
enum CASP_status_code_E LACT_GetState(void);

/**
 * \brief Get the worker error code.
 *
 * An error is returned only once. After the call of this function the error code is reset to CASP_EC_NONE if the
 * worker status is not CASP_SC_ERROR.
 *
 * \return The worker error code.
 */
enum CASP_error_code_E LACT_GetError(void);

/**
 * \brief Sets the variant dependent configuration parameters of the worker.
 *
 * It is required to set this configuration type at first.
 * It is required to set a valid variant configuration before the first call of LACT_Update().
 * It is required to call LACT_Reset() after setting the worker configurations (regard comments at LACT_Reset()).
 * The worker will just remember the pointer and not store the data. Therefore the provided pointer needs to be always
 * valid, so it should not point to local variables!
 *
 * \param[in] p_config: Pointer to the configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if configuration points to NULL.
 */
bool_T LACT_SetVariantConfig(
    const struct CASP_variant_cfg_S* p_config);

#if (defined (XLACT_DBG_ENABLE))
/**
 * \brief Get the worker debug information.
 *
 * \param[out] p_dbg_data: Pointer to the worker debug data structure.
 */
void LACT_GetDebugData(
    struct LACT_dbg_data_S* p_dbg_data);

#endif /* (defined (XLACT_DBG_ENABLE)) */

/**
 * Sets the non-volatile memory data of the worker. This function is called once at system reset by the application.
 *
 * It is required to call this interface after LACT_SetConfig().
 * It is required to set a valid NVM data before the first call of LACT_Update().
 * It is required to call LACT_Reset() after setting the worker configurations (regard comments at LACT_Reset()).
 *
 * If valid is TRUE the given values shall be overtaken. If valid is FALSE the non-volatile memory default values shall
 * be used instead and requested to be stored into NVM directly by using XLACT_StoreNonVolatileData().
 *
 * In case one or more of the NVM data are outside their specified range and this interface hasn't been called yet, the
 * default NVM values shall be set. Else the existing values shall be kept.
 *
 * \param[in] p_nv_data: Pointer to the non-volatile data structure.
 * \param[in] valid: TRUE if configuration is valid, else FALSE.
 * \return TRUE if the non-volatile data values are set successfully, FALSE if:
 *         - one or more values are not inside the specified range (default values are set again)
 *         - pointer to nv_data points to NULL
 *         - optional: if no default values could be determined
 */
bool_T LACT_SetNonVolatileData(
    const struct LACT_nv_data_S* p_nv_data,
    bool_T valid);

/**
 * This function shall be called always inside the worker if the non-volatile memory data shall be changed.
 *
 * This callback function is mapped to a basic software function that takes care of storing the parameters into
 * non-volatile memory.
 *
 * All values that are set over this function stay in memory permanently.
 * After a system reset the latest stored values are set via LACT_SetNonVolatileData() at the beginning.
 *
 * \param[in] p_nv_data: Void pointer to the non-volatile memory data structure of the worker.
 * \param[in] worker_id: Id of the worker (required for basic software interface).
 */
void XLACT_StoreNonVolatileData(
    const void* p_nv_data,
    enum MWCR_workers_ids_E worker_id);

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_LACT_H */
