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

/** \file mtlifloat.h
 * \ingroup mtli
 * \brief MTLI Declarations
 */


#ifndef I_MTLIFLOAT_H
#define I_MTLIFLOAT_H

/* This header contains functions that shall be inlined. For inlining it is necessary that
 * the functions are contained in a header file and not in a source file.
 *
 * THE USAGE OF THIS FUNCTIONS IS PROHIBITED UNLESS THE MODULE WHERE THIS HEADER FILE
 * SHALL BE INCLUDED HAS THE EXPLICITE PERMISSION TO USE IT.
 *
 */

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"

#include "dstring.h"
#include <math.h>

#include "mtli.h"
#include "mtlifloat_types.h"

#ifdef __cplusplus
extern "C++"{
#include <cmath>
}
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
 * Calculates floating point single precision value of a sine or cosine value.
 */
INLINE static f32 MTLI_ConvSinCosToF32Inl( const si16 inp );

/**
 * Converts a floating point single precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 */
si32 MTLI_ConvF32ToSi32(const f32 inp);
INLINE static si32 MTLI_ConvF32ToSi32Inl(const f32 inp);

/**
 * Rounds the float number to integer. Returns float.
 */
f32 MTLI_RoundF32(const f32 x);
INLINE static f32 MTLI_RoundF32Inl(const f32 x);

/**
 * Rounding down for the float number.
 */
f32 MTLI_FloorF32(const f32 x);
INLINE static f32 MTLI_FloorF32Inl(const f32 x);

/**
 * Rounding up for the float number.
 */
f32 MTLI_CeilF32(const f32 x);
INLINE static f32 MTLI_CeilF32Inl(const f32 x);

/**
 * Converts a floating point single precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Does a proper rounding (Round half away from zero).
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 */
si32 MTLI_ConvRoundF32ToSi32(const f32 inp);
INLINE static si32 MTLI_ConvRoundF32ToSi32Inl(const f32 inp);

/**
 * Converts a floating point single precision value to a 16 bit signed integer.
 * Saturates if the result cannot be expressed in si16.
 * Does a proper rounding (Round half away from zero).
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 */
si16 MTLI_ConvRoundF32ToSi16(const f32 inp);
INLINE static si16 MTLI_ConvRoundF32ToSi16Inl(const f32 inp);

/**
 * Converts a floating point single precision value to a 8 bit signed integer.
 * Saturates if the result cannot be expressed in si8.
 * Does a proper rounding (Round half away from zero).
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 */
si8 MTLI_ConvRoundF32ToSi8(const f32 inp);
INLINE static si8 MTLI_ConvRoundF32ToSi8Inl(const f32 inp);

/**
 * Converts a floating point single precision value to a 32 bit unsigned integer.
 * Saturates if the result cannot be expressed in u32.
 * Does a proper rounding (Round half away from zero).
 * If input value is negative, saturates to zero.
 */
u32 MTLI_ConvRoundF32ToU32(const f32 inp);
INLINE static u32 MTLI_ConvRoundF32ToU32Inl(const f32 inp);

/**
 * Converts a floating point single precision value to a 16 bit unsigned integer.
 * Saturates if the result cannot be expressed in u16.
 * Does a proper rounding (Round half away from zero).
 * If input value is negative, saturates to zero.
 */
u16 MTLI_ConvRoundF32ToU16(const f32 inp);
INLINE static u16 MTLI_ConvRoundF32ToU16Inl(const f32 inp);

/**
 * Converts a floating point single precision value to a 8 bit unsigned integer.
 * Saturates if the result cannot be expressed in u8.
 * Does a proper rounding (Round half away from zero).
 * If input value is negative, saturates to zero.
 */
u8 MTLI_ConvRoundF32ToU8(const f32 inp);
INLINE static u8 MTLI_ConvRoundF32ToU8Inl(const f32 inp);

/**
 * Converts an input value in radian to an output value in degree.
 */
f32 MTLI_ConvRadToDeg(const f32 angle_rad);
INLINE static f32 MTLI_ConvRadToDegInl(const f32 angle_rad);

/**
 * Converts an input value in radian to an output value in degree from -180 to 180.
 */
f32 MTLI_ConvRadTo180Deg(const f32 angle_rad);
INLINE static f32 MTLI_ConvRadTo180DegInl(const f32 angle_rad);

/**
 * Converts an input value in degree to an output value in radian.
 */
f32 MTLI_ConvDegToRad(const f32 angle_deg);
INLINE static f32 MTLI_ConvDegToRadInl(const f32 angle_deg);
f64 MTLI_ConvDegToRadF64(const f64 angle_deg);
INLINE static f64 MTLI_ConvDegToRadF64Inl(const f64 angle_deg);

/**
 * Converts an input value in degree to an output value in u16.
 */
u16 MTLI_ConvDegToU16(const f32 angle_deg);
INLINE static u16 MTLI_ConvDegToU16Inl(const f32 angle_deg);

/**
 * Converts an input value in radian to an output value in u16.
 */
u16 MTLI_ConvRadToU16(const f32 angle_rad);
INLINE static u16 MTLI_ConvRadToU16Inl(const f32 angle_rad);
u16 MTLI_ConvRadF64ToU16(const f64 angle_rad);
INLINE static u16 MTLI_ConvRadF64ToU16Inl(const f64 angle_rad);

/**
 * Converts an input value in radian to an output value in si16.
 */
si16 MTLI_ConvRadToSi16(const f32 angle_rad);
INLINE static si16 MTLI_ConvRadToSi16Inl(const f32 angle_rad);

/**
 * Converts an input value in u16 to an output value in radian.
 */
f32 MTLI_ConvU16ToRad(const u16 angle_u16);
INLINE static f32 MTLI_ConvU16ToRadInl(const u16 angle_u16);

/**
 * Converts an input value in u16 to an output value in degree.
 */
f32 MTLI_ConvU16ToDeg(const u16 angle_u16);
INLINE static f32 MTLI_ConvU16ToDegInl(const u16 angle_u16);

/**
 * Calculates the value of an input radian value in the range -pi to pi.
 */
f32 MTLI_GetRadInRange(const f32 angle_rad);
INLINE static f32 MTLI_GetRadInRangeInl(const f32 angle_rad);

/**
 * Determines the arc tangent value in floating point single precision expression.
 */
f32 MTLI_AtanF32Rad(const f32 inp);
INLINE static f32 MTLI_AtanF32RadInl(const f32 inp);

/**
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 * If both inputs inp_y and inp_x belong to [- MTLI_F32_EPSILON, MTLI_F32_EPSILON] the function returns 0
 */
f32 MTLI_Atan2F32Rad(const f32 inp_y, const f32 inp_x);
INLINE static f32 MTLI_Atan2F32RadInl(const f32 inp_y, const f32 inp_x);

/**
 * Determines the cosine value of an input angle value.
 */
f32 MTLI_CosF32( const u16 inp );
f32 MTLI_CosFastF32( const u16 inp );
f32 MTLI_CosF32Rad(const f32 inp);
INLINE static f32 MTLI_CosF32Inl( const u16 inp );
INLINE static f32 MTLI_CosFastF32Inl( const u16 inp );
INLINE static f32 MTLI_CosF32RadInl(const f32 inp);

/**
 * Determines the sine value of an input angle value.
 */
f32 MTLI_SinF32( const u16 inp );
f32 MTLI_SinFastF32( const u16 inp );
f32 MTLI_SinF32Rad(const f32 inp);
INLINE static f32 MTLI_SinF32Inl( const u16 inp );
INLINE static f32 MTLI_SinFastF32Inl( const u16 inp );
INLINE static f32 MTLI_SinF32RadInl(const f32 inp);

/**
 * Determines the sine and cosine value of an input angle value.
 */
void MTLI_SinCosF32(const u16 inp, f32 *out_sin, f32 *out_cos);
void MTLI_SinCosFastF32(const u16 inp, f32 *out_sin, f32 *out_cos);
void MTLI_SinCosF32Rad(const f32 inp, f32 *out_sin, f32 *out_cos);
INLINE static void MTLI_SinCosF32Inl(const u16 inp, f32 *out_sin, f32 *out_cos);
INLINE static void MTLI_SinCosFastF32Inl(const u16 inp, f32 *out_sin, f32 *out_cos);
INLINE static void MTLI_SinCosF32RadInl(const f32 inp, f32 *out_sin, f32 *out_cos);

/**
 * Determines the tangent value of an input radian in floating point single precision expression.
 */
f32 MTLI_TanF32Rad(const f32 inp);
INLINE static f32 MTLI_TanF32RadInl(const f32 inp);

/**
 * Determines the arc cosine value of an input value.
 */
bool_T MTLI_AcosF32Rad(f32 *p_acos, const f32 inp);
INLINE static bool_T MTLI_AcosF32RadInl(f32 *p_acos, const f32 inp);

/**
 * Determines the arc sine value of an input value.
 */
bool_T MTLI_AsinF32Rad(f32 *p_asin, const f32 inp);
INLINE static bool_T MTLI_AsinF32RadInl(f32 *p_asin, const f32 inp);

/**
 * Determines the absolute value of a floating point single precision value.
 */
f32 MTLI_AbsF32(const f32 inp);
INLINE static f32 MTLI_AbsF32Inl(const f32 inp);

/**
 * Checks if a number in single precision floating point representation is zero.
 * Returns TRUE if the absolute value of the number is less than or equal to MTLI_F32_EPSILON.
 * Returns FALSE otherwise.
 */
bool_T MTLI_IsZeroF32(const f32 inp);
INLINE static bool_T MTLI_IsZeroF32Inl(const f32 inp);

/**
 * Determines the square root of a floating point single precision input value.
 * In case of an input value smaller than zero, an error trace is activated,
 * the output pointer is set to 0 and the function returns FALSE.
 * Otherwise, the result is stored in the output pointer and the function returns TRUE.
 */
bool_T MTLI_SqrtF32(f32* p_sqrt, const f32 inp);
INLINE static bool_T MTLI_SqrtF32Inl(f32* p_sqrt, const f32 inp);

/**
 * Returns maximum of two provided values
 */
f32 MTLI_MaxF32(const f32 inp_a, const f32 inp_b);
INLINE static f32 MTLI_MaxF32Inl(const f32 inp_a, const f32 inp_b);

/**
 * Returns minimum of two provided values
 */
f32 MTLI_MinF32(const f32 inp_a, const f32 inp_b);
INLINE static f32 MTLI_MinF32Inl(const f32 inp_a, const f32 inp_b);

/**
 * Returns TRUE if two provided values are equal (with epsilon precision)
 */
bool_T MTLI_IsEqualF32(const f32 inp_a, const f32 inp_b, const f32 epsilon);
INLINE static bool_T MTLI_IsEqualF32Inl(const f32 inp_a, const f32 inp_b, const f32 epsilon);

/**
 * Converts f32 value to 8 bit unsigned integer. Floor version.
 */
u8 MTLI_ConvFloorF32ToU8(const f32 inp);
INLINE static u8 MTLI_ConvFloorF32ToU8Inl(const f32 inp);

/**
 * Converts f32 value to 16 bit unsigned integer. Floor version.
 */
u16 MTLI_ConvFloorF32ToU16(const f32 inp);
INLINE static u16 MTLI_ConvFloorF32ToU16Inl(const f32 inp);

/**
 * Converts f32 value to 32 bit unsigned integer. Floor version.
 */
u32 MTLI_ConvFloorF32ToU32(const f32 inp);
INLINE static u32 MTLI_ConvFloorF32ToU32Inl(const f32 inp);

