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

/** \file mtliinle.h
 * \ingroup mtli
 * \brief MTLI Declarations
 */


#ifndef I_MTLIINLE_H
#define I_MTLIINLE_H

/* This header contains functions that shall be inlined. For inlining it is necessary that
 * the functions are contained in a header file and not in a source file.
 *
 * ATTENTION: All variables that are defined here are not intended for external use, they
 * shall only be used inside the MTLI functions contained in this header!
 */

#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"

#include "mtli.h"
#include "mtlifloat.h"

#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON && !defined (TMPL_USE_PC))
#include "v800_ghs.h"
#endif

#if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
#include "mtlifloat_types.h"
#endif /* #if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON) */

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup mtli
* \{
*/

/*############################################################################*/
/*   Definitions needed for use of PPC assembly instructions                  */
/*############################################################################*/

#if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON)

/** Summation of two single-precision values in consideration of the overflow bit */
asm volatile si32 asmAddOv(si32 sum_a, si32 sum_b)
{
 !"r3"
% reg sum_a, sum_b
  addo r3, sum_a, sum_b
}

/** Subtraction of two single-precision values in consideration of the overflow bit */
asm volatile si32 asmSubOv(si32 inp_a, si32 sub_b)
{
 !"r3"
% reg inp_a, sub_b
  subfo r3, sub_b, inp_a
}

/** Multiplication of two single-precision values in consideration of the overflow bit */
asm volatile si32 asmMulOv(si32 fac_a, si32 fac_b)
{
 !"r3"
% reg fac_a, fac_b
  mullwo r3, fac_a, fac_b
}

/** Read the exception register and return the value of the overflow bit */
asm volatile u32 asmGetOverflow(void)
{
 !"r3"
  mfxer r3
  srawi r3, r3, 30
  andi. r3, r3, 1
}

#endif /* #if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON) */

#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)

/** Convert Floating-Point Single-Precision from Unsigned Integer */
asm volatile u32 asmUItF(u32 val)
{
 !"r3"
% reg val
  efscfui r3, val
}

/** Convert Floating-Point Single-Precision to Unsigned Integer and round towards zero */
asm volatile u32 asmFtUI(u32 val)
{
 !"r3"
% reg val
  efsctuiz r3, val
}

/**
 * Floating-Point Single-Precision Square Root value
 *
 * \requirements
 * \req{SwDD_SUPP, 1215}
 * \verification
 * \vsoft
 */
asm volatile u32 asmFsqrt(u32 val)
{
 !"r3"
% reg val
  efssqrt r3, val
}

#endif /* #if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON) */

/*############################################################################*/
/*   Definitions needed for internal use of inlined functions of mtlimath.c   */
/*############################################################################*/

/** Bit counts for 8 words, 2 words */
#define MTLI_INL_BIT_CNT_8W     64
#define MTLI_INL_BIT_CNT_2W     16

#define MTLI_INL_BIT_SIZE_U64    64
#define MTLI_INL_BIT_SIZE_U32    32

#define MTLI_SQRTU16_PRECISION  1
#define MTLI_SQRTU32_PRECISION  1

#define MTLI_U24_MAX 0x00FFFFFFU

#if ((A_DAS_MTLI_PPC_INTRINSICS_1 != F_DAS_ON) || (A_DAS_MTLI_REN_INTRINSICS_1 != F_DAS_ON)) \
|| defined (ZMTLI_TEST_16_BIT_CNT) || defined (TMPL_USE_PC)

/** Bit counts for 8 bytes, 4 bytes, 3 bytes, 1 byte and 4 bits */
#    define MTLI_INL_BIT_CNT_4W     32
#    define MTLI_INL_BIT_CNT_3W     24
#    define MTLI_INL_BIT_CNT_1W     8
#    define MTLI_INL_BIT_CNT_HW     4

/** Bit tests for the SizeSi32 internal function */
/** Test on the 4th word */
#    define MTLI_INL_BIT_TEST_4W    0xff000000U
/** Test on the 3rd word */
#    define MTLI_INL_BIT_TEST_3W    0x00ff0000U
/** Test on the 2nd word */
#    define MTLI_INL_BIT_TEST_2W    0x0000ff00U
/** Test on the bits 5-8 */
#    define MTLI_INL_BIT_TEST_HW    0xf0U

#    define MTLI_INL_SHIFT_16B_VAL  0x10000U
#endif

/**
 * Calculates a 16-bit signed wraparound for overflowed value stored as 32-bit value
 *
 * \param[in]   input   Input overflowed value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return  Wrapped 16-bit signed value, Unit: N/A, Resolution: N/A, Range [SI16_MIN, SI16_MAX]
 *
 * \details
 * Function performs signed overflow by principle: \n
 * SI16_MAX + 1 = SI16_MIN and \n
 * SI16_MIN - 1 = SI16_MAX.
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_WrapSi32toSi16Inl(const si32 input)
{
    si32 inp = input;
    inp %= ((si32)(U16_MAX) + 1);
    if(inp > SI16_MAX)
    {
        inp = (si16)(SI16_MIN + ((inp - (si32)SI16_MAX) - 1));
    }

    if(inp < SI16_MIN)
    {
        inp = (si16)(SI16_MAX + ((inp - (si32)SI16_MIN) + 1));
    }

    return (si16)(inp);
}

/**
 * Calculates a 32-bit signed wraparound for overflowed value stored as 64-bit value
 *
 * \param[in]   input   Input overflowed value, Unit: N/A, Resolution: N/A, Range: [MTLI_SI64_MIN, MTLI_SI64_MAX]
 * \return  Wrapped 32-bit signed value, Unit: N/A, Resolution: N/A, Range [SI32_MIN, SI32_MAX]
 *
 * \details
 * Function performs signed overflow by principle: \n
 * SI32_MAX + 1 = SI32_MIN and \n
 * SI32_MIN - 1 = SI32_MAX.
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_WrapSi64toSi32Inl(const si64 input)
{
    si64 inp = input;
    inp %= ((si64)U32_MAX + 1);

    if(inp > SI32_MAX)
    {
        inp = (si32)(SI32_MIN + ((inp - (si64)SI32_MAX) - 1));
    }

    if(inp < SI32_MIN)
    {
        inp = (si32)(SI32_MAX + ((inp - (si64)SI32_MIN) + 1));
    }

    return (si32)(inp);
}

/*############################################################################*/
/*   Definitions needed for internal use of inlined functions of mtlitrig.c   */
/*############################################################################*/

#define MTLI_INL_U16_MID          (u16)32768

/** Maximal angle in 1st quadrant */
#define MTLI_INL_Q1_MAX_ANG_U16F  ( MTLI_90DEG_U16F - 1 )
/** Maximal angle in 2nd quadrant */
#define MTLI_INL_Q2_MAX_ANG_U16F  ( MTLI_180DEG_U16F - 1 )

/** Step of the Sin table */
#define MTLI_INL_SIN_STEP                 128
#define MTLI_INL_SIN_STEP_MINUS_ONE       127
#define MTLI_INL_SIN_STEP_MINUS_ONE_NEG   0xFFFFFF80U
/** Bit count if the step */
#define MTLI_INL_SIN_STEP_SH      7
/** Size of the Sin table */
#define MTLI_INL_SINTABLE_SIZE    129
/** Resolution of the Square Root Input Value for u16 input */
#define MTLI_RES_SQRT_VAL         16

/**
 *  Sin table
 *
 *  This table contains 129 sinus values in si16 format.
 *  The sin and cos functions perform a linear approximation
 *  on this given constants.
 *
 *  Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 */
extern const si16 MTLI_inl_sin_step_table[MTLI_INL_SINTABLE_SIZE];

INLINE static si16 MTLI_INL_GetSinFirstQuadrant(const u16 phi);

/**
 * Calculates an interpolated sinus result from the MTLI02 Sin table.
 *
 * \param[in]      phi  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [0, 1]
 * \pre            Input angle must be in 1st quadrant
 *
 * \details
 * Calculates an interpolated sinus result from the MTLI Sin table. \n
 * The input angle must be between 0 and 90 degrees.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_INL_GetSinFirstQuadrant(const u16 phi)
{
    si16 result;

    u16  index_in_sin_table;
    u16  d_x;
    u16 d_y;
    u16 d_table;
    u16 angle_phi = phi;

    /** Input angle must be in 1st quadrant */
    angle_phi &= MTLI_INL_Q1_MAX_ANG_U16F;

    /** Calculates "offset" value dx between the two table values, range 0..127 */
    d_x = angle_phi & MTLI_INL_SIN_STEP_MINUS_ONE;

    /** Calculates index of the closest left value in the Sin table, range 0..127 */
    index_in_sin_table = angle_phi >> MTLI_INL_SIN_STEP_SH;

    /** Determines the interval in the Sin table */
    d_table = MTLI_inl_sin_step_table[index_in_sin_table+1] - MTLI_inl_sin_step_table[index_in_sin_table];

    /** Determines the Sinus value by linear approximation */
    d_y    = ((u16)(d_x * d_table)) >> MTLI_INL_SIN_STEP_SH;
    result = MTLI_inl_sin_step_table[index_in_sin_table] + d_y;

    return result;
}

INLINE static void MTLI_INL_GetSinCosFirstQuadrant(const u16 phi, si16 *out_sin, si16 *out_cos);
/**
 * Calculates an interpolated sinus result from the MTLI02 Sin table.
 *
 * \param[in]      phi  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [0, 1]
 * \pre            Input angle must be in 1st quadrant
 *
 * \details
 * Calculates an interpolated sinus result from the MTLI Sin table. \n
 * The input angle must be between 0 and 90 degrees.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_INL_GetSinCosFirstQuadrant(const u16 phi, si16 *out_sin, si16 *out_cos)
{
    u16  index_sin;
    u16  index_cos;
    u16  d_x_sin;
    u16  d_x_cos;
    u16 d_y_sin;
    u16 d_y_cos;
    u16 d_table_sin;
    u16 d_table_cos;

    /** Calculates "offset" value dx between the two table values, range 0..127 */
    d_x_sin = phi & MTLI_INL_SIN_STEP_MINUS_ONE;
    d_x_cos = (MTLI_INL_SIN_STEP - d_x_sin);

    /** Calculates index of the closest left value in the Sin table, range 0..127 */
    index_sin = phi >> MTLI_INL_SIN_STEP_SH;
    index_cos = MTLI_INL_SIN_STEP_MINUS_ONE - index_sin;

    /** Determines the interval in the Sin table */
    d_table_sin = MTLI_inl_sin_step_table[index_sin+1] - MTLI_inl_sin_step_table[index_sin];
    d_table_cos = MTLI_inl_sin_step_table[index_cos+1] - MTLI_inl_sin_step_table[index_cos];

    /** Determines the Sinus value by linear approximation */
    d_y_sin = ((u16)(d_x_sin * d_table_sin)) >> MTLI_INL_SIN_STEP_SH;
    d_y_cos = ((u16)(d_x_cos * d_table_cos)) >> MTLI_INL_SIN_STEP_SH;
    *out_sin = MTLI_inl_sin_step_table[index_sin] + d_y_sin;
    *out_cos = MTLI_inl_sin_step_table[index_cos] + d_y_cos;
}

#if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON)
asm volatile u32 Cntlz(u32 val)
{
! "r3"
%reg val;
   cntlzw r3,val
}
#endif
/**
 * Determines the bit size of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Sign of the input value, Unit: N/A, Resolution: N/A, Range: [0, 32]
 *
 * \details
 * Determines the bit size of an input value. \n
 * The bit size is defined as the rank of the higher non-null bit. \n
 * It is determined on the absolute value of the input.
 *
 * \requirements
 * \req{SwDD_SUPP, 1213}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_SizeU32Inl(const u32 inp)
{
#if defined (__ARM_ARCH) && (__ARM_ARCH) && (__ARM_ARCH >= 5) && defined(__GNUC__)
    return (u16)MTLI_INL_BIT_SIZE_U32 - (u16)__builtin_clz(inp);
#elif defined (__ARM_ARCH) && (__ARM_ARCH) && (__ARM_ARCH >= 5) && defined(__ghs__)
    return (u16)MTLI_INL_BIT_SIZE_U32 - (u16)__CLZ32(inp);
#elif (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    return (u16)MTLI_INL_BIT_SIZE_U32 - (u16)Cntlz(inp);
#elif (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    return ((inp > 0) ? ((MTLI_INL_BIT_SIZE_U32 + 1) - __SCH1L(inp)) : 0);
#else

    u32 tmp_size = inp;
    u16 bit_size = 0;

    /* Determine where from to start search of non-null bits -- 1st or 2nd word */
    u16 shift = ((tmp_size & 0xFFFF0000U) != 0U) ? MTLI_INL_BIT_CNT_2W : MTLI_INL_BIT_CNT_1W;

    /* Searching for non-null bits and counting them */
    for ( ; (tmp_size != 0U) && (shift != 0U); shift >>= 1)
    {
        if((tmp_size >> shift) != 0U)
        {
            bit_size += shift;
            tmp_size >>= shift;
        }
    }

    return (bit_size + tmp_size);
#endif
}

/**
 * Determines the absolute value of a si32 input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Absolute value, Unit: N/A, Resolution: N/A, Range: [0, SI32_MAX]
 *
 * \details
 * Determines the absolute value of a si32 input value. \n
 * Saturated operation : MTLI_AbsSatSi32(-2147483648) = 2147483647
 *
 * \requirements
 * \req{SwDD_SUPP, 1177}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_AbsSatSi32Inl( const si32 inp )
{
    return (inp == SI32_MIN) ? SI32_MAX : (inp >= 0) ? inp : (-inp);
}

/*############################################################################*/
/*                 To be inlined functions from mtlimath.c                    */
/*############################################################################*/

