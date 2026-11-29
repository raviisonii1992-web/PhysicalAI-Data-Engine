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
 * \file eful_preproc.h
 * \ingroup EFUL
 * \brief EFUL - Emergency Function Logic Functions
 *
 * Source:    eful_preproc.h
 * Architect: Dominik Lenk
 * Owner: Safa Kaya
 */

#ifndef I_EFUL_PREPROC_H
#define I_EFUL_PREPROC_H

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "eful.h"
#include "eful_types.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/

/******************************************************************************/
/*                   extern C statement                                       */
/******************************************************************************/
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/******************************************************************************/
/*                   Definition of global symbolic constants                  */
/******************************************************************************/


/**
 * \addtogroup EFUL
 * \{
 */
/******************************************************************************/
/*          Definition of global types (typedef, enum, struct, union)         */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of global variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported function prototypes               */
/******************************************************************************/

/**
 * \brief This function performs the complete reset of the sub module. All stored data is erased.
 */
void EFUL_PreProcInit(void);

/**
 * \brief Resets all initial states
 *
 * \param[in] p_variant_cfg: Pointer to variant configuration
 * \param[in] p_cfg: Pointer to module configuration
 */
void EFUL_PreProcReset(const struct CASP_variant_cfg_S *p_variant_cfg,
                       const struct EFUL_cfg_S *p_cfg);

/**
 * \brief Performs an update for preprocessing data
 * \param[in] p_input: Pointer to eful worker input
 * \param[in] p_feedback: feedback data
 * \param[out] p_prerpocessing: output from submodul
 * \return FALSE if reset was successful, TRUE otherwise
 */
void EFUL_PreProcUpdate(const struct EFUL_input_S *p_input,
                        const struct EFUL_feedback_data_S *p_feedback,
                        struct EFUL_preprocessing_S *p_preproc);


/**
 * \}
 */
/******************************************************************************/
/*                   end extern C statement                                   */
/******************************************************************************/
#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EFUL_PREPROC_H */