/**
 * Converts f32 value to 8 bit signed integer. Floor version.
 */
si8 MTLI_ConvFloorF32ToSi8(const f32 inp);
INLINE static si8 MTLI_ConvFloorF32ToSi8Inl(const f32 inp);

/**
 * Converts f32 value to 16 bit signed integer. Floor version.
 */
si16 MTLI_ConvFloorF32ToSi16(const f32 inp);
INLINE static si16 MTLI_ConvFloorF32ToSi16Inl(const f32 inp);

/**
 * Converts f32 value to 32 bit signed integer. Floor version.
 */
si32 MTLI_ConvFloorF32ToSi32(const f32 inp);
INLINE static si32 MTLI_ConvFloorF32ToSi32Inl(const f32 inp);

/**
 * Converts f32 value to 8 bit unsigned integer. Ceil version.
 */
u8 MTLI_ConvCeilF32ToU8(const f32 inp);
INLINE static u8 MTLI_ConvCeilF32ToU8Inl(const f32 inp);

/**
 * Converts f32 value to 16 bit unsigned integer. Ceil version.
 */
u16 MTLI_ConvCeilF32ToU16(const f32 inp);
INLINE static u16 MTLI_ConvCeilF32ToU16Inl(const f32 inp);

/**
 * Converts f32 value to 32 bit unsigned integer. Ceil version.
 */
u32 MTLI_ConvCeilF32ToU32(const f32 inp);
INLINE static u32 MTLI_ConvCeilF32ToU32Inl(const f32 inp);

/**
 * Converts f32 value to 8 bit signed integer. Ceil version.
 */
si8 MTLI_ConvCeilF32ToSi8(const f32 inp);
INLINE static si8 MTLI_ConvCeilF32ToSi8Inl(const f32 inp);

/**
 * Converts f32 value to 16 bit signed integer. Ceil version.
 */
si16 MTLI_ConvCeilF32ToSi16(const f32 inp);
INLINE static si16 MTLI_ConvCeilF32ToSi16Inl(const f32 inp);

/**
 * Converts f32 value to 32 bit signed integer. Ceil version.
 */
si32 MTLI_ConvCeilF32ToSi32(const f32 inp);
INLINE static si32 MTLI_ConvCeilF32ToSi32Inl(const f32 inp);

/**
 * Returns absolute difference between provided values. In case of out of range result, it is saturated to MTLI_F32_MAX
 */
f32 MTLI_AbsSatDiffF32(const f32 inp_a, const f32 inp_b);
INLINE static f32 MTLI_AbsSatDiffF32Inl(const f32 inp_a, const f32 inp_b);

/**
 * Checks whether input is f32 NaN value
 */
bool_T MTLI_IsNanF32(const f32 inp_a);
INLINE static bool_T MTLI_IsNanF32Inl(const f32 inp_a);

/**
 * Checks if an input value is in between an upper and a lower limit (returns TRUE and FALSE).
 * If not saturates the value to the upper or lower boundary.
 * If input value is NaN, return value is FALSE and value is not modified
 */
bool_T MTLI_LimitF32(f32* p_value, const f32 lower, const f32 upper);
INLINE static bool_T MTLI_LimitF32Inl(f32* p_value, const f32 lower, const f32 upper);

/**
 * Saturates input f32 value.
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of val = +-MTLI_F32_MAX, the value remains unchanged and the function returns FALSE.
 * In case of underflow and -MTLI_F32_MIN < val < -0.0F, the result is -0.0F and the function returns TRUE.
 * In case of underflow and +0.0F < val < MTLI_F32_MIN, the result is +0.0F and the function returns TRUE.
 * Otherwise, the result remains the same and the function returns TRUE.
 */
bool_T MTLI_SaturateF32(f32 *p_res, const f32 val);
INLINE static bool_T MTLI_SaturateF32Inl(f32 *p_res, const f32 val);
bool_T MTLI_SaturateF64(f64 *p_res, const f64 val);
INLINE static bool_T MTLI_SaturateF64Inl(f64 *p_res, const f64 val);

/**
 * Calculates the square of an input f32 value.
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE.
 * In case of underflow, the result is saturated to +0.0F and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_SquareF32(f32 *p_result, const f32 base);
INLINE static bool_T MTLI_SquareF32Inl(f32 *p_result, const f32 base);

/**
 * Calculates the value raised to the power.
 * The result is stored in the output pointer.
 * In case of negative base and non-integer exponent (exception FE_INVALID),
 * the result remains unchanged and the function returns FALSE.
 * In case of base equal to zero and negative exponent (exception FE_DIVBYZERO),
 * the result remains unchanged and the function returns FALSE.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE.
 * In case of underflow, the result is saturated towards zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_PowF32(f32 *p_result, const f32 base, const f32 exponent);
INLINE static bool_T MTLI_PowF32Inl(f32 *p_result, const f32 base, const f32 exponent);

/**
 * Calculates the number e raised to the power.
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE.
 * In case of underflow, the result is saturated towards zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_ExpF32(f32 *p_result, const f32 x);
INLINE static bool_T MTLI_ExpF32Inl(f32 *p_result, const f32 x);

/**
 * Calculates the value of a cubic polynomial in a point x
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE.
 * In case of underflow, the result is saturated towards zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_EvalPoly3rdDegF32(f32 *p_result, const struct MTLI_cubic_polynomial_f32_S* const polynomial, const f32 x);

/**
 * Calculates the value of the derivative of a cubic polynomial in a point x
 * The result is stored in the output pointer.
 * In case of overflow, the result is saturated and the function returns FALSE.
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE.
 * In case of underflow, the result is saturated towards zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_EvalDerivPoly3rdDegF32(f32 *p_result, const struct MTLI_cubic_polynomial_f32_S* const polynomial,
                                   const f32 x);

/**
 * Calculates the natural logarithm of the value.
 * The result is stored in the output pointer.
 * In case of the provided value is less than zero, the result is set to zero and the function returns FALSE.
 * In case of the provided value is equal to zero, the result is set to -MTLI_F32_MAX and the function returns FALSE.
 * In case of an overflow in the result, the result is saturated and the function returns FALSE.
 * In case of an underflow in the result, the result is set to zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_LogF32(f32 *p_result, const f32 x);
INLINE static bool_T MTLI_LogF32Inl(f32 *p_result, const f32 x);

/**
 * Calculates the floating point remainder value of the division x by y.
 * The result is stored in the output pointer.
 * In case of the provided dividend is positive or negative infinity, the result is set to zero
 * and the function returns FALSE.
 * In case of the provided divisor is zero, the result is set to zero and the function returns FALSE.
 * In case of an overflow in the result, the result is saturated and the function returns FALSE.
 * In case of an underflow in the result, the result is set to zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 */
bool_T MTLI_FmodF32(f32 *p_result, const f32 x, const f32 y);
INLINE static bool_T MTLI_FmodF32Inl(f32 *p_result, const f32 x, const f32 y);
bool_T MTLI_FmodF64(f64 *p_result, const f64 x, const f64 y);
INLINE static bool_T MTLI_FmodF64Inl(f64 *p_result, const f64 x, const f64 y);

/**
 * Checks if a f32 is in given range. Limits are in range.
 */
void MTLI_RangeCheckF32(bool_T* p_result, const f32 test_value, const f32 value_min, const f32 value_max);
INLINE static void MTLI_RangeCheckF32Inl(bool_T* p_result, const f32 test_value, const f32 value_min,
                                         const f32 value_max);

/**
 * Multiplies unsigned values fac_a and fac_b, divides the product by unsigned div_c and saturates.
 * In case of overflow:
 *   - limits the result to u32 limits
 *   - returned flag is equal FALSE. \n
 * In case of division by zero:
 *   - an error trace is activated, \n
 *   - result is equal 0 \n
 *   - returned flag is equal FALSE \n
 */
bool_T MTLI_MulDivSatU32Fast(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c);
INLINE static bool_T MTLI_MulDivSatU32FastInl(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c);

/**
 * Multiplies signed values fac_a and fac_b, divides the product by signed div_c and saturates.
 * In case of overflow:
 *   - limits the result to si32 limits
 *   - returned flag is equal FALSE. \n
 * In case of division by zero:
 *   - an error trace is activated, \n
 *   - result is equal 0 \n
 *   - returned flag is equal FALSE \n
 */
bool_T MTLI_MulDivSatSi32Fast(si32 *p_res_div, const si32 fac_a, const si32 fac_b, const si32 div_c);
INLINE static bool_T MTLI_MulDivSatSi32FastInl(si32 *p_res_div, const si32 fac_a, const si32 fac_b, const si32 div_c);

/**
* The function calculates the root of linear equation (ax + b = 0)
*/
bool_T MTLI_LinearRootF32(const f32 a_coef, const f32 b_coef, f32* const p_root);

/**
* The function calculates the REAL roots of quadratic equation.
*/
bool_T MTLI_QuadRealRootsF32(const f32 a_coef, const f32 b_coef, const f32 c_coef, f32* const p_root1,
                             f32* const p_root2);

/**
* The function calculates the REAL roots of cubic equation.
*/
bool_T MTLI_CubicRealRootsF32(const struct MTLI_cubic_polynomial_f32_S* const p_pol,
                                struct MTLI_real_roots_f32_S* p_roots);

/**
 * **************************************************************************************
 * MTLI02Lookup: Look-Up functionalities
 * **************************************************************************************
 */

/**
* \addtogroup mtli_look_up
* \{
*/

/**
 * Returns the numbers of the data points left and right
 * beneath the searched input value.
 */
void MTLI_BinSearchF32(const f32 inp, const f32* p_inp_data,
    u16* p_dp_no_l, u16* p_dp_no_r, const u16 cnt_dp);

/**
 * Interpolates an Y-value between two given (X,Y) points.
 */
f32 MTLI_InterpolateF32(const f32 x_val,
    const f32 x1, const f32 x2, const f32 y1, const f32 y2);

/**
 * Determines the Y-value corresponding to an input X-value
 * on a curve determined by representative (X,Y) points.
 */
f32 MTLI_LookUpF32(const f32 x_val, const f32 p_x_data[],
    const f32 p_y_data[], const u16 cnt_data_point);
INLINE static f32 MTLI_LookUpF32Inl(const f32 x_val, const f32 p_x_data[],
    const f32 p_y_data[], const u16 cnt_data_point);

/**
 * Determines the sign of an f32 input value.
 * Returns -1 if the input value is negative.
 * Returns 0 if the input value is null.
 * Returns 1 if the input value is positive.
 */
f32 MTLI_SignF32(const f32 inp);
INLINE static f32 MTLI_SignF32Inl( const f32 inp );

/**
* \}
*/

/** \endcond */

/******************************************************************************/
/*   Definitions needed for internal use of inlined functions of mtlifloat.c  */
/******************************************************************************/

#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)

/**
 * Calculates the absolute value of a floating point single precision input value
 *
 * \param[in]  val  Input floating point single precision input value
 * \return  Absolute value of an input value
 *
 * \requirements
 * \req{SwDD_SUPP, 1216}
 * \verification
 * \vsoft
 */
asm volatile f32 asmAbsF(f32 val)
{
 !"r3"
% reg val
  efsabs r3, val
}

/**
 * Calculates the square root of a floating point single precision input value
 *
 * \param[in]  val  Input floating point single precision input value
 * \return  Square root of an input value
 *
 * \requirements
 * \req{SwDD_SUPP, 1215}
 * \verification
 * \vsoft
 */
