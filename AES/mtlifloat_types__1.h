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

/** \file mtlifloat_types.h
 * \ingroup mtli
 * \brief MTLI float types declarations
 */

#ifndef I_MTLIFLOAT_TYPES_H
#define I_MTLIFLOAT_TYPES_H

#include "dstdint.h"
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

/**
 * Value of Pi in single precision floating point format
 */
#define MTLI_PI_F32       3.1415926535897932384626F
/**
 * Value of Pi in single precision floating point format
 */
#define MTLI_PI_F64       3.1415926535897932384626
/**
 * Value of Pi/2 in single precision floating point format
 */
#define MTLI_HALF_PI_F32  (MTLI_PI_F32 / 2.0F)

/**
 * Value of 360 deg in single precision floating point format
 */
#define MTLI_360DEG_F32    360.0F
/**
 * Value of 180 deg in single precision floating point format
 */
#define MTLI_180DEG_F32    180.0F
/**
 * Value of 180 deg in single precision floating point format
 */
#define MTLI_180DEG_F64    180.0

/**
 * Value of fixed point 360 deg in single precision floating point format
 */
#define MTLI_360DEG_U32INF32    65536.0F
/**
 * Value of fixed point 360 deg in single precision double point format
 */
#define MTLI_360DEG_U32INF64    65536.0
/**
 * Value of fixed point 180 deg in single precision floating point format
 */
#define MTLI_180DEG_U32INF32    32768.0F
/**
 * Value of fixed point 180 deg in single precision double point format
 */
#define MTLI_180DEG_U32INF64    32768.0

#define MTLI_INV_PI_F32             (1.0F / MTLI_PI_F32)
#define MTLI_INV_PI_F64             (1.0 / MTLI_PI_F64)
#define MTLI_INV_180DEG_F32         (1.0F / MTLI_180DEG_F32)
#define MTLI_INV_180DEG_F64         (1.0 / MTLI_180DEG_F64)
#define MTLI_INV_180DEG_U32INF32    (1.0F / MTLI_180DEG_U32INF32)

/**
 * Value of U8_MAX in single precision floating point format
 */
#define MTLI_U8_MAX_F32  (f32)U8_MAX
/**
 * Value of U16_MAX in single precision floating point format
 */
#define MTLI_U16_MAX_F32  (f32)U16_MAX

/**
 * MTLI_U32_MAX_F32 is actualy U32_MAX + 1 because it can not be represented
 * exactly in single precision floating point.
 * So values should be checked with this constant by ">=" not by ">"
 */
#define MTLI_U32_MAX_F32  (f32)U32_MAX
/**
 * Value of SI8_MAX in single precision floating point format
 */
#define MTLI_SI8_MAX_F32  (f32)SI8_MAX
/**
 * Value of SI8_MIN in single precision floating point format
 */
#define MTLI_SI8_MIN_F32  (f32)SI8_MIN
/**
 * Value of SI16_MAX in single precision floating point format
 */
#define MTLI_SI16_MAX_F32  (f32)SI16_MAX
/**
 * Value of SI16_MIN in single precision floating point format
 */
#define MTLI_SI16_MIN_F32  (f32)SI16_MIN
/**
 *  Signed 32-bit integer range represented in single precision floating point
 * MTLI_SI32_MAX_F32 is actualy SI32_MAX + 1 because it can not be represented
 * exact. So values should be checked with this constant by ">=" not by ">"
 */
#define MTLI_SI32_MAX_F32  (f32)SI32_MAX
/** MTLI_SI32_MIN_F32 is represented exact */
#define MTLI_SI32_MIN_F32  (f32)SI32_MIN

/**
 *  Signed 32-bit integer range represented in single precision floating point
 * MTLI_SI32_MAX_F64 is actualy SI32_MAX + 1 because it can not be represented
 * exact. So values should be checked with this constant by ">=" not by ">"
 */
#define MTLI_SI32_MAX_F64  (f64)SI32_MAX
/** MTLI_SI32_MIN_F64 is represented exact */
#define MTLI_SI32_MIN_F64  (f64)SI32_MIN

/**
 * Relative error due to rounding in floating point arithmetic \n
 * Definition according to IEEE 754 (2^-23)
 */
#define MTLI_F32_EPSILON 1.1920929e-7F

/**
 * The smallest positive floating point number with 0 as leading
 * bit in the mantissa following IEEE 754 (2^-45)
 */
#define MTLI_F32_SMALLEST_SUBNORMAL (2.8421710e-14F)

/**
 * The smallest positive floating point number with 0 as leading
 * bit in the mantissa following IEEE 754 (2^-45)
 */
#define MTLI_F64_SMALLEST_SUBNORMAL (4.940656458412465e-324)

/** IEEE754 Sign mask of float value */
#define MTLI_IEEE754_SIGN_MASK 0x80000000
/** IEEE754 Exponent mask of float value */
#define MTLI_IEEE754_EXPN_MASK 0x7F800000
/** IEEE754 Fraction mask of float value */
#define MTLI_IEEE754_FRAC_MASK 0x007FFFFF

/** Minimum representable value of single precision floating point (f32). */
#define MTLI_F32_MIN        1.17549435e-38F

/** Maximum representable value of single precision floating point (f32). */
#define MTLI_F32_MAX        3.4028234663852885981170418348452e+38F

/** Maximum representable value of double precision floating point (f64). */
#define MTLI_F64_MAX        1.7976931348623157e+308

/** Minimum representable value of double precision floating point (f64). */
#define MTLI_F64_MIN        2.2250738585072014e-308

/**
 * Minimum negative value for the exponent that generates a normalized
 * single precision floating point (f32) number.
 */
#define MTLI_F32_MIN_EXP     -125.0F

/**
 * Maximum value for the exponent that generates a normalized
 * single precision floating point (f32) number.
 */
#define MTLI_F32_MAX_EXP     128.0F

/**
 * Minimal f32 value that is represented only with integer part.
 * The pow of float exponent part does not allow
 * float number to have fraction part. The (2^23 = 8388608).
 */
#define MTLI_F32_MIN_INT_VALUE 8388608.0F

/**
 * Maximum number of roots for an cubic equation
*/
#define MTLI_MAX_NUM_ROOTS     3

/******************************************************************************/
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/

/**
 * Structure to define a cubic polynomial of F32 type elements.
 * Range of elements is [-MTLI_F32_MAX, MTLI_F32_MAX].
 * Element cannot be equal to -HUGE_VALF or HUGE_VALF.
 *
 * \requirements
 * \req{SwDD_SUPP, 1240}
 * \verification
 * \vsoft
 */
struct MTLI_cubic_polynomial_f32_S
{
    /**Coefficient a of cubic polynomial */
    f32 a;
    /**Coefficient b of cubic polynomial */
    f32 b;
    /**Coefficient c of cubic polynomial */
    f32 c;
    /**Coefficient d of cubic polynomial */
    f32 d;
};


struct MTLI_real_roots_f32_S
{
    f32 roots[MTLI_MAX_NUM_ROOTS];
    u8 num_roots;
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLIFLOAT_TYPES_H */
