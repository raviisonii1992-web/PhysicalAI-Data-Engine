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

/** \file oncd_polynomial_operations.h
 * \ingroup ONCD
 * \brief ONCD Polynomial Operations
 */

#ifndef I_ONCD_POLYNOMIAL_OPERATIONS_H
#define I_ONCD_POLYNOMIAL_OPERATIONS_H

/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dfloat.h"
#include "mtlifloat.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/

/******************************************************************************/
/*                            Include other headers                           */
/****************************************************************************/
#include "casp_mat.h"


/**
 * \addtogroup ONCD
 * \{
 */

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*        Definition of exported types (typedef, enum, struct, union)         */
/******************************************************************************/

/******************************************************************************/
/*                Declaration of exported function prototypes                 */
/******************************************************************************/

/**
 * \brief Evaluate lane boundary polynomial in the given point
 * 
 * \param[in] poly      lane boundary polynomial
 * \param[in] x_m      x coordinate in m in which to evaluate
 *
 * \return value of the lane boundary polynomial in m at the point x
 */
f32 ONCD_EvaluateLaneBoundaryPoly(const struct MTLI_cubic_polynomial_f32_S *poly, f32 x_m);

#ifdef __cplusplus
}
#endif

#endif /* I_ONCD_POLYNOMIAL_OPERATIONS_H */

/**
 * \}
 */