asm volatile f32 asmFsqrtF(f32 val)
{
 !"r3"
% reg val
  efssqrt r3, val
}

/**
 * Converts floating point single precision to signed integer and rounds towards zero
 *
 * \param[in]  val  Input floating point single precision input value
 * \return  Signed integer rounded towards zero
 *
 * \requirements
 * \req{SwDD_SUPP, 1236}
 * \verification
 * \vsoft
 */
asm volatile si32 asmFtSIz(f32 val)
{
 !"r3"
% reg val
  efsctsiz r3, val
}

/**
 * Converts floating point single precision to signed integer
 *
 * \param[in]  val  Input floating point single precision input value
 * \return  Signed integer not rounded
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
asm volatile si32 asmFtSI(f32 val)
{
 !"r3"
% reg val
  efsctsi r3, val
}

#endif /* #if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON) */


/**
 * Calculates floating point single precision value of a sine or cosine value.
 *
 * \param[in]      inp  Sine or cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         Floating point result, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Calculates floating point single precision value of a sine or cosine value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvSinCosToF32Inl( const si16 inp )
{
    f32 result;

    result = (f32)inp;
    result /= (f32)MTLI_RES_SINCOS;

    return result;
}

/**
 * Calculates floating point single precision value of a sine or cosine value.
 *
 * \param[in]      inp  Sine or cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         Floating point result, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Calculates floating point single precision value of a sine or cosine value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f64 MTLI_ConvSinCosToF64Inl( const si16 inp )
{
    f64 result;

    result = (f64)inp;
    result /= (f64)MTLI_RES_SINCOS;

    return result;
}


/**
 * Converts a floating point f64 precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts a floating point f64 precision value to a 32 bit signed integer. \n
 * Saturates if the result cannot be expressed in si32. \n
 * Rounds towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1236}
 * \verification
 * \vsoft
 */
si32 MTLI_ConvF64ToSi32(const f64 inp);

/**
 * Determines the absolute value of a floating point f64 precision value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 1.7976931348623157e+308]
 *
 * \details
 * Determines the absolute value of a floating point f64 precision value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1234}
 * \verification
 * \vsoft
 */
f64 MTLI_AbsF64(const f64 inp);

/**
 * Determines the square root of a floating point f64 precision input value.
 * In case of an input value smaller than zero, an error trace is activated,
 * the output pointer is set to 0 and the function returns FALSE.
 * Otherwise, the result is stored in the output pointer and the function returns TRUE.
 *
 * \param[out]     p_sqrt  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 1.7976931348623157e+308]
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return         Flag for error detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Determines the square root value of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1215}
 * \verification
 * \vsoft
 */
bool_T MTLI_SqrtF64(f64* p_sqrt, const f64 inp);

/**
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \param[in]      inp_y  Y-value of the input point., Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \param[in]      inp_x  X-value of the input point., Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return         Arc tangent value, Unit: rad, Resolution: N/A, Range: [-pi, pi[
 *
 * \details
 * If both inputs inp_y and inp_x belong to [-MTLI_F64_SMALLEST_SUBNORMAL, MTLI_F64_SMALLEST_SUBNORMAL] the function returns 0 \n
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
f64 MTLI_Atan2F64Rad(const f64 inp_y, const f64 inp_x);

/**
 * Determines the cosine value of an input radian in floating point f64 precision expression.
 *
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return         Cosine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input radian in floating point f64 precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
f64 MTLI_CosF64Rad(const f64 inp);

/**
 * Determines the sine and cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value in floating point f64 precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
void MTLI_SinCosF64(const u16 inp, f64 *out_sin, f64 *out_cos);

/**
 * Checks if a number in f64 precision floating point representation is zero.
 *
 * \param[in]     inp   first number, Unit: N/A, Resolution: N/A, Range: [-1.7976931348623157e+308, 1.7976931348623157e+308]
 * \return        result, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Checks if a number in f64 precision floating point representation is zero. \n
 * Returns TRUE if the absolute value of the number is less than or equal to MTLI_F64_SMALLEST_SUBNORMAL. \n
 * Returns FALSE otherwise.
 *
 * \requirements
 * \req{SwDD_SUPP, 1232}
 * \verification
 * \vsoft
 */
bool_T MTLI_IsZeroF64(const f64 inp);

/******************************************************************************/
/*                      To be inlined conversion functions                    */
/******************************************************************************/

/**
 * Converts a floating point single precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 32 bit signed integer. \n
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1236}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_ConvF32ToSi32Inl(const f32 inp)
{
    si32 conv_res;

#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
    conv_res = asmFtSIz(inp);
#else
    if(inp >= MTLI_SI32_MAX_F32)
    {
        conv_res = SI32_MAX;
    }
    else if(inp <= MTLI_SI32_MIN_F32)
    {
        conv_res = SI32_MIN;
    }
    else
    {
        conv_res = (si32)inp;
    }
#endif

     return conv_res;
}

/**
 * Converts a floating point single precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 32 bit signed integer. \n
 * Saturates if the result cannot be expressed in si32.
 * Rounds towards zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1236}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_ConvF64ToSi32Inl(const f64 inp)
{
    si32 conv_res;
#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
    conv_res = asmFtSIz(inp);
#else
    if(inp >= MTLI_SI32_MAX_F64)
    {
        conv_res = SI32_MAX;
    }
    else if(inp <= MTLI_SI32_MIN_F64)
    {
        conv_res = SI32_MIN;
    }
    else
    {
        conv_res = (si32)inp;
    }
#endif

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 32 bit signed integer.
 * Saturates if the result cannot be expressed in si32.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 32 bit signed integer. \n
 * Saturates if the result cannot be expressed in si32. \n
 * Does a proper rounding (Round half away from zero). \n
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_ConvRoundF32ToSi32Inl(const f32 inp)
{
    si32 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if (inp >= MTLI_SI32_MAX_F32)
    {
        conv_res = SI32_MAX;
    }
    else if(inp <= MTLI_SI32_MIN_F32)
    {
        conv_res = SI32_MIN;
    }
    else if((inp >= MTLI_F32_MIN_INT_VALUE) || (inp <= -MTLI_F32_MIN_INT_VALUE))
    {
        conv_res = (si32)inp;
    }
    else
    {
        if (inp >= 0.0F)
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si32)(inp + 0.5F);
        }
        else
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si32)(inp - 0.5F);
        }
    }

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 16 bit signed integer.
 * Saturates if the result cannot be expressed in si16.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 16 bit signed integer. \n
 * Saturates if the result cannot be expressed in si16. \n
 * Does a proper rounding (Round half away from zero). \n
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_ConvRoundF32ToSi16Inl(const f32 inp)
{
    si16 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if (inp >= MTLI_SI16_MAX_F32)
    {
        conv_res = SI16_MAX;
    }
    else if (inp <= MTLI_SI16_MIN_F32)
    {
        conv_res = SI16_MIN;
    }
    else
    {
        if (inp >= 0.0F)
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si16)(inp + 0.5F);
        }
        else
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si16)(inp - 0.5F);
        }
    }

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 8 bit signed integer.
 * Saturates if the result cannot be expressed in si8.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 8 bit signed integer. \n
 * Saturates if the result cannot be expressed in si8. \n
 * Does a proper rounding (Round half away from zero). \n
 * If FLT_ROUNDS does not equal default rounding mode for IEEE 754 (FE_TONEAREST),
 * the result may differ by 1 from input rounded half away from zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_ConvRoundF32ToSi8Inl(const f32 inp)
{
    si8 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if( inp >= MTLI_SI8_MAX_F32)
    {
        conv_res = SI8_MAX;
    }
    else if (inp <= MTLI_SI8_MIN_F32)
    {
        conv_res = SI8_MIN;
    }
    else
    {
        if (inp >= 0.0F)
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si8)(inp + 0.5F);
        }
        else
        {
            /** The result of float-point addition use rounding due to current rounding mode
              * if it cannot be exactly represented in f32
              * Then casting to integer use rounding toward zero
              */
            conv_res = (si8)(inp - 0.5F);
        }
    }

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 32 bit unsigned integer.
 * Saturates if the result cannot be expressed in u32.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U32_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 32 bit unsigned integer. \n
 * Saturates if the result cannot be expressed in u32. \n
 * Does a proper rounding (Round half away from zero). \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_ConvRoundF32ToU32Inl(const f32 inp)
{
    u32 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if (inp >= MTLI_U32_MAX_F32)
    {
        conv_res = U32_MAX;
    }
    else if (inp <= 0.0F)
    {
        conv_res = 0;
    }
    else if (inp >= MTLI_F32_MIN_INT_VALUE)
    {
        conv_res = (u32)inp;
    }
    else
    {
        /** The result of float-point addition use rounding due to current rounding mode
         * if it cannot be exactly represented in f32
         * Then casting to integer use rounding toward zero
         */
        conv_res = (u32)(inp + 0.5F);
    }

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 16 bit unsigned integer.
 * Saturates if the result cannot be expressed in u16.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U16_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 16 bit unsigned integer. \n
 * Saturates if the result cannot be expressed in u16. \n
 * Does a proper rounding (Round half away from zero). \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvRoundF32ToU16Inl(const f32 inp)
{
    u16 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if (inp >= MTLI_U16_MAX_F32)
    {
        conv_res = U16_MAX;
    }
    else if (inp <= 0.0F)
    {
        conv_res = 0;
    }
    else
    {
        /** The result of float-point addition use rounding due to current rounding mode
         * if it cannot be exactly represented in f32
         * Then casting to integer use rounding toward zero
         */
        conv_res = (u16)(inp + 0.5F);
    }

    return conv_res;
}

/**
 * Converts a floating point single precision value to a 8 bit unsigned integer.
 * Saturates if the result cannot be expressed in u8.
 * Does a proper rounding.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U8_MAX]
 *
 * \details
 * Converts a floating point single precision value to a 8 bit unsigned integer. \n
 * Saturates if the result cannot be expressed in u8. \n
 * Does a proper rounding (Round half away from zero). \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1222}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_ConvRoundF32ToU8Inl(const f32 inp)
{
    u8 conv_res;

    /** In the case A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON Assembler code asmFtSI is not used.
     * The reason of it is that function asmFtSI calls function efsctsi.
     * The result of function efsctsi depends on the current rounding mode.
     * The current rounding mode may define rounding to zero instead of floor rounding.
     */

    if (inp >= MTLI_U8_MAX_F32)
    {
        conv_res = U8_MAX;
    }
    else if (inp <= 0.0F)
    {
        conv_res = 0;
    }
    else
    {
        /** The result of float-point addition use rounding due to current rounding mode
         * if it cannot be exactly represented in f32
         * Then casting to integer use rounding toward zero
         */
        conv_res = (u8)(inp + 0.5F);
    }

    return conv_res;
}

/**
 * Converts an input value in radian to an output value in degree.
 *
 * \param[in]      angle_rad  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: deg, Resolution: N/A, Range: [0, 360[
 *
 * \details
 * Converts an input value in radian to an output value in degree.
 * If there are some overflows in the calculations, the function will return MTLI_F32_MAX
 *
 * \requirements
 * \req{SwDD_SUPP, 1226}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvRadToDegInl(const f32 angle_rad)
{
    f32 angle_deg = MTLI_F32_MAX;

    f32 angle_in_rad;
    const f32 tmp_angle = (angle_rad * MTLI_180DEG_F32) * MTLI_INV_PI_F32;

    /*
     * The angle in deegres is calculated by MTLI_FmodF32
     * Also, it should be in range [0; MTLI_360DEG_F32[
     */
    if (TRUE == MTLI_FmodF32(&angle_in_rad, tmp_angle, MTLI_360DEG_F32))
    {
        angle_deg = (angle_in_rad < 0.0F) ? (angle_in_rad + MTLI_360DEG_F32) : angle_in_rad;
    }

    return angle_deg;
}