/**
 * Determines the sign of a si16 input value.
 *
 * \param[in]      inp  si16 input value to extract sign, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Sign of the input value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the sign of a si16 input value. \n
 * Returns -1 if the input value is negative. \n
 * Returns 0 if the input value is null. \n
 * Returns 1 if the input value is positive.
 *
 * \requirements
 * \req{SwDD_SUPP, 1173}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_SignSi16Inl(const si16 inp)
{
    return (inp > 0) - (inp < 0);
}

/**
 * Determines the sign of a si32 input value.
 *
 * \param[in]      inp  si32 input value to extract sign, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Sign of the input value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the sign of a si32 input value. \n
 * Returns -1 if the input value is negative. \n
 * Returns 0 if the input value is null. \n
 * Returns 1 if the input value is positive.
 *
 * \requirements
 * \req{SwDD_SUPP, 1173}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_SignSi32Inl(const si32 inp)
{
    return (inp > 0) - (inp < 0);
}

/**
 * Determines the absolute value of a si16 input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Absolute value, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX]
 *
 * \details
 * Determines the absolute value of a si16 input value. \n
 * Saturated operation : MTLI_AbsSatSi16(-32768) = 32767
 *
 * \requirements
 * \req{SwDD_SUPP, 1177}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_AbsSatSi16Inl(const si16 inp)
{
    return (inp == SI16_MIN) ? SI16_MAX : (inp >= 0) ? inp : (-inp);
}

/**
 * Determines the absolute value of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Absolute value, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX + 1]
 *
 * \details
 * Determines the absolute value of a si16 input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1239}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_AbsSi16Inl(const si16 inp)
{
    return (inp >= 0) ? (u16)inp : (u16)(-inp);
}

/**
 * Determines the absolute value of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Absolute value, Unit: N/A, Resolution: N/A, Range: [0, SI32_MAX + 1]
 *
 * \details
 * Determines the absolute value of a si32 input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1239}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_AbsSi32Inl(const si32 inp)
{
    return (inp >= 0) ? (u32)inp : (u32)(-inp);
}

/**
 * Determines the absolute value of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [MTLI_SI64_MIN, MTLI_SI64_MAX]
 * \return         Absolute value, Unit: N/A, Resolution: N/A, Range: [0, MTLI_SI64_MAX + 1]
 *
 * \details
 * Determines the absolute value of a si64 input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1239}
 * \verification
 * \vsoft
 */
INLINE static u64 MTLI_AbsSi64Inl(const si64 inp)
{
    return (inp >= 0) ? (u64)inp : (u64)(-inp);
}

/**
 * Determines the absolute difference of input values.
 *
 * \param[in]      inp_a  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_b  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Absolute difference, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the absolute difference of si16 input values.
 *
 * \requirements
 * \req{SwDD_SUPP, 1238}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_AbsDiffSi16Inl(const si16 inp_a, const si16 inp_b)
{
    const si32 res = (inp_b > inp_a) ? ((si32)inp_b - (si32)inp_a) :
                                       ((si32)inp_a - (si32)inp_b);
    return (u16)res;
}

/**
 * Determines the absolute difference of input values.
 *
 * \param[in]      inp_a  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_b  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Absolute difference, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Determines the absolute difference of si32 input values.
 *
 * \requirements
 * \req{SwDD_SUPP, 1238}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_AbsDiffSi32Inl(const si32 inp_a, const si32 inp_b)
{
    const si64 res = (inp_b > inp_a) ? ((si64)inp_b - (si64)inp_a) :
                                       ((si64)inp_a - (si64)inp_b);
    return (u32)res;
}

/**
 * Determines the absolute difference of input values.
 *
 * \param[in]      inp_a  Input value, Unit: N/A, Resolution: N/A, Range: [MTLI_SI64_MIN, MTLI_SI64_MAX]
 * \param[in]      inp_b  Input value, Unit: N/A, Resolution: N/A, Range: [MTLI_SI64_MIN, MTLI_SI64_MAX]
 * \return         Absolute difference, Unit: N/A, Resolution: N/A, Range: [0, MTLI_U64_MAX]
 *
 * \details
 * Determines the absolute difference of si64 input values.
 *
 * \requirements
 * \req{SwDD_SUPP, 1238}
 * \verification
 * \vsoft
 */
INLINE static u64 MTLI_AbsDiffSi64Inl(const si64 inp_a, const si64 inp_b)
{
    const si64 res = (inp_b > inp_a) ? (inp_b - inp_a) :
                                       (inp_a - inp_b);
    return (u64)res;
}

/**
 * Determines the negation of a si8 input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Negated value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Determines the negation of a si8 input value. \n
 * Saturated operation : MTLI_NegateSatSi8(-128) = 127
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_NegateSatSi8Inl(const si8 inp)
{
    si8 result;

    if (inp != SI8_MIN)
    {
        result = -inp;
    }
    else
    {
        result = SI8_MAX;
    }

    return result;
}

/**
 * Determines the negation of a si16 input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Negated value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Determines the negation of a si16 input value. \n
 * Saturated operation : MTLI_NegateSatSi16(-32768) = 32767
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_NegateSatSi16Inl(const si16 inp)
{
    si16 result;

    if (inp != SI16_MIN)
    {
        result = -inp;
    }
    else
    {
        result = SI16_MAX;
    }

    return result;
}

/**
 * Determines the negation of a si32 input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Negated value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Determines the negation of a si32 input value. \n
 * Saturated operation : MTLI_NegateSatSi32(-2147483648) = 2147483647
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_NegateSatSi32Inl(const si32 inp)
{
    si32 result;

    if (inp != SI32_MIN)
    {
        result = -inp;
    }
    else
    {
        result = SI32_MAX;
    }

    return result;
}

/**
 * Calculates the negation of a si8 input value.
 *
 * \param[out]     p_neg Negated value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      inp   Input value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Flag  for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Calculates the negation of a si8 input value. \n
 * In case of overflow saturated value is returned and the whole function returns FALSE \n
 * Otherwise, the function returns TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_NegateSi8Inl(si8 *p_neg, const si8 inp)
{
    bool_T flag;

    if (inp != SI8_MIN)
    {
        *p_neg = -inp;
        flag = TRUE;
    }
    else
    {
        *p_neg = SI8_MAX;
        flag = FALSE;
    }

    return flag;
}

/**
 * Calculates the negation of a si16 input value.
 *
 * \param[out]     p_neg Negated value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp   Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag  for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Calculates the negation of a si16 input value. \n
 * In case of overflow saturated value is returned and the whole function returns FALSE \n
 * Otherwise, the function returns TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_NegateSi16Inl(si16 *p_neg, const si16 inp)
{
    bool_T flag;

    if (inp != SI16_MIN)
    {
        *p_neg = -inp;
        flag = TRUE;
    }
    else
    {
        *p_neg = SI16_MAX;
        flag = FALSE;
    }

    return flag;
}

/**
 * Calculates the negation of a si32 input value.
 *
 * \param[out]     p_neg Negated value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp   Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag  for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Calculates the negation of a si32 input value. \n
 * In case of overflow saturated value is returned and the whole function returns FALSE \n
 * Otherwise, the function returns TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1214}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_NegateSi32Inl(si32 *p_neg, const si32 inp)
{
    bool_T flag;

    if (inp != SI32_MIN)
    {
        *p_neg = -inp;
        flag = TRUE;
    }
    else
    {
        *p_neg = SI32_MAX;
        flag = FALSE;
    }

    return flag;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_MinSi8Inl(const si8 inp_a, const si8 inp_b)
{
    si8 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_MinU8Inl(const u8 inp_a, const u8 inp_b)
{
    u8 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MinSi16Inl(const si16 inp_a, const si16 inp_b)
{
    si16 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_MinU16Inl(const u16 inp_a, const u16 inp_b)
{
    u16 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MinSi32Inl(const si32 inp_a, const si32 inp_b)
{
    si32 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the minimal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Minimal value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Determines the minimal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_MinU32Inl(const u32 inp_a, const u32 inp_b)
{
    u32 result;

    if (inp_a > inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_MaxSi8Inl(const si8 inp_a, const si8 inp_b)
{
    si8 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_MaxU8Inl(const u8 inp_a, const u8 inp_b)
{
    u8 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MaxSi16Inl(const si16 inp_a, const si16 inp_b)
{
    si16 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_MaxU16Inl(const u16 inp_a, const u16 inp_b)
{
    u16 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MaxSi32Inl(const si32 inp_a, const si32 inp_b)
{
    si32 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Determines the maximal value between inp_a and inp_b.
 *
 * \param[in]      inp_a  Input value a, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      inp_b  Input value b, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Maximal value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Determines the maximal value between inp_a and inp_b.
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_MaxU32Inl(const u32 inp_a, const u32 inp_b)
{
    u32 result;

    if (inp_a < inp_b)
    {
        result = inp_b;
    }
    else
    {
        result = inp_a;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_LimSi8Inl(const si8 inp, const si8 lim_min, const si8 lim_max)
{
    si8 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_LimU8Inl(const u8 inp, const u8 lim_min, const u8 lim_max)
{
    u8 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_LimSi16Inl(const si16 inp, const si16 lim_min, const si16 lim_max)
{
    si16 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_LimU16Inl(const u16 inp, const u16 lim_min, const u16 lim_max)
{
    u16 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_LimSi32Inl(const si32 inp, const si32 lim_min, const si32 lim_max)
{
    si32 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given ranges in case of overflow.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Returns lim_min or lim_max if the input value is less than lim_min or greater than lim_max.
 * Otherwise the input value is returned.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_LimU32Inl(const u32 inp, const u32 lim_min, const u32 lim_max)
{
    u32 result;

    if (inp < lim_min)
    {
        result = lim_min;
    }
    else if (inp > lim_max)
    {
        result = lim_max;
    }
    else
    {
        result = inp;
    }
    return result;
}

/**
 * Limits an input value to the given range.
 *
 * \param[out]     p_result  Output value, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      lim_min  Minimal limit, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      lim_max  Maximal limit, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \return         Limited value, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 *
 * \details
 * Limits an input value to the given ranges lim_min and lim_max. \n
 * In case of inp is less then lim_min limits inp to lim_min and returns FALSE. \n
 * In case of inp is more then lim_max limits inp to lim_max and returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1182}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_LimSi64Inl(si64 *p_result, const si64 inp, const si64 lim_min, const si64 lim_max)
{
    bool_T corr_flag;

    if (inp < lim_min)
    {
        *p_result = lim_min;
        corr_flag = FALSE;
    }
    else if (inp > lim_max)
    {
        *p_result = lim_max;
        corr_flag = FALSE;
    }
    else
    {
        *p_result = inp;
        corr_flag = TRUE;
    }

    return corr_flag;
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to si8 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_AddSatSi8Inl(const si8 sum_a, const si8 sum_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    /*
     * To use the renesas function _ADD_SAT for 8-bit variables the shift should be performed.
     * The value should be moved to high order bits.
     * In case 8 bit variables the bit shift is (32 - 8) = 24.
     */
    si32 result = (__ADD_SAT((si32)sum_a << 24U, (si32)sum_b << 24U)) >> 24U;
    return (si8)result;
#else
    si32 result = (si32)sum_a + (si32)sum_b;

    /** Limits possible overflow */
    return ((si8)MTLI_LimSi32Inl(result, (si32)SI8_MIN, (si32)SI8_MAX));
