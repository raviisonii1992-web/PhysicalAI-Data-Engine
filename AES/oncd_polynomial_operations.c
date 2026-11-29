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

/** \file oncd_polynomial_operations.c
 * \ingroup ONCD
 * \brief ONCD Polynomial Operations
 */


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdint.h"
#include "dfloat.h"

#include "tmp_pdf.h"
/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "oncd_polynomial_operations.h"

/******************************************************************************/
/*                            Include other headers                           */
/****************************************************************************/
/* for compilation with the Module Test Framework tmp_pdf.h must be included */
#include "mtli.h"
#include "mtlifloat.h"
#include "mtlisiconv.h"

/**
 * \addtogroup ONCD
 * \{
 */

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \brief Evaluate lane boundary polynomial in the given point
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 342}
 * \req{30180_SWReqSpec_ADSP_Rating, 341}
 * \req{30180_SWReqSpec_ADSP_Rating, 640}
 * 
 * \param[in] poly      lane boundary polynomial
 * \param[in] x_m      x coordinate in m in which to evaluate
 *
 * \return value of the lane boundary polynomial in m at the point x
 */
f32 ONCD_EvaluateLaneBoundaryPoly(const struct MTLI_cubic_polynomial_f32_S *poly, f32 x_m)
{
    f32 boundary_y_m = (f32)U32_MAX;
    const bool_T successful_evaluation = MTLI_EvalPoly3rdDegF32(&boundary_y_m, poly, x_m);
    XONCD_ERRT(successful_evaluation, ERRT_HIGH);
    return boundary_y_m;
}

/**
 * \}
 */