/**
 * Converts an input value in radian to an output value in degree.
 *
 * \param[in]      angle_rad  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: deg, Resolution: N/A, Range: [-180, 180[
 *
 * \details
 * Converts an input value in radian to an output value in degree.
 * If there are some overflows in the calculations, the function will return MTLI_F32_MAX
 *
 * \requirements
 * \req{SwDD_SUPP, 1226}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvRadTo180DegInl(const f32 angle_rad)
{
    f32 angle_deg = MTLI_F32_MAX;

    f32 angle_in_rad;
    f32 tmp_angle = (angle_rad * MTLI_180DEG_F32) * MTLI_INV_PI_F32;

    if (TRUE == MTLI_FmodF32(&angle_in_rad, tmp_angle, MTLI_360DEG_F32))
    {
        angle_deg = angle_in_rad;

        if (angle_deg > MTLI_180DEG_F32)
        {
            angle_deg -= MTLI_360DEG_F32;
        }
        else if (angle_deg < -MTLI_180DEG_F32)
        {
            angle_deg += MTLI_360DEG_F32;
        }
        else
        {
             /* MISRA COVERAGE */
        }
    }

    return angle_deg;
}

/**
 * Converts an input value in degree to an output value in radian.
 *
 * \param[in]      angle_deg  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: rad, Resolution: N/A, Range: [-pi, pi]
 *
 * \details
 * Converts an input value in degree to an output value in radian.
 * If there are some overflows in the calculations, the function will return MTLI_F32_MAX
 *
 * \requirements
 * \req{SwDD_SUPP, 1226}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvDegToRadInl(const f32 angle_deg)
{
    f32 angle_rad = MTLI_F32_MAX;

    f32 angle_in_deg;
    f32 tmp_angle = (angle_deg * MTLI_PI_F32) * MTLI_INV_180DEG_F32;

    if (TRUE == MTLI_FmodF32(&angle_in_deg, tmp_angle, MTLI_PI_F32 * 2.0F))
    {
        angle_rad = angle_in_deg;

        if (angle_rad > MTLI_PI_F32)
        {
            angle_rad -= (MTLI_PI_F32 * 2.0F);
        }
        else if (angle_rad < -MTLI_PI_F32)
        {
            angle_rad += (MTLI_PI_F32 * 2.0F);
        }
        else
        {
             /* MISRA COVERAGE */
        }
    }

    return angle_rad;
}

/**
 * \brief Converts an angle from degrees to a u16 representation.
 *
 * \param[in] angle_deg Angle in degrees.
 * \return u16 representation of the angle.
 * 
 * \details
 * This function converts an angle given in degrees to its equivalent
 * representation in u16 format. It first converts the angle from
 * degrees to radians and then converts the radian value to the u16 format.
 */
INLINE static u16 MTLI_ConvDegToU16Inl(const f32 angle_deg)
{
    return MTLI_ConvRadToU16Inl(MTLI_ConvDegToRadInl(angle_deg));
}

/**
 * Converts an input value in degree to an output value in radian.
 *
 * \param[in]      angle_deg  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: rad, Resolution: N/A, Range: [-pi, pi]
 *
 * \details
 * Converts an input value in degree to an output value in radian.
 * If there are some overflows in the calculations, the function will return MTLI_F64_MAX
 *
 * \requirements
 * \req{SwDD_SUPP, 1226}
 * \verification
 * \vsoft
 */
INLINE static f64 MTLI_ConvDegToRadF64Inl(const f64 angle_deg)
{
    f64 angle_rad = MTLI_F64_MAX;

    f64 angle_in_deg;
    f64 tmp_angle = (angle_deg * MTLI_PI_F64) * MTLI_INV_180DEG_F64;

    if (TRUE == MTLI_FmodF64(&angle_in_deg, tmp_angle, MTLI_PI_F64 * 2.0))
    {
        angle_rad = angle_in_deg;

        if (angle_rad > MTLI_PI_F64)
        {
            angle_rad -= (MTLI_PI_F64 * 2.0);
        }
        else if (angle_rad < -MTLI_PI_F64)
        {
            angle_rad += (MTLI_PI_F64 * 2.0);
        }
        else
        {
             /* MISRA COVERAGE */
        }
    }

    return angle_rad;
}

/**
 * Converts an input value in radian to an output value in u16.
 *
 * \param[in]      angle_rad  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 *
 * \details
 * Converts an input value in radian to an output value in u16.
 *
 * \requirements
 * \req{SwDD_SUPP, 1227}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvRadToU16Inl(const f32 angle_rad)
{
    f32 temp_ang;
    f32 fmod_value;
    u16 ret_ang = 0;
    bool_T fmod_result;

    temp_ang = (angle_rad * MTLI_180DEG_U32INF32) * MTLI_INV_PI_F32;

    fmod_result = MTLI_FmodF32(&fmod_value, temp_ang, MTLI_360DEG_U32INF32);

    if (TRUE == fmod_result)
    {
        temp_ang = fmod_value;

        if (temp_ang >= 0.0F)
        {
            ret_ang = (u16)temp_ang;
        }
        else
        {
            /* Negative result -> convert to positive */
            temp_ang += MTLI_360DEG_U32INF32;
            ret_ang = (u16)temp_ang;
        }
    }

    return ret_ang;
}

/**
 * Converts an input value in radian to an output value in u16.
 *
 * \param[in]      angle_rad  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 *
 * \details
 * Converts an input value in radian to an output value in u16.
 *
 * \requirements
 * \req{SwDD_SUPP, 1227}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvRadF64ToU16Inl(const f64 angle_rad)
{
    f64 temp_ang;
    f64 fmod_value;
    u16 ret_ang = 0;
    bool_T fmod_result;

    temp_ang = (angle_rad * MTLI_180DEG_U32INF64) * MTLI_INV_PI_F64;

    fmod_result = MTLI_FmodF64(&fmod_value, temp_ang, MTLI_360DEG_U32INF64);

    if (TRUE == fmod_result)
    {
        temp_ang = fmod_value;

        if (temp_ang >= 0.0)
        {
            ret_ang = (u16)temp_ang;
        }
        else
        {
            /* Negative result -> convert to positive */
            temp_ang += MTLI_360DEG_U32INF64;
            ret_ang = (u16)temp_ang;
        }
    }

    return ret_ang;
}

/**
 * Converts an input value in radian to an output value in si16.
 *
 * \param[in]      angle_rad  Input angle, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: deg, Resolution: 360/65536, Range: [-180, 180[
 *
 * \details
 * Converts an input value in radian to an output value in si16.
 *
 * \requirements
 * \req{SwDD_SUPP, 1229}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_ConvRadToSi16Inl(const f32 angle_rad)
{
    u16 temp_ang;

    temp_ang = MTLI_ConvRadToU16Inl(angle_rad);

    return MTLI_ConvAngU16ToSi16Inl(temp_ang);
}

/**
 * Converts an input value in u16 to an output value in radian.
 *
 * \param[in]      angle_u16  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         result, Unit: rad, Resolution: N/A, Range: [0, 2*pi[
 *
 * \details
 * Converts an input value in u16 to an output value in radian.
 *
 * \requirements
 * \req{SwDD_SUPP, 1227}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvU16ToRadInl(const u16 angle_u16)
{
    return ((f32)angle_u16 * MTLI_PI_F32) * MTLI_INV_180DEG_U32INF32;
}

/**
 * Converts an input value in u16 to an output value in degree.
 *
 * \param[in]      angle_u16  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         result, Unit: deg, Resolution: N/A, Range: [0, 360[
 *
 * \details
 * Converts an input value in u16 to an output value in degree.
 *
 * \requirements
 * \req{SwDD_SUPP, 1228}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_ConvU16ToDegInl(const u16 angle_u16)
{
    return ((f32)angle_u16 * MTLI_180DEG_F32) * MTLI_INV_180DEG_U32INF32;
}

/**
 * Calculates the value of an input radian value in the range -pi to pi.
 *
 * \param[in]      angle_rad  Input angle, Unit: rad, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         result, Unit: rad, Resolution: N/A, Range: [-pi, pi[
 *
 * \details
 * Calculates the value of an input radian value in the range -pi to pi.
 *
 * \requirements
 * \req{SwDD_SUPP, 1230}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_GetRadInRangeInl(const f32 angle_rad)
{
    f32 ret_angle = 0.0F;
    f32 fmod_value;
    bool_T fmod_result;

    fmod_result = MTLI_FmodF32(&fmod_value, angle_rad, MTLI_PI_F32 * 2.0F);

    if (TRUE == fmod_result)
    {
        ret_angle = fmod_value;

        if (ret_angle >= MTLI_PI_F32)
        {
            ret_angle -= (MTLI_PI_F32 * 2.0F);
        }
        else if (ret_angle < -MTLI_PI_F32)
        {
            ret_angle += (MTLI_PI_F32 * 2.0F);
        }
        else
        {
             /* MISRA COVERAGE */
        }
    }

    return ret_angle;
}


/******************************************************************************/
/*                 To be inlined trigonometrical functions                    */
/******************************************************************************/

/**
 * Determines the arc tangent value in floating point single precision expression.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Arc tangent value, Unit: rad, Resolution: N/A, Range: ]-pi/2, pi/2[
 *
 * \details
 * Determines the arc tangent value in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_AtanF32RadInl(const f32 inp)
{
    return atanf(inp);
}

/**
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \param[in]      inp_y  Y-value of the input point., Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[in]      inp_x  X-value of the input point., Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Arc tangent value, Unit: rad, Resolution: N/A, Range: [-pi, pi[
 *
 * \details
 * If both inputs inp_y and inp_x belong to [- MTLI_F32_EPSILON, MTLI_F32_EPSILON] the function returns 0 \n
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_Atan2F32RadInl(const f32 inp_y, const f32 inp_x)
{
    f32 res;
    bool_T flag1 = MTLI_IsZeroF32(inp_y);
    bool_T flag2 = MTLI_IsZeroF32(inp_x);

    if ((flag1 == TRUE) && (flag2 == TRUE))
    {
        res = 0;
    }
    else
    {
        res = atan2f(inp_y, inp_x);
    }
    return res;
}

/**
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \param[in]      inp_y  Y-value of the input point., Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[in]      inp_x  X-value of the input point., Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Arc tangent value, Unit: rad, Resolution: N/A, Range: [-pi, pi[
 *
 * \details
 * If both inputs inp_y and inp_x belong to [- MTLI_F32_EPSILON, MTLI_F32_EPSILON] the function returns 0 \n
 * Determines the angle between X-axis and the line from origin to point (X, Y).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f64 MTLI_Atan2F64RadInl(const f64 inp_y, const f64 inp_x)
{
    f64 res;
    const bool_T flag1 = MTLI_IsZeroF64(inp_y);
    const bool_T flag2 = MTLI_IsZeroF64(inp_x);

    if ((flag1 == TRUE) && (flag2 == TRUE))
    {
        res = 0.0;
    }
    else
    {
        res = atan2(inp_y, inp_x);
    }
    return res;
}

/**
 * Determines the cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input angle value in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_CosF32Inl(const u16 inp)
{
#ifndef USE_FAST_ONLY
    si16 buffer;

    buffer = MTLI_CosInl(inp);

    return MTLI_ConvSinCosToF32Inl(buffer);
#else
    return MTLI_CosFastF32Inl(inp);
#endif /*USE_FAST_ONLY*/
}

