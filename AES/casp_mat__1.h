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
 * \file casp_mat.h
 * \ingroup CASP
 * \brief Mathematical Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_mat.h
 * Architect: Dominik Lenk
 * Owner:     Dominik Lenk
 * User:      dlenk
 * Date:      2021-04-23 15:44:48
 *
 */

#ifndef I_CASP_MAT_H
#define I_CASP_MAT_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
#define CASP_POLYNOMIAL_C_A (1e-12f)

/**
 */
#define CASP_POLYNOMIAL_C_B (1e-9f)

/**
 */
#define CASP_POLYNOMIAL_C_C (1e-9f)

/**
 */
#define CASP_POLYNOMIAL_C_D (1.0f)

/**
 */
struct CASP_dist_with_std_dev_S
{
    /**
     * distance
     * 
     * Range: [0, 25500]
     * Unit: Centimeters
     */
    si16 dist_cm;
    /**
     * deviation
     * 
     * Range: [0, 2550]
     * Unit: Inherited
     */
    u16 std_dev;
};

/**
 */
struct CASP_polynomial_S
{
    /**
     * coefficient of x^3
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 a;
    /**
     * coefficient of x^2
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 b;
    /**
     * coefficient of x
     * 
     * Range: [-2147483648, 2147483647]
     * Unit: Numeric
     */
    si32 c;
    /**
     * polynomial offset
     * 
     * Range: [0, 2^15-1]
     * Unit: Centimeters
     */
    si16 d_cm;
};

/**
 * Structure describing a cubic polynomial with coefficients of type si32.
 */
struct CASP_cubic_polynomial_si32_S
{
    /**
     * coefficient of x^3
     * 
     * Range: [-2147483648, 2^31  - 1]
     * Unit: Numeric
     */
    si32 a;
    /**
     * coefficient of x^2
     * 
     * Range: [-2147483648, 2^31  - 1]
     * Unit: Numeric
     */
    si32 b;
    /**
     * coefficient of x
     * 
     * Range: [-2147483648, 2^31  - 1]
     * Unit: Numeric
     */
    si32 c;
    /**
     * constant term
     * 
     * Range: [0, 2^15]
     * Unit: Centimeters
     */
    si32 d;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_MAT_H */