#endif
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to u8 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_AddSatU8Inl(const u8 sum_a, const u8 sum_b)
{
    return ((U8_MAX - sum_b) >= sum_a) ? (sum_a + sum_b) : (U8_MAX);
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to si16 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_AddSatSi16Inl(const si16 sum_a, const si16 sum_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    si32 result = (__ADD_SAT((si32)sum_a << 16, (si32)sum_b << 16)) >> 16;
    return (si16)result;
#else
    si32 result = (si32)sum_a + (si32)sum_b;

    /** Limits possible overflow */
    return ((si16)MTLI_LimSi32Inl(result, (si32)SI16_MIN, (si32)SI16_MAX));
#endif
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to u16 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_AddSatU16Inl(const u16 sum_a, const u16 sum_b)
{
    return (((u16)U16_MAX - sum_b) >= sum_a) ? (sum_a + sum_b) : ((u16)U16_MAX);
}

/**
 * Adds up input values sum_a and sum_b.
 *
 * \param[out]     p_res_sum  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Adds up input values sum_a and sum_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AddSi16Inl(si16 *p_res_sum, const si16 sum_a, const si16 sum_b)
{
    bool_T flag = TRUE;
    si32 result = (si32)sum_a + (si32)sum_b;

    if((result < SI16_MIN) || (result > SI16_MAX))
    {
        flag = FALSE;
        *p_res_sum = MTLI_WrapSi32toSi16Inl(result);
    }
    else
    {
        *p_res_sum = (si16)result;
    }

    return flag;
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to si32 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_AddSatSi32Inl(const si32 sum_a, const si32 sum_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    return(__ADD_SAT(sum_a, sum_b));
#else
    si32 result;

    if (((sum_a >= 0) && (sum_b < (SI32_MAX - sum_a))) || ((sum_a < 0) && (sum_b > (SI32_MIN - sum_a))))
    {
        result = sum_a + sum_b;
    }
    else if (sum_a >= 0)
    {
        result = SI32_MAX;
    }
    else
    {
        result = SI32_MIN;
    }

    return result;
#endif
}

/**
 * Adds up input values sum_a and sum_b and saturates the result.
 *
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Sum of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Adds up input values sum_a and sum_b
 * and limits the result to u32 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_AddSatU32Inl(const u32 sum_a, const u32 sum_b)
{
    return ((U32_MAX - sum_b) >= sum_a) ? (sum_a + sum_b) : (U32_MAX);
}

/**
 * Adds up input values sum_a and sum_b.
 *
 * \param[out]     p_res_sum  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Adds up input values sum_a and sum_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AddSi32Inl(si32 *p_res_sum, const si32 sum_a, const si32 sum_b)
{
    bool_T flag = TRUE;

#if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON)
    *p_res_sum = asmAddOv(sum_a, sum_b);

    /* check the overflow bit */
    flag = 0U == asmGetOverflow();
#else
    si64 long_res = (si64)sum_a + (si64)sum_b;

    if ((long_res < SI32_MIN) || (long_res > SI32_MAX))
    {
        flag = FALSE;
        *p_res_sum = MTLI_WrapSi64toSi32Inl(long_res);
    }
    else
    {
        *p_res_sum = (si32)long_res;
    }
#endif

    return flag;
}

/**
 * Adds up input values sum_a and sum_b.
 * 64 bits version.
 *
 * \param[out]     p_res_sum  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      sum_a  Value a to sum up, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      sum_b  Value b to sum up, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Adds up input values sum_a and sum_b. \n
 * The result is stored at the output pointer. \n
 * In case of overflow the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AddSi64Inl(si64 *p_res_sum, const si64 sum_a, const si64 sum_b)
{
    bool_T flag = FALSE;

    if (((sum_a >= 0) && (sum_b <= (MTLI_SI64_MAX - sum_a)))
        || ((sum_a < 0) && (sum_b >= (MTLI_SI64_MIN - sum_a))))
    {
        flag = TRUE;
        *p_res_sum = sum_a + sum_b;
    }

    return flag;
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to si8 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_SubSatSi8Inl(const si8 inp_a, const si8 sub_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    /*
     * To use the renesas function _SUB_SAT for 8-bit variables the shift should be performed.
     * The value should be moved to high order bits.
     * In case 8 bit variables the bit shift is (32 - 8) = 24.
     */
    si32 result = (__SUB_SAT((si32)inp_a << 24U, (si32)sub_b << 24U)) >> 24U;
    return (si8)result;
#else
    si32 result = (si32)inp_a - (si32)sub_b;

    /** Limits possible overflow */
    return ((si8)MTLI_LimSi32Inl(result, (si32)SI8_MIN, (si32)SI8_MAX));
#endif
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to u8 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_SubSatU8Inl(const u8 inp_a, const u8 sub_b)
{
    return (inp_a >= sub_b) ? (u8)(inp_a - sub_b) : 0U;
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to si16 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_SubSatSi16Inl(const si16 inp_a, const si16 sub_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    si32 result = (__SUB_SAT((si32)inp_a << 16, (si32)sub_b << 16)) >> 16;
    return (si16)result;
#else
    si32 result = (si32)inp_a - (si32)sub_b;

    /** Limits possible overflow */
    return ((si16)MTLI_LimSi32Inl(result, (si32)SI16_MIN, (si32)SI16_MAX));
#endif
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to u16 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_SubSatU16Inl(const u16 inp_a, const u16 sub_b)
{
    return (inp_a >= sub_b) ? (u16)(inp_a - sub_b) : 0U;
}

/**
 * Subtracts input values inp_a and sub_b.
 *
 * \param[out]     p_res_sub  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SubSi16Inl(si16 *p_res_sub, const si16 inp_a, const si16 sub_b)
{
    bool_T flag = TRUE;
    si32 result = (si32)inp_a - (si32)sub_b;

    if ((result < SI16_MIN) || (result > SI16_MAX))
    {
        flag = FALSE;
        *p_res_sub = MTLI_WrapSi32toSi16Inl(result);
    }
    else
    {
        *p_res_sub = (si16)result;
    }

    return flag;
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to si32 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_SubSatSi32Inl(const si32 inp_a, const si32 sub_b)
{
#if (A_DAS_MTLI_REN_INTRINSICS_1 == F_DAS_ON) && !defined (ZMTLI_TEST_16_BIT_CNT) && !defined (TMPL_USE_PC)
    return(__SUB_SAT(inp_a, sub_b));
#else
    si32 result;

    if (((sub_b >= 0) && (inp_a > (SI32_MIN + sub_b))) || ((sub_b < 0) && (inp_a < (SI32_MAX + sub_b))))
    {
        result = inp_a - sub_b;
    }
    else if (sub_b >= 0)
    {
        result=SI32_MIN;
    }
    else
    {
        result=SI32_MAX;
    }

    return result;
#endif
}

/**
 * Subtracts input values inp_a and sub_b and saturates the result.
 *
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Difference of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * In case of overflow, limits the result to u32 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_SubSatU32Inl(const u32 inp_a, const u32 sub_b)
{
    return (inp_a >= sub_b) ? (inp_a - sub_b) : 0U;
}

/**
 * Subtracts input values inp_a and sub_b and wraps the result.
 *
 * \param[out]     p_res_sub  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_a  Value from which to subtract, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      sub_b  Value to be subtracted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Subtracts input values inp_a and sub_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SubSi32Inl(si32 *p_res_sub, const si32 inp_a, const si32 sub_b)
{
    bool_T flag = TRUE;

#if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON)
    *p_res_sub = asmSubOv(inp_a, sub_b);

    /* check the overflow bit */
    flag = 0U == asmGetOverflow();

#else
    si64 long_res = (si64)inp_a - (si64)sub_b;

    if ((long_res < SI32_MIN) || (long_res > SI32_MAX))
    {
        flag = FALSE;
        *p_res_sub = MTLI_WrapSi64toSi32Inl(long_res);
    }
    else
    {
        *p_res_sub = (si32)long_res;
    }
#endif

    return flag;
}

/**
 * Multiplies input values fac_a and fac_b and saturates the result.
 *
 * \param[in]      fac_a  Factor a of multiplication, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Factor b of multiplication, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Multiplication of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Multiplies input values fac_a and fac_b. \n
 * In case of overflow, limits the result to si16 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MulSatSi16Inl(const si16 fac_a, const si16 fac_b)
{
    si32 result = (si32)fac_a * (si32)fac_b;

    /** Limits possible overflow */
    return ((si16)MTLI_LimSi32Inl(result, (si32)SI16_MIN, (si32)SI16_MAX));
}

/**
 * Multiplies input values fac_a and fac_b.
 *
 * \param[out]     p_res_mul  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_a  Factor a of multiplication, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Factor b of multiplication, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values fac_a and fac_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulSi16Inl(si16 *p_res_mul, const si16 fac_a, const si16 fac_b)
{
    bool_T flag = TRUE;
    si32 result = (si32)fac_a * (si32)fac_b;

    if ((result < SI16_MIN) || (result > SI16_MAX))
    {
        flag = FALSE;
        *p_res_mul = MTLI_WrapSi32toSi16Inl(result);
    }
    else
    {
        *p_res_mul = (si16)result;
    }

    return flag;
}

/**
 * Multiplies input values fac_a and fac_b and saturates the result.
 *
 * \param[in]      fac_a  Factor a of multiplication, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      fac_b  Factor b of multiplication, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Multiplication of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Multiplies input values fac_a and fac_b. \n
 * In case of overflow, limits the result to si32 limits.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MulSatSi32Inl(const si32 fac_a, const si32 fac_b)
{
    si32 result;

    si64 long_res = (si64)fac_a * (si64)fac_b;

    if (long_res < SI32_MIN)
    {
        result = SI32_MIN;
    }
    else if (long_res > SI32_MAX)
    {
        result = SI32_MAX;
    }
    else
    {
        result = (si32)long_res;
    }

    return result;
}

/**
 * Multiplies input values fac_a and fac_b.
 *
 * \param[out]     p_res_mul  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      fac_a  Factor a of multiplication, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      fac_b  Factor b of multiplication, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values fac_a and fac_b. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulSi32Inl(si32 *p_res_mul, const si32 fac_a, const si32 fac_b)
{
    bool_T flag = TRUE;

#if (A_DAS_MTLI_PPC_INTRINSICS_1 == F_DAS_ON)
    *p_res_mul = asmMulOv(fac_a, fac_b);

    /* check the overflow bit */
    flag = 0U == asmGetOverflow();
#else
    si64 long_res = (si64)fac_a * (si64)fac_b;

    if ((long_res < SI32_MIN) || (long_res > SI32_MAX))
    {
        flag = FALSE;
        *p_res_mul = MTLI_WrapSi64toSi32Inl(long_res);
    }
    else
    {
        *p_res_mul = (si32)long_res;
    }
#endif

    return flag;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - SI16_MIN if div_a < 0 \n
 *  - 0 if  div_a = 0 \n
 *  - SI16_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_DivSatSi16Inl(const si16 inp_a, const si16 div_b)
{
    si16 result;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a < 0)
        {
            result = SI16_MIN;
        }
        else if (inp_a > 0)
        {
            result = SI16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else if (div_b == -1)
    {
        if (inp_a == SI16_MIN)
        {
            result = SI16_MAX;
        }
        else
        {
            result = inp_a * (-1);
        }
    }
    else
    {
        result = inp_a / div_b;
    }

    return result;
}

/**
 * Divides input values inp_a by div_b and saturates and rounds the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - SI16_MIN if div_a < 0 \n
 *  - 0 if  div_a = 0 \n
 *  - SI16_MAX if div_a > 0 \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_DivSatRoundSi16Inl(const si16 inp_a, const si16 div_b)
{
    si16 result, mod;
    u16 mod_abs_doubled;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a < 0)
        {
            result = SI16_MIN;
        }
        else if (inp_a > 0)
        {
            result = SI16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else if (div_b == -1)
    {
        if (inp_a == SI16_MIN)
        {
            result = SI16_MAX;
        }
        else
        {
          result = inp_a * (-1);
        }
    }
    else
    {
        result = inp_a / div_b;
        mod = inp_a - (div_b * result); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> 2*|modulus| >= |div_b|              */
        /* If the sign of the two inputs are different a round up is equal to a substraction of 1 */
        /* If the sign of the two inputs are equal a round up is equal to an addition of 1        */
        mod_abs_doubled = (u16)(MTLI_AbsSatSi16Inl(mod)) << 1;

        /* Saturation */
        if (mod_abs_doubled > SI16_MAX)
        {
            mod_abs_doubled = SI16_MAX;
        }

        if ((si16)mod_abs_doubled >= MTLI_AbsSatSi16Inl(div_b))
        {
            if (((div_b > 0) && (inp_a < 0)) || ((div_b < 0) && (inp_a > 0)))
            {
                result--;
            }
            else
            {
                result++;
            }
        }
        else
        {
            /** Result not modified */
        }
    }

    return result;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivSi16Inl(si16 *p_res_div, const si16 inp_a, const si16 div_b)
{
    bool_T flag;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else if (div_b == -1)
    {
        if (inp_a == SI16_MIN)
        {
            *p_res_div = 0;
            flag = FALSE;
        }
        else
        {
            *p_res_div = inp_a * (-1);
            flag = TRUE;
        }
    }
    else
    {
        *p_res_div = inp_a / div_b;
        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivRoundSi16Inl(si16 *p_res_div, const si16 inp_a, const si16 div_b)
{
    bool_T flag;
    si16 mod;
    u16 mod_abs_doubled;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else if (div_b == -1)
    {
        if (inp_a == SI16_MIN)
        {
            *p_res_div = 0;
            flag = FALSE;
        }
        else
        {
            *p_res_div = inp_a * (-1);
            flag = TRUE;
        }
    }
    else
    {
        *p_res_div = inp_a / div_b;
        mod = inp_a - (div_b * (*p_res_div)); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> 2*|modulus| >= |div_b|              */
        /* If the sign of the two inputs are different a round up is equal to a substraction of 1 */
        /* If the sign of the two inputs are equal a round up is equal to an addition of 1        */
        mod_abs_doubled = (u16)(MTLI_AbsSatSi16Inl(mod)) << 1;

        /* Saturation */
        if (mod_abs_doubled > SI16_MAX)
        {
            mod_abs_doubled = SI16_MAX;
        }

        if ((si16)mod_abs_doubled >= MTLI_AbsSatSi16Inl(div_b))
        {
            if (((div_b > 0) && (inp_a < 0)) || ((div_b < 0) && (inp_a > 0)))
            {
                (*p_res_div)--;
            }
            else
            {
                (*p_res_div)++;
            }
        }
        else
        {
            /** Result not modified */
        }

        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - 0 if  div_a = 0 \n
 *  - U16_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_DivSatU16Inl(const u16 inp_a, const u16 div_b)
{
    u16 result;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0U);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a > 0)
        {
            result = U16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        /** Calculates quotient */
        result = inp_a / div_b;
    }

    return result;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - 0 if  div_a = 0 \n
 *  - U16_MAX if div_a > 0 \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_DivSatRoundU16Inl(const u16 inp_a, const u16 div_b)
{
    u16 result, mod;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0U);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a > 0)
        {
            result = U16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = inp_a / div_b;
        mod = inp_a - (div_b * result); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> modulus > U16_MAX/2 OR 2*modulus >= div_b */
        if (((u32)mod * 2) >= div_b)
        {
            result++;
        }
    }

    return result;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivU16Inl(u16 *p_res_div, const u16 inp_a, const u16 div_b)
{
    bool_T flag;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else
    {
        /** Calculates quotient */
        *p_res_div = inp_a / div_b;
        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivRoundU16Inl(u16 *p_res_div, const u16 inp_a, const u16 div_b)
{
    bool_T flag;
    u16 mod;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else
    {
        *p_res_div = inp_a / div_b;
        mod = inp_a - (div_b * (*p_res_div)); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> modulus > U16_MAX/2 OR 2*modulus >= div_b */
        if (((u32)mod * 2) >= div_b)
        {
            (*p_res_div)++;
        }

        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - SI32_MIN if div_a < 0 \n
 *  - 0 if  div_a = 0 \n
 *  - SI32_MAX if div_a > 0
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_DivSatSi32Inl(const si32 inp_a, const si32 div_b)
{
    si32 result;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a < 0)
        {
            result = SI32_MIN;
        }
        else if (inp_a > 0)
        {
            result = SI32_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else if (div_b == -1)
    {
        if (inp_a == SI32_MIN)
        {
            result = SI32_MAX;
        }
        else
        {
            result = inp_a * (-1);
        }
    }
    else
    {
        result = inp_a / div_b;
    }

    return result;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - SI32_MIN if div_a < 0 \n
 *  - 0 if  div_a = 0 \n
 *  - SI32_MAX if div_a > 0 \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_DivSatRoundSi32Inl(const si32 inp_a, const si32 div_b)
{
    si32 result, mod;
    u32 mod_abs_doubled;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a < 0)
        {
            result = SI32_MIN;
        }
        else if (inp_a > 0)
        {
            result = SI32_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else if (div_b == -1)
    {
        if (inp_a == SI32_MIN)
        {
            result = SI32_MAX;
        }
        else
        {
            result = inp_a * (-1);
        }
    }
    else
    {
        result = inp_a / div_b;
        mod = inp_a - (div_b * result); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> 2*|modulus| >= |div_b|              */
        /* If the sign of the two inputs are different a round up is equal to a substraction of 1 */
        /* If the sign of the two inputs are equal a round up is equal to an addition of 1        */
        mod_abs_doubled = (u32)(MTLI_AbsSatSi32Inl(mod)) << 1;

        /* Saturation */
        if (mod_abs_doubled > SI32_MAX)
        {
            mod_abs_doubled = SI32_MAX;
        }

        if ((si32)mod_abs_doubled >= MTLI_AbsSatSi32Inl(div_b))
        {
            if (((div_b > 0) && (inp_a < 0)) || ((div_b < 0) && (inp_a > 0)))
            {
                result--;
            }
            else
            {
                result++;
            }
        }
        else
        {
            /** Result not modified */
        }
    }

    return result;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivSi32Inl(si32 *p_res_div, const si32 inp_a, const si32 div_b)
{
    bool_T flag;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else if (div_b == -1)
    {
        if (inp_a == SI32_MIN)
        {
            *p_res_div = 0;
            flag = FALSE;
        }
        else
        {
            *p_res_div = inp_a * (-1);
            flag = TRUE;
        }
    }
    else
    {
        *p_res_div = inp_a / div_b;
        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivRoundSi32Inl(si32 *p_res_div, const si32 inp_a, const si32 div_b)
{
    bool_T flag;
    si32 mod;
    u32 mod_abs_doubled;

    if (div_b == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else if (div_b == -1)
    {
        if (inp_a == SI32_MIN)
        {
            *p_res_div = 0;
            flag = FALSE;
        }
        else
        {
            *p_res_div = inp_a * (-1);
            flag = TRUE;
        }
    }
    else
    {
        *p_res_div = inp_a / div_b;
        mod = inp_a - (div_b * (*p_res_div)); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> 2*|modulus| >= |div_b|              */
        /* If the sign of the two inputs are different a round up is equal to a substraction of 1 */
        /* If the sign of the two inputs are equal a round up is equal to an addition of 1        */
        mod_abs_doubled = (u32)(MTLI_AbsSatSi32Inl(mod)) << 1;

        /* Saturation */
        if (mod_abs_doubled > SI32_MAX)
        {
            mod_abs_doubled = SI32_MAX;
        }

        if ((si32)mod_abs_doubled >= MTLI_AbsSatSi32Inl(div_b))
        {
            if (((div_b > 0) && (inp_a < 0)) || ((div_b < 0) && (inp_a > 0)))
            {
                (*p_res_div)--;
            }
            else
            {
                (*p_res_div)++;
            }
        }
        else
        {
            /** Result not modified */
        }

        flag = TRUE;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - 0 if  div_a = 0 \n
 *  - U32_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_DivSatU32Inl(const u32 inp_a, const u32 div_b)
{
    u32 result;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0U);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a > 0)
        {
            result = U32_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        /** Calculates quotient */
        result = inp_a / div_b;
    }

    return result;
}

/**
 * Divides input values inp_a by div_b and saturates the result.
 *
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Division of the inputs, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *  - 0 if  div_a = 0 \n
 *  - U32_MAX if div_a > 0 \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_DivSatRoundU32Inl(const u32 inp_a, const u32 div_b)
{
    u32 result, mod;

    /** In case of division by zero, an error trace is activated */
    XMTLI_ASSERT(div_b != 0U);
    if (div_b == 0)
    {
        /** Determines limit result */
        if (inp_a > 0)
        {
            result = U32_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        result = inp_a / div_b;
        mod = inp_a - (div_b * result); /* inp_a % div_b */

        /* Result is rounded up if floating digits >= 0.5 --> modulus > U32_MAX/2 OR 2*modulus >= div_b */
        if ((mod > (U32_MAX / 2)) || ((2 * mod) >= div_b))
        {
            result++;
        }
    }

    return result;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivU32Inl(u32 *p_res_div, const u32 inp_a, const u32 div_b)
{
    bool_T flag = TRUE;

    switch(div_b)
    {
        case 0:

            *p_res_div = 0;
            flag = FALSE;
        break;
        case 1:

            *p_res_div = inp_a;
        break;
        case 2:

            *p_res_div = inp_a >> 1;
        break;
        default:

            /** Calculates quotient */
            *p_res_div = inp_a / div_b;
        break;
    }

    return flag;
}

/**
 * Divides input values inp_a by div_b.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      inp_a  Numerator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_b  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Divides input values inp_a by div_b. \n
 * In case of overflow or division by zero,
 * the output pointer is set to 0 and the function returns FALSE. \n
 * Otherwise, the result is stored in the output pointer and the function returns TRUE. \n
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_DivRoundU32Inl(u32 *p_res_div, const u32 inp_a, const u32 div_b)
{
    bool_T flag = TRUE;
    u32 mod;

    switch(div_b)
    {
        case 0:

            *p_res_div = 0;
            flag = FALSE;
        break;
        case 1:

            *p_res_div = inp_a;
        break;
        default:

            *p_res_div = inp_a / div_b;
            mod = inp_a - (div_b * (*p_res_div)); /* inp_a % div_b */

            /* Result is rounded up if floating digits >= 0.5 --> modulus > U32_MAX/2 OR 2*modulus >= div_b */
            if ((mod > (U32_MAX >> 1)) || ((mod << 1) >= div_b))
            {
                (*p_res_div)++;
            }
        break;
    }

    return flag;
}

/**
 * Performs an arithmetic shift right on an input value.
 *
 * \param[in]      inp  Value to be shifted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      shr_x  Shift value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Multiplication of the inputs, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Performs an arithmetic shift right on an input value. \n
 * Result is rounded towards zero. \n
 * If the input shift value causes a shift greater than the datatype range the function returns 0.
 *
 * \requirements
 * \req{SwDD_SUPP, 1210}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_AriShiftSi16Inl(const si16 inp, const u8 shr_x)
{
    si16 result;

    if(shr_x == 0)
    {
        result = inp;
    }
    else if ((shr_x > (MTLI_INL_BIT_CNT_2W - 1)) || (inp == 0))
    {
        result = 0;
    }
    else if(inp > 0)
    {
        result = (u16)inp >> shr_x;
    }
    else if (inp > SI16_MIN)
    {
        result = (u16)(-inp) >> shr_x;
        result *= (-1);
    }
    else
    {
        result = ((SI16_MAX >> shr_x) * (-1)) - 1;
    }

    return result;
}

/**
 * Performs an arithmetic shift right on an input value.
 *
 * \param[in]      inp  Value to be shifted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      shr_x  Shift value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Multiplication of the inputs, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Performs an arithmetic shift right on an input value. \n
 * Result is rounded towards zero. \n
 * If the input shift value causes a shift greater than the datatype range the function returns 0.
 *
 * \requirements
 * \req{SwDD_SUPP, 1210}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_AriShiftSi32Inl(const si32 inp, const u8 shr_x)
{
    si32 result;

    if(shr_x == 0)
    {
        result = inp;
    }
    else if ((shr_x > (MTLI_INL_BIT_CNT_4W - 1)) || (inp == 0))
    {
        result = 0;
    }
    else if(inp > 0)
    {
        u32 res = (u32)inp >> shr_x;
        result = (si32)res;
    }
    else if (inp > SI32_MIN)
    {
        u32 res = ((u32) -inp) >> shr_x;
        result = (si32)res;
        result *= -1;
    }
    else
    {
        u32 res = (u32)SI32_MAX >> shr_x;
        result = ((si32)res * (-1)) - 1;
    }

    return result;
}

/**
 * Performs an arithmetic shift right on an input 64-bit value.
 * 64 bits version.
 *
 * \param[in]      inp, Value to be shifted, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \param[in]      shr_x, Shift value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Input divided by 2^shr_x, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 *
 * \details
 * Performs an arithmetic shift right on an input 64-bit value. \n
 * Output value is input value divided by 2^shr_x rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1210}
 * \verification
 * \vsoft
 */
INLINE static si64 MTLI_AriShiftSi64Inl(const si64 inp, const u8 shr_x)
{
    si64 result;

    if(shr_x == 0)
    {
        result = inp;
    }
    else if((shr_x > (MTLI_INL_BIT_CNT_8W - 1)) || (inp == 0))
    {
        result = 0;
    }
    else if (inp > 0)
    {
        u64 res = (u64)inp >> shr_x;
        result = (si64)res;
    }
    else if(inp == MTLI_SI64_MIN)
    {
        u64 res = ((u64)MTLI_SI64_MAX + 1U) >> shr_x;
        result = (si64)res;
        result *= (-1);
    }
    else
    {
        u64 res = (u64) -inp;
        res = res >> shr_x;
        result = (si64)res;
        result *= (-1);
    }

    return result;
}

/**
 * Performs an arithmetic shift left on an input value.
 *
 * \param[in]      p_result   Output pointer, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp        Value to be shifted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      shl_x      Shift value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs an arithmetic shift left on an input value. \n
 * In case of overflow the output pointer is set to 0 and the function returns FALSE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1210}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AriLeftShiftSi32Inl(si32* p_result, const si32 inp, const u8 shl_x)
{
    bool_T corr_flag;

    si32 input = inp;
    if (input >= 0)
    {
        if(MTLI_AriShiftSi32(SI32_MAX, shl_x) >= input)
        {
            u32 res = (u32)input << shl_x;
            *p_result = (si32)res;
            corr_flag = TRUE;
        }
        else
        {
            *p_result = 0;
            corr_flag = FALSE;
        }
    }
    else if(input != SI32_MIN)
    {
        if(MTLI_AriShiftSi32(SI32_MIN, shl_x) <= input)
        {
            u32 res;
            input *= (-1);
            res = (u32)input << shl_x;
            *p_result = (si32)res;
            *p_result *= (-1);
            corr_flag = TRUE;
        }
        else
        {
            *p_result = 0;
            corr_flag = FALSE;
        }
    }
    else
    {
        if(shl_x != 0)
        {
            *p_result = 0;
            corr_flag = FALSE;
        }
        else
        {
            *p_result = SI32_MIN;
            corr_flag = TRUE;
        }
    }

    return corr_flag;
}

/**
 * Multiplies input values fac_a and fac_b, shifts the product right and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      shr_x  Number of bits to be shifted, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Multiplies input values fac_a and fac_b and shifts the product right. \n
 * In case of overflow, limits the result to si16 limits. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1175}
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MulShiftSatSi16Inl(const si16 fac_a, const si16 fac_b, const u8 shr_x)
{
    si16 result;
    si32 unsat_mul;

    unsat_mul = (si32)fac_a * (si32)fac_b;

    unsat_mul = MTLI_AriShiftSi32Inl(unsat_mul, shr_x);

    result = (si16)MTLI_LimSi32Inl(unsat_mul, (si32)SI16_MIN, (si32)SI16_MAX);

    return result;
}

/**
 * Multiplies input values fac_a and fac_b and shifts the product right.
 *
 * \param[out]     p_res_shift  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      shr_x  Number of bits to be shifted, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values fac_a and fac_b and shifts the product right. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1175}
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1169}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulShiftSi16Inl(si16 *p_res_shift, const si16 fac_a, const si16 fac_b, const u8 shr_x)
{
    bool_T flag = TRUE;
    si32 unsat_mul;

    unsat_mul = (si32)fac_a * (si32)fac_b;

    unsat_mul = MTLI_AriShiftSi32Inl(unsat_mul, shr_x);

    if ((unsat_mul < SI16_MIN) || (unsat_mul > SI16_MAX))
    {
        flag = FALSE;
        *p_res_shift = MTLI_WrapSi32toSi16Inl(unsat_mul);
    }
    else
    {
        *p_res_shift = (si16)unsat_mul;
    }

    return flag;
}

/**
 * Multiplies input values div_a and div_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of overflow, limits the result to si16 limits. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *   - SI16_MIN if div_a < 0 \n
 *   - 0 if  div_a = 0 \n
 *   - SI16_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MulDivSatSi16Inl(const si16 fac_a, const si16 fac_b, const si16 div_c)
{
    si16 result;
    si32 unsat_res = (si32)fac_a * (si32)fac_b;

    if (div_c == 0)
    {
        /** Determines limit result */
        if (unsat_res < 0)
        {
            result = SI16_MIN;
        }
        else if (unsat_res > 0)
        {
            result = SI16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        unsat_res /= (si32)div_c;
        result = (si16)MTLI_LimSi32Inl(unsat_res, (si32)SI16_MIN, (si32)SI16_MAX);
    }

    return result;
}

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * The result is stored in the output pointer. \n
 * In case of division by 0, the result is set to 0 and the function returns FALSE. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulDivSi16Inl(si16 *p_res_div, const si16 fac_a, const si16 fac_b, const si16 div_c)
{
    bool_T flag = TRUE;
    si32 unsat_res;

    if (div_c == 0)
    {
        /** Division by zero */
        flag = FALSE;
        *p_res_div = 0;
    }
    else
    {
        unsat_res = ((si32)fac_a * (si32)fac_b) / (si32)div_c;

        if ((unsat_res < SI16_MIN) || (unsat_res > SI16_MAX))
        {
            flag = FALSE;
            *p_res_div = MTLI_WrapSi32toSi16Inl(unsat_res);
        }
        else
        {
            *p_res_div = (si16)unsat_res;
        }
    }

    return flag;
}
/**
 * Multiplies input values div_a and div_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of overflow, limits the result to u8 limits. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *   - 0 if  div_a = 0 \n
 *   - U8_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_MulDivSatU8Inl(const u8 fac_a, const u8 fac_b, const u8 div_c)
{
    u8 result;
    u16 unsat_res;

    XMTLI_ASSERT(div_c != 0U);

    unsat_res = (u16)fac_a * (u16)fac_b;

    if (div_c == 0U)
    {
        /** Determines limit result */
        if (unsat_res > 0U)
        {
            result = U8_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        unsat_res /= (u16)div_c;
        result = (u8)MTLI_LimU16Inl(unsat_res, (u16)0, (u16)U8_MAX);
    }

    return result;
}
/**
 * Multiplies input values div_a and div_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of overflow, limits the result to u16 limits. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *   - 0 if  div_a = 0 \n
 *   - U16_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_MulDivSatU16Inl(const u16 fac_a, const u16 fac_b, const u16 div_c)
{
    u16 result;
    u32 unsat_res;

    XMTLI_ASSERT(div_c != 0U);

    unsat_res = (u32)fac_a * (u32)fac_b;

    if (div_c == 0)
    {
        /** Determines limit result */
        if (unsat_res > 0)
        {
            result = U16_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        unsat_res /= (u32)div_c;
        result = (u16)MTLI_LimU32Inl(unsat_res, (u32)0, (u32)U16_MAX);
    }

    return result;
}

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 *
 * \param[out]     p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * The result is stored in the output pointer. \n
 * In case of division by 0, the result is set to 0 and the function returns FALSE. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulDivU16Inl(u16 *p_res_div, const u16 fac_a, const u16 fac_b, const u16 div_c)
{
    bool_T flag;
    u32 unsat_res;

    if (div_c == 0)
    {
        /** Division by zero */
        flag = FALSE;
        *p_res_div = 0;
    }
    else
    {
        unsat_res = (u32)fac_a * (u32)fac_b;
        unsat_res /= (u32)div_c;

        if (unsat_res > (u16)U16_MAX)
        {
            flag = FALSE;
        }
        else
        {
            flag = TRUE;
        }

        *p_res_div = (u16)unsat_res;
    }

    return flag;
}

/**
 * Multiplies input values fac_a and fac_b and shifts the product right.
 *
 * \param[out]     p_res_shift  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      shr_x  Number of bits to be shifted, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values fac_a and fac_b and shifts the product right. \n
 * The result is stored in the output pointer. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1175}
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1168}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulShiftU32Inl(u32 *p_res_shift, const u32 fac_a, const u32 fac_b, const u8 shr_x)
{
    bool_T flag = TRUE;

    u64 long_res = ((u64)fac_a * (u64)fac_b) >> shr_x;

    if (long_res > U32_MAX)
    {
        flag = FALSE;
    }

    *p_res_shift = (u32)long_res;

    return flag;
}

/**
 * Multiplies input values div_a and div_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of overflow, limits the result to si32 limits. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *   - SI32_MIN if div_a < 0 \n
 *   - 0 if  div_a = 0 \n
 *   - SI32_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1175}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MulDivSatSi32Inl(const si32 fac_a, const si32 fac_b, const si32 div_c)
{
    si32 local_res;

    si64 unsat_res;

    XMTLI_ASSERT(div_c != 0);

    unsat_res = (si64)fac_a * (si64)fac_b;

    if (div_c == 0)
    {
        /** Determines limit result */
        if (unsat_res < 0)
        {
            local_res = SI32_MIN;
        }
        else if (unsat_res > 0)
        {
            local_res = SI32_MAX;
        }
        else
        {
            local_res = 0;
        }
    }
    else
    {
        unsat_res /= (si64)div_c;

        if (unsat_res < SI32_MIN)
        {
            local_res = SI32_MIN;
        }
        else if (unsat_res > SI32_MAX)
        {
            local_res = SI32_MAX;
        }
        else
        {
            local_res = (si32)unsat_res;
        }
    }

    return local_res;
}

/**
 * Multiplies input values div_a and div_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of overflow, limits the result to u32 limits. \n
 * In case of division by zero, an error trace is activated, and a limit result is calculated : \n
 *   - 0 if  div_a = 0 \n
 *   - U32_MAX if div_a > 0 \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_MulDivSatU32Inl(const u32 fac_a, const u32 fac_b, const u32 div_c)
{
    u32 result;

    u64 unsat_res;

    XMTLI_ASSERT(div_c != 0);

    unsat_res = (u64)fac_a * (u64)fac_b;

    if (div_c == 0)
    {
        /** Determines limit result */
        if (unsat_res > 0)
        {
            result = U32_MAX;
        }
        else
        {
            result = 0;
        }
    }
    else
    {
        unsat_res /= (u64)div_c;

        if (unsat_res > U32_MAX)
        {
            result = U32_MAX;
        }
        else
        {
            result = (u32)unsat_res;
        }
    }

    return result;
}

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 *
 * \param[in]      p_res_div  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Multiplies input values div_a and div_b and divides the product by div_c. \n
 * In case of division by zero, an error trace is activated. \n
 * The result is stored in the output pointer. \n
 * In case of division by 0, the result is set to 0 and the function returns FALSE. \n
 * In case of overflow, a wraparound is performed and the function returns FALSE. \n
 * Otherwise, the function returns TRUE. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulDivU32Inl(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c)
{
    bool_T flag;

    u64 unsat_res;

    XMTLI_ASSERT(div_c != 0);

    if (div_c == 0)
    {
        *p_res_div = 0;
        flag = FALSE;
    }
    else
    {
        unsat_res = (u64)fac_a * (u64)fac_b;
        unsat_res /= (u64)div_c;

        if (unsat_res > U32_MAX)
        {
            flag = FALSE;
        }
        else
        {
            flag = TRUE;
        }

        *p_res_div = (u32)unsat_res;
    }

    return flag;
}

/**
 * Executes the dot product of two vectors.
 *
 * \param[in]      x_1  X component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      y_1  Y component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      x_2  X component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      y_2  Y component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Dot product, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \pre            At least one input must be superior to SI16_MIN
 *
 * \details
 * Executes the dot product of two vectors represented by their X and Y components. \n
 * If all 4 inputs are equal to SI16_MIN the function will return SI32_MAX.
 *
 * \requirements
 * \req{SwDD_SUPP, 1211}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_DotProdSi32Inl(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2)
{
    return ((x_1 != SI16_MIN) || (y_1 != SI16_MIN)
        || (x_2 != SI16_MIN) || (y_2 != SI16_MIN))
        ? (((si32)x_1 * (si32)x_2) + ((si32)y_1 * (si32)y_2))
        : SI32_MAX;
}

/**
 * Executes the dot product of two vectors.
 *
 * \param[in]      x_1  X component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      y_1  Y component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      x_2  X component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      y_2  Y component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Dot product, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \pre            At least one input must be superior to SI64_MIN
 *
 * \details
 * Executes the dot product of two vectors represented by their X and Y components. \n
 * If all 4 inputs are equal to SI32_MIN the function will return SI64_MAX.
 *
 * \requirements
 * \req{SwDD_SUPP, 1211}
 * \verification
 * \vsoft
 */
INLINE static si64 MTLI_DotProdSi64Inl(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2)
{
    const si64 tmp_si64_max = MTLI_SI64_MAX;
    return ((x_1 != SI32_MIN) || (y_1 != SI32_MIN)
        || (x_2 != SI32_MIN) || (y_2 != SI32_MIN))
        ? (((si64)x_1 * (si64)x_2) + ((si64)y_1 * (si64)y_2))
        : tmp_si64_max;
}

/**
 * Executes the cross product of two vectors.
 *
 * \param[in]      x_1  X component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      y_1  Y component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      x_2  X component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      y_2  Y component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Cross product, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \pre            At least one input must be superior to SI16_MIN
 *
 * \details
 * Executes the cross product of two vectors represented by their X and Y components.
 *
 * \requirements
 * \req{SwDD_SUPP, 1212}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_CrossProdSi32Inl(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2)
{
    return (((si32)x_1 * (si32)y_2) - ((si32)y_1 * (si32)x_2));
}

/**
 * Executes the cross product of two vectors.
 *
 * \param[in]      x_1  X component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      y_1  Y component of the first vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      x_2  X component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      y_2  Y component of the second vector, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Cross product, Unit: N/A, Resolution: N/A, Range: [SI64_MIN, SI64_MAX]
 * \pre            At least one input must be superior to SI32_MIN
 *
 * \details
 * Executes the cross product of two vectors represented by their X and Y components.
 *
 * \requirements
 * \req{SwDD_SUPP, 1212}
 * \verification
 * \vsoft
 */
INLINE static si64 MTLI_CrossProdSi64Inl(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2)
{
    return (((si64)x_1 * (si64)y_2) - ((si64)y_1 * (si64)x_2));
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      *p_x_data  Pointer to the table of X-values, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      *p_y_data  Pointer to the table of Y-values, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 *
 * \requirements
 * \req{SwDD_SUPP, 1187}
 * \verification
 * \vsoft
 * Result is rounded towards zero.
 */
INLINE static si8 MTLI_LookUpRndSi8Inl(const si8 x_val,
                        const si8 p_x_data[],
                        const si8 p_y_data[],
                        const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U; /** Initial index of left data point value */
    u16  data_point_no_r = 0U; /** Initial index of right data point value */

    si8 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchSi8( x_val,
                       p_x_data,
                       &(data_point_no_l),
                       &(data_point_no_r),
                       cnt_data_point
                      );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndSi8( x_val,
                             p_x_data[data_point_no_l],
                             p_x_data[data_point_no_r],
                             p_y_data[data_point_no_l],
                             p_y_data[data_point_no_r]
                           );
    return result;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      *p_x_data  Pointer to the table of X-values, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      *p_y_data  Pointer to the table of Y-values, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1187}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_LookUpRndU8Inl(const u8 x_val,
                      const u8 p_x_data[],
                      const u8 p_y_data[],
                      const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U; /** Initial index of left data point value */
    u16  data_point_no_r = 0U; /** Initial index of right data point value */

    u8 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchU8( x_val,
                      p_x_data,
                      &(data_point_no_l),
                      &(data_point_no_r),
                      cnt_data_point
                     );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndU8( x_val,
                            p_x_data[data_point_no_l],
                            p_x_data[data_point_no_r],
                            p_y_data[data_point_no_l],
                            p_y_data[data_point_no_r]
                          );
    return result;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      *p_x_data  Pointer to the table of X-values, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      *p_y_data  Pointer to the table of Y-values, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 *
 * \requirements
 * \req{SwDD_SUPP, 1187}
 * \verification
 * \vsoft
 * Result is rounded towards zero.
 */
INLINE static si16 MTLI_LookUpRndSi16Inl(const si16 x_val,
                        const si16 p_x_data[],
                        const si16 p_y_data[],
                        const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U, /** Initial index of left data point value */
         data_point_no_r = 0U; /** Initial index of right data point value */

    si16 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchSi16( x_val,
                        p_x_data,
                        &(data_point_no_l),
                        &(data_point_no_r),
                        cnt_data_point
                       );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndSi16( x_val,
                              p_x_data[data_point_no_l],
                              p_x_data[data_point_no_r],
                              p_y_data[data_point_no_l],
                              p_y_data[data_point_no_r]
                            );
    return result;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      *p_x_data  Pointer to the table of X-values, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      *p_y_data  Pointer to the table of Y-values, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1187}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_LookUpRndU16Inl(const u16 x_val,
                      const u16 p_x_data[],
                      const u16 p_y_data[],
                      const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U, /** Initial index of left data point value */
         data_point_no_r = 0U; /** Initial index of right data point value */

    u16 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchU16( x_val,
                       p_x_data,
                       &(data_point_no_l),
                       &(data_point_no_r),
                       cnt_data_point
                      );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndU16( x_val,
                             p_x_data[data_point_no_l],
                             p_x_data[data_point_no_r],
                             p_y_data[data_point_no_l],
                             p_y_data[data_point_no_r]
                           );
    return result;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      *p_x_data  Pointer to the X-values, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      *p_y_data  Pointer to the Y-values, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 * Result is rounded towards zero.
 */
INLINE static si32 MTLI_LookUpRndSi32Inl(const si32 x_val,
                        const si32 p_x_data[],
                        const si32 p_y_data[],
                        const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U, /** Initial index of left data point value */
         data_point_no_r = 0U; /** Initial index of right data point value */

    si32 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchSi32( x_val,
                       p_x_data,
                       &(data_point_no_l),
                       &(data_point_no_r),
                       cnt_data_point
                      );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndSi32( x_val,
                              p_x_data[data_point_no_l],
                              p_x_data[data_point_no_r],
                              p_y_data[data_point_no_l],
                              p_y_data[data_point_no_r]
                            );
    return result;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      *p_x_data  Pointer to the X-values, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      *p_y_data  Pointer to the Y-values, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points. \n
 * If the input is out of the table of points, the Y-value of the closest point is returned. \n
 * Result is rounded towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1187}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_LookUpRndU32Inl(const u32 x_val,
                      const u32 p_x_data[],
                      const u32 p_y_data[],
                      const u16 cnt_data_point)
{
    u16  data_point_no_l = 0U, /** Initial index of left data point value */
         data_point_no_r = 0U; /** Initial index of right data point value */

    u32 result;

    /** Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchU32( x_val,
                       p_x_data,
                       &(data_point_no_l),
                       &(data_point_no_r),
                       cnt_data_point
                      );

    /** Interpolates and rounds the associated Y-value */
    result = MTLI_IpoRndU32( x_val,
                             p_x_data[data_point_no_l],
                             p_x_data[data_point_no_r],
                             p_y_data[data_point_no_l],
                             p_y_data[data_point_no_r]
                           );
    return result;
}

/**
 * Determines the square root value of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the square root value of an input value. \n
 * Resolution of square root value is sqrt( resolution input value * 2^(-16) ). \n
 * Example : resol. inp = 2^(-10) -> resol. sqrt value = 2^(-13).
 *
 * \requirements
 * \req{SwDD_SUPP, 1189}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_SqrtU16Inl(const u16 inp)
{
    u32 xn;
    u32 inp_loc = (u32)inp << MTLI_RES_SQRT_VAL;
#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
    u32 ref = 0;
    /* ref represents a Floating-Point Single-Precision variable here */
    ref = asmUItF(inp_loc);
    ref = asmFsqrt(ref);
    xn = asmFtUI(ref);
    if (xn == (U16_MAX + 1U))
    {
        xn = U16_MAX;
    }
#elif (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
    xn = MTLI_SqrtU32F32Inl(inp_loc);
    if (xn == (U16_MAX + 1U))
    {
        xn = U16_MAX;
    }
#else
    u32 ref = 0;
    si32 dif = 0;
    u16 inp_bit_cnt;

    xn = 1;
    inp_bit_cnt = MTLI_SizeU32Inl(inp_loc);

    /** Determines the initial step for heron approximation */
    inp_bit_cnt /= 2;
    xn = (u32)1 << inp_bit_cnt;

    /** Performs Heron (Newton) approximation */
    do
    {
        ref = xn;
        xn = (xn + (inp_loc / xn)) / 2;

        dif = ref - xn;
        if (dif < 0)
        {
            dif *= -1;
        }
    }
    while ((u32)dif > (u32)MTLI_SQRTU16_PRECISION);
#endif

    return (u16)xn;
}

/**
 * Determines the square root value of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, SI32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Determines the square root value of an input value. \n
 * Resolution of square root value is sqrt( resolution input value ).
 *
 * \requirements
 * \req{SwDD_SUPP, 1189}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_SqrtU32Inl(const u32 inp)
{
    u32 xn;

#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
    u32 ref = 0;
    /* ref represents a Floating-Point Single-Precision variable here */
    ref = asmUItF(inp);
    ref = asmFsqrt(ref);
    xn = asmFtUI(ref);
    if (xn == (U16_MAX + 1U))
    {
        xn = U16_MAX;
    }

#elif (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
    xn = MTLI_SqrtU32F32Inl(inp);
    if (xn == (U16_MAX + 1U))
    {
        xn = U16_MAX;
    }
#else
    u32 ref = 0;

    si32 dif = 0;
    u16 inp_bit_cnt;

    xn = 1;

    inp_bit_cnt = MTLI_SizeU32Inl(inp);

    /** Determines the initial step for heron approximation */
    inp_bit_cnt /= 2;
    xn = (u32)1 << inp_bit_cnt;

    /** Performs Heron (Newton) approximation */
    do
    {
        ref = xn;
        xn = (xn + (inp / xn)) / 2;

        dif = (si32)ref - (si32)xn;
        if (dif < 0)
        {
            dif *= -1;
        }
    }
    while ((u32)dif > (u32)MTLI_SQRTU32_PRECISION);
#endif

    return (u16)xn;
}

/**
 * Determines the integer square root of an input value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, U64_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Determines the integer square root of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1189}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_SqrtU64Inl(const u64 inp)
{
    u64 rem = 0;
    u64 xn = 0;
    u32 i;
    u32 digit_shift = MTLI_INL_BIT_SIZE_U64 - 2;
    u64 input = inp;
    for(i = 0; i < MTLI_INL_BIT_SIZE_U32; i++)
    {
        xn <<= 1;
        rem = (rem << 2) + (input >> digit_shift);
        input <<= 2;
        if(xn < rem)
        {
            rem -= (xn + 1);
            xn += 2;
        }
    }
    return (u32)(xn >> 1);
}

/*############################################################################*/
/*                 To be inlined functions from mtlitrig.c                    */
/*############################################################################*/

/**
 * Negates an input angle in u16.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Result angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 *
 * \details
 * Negates an input angle in u16. \n
 * The angle being expressed in u16, the function returns its conjugate angle.
 *
 * \requirements
 * \req{SwDD_SUPP, 1195}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_NegateAngU16Inl( const u16 inp )
{
    u16 result;

    /** (U16_MAX + 1) represents a complete circle */
    result = ((u16)U16_MAX - inp) + 1U;

    return result;
}

/**
 * Determines the sine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the sine value of an input angle value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_SinInl(const u16 inp)
{
#ifndef USE_FAST_ONLY
    si16 result;
    /** Working angle in first quadrant */
    u16  phi;
    /** Sign of the angle, initialized to positive */
    si16 sign = 1;

    phi = inp;

    /** Separates sign and angle value mod. PI */
    if (inp >= MTLI_180DEG_U16F)
    {
        /** Input angle is superior or equal to 180 deg */
        sign = -1;
        phi  = phi & MTLI_INL_Q2_MAX_ANG_U16F;
    }

    if (phi == MTLI_90DEG_U16F)
    {
        /** Input angle = 90 deg */
        result = (si16)MTLI_RES_SINCOS;
    }
    else
    {
        if (phi > MTLI_90DEG_U16F) /* mirroring of input quadrant */
        {
            /** Input angle in 2nd quadrant : same sinus as 1st quadrant */
            phi = MTLI_180DEG_U16F - phi;
        }

        result = MTLI_INL_GetSinFirstQuadrant(phi);
    }

    result *= sign;

    return result;
#else
    return MTLI_SinFastInl(inp);
#endif /*USE_FAST_ONLY*/
}

/**
 * Determines the sine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the sine value of an input angle value (no interpolation).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_SinFastInl(const u16 inp)
{
    si16 result;
    /** Working angle in first quadrant */
    u16  phi;

    phi = inp & MTLI_INL_Q2_MAX_ANG_U16F;
    if (phi > MTLI_90DEG_U16F) /* mirroring of input quadrant */
    {
        /** Input angle in 2nd quadrant : same sinus as 1st quadrant */
        phi = MTLI_180DEG_U16F - phi;
    }
    /*Clear of low bits.. not used*/
    /**
     * The macro MTLI_INL_SIN_STEP_MINUS_ONE_NEG is defined as "0xFFFFFF80U"
     * and casted to u16. Hence the data loss will occur while typecasting.
     * To cast it to u16 type is should be masked with the following mask "0xFFFF".
     */
    phi &= (u16)(0xFFFF & (MTLI_INL_SIN_STEP_MINUS_ONE_NEG));
    switch(phi)
    {
    case 0:
        result = 0;
        break;
    case MTLI_90DEG_U16F:
        result = MTLI_RES_SINCOS;
        break;
    default:
        result = MTLI_inl_sin_step_table[(phi >> MTLI_INL_SIN_STEP_SH)];
        break;
    }
    if (inp >= MTLI_180DEG_U16F)
    {
        result *= (-1);
    }
    return result;
}

/**
 * Determines the cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input angle value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_CosInl(const u16 inp)
{
#ifndef USE_FAST_ONLY
    si16 result;
    /** Working angle in 1st quadrant */
    u16  phi;
    /** Sign of the angle, initialized to positive */
    si16 sign = 1;

    phi = inp;

        /** Separates sign and angle value mod. PI */
    if (inp >= MTLI_180DEG_U16F)
    {
        /** Input angle is superior or equal to 180 deg */
        sign = -1;
        phi = phi & MTLI_INL_Q2_MAX_ANG_U16F;
    }

    if (phi == MTLI_90DEG_U16F)
    {
        /** Input angle = 90 deg */
        result = 0;
    }
    else if (phi == 0)
    {
        /** Input angle = 0 deg */
        result = MTLI_RES_SINCOS;
    }
    else
    {
        if (phi > MTLI_90DEG_U16F) /* mirroring of input quadrant */
        {
            /** Input angle in 2nd quadrant : cos(phi) = -sin(phi - PI/2) */
            phi = phi - MTLI_90DEG_U16F;
            sign *= -1;
        }
        else
        {
            /** Input angle in 1st quadrant : cos(phi) = sin(PI/2 - phi) */
            phi = MTLI_90DEG_U16F - phi;
        }

        result = MTLI_INL_GetSinFirstQuadrant(phi);
    }

    result *= sign;

    return result;
#else
    return MTLI_CosFastInl(inp);
#endif /*USE_FAST_ONLY*/
}