/**
 * Determines the cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Cosine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input angle value in floating point single precision expression (no interpolation)
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_CosFastF32Inl(const u16 inp)
{
    si16 buffer;

    buffer = MTLI_CosFastInl(inp);

    return MTLI_ConvSinCosToF32Inl(buffer);
}

/**
 * Determines the cosine value of an input radian in floating point single precision expression.
 *
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Cosine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input radian in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_CosF32RadInl(const f32 inp)
{
    return cosf(inp);
}

/**
 * Determines the cosine value of an input radian in floating point single precision expression.
 *
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Cosine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the cosine value of an input radian in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f64 MTLI_CosF64RadInl(const f64 inp)
{
    return cos(inp);
}

/**
 * Determines the sine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the sine value of an input angle value in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_SinF32Inl(const u16 inp)
{
#ifndef USE_FAST_ONLY
    si16 buffer;

    buffer = MTLI_SinInl(inp);

    return MTLI_ConvSinCosToF32Inl(buffer);
#else
    return MTLI_SinFastF32Inl(inp);
#endif /*USE_FAST_ONLY*/
}

/**
 * Determines the sine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360[
 * \return         Sine value, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 *
 * \details
 * Determines the sine value of an input angle value in floating point single precision expression (no interpolation).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_SinFastF32Inl(const u16 inp)
{
    si16 buffer;

    buffer = MTLI_SinFastInl(inp);

    return MTLI_ConvSinCosToF32Inl(buffer);
}

/**
 * Determines the sine value of an input radian in floating point single precision expression.
 *
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Sine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the sine value of an input radian in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_SinF32RadInl(const f32 inp)
{
    return sinf(inp);
}

/**
 * Determines the sine and cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosF32Inl(const u16 inp, f32* out_sin, f32* out_cos)
{
    si16 sinbuffer, cosbuffer;

    MTLI_SinCosInl(inp, &sinbuffer, &cosbuffer);

    *out_sin = MTLI_ConvSinCosToF32Inl(sinbuffer);
    *out_cos = MTLI_ConvSinCosToF32Inl(cosbuffer);
}

/**
 * Determines the sine and cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosF64Inl(const u16 inp, f64* out_sin, f64* out_cos)
{
    si16 sinbuffer, cosbuffer;

    MTLI_SinCosInl(inp, &sinbuffer, &cosbuffer);

    *out_sin = MTLI_ConvSinCosToF64Inl(sinbuffer);
    *out_cos = MTLI_ConvSinCosToF64Inl(cosbuffer);
}

/**
 * Determines the sine and cosine value of an input angle value.
 *
 * \param[in]      inp  Input angle, Unit: deg, Resolution: 360/65536, Range: [0, 360]
 * \param[out]     out_sin  output sine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \param[out]     out_cos  output cosine, Unit: N/A, Resolution: 2^(-MTLI_SH_SINCOS), Range: [-1, 1]
 * \return         nothing
 *
 * \details
 * Determines the sine and cosine value of an input angle value in
 * floating point single precision expression (no interpolation).
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1192}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosFastF32Inl(const u16 inp, f32* out_sin, f32* out_cos)
{
    si16 sinbuffer, cosbuffer;

    MTLI_SinCosFastInl(inp, &sinbuffer, &cosbuffer);

    *out_sin = MTLI_ConvSinCosToF32Inl(sinbuffer);
    *out_cos = MTLI_ConvSinCosToF32Inl(cosbuffer);
}

/**
 * Determines the sine and cosine value of an input radian in floating point single precision expression.
 *
 * \param[out]     out_sin  pointer to the resulting sine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 * \param[out]     out_cos  pointer to the resulting cosine value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 *
 * \details
 * Determines the sine and cosine value of an input radian in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_SinCosF32RadInl(const f32 inp, f32 *out_sin, f32 *out_cos)
{
    *out_sin = MTLI_SinF32RadInl(inp);
    *out_cos = MTLI_CosF32RadInl(inp);
}

/**
 * Determines the tangent value of an input radian in floating point single precision expression.
 *
 * \param[in]      inp  Input angle, Unit: rad, Resolution: N/A, Range: [-1, 1]
 * \return         Tangent value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 *
 * \details
 * Determines the tangent value of an input radian in floating point single precision expression.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_TanF32RadInl(const f32 inp)
{
    return tanf(inp);
}

/**
 * Determines the arc cosine value of an input value.
 * In case of an input value is out of range
 * the output value is set to 0 and the function returns FALSE.
 * Otherwise, function returns TRUE.
 *
 * \param[out] p_acos Result of the arcos function, Unit: rad, Resolution: N/A, Range: [0, pi]
 * \param[in] inp Input value, Unit: N/A, Resolution: N/A, Range: [-1.0, 1.0]
 * \return         Flag for error detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Determines the arc cosine value of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AcosF32RadInl(f32 *p_acos, const f32 inp)
{
    bool_T corr_flag;
    if(MTLI_IsZeroF32(inp + 1.0F) == TRUE)
    {
        *p_acos = acosf(-1.0F);
        corr_flag = TRUE;
    }
    else if(MTLI_IsZeroF32(inp - 1.0F) == TRUE)
    {
        *p_acos = acosf(1.0F);
        corr_flag = TRUE;
    }
    else if((-1.0F < inp) && (inp < 1.0F))
    {
        *p_acos = acosf(inp);
        corr_flag = TRUE;
    }
    else
    {
        *p_acos = 0;
        corr_flag = FALSE;
    }
    return corr_flag;
}

/**
 * Determines the arc sine value of an input value.
 * In case of an input value is out of range
 * the output value is set to 0 and the function returns FALSE.
 * Otherwise, function returns TRUE.
 *
 * \param[out] p_asin Result of the arcsin function, Unit: rad, Resolution: N/A, Range: [-pi/2, pi/2]
 * \param[in] inp Input value, Unit: N/A, Resolution: N/A, Range: [-1.0, 1.0]
 * \return         Flag for error detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Determines the arc sine value of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1190}
 * \req{SwDD_SUPP, 1193}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_AsinF32RadInl(f32 *p_asin, const f32 inp)
{
    bool_T corr_flag;
    if(MTLI_IsZeroF32(inp + 1.0F) == TRUE)
    {
        *p_asin = asinf(-1.0F);
        corr_flag = TRUE;
    }
    else if(MTLI_IsZeroF32(inp - 1.0F) == TRUE)
    {
        *p_asin = asinf(1.0F);
        corr_flag = TRUE;
    }
    else if((-1.0F < inp) && (inp < 1.0F))
    {
        *p_asin = asinf(inp);
        corr_flag = TRUE;
    }
    else
    {
        *p_asin = 0;
        corr_flag = FALSE;
    }
    return corr_flag;
}


/******************************************************************************/
/*                 To be inlined arithmetical and ordinal functions           */
/******************************************************************************/

/**
 * Determines the absolute value of a floating point single precision value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 *
 * \details
 * Determines the absolute value of a floating point single precision value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1216}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_AbsF32Inl(const f32 inp)
{
    f32 abs_result;

#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
    abs_result = asmAbsF(inp);
#else
    abs_result = fabsf(inp);
#endif
     return abs_result;
}

/**
 * Determines the absolute value of a floating point single precision value.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 *
 * \details
 * Determines the absolute value of a floating point single precision value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1216}
 * \verification
 * \vsoft
 */
INLINE static f64 MTLI_AbsF64Inl(const f64 inp)
{
    return fabs(inp);
}

/**
 * Determines the square root of a floating point single precision input value.
 * In case of an input value smaller than zero, an error trace is activated,
 * the output pointer is set to 0 and the function returns FALSE.
 * Otherwise, the result is stored in the output pointer and the function returns TRUE.
 *
 * \param[out]     p_sqrt  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 * \return         Flag for error detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Determines the square root value of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1215}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SqrtF32Inl(f32* p_sqrt, const f32 inp)
{
    bool_T corr_flag;

    if(inp >= 0.0F)
    {
#if (A_DAS_MTLI_LEO_INTRINSICS_1 == F_DAS_ON)
        *p_sqrt = asmFsqrtF(inp);
        corr_flag = TRUE;
#else
        *p_sqrt = sqrtf(inp);
        corr_flag = TRUE;
#endif
    }
    else
    {
        *p_sqrt = 0;
        corr_flag = FALSE;
    }

     return corr_flag;
}

/**
 * Determines the square root of a floating point single precision input value.
 * In case of an input value smaller than zero, an error trace is activated,
 * the output pointer is set to 0 and the function returns FALSE.
 * Otherwise, the result is stored in the output pointer and the function returns TRUE.
 *
 * \param[out]     p_sqrt  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 * \return         Flag for error detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Determines the square root value of an input value.
 *
 * \requirements
 * \req{SwDD_SUPP, 1215}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SqrtF64Inl(f64* p_sqrt, const f64 inp)
{
    bool_T corr_flag;

    if(inp >= 0.0)
    {
        *p_sqrt = sqrt(inp);
        corr_flag = TRUE;
    }
    else
    {
        *p_sqrt = 0.0;
        corr_flag = FALSE;
    }

    return corr_flag;
}

/**
 * Checks if a number in single precision floating point representation is zero.
 *
 * \param[in]     inp   first number, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return        result, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Checks if a number in single precision floating point representation is zero. \n
 * Returns TRUE if the absolute value of the number is less than or equal to MTLI_F32_SMALLEST_SUBNORMAL. \n
 * Returns FALSE otherwise.
 *
 * \requirements
 * \req{SwDD_SUPP, 1232}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_IsZeroF32Inl(const f32 inp)
{
    bool_T is_zero;

    if ((inp <= MTLI_F32_SMALLEST_SUBNORMAL) && (inp >= -MTLI_F32_SMALLEST_SUBNORMAL))
    {
        is_zero = TRUE;
    }
    else
    {
        is_zero = FALSE;
    }

    return is_zero;
}

/**
 * Checks if a number in single precision floating point representation is zero.
 *
 * \param[in]     inp   first number, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return        result, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Checks if a number in single precision floating point representation is zero. \n
 * Returns TRUE if the absolute value of the number is less than or equal to MTLI_F64_SMALLEST_SUBNORMAL. \n
 * Returns FALSE otherwise.
 *
 * \requirements
 * \req{SwDD_SUPP, 1232}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_IsZeroF64Inl(const f64 inp)
{
    bool_T is_zero;

    if ((inp <= MTLI_F64_SMALLEST_SUBNORMAL) && (inp >= -MTLI_F64_SMALLEST_SUBNORMAL))
    {
        is_zero = TRUE;
    }
    else
    {
        is_zero = FALSE;
    }

    return is_zero;
}

/**
 * Determines the square root of an input integer value using the floating point square root function of math.h.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: 1, Range: [0, U32_MAX]
 * \return         Integer result of the square root operation, Unit: N/A, Resolution: 1, Range: [0, U16_MAX+1]
 *
 * \details
 * Determines the square root of an input integer value using the floating point square root function of math.h.
 *
 * \requirements
 * \req{SwDD_SUPP, 1189}
 * \verification
 * \vsoft
 */
