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

/** \file oben_common.h
 * \ingroup OBEN
 * \brief OBEN common header file
 */

#ifndef I_OBEN_COMMON_H
#define I_OBEN_COMMON_H

#include "dstdbool.h"
#include "dfloat.h"

#include "casp_gen.h"
#include "mtlifloat.h"

#include "errt.h"
#include "DADI_full_cfg_S.h"
#if (defined (XOBEN_DBG_ENABLE))
#include "oben_dbg.h"
#endif /* (defined (XOBEN_DBG_ENABLE)) */

namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

struct full_cfg_S
{
    OBEN_cfg_S cfg;
    const CASP_variant_cfg_S *var_cfg;
};

#if (defined (XOBEN_DBG_ENABLE))
/**
 * \brief Pointer to the worker debug data struct.
 */
extern struct OBEN_dbg_data_S* const OBEN_dbg_data;
#endif /* (defined (XOBEN_DBG_ENABLE)) */

/**
 * \brief Calculates the value of a cubic polynomial in a point x
 *
 * \param[in] x_m
 * \param[in] polynomial
 * \return result
 */
INLINE f32 EvaluatePoly(const f32 x_m, const MTLI_cubic_polynomial_f32_S* const polynomial)
{
    f32 result;
    const bool_T compute_success = MTLI_EvalPoly3rdDegF32(&result, polynomial, x_m);
    XOBEN_ERRT(TRUE == compute_success, ERRT_HIGH);
    return result;
}

/**
 * \brief Linear interpolation
 *
 * \param[in] p_x1
 * \param[in] p_y1
 * \param[in] p_x2
 * \param[in] p_y2
 * \param[in] p_x
 * \return result
 */
INLINE f32 Interpolate(const f32 p_x1, const f32 p_y1, const f32 p_x2, const f32 p_y2, const f32 p_x)
{
    f32 result;
    const f32 lookup_step_x = p_x2 - p_x1;
    if (FALSE == MTLI_IsZeroF32(lookup_step_x))
    {
        f32 delta;
        /* linear interpolation */
        delta = ((p_y2 - p_y1) * (p_x - p_x1)) / lookup_step_x;
        result = p_y1 + delta;
    }
    else
    {
        /* the table step is zero, use lower value as a fallback */
        result = p_y1;
        XOBEN_ERRT(FALSE, ERRT_LOW);
    }
    return result;
}

/**
 * \brief Look up in the table
 *
 * \param[in] lookup_x
 * \param[in] lookup_y
 * \param[in] lookup_size
 * \param[in] x
 * \return result
 */
INLINE f32 Lookup(
    const f32 lookup_x[],
    const f32 lookup_y[],
    const u8 lookup_size,
    const f32 x)
{
    f32 result = 0.0F;
    if (x < lookup_x[0])
    {
        result = lookup_y[0];
    }
    /* velocity is above lookup table limits */
    else if (x >= lookup_x[lookup_size - 1U])
    {
        result = lookup_y[lookup_size - 1U];
    }
    /* velocity is within lookup table limits */
    else
    {
        u8 i = 0U;

        /* iterate over lookup table bins */
        for (i = 0U; i < (lookup_size - 1U); ++i)
        {
            if ((x < lookup_x[i + 1U]) && (x >= lookup_x[i]))
            {
                result = Interpolate(lookup_x[i], lookup_y[i], lookup_x[i + 1U], lookup_y[i + 1U], x);
                break;
            }
        }
    }
    return result;
}

INLINE bool_T VectorTargetSpeed(const si16& x, const si16& y, si16& trgt_speed )
{
    u32 sqr_sum = 0U;
    u16 speed_magnitude = 0U;
    bool_T is_true = MTLI_CastSi32ToU32(&sqr_sum, MTLI_DotProdSi32(x, y, x, y));
    speed_magnitude = MTLI_SqrtU32(sqr_sum);
    is_true = is_true && MTLI_CastU16ToSi16(&trgt_speed, speed_magnitude);
    if(is_true)
    {
        trgt_speed = MTLI_SignSi16(x) * trgt_speed;
    }
    else
    {
        XOBEN_ERRT(is_true, ERRT_HIGH);
    }
    return is_true;
}

/**
 * \brief Calculate distance of object to polyline.
 * \param[in] object
 * \param[in] poly
 * \return distance
 */
