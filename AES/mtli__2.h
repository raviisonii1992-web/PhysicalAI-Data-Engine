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

/** \file mtli.h
 * \ingroup mtli
 * \brief MTLI Declarations
 */

#ifndef I_MTLI_H
#define I_MTLI_H

#include "dstdbool.h"
#include "dstdint.h"
#include "mtli_types.h"

/******************************************************************************/
/*                 Sanity checks                                              */
/******************************************************************************/
#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON) && (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
#error "Can not use both math.h and Leopard-specific intrinsics simultaneously"
#endif

#if (A_DAS_MTLI_USE_REN_MATH_1 == F_DAS_ON) && (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_OFF)
#error "Can not use math optimizations for Renesas without math.h"
#endif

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
 * **************************************************************************************
 * Part 1 :
 * MTLI02Arithmetic: Mathematical unsaturated functionalities
 * **************************************************************************************
 */

 /**
 * Adds up input values sum_a and sum_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_AddSi16(si16 *p_res_sum, const si16 sum_a, const si16 sum_b);

INLINE static bool_T MTLI_AddSi16Inl(si16 *p_res_sum, const si16 sum_a, const si16 sum_b);

/**
 * Adds up input values sum_a and sum_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_AddSi32(si32 *p_res_sum, const si32 sum_a, const si32 sum_b);
INLINE static bool_T MTLI_AddSi32Inl(si32 *p_res_sum, const si32 sum_a, const si32 sum_b);

/**
 * Adds up input 64 bit values sum_a and sum_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_AddSi64(si64 *p_res_sum, const si64 sum_a, const si64 sum_b);
INLINE static bool_T MTLI_AddSi64Inl(si64 *p_res_sum, const si64 sum_a, const si64 sum_b);

/**
 * Subtracts input values inp_a and sub_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_SubSi16(si16 *p_res_sub, const si16 inp_a, const si16 sub_b);
INLINE static bool_T MTLI_SubSi16Inl(si16 *p_res_sub, const si16 inp_a, const si16 sub_b);

/**
 * Subtracts input values inp_a and sub_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_SubSi32(si32 *p_res_sub, const si32 inp_a, const si32 sub_b);
INLINE static bool_T MTLI_SubSi32Inl(si32 *p_res_sub, const si32 inp_a, const si32 sub_b);

/**
 * Multiplies input values fac_a and fac_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_MulSi16(si16 *p_res_mul, const si16 fac_a, const si16 fac_b);
INLINE static bool_T MTLI_MulSi16Inl(si16 *p_res_mul, const si16 fac_a, const si16 fac_b);

/**
 * Multiplies input values fac_a and fac_b and
 * returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_MulSi32(si32 *p_res_mul, const si32 fac_a, const si32 fac_b);
INLINE static bool_T MTLI_MulSi32Inl(si32 *p_res_mul, const si32 fac_a, const si32 fac_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded towards zero.
 */