#if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON)
INLINE static u32 MTLI_SqrtU32F32Inl(const u32 inp)
{
    f32 sqrt_res;
    f32 inp_converted;
    u32 ret_val;

    inp_converted = (f32)inp;

    /* No range check needed; input value is always >= 0 */
    sqrt_res = sqrtf(inp_converted);
    ret_val = (u32)sqrt_res; /* rounds towards zero */

    return ret_val;
}
#endif /* #if (A_DAS_MTLI_USE_MATH_H_1 == F_DAS_ON) */

/**
 * Returns maximum of two provided values
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[inp_b]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            Max value,   Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 *
 * \details
 * Returns maximum of two provided values
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_MaxF32Inl(const f32 inp_a, const f32 inp_b)
{
    f32 result = inp_b;
    if ( inp_a > inp_b )
    {
        result = inp_a;
    }
    return result;
}

/**
 * Returns minimum of two provided values
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[inp_b]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            Min value,   Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 *
 * \details
 * Returns minimum of two provided values
 *
 * \requirements
 * \req{SwDD_SUPP, 1178}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_MinF32Inl(const f32 inp_a, const f32 inp_b)
{
    f32 result = inp_b;
    if ( inp_a < inp_b )
    {
        result = inp_a;
    }
    return result;
}

/**
 * Returns TRUE if two provided values are equal (with epsilon precision)
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[inp_b]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[epsilon]    Epsilon, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Returns TRUE if two provided values are equal (with epsilon precision). Otherwise returns FALSE \n
 * If one of numbers is NaN, return value is FALSE
 *
 * \requirements
 * \req{SwDD_SUPP, 1237}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_IsEqualF32Inl(const f32 inp_a, const f32 inp_b, const f32 epsilon)
{
    bool_T equal;
    bool_T inp_a_nan;
    bool_T inp_b_nan;
    f32 diff = inp_a - inp_b;

    inp_a_nan = MTLI_IsNanF32(inp_a);
    inp_b_nan = MTLI_IsNanF32(inp_b);
    if ((inp_a_nan == TRUE) || (inp_b_nan == TRUE))
    {
        equal = FALSE;
    }
    else if ((diff <= epsilon) && (diff >= -epsilon))
    {
        equal = TRUE;
    }
    else
    {
        equal = FALSE;
    }

    return equal;
}

/**
 * Converts f32 value to 8 bit unsigned integer. Floor version.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U8_MAX]
 *
 * \details
 * Converts f32 value to a 8 bit unsigned integer. \n
 * Result is the largest integer value not greater than inp. \n
 * Saturates if the result cannot be expressed in u8. \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_ConvFloorF32ToU8Inl(const f32 inp)
{
    u8 conv_res;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        conv_res = 0;
    }
    else if(rounded_input < 0.0F)
    {
        conv_res = 0;
    }
    else if(rounded_input >= MTLI_U8_MAX_F32)
    {
        conv_res = U8_MAX;
    }
    else
    {
        conv_res = (u8)rounded_input;
    }

    return conv_res;
}

/**
 * Converts f32 value to 16 bit unsigned integer. Floor version.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U16_MAX]
 *
 * \details
 * Converts f32 value to a 16 bit unsigned integer. \n
 * Result is the largest integer value not greater than inp. \n
 * Saturates if the result cannot be expressed in u16. \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvFloorF32ToU16Inl(const f32 inp)
{
    u16 conv_res;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        conv_res = 0;
    }
    else if(rounded_input < 0.0F)
    {
        conv_res = 0;
    }
    else if(rounded_input >= MTLI_U16_MAX_F32)
    {
        conv_res = U16_MAX;
    }
    else
    {
        conv_res = (u16)rounded_input;
    }

    return conv_res;
}

/**
 * Converts f32 value to 32 bit unsigned integer. Floor version.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [0, U32_MAX]
 *
 * \details
 * Converts f32 value to a 32 bit unsigned integer. \n
 * Result is the largest integer value not greater than inp. \n
 * Saturates if the result cannot be expressed in u32. \n
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_ConvFloorF32ToU32Inl(const f32 inp)
{
    u32 conv_res;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        conv_res = 0;
    }
    else if(rounded_input < 0.0F)
    {
        conv_res = 0;
    }
    else if(rounded_input >= MTLI_U32_MAX_F32)
    {
        conv_res = U32_MAX;
    }
    else
    {
        conv_res = (u32)rounded_input;
    }

    return conv_res;
}

/**
 * Converts f32 value to 8 bit signed integer. Floor version.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Converts f32 value to 8 bit signed integer. Result is the largest integer value not greater than inp. \n
 * In case of input value is out of si8 range result saturated to SI8_MIN or SI8_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_ConvFloorF32ToSi8Inl(const f32 inp)
{
    si8 result;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        result = 0;
    }
    else if (rounded_input <= MTLI_SI8_MIN_F32)
    {
        result = SI8_MIN;
    }
    else if (rounded_input >= MTLI_SI8_MAX_F32)
    {
        result = SI8_MAX;
    }
    else
    {
        /* Overflows during float casting to int is an UB, we only
         * do casting when sure that there is no overflow possible */
        result = (si8)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 16 bit signed integer. Floor version.
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: 1, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Converts f32 value to 16 bit signed integer. Result is the largest integer value not greater than inp. \n
 * In case of input value is out of si16 range result saturated to SI16_MIN or SI16_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_ConvFloorF32ToSi16Inl(const f32 inp)
{
    si16 result;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        result = 0;
    }
    else if (rounded_input <= MTLI_SI16_MIN_F32)
    {
        result = SI16_MIN;
    }
    else if (rounded_input >= MTLI_SI16_MAX_F32)
    {
        result = SI16_MAX;
    }
    else
    {
        /* Overflows during float casting to int is an UB, we only
         * do casting when sure that there is no overflow possible */
        result = (si16)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 32 bit signed integer. Floor version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts f32 value to 32 bit signed integer. Result is the largest integer value not greater than inp. \n
 * In case of input value is out of si32 range result saturated to SI32_MIN or SI32_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1220}
 * \req{SwDD_SUPP, 1221}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_ConvFloorF32ToSi32Inl(const f32 inp)
{
    si32 result;
    f32 rounded_input = floorf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        /* casting NaN to int is an UB.
         * Just set predictable value for NaN input. */
        result = 0;
    }
    else if (rounded_input <= MTLI_SI32_MIN_F32)
    {
        result = SI32_MIN;
    }
    else if (rounded_input >= MTLI_SI32_MAX_F32)
    {
        result = SI32_MAX;
    }
    else
    {
        /* Overflows during float casting to int is an UB, we only
         * do casting when sure that there is no overflow possible */
        result = (si32)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 8 bit unsigned integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [0, U8_MAX]
 *
 * \details
 * Converts f32 value to 8 bit unsigned integer. \n
 * Result is the smallest integer value not less than inp. \n
 * In case of input value cannot be expressed in u8.
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static u8 MTLI_ConvCeilF32ToU8Inl(const f32 inp)
{
    u8 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= 0.0F)
    {
        result = 0;
    }
    else if (rounded_input >= MTLI_U8_MAX_F32)
    {
        result = U8_MAX;
    }
    else
    {
        result = (u8)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 16 bit unsigned integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 *
 * \details
 * Converts f32 value to 16 bit unsigned integer. \n
 * Result is the smallest integer value not less than inp. \n
 * In case of input value cannot be expressed in u16.
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static u16 MTLI_ConvCeilF32ToU16Inl(const f32 inp)
{
    u16 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= 0.0F)
    {
        result = 0;
    }
    else if (rounded_input >= MTLI_U16_MAX_F32)
    {
        result = U16_MAX;
    }
    else
    {
        result = (u16)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 32 bit unsigned integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 *
 * \details
 * Converts f32 value to 32 bit unsigned integer. \n
 * Result is the smallest integer value not less than inp. \n
 * In case of input value cannot be expressed in u32.
 * If input value is negative, saturates to zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static u32 MTLI_ConvCeilF32ToU32Inl(const f32 inp)
{
    u32 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= 0.0F)
    {
        result = 0;
    }
    else if (rounded_input >= MTLI_U32_MAX_F32)
    {
        result = U32_MAX;
    }
    else
    {
        result = (u32)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 8 bit signed integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [SI8_MIN, SI8_MAX]
 *
 * \details
 * Converts f32 value to 8 bit signed integer. Result is the smallest integer value not less than inp. \n
 * In case of input value is out of si16 range result saturated to SI8_MIN or SI8_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static si8 MTLI_ConvCeilF32ToSi8Inl(const f32 inp)
{
    si8 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= MTLI_SI8_MIN_F32)
    {
        result = (si8)SI8_MIN;
    }
    else if (rounded_input >= MTLI_SI8_MAX_F32)
    {
        result = (si8)SI8_MAX;
    }
    else
    {
        result = (si8)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 16 bit signed integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [SI16_MIN, SI16_MAX]
 *
 * \details
 * Converts f32 value to 16 bit signed integer. Result is the smallest integer value not less than inp. \n
 * In case of input value is out of si16 range result saturated to SI16_MIN or SI16_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static si16 MTLI_ConvCeilF32ToSi16Inl(const f32 inp)
{
    si16 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= MTLI_SI16_MIN_F32)
    {
        result = (si16)SI16_MIN;
    }
    else if (rounded_input >= MTLI_SI16_MAX_F32)
    {
        result = (si16)SI16_MAX;
    }
    else
    {
        result = (si16)rounded_input;
    }
    return result;
}

/**
 * Converts f32 value to 32 bit signed integer. Ceil version.
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 *
 * \details
 * Converts f32 value to 32 bit signed integer. Result is the smallest integer value not less than inp. \n
 * In case of input value is out of si32 range result saturated to SI32_MIN or SI32_MAX respectively.
 *
 * \requirements
 * \req{SwDD_SUPP, 1235}
 * \verification
 * \vsoft
 */
INLINE static si32 MTLI_ConvCeilF32ToSi32Inl(const f32 inp)
{
    si32 result;
    const f32 rounded_input = ceilf(inp);
    if (MTLI_IsNanF32(rounded_input) == TRUE)
    {
        result = 0;
    }
    else if (rounded_input <= MTLI_SI32_MIN_F32)
    {
        result = SI32_MIN;
    }
    else if (rounded_input >= MTLI_SI32_MAX_F32)
    {
        result = SI32_MAX;
    }
    else
    {
        result = (si32)rounded_input;
    }
    return result;
}

/**
 * Returns absolute difference between provided values. In case of out of range result, it is saturated to MTLI_F32_MAX
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[inp_b]      Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result,      Unit: N/A, Resolution: N/A, Range: [0, 3.4028235e38]
 *
 * \details
 * Returns absolute difference between provided values. In case of out of range result, it is saturated to MTLI_F32_MAX
 *
 * \requirements
 * \req{SwDD_SUPP, 1234}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_AbsSatDiffF32Inl(const f32 inp_a, const f32 inp_b)
{
    f32 result;

    if ( MTLI_IsNanF32(inp_a) == TRUE )
    {
        result = inp_a;
    }
    else if ( MTLI_IsNanF32(inp_b) == TRUE )
    {
        result = inp_b;
    }
    else
    {
        /*
         * in case of f32 overflow on fully IEEE754 conformant platform the result of subtraction will be inf
         * which is greater than MTLI_F32_MAX. On Leopard ECU it will be just MTLI_F32_MAX.
         */
        result = MTLI_AbsF32(inp_a - inp_b);
        if ( result > MTLI_F32_MAX )
        {
            result = MTLI_F32_MAX;
        }
    }

    return result;
}

/**
 * Checks whether input is f32 NaN value
 *
 * \param[inp_a]      Input value, Unit: N/A, Resolution: N/A, Range: float
 * \return            result,      Unit: N/A, Resolution: N/A, Range: [FALSE, TRUE]
 *
 * \details
 * Returns TRUE if provided input is NaN value, FALSE otherwise
 *
 * \requirements
 * \req{SwDD_SUPP, 1233}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_IsNanF32Inl(const f32 inp_a)
{
#ifdef __cplusplus
    #if __cplusplus >= 201103L
        // C++11 or higher
        return std::isnan(inp_a);
    #else
        // Pre-C++11
        return isnan(inp_a);
    #endif
#else
    // Non-C++ code
    return isnan(inp_a);
#endif
}

/**
 * Checks if an input value is in between an upper and a lower limit (returns TRUE and FALSE).
 * If not saturates the value to the upper or lower boundary.
 * If input value is NaN, return value is FALSE and value is not modified
 *
 * \param[p_value]    Input value, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[lower]      Lower bound, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \param[upper]      Upper bound, Unit: N/A, Resolution: N/A, Range: [-3.4028235e38, 3.4028235e38]
 * \return            result, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Returns TRUE if value is in range, otherwise returns FALSE \n
 * If input value is NaN, return value is FALSE
 *
 * \requirements
 * \req{SwDD_SUPP, 1176}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_LimitF32Inl(f32* p_value, const f32 lower, const f32 upper)
{
    bool_T res;
    f32 value = *p_value;

    if (MTLI_IsNanF32(value) == TRUE)
    {
        res = FALSE;
    }
    else if ((value >= lower) && (value <= upper))
    {
        res = TRUE;
    }
    else if (value < lower)
    {
        *p_value = lower;
        res = FALSE;
    }
    else
    {
        /* value > upper */
        *p_value = upper;
        res = FALSE;
    }

    return res;
}