/**
 * Determines the cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input angle value (no interpolation).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_CosFastInl(const u16 inp)
{
    return MTLI_SinFastInl(MTLI_90DEG_U16F + inp);
}

/**
 * Determines the sine  and Cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosInl(const u16 inp, si16 *out_sin, si16 *out_cos)
{
    /** Working angle in first quadrant */
    u16 phi = inp & MTLI_INL_Q2_MAX_ANG_U16F;

    /** Sign of the angle, initialized to positive */
    si16 sign_cos = 1;

    /** Separates sign and angle value mod. PI */
    switch (phi)
    {
        case 0:
            /** Input angle = 0 */
            *out_cos = MTLI_RES_SINCOS;
            *out_sin = 0;
        break;
        case MTLI_90DEG_U16F:
            /** Input angle = 90 deg */
            *out_sin = MTLI_RES_SINCOS;
            *out_cos = 0;
        break;
        default:
            if (phi > MTLI_90DEG_U16F) /* mirroring of input quadrant */
            {
                /** Input angle in 2nd quadrant : same sinus as 1st quadrant */
                phi = MTLI_180DEG_U16F - phi;
                sign_cos *= (-1);
            }

            MTLI_INL_GetSinCosFirstQuadrant(phi, out_sin, out_cos);
        break;
    }

    if (inp >= MTLI_180DEG_U16F)
    {
        *out_sin *= (-1);
        *out_cos *= (-1);
    }

    *out_cos = (*out_cos) * sign_cos;
}

