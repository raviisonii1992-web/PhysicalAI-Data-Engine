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

/** \file mtlipolyfit_types.h
 * \ingroup mtli
 * \brief MTLI polynomial types declarations
 */

#ifndef I_MTLIPOLYFIT_TYPES_H
#define I_MTLIPOLYFIT_TYPES_H

#include "dfloat.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup mtli
* \{
*/

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
/** Number of input points for cubic polynomial fitting */
#define MTLI_CUBIC_NUM_INPUT_POINTS    (4U)

/******************************************************************************/
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/

/**
 * Structure to define an input of four 2D points as input for cubic polynomial
 * fitting.
 * Range of elements is [-MTLI_F32_MAX, MTLI_F32_MAX].
 * Element cannot be equal to -HUGE_VALF or HUGE_VALF.
 */
struct MTLI_cubic_poly_points_f32_S
{
    /** X coordinates of input 2D points */
    f32 pt_x[MTLI_CUBIC_NUM_INPUT_POINTS];
    /** Y coordinates of input 2D points */
    f32 pt_y[MTLI_CUBIC_NUM_INPUT_POINTS];
};

/******************************************************************************/
/*   Definitions needed for internal use of inlined functions of mtlifloat.c  */
/******************************************************************************/

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLIPOLYFIT_TYPES_H */