/**
 * Saturates input f32 value.
 *
 * \param[out]     p_res  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      val    Value to saturate, Unit: N/A, Resolution: N/A, Range: [-HUGE_VALF, HUGE_VALF]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * The result is stored in the output pointer. \n
 * In case of overflow, the result is saturated and the function returns FALSE. \n
 * In case of val = +-MTLI_F32_MAX, the value remains unchanged and the function returns FALSE. \n
 * In case of underflow and -MTLI_F32_MIN < val < -0.0F, the result is -0.0F and the function returns TRUE. \n
 * In case of underflow and +0.0F < val < MTLI_F32_MIN, the result is +0.0F and the function returns TRUE. \n
 * Otherwise, the result remains the same and the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1176}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SaturateF32Inl(f32 *p_res, const f32 val)
{
    bool_T flag = TRUE;

    /* Input value is -MTLI_F32_MAX or -inf (=-HUGE_VALF)
     * In case of -inf overflow is present
     * In case of -MTLI_F32_MAX overflow could happen (depends on the current rounding mode)
     */
    if (val <= - MTLI_F32_MAX)
    {
        flag = FALSE;
        *p_res = - MTLI_F32_MAX;
    }
    /* Input value is -MTLI_F32_MIN or denormalized value
     * In case of denormalized value underflow is present
     * In case of -MTLI_F32_MIN underflow could happen (depends on the current rounding mode)
     */
    else if ((- MTLI_F32_MIN < val) && (val < -0.0F))
    {
        *p_res = -0.0F;
    }
    /* Input value is MTLI_F32_MIN or denormalized value
     * In case of denormalized value underflow is present
     * In case of MTLI_F32_MIN underflow could happen (depends on the current rounding mode)
     */
    else if ((0.0F < val) && (val < MTLI_F32_MIN))
    {
        *p_res = 0.0F;
    }
    /* Input value is MTLI_F32_MAX or +inf (=HUGE_VALF)
     * In case of +inf overflow is present
     * In case of MTLI_F32_MAX overflow could happen (depends on the current rounding mode)
     */
    else if (val >= MTLI_F32_MAX)
    {
        flag = FALSE;
        *p_res = MTLI_F32_MAX;
    }
    else
    {
        *p_res = val;
    }

    return flag;
}

/**
 * Saturates input f32 value.
 *
 * \param[out]     p_res  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      val    Value to saturate, Unit: N/A, Resolution: N/A, Range: [-HUGE_VALF, HUGE_VALF]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * The result is stored in the output pointer. \n
 * In case of overflow, the result is saturated and the function returns FALSE. \n
 * In case of val = +-MTLI_F32_MAX, the value remains unchanged and the function returns FALSE. \n
 * In case of underflow and -MTLI_F32_MIN < val < -0.0F, the result is -0.0F and the function returns TRUE. \n
 * In case of underflow and +0.0F < val < MTLI_F32_MIN, the result is +0.0F and the function returns TRUE. \n
 * Otherwise, the result remains the same and the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1176}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SaturateF64Inl(f64 *p_res, const f64 val)
{
    bool_T flag = TRUE;

    /* Input value is -MTLI_F64_MAX or -inf (=-HUGE_VALF)
     * In case of -inf overflow is present
     * In case of -MTLI_F64_MAX overflow could happen (depends on the current rounding mode)
     */
    if (val <= - MTLI_F64_MAX)
    {
        flag = FALSE;
        *p_res = - MTLI_F64_MAX;
    }
    /* Input value is -MTLI_F64_MIN or denormalized value
     * In case of denormalized value underflow is present
     * In case of -MTLI_F64_MIN underflow could happen (depends on the current rounding mode)
     */
    else if ((- MTLI_F64_MIN < val) && (val < -0.0))
    {
        *p_res = -0.0;
    }
    /* Input value is MTLI_F64_MIN or denormalized value
     * In case of denormalized value underflow is present
     * In case of MTLI_F64_MIN underflow could happen (depends on the current rounding mode)
     */
    else if ((0.0 < val) && (val < MTLI_F64_MIN))
    {
        *p_res = 0.0;
    }
    /* Input value is MTLI_F64_MAX or +inf (=HUGE_VALF)
     * In case of +inf overflow is present
     * In case of MTLI_F64_MAX overflow could happen (depends on the current rounding mode)
     */
    else if (val >= MTLI_F64_MAX)
    {
        flag = FALSE;
        *p_res = MTLI_F64_MAX;
    }
    else
    {
        *p_res = val;
    }

    return flag;
}

/**
 * Calculates the square of an input f32 value.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, MTLI_F32_MAX]
 * \param[in]      val    Value to square, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * The result is stored in the output pointer. \n
 * In case of overflow, the result is saturated and the function returns FALSE. \n
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE. \n
 * In case of underflow, the result is saturated to +0.0F and the function returns TRUE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1241}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_SquareF32Inl(f32 *p_result, const f32 base)
{
    bool_T corr_flag;

    corr_flag = MTLI_SaturateF32(p_result, base * base);
    return corr_flag;
}

/**
 * Calculates the value raised to the power.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      base    Value to raise to power, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      exponent Value of the power, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * The result is stored in the output pointer. \n
 * In case of overflow, the result is saturated and the function returns FALSE. \n
 * In case of negative base and non-integer exponent (exception FE_INVALID),
 * the result remains unchanged and the function returns FALSE. \n
 * In case of base equal to zero and negative exponent (exception FE_DIVBYZERO),
 * the result remains unchanged and the function returns FALSE. \n
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE. \n
 * In case of underflow, the result is saturated towards zero and the function returns TRUE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1246}
 * \req{SwDD_SUPP, 1170}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_PowF32Inl(f32 *p_result, const f32 base, const f32 exponent)
{
    bool_T corr_flag = TRUE;
    f32 rounded_exponent;

    /* Check exception FE_INVALID for powf: Calculating root of a negative value */
    if (base < -0.0F)
    {
        rounded_exponent = floorf(exponent);
        if (rounded_exponent < exponent)
        {
            corr_flag = FALSE;
        }
    }

    /* Check exception FE_DIVBYZERO for powf: Division by zero (In case exponent = - inf exception may be or not)*/
    if ((-0.0F <= base) && (base <= +0.0F))
    {
        if (exponent < -0.0F)
        {
            corr_flag = FALSE;
        }
    }

    if (corr_flag == TRUE)
    {
        *p_result = powf(base, exponent);
        corr_flag &= MTLI_SaturateF32(p_result, *p_result);
    }

    return corr_flag;
}

/**
 * Calculates the number e raised to the power.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, MTLI_F32_MAX]
 * \param[in]      x Value of the power, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * The result is stored in the output pointer. \n
 * In case of overflow, the result is saturated and the function returns FALSE. \n
 * In case of the result is -MTLI_F32_MAX or MTLI_F32_MAX, the function returns FALSE. \n
 * In case of underflow, the result is saturated towards zero and the function returns TRUE. \n
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1242}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_ExpF32Inl(f32 *p_result, const f32 x)
{
    bool_T corr_flag;

    const f32 value = expf(x);

    corr_flag = MTLI_SaturateF32(p_result, value);

    return corr_flag;
}

/**
 * Rounds the float number to integer. Returns float.
 *
 * \param[in]      x input value to be rounded, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         rounded integer in float format, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 *
 * \details
 * Computes the nearest integer value to x (in float format),
 * rounding halfway cases away from zero.
 *
 * \requirements
 * \req{SwDD_SUPP, 1217}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_RoundF32Inl(const f32 x)
{
    f32 result;

    if (MTLI_IsNanF32(x) == TRUE)
    {
        result = x;
    }
    else
    {
        result = floorf(x + 0.5F);
    }

    return result;
}

/**
 * Rounding down for float
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 *
 * \details
 * Computes the largest integer value represented as float not greater than inp \n
 * Example: 2.7->2.0; -2.7->-3.0
 *
 * \requirements
 * \req{SwDD_SUPP, 1218}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_FloorF32Inl(const f32 x)
{
    f32 result;

    if (MTLI_IsNanF32(x) == TRUE)
    {
        result = x;
    }
    else
    {
        result = floorf(x);
    }

    return result;
}

/**
 * Rounding up for float
 *
 * \param[in]      inp  Input value, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 * \return         Result of the operation, Unit: N/A, Resolution: N/A, Range: [-F32_MAX, F32_MAX]
 *
 * \details
 * Computes the minimal integer value represented as float greater than inp \n
 * Example: 2.7->3.0; -2.7->-2.0
 *
 * \requirements
 * \req{SwDD_SUPP, 1219}
 * \verification
 * \vsoft
 */
INLINE static f32 MTLI_CeilF32Inl(const f32 x)
{
    f32 result;

    if (MTLI_IsNanF32(x) == TRUE)
    {
        result = x;
    }
    else
    {
        result = ceilf(x);
    }

    return result;
}

/**
 * Calculates the natural logarithm of the value.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      x Value to calculate the logarithm, Unit: N/A, Resolution: N/A, Range: ]0, MTLI_F32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * The result is stored in the output pointer.
 * In case of the provided value is less than zero, the result is set to zero and the function returns FALSE.
 * In case of the provided value is equal to zero, the result is set to -MTLI_F32_MAX and the function returns FALSE.
 * In case of an overflow in the result, the result is saturated and the function returns FALSE.
 * In case of an underflow in the result, the result is set to zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1247}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_LogF32Inl(f32* p_result, const f32 x)
{
    bool_T corr_flag;

    if ((-0.0F <= x) && (x <= +0.0F))
    {
        /* Check exception FE_DIVBYZERO: Calculating log of a zero value */
        *p_result = -MTLI_F32_MAX;
        corr_flag = FALSE;
    }
    else if (x < 0.0F)
    {
        /* Check exception FE_INVALID: Calculating log of a negative value */
        *p_result = 0;
        corr_flag = FALSE;
    }
    else
    {
        *p_result = logf(x);
        corr_flag = MTLI_SaturateF32(p_result, *p_result);
    }

    return corr_flag;
}