/**
 * Determines the sine  and Cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value (no interpolation).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosFastInl(const u16 inp, si16 *out_sin, si16 *out_cos)
{
    u16 result_sin;
    u16 result_cos;
    /** Working angle in first quadrant */
    u16  phi;
    /** Sign of the angle, initialized to positive */
    si16 sign_sin = 1;
    si16 sign_cos = 1;
    u8 idx;

    phi = inp;

    /** Separates sign and angle value mod. PI */
    if (inp >= MTLI_180DEG_U16F)
    {
        /** Input angle is superior or equal to 180 deg */
        sign_sin = -1;
        sign_cos = -1;
        phi  = phi & MTLI_INL_Q2_MAX_ANG_U16F;
    }
    /*Clear of low bits.. not used*/
    /**
     * The macro MTLI_INL_SIN_STEP_MINUS_ONE_NEG is defined as "0xFFFFFF80U"
     * and casted to u16. Hence the data loss will occur while typecasting.
     * To cast it to u16 type is should be masked with the following mask "0xFFFF".
     */
    phi &= (u16)(0xFFFF & (MTLI_INL_SIN_STEP_MINUS_ONE_NEG));
    if(0 == phi)
    {
        /** Input angle = 90 deg */
        result_cos = MTLI_RES_SINCOS;
        result_sin = 0;
    }
    else if (phi == MTLI_90DEG_U16F)
    {
        /** Input angle = 90 deg */
        result_sin = MTLI_RES_SINCOS;
        result_cos = 0;
    }
    else
    {
        if (phi > MTLI_90DEG_U16F) /* mirroring of input quadrant */
        {
            /** Input angle in 2nd quadrant : same sinus as 1st quadrant */
            phi = MTLI_180DEG_U16F - phi;
            sign_cos *= -1;
        }
        idx = (phi >> MTLI_INL_SIN_STEP_SH);
        result_sin = MTLI_inl_sin_step_table[idx];
        result_cos = MTLI_inl_sin_step_table[MTLI_INL_SIN_STEP - idx];
    }

    *out_sin = result_sin * sign_sin;
    *out_cos = result_cos * sign_cos;
}