bool_T MTLI_DivSi16(si16 *p_res_div, const si16 inp_a, const si16 div_b);
INLINE static bool_T MTLI_DivSi16Inl(si16 *p_res_div, const si16 inp_a, const si16 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
bool_T MTLI_DivRoundSi16(si16 *p_res_div, const si16 inp_a, const si16 div_b);
INLINE static bool_T MTLI_DivRoundSi16Inl(si16 *p_res_div, const si16 inp_a, const si16 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded towards zero.
 */
bool_T MTLI_DivU16(u16 *p_res_div, const u16 inp_a, const u16 div_b);
INLINE static bool_T MTLI_DivU16Inl(u16 *p_res_div, const u16 inp_a, const u16 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
bool_T MTLI_DivRoundU16(u16 *p_res_div, const u16 inp_a, const u16 div_b);
INLINE static bool_T MTLI_DivRoundU16Inl(u16 *p_res_div, const u16 inp_a, const u16 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded towards zero.
 */
bool_T MTLI_DivSi32(si32 *p_res_div, const si32 inp_a, const si32 div_b);
INLINE static bool_T MTLI_DivSi32Inl(si32 *p_res_div, const si32 inp_a, const si32 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
bool_T MTLI_DivRoundSi32(si32 *p_res_div, const si32 inp_a, const si32 div_b);
INLINE static bool_T MTLI_DivRoundSi32Inl(si32 *p_res_div, const si32 inp_a, const si32 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded towards zero.
 */
bool_T MTLI_DivU32(u32 *p_res_div, const u32 inp_a, const u32 div_b);
INLINE static bool_T MTLI_DivU32Inl(u32 *p_res_div, const u32 inp_a, const u32 div_b);

/**
 * Divides input values inp_a by div_b and
 * returns a flag set to FALSE in case of division by zero.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
bool_T MTLI_DivRoundU32(u32 *p_res_div, const u32 inp_a, const u32 div_b);
INLINE static bool_T MTLI_DivRoundU32Inl(u32 *p_res_div, const u32 inp_a, const u32 div_b);

/**
 * Performs an arithmetic shift right on an input value.
 * Result is rounded towards zero.
 */
si16 MTLI_AriShiftSi16( const si16 inp, const u8 shr_x );
INLINE static si16 MTLI_AriShiftSi16Inl( const si16 inp, const u8 shr_x );

/**
 * Performs an arithmetic shift right on an input value.
 * Result is rounded towards zero.
 */
si32 MTLI_AriShiftSi32( const si32 inp, const u8 shr_x );
INLINE static si32 MTLI_AriShiftSi32Inl( const si32 inp, const u8 shr_x );

/**
 * Performs an arithmetic shift right on an input 64-bit value.
 * Output value is input value divided by 2^shr_x rounded towards zero.
 */
si64 MTLI_AriShiftSi64(const si64 inp, const u8 shr_x);
INLINE static si64 MTLI_AriShiftSi64Inl(const si64 inp, const u8 shr_x);

/**
 * Performs an arithmetic shift left on an input value.
 * In case of overflow the output pointer is set to 0 and the function returns FALSE.
 */
bool_T MTLI_AriLeftShiftSi32(si32* p_result, const si32 inp, const u8 shl_x);
INLINE static bool_T MTLI_AriLeftShiftSi32Inl(si32* p_result, const si32 inp, const u8 shl_x);


/**
 * Multiplies input values fac_a and fac_b and divides the product by div_c.
 * The function returns a flag set to FALSE in case of overflow or division by zero.
 */
bool_T MTLI_MulDivSi16(si16 *p_res_div, const si16 fac_a, const si16 fac_b, const si16 div_c);
INLINE static bool_T MTLI_MulDivSi16Inl(si16 *p_res_div, const si16 fac_a, const si16 fac_b, const si16 div_c);

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * The function returns a flag set to FALSE in case of overflow or division by zero.
 */
bool_T MTLI_MulDivU16(u16 *p_res_div, const u16 fac_a, const u16 fac_b, const u16 div_c);
INLINE static bool_T MTLI_MulDivU16Inl(u16 *p_res_div, const u16 fac_a, const u16 fac_b, const u16 div_c);

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * The function returns a flag set to FALSE in case of overflow or division by zero.
 */
bool_T MTLI_MulDivSi32(si32 *p_res_div, const si32 fac_a, const si32 fac_b, const si32 div_c);

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * The function returns a flag set to FALSE in case of overflow or division by zero.
 */
bool_T MTLI_MulDivU32(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c);
INLINE static bool_T MTLI_MulDivU32Inl(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c);

/**
 * Multiplies input values fac_a and fac_b and shifts right the product.
 * The function returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_MulShiftSi16(si16 *p_res_shift, const si16 fac_a, const si16 fac_b, const u8 shr_x);
INLINE static bool_T MTLI_MulShiftSi16Inl(si16 *p_res_shift, const si16 fac_a, const si16 fac_b, const u8 shr_x);

/**
 * Multiplies input values div_a and div_b and shifts right the product.
 * The function returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_MulShiftSi32(si32 *p_res_shift, const si32 fac_a, const si32 fac_b, const u8 shr_x);

/**
 * Multiplies input values fac_a and fac_b and shifts the product right.
 * The function returns a flag set to FALSE in case of overflow.
 */
bool_T MTLI_MulShiftU32(u32 *p_res_shift, const u32 fac_a, const u32 fac_b, const u8 shr_x);
INLINE static bool_T MTLI_MulShiftU32Inl(u32 *p_res_shift, const u32 fac_a, const u32 fac_b, const u8 shr_x);

/**
 * Executes the dot product of two vectors represented by their X and Y components.
 * Warning: the function returns an overflow if all 4 inputs are equal to SI16_MIN.
 */
si32 MTLI_DotProdSi32(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2);
INLINE static si32 MTLI_DotProdSi32Inl(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2);

/**
 * Executes the dot product of two vectors represented by their X and Y components.
 * Warning: the function returns an overflow if all 4 inputs are equal to SI32_MIN.
 */
si64 MTLI_DotProdSi64(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2);
INLINE static si64 MTLI_DotProdSi64Inl(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2);

/**
* Executes the cross product of two vectors represented by their X and Y components.
*/
si32 MTLI_CrossProdSi32(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2);
INLINE static si32 MTLI_CrossProdSi32Inl(const si16 x_1, const si16 y_1, const si16 x_2, const si16 y_2);

/**
* Executes the cross product of two vectors represented by their X and Y components.
*/
si64 MTLI_CrossProdSi64(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2);
INLINE static si64 MTLI_CrossProdSi64Inl(const si32 x_1, const si32 y_1, const si32 x_2, const si32 y_2);

/**
 * Determines the square root value of an input value.
 * Resolution of square root value is sqrt( resolution input value * 2^(-16) ).
 * Example : resol. inp = 2^(-10) -> resol. sqrt value = 2^(-13).
 */
u16 MTLI_SqrtU16( const u16 inp );
INLINE static u16 MTLI_SqrtU16Inl( const u16 inp );

/**
 * Determines the square root value of an input value.
 * Range input value : 0 <= inp <= U32_MAX/2.
 * Resolution of square root value is sqrt( resolution input value ).
 */
u16 MTLI_SqrtU32( const u32 inp );
INLINE static u16 MTLI_SqrtU32Inl( const u32 inp );

/**
 * Determines the square root value of an input value.
 * Range input value : 0 <= inp <= U64_MAX.
 * Resolution of square root value is sqrt( resolution input value ).
 */
u32 MTLI_SqrtU64( const u64 inp );
INLINE static u32 MTLI_SqrtU64Inl( const u64 inp );
/**
 * **************************************************************************************
 * Part 2 :
 * MTLI02SaturatedArithmetic: Mathematical saturated functionalities
 * **************************************************************************************
 */

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to si8 limits in case of overflow :
 * [-128..127]
 */
si8 MTLI_AddSatSi8( const si8 sum_a, const si8 sum_b );
INLINE static si8 MTLI_AddSatSi8Inl( const si8 sum_a, const si8 sum_b );

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to u8 limits in case of overflow :
 * [0..255]
 */
u8 MTLI_AddSatU8( const u8 sum_a, const u8 sum_b );
INLINE static u8 MTLI_AddSatU8Inl( const u8 sum_a, const u8 sum_b );

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to si16 limits in case of overflow :
 * [-32768..32767]
 */
si16 MTLI_AddSatSi16( const si16 sum_a, const si16 sum_b );
INLINE static si16 MTLI_AddSatSi16Inl( const si16 sum_a, const si16 sum_b );

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to u16 limits in case of overflow :
 * [0..65535]
 */
u16 MTLI_AddSatU16( const u16 sum_a, const u16 sum_b );
INLINE static u16 MTLI_AddSatU16Inl( const u16 sum_a, const u16 sum_b );

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to si32 limits in case of overflow :
 * [-2147483648..2147483647]
 */
si32 MTLI_AddSatSi32( const si32 sum_a, const si32 sum_b );
INLINE static si32 MTLI_AddSatSi32Inl( const si32 sum_a, const si32 sum_b );

/**
 * Adds up input values sum_a and sum_b and
 * limits the result to u32 limits in case of overflow :
 * [0..4294967295]
 */
u32 MTLI_AddSatU32( const u32 sum_a, const u32 sum_b );
INLINE static u32 MTLI_AddSatU32Inl( const u32 sum_a, const u32 sum_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to si8 limits in case of overflow :
 * [-128..127]
 */
si8 MTLI_SubSatSi8( const si8 inp_a, const si8 sub_b );
INLINE static si8 MTLI_SubSatSi8Inl( const si8 inp_a, const si8 sub_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to u8 limits in case of overflow :
 * [0..255]
 */
u8 MTLI_SubSatU8( const u8 inp_a, const u8 sub_b );
INLINE static u8 MTLI_SubSatU8Inl( const u8 inp_a, const u8 sub_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to si16 limits in case of overflow :
 * [-32768..32767]
 */
si16 MTLI_SubSatSi16( const si16 inp_a, const si16 sub_b );
INLINE static si16 MTLI_SubSatSi16Inl( const si16 inp_a, const si16 sub_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to u16 limits in case of overflow :
 * [0..65535]
 */
u16 MTLI_SubSatU16( const u16 inp_a, const u16 sub_b );
INLINE static u16 MTLI_SubSatU16Inl( const u16 inp_a, const u16 sub_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to si32 limits in case of overflow :
 * [-2147483648..2147483647]
 */
si32 MTLI_SubSatSi32( const si32 inp_a, const si32 sub_b );
INLINE static si32 MTLI_SubSatSi32Inl( const si32 inp_a, const si32 sub_b );

/**
 * Subtracts input values inp_a and sub_b and
 * limits the result to u32 limits in case of overflow :
 * [0..4294967295]
 */
u32 MTLI_SubSatU32( const u32 inp_a, const u32 sub_b );
INLINE static u32 MTLI_SubSatU32Inl( const u32 inp_a, const u32 sub_b );

/**
 * Multiplies input values fac_a and fac_b and
 * limits the result to si16 limits in case of overflow :
 * [-32768..32767]
 */
si16 MTLI_MulSatSi16( const si16 fac_a, const si16 fac_b );
INLINE static si16 MTLI_MulSatSi16Inl( const si16 fac_a, const si16 fac_b );

/**
 * Multiplies input values fac_a and fac_b and
 * limits the result to si32 limits in case of overflow :
 * [-2147483648..2147483647]
 */
si32 MTLI_MulSatSi32( const si32 fac_a, const si32 fac_b );
INLINE static si32 MTLI_MulSatSi32Inl( const si32 fac_a, const si32 fac_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded towards zero.
 */
si16 MTLI_DivSatSi16( const si16 inp_a, const si16 div_b );
INLINE static si16 MTLI_DivSatSi16Inl( const si16 inp_a, const si16 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
si16 MTLI_DivSatRoundSi16( const si16 inp_a, const si16 div_b );
INLINE static si16 MTLI_DivSatRoundSi16Inl( const si16 inp_a, const si16 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded towards zero.
 */
u16 MTLI_DivSatU16( const u16 inp_a, const u16 div_b );
INLINE static u16 MTLI_DivSatU16Inl( const u16 inp_a, const u16 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
u16 MTLI_DivSatRoundU16( const u16 inp_a, const u16 div_b );
INLINE static u16 MTLI_DivSatRoundU16Inl( const u16 inp_a, const u16 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded towards zero.
 */
si32 MTLI_DivSatSi32( const si32 inp_a, const si32 div_b );
INLINE static si32 MTLI_DivSatSi32Inl( const si32 inp_a, const si32 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
si32 MTLI_DivSatRoundSi32( const si32 inp_a, const si32 div_b );
INLINE static si32 MTLI_DivSatRoundSi32Inl( const si32 inp_a, const si32 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded towards zero.
 */
u32 MTLI_DivSatU32( const u32 inp_a, const u32 div_b );
INLINE static u32 MTLI_DivSatU32Inl( const u32 inp_a, const u32 div_b );

/**
 * Divides input values inp_a by div_b.
 * In case of division by zero, an assert is activated.
 * Result is rounded up if floating digits >= 0.5 and rounded towards zero if floating digits < 0.5.
 */
u32 MTLI_DivSatRoundU32( const u32 inp_a, const u32 div_b );
INLINE static u32 MTLI_DivSatRoundU32Inl( const u32 inp_a, const u32 div_b );

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * In case of division by zero, an assert is activated.
 * Result is limited to u8 limits in case of overflow :
 * [0..255]
 * Result is rounded towards zero.
 */
u8 MTLI_MulDivSatU8( const u8 fac_a, const u8 fac_b, const u8 div_c );
INLINE static u8 MTLI_MulDivSatU8Inl( const u8 fac_a, const u8 fac_b, const u8 div_c );

/**
 * Multiplies input values fac_a and fac_b and divides the product by div_c.
 * In case of division by zero, an assert is activated.
 * Result is limited to si16 limits in case of overflow :
 * [-32768..32767]
 * Result is rounded towards zero.
 */
si16 MTLI_MulDivSatSi16( const si16 fac_a, const si16 fac_b, const si16 div_c );
INLINE static si16 MTLI_MulDivSatSi16Inl( const si16 fac_a, const si16 fac_b, const si16 div_c );

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * In case of division by zero, an assert is activated.
 * Result is limited to u16 limits in case of overflow :
 * [0..65535]
 * Result is rounded towards zero.
 */
u16 MTLI_MulDivSatU16( const u16 fac_a, const u16 fac_b, const u16 div_c );
INLINE static u16 MTLI_MulDivSatU16Inl( const u16 fac_a, const u16 fac_b, const u16 div_c );

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * In case of division by zero, an assert is activated.
 * Result is limited to si32 limits in case of overflow :
 * [-2147483648..2147483647]
 * Result is rounded towards zero.
 */
si32 MTLI_MulDivSatSi32( const si32 fac_a, const si32 fac_b, const si32 div_c );
INLINE static si32 MTLI_MulDivSatSi32Inl( const si32 fac_a, const si32 fac_b, const si32 div_c );

/**
 * Multiplies input values div_a and div_b and divides the product by div_c.
 * In case of division by zero, an assert is activated.
 * Result is limited to u32 limits in case of overflow :
 * [0..4294967295]
 * Result is rounded towards zero.
 */
u32 MTLI_MulDivSatU32( const u32 fac_a, const u32 fac_b, const u32 div_c );
INLINE static u32 MTLI_MulDivSatU32Inl( const u32 fac_a, const u32 fac_b, const u32 div_c );

/**
 * Multiplies input values fac_a and fac_b and shifts right the product.
 * Result is limited to si16 limits in case of overflow :
 * [-32768..32767]
 * Result is rounded towards zero.
 */
si16 MTLI_MulShiftSatSi16( const si16 fac_a, const si16 fac_b, const u8 shr_x );
INLINE static si16 MTLI_MulShiftSatSi16Inl( const si16 fac_a, const si16 fac_b, const u8 shr_x );

/**
 * Multiplies input values div_a and div_b and shifts right the product.
 * Result is limited to si32 limits in case of overflow :
 * [-2147483648..2147483647]
 * Result is rounded towards zero.
 */
si32 MTLI_MulShiftSatSi32( const si32 fac_a, const si32 fac_b, const u8 shr_x );

/**
 * **************************************************************************************
 * Part 3 :
 * MTLI02Ordinal: Fundamental mathematical functionalities
 * **************************************************************************************
 */

/**
 * Determines the absolute value of an input value.
 *     Saturated operation :
 *     MTLI_AbsSi16(-32768) = 32767
 */
si16 MTLI_AbsSatSi16( const si16 inp );
INLINE static si16 MTLI_AbsSatSi16Inl( const si16 inp );

/**
 * Determines the absolute value of an input value.
 *     Saturated operation :
 *     MTLI_AbsSi32(-2147483648) = 2147483647
 */
si32 MTLI_AbsSatSi32( const si32 inp );
INLINE static si32 MTLI_AbsSatSi32Inl( const si32 inp );

/**
 * Determines the absolute value of an input value.
 */
u16 MTLI_AbsSi16(const si16 inp);
INLINE static u16 MTLI_AbsSi16Inl(const si16 inp);

/**
 * Determines the absolute value of an input value.
 */
u32 MTLI_AbsSi32(const si32 inp);
INLINE static u32 MTLI_AbsSi32Inl(const si32 inp);

/**
 * Determines the absolute value of an input value.
 */
u64 MTLI_AbsSi64(const si64 inp);
INLINE static u64 MTLI_AbsSi64Inl(const si64 inp);

/**
 * Determines the absolute difference of input values.
 */
u16 MTLI_AbsDiffSi16(const si16 inp_a, const si16 inp_b);
INLINE static u16 MTLI_AbsDiffSi16Inl(const si16 inp_a, const si16 inp_b);

/**
 * Determines the absolute difference of input values.
 */
u32 MTLI_AbsDiffSi32(const si32 inp_a, const si32 inp_b);
INLINE static u32 MTLI_AbsDiffSi32Inl(const si32 inp_a, const si32 inp_b);

/**
 * Determines the absolute difference of input values.
 */
u64 MTLI_AbsDiffSi64(const si64 inp_a, const si64 inp_b);
INLINE static u64 MTLI_AbsDiffSi64Inl(const si64 inp_a, const si64 inp_b);

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
si8 MTLI_LimSi8(const si8 inp, const si8 lim_min, const si8 lim_max);
INLINE static si8 MTLI_LimSi8Inl(const si8 inp, const si8 lim_min, const si8 lim_max );

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
u8 MTLI_LimU8(const u8 inp, const u8 lim_min, const u8 lim_max);
INLINE static u8 MTLI_LimU8Inl(const u8 inp, const u8 lim_min, const u8 lim_max);

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
si16 MTLI_LimSi16( const si16 inp, const si16 lim_min, const si16 lim_max );
INLINE static si16 MTLI_LimSi16Inl(const si16 inp, const si16 lim_min, const si16 lim_max);

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
u16 MTLI_LimU16( const u16 inp, const u16 lim_min, const u16 lim_max );
INLINE static u16 MTLI_LimU16Inl(const u16 inp, const u16 lim_min, const u16 lim_max);

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
si32 MTLI_LimSi32( const si32 inp, const si32 lim_min, const si32 lim_max );
INLINE static si32 MTLI_LimSi32Inl(const si32 inp, const si32 lim_min, const si32 lim_max);

/**
 * Limits an input value to the given range.
 * In case of inp is less then lim_min limits inp to lim_min and returns FALSE.
 * In case of inp is more then lim_max limits inp to lim_max and returns FALSE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_LimSi64(si64 *p_result, const si64 inp, const si64 lim_min, const si64 lim_max);
INLINE static bool_T MTLI_LimSi64Inl(si64 *p_result, const si64 inp, const si64 lim_min, const si64 lim_max);

/**
 * Limits an input value to the given ranges in case of overflow
 *
 * Input parameters:
 *     inp : input value
 *     lim_min : lower limit
 *     lim_max : upper limit
 */
u32 MTLI_LimU32( const u32 inp, const u32 lim_min, const u32 lim_max );
INLINE static u32 MTLI_LimU32Inl( const u32 inp, const u32 lim_min, const u32 lim_max );

/** Determines the maximal value between inp_a and inp_b */
si8 MTLI_MaxSi8( const si8 inp_a, const si8 inp_b);
INLINE static si8 MTLI_MaxSi8Inl( const si8 inp_a, const si8 inp_b);

/** Determines the maximal value between inp_a and inp_b */
u8 MTLI_MaxU8( const u8 inp_a, const u8 inp_b);
INLINE static u8 MTLI_MaxU8Inl( const u8 inp_a, const u8 inp_b);

/** Determines the maximal value between inp_a and inp_b */
si16 MTLI_MaxSi16( const si16 inp_a, const si16 inp_b);
INLINE static si16 MTLI_MaxSi16Inl( const si16 inp_a, const si16 inp_b);

/** Determines the maximal value between inp_a and inp_b */
u16 MTLI_MaxU16( const u16 inp_a, const u16 inp_b);
INLINE static u16 MTLI_MaxU16Inl( const u16 inp_a, const u16 inp_b);

/** Determines the maximal value between inp_a and inp_b */
si32 MTLI_MaxSi32( const si32 inp_a, const si32 inp_b);
INLINE static si32 MTLI_MaxSi32Inl( const si32 inp_a, const si32 inp_b);

/** Determines the maximal value between inp_a and inp_b */
u32 MTLI_MaxU32( const u32 inp_a, const u32 inp_b);
INLINE static u32 MTLI_MaxU32Inl( const u32 inp_a, const u32 inp_b);

/** Determines the minimal value between inp_a and inp_b */
si8 MTLI_MinSi8( const si8 inp_a, const si8 inp_b);
INLINE static si8 MTLI_MinSi8Inl( const si8 inp_a, const si8 inp_b);

/** Determines the minimal value between inp_a and inp_b */
u8 MTLI_MinU8( const u8 inp_a, const u8 inp_b);
INLINE static u8 MTLI_MinU8Inl( const u8 inp_a, const u8 inp_b);

/** Determines the minimal value between inp_a and inp_b */
si16 MTLI_MinSi16( const si16 inp_a, const si16 inp_b);
INLINE static si16 MTLI_MinSi16Inl( const si16 inp_a, const si16 inp_b);

/** Determines the minimal value between inp_a and inp_b */
u16 MTLI_MinU16( const u16 inp_a, const u16 inp_b);
INLINE static u16 MTLI_MinU16Inl( const u16 inp_a, const u16 inp_b);

/** Determines the minimal value between inp_a and inp_b */
si32 MTLI_MinSi32( const si32 inp_a, const si32 inp_b);
INLINE static si32 MTLI_MinSi32Inl( const si32 inp_a, const si32 inp_b);

/** Determines the minimal value between inp_a and inp_b */
u32 MTLI_MinU32( const u32 inp_a, const u32 inp_b);
INLINE static u32 MTLI_MinU32Inl( const u32 inp_a, const u32 inp_b);

/**
 * Determines the sign of a si16 input value.
 * Returns -1 if the input value is negative.
 * Returns 0 if the input value is null.
 * Returns 1 if the input value is positive.
 */
si16 MTLI_SignSi16( const si16 inp );
INLINE static si16 MTLI_SignSi16Inl( const si16 inp );

/**
 * Determines the sign of a si32 input value.
 * Returns -1 if the input value is negative.
 * Returns 0 if the input value is null.
 * Returns 1 if the input value is positive.
 */
si32 MTLI_SignSi32( const si32 inp );
INLINE static si32 MTLI_SignSi32Inl( const si32 inp );

/**
* Determines the negation of a si8 input value.
* Saturated operation : MTLI_NegateSatSi8(-128) = 127
*/
si8 MTLI_NegateSatSi8( const si8 inp );
INLINE static si8 MTLI_NegateSatSi8Inl( const si8 inp );

/**
* Determines the negation of a si16 input value.
* Saturated operation : MTLI_NegateSatSi16(-32768) = 32767
*/
si16 MTLI_NegateSatSi16( const si16 inp );
INLINE static si16 MTLI_NegateSatSi16Inl( const si16 inp );

/**
* Determines the negation of a si32 input value.
* Saturated operation : MTLI_NegateSatSi32(-2147483648) = 2147483647
*/
si32 MTLI_NegateSatSi32( const si32 inp );
INLINE static si32 MTLI_NegateSatSi32Inl( const si32 inp );

/**
* Determines the negation of a si8 input value and checks for overflow.
*/
bool_T MTLI_NegateSi8(si8 *p_neg, const si8 inp);
INLINE static bool_T MTLI_NegateSi8Inl(si8 *p_neg, const si8 inp);

/**
* Determines the negation of a si16 input value and checks for overflow.
*/
bool_T MTLI_NegateSi16(si16 *p_neg, const si16 inp);
INLINE static bool_T MTLI_NegateSi16Inl(si16 *p_neg, const si16 inp);

/**
* Determines the negation of a si32 input value and checks for overflow.
*/
bool_T MTLI_NegateSi32(si32 *p_neg, const si32 inp);
INLINE static bool_T MTLI_NegateSi32Inl(si32 *p_neg, const si32 inp);

/**
 * **************************************************************************************
 * Part 4 :
 * MTLI02Lookup: Look-Up functionalities
 * **************************************************************************************
 */

/**
 * returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchSi8( const si8 inp,
                        const si8 p_inp_data[],
                        u16 *dp_no_l,
                        u16 *dp_no_r,
                        const u16 cnt_dp
                      );

/**
 * Returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchU8( const u8 inp,
                       const u8 p_inp_data[],
                       u16 *dp_no_l,
                       u16 *dp_no_r,
                       const u16 cnt_dp
                     );

/**
 * returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchSi16( const si16 inp,
                         const si16 p_inp_data[],
                         u16  *dp_no_l,
                         u16  *dp_no_r,
                         const u16  cnt_dp
                       );

/**
 * Returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchU16( const u16 inp,
                        const u16 p_inp_data[],
                        u16 *dp_no_l,
                        u16 *dp_no_r,
                        const u16 cnt_dp
                      );

/**
 * returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchSi32( const si32 inp,
                         const si32 p_inp_data[],
                         u16  *dp_no_l,
                         u16  *dp_no_r,
                         const u16  cnt_dp
                       );

/**
 * returns the numbers of the data points left and right
 * beneath the searched input value.
 *
 * Input parameters:
 *     inp         : searched input value
 *     *p_inp_data : pointer to the table of points in which to search
 *     *dp_no_l    : pointer to the output index of the left point
 *     *dp_no_r    : pointer to the output index of the right point
 *     cnt_dp      : number of points in the input table
 */
void MTLI_BinSearchU32( const u32 inp,
                        const u32 p_inp_data[],
                        u16 *dp_no_l,
                        u16 *dp_no_r,
                        const u16 cnt_dp
                      );
/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
si8 MTLI_IpoRndSi8( const si8 x_val,
                    const si8 x_l,
                    const si8 x_r,
                    const si8 y_l,
                    const si8 y_r
                  );

/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
u8 MTLI_IpoRndU8( const u8 x_val,
                  const u8 x_l,
                  const u8 x_r,
                  const u8 y_l,
                  const u8 y_r
                );

/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
si16 MTLI_IpoRndSi16( const si16 x_val,
                      const si16 x_l,
                      const si16 x_r,
                      const si16 y_l,
                      const si16 y_r
                    );

/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
u16 MTLI_IpoRndU16( const u16 x_val,
                    const u16 x_l,
                    const u16 x_r,
                    const u16 y_l,
                    const u16 y_r
                  );

/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
si32 MTLI_IpoRndSi32( const si32 x_val,
                      const si32 x_l,
                      const si32 x_r,
                      const si32 y_l,
                      const si32 y_r
                    );

/**
 * Interpolates the Y-value corresponding to an input X-value
 * between two given (X,Y) points.
 * Y-value is determined by linear interpolation.
 * Result is rounded towards zero.
 *
 * Input parameters:
 *     x_val  : searched input X-value
 *     x_l    : X-value of the first point
 *     x_r    : X-value of the second point
 *     y_l    : Y-value of the first point
 *     y_r    : Y-value of the second point
 *
 * ASSERT : x_l must be inferior or equal to x_r.
 */
u32 MTLI_IpoRndU32( const u32 x_val,
                    const u32 x_l,
                    const u32 x_r,
                    const u32 y_l,
                    const u32 y_r
                  );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
u8 MTLI_LookUpRndU8( const u8 x_val,
                     const u8 p_x_data[],
                     const u8 p_y_data[],
                     const u16 cnt_data_point
                   );
INLINE static u8 MTLI_LookUpRndU8Inl( const u8 x_val,
                       const u8 p_x_data[],
                       const u8 p_y_data[],
                       const u16 cnt_data_point
                   );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
si8 MTLI_LookUpRndSi8( const si8 x_val,
                       const si8 p_x_data[],
                       const si8 p_y_data[],
                       const u16 cnt_data_point
                     );
INLINE static si8 MTLI_LookUpRndSi8Inl( const si8 x_val,
                         const si8 p_x_data[],
                         const si8 p_y_data[],
                         const u16 cnt_data_point
                       );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
si16 MTLI_LookUpRndSi16( const si16 x_val,
                         const si16 p_x_data[],
                         const si16 p_y_data[],
                         const u16 cnt_data_point
                       );
INLINE static si16 MTLI_LookUpRndSi16Inl( const si16 x_val,
                         const si16 p_x_data[],
                         const si16 p_y_data[],
                         const u16 cnt_data_point
                       );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
u16 MTLI_LookUpRndU16( const u16 x_val,
                       const u16 p_x_data[],
                       const u16 p_y_data[],
                       const u16 cnt_data_point
                     );
INLINE static u16 MTLI_LookUpRndU16Inl( const u16 x_val,
                       const u16 p_x_data[],
                       const u16 p_y_data[],
                       const u16 cnt_data_point
                     );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
si32 MTLI_LookUpRndSi32( const si32 x_val,
                         const si32 p_x_data[],
                         const si32 p_y_data[],
                         const u16 cnt_data_point
                       );
INLINE static si32 MTLI_LookUpRndSi32Inl( const si32 x_val,
                         const si32 p_x_data[],
                         const si32 p_y_data[],
                         const u16 cnt_data_point
                       );

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 *
 * Input parameters:
 *     x_val           : searched input X-value
 *     *p_x_data       : pointer to the input table containing the X-values of the points
 *     *p_x_data       : pointer to the input table containing the Y-values of the points
 *     cnt_data_point  : number of data points in the tables
 */
u32 MTLI_LookUpRndU32( const u32 x_val,
                       const u32 p_x_data[],
                       const u32 p_y_data[],
                       const u16 cnt_data_point
                     );
INLINE static u32 MTLI_LookUpRndU32Inl( const u32 x_val,
                       const u32 p_x_data[],
                       const u32 p_y_data[],
                       const u16 cnt_data_point
                     );

/**
 * **************************************************************************************
 * Part 5 :
 * MTLI02Trigonometric: Trigonometric functionalities
 * **************************************************************************************
 */

/**
 * Determines the sinus value of an input angle value.
 * Range input value : 0 <= inp <= U16_MAX.
 * Resolution of output value is 2^(-14).
 */
si16 MTLI_Sin( const u16 inp );
INLINE static si16 MTLI_SinInl( const u16 inp );
si16 MTLI_SinFast(const u16 inp);
INLINE static si16 MTLI_SinFastInl(const u16 inp);

/**
 * Determines the cosinus value of an input angle value.
 * Range input value : 0 <= inp <= U16_MAX.
 * Resolution of output value is 2^(-14).
 */
si16 MTLI_Cos( const u16 inp );
INLINE static si16 MTLI_CosInl( const u16 inp );
si16 MTLI_CosFast(const u16 inp);
INLINE static si16 MTLI_CosFastInl(const u16 inp);

void MTLI_SinCos(const u16 inp, si16 *out_sin, si16 *out_cos);
INLINE static void MTLI_SinCosInl(const u16 inp, si16 *out_sin, si16 *out_cos);
void MTLI_SinCosFast(const u16 inp, si16 *out_sin, si16 *out_cos);
INLINE static void MTLI_SinCosFastInl(const u16 inp, si16 *out_sin, si16 *out_cos);

void MTLI_SinCosTan(const u16 inp, si16 *p_out_sin, si16 *p_out_cos, si16 *p_out_tan);
INLINE static void MTLI_SinCosTanInl(const u16 inp, si16 *p_out_sin, si16 *p_out_cos, si16 *p_out_tan);

/**
 * Determines the tangent value of an input angle value.
 * Range input value : 0 <= inp <= U16_MAX.
 * Resolution of output value is 2^(-10).
 */
si16 MTLI_Tan( const u16 inp );
INLINE static si16 MTLI_TanInl( const u16 inp );
si16 MTLI_TanFast(const u16 inp);
INLINE static si16 MTLI_TanFastInl(const u16 inp);

/**
 * Determines the tangent value of an input angle value value in 2^-14 resolution.
 * Range input value : 0 <= inp <= U16_MAX.
 * Resolution of output value is 2^(-14).
 */
si16 MTLI_Tan14( const u16 inp );
INLINE static si16 MTLI_Tan14Inl( const u16 inp );

/**
 * Determines the arc sinus value of an input sinus value.
 * Range input value : SI16_MIN/2  <= inp <= SI16_MAX/2.
 * Resolution of input value is  2^(-14).
 * Range output value : 0 <= out <= U16_MAX.
 */
u16 MTLI_Asin( const si16 inp );

/**
 * Determines the arc cosinus value of an input cosinus value.
 * Range input value : 0  <= inp <= SI16_MAX.
 * Resolution of input value is  2^(-14).
 * Range output value : 0 <= out <= U16_MAX.
 */
u16 MTLI_Acos( const si16 inp );
INLINE static u16 MTLI_AcosInl( const si16 inp );

/**
 * Determines the arc tangent value of an input tangent.
 * Range input value : SI16_MIN  <= inp <= SI16_MAX.
 * Resolution of input value is 2^(-10).
 * Range output value : 0 <= out < 16384 or 49152 < out <= U16_MAX.
 */
u16 MTLI_Atan( const si16 inp );

/**
 * Determines the arc tangent value of an input tangent value in 2^-14 resolution.
 * Range input value : SI16_MIN  <= inp <= SI16_MAX.
 * Resolution of input value is 2^(-14).
 * Range output value : 0 <= out < 16384 or 49152 < out <= U16_MAX.
 */
u16 MTLI_Atan14( const si16 inp );

/**
 * Determines the angle between X-axis and the point Y, X.
 * Range input value : SI16_MIN <= inp <= SI16_MAX.
 * Range output value : 0 <= out <= U16_MAX.
 */
u16 MTLI_Atan2( const si16 inp_y, const si16 inp_x );

/**
 * Determines the angle between X-axis and the point Y, X.
 * Range input value : SI32_MIN <= inp <= SI32_MAX.
 * Range output value : 0 <= out <= U16_MAX.
 */
u16 MTLI_Atan2Si32( const si32 inp_y, const si32 inp_x );

/**
 * Converts an input angle in si16 to an angle in u16.
 * Range input value : SI16_MIN  <= inp <= SI16_MAX.
 * Range output value : 0  <= return <= U16_MAX.
 */
u16 MTLI_ConvAngSi16ToU16( const si16 inp );
INLINE static u16 MTLI_ConvAngSi16ToU16Inl( const si16 inp );

/**
 * Converts an input angle in u16 to an angle in si16.
 * Range input value  : 0  <= inp <= U16_MAX.
 * Range output value : SI16_MIN  <= return <= SI16_MAX.
 */
si16 MTLI_ConvAngU16ToSi16( const u16 inp );
INLINE static si16 MTLI_ConvAngU16ToSi16Inl( const u16 inp );

/**
 * Returns the angle bisector of two input u16 angles.
 * Range input value : 0  <= inp <= U16_MAX.
 * Range output value : 0  <= return <= U16_MAX.
 */
u16 MTLI_AngleBisectorU16(const u16 inp_a, const u16 inp_b);
INLINE static u16 MTLI_AngleBisectorU16Inl(const u16 inp_a, const u16 inp_b);

/*
 * Determines the mean of 2 angles taking into consideration the direction
 *
 */
bool_T MTLI_MeanDirection(u16 *out_mean_u16f, const u16 inp_ang1_u16f, const u16 inp_ang2_u16f);
INLINE static bool_T MTLI_MeanDirectionInl(u16 *out_mean_u16f, const u16 inp_ang1_u16f, const u16 inp_ang2_u16f);

/**
 * Returns the negate angle of an input angle in u16.
 * Range input value : 0  <= inp <= U16_MAX.
 * Range output value : 0  <= return <= U16_MAX.
 */
u16 MTLI_NegateAngU16( const u16 inp );
INLINE static u16 MTLI_NegateAngU16Inl( const u16 inp );

/**
 *Determines the minimal and maximal values of an input array
 */
void MTLI_MinMaxArrayU16(const u16 inp_array[], const u16 num_elem, u16 *p_min, u16 *p_max);
INLINE static void MTLI_MinMaxArrayU16Inl(const u16 inp_array[], const u16 num_elem, u16 *p_min, u16 *p_max);

/**
 *Determines the minimal and maximal values of an input array
 */
void MTLI_MinMaxArrayU32(const u32 inp_array[], const u16 num_elem, u32 *p_min, u32 *p_max);
INLINE static void MTLI_MinMaxArrayU32Inl(const u32 inp_array[], const u16 num_elem, u32 *p_min, u32 *p_max);

/**
 *Determines the minimal and maximal values of an input array
 */
void MTLI_MinMaxArraySi16(const si16 inp_array[], const u16 num_elem, si16 *p_min, si16 *p_max);
INLINE static void MTLI_MinMaxArraySi16Inl(const si16 inp_array[], const u16 num_elem, si16 *p_min, si16 *p_max);

/**
 *Determines the minimal and maximal values of an input array
 */
void MTLI_MinMaxArraySi32(const si32 inp_array[], const u16 num_elem, si32 *p_min, si32 *p_max);
INLINE static void MTLI_MinMaxArraySi32Inl(const si32 inp_array[], const u16 num_elem, si32 *p_min, si32 *p_max);

/*
 * Returns the minimum delta angle between both input angles in u16
 * */
u16 MTLI_GetMinDeltaAngleU16(const u16 angle1, const u16 angle2);
INLINE static u16 MTLI_GetMinDeltaAngleU16Inl(const u16 angle1, const u16 angle2);

/*Prototypes of MTLI matrix funtions*/
/*
 * Multiplies 2 matrices of SI16 type elements
 * */
bool_T MTLI_MatrixMulSi16(struct MTLI_mtx_si16_S *p_mat_out,
                          const struct MTLI_mtx_si16_S* const p_mat_in1, const struct MTLI_mtx_si16_S* const p_mat_in2);
/*
 * Multiplies 2 matrices of SI32 type elements
 * */
bool_T MTLI_MatrixMulSi32(struct MTLI_mtx_si32_S *p_mat_out,
                          const struct MTLI_mtx_si32_S* const p_mat_in1, const struct MTLI_mtx_si32_S* const p_mat_in2);
/*
 * Computes the inverse of a matrix of SI16 type elements
 * */
bool_T MTLI_MatrixInvSi16(struct MTLI_mtx_si16_S *p_mat_out, const struct MTLI_mtx_si16_S* const p_mat_in);
/*
 * Computes the inverse of a matrix of SI32 type elements
 * */
bool_T MTLI_MatrixInvSi32(struct MTLI_mtx_si32_S *p_mat_out, const struct MTLI_mtx_si32_S* const p_mat_in);
/*
 * Adds 2 matrices (of SI16 type elements)
 * */
bool_T MTLI_MatrixAddSi16(struct MTLI_mtx_si16_S *p_mat_out,
                          const struct MTLI_mtx_si16_S* const p_mat_in1, const struct MTLI_mtx_si16_S* const p_mat_in2);
/*
 * Adds 2 matrices (of SI32 type elements)
 * */
bool_T MTLI_MatrixAddSi32(struct MTLI_mtx_si32_S *p_mat_out,
                          const struct MTLI_mtx_si32_S* const p_mat_in1, const struct MTLI_mtx_si32_S* const p_mat_in2);
/*
 * Subtracts 2 matrices (of SI16 type elements)
 * */
bool_T MTLI_MatrixSubSi16(struct MTLI_mtx_si16_S *p_mat_out,
                          const struct MTLI_mtx_si16_S* const p_mat_in1, const struct MTLI_mtx_si16_S* const p_mat_in2);
/*
 * Subtracts 2 matrices (of SI32 type elements)
 * */
bool_T MTLI_MatrixSubSi32(struct MTLI_mtx_si32_S *p_mat_out,
                          const struct MTLI_mtx_si32_S* const p_mat_in1, const struct MTLI_mtx_si32_S* const p_mat_in2);
/*
 * Multiplies  a matrix with a vector (of SI16 type elements)
 * */
bool_T MTLI_VectorMatrixMulSi16(struct MTLI_mtx_si16_S *p_mat_out,
                                const struct MTLI_mtx_si16_S* const p_mat_in, const struct MTLI_vec_si16_S* const p_vec_in);
/*
 * Multiplies  a matrix with a vector (of SI32 type elements)
 * */
bool_T MTLI_VectorMatrixMulSi32(struct MTLI_mtx_si32_S *p_mat_out,
                                const struct MTLI_mtx_si32_S* const p_mat_in, const struct MTLI_vec_si32_S* const p_vec_in);
/*
 * Computes the dot product of 2 vectors (of SI16 type elements)
 * */
bool_T MTLI_VectorMulSi16(si16 *p_out,
                          const struct MTLI_vec_si16_S * const p_vec_in1, const struct MTLI_vec_si16_S * const p_vec_in2);
/*
 * Computes the dot product of 2 vectors (of SI32 type elements)
 */
bool_T MTLI_VectorMulSi32(si32 *p_out,
                          const struct MTLI_vec_si32_S * const p_vec_in1, const struct MTLI_vec_si32_S * const p_vec_in2);
/*
 * Determines the bit size of an u32.
 */
u16 MTLI_SizeU32(const u32 inp);
INLINE static u16 MTLI_SizeU32Inl(const u32 inp);

/**
 * Calculates the minimum difference between two numbers.
 * The integer wraparound is possible, returning shorter value
 */
u32 MTLI_MinDeltaU32(const u32 number1, const u32 number2);
INLINE static u32 MTLI_MinDeltaU32Inl(const u32 number1, const u32 number2);

/**
 * Calculates the minimum difference between two numbers.
 * The integer wraparound is possible, returning shorter value
 */
u32 MTLI_MinDeltaU24(const u32 number1, const u32 number2);
INLINE static u32 MTLI_MinDeltaU24Inl(const u32 number1, const u32 number2);

/**
 * Calculates the minimum difference between two numbers.
 * The integer wraparound is possible, returning shorter value
 */
u16 MTLI_MinDeltaU16(const u16 number1, const u16 number2);
INLINE static u16 MTLI_MinDeltaU16Inl(const u16 number1, const u16 number2);

/**
 * Calculates the minimum difference between two numbers.
 * The integer wraparound is possible, returning shorter value
 */
u16 MTLI_MinDeltaU8(const u8 number1, const u8 number2);
INLINE static u8 MTLI_MinDeltaU8Inl(const u8 number1, const u8 number2);

/**
 * Calculates the minimum difference between two numbers
 * In addition to MTLI_MinDeltaU32 result, sign is provided.
 */
si32 MTLI_MinSignedDeltaU32(const u32 number1, const u32 number2);
INLINE static si32 MTLI_MinSignedDeltaU32Inl(const u32 number1, const u32 number2);

/**
 * Calculates the minimum difference between two numbers
 * In addition to MTLI_MinDeltaU24 result, sign is provided.
 */
si32 MTLI_MinSignedDeltaU24(const u32 number1, const u32 number2);
INLINE static si32 MTLI_MinSignedDeltaU24Inl(const u32 number1, const u32 number2);

/**
 * Calculates the minimum difference between two numbers
 * In addition to MTLI_MinDeltaU16 result, sign is provided.
 */
si16 MTLI_MinSignedDeltaU16(const u16 number1, const u16 number2);
INLINE static si16 MTLI_MinSignedDeltaU16Inl(const u16 number1, const u16 number2);

/**
 * Calculates the minimum difference between two numbers
 * In addition to MTLI_MinDeltaU16 result, sign is provided.
 */
si8 MTLI_MinSignedDeltaU8(const u8 number1, const u8 number2);
INLINE static si8 MTLI_MinSignedDeltaU8Inl(const u8 number1, const u8 number2);

/** Casts u8 value to si8. */
bool_T MTLI_CastU8ToSi8(si8* p_res, const u8 inp);
INLINE static bool_T MTLI_CastU8ToSi8Inl(si8* p_res, const u8 inp);

/** Casts u16 value to si16. */
bool_T MTLI_CastU16ToSi16(si16* p_res, const u16 inp);
INLINE static bool_T MTLI_CastU16ToSi16Inl(si16* p_res, const u16 inp);

/** Casts u32 value to si32. */
bool_T MTLI_CastU32ToSi32(si32* p_res, const u32 inp);
INLINE static bool_T MTLI_CastU32ToSi32Inl(si32* p_res, const u32 inp);

/** Casts si8 value to u8. */
bool_T MTLI_CastSi8ToU8(u8* p_res, const si8 inp);
INLINE static bool_T MTLI_CastSi8ToU8Inl(u8* p_res, const si8 inp);

/** Casts si16 value to u16. */
bool_T MTLI_CastSi16ToU16(u16* p_res, const si16 inp);
INLINE static bool_T MTLI_CastSi16ToU16Inl(u16* p_res, const si16 inp);

/** Casts si32 value to u32. */
bool_T MTLI_CastSi32ToU32(u32* p_res, const si32 inp);
INLINE static bool_T MTLI_CastSi32ToU32Inl(u32* p_res, const si32 inp);

/** Casts u16 value to u8. */
bool_T MTLI_CastU16ToU8(u8* p_res, const u16 inp);
INLINE static bool_T MTLI_CastU16ToU8Inl(u8* p_res, const u16 inp);

/** Casts u32 value to u8. */
bool_T MTLI_CastU32ToU8(u8* p_res, const u32 inp);
INLINE static bool_T MTLI_CastU32ToU8Inl(u8* p_res, const u32 inp);

/** Casts u32 value to u16. */
bool_T MTLI_CastU32ToU16(u16* p_res, const u32 inp);
INLINE static bool_T MTLI_CastU32ToU16Inl(u16* p_res, const u32 inp);

/** Casts u16 value to si8. */
bool_T MTLI_CastU16ToSi8(si8* p_res, const u16 inp);
INLINE static bool_T MTLI_CastU16ToSi8Inl(si8* p_res, const u16 inp);

/** Casts u32 value to si8. */
bool_T MTLI_CastU32ToSi8(si8* p_res, const u32 inp);
INLINE static bool_T MTLI_CastU32ToSi8Inl(si8* p_res, const u32 inp);

/** Casts u32 value to si16. */
bool_T MTLI_CastU32ToSi16(si16* p_res, const u32 inp);
INLINE static bool_T MTLI_CastU32ToSi16Inl(si16* p_res, const u32 inp);

/** Casts si8 value to u16. */
bool_T MTLI_CastSi8ToU16(u16* p_res, const si8 inp);
INLINE static bool_T MTLI_CastSi8ToU16Inl(u16* p_res, const si8 inp);

/** Casts si8 value to u32. */
bool_T MTLI_CastSi8ToU32(u32* p_res, const si8 inp);
INLINE static bool_T MTLI_CastSi8ToU32Inl(u32* p_res, const si8 inp);

/** Casts si16 value to u32. */
bool_T MTLI_CastSi16ToU32(u32* p_res, const si16 inp);
INLINE static bool_T MTLI_CastSi16ToU32Inl(u32* p_res, const si16 inp);

/** Casts si16 value to u8. */
bool_T MTLI_CastSi16ToU8(u8* p_res, const si16 inp);
INLINE static bool_T MTLI_CastSi16ToU8Inl(u8* p_res, const si16 inp);

/** Casts si32 value to u8. */
bool_T MTLI_CastSi32ToU8(u8* p_res, const si32 inp);
INLINE static bool_T MTLI_CastSi32ToU8Inl(u8* p_res, const si32 inp);

/** Casts si32 value to u16. */
bool_T MTLI_CastSi32ToU16(u16* p_res, const si32 inp);
INLINE static bool_T MTLI_CastSi32ToU16Inl(u16* p_res, const si32 inp);

/** Casts si16 value to si8. */
bool_T MTLI_CastSi16ToSi8(si8* p_res, const si16 inp);
INLINE static bool_T MTLI_CastSi16ToSi8Inl(si8* p_res, const si16 inp);

/** Casts si32 value to si8. */
bool_T MTLI_CastSi32ToSi8(si8* p_res, const si32 inp);
INLINE static bool_T MTLI_CastSi32ToSi8Inl(si8* p_res, const si32 inp);

/** Casts si32 value to si16. */
bool_T MTLI_CastSi32ToSi16(si16* p_res, const si32 inp);
INLINE static bool_T MTLI_CastSi32ToSi16Inl(si16* p_res, const si32 inp);

/** Calculates a 16-bit signed wraparound for overflowed value stored as 32-bit value */
si16 MTLI_WrapSi32toSi16(const si32 input);
INLINE static si16 MTLI_WrapSi32toSi16Inl(const si32 input);

/** Calculates a 32-bit signed wraparound for overflowed value stored as 64-bit value */
si32 MTLI_WrapSi64toSi32(const si64 input);
INLINE static si32 MTLI_WrapSi64toSi32Inl(const si64 input);

/**
 * Calculates the value raised to the power.
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_PowSi32(si32 *p_result, const si32 base, const u16 exponent);


/**
 * Checks if a bool_T is valid.
 */
void MTLI_RangeCheckBool(bool_T* p_result, const bool_T test_value);
INLINE static void MTLI_RangeCheckBoolInl(bool_T* p_result, const bool_T test_value);

/**
 * Checks if a si8 is in given range. Limits are in range.
 */
void MTLI_RangeCheckSi8(bool_T* p_result, const si8 test_value, const si8 value_min, const si8 value_max);
INLINE static void MTLI_RangeCheckSi8Inl(bool_T* p_result, const si8 test_value, const si8 value_min,
                                         const si8 value_max);

/**
 *  Checks if a si16 is in given range. Limits are in range.
 */
void MTLI_RangeCheckSi16(bool_T* p_result, const si16 test_value, const si16 value_min, const si16 value_max);
INLINE static void MTLI_RangeCheckSi16Inl(bool_T* p_result, const si16 test_value, const si16 value_min,
                                          const si16 value_max);

/**
 * Checks if a si32 is in given range. Limits are in range.
 */
void MTLI_RangeCheckSi32(bool_T* p_result, const si32 test_value, const si32 value_min, const si32 value_max);
INLINE static void MTLI_RangeCheckSi32Inl(bool_T* p_result, const si32 test_value, const si32 value_min,
                                          const si32 value_max);

/**
 * Checks if an u8 is in given range. Limits are in range.
 */
void MTLI_RangeCheckU8(bool_T* p_result, const u8 test_value, const u8 value_min, const u8 value_max);
INLINE static void MTLI_RangeCheckU8Inl(bool_T* p_result, const u8 test_value, const u8 value_min,
                                        const u8 value_max);

/**
 * Checks if an u16 is in given range. Limits are in range.
 */
void MTLI_RangeCheckU16(bool_T* p_result, const u16 test_value, const u16 value_min, const u16 value_max);
INLINE static void MTLI_RangeCheckU16Inl(bool_T* p_result, const u16 test_value, const u16 value_min,
                                         const u16 value_max);

/**
 * Checks if an u32 is in given range. Limits are in range.
 */
void MTLI_RangeCheckU32(bool_T* p_result, const u32 test_value, const u32 value_min, const u32 value_max);
INLINE static void MTLI_RangeCheckU32Inl(bool_T* p_result, const u32 test_value, const u32 value_min,
                                         const u32 value_max);


#if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
INLINE static u32 MTLI_SqrtU32F32Inl(const u32 inp);
#endif /* #if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON) */
/* Include header containing functions to be inlined */
#include "mtliinle.h"

/** \endcond */

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLI_H */