/**
 * Calculates the floating point remainder value of the division x by y.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      x The dividend, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in]      y The divisor, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * The result is stored in the output pointer.
 * In case of the provided dividend is positive or negative infinity, the result is set to zero
 * and the function returns FALSE.
 * In case of the provided divisor is zero, the result is set to zero and the function returns FALSE.
 * In case of an overflow in the result, the result is saturated and the function returns FALSE.
 * In case of an underflow in the result, the result is set to zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1248}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_FmodF32Inl(f32* p_result, const f32 x, const f32 y)
{
    bool_T corr_flag;

    if (((x <= -MTLI_F32_MAX) || (x >= MTLI_F32_MAX)) || ((-0.0F <= y) && (y <= +0.0F)))
    {
        /*
         * Check exception FE_INVALID: Dividend is infinity or divisor is zero
         */
        *p_result = 0;
        corr_flag = FALSE;
    }
    else
    {
        /* fmodf calculates remainder r:
         * q = x / y
         * r = x - (y * q)
         */
        *p_result = fmodf(x, y);
        corr_flag = MTLI_SaturateF32(p_result, *p_result);
    }

    return corr_flag;
}

/**
 * Calculates the floating point remainder value of the division x by y.
 *
 * \param[out]     p_result  Result of the operation, Unit: N/A, Resolution: N/A, Range: [-MTLI_F64_MAX, MTLI_F64_MAX]
 * \param[in]      x The dividend, Unit: N/A, Resolution: N/A, Range: [-MTLI_F64_MAX, MTLI_F64_MAX]
 * \param[in]      y The divisor, Unit: N/A, Resolution: N/A, Range: [-MTLI_F64_MAX, MTLI_F64_MAX]
 * \return         Flag for overflow detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * The result is stored in the output pointer.
 * In case of the provided dividend is positive or negative infinity, the result is set to zero
 * and the function returns FALSE.
 * In case of the provided divisor is zero, the result is set to zero and the function returns FALSE.
 * In case of an overflow in the result, the result is saturated and the function returns FALSE.
 * In case of an underflow in the result, the result is set to zero and the function returns TRUE.
 * Otherwise, the function returns TRUE.
 *
 * \requirements
 * \req{SwDD_SUPP, 1248}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_FmodF64Inl(f64* p_result, const f64 x, const f64 y)
{
    bool_T corr_flag;

    if (((x <= -MTLI_F64_MAX) || (x >= MTLI_F64_MAX)) || ((-0.0 <= y) && (y <= +0.0)))
    {
        /*
         * Check exception FE_INVALID: Dividend is infinity or divisor is zero
         */
        *p_result = 0.0;
        corr_flag = FALSE;
    }
    else
    {
        /* fmodf calculates remainder r:
         * q = x / y
         * r = x - (y * q)
         */
        *p_result = fmod(x, y);
        corr_flag = MTLI_SaturateF64(p_result, *p_result);
    }

    return corr_flag;
}

/**
 * Checks if a f32 is in given range. Limits are in range.
 *
 * \param[in, out] p_result if the value is out of range p_result is set to FALSE, otherwise p_result is unchanged,
 *                          Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 * \param[in] test_value value to test, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in] value_min min allowed value, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \param[in] value_max max allowed value, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 *
 * \requirements
 * \req{SwDD_SUPP, 1249}
 * \verification
 * \vsoft
 */
INLINE static void MTLI_RangeCheckF32Inl(bool_T* p_result, const f32 test_value, const f32 value_min,
                                         const f32 value_max)
{
    /* No NULL ptr check is needed */

    if ((test_value < value_min) || (test_value > value_max))
    {
        *p_result = FALSE;
    }
}

/**
 * Multiplies input values fac_a and fac_b, divides the product by div_c and saturates.
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \param[out]     *p_res_div Result of the operation, Unit: N/A, Resolution: N/A, Range: [0, U32_MAX]
 * \return         Flag for overflow or division by zero detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Function uses float operation. It executes faster than MTLI_MulDivSatU32 in the case of an existing hardware float point.
 * rh850gkh core(Renesas):
 *     average execution time is less 2 times than for MTLI_MulDivSatU32,
 *     maximum execution time is less 5 times than for MTLI_MulDivSatU32.
 * PPCE200Z4NEF core (STM):
 *     average execution time is less 1.75 times than for MTLI_MulDivSatU32,
 *     maximum execution time is less 3.8 times than for MTLI_MulDivSatU32.
 * Overflow detect level is equal approximately U32_MAX - 0.00000004*U32_MAX.
 * In case of overflow:
 *   - limits the result to u32 limits
 *   - returned flag is equal FALSE. \n
 * In case of division by zero:
 *   - an error trace is activated, \n
 *   - result is equal 0 \n
 *   - returned flag is equal FALSE \n
 *
 * Result is rounded towards zero.
 * Maximum absolute error of calculated result is equal 255
 * Maximum relative error of calculated result is equal +/-1.5e-7
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulDivSatU32FastInl(u32 *p_res_div, const u32 fac_a, const u32 fac_b, const u32 div_c)
{
    bool_T flag = TRUE;
    f32 unsat_res = 0.0F;
    f32 rounded_res = 0.0F;
    u32 conv_res = 0;

    XMTLI_ASSERT(div_c != 0UL);

    if (div_c != 0UL)
    {
        unsat_res = (f32)fac_a * (f32)fac_b;
        unsat_res /= (f32)div_c;

        rounded_res = floorf(unsat_res);

        if (rounded_res >= MTLI_U32_MAX_F32)
        {
            flag = FALSE;
            conv_res = U32_MAX;
        }
        else
        {
            conv_res = (u32)rounded_res;
        }
    }
    else
    {
        conv_res = 0;
        flag = FALSE;
    }

    *p_res_div = conv_res;

    return flag;
}

/**
 * Multiplies input values fac_a and fac_b, divides the product by div_c and saturates.
 *
 *
 * \param[in]      fac_a  First input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      fac_b  Second input value, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[in]      div_c  Denominator of the division, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \param[out]     *p_res_div Result of the operation, Unit: N/A, Resolution: N/A, Range: [SI32_MIN, SI32_MAX]
 * \return         Flag for overflow or division by zero detection, Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
 *
 * \details
 * Function uses float operation. It executes faster than MTLI_MulDivSatSi32 in case of existing hardware float point.
 * rh850gkh core(Renesas): average execution time is 2 times less than for MTLI_MulDivSatSi32
 *                         maximum execution time is 5 times less than for MTLI_MulDivSatSi32.
 * PPCE200Z4NEF core (STM):
 *                         average execution time is 2 times less than for MTLI_MulDivSatSi32
 *                         maximum execution time is 3.7 times less than for MTLI_MulDivSatSi32
 * Overflow detect level is equal approximately SI32_MAX - 0.00000004*SI32_MAX.
 * In case of overflow:
 *   - limits the result to si32 limits
 *   - returned flag is equal FALSE. \n
 * In case of division by zero:
 *   - an error trace is activated, \n
 *   - result is equal 0 \n
 *   - returned flag is equal FALSE \n
 *
 * Result is rounded towards zero.
 * Result is rounded towards zero.
 * Maximum absolute error of calculated result is equal 128
 * Maximum relative error of calculated result is equal +/-1.5e-7
 *
 * \requirements
 * \req{SwDD_SUPP, 1167}
 * \req{SwDD_SUPP, 1170}
 * \req{SwDD_SUPP, 1171}
 * \req{SwDD_SUPP, 1172}
 * \verification
 * \vsoft
 */
INLINE static bool_T MTLI_MulDivSatSi32FastInl(si32 *p_res_div, const si32 fac_a, const si32 fac_b, const si32 div_c)
{
    bool_T flag = TRUE;
    f32 unsat_res = 0.0F;
    f32 rounded_res = 0.0F;
    si32 conv_res = 0;

    XMTLI_ASSERT(div_c != 0);

    if (div_c != 0)
    {
        unsat_res = (f32)fac_a * (f32)fac_b;
        unsat_res /= (f32)div_c;
        rounded_res = floorf(unsat_res);

        if (rounded_res >= MTLI_SI32_MAX_F32)
        {
            conv_res = SI32_MAX;
            flag = FALSE;
        }
        else if(rounded_res <= MTLI_SI32_MIN_F32)
        {
            conv_res = SI32_MIN;
            flag = FALSE;
        }
        else
        {
            conv_res = (si32)rounded_res;
        }
    }
    else
    {
        flag = FALSE;
        conv_res = 0;
    }

    *p_res_div = conv_res;

    return flag;
}

/**
 * Determines an Y-value on a curve of (X,Y) points.
 *
 * \param[in]      x_val  Input X-value, Unit: N/A, Resolution: N/A, Range: [F32_MIN, F32_MAX]
 * \param[in]      *p_x_data  Pointer to the table of X-values, Unit: N/A, Resolution: N/A, Range: [F32_MIN, F32_MAX]
 * \param[in]      *p_y_data  Pointer to the table of Y-values, Unit: N/A, Resolution: N/A, Range: [F32_MIN, F32_MAX]
 * \param[in]      cnt_data_point  Number of points in the tables, Unit: N/A, Resolution: N/A, Range: [0, U16_MAX]
 * \return         Calculated Y-value, Unit: N/A, Resolution: N/A, Range: [F32_MIN, F32_MAX]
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
INLINE static f32 MTLI_LookUpF32Inl(const f32 x_val, const f32 p_x_data[],
    const f32 p_y_data[], const u16 cnt_data_point)
{
    /* Initialize index for the value */
    u16 data_point_no_l = 0U, data_point_no_r = 0U;

    f32 result = 0;

    /* Determines the indexes of the closest X-values to the input X-value */
    MTLI_BinSearchF32(x_val,
                      p_x_data,
                      &data_point_no_l,
                      &data_point_no_r,
                      cnt_data_point);

    /* Interpolates and rounds the associated Y-value */
    result = MTLI_InterpolateF32(x_val,
                             p_x_data[data_point_no_l],
                             p_x_data[data_point_no_r],
                             p_y_data[data_point_no_l],
                             p_y_data[data_point_no_r]);

    return result;
}

/**
 * Determines the sign of an f32 input value.
 *
 * \param[in]      inp  f32 input value to extract sign, Unit: N/A, Resolution: N/A, Range: [-MTLI_F32_MAX, MTLI_F32_MAX]
 * \return         Sign of the input value, Unit: N/A, Resolution: N/A, Range: [-1, 1]
 *
 * \details
 * Determines the sign of a f32 input value. \n
 * Returns -1 if the input value is negative. \n
 * Returns 0 if the input value is null. \n
 * Returns 1 if the input value is positive.
 *
 * \requirements
 * \req{SwDD_SUPP, 1173}
 * \verification
 * \vsoft
*/
INLINE static f32 MTLI_SignF32Inl(const f32 inp)
{
    f32 result = 0.0F;

    if (inp > 0.0F)
    {
        result = 1.0F;
    }
    else if (inp < 0.0F)
    {
        result = -1.0F;
    }
    else
    {
        result = 0.0F;
    }

    return result;
}

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif /* I_MTLIFLOAT_H */