/**
 * Determines the sine and cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_tan  output tangent, Unit: N/A, Resolution: 2^(-MTLI_SH_TAN), Range: [SI16_MIN, SI16_MAX] / MTLI_RES_TAN
 * \return         nothing
 *
 * \details
 * Determines the sine, cosine and tangent values of an input angle value. \n
 * Saturated operation : \n
 * tan(Pi/2) = MTLI_Tan(16384) = 32767 \n
 * tan(-Pi/2) = MTLI_Tan(49152) = -32768
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosTanInl(const u16 inp, si16 *p_out_sin, si16 *p_out_cos, si16 *p_out_tan)
{
    MTLI_SinCosInl(inp, p_out_sin, p_out_cos);

    *p_out_tan = MTLI_MulDivSatSi16Inl(*p_out_sin, MTLI_RES_TAN, *p_out_cos);
}

/**
 * Determines the tangent value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Tangent value, Unit: N/A, Resolution: 2^(-MTLI_SH_TAN), Range: [SI16_MIN, SI16_MAX] / MTLI_RES_TAN
 *
 * \details
 * Determines the tangent value of an input angle value. \n
 * Saturated operation : \n
 * tan(Pi/2) = MTLI_Tan(16384) = 32767 \n
 * tan(-Pi/2) = MTLI_Tan(49152) = -32768
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_TanInl(const u16 inp)
{
#ifndef USE_FAST_ONLY
    si16 sin_inp, cos_inp;
    si16 result;

    MTLI_SinCosInl(inp, &sin_inp, &cos_inp);

    result = MTLI_MulDivSatSi16Inl(sin_inp, MTLI_RES_TAN, cos_inp);

    return result;
#else
    return MTLI_TanFastInl(inp);
#endif /*USE_FAST_ONLY*/
}

