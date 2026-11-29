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

/** \file mtlipolyfit.h
 * \ingroup mtli
 * \brief MTLI Declarations
 */

#ifndef I_MTLIPOLYFIT_H
#define I_MTLIPOLYFIT_H

#include "dstdint.h"
#include "dstdbool.h"
#include "mtlifloat_types.h"
#include "mtlipolyfit_types.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup mtli
* \{
*/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/
/** \cond XMTLI_SECTION */

/**
 * \brief The function calculates the cubic fitting polynomial for given number of
 * input points (x, y) using least squares.
 */
bool_T MTLI_CalcPolyFitByLeastSquares(struct MTLI_cubic_polynomial_f32_S* p_fit_poly,
    const f32* const p_pt_x, const f32* const p_pt_y, const u32 n_input_points);

/**
 * \brief The function calculates the cubic interpolation polynomial for
 * four input points (x, y) using Newton interpolation method.
 */
bool_T MTLI_CalcNewtonPolynomial(struct MTLI_cubic_polynomial_f32_S* p_fit_poly,
    const struct MTLI_cubic_poly_points_f32_S* const p_input_points);

bool_T MTLI_CalcLagrangePolynomial(struct MTLI_cubic_polynomial_f32_S* p_fit_poly,
    const struct MTLI_cubic_poly_points_f32_S* const p_input_points);

/** \endcond */

/******************************************************************************/
/*   Definitions needed for internal use of inlined functions of mtlifloat.c  */
/******************************************************************************/

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLIPOLYFIT_H */
