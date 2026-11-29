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

/** \file mtli_types.h
 * \ingroup mtli
 * \brief MTLI types declarations
 */

#ifndef I_MTLI_TYPES_H
#define I_MTLI_TYPES_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup mtli
* \{
*/

/******************************************************************************/
/*                 Definition of exported symolic constants                   */
/******************************************************************************/

/**
 * Conversion of 90 deg or PI/2 rad in an U16 base
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_90DEG_U16F   (u16)16384

/**
 * Conversion of 180 deg or PI rad in an U16 base
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_180DEG_U16F  ( MTLI_90DEG_U16F * 2U )

/**
 * Conversion of 270 deg or 3PI/2 rad in an U16 base
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_270DEG_U16F  ( MTLI_90DEG_U16F * 3U )

/**
 * Numeric value of Pi/2
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */

#define MTLI_NUM_PI_HALF  6434
/**
 * Numeric value of Pi
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_NUM_PI       12868

/**
 * Numeric value of 3Pi/2
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_NUM_3PI_HALF 19302

/**
 * Numeric value of 2Pi
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_NUM_2PI      25736

/**
 * Shift corresponding to the resolution of the multiples of PI
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_SH_PI        12

/**
 * Resolution of the multiples of PI = 2^MTLI_SH_PI
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_RES_PI       4096

/* Values for needed shift operations : */

/**
 * Shift for the results of Cos ans Sin functions
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_SH_SINCOS    14

/**
 * Resolution of Cos and Sin functions = 2^MTLI_SH_SINCOS
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_RES_SINCOS   0x4000

/**
 * Shift for the results of Tan function
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_SH_TAN       10

/**
 * Resolution of Tan function = 2^MTLI_SH_TAN
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_RES_TAN      0x400

/**
 * Shift for the results of Tan function
 *
 * \requirements
 * \req{SwDD_SUPP, 1174}
 * \verification
 * \vsoft
 */
#define MTLI_RES_TAN_14   MTLI_RES_SINCOS

/** Macro for determining the use of a 16-Bits hardware */
#define MTLI_16BIT_HW     1
/** Macro for determining the use of a 32-bits hardware */
#define MTLI_32BIT_HW     2

/** Limit values for si64 and u64 types */
#if defined(INT64_MIN) && defined(INT64_MAX)
#   define MTLI_SI64_MIN    (si64)INT64_MIN
#   define MTLI_SI64_MAX    (si64)INT64_MAX
#else
#   define MTLI_SI64_MIN    (si64)(-9223372036854775807LL - 1)
#   define MTLI_SI64_MAX    (si64)(9223372036854775807LL)
#endif

/** Numeric value of 1 shifted by 63 */
#define MTLI_1_SH_63 (u64)(1ULL << 63)

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*          Definition of exported types (typdefs, enums, struct, union)      */
/******************************************************************************/

/* Enumeration definitions for matrix/vector operations*/
/**
 * Enumeration to define the type of a matrix.
 */
enum MTLI_matrix_type_E
{
    /** Matrix type is unknown */
    MTLI_MT_UNKNOWN = 0,
    /** Matrix type is 2x1 */
    MTLI_MT_2X1,
    /** Matrix type is 3x1 */
    MTLI_MT_3X1,
    /** Matrix type is 2x2 */
    MTLI_MT_2X2,
    /** Matrix type is 2x3 */
    MTLI_MT_2X3,
    /** Matrix type is 3x2 */
    MTLI_MT_3X2,
    /** Matrix type is 3x3 */
    MTLI_MT_3X3,
    /** Matrix types number */
    MTLI_MT_NUM_TYPES
};

/**
 * Enumeration to define the type of a vector.
 */
enum MTLI_vector_type_E
{
    /** Vector type is unknown */
    MTLI_VT_UNKNOWN = 0,
    /** Vector type is 2x1 */
    MTLI_VT_2X1,
    /** Vector type is 3x1 */
    MTLI_VT_3X1,
    /** Vector types number */
    MTLI_VT_NUM_TYPES
};

/**
 * Enumeration that defines the position of elements in a matrix.
 */
enum MTLI_matrix_pos_E
{
    /** Element position in a matrix is [0,0] */
    MTLI_MP_00 = 0,
    /** Element position in a matrix is [0,1] */
    MTLI_MP_01,
    /** Element position in a matrix is [0,2] */
    MTLI_MP_02,
    /** Element position in a matrix is [1,0] */
    MTLI_MP_10,
    /** Element position in a matrix is [1,1] */
    MTLI_MP_11,
    /** Element position in a matrix is [1,2] */
    MTLI_MP_12,
    /** Element position in a matrix is [2,0] */
    MTLI_MP_20,
    /** Element position in a matrix is [2,1] */
    MTLI_MP_21,
    /** Element position in a matrix is [2,2] */
    MTLI_MP_22,
    /** Element positions number */
    MTLI_MP_NUM_POS
};

/**
 * Enumeration that defines the transposed position of elements in a matrix.
 */
enum MTLI_matrix_pos_trans_E
{
    /** Transposed element position in a matrix is [0,0] */
    MTLI_MP_TR_00 = 0,
    /** Transposed element position in a matrix is [1,0] */
    MTLI_MP_TR_10,
    /** Transposed element position in a matrix is [2,0] */
    MTLI_MP_TR_20,
    /** Transposed element position in a matrix is [0,1] */
    MTLI_MP_TR_01,
    /** Transposed element position in a matrix is [1,1] */
    MTLI_MP_TR_11,
    /** Transposed element position in a matrix is [2,1] */
    MTLI_MP_TR_21,
    /** Transposed element position in a matrix is [0,2] */
    MTLI_MP_TR_02,
    /** Transposed element position in a matrix is [1,2] */
    MTLI_MP_TR_12,
    /** Transposed element position in a matrix is [2,2] */
    MTLI_MP_TR_22,
    /** Transposed element positions number */
    MTLI_MP_TR_NUM_POS
};

/* Structure definitions for matrix/vector operations*/

/**
 * Structure to define a matrix of SI32 type elements.
 */
struct MTLI_mtx_si32_S
{
    /** Ptr to a matrix of SI32 type elements */
    si32 *pmat;
    /** Matrix type as \ref MTLI_matrix_type_E */
    enum MTLI_matrix_type_E mat_type;
};

/**
 * Structure to define a matrix of SI16 type elements.
 */
struct MTLI_mtx_si16_S
{
    /** Ptr to a matrix of SI16 type elements */
    si16 *pmat;
    /** Matrix type as \ref MTLI_matrix_type_E */
    enum MTLI_matrix_type_E mat_type;
};

/**
 * Structure to define a vector of SI32 type elements.
 */
struct MTLI_vec_si32_S
{
    /** Ptr to a vector of SI32 type elements */
    si32 *pvec;
    /** Matrix type as \ref MTLI_vector_type_E */
    enum MTLI_vector_type_E vec_type;
};

/**
 * Structure to define a vector of SI16 type elements.
 */
struct MTLI_vec_si16_S
{
    /** Ptr to a vector of SI16 type elements */
    si16 *pvec;
    /** Matrix type as \ref MTLI_vector_type_E */
    enum MTLI_vector_type_E vec_type;
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/** \endcond */

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLI_TYPES_H */