/**
 * Determines the tangent value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Tangent value, Unit: N/A, Resolution: 2^(-MTLI_RES_TAN_14)
 *                 Range: [SI16_MIN, SI16_MAX] / MTLI_RES_TAN_14
 *
 * \details
 * Determines the tangent value of an input angle value. \n
 * Saturated operation : \n
 * tan(Pi/2) = MTLI_Tan14(16384) = 32767 \n
 * tan(-Pi/2) = MTLI_Tan14(49152) = -32768
 *
 * #######CAUTION OUT SATURATES FOR INPUT ANGLE 63-117 AND 243-297###################
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1191}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_Tan14Inl(const u16 inp)
{
    si16 sin_inp, cos_inp;
    si16 result;

    MTLI_SinCosInl(inp, &sin_inp, &cos_inp);

    result = MTLI_MulDivSatSi16Inl(sin_inp, MTLI_RES_TAN_14, cos_inp);

    return result;
}


/**
 * Determines the tangent value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Tangent value, Unit: N/A, Resolution: 2^(-MTLI_SH_TAN), Range: [SI16_MIN, SI16_MAX] / MTLI_RES_TAN
 *
 * \details
 * Determines the tangent value of an input angle value. \n
 * Saturated operation : \n
 * tan(Pi/2) = MTLI_Tan(16384) = 32767 \n
 * tan(-Pi/2) = MTLI_Tan(49152) = -32768
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_TanFastInl(const u16 inp)
{
    si16 sin_inp, cos_inp;
    si16 result;

    sin_inp = MTLI_SinFastInl(inp);
    cos_inp = MTLI_CosFastInl(inp);

    result = MTLI_MulDivSatSi16Inl(sin_inp, MTLI_RES_TAN, cos_inp);

    return result;
}

/**
 * Determines the arc cosine value of an input cosine value.
 *
 * \param[in]      inp  Input cosine value, Unit: N/A, Resolution: 2^(-14), Range: [-1, 1]
 * \return         Result angle, Unit: deg, Resolution: 360/65536, Range: [0, 180]
 *
 * \details
 * Determines the arc cosine value of an input cosine value. \n
 * If result angle < PI, result rounded to inferior value. \n
 * Else, result rounded to superior value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_AcosInl( const si16 inp )
{
    u16 result;

    result = MTLI_Asin(inp);

    if (result <= MTLI_90DEG_U16F)
    {
        result = MTLI_90DEG_U16F - result;
    }
    else
    {
        result = MTLI_90DEG_U16F + MTLI_NegateAngU16Inl(result);
    }
    return result;
}

/**
 * Converts an input angle in u16 to an angle in si16.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Result angle, Unit: deg, Resolution: 360/65536, Range: [-180, 180[
 *
 * \details
 * Converts an input angle in u16 to an angle in si16.
 *
 * \requirements
 * \req{SwDD_SUPP, 1194}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_ConvAngU16ToSi16Inl( const u16 inp )
{
    si16 sign_ang;

    if (inp < MTLI_INL_U16_MID)
    {
        sign_ang = (si16)inp;
    }
    else if (inp == MTLI_INL_U16_MID)
    {
        sign_ang = SI16_MIN;
    }
    else
    {
        sign_ang = (si16)(((u16)U16_MAX - inp) + 1);
        sign_ang = -sign_ang;
    }
    return sign_ang;
}

/**
 * Converts an input angle in si16 to an angle in u16.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [-180, 180[
 * \return         Result angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 *
 * \details
 * Converts an input angle in u16 to an angle in si16.
 *
 * \requirements
 * \req{SwDD_SUPP, 1194}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvAngSi16ToU16Inl( const si16 inp )
{
    u16 unsign_ang;

    if (inp >= 0)
    {
        unsign_ang = (u16)inp;
    }
    else if (inp == SI16_MIN)
    {
        unsign_ang = MTLI_INL_U16_MID;
    }
    else
    {
        unsign_ang = (u16)(-inp);
        unsign_ang = (((u16)U16_MAX - unsign_ang) + 1);
    }
    return unsign_ang;
}

/**
 * Determines the angle bisector of two input u16 angles.
 *
 * \param[in]      inp_a  First angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \param[in]      inp_b  Second angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Result angle bisector, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 *
 * \details
 * Determines the angle bisector of two input u16 angles.
 *
 * \requirements
 * \req{SwDD_SUPP, 1196}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_AngleBisectorU16Inl(const u16 inp_a, const u16 inp_b)
{
    u16 smaller_angle;
    u16 larger_angle;
    u16 abs_angle_diff;
    u16 res;

    if (inp_a <= inp_b)
    {
        smaller_angle = inp_a;
        larger_angle = inp_b;
    }
    else
    {
        smaller_angle = inp_b;
        larger_angle = inp_a;
    }

    abs_angle_diff = larger_angle - smaller_angle;

    if (abs_angle_diff <= MTLI_180DEG_U16F)
    {
        res = smaller_angle + (abs_angle_diff / 2);
    }
    else
    {
        abs_angle_diff = (u16)(U16_MAX - abs_angle_diff + 1U);
        res = larger_angle + (abs_angle_diff / 2);
    }
    return res;
}

/**
 * Determines mean of 2 angles taking into consideration the direction
 *
 * \param[out]     out_mean_u16f  The mean of the 2 angles, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[in]      inp_ang1_u16f  First angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \param[in]      inp_ang2_u16f  Second angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         FALSE if the difference between the angle is 180deg
 *
 * \details
 * Determines the mean of 2 input angles; if the difference of the 2 angles is 180
 * then FALSE is returned since the direction can be assumed either way
 *
 * \requirements
 * \req{SwDD_SUPP, 1208}
 * \req{SwDD_SUPP, 1209}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MeanDirectionInl(u16 *out_mean_u16f, const u16 inp_ang1_u16f, const u16 inp_ang2_u16f)
{
    u16 delta_u16f;
    u16 out_mean;

    if ((inp_ang1_u16f > inp_ang2_u16f))
    {
        delta_u16f = inp_ang1_u16f - inp_ang2_u16f;
        out_mean = inp_ang2_u16f;
    }
    else
    {
        delta_u16f = inp_ang2_u16f - inp_ang1_u16f;
        out_mean = inp_ang1_u16f;
    }
    out_mean += (delta_u16f>>1);

    if (delta_u16f>MTLI_180DEG_U16F)
    {
        /* CAREFUL Rolls over if
         * (*out_mean_u16f + MTLI_180DEG_U16F)<=(MTLI_180DEG_U16F*2))
         */
        out_mean += MTLI_180DEG_U16F;
    }
    *out_mean_u16f = out_mean;
    return ((delta_u16f== MTLI_180DEG_U16F) ? FALSE: TRUE);
}

/**
 * MTLI_MinMaxArrayU16Inl
 *
 * \param[in]      inp_array Pointer to u16 array
 * \param[in]      num_elem  Number of array elements in the given array. Range: [2, U16_MAX]
 * \param[out]     p_min  pointer to the minimal value that was calculated in the given
 *                 inp_array. Range: [U16_MIN, U16_MAX]
 * \param[out]     p_max  pointer to the maximal value that was calculated in the given
 *                 inp_array. Range: [U16_MIN, U16_MAX]
 * \return         nothing
 *
 * \details
 * Determines the minimal and maximal values of an U16 input array
 *
 * \requirements
 * \req{SwDD_SUPP, 1206}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_MinMaxArrayU16Inl(const u16 inp_array[], const u16 num_elem, u16 *p_min, u16 *p_max)
{
    u16 i, min_idx, max_idx;
    /*If number of elements is odd mark min and max to be the first element
     * else assign min and max based on the first 2 elements*/
    if (1 == (num_elem & 1))
    {
        *p_min = inp_array[0];
        *p_max = inp_array[0];
        i=1;
    }
    else
    {
        if (inp_array[0]<=inp_array[1])
        {
            *p_min = inp_array[0];
            *p_max = inp_array[1];
        }
        else
        {
            *p_min = inp_array[1];
            *p_max = inp_array[0];
        }
        i=2;
    }
    for(;i<num_elem; i+=2)
    {
        if (inp_array[i]<= inp_array[i+1])
        {
            min_idx=i;
            max_idx=i+1;
        }
        else
        {
            min_idx= i+1;
            max_idx = i;
        }

        if (inp_array[min_idx]< *p_min)
        {
            *p_min = inp_array[min_idx];
        }
        if (inp_array[max_idx]> *p_max)
        {
            *p_max = inp_array[max_idx];
        }
    }
}

/**
 * MTLI_MinMaxArrayU32Inl
 *
 * \param[in]      inp_array Pointer to u32 array
 * \param[in]      num_elem  Number of array elements in the given array. Range: [2, U16_MAX]
 * \param[out]     p_min  pointer to the minimal value that was calculated in the given
 *                 inp_array. Range: [U32_MIN, U32_MAX]
 * \param[out]     p_max  pointer to the maximal value that was calculated in the given
 *                 inp_array. Range: [U32_MIN, U32_MAX]
 * \return         nothing
 *
 * \details
 * Determines the minimal and maximal values of an U32 input array
 *
 * \requirements
 * \req{SwDD_SUPP, 1206}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_MinMaxArrayU32Inl(const u32 inp_array[], const u16 num_elem, u32 *p_min, u32 *p_max)
{
    u16 i, min_idx, max_idx;
    /*If number of elements is odd mark min and max to be the first element
     * else assign min and max based on the first 2 elements*/
    if (1 == (num_elem & 1))
    {
        *p_min = inp_array[0];
        *p_max = inp_array[0];
        i=1;
    }
    else
    {
        if (inp_array[0]<=inp_array[1])
        {
            *p_min = inp_array[0];
            *p_max = inp_array[1];
        }
        else
        {
            *p_min = inp_array[1];
            *p_max = inp_array[0];
        }
        i=2;
    }
    for(;i<num_elem; i+=2)
    {
        if (inp_array[i]<= inp_array[i+1])
        {
            min_idx=i;
            max_idx=i+1;
        }
        else
        {
            min_idx= i+1;
            max_idx = i;
        }

        if (inp_array[min_idx]< *p_min)
        {
            *p_min = inp_array[min_idx];
        }
        if (inp_array[max_idx]> *p_max)
        {
            *p_max = inp_array[max_idx];
        }
    }
}

/**
 * MTLI_MinMaxArraySi16Inl
 *
 * \param[in]      inp_array Pointer to si16 array
 * \param[in]      num_elem  Number of array elements in the given array. Range: [2, U16_MAX]
 * \param[out]     p_min  pointer to the minimal value that was calculated in the given
 *                 inp_array. Range: [SI16_MIN, SI16_MAX]
 * \param[out]     p_max  pointer to the maximal value that was calculated in the given
 *                 inp_array. Range: [SI16_MIN, SI16_MAX]
 * \return         nothing
 *
 * \details
 * Determines the minimal and maximal values of an si16 input array
 *
 * \requirements
 * \req{SwDD_SUPP, 1206}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_MinMaxArraySi16Inl(const si16 inp_array[], const u16 num_elem, si16 *p_min, si16 *p_max)
{
    u16 i, min_idx, max_idx;
    /*If number of elements is odd mark min and max to be the first element
     * else assign min and max based on the first 2 elements*/
    if (1 == (num_elem & 1))
    {
        *p_min = inp_array[0];
        *p_max = inp_array[0];
        i=1;
    }
    else
    {
        if (inp_array[0]<=inp_array[1])
        {
            *p_min = inp_array[0];
            *p_max = inp_array[1];
        }
        else
        {
            *p_min = inp_array[1];
            *p_max = inp_array[0];
        }
        i=2;
    }
    for(;i<num_elem; i+=2)
    {
        if (inp_array[i]<= inp_array[i+1])
        {
            min_idx=i;
            max_idx=i+1;
        }
        else
        {
            min_idx= i+1;
            max_idx = i;
        }

        if (inp_array[min_idx]< *p_min)
        {
            *p_min = inp_array[min_idx];
        }
        if (inp_array[max_idx]> *p_max)
        {
            *p_max = inp_array[max_idx];
        }
    }
}

/**
 * MTLI_MinMaxArraySi32Inl
 *
 * \param[in]      inp_array Pointer to si32 array
 * \param[in]      num_elem  Number of array elements in the given array. Range: [2, U16_MAX]
 * \param[out]     p_min  pointer to the minimal value that was calculated in the given
 *                 inp_array. Range: [SI32_MIN, SI32_MAX]
 * \param[out]     p_max  pointer to the maximal value that was calculated in the given
 *                 inp_array. Range: [SI32_MIN, SI32_MAX]
 * \return         nothing
 *
 * \details
 * Determines the minimal and maximal values of an si32 input array
 *
 * \requirements
 * \req{SwDD_SUPP, 1206}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_MinMaxArraySi32Inl(const si32 inp_array[], const u16 num_elem, si32 *p_min, si32 *p_max)
{
    u16 i, min_idx, max_idx;
    /*If number of elements is odd mark min and max to be the first element
     * else assign min and max based on the first 2 elements*/
    if (1 == (num_elem & 1))
    {
        *p_min = inp_array[0];
        *p_max = inp_array[0];
        i=1;
    }
    else
    {
        if (inp_array[0]<=inp_array[1])
        {
            *p_min = inp_array[0];
            *p_max = inp_array[1];
        }
        else
        {
            *p_min = inp_array[1];
            *p_max = inp_array[0];
        }
        i=2;
    }
    for(;i<num_elem; i+=2)
    {
        if (inp_array[i]<= inp_array[i+1])
        {
            min_idx=i;
            max_idx=i+1;
        }
        else
        {
            min_idx= i+1;
            max_idx = i;
        }

        if (inp_array[min_idx]< *p_min)
        {
            *p_min = inp_array[min_idx];
        }
        if (inp_array[max_idx]> *p_max)
        {
            *p_max = inp_array[max_idx];
        }
    }
}

/**
 * Get minimal delta angle
 *
 * \param[in]      angle1 First angle in degree/u16f
 * \param[in]      angle2 Second angle in degree/u16f
 * \return         Minimal delta angle Unit: deg Resolution: 360/65536 Range: [0, 360[
 *
 * \details
 * Returns the minimum delta angle between both input angles in u16
 *
 * \requirements
 * \req{SwDD_SUPP, 1207}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_GetMinDeltaAngleU16Inl(const u16 angle1, const u16 angle2)
{
    u16 abs_difference;

    if (angle1 >= angle2)
    {
        abs_difference = angle1 - angle2;
    }
    else
    {
        abs_difference = angle2 - angle1;
    }
    if (abs_difference > MTLI_180DEG_U16F)
    {
        /*Need to add 1 since 360deg is (U16_MAX+1)*/
        abs_difference = (u16)(U16_MAX - abs_difference + 1U);
    }
    return abs_difference;
}

