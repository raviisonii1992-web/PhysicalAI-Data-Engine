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
 * \file ADSP_mtli.h
 * \ingroup SSHU
 * \brief Simulink shared utilites MTLI wrapper
 *
 * Source:    ADSP_mtli.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 *
 */

#ifndef I_ADSP_MTLI_H
#define I_ADSP_MTLI_H

#include "dfloat.h"

/* provide all includes to SSHU files */
#include "mtli.h"
#include "mtlifloat.h"
#include "mtliinle.h"
#include "mtlisiconv.h"


#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup SSHU
 * \{
 */

/**
 * \brief Wrapper for MTLI_ExpF32(). In case the return value of MTLI_ExpF32() is FALSE an ERRT assert is triggered.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, MTLI_F32_MAX]
 * \param[in]      x Value of the power, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 */
void MTLI_ExpF32Wrap(f32 *p_result, f32 x);

/**
 * \brief Wrapper for MTLI_FmodF32(). In case the return value of MTLI_FmodF32() is FALSE an ERRT assert is triggered.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      x The dividend, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      y The divisor, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 */
void MTLI_FmodF32Wrap(f32 *p_result, f32 x, f32 y);

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_MTLI_H */