INLINE f32 CalculateDistance(const f32 x_obj, const f32 y_obj, const MTLI_cubic_polynomial_f32_S& poly)
{
    /* config*/
    const f32 epsilon = 0.05F;
    const f32 epsilon_max = 0.5F;
    u32 cancel_cnt = 5U;

    f32 x = 0.0F;
    f32 x1 = x_obj; /* initial guess*/
    f32 distance_m = 0.0F;

    /* object*/
    const f32 u = x_obj;
    const f32 v = y_obj;

    /* polynomial*/
    const f32 a = poly.a;
    const f32 b = poly.b;
    const f32 c = poly.c;
    const f32 d = poly.d;

    f32 fx1 = 0.0F;
    f32 fx2 = 0.0F;
    f32 x_diff = F32_MAX;

    /* Newton*/
    do
    {
        x = x1;

        fx1 = (2.0F*(x-u)) + (2.0F*((3.0F*a*x*x) + (2.0F*b*x) + c) * (((a*x*x*x) + (b*x*x) + (c*x) + d) - v));
        fx2 = 2.0F + (2.0F * ((6.0F*a*x) + (2.0F*b)) * (((a*x*x*x) + (b*x*x) + (c*x) + d) -v))
              + (2.0F * ((3.0F*a*x*x) + (2.0F*b*x) + c) * ((3.0F*a*x*x) + (2.0F*b*x) + c));

        if(MTLI_IsZeroF32(fx2) == FALSE)
        {
            x1 = x - (fx1 / fx2);
            x_diff = MTLI_AbsF32(x1 - x);
            cancel_cnt--;
        }
        else
        {
            x_diff = F32_MAX;
            cancel_cnt = 0;
        }

    }
    while ((x_diff >= epsilon) && (cancel_cnt > 0U));

    /* check if calculation was successful*/
    if (x_diff < epsilon_max)
    {
        f32 x_diff_m;
        f32 y_diff_m;
        bool_T result_valid;
        const f32 poly_y = EvaluatePoly(x1, &poly);

        result_valid = MTLI_SquareF32(&x_diff_m, u - x1);
        result_valid = result_valid && MTLI_SquareF32(&y_diff_m, v - poly_y);
        result_valid = result_valid && MTLI_SqrtF32(&distance_m, x_diff_m + y_diff_m);

        if (TRUE == result_valid)
        {
            const f32 sign = v >= poly_y ? 1.0F : -1.0F;
            distance_m = sign * distance_m;
        }
        else
        {
            distance_m = v - EvaluatePoly(u, &poly);
        }
    }
    else
    {
        distance_m = v - EvaluatePoly(u, &poly);
    }

    return distance_m;
}
/**
 * \brief Calculates the number e raised to the power.
 * \param[in] x
 * \return result
 */
static f32 Exp(const f32 x)
{
    f32 result;
    const bool_T pow_success = MTLI_ExpF32(&result, x);
    XOBEN_ERRT(pow_success, ERRT_LOW);
    return result;
}

/**
 * \brief Error function for probability calculation.
 * \param[in] x
 * \return result
 */
static f32 NormalCdfEst(f32 x)
{
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_PROBABILITY);
#endif
    const f32 a1 =  0.254829592F;
    const f32 a2 = -0.284496736F;
    const f32 a3 =  1.421413741F;
    const f32 a4 = -1.453152027F;
    const f32 a5 =  1.061405429F;
    const f32 p  =  0.3275911F;

    const f32 div_sqrt_2 = 0.707106781F; /* 1/Sqrt(2.0F) */

    /* Save the sign of x */
    const f32 sign = x >= 0.0F ? 1.0F : -1.0F;

    x = MTLI_AbsF32(x) * div_sqrt_2;

    /* A&S formula 7.1.26 */
    const f32 t = 1.0F / (1.0F + (p * x));
    const f32 y = 1.0F - ((((((((((a5 * t) + a4) * t) + a3) * t) + a2) * t) + a1) * t) * Exp(-x * x));
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_PROBABILITY);
#endif
    return 0.5F * (1.0F + (sign * y));
}

/**
 * \brief Probability Calculation.
 * \param[in] x
 * \param[in] mu
 * \param[in] sigma
 * \return result
 */
INLINE f32 ComputeProbability(const f32 x, const f32 mu, const f32 sigma)
{
    return NormalCdfEst((x - mu) / sigma);
}

INLINE f32 ComputeNewCumulativeProbability(const f32 p_culumulative_old_in, const f32 p_current_in, const OBEN_cfg_S &cfg)
{
    const f32 p_culumulative_old = MTLI_MaxF32(p_culumulative_old_in, cfg.min_p_for_cumul_calc);
    const f32 p_current = MTLI_MaxF32(p_current_in, cfg.min_p_for_cumul_calc);
    const f32 p_culumulative_new = 1.0F /
                                   ((cfg.weight_p_cumul_prev / p_culumulative_old) + (cfg.weight_p_curr_meas/ p_current));
    return p_culumulative_new;
}



/**
 * \}
 */

}

#endif // I_OBEN_COMMON_H