/**
 * MTLI_MinDeltaU32Inl
 *
 * \param[in]   number1 - Range: [0, 2^32-1]
 * \param[in]   number2 - Range: [0, 2^32-1]
 * \return      minimal absolute difference (32bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers. \n
 * The integer wraparound is possible, returning shorter value \n
 * number1=U32_MAX  number2=1       --> res=2 \n
 * number1=3        number2=1       --> res=2 \n
 * number1=1        number2=U32_MAX --> res=2 \n
 * number1=1        number2=3       --> res=2
 *
 * \requirements
 * \req{SwDD_SUPP, 1180}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_MinDeltaU32Inl(const u32 number1, const u32 number2)
{
    u32 res = number2 - number1;
    if (res > (U32_MAX / 2))
    {
        res = ((U32_MAX - res) + 1U);
    }
    return res;
}

/**
 * MTLI_MinDeltaU24Inl
 *
 * \param[in]   number1 - Range: [0, 2^24-1]
 * \param[in]   number2 - Range: [0, 2^24-1]
 * \return      minimal absolute difference (24bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers. \n
 * The integer wraparound is possible, returning shorter value \n
 * number1=U24_MAX  number2=1       --> res=2 \n
 * number1=3        number2=1       --> res=2 \n
 * number1=1        number2=U24_MAX --> res=2 \n
 * number1=1        number2=3       --> res=2
 *
 * \requirements
 * \req{SwDD_SUPP, 1180}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_MinDeltaU24Inl(const u32 number1, const u32 number2)
{
    u32 res = (number2 - number1) & MTLI_U24_MAX;
    if (res > (MTLI_U24_MAX / 2))
    {
        res = ((MTLI_U24_MAX - res) + 1U);
    }
    return res;
}

/**
 * MTLI_MinDeltaU16Inl
 *
 * \param[in]   number1 - Range: [0, 2^16-1]
 * \param[in]   number2 - Range: [0, 2^16-1]
 * \return      minimal absolute difference (16bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers. \n
 * The integer wraparound is possible, returning shorter value \n
 * number1=U16_MAX  number2=1       --> res=2 \n
 * number1=3        number2=1       --> res=2 \n
 * number1=1        number2=U16_MAX --> res=2 \n
 * number1=1        number2=3       --> res=2
 *
 * \requirements
 * \req{SwDD_SUPP, 1180}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_MinDeltaU16Inl(const u16 number1, const u16 number2)
{
    u16 res = number2 - number1;
    if (res > ((u16)U16_MAX / 2U))
    {
        res = (((u16)U16_MAX - res) + 1U);
    }
    return res;
}

/**
 * MTLI_MinDeltaU8Inl
 *
 * \param[in]   number1 - Range: [0, 2^8-1]
 * \param[in]   number2 - Range: [0, 2^8-1]
 * \return      minimal absolute difference (8bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers. \n
 * The integer wraparound is possible, returning shorter value \n
 * number1=U8_MAX   number2=1       --> res=2 \n
 * number1=3        number2=1       --> res=2 \n
 * number1=1        number2=U8_MAX  --> res=2 \n
 * number1=1        number2=3       --> res=2
 *
 * \requirements
 * \req{SwDD_SUPP, 1180}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_MinDeltaU8Inl(const u8 number1, const u8 number2)
{
    u8 res = number2 - number1;
    if (res > (u8)(U8_MAX / 2U))
    {
        res = (u8)(U8_MAX - res + 1U);
    }
    return res;
}

/**
 * MTLI_MinSignedDeltaU32Inl
 *
 * \param[in]   number1 - Range: [0, 2^32-1]
 * \param[in]   number2 - Range: [0, 2^32-1]
 * \return      minimal difference (32bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers \n
 * In addition to MTLI_MinDeltaU32Inl result, sign is provided. \n
 * Sign indicates the way from number1 to number2 which was used. \n
 * If the way was in accending direction -- sign is positive,
 * otherwise sign is negative \n
 * in1=U32_MAX, in2=1 --> res=2  (direction from U32_MAX to 1 is acending) \n
 * in1=3, in2=1 --> res=-2 (direction from 3 to 1 is descending) \n
 * in1=1, in2=U32_MAX --> res=-2 (direction from 1 to U32_MAX is descending) \n
 * in1=1, in2=3 --> res=2 (direction from 1 to 3 is descending)
 *
 * \requirements
 * \req{SwDD_SUPP, 1179}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MinSignedDeltaU32Inl(const u32 number1, const u32 number2)
{
    u32 abs_res = number2 - number1;
    si32 res;
    if (abs_res > (U32_MAX / 2))
    {
        si32 diff;
        (void) MTLI_CastU32ToSi32Inl(&diff, (u32)U32_MAX - abs_res);
        res = - diff - 1;
    }
    else
    {
        res = (si32)abs_res;
    }
    return res;
}

/**
 * MTLI_MinSignedDeltaU24Inl
 *
 * \param[in]   number1 - Range: [0, 2^24-1]
 * \param[in]   number2 - Range: [0, 2^24-1]
 * \return      minimal absolute difference (24 bit wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers \n
 * In addition to MTLI_MinDeltaU24Inl result, sign is provided. \n
 * Sign indicates the way from number1 to number2 which was used. \n
 * If the way was in accending direction -- sign is positive,
 * otherwise sign is negative \n
 * in1=U24_MAX, in2=1 --> res=2  (direction from U24_MAX to 1 is acending) \n
 * in1=3, in2=1 --> res=-2 (direction from 3 to 1 is descending) \n
 * in1=1, in2=U24_MAX --> res=-2 (direction from 1 to U24_MAX is descending) \n
 * in1=1, in2=3 --> res=2 (direction from 1 to 3 is descending)
 *
 * \requirements
 * \req{SwDD_SUPP, 1179}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_MinSignedDeltaU24Inl(const u32 number1, const u32 number2)
{
    u32 abs_res = (number2 - number1) & MTLI_U24_MAX;
    si32 res;
    if (abs_res > (MTLI_U24_MAX / 2))
    {
        si32 diff;
        (void) MTLI_CastU32ToSi32Inl(&diff, (u32)MTLI_U24_MAX - abs_res);
        res = - diff - 1;
    }
    else
    {
        res = (si32)abs_res;
    }
    return res;
}

/**
 * MTLI_MinSignedDeltaU16Inl
 *
 * \param[in]   number1 - Range: [0, 2^16-1]
 * \param[in]   number2 - Range: [0, 2^16-1]
 * \return      absolute difference (wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers \n
 * In addition to MTLI_MinDeltaU16Inl result, sign is provided. \n
 * Sign indicates the way from number1 to number2 which was used. \n
 * If the way was in accending direction -- sign is positive,
 * otherwise sign is negative \n
 * in1=U16_MAX, in2=1 --> res=2  (direction from U16_MAX to 1 is acending) \n
 * in1=3, in2=1 --> res=-2 (direction from 3 to 1 is descending) \n
 * in1=1, in2=U16_MAX --> res=-2 (direction from 1 to U16_MAX is descending) \n
 * in1=1, in2=3 --> res=2 (direction from 1 to 3 is descending)
 *
 * \requirements
 * \req{SwDD_SUPP, 1179}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_MinSignedDeltaU16Inl(const u16 number1, const u16 number2)
{
    u16 abs_res = number2 - number1;
    si16 res;
    if (abs_res > (u16)(U16_MAX / 2U))
    {
        si16 diff;
        (void) MTLI_CastU16ToSi16Inl(&diff, (u16)U16_MAX - abs_res);
        res = -diff - 1;
    }
    else
    {
        res = (si16)abs_res;
    }
    return res;
}

/**
 * MTLI_MinSignedDeltaU8Inl
 *
 * \param[in]   number1 - Range: [0, 2^8-1]
 * \param[in]   number2 - Range: [0, 2^8-1]
 * \return      absolute difference (wraparound handled correctly)
 * \error       None
 *
 * \details
 * Calculates the minimum difference between two numbers \n
 * In addition to MTLI_MinDeltaU16Inl result, sign is provided. \n
 * Sign indicates the way from number1 to number2 which was used. \n
 * If the way was in accending direction -- sign is positive,
 * otherwise sign is negative \n
 * in1=U8_MAX, in2=1 --> res=2  (direction from U8_MAX to 1 is acending) \n
 * in1=3, in2=1 --> res=-2 (direction from 3 to 1 is descending) \n
 * in1=1, in2=U8_MAX --> res=-2 (direction from 1 to U8_MAX is descending) \n
 * in1=1, in2=3 --> res=2 (direction from 1 to 3 is descending)
 *
 * \requirements
 * \req{SwDD_SUPP, 1179}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_MinSignedDeltaU8Inl(const u8 number1, const u8 number2)
{
    u8 abs_res = number2 - number1;
    si8 res;
    if (abs_res > (U8_MAX / 2U))
    {
        si8 diff;
        (void) MTLI_CastU8ToSi8Inl(&diff, (u8)U8_MAX - abs_res);
        res = -diff - 1;
    }
    else
    {
        res = (si8)abs_res;
    }
    return res;
}

/**
 * Casts u8 value to si8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU8ToSi8Inl(si8* p_res, const u8 inp)
{
    bool_T res;

    if (inp <= SI8_MAX)
    {
        *p_res = (si8)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u16 value to si16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si16. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU16ToSi16Inl(si16* p_res, const u16 inp)
{
    bool_T res;

    if (inp <= SI16_MAX)
    {
        *p_res = (si16)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI16_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u32 value to si32.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI32_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si32. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU32ToSi32Inl(si32* p_res, const u32 inp)
{
    bool_T res;

    if (inp <= SI32_MAX)
    {
        *p_res = (si32)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI32_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts si8 value to u8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u8. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi8ToU8Inl(u8* p_res, const si8 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u8)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si16 value to u16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u16. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi16ToU16Inl(u16* p_res, const si16 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u16)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si32 value to u32.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI32_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u32. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi32ToU32Inl(u32* p_res, const si32 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u32)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts u16 value to u8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU16ToU8Inl(u8* p_res, const u16 inp)
{
    bool_T res;

    if (inp <= U8_MAX)
    {
        *p_res = (u8)inp;
        res = TRUE;
    }
    else
    {
        *p_res = U8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u32 value to u8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU32ToU8Inl(u8* p_res, const u32 inp)
{
    bool_T res;

    if (inp <= U8_MAX)
    {
        *p_res = (u8)inp;
        res = TRUE;
    }
    else
    {
        *p_res = U8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u32 value to u16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u16. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU32ToU16Inl(u16* p_res, const u32 inp)
{
    bool_T res;

    if (inp <= (u16)U16_MAX)
    {
        *p_res = (u16)inp;
        res = TRUE;
    }
    else
    {
        *p_res = (u16)U16_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u16 value to si8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU16ToSi8Inl(si8* p_res, const u16 inp)
{
    bool_T res;

    if (inp <= SI8_MAX)
    {
        *p_res = (si8)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u32 value to si8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU32ToSi8Inl(si8* p_res, const u32 inp)
{
    bool_T res;

    if (inp <= SI8_MAX)
    {
        *p_res = (si8)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts u32 value to si16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si16. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastU32ToSi16Inl(si16* p_res, const u32 inp)
{
    bool_T res;

    if (inp <= SI16_MAX)
    {
        *p_res = (si16)inp;
        res = TRUE;
    }
    else
    {
        *p_res = SI16_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts si8 value to u16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u16. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi8ToU16Inl(u16* p_res, const si8 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u16)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si8 value to u32.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u32. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi8ToU32Inl(u32* p_res, const si8 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u32)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si16 value to u32.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, SI16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u32. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi16ToU32Inl(u32* p_res, const si16 inp)
{
    bool_T res;

    if (inp >= 0)
    {
        *p_res = (u32)inp;
        res = TRUE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si16 value to u8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi16ToU8Inl(u8* p_res, const si16 inp)
{
    bool_T res;

    if ((inp >= 0) && (inp <= (si16)U8_MAX))
    {
        *p_res = (u8)inp;
        res = TRUE;
    }
    else if (inp >= 0)
    {
        *p_res = U8_MAX;
        res = FALSE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si32 value to u8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi32ToU8Inl(u8* p_res, const si32 inp)
{
    bool_T res;

    if ((inp >= 0) && (inp <= (si32)U8_MAX))
    {
        *p_res = (u8)inp;
        res = TRUE;
    }
    else if (inp >= 0)
    {
        *p_res = U8_MAX;
        res = FALSE;
    }
    else
    {
        res = FALSE;
    }

    return res;
}

/**
 * Casts si32 value to u16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to u16. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * If the input value is negative then result is not modified and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi32ToU16Inl(u16* p_res, const si32 inp)
{
    bool_T res;

    if ((inp >= 0) && (inp <= (si32)U16_MAX))
    {
        *p_res = (u16)inp;
        res = TRUE;
    }
    else if (inp >= 0)
    {
        *p_res = U16_MAX;
        res = FALSE;
    }
    else
    {
        res = FALSE;
    }


    return res;
}

/**
 * Casts si16 value to si8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi16ToSi8Inl(si8* p_res, const si16 inp)
{
    bool_T res;

    if ((inp >= SI8_MIN) && (inp <= SI8_MAX))
    {
        *p_res = (si8)inp;
        res = TRUE;
    }
    else if (inp < SI8_MIN)
    {
        *p_res = SI8_MIN;
        res = FALSE;
    }
    else
    {
        *p_res = SI8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts si32 value to si8.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si8. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi32ToSi8Inl(si8* p_res, const si32 inp)
{
    bool_T res;

    if ((inp >= SI8_MIN) && (inp <= SI8_MAX))
    {
        *p_res = (si8)inp;
        res = TRUE;
    }
    else if (inp < SI8_MIN)
    {
        *p_res = SI8_MIN;
        res = FALSE;
    }
    else
    {
        *p_res = SI8_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Casts si32 value to si16.
 *
 * \param[out]     p_res Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in]      inp  Value to be casted, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag of overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Performs a cast of an input value to si16. \n
 * If the input value exceed limits then result is saturated and return value is FALSE. \n
 * Otherwise result is the same as the input and return value is TRUE
 *
 * \requirements
 * \req{SwDD_SUPP, 1231}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_CastSi32ToSi16Inl(si16* p_res, const si32 inp)
{
    bool_T res;

    if ((inp >= SI16_MIN) && (inp <= SI16_MAX))
    {
        *p_res = (si16)inp;
        res = TRUE;
    }
    else if (inp < SI16_MIN)
    {
        *p_res = SI16_MIN;
        res = FALSE;
    }
    else
    {
        *p_res = SI16_MAX;
        res = FALSE;
    }

    return res;
}

/**
 * Checks if a bool_T is valid.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1250}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckBoolInl(bool_T* p_result, const bool_T test_value)
{
    /* No NULL ptr check is needed */
    bool_T isBool = FALSE;
    if (test_value == TRUE)
    {
        isBool = TRUE;
    }
    if (test_value == FALSE)
    {
        isBool = TRUE;
    }
    if (!isBool)
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a si8 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckSi8Inl(bool_T* p_result, const si8 test_value, const si8 value_min,
                                         const si8 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a si16 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckSi16Inl(bool_T* p_result, const si16 test_value, const si16 value_min,
                                          const si16 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a si32 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckSi32Inl(bool_T* p_result, const si32 test_value, const si32 value_min,
                                          const si32 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a u8 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckU8Inl(bool_T* p_result, const u8 test_value, const u8 value_min, const u8 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a u16 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckU16Inl(bool_T* p_result, const u16 test_value, const u16 value_min,
                                         const u16 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Checks if a u32 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return void
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckU32Inl(bool_T* p_result, const u32 test_value, const u32 value_min,
                                         const u32 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}


/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLIINLE_H */
