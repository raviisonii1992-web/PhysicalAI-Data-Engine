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


/**
 * \file elmo02_ess_activation_data.c
 * \ingroup ELMO02
 * \brief Ego lane model (ELMO02) Managing ESS activation data
 *
 * Architect: Dominik Lenk (Valeo, DSF-EUF)
 * Owner: Riadh Kalthoumi (Valeo, DSF-EUF)
 *
 */


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstdbool.h"
#include "dfloat.h"
#include "dstdint.h"
#include "tmp_pdf.h"                             /* Project definitions       */


/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "elmo02_ess_activation_data.h"
#include "DADI_full_cfg_S.h"


/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "mtli.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"
#include "errt.h"

/**
 * \addtogroup ELMO02
 * \{
 */

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/


/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/** \brief Defines the validity and type of the adjacent lane */
enum ELMO_ess_adj_lane_status_E
{
    ESS_NO_DETECTED_ADJ_LANE = 0,   /* either side (inner/outer) of the adjacent lane is not detected */
    ESS_LANE_MARK_ADJ_LANE_BDN = 1, /* the adjacent lane is detected and the outer boundary is a lane marking */
    ESS_ROAD_EDGE_ADJ_LANE_BDN = 2  /* the adjacent lane is detected and the outer boundary is a road edge */
};

/**
 * \brief Storage for the front bumper and lookahead curve radius values
 *
 * \verification
 * \vrevw
 */
struct ELMO_ess_curve_radius_S
{
    /** \brief absolute value of the curve radius of a specific lane at front bumper position */
    u16 abs_curve_radius_fb_m;
    /** \brief absolute value of the curve radius of a specific lane at its specific lookahead position */
    u16 abs_curve_radius_lah_m;
};

/**
 * \brief Storage for the filtering data of the lane curvature for ESS
 *
 * \verification
 * \vrevw
 */
struct ELMO_ess_curv_filter_data_S
{
    /** \brief previous value of the lane's curvature at front bumper, used for filtering [1/m] */
    f32 prev_curvature_fb;
    /** \brief previous value of the lane's curvature at lookahead, used for filtering [1/m] */
    f32 prev_curvature_lah;
};

/**
 * \brief Storage for the adjacent lane stability data
 *
 * \verification
 * \vrevw
 */
struct ELMO_ess_lane_stability_data_S
{
    /** \brief Timer for the detection stability of the lane */
    u16 detect_timer_lane_ms;
    /** \brief Stores the validity and type of the adjacent lane */
    enum ELMO_ess_adj_lane_status_E adj_lane_status;
    /** \brief Stores the previous value of the validity and type of the adjacent lane */
    enum ELMO_ess_adj_lane_status_E prev_adj_lane_status;
};

/**
 * \brief The internal data necessary for the processing of the ELK activation data
 * Collection of all data to be stored in static memory.
 *
 * \verification
 * \vrevw
 */
struct ELMO_ESS_data_S
{
    /** \brief Pointer to the ESS specific configuration */
    const struct ELMO02_ess_specific_cfg_S* p_config;
    /** \brief Curvature filtering storage struct for the ego lane */
    struct ELMO_ess_curv_filter_data_S ego_lane_curv_filter_data;
    /** \brief Curvature filtering storage struct for the left lane */
    struct ELMO_ess_curv_filter_data_S left_lane_curv_filter_data;
    /** \brief Curvature filtering storage struct for the right lane */
    struct ELMO_ess_curv_filter_data_S right_lane_curv_filter_data;
    /** \brief Storage for the lane stability data of the adjacent left lane */
    struct ELMO_ess_lane_stability_data_S left_lane_stability_data;
    /** \brief Storage for the lane stability data of the adjacent right lane */
    struct ELMO_ess_lane_stability_data_S right_lane_stability_data;
    /** \brief Timer for the detection stability of the left road edge */
    u16 left_re_detect_timer_ms;
    /** \brief Timer for the detection stability of the right road edge */
    u16 right_re_detect_timer_ms;
};


/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/
/**
 * \brief Internal data needed for ELMO ELK activation calculations
 * \verification
 * \vrevw
 */
static struct ELMO_ESS_data_S g_elmo_ess;


/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
/**
 * \brief Calculates the absolute curve radius.
 *
 * This function calculates the absolute value of the curve radius based on the given curvature.
 * It protects against division by zero and handles potential overflow.
 *
 * \param curvature The curvature of the road (1/m).
 * \return The absolute curve radius in meters (u16). Returns U16_MAX if curvature is zero or overflows.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 754}
 * \req{30180_SWReqSpec_ADSP_Rating, 753}
 * \req{30180_SWReqSpec_ADSP_Rating, 763}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static u16 CalculateAbsCurveRadius(f32 curvature)
{
    f32 radius_f32_m;
    u16 radius_m;

    /* Protect against division by zero */
    if (!MTLI_IsZeroF32(curvature))
    {
        /* Radius is 1/curvature */
        radius_f32_m = MTLI_AbsF32(1.0F / curvature);

        /* Check for overflow */
        if (radius_f32_m >= MTLI_U16_MAX_F32)
        {
            radius_m = U16_MAX;
        }
        else
        {
            radius_m = MTLI_ConvRoundF32ToU16(radius_f32_m);
        }
    }
    else
    {
        radius_m = U16_MAX;
    }

    return(radius_m);
}

/**
 * \brief This function computes the curve radius of a lane (defined by the 2 input lane boundaries)
 *        at two points: front bumper level and an input lookahead one
 * \param[in]  p_lane_boundary_1  pointer to the data of one of the 2 relevant boundaries
 * \param[in]  p_lane_boundary_2  pointer to the data of the other relevant boundaries (order irrelevant)
 * \param[in]  filtering_data     pointer to the relevant lane curvature filtering data
 * \param[out]  curve_radii_m     pointer to the curve radii output struct
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 754}
 * \req{30180_SWReqSpec_ADSP_Rating, 753}
 * \req{30180_SWReqSpec_ADSP_Rating, 763}
 * \req{30180_SWReqSpec_ADSP_Rating, 762}
 * \req{30180_SWReqSpec_ADSP_Rating, 761}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void Compute2PtLaneCurveRadius(
    const struct CASP_boundary_S* const p_lane_boundary_1,
    const struct CASP_boundary_S* const p_lane_boundary_2,
    const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs,
    struct ELMO_ess_curv_filter_data_S* const filtering_data,
    struct ELMO_ess_curve_radius_S* const curve_radii_m)
{
    /* Only compute the radius for valid lanes */
    if ((CASP_BT_NONE != p_lane_boundary_1->type) && (CASP_BT_NONE != p_lane_boundary_2->type))
    {
        /* Curvature of the road in 1/m and its relevant data */
        f32 road_curvature;
        f32 center_lane_ax2;
        f32 center_lane_bx2;
        /* Lookahead point to use for the lookahead curve radius calculation */
        u8 lookahead_point;

        /* Determine the relevant center lane coefficients (here they will be doubled) */
        center_lane_ax2 = p_lane_boundary_1->polynomial.a + p_lane_boundary_2->polynomial.a;
        center_lane_bx2 = p_lane_boundary_1->polynomial.b + p_lane_boundary_2->polynomial.b;

        /****************/
        /* Front Bumper */
        /****************/
        /* Line curvature (line_curvature) at x coordinate: y''(x) = 6ax + 2b [1/m]
         * we are simplifying here to take into account the doubled a and b coefficients */
        road_curvature = (3.0F * center_lane_ax2 * p_ess_activation_inputs->front_bumper_pos_m) + center_lane_bx2;

        /* Filter the curvature */
        road_curvature = ELMO02_LowPassFilter(road_curvature,
                                              g_elmo_ess.p_config->curvature_filter_param,
                                              filtering_data->prev_curvature_fb);
        filtering_data->prev_curvature_fb = road_curvature;

        /* Process the curvature to determine the radius */
        curve_radii_m->abs_curve_radius_fb_m = CalculateAbsCurveRadius(road_curvature);

        /***************/
        /*  Lookahead  */
        /***************/
        /* The lookahead point should be the minimum between both detect_end values and the maximum lookahead distance */
        lookahead_point =
            MTLI_MinU8(p_lane_boundary_1->unextended_detect_end_m, p_lane_boundary_2->unextended_detect_end_m);
        lookahead_point = MTLI_MinU8(lookahead_point, g_elmo_ess.p_config->max_lookahead_distance_m);

        /* Line curvature (line_curvature) at x coordinate: y''(x) = 6ax + 2b [1/m]
         * we are simplifying here to take into account the doubled a and b coefficients */
        road_curvature = (3.0F * center_lane_ax2 * (f32)lookahead_point) + center_lane_bx2;

        /* Filter the curvature */
        road_curvature = ELMO02_LowPassFilter(road_curvature,
                                              g_elmo_ess.p_config->curvature_filter_param,
                                              filtering_data->prev_curvature_lah);
        filtering_data->prev_curvature_lah = road_curvature;

        /* Process the curvature to determine the radius */
        curve_radii_m->abs_curve_radius_lah_m = CalculateAbsCurveRadius(road_curvature);
    }
    else
    {
        /* Output max value */
        curve_radii_m->abs_curve_radius_fb_m = U16_MAX;
        curve_radii_m->abs_curve_radius_lah_m = U16_MAX;
        /* Also reset the filters */
        filtering_data->prev_curvature_fb = 0.0F;
        filtering_data->prev_curvature_lah = 0.0F;
    }
}


/**
 * \brief The function determines if a boundary is usable for ESS
 * \param[in]  p_boundary   pointer to the ego lane boundary
 * \return     is the boundary usable for ESS
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 755}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T IsBoundaryUseable4Ess(const struct CASP_boundary_S* const p_boundary,
                                    const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs)
{
    bool_T bnd_is_ess_usable = FALSE;

    /* The boundary has to be valid, detected and valid at front bumper position and have a min detect end */
    if (   (CASP_BT_NONE != p_boundary->type)
        && (CASP_FLU_LONGI != p_boundary->func_lane_usability)
        && ((f32)p_boundary->detect_start_m <= p_ess_activation_inputs->front_bumper_pos_m)
        && (g_elmo_ess.p_config->min_usable_line_length_m <= p_boundary->unextended_detect_end_m)
        && (   (CASP_LQ_DETECTED == p_boundary->quality)
            || ( (CASP_LQ_VIRTUAL == p_boundary->quality) && (CASP_LO_EXTENDED == p_boundary->origin) )
           )
       )
    {
        bnd_is_ess_usable = TRUE;
    }

    return bnd_is_ess_usable;
}

/**
 * \brief The function determines if the detection of an adjacent lane is stable
 * \param[in]  p_ess_activation_inputs  Pointer to the struct needed to compute the ESS activation data
 * \param[in]  p_lane_detection_data    Pointer to the lane detection/stability data for the relevant lane
 * \return     is the next lane detection stable
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 760}
 * \req{30180_SWReqSpec_ADSP_Rating, 767}
 * \req{30180_SWReqSpec_ADSP_Rating, 758}
 * \req{30180_SWReqSpec_ADSP_Rating, 765}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T IsLaneDetectionStable(
    const struct ELMO_ess_activation_inputs_S *const p_ess_activation_inputs,
    struct ELMO_ess_lane_stability_data_S* const p_lane_detection_data)
{
    /* We need to reset the timer if the type of the outer lane boundary used changes or if it's not detected */
    if (   (ESS_NO_DETECTED_ADJ_LANE != p_lane_detection_data->adj_lane_status)
        && (p_lane_detection_data->adj_lane_status == p_lane_detection_data->prev_adj_lane_status) )
    {
        if (p_lane_detection_data->detect_timer_lane_ms < g_elmo_ess.p_config->min_stability_detection_time_ms)
        {
            p_lane_detection_data->detect_timer_lane_ms += p_ess_activation_inputs->elapsed_time_ms;
        }
    }
    else
    {
        /* reset the timer */
        p_lane_detection_data->detect_timer_lane_ms = 0U;
    }

    /* This is to make sure that we set the adjacent lane to drivable as soon as we hit the timing */
    return (p_lane_detection_data->detect_timer_lane_ms >= g_elmo_ess.p_config->min_stability_detection_time_ms);
}

/**
 * \brief The function to compute the width between 2 boundaries.
 * \param[in]   p_polynomial_1          Pointer to polynomial of the first boundary
 * \param[in]   p_polynomial_2          Pointer to polynomial of the second boundary
 * \param[in]   x_compute               The x coordinate at which to compute lane width
 * \return TRUE if the computation is successful, FALSE otherwise
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 759}
 * \req{30180_SWReqSpec_ADSP_Rating, 766}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static f32 ComputeWidthBtw2Boundaries4Ess(
    const struct MTLI_cubic_polynomial_f32_S* const p_polynomial_1,
    const struct MTLI_cubic_polynomial_f32_S* const p_polynomial_2,
    f32 x_compute)
{
    bool_T calc_ok;
    struct MTLI_cubic_polynomial_f32_S center_line = { 0 };
    f32 derivative;
    f32 offset_1, offset_2;
    f32 delta_y_m;
    f32 base_number;
    f32 lane_width_m;

    /* Compute the center line of line1 and line2 */
    center_line.a = (p_polynomial_1->a + p_polynomial_2->a) / 2.0F;
    center_line.b = (p_polynomial_1->b + p_polynomial_2->b) / 2.0F;
    center_line.c = (p_polynomial_1->c + p_polynomial_2->c) / 2.0F;
    /* The d coefficient is not relevant for the derivative calculation */

    /* Compute the derivative of center line */
    calc_ok = MTLI_EvalDerivPoly3rdDegF32(&derivative, &center_line, x_compute);

    calc_ok = MTLI_EvalPoly3rdDegF32(&offset_1, p_polynomial_1, x_compute) && calc_ok;
    calc_ok = MTLI_EvalPoly3rdDegF32(&offset_2, p_polynomial_2, x_compute) && calc_ok;
    delta_y_m = MTLI_AbsSatDiffF32(offset_1, offset_2);

    calc_ok = MTLI_SqrtF32(&base_number, 1.0F + (derivative*derivative)) && calc_ok;
    XELMO02_ERRT(calc_ok, ERRT_LOW);

    lane_width_m = delta_y_m / base_number;

    return lane_width_m;
}

/**
 * \brief The function checks the ESS lane width conditions
 * \param[in]  p_ego_lane_bnd          pointer to the ego lane boundary on the other side
 * \param[in]  p_inner_adj_lane_bnd    pointer to the inner adjacent lane boundary
 * \param[in]  p_outer_adj_lane_bnd    pointer to the outer adjacent lane boundary
 * \param[in]  p_relevant_road_edge    pointer to the road edge of the relevant side
 * \param[in]  p_ess_activation_inputs Pointer to the struct needed to compute the ESS activation data
 * \return     are width conditions fulfilled
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 759}
 * \req{30180_SWReqSpec_ADSP_Rating, 766}
 * \req{30180_SWReqSpec_ADSP_Rating, 758}
 * \req{30180_SWReqSpec_ADSP_Rating, 765}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T CheckLaneWidthConditions4Ess(
        const struct CASP_boundary_S* const p_ego_lane_bnd,
        const struct CASP_boundary_S* const p_inner_adj_lane_bnd,
        const struct CASP_boundary_S* const p_outer_adj_lane_bnd,
        const struct CASP_boundary_S* const p_relevant_road_edge,
        const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs)
{
    /* Does a road edge on the relevant side exist? */
    bool_T does_re_exist = (CASP_BT_NONE != p_relevant_road_edge->type);
    /* Are ego and adjacent lanes (at both font bumper and lookahead) wide enough ? */
    bool_T are_min_lane_widths_valid;
    /* Are lane width values within tolerance value of stable lane width? */
    bool_T are_lane_widths_within_tol = TRUE;
    /* Distance to use for lookahead width calculations */
    u8 intermediate_dist_m;
    f32 lookahead_dist_m;
    /* Lane width values to check */
    f32 ego_lane_width_bumper_m, adj_lane_width_bumper_m, ego_lane_width_lookahead_m, adj_lane_width_lookahead_m;
    /* Tolerance value for the stable lane width tolerance check */
    f32 lane_width_tolerance_m;
    f32 min_drivable_lane_width_thrs_m =
        (f32)g_elmo_ess.p_config->min_drivable_lane_width_thrs_cm * MTLI_CM_TO_M_F32;

    /********************************************/
    /* Determine the relevant lane width values */
    /********************************************/
    /***** at front bumper level *****/
    ego_lane_width_bumper_m = ComputeWidthBtw2Boundaries4Ess(&p_ego_lane_bnd->polynomial,
                                                             &p_inner_adj_lane_bnd->polynomial,
                                                             p_ess_activation_inputs->front_bumper_pos_m);
    adj_lane_width_bumper_m = ComputeWidthBtw2Boundaries4Ess(&p_inner_adj_lane_bnd->polynomial,
                                                             &p_outer_adj_lane_bnd->polynomial,
                                                             p_ess_activation_inputs->front_bumper_pos_m);

    /* Determine the lookahead distance to use,
     * it should be the minimum unextended detect end amongst the ego and adjacent lane boundaries
     * That value should not be above the max allowed distance */
    intermediate_dist_m =
        MTLI_MinU8(p_ego_lane_bnd->unextended_detect_end_m, p_inner_adj_lane_bnd->unextended_detect_end_m);
    intermediate_dist_m = MTLI_MinU8(intermediate_dist_m, p_outer_adj_lane_bnd->unextended_detect_end_m);
    lookahead_dist_m = (f32)MTLI_MinU8(intermediate_dist_m, g_elmo_ess.p_config->max_lookahead_distance_m);

    /***** at lookahead level *****/
    ego_lane_width_lookahead_m = ComputeWidthBtw2Boundaries4Ess(&p_ego_lane_bnd->polynomial,
                                                                &p_inner_adj_lane_bnd->polynomial,
                                                                lookahead_dist_m);
    adj_lane_width_lookahead_m = ComputeWidthBtw2Boundaries4Ess(&p_inner_adj_lane_bnd->polynomial,
                                                                &p_outer_adj_lane_bnd->polynomial,
                                                                lookahead_dist_m);

    /****************************************************************************/
    /* Check if the lane width values are within range of the stable lane width */
    /****************************************************************************/
    /* Determine the front bumper width tolerance based on the stable lane width */
    lane_width_tolerance_m = (p_ess_activation_inputs->stable_lane_width_m *
                              (f32)g_elmo_ess.p_config->max_lane_width_tolerance_pct)
                             / 100.0F;
    if (MTLI_AbsSatDiffF32(ego_lane_width_bumper_m, p_ess_activation_inputs->stable_lane_width_m)
        > lane_width_tolerance_m)
    {
        are_lane_widths_within_tol = FALSE;
    }
    if (MTLI_AbsSatDiffF32(adj_lane_width_bumper_m, p_ess_activation_inputs->stable_lane_width_m)
        > lane_width_tolerance_m)
    {
        are_lane_widths_within_tol = FALSE;
    }

    /* Determine the lookahead width tolerance based on the stable lane width */
    lane_width_tolerance_m = (p_ess_activation_inputs->stable_lane_width_m *
                              (f32)g_elmo_ess.p_config->max_lane_width_tolerance_lookahead_pct)
                             / 100.0F;
    if (MTLI_AbsSatDiffF32(ego_lane_width_lookahead_m, p_ess_activation_inputs->stable_lane_width_m)
        > lane_width_tolerance_m)
    {
        are_lane_widths_within_tol = FALSE;
    }
    if (MTLI_AbsSatDiffF32(adj_lane_width_lookahead_m, p_ess_activation_inputs->stable_lane_width_m)
        > lane_width_tolerance_m)
    {
        are_lane_widths_within_tol = FALSE;
    }

    /*****************************************************************************************************/
    /* Check if the lane width values are above minimum threshold (extra safety margin in absence or RE) */
    /*****************************************************************************************************/
    /* Adjust the width values for the adjacent lane in cases where no road edge is detected */
    if (!does_re_exist)
    {
        adj_lane_width_bumper_m    -= (f32)g_elmo_ess.p_config->safety_margin_in_abs_of_re_cm * MTLI_CM_TO_M_F32;
        adj_lane_width_lookahead_m -= (f32)g_elmo_ess.p_config->safety_margin_in_abs_of_re_cm * MTLI_CM_TO_M_F32;
    }
    /* Add a safety margin in case the outer boundary used is a road edge */
    if (p_outer_adj_lane_bnd->type == p_relevant_road_edge->type)
    {
        adj_lane_width_bumper_m    -= (f32)g_elmo_ess.p_config->safety_margin_re_cm * MTLI_CM_TO_M_F32;
        adj_lane_width_lookahead_m -= (f32)g_elmo_ess.p_config->safety_margin_re_cm * MTLI_CM_TO_M_F32;
    }
    /* Determine the lane width validity flag */
    are_min_lane_widths_valid = ego_lane_width_bumper_m > min_drivable_lane_width_thrs_m;
    are_min_lane_widths_valid = are_min_lane_widths_valid &&
                               (adj_lane_width_bumper_m > min_drivable_lane_width_thrs_m);
    are_min_lane_widths_valid = are_min_lane_widths_valid &&
                               (ego_lane_width_lookahead_m > min_drivable_lane_width_thrs_m);
    are_min_lane_widths_valid = are_min_lane_widths_valid &&
                               (adj_lane_width_lookahead_m > min_drivable_lane_width_thrs_m);

    return (are_min_lane_widths_valid && are_lane_widths_within_tol);
}

/**
 * \brief The function determines if an adjacent lane is drivable
 * \param[in]  p_ego_lane_bnd          pointer to the ego lane boundary on the other side
 * \param[in]  p_inner_adj_lane_bnd    pointer to the inner adjacent lane boundary
 * \param[in]  p_outer_adj_lane_bnd    pointer to the outer adjacent lane boundary
 * \param[in]  p_relevant_road_edge    pointer to the road edge of the relevant side
 * \param[in]  p_ess_activation_inputs Pointer to the struct needed to compute the ESS activation data
 * \param[in]  lane_stability_data     Storage for the lane stability data of the adjacent lane
 * \return     is the next lane drivable
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 760}
 * \req{30180_SWReqSpec_ADSP_Rating, 759}
 * \req{30180_SWReqSpec_ADSP_Rating, 758}
 * \req{30180_SWReqSpec_ADSP_Rating, 767}
 * \req{30180_SWReqSpec_ADSP_Rating, 766}
 * \req{30180_SWReqSpec_ADSP_Rating, 765}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T IsNextLaneDrivable(
        const struct CASP_boundary_S* const p_ego_lane_bnd,
        const struct CASP_boundary_S* const p_inner_adj_lane_bnd,
        const struct CASP_boundary_S* const p_outer_adj_lane_bnd,
        const struct CASP_boundary_S* const p_relevant_road_edge,
        const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs,
        struct ELMO_ess_lane_stability_data_S* const lane_stability_data)
{
    /* Is the adjacent lane drivable? */
    bool_T is_adj_lane_drivable = FALSE;

    /* Check the lane width conditions necessary for ESS activation only when we have a stable detection
     * of the adjacent lane boundaries and a detected ego lane */
    if (   (IsLaneDetectionStable(p_ess_activation_inputs, lane_stability_data))
        && (CASP_BT_NONE != p_ego_lane_bnd->type))
    {
        is_adj_lane_drivable = CheckLaneWidthConditions4Ess(
            p_ego_lane_bnd,
            p_inner_adj_lane_bnd,
            p_outer_adj_lane_bnd,
            p_relevant_road_edge,
            p_ess_activation_inputs);
    }

    return (is_adj_lane_drivable);
}


/**
 * \brief The function computes the distance to a road edge (set to SI16_MAX if the RE is not usable)
 * \param[in]  p_road_edge   pointer to the road edge data
 * \param[in]  p_ess_activation_inputs Pointer to the struct needed to compute the ESS activation data
 * \param[in]  is_re_usable  flag indicating if the road edge is usable for ESS purposes
 * \return     distance to the road edge
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, TBD}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static si16 ProcessRoadEdgeData(
    const struct CASP_boundary_S *const p_road_edge,
    const struct ELMO_ess_activation_inputs_S *const p_ess_activation_inputs,
    u16 *const re_detection_timer_ms,
    bool_T is_re_usable)
{
    bool_T calc_ok;
    /* Set max SI16 to indicate that the RE is not usable for ESS */
    si16 dist_to_re_cm = SI16_MAX;

    if (is_re_usable)
    {
        if (g_elmo_ess.p_config->min_re_stability_detect_time_ms > *re_detection_timer_ms)
        {
            *re_detection_timer_ms += p_ess_activation_inputs->elapsed_time_ms;
        }
        else
        {
            f32 dist_to_re_m;
            calc_ok = MTLI_EvalPoly3rdDegF32(&dist_to_re_m, &p_road_edge->polynomial,
                                             p_ess_activation_inputs->front_bumper_pos_m);
            XELMO02_ERRT(calc_ok, ERRT_LOW);
            dist_to_re_cm = MTLI_ConvRoundF32ToSi16(dist_to_re_m * MTLI_M_TO_CM_F32);
        }
    }
    else
    {
        *re_detection_timer_ms = 0U;
    }

    return dist_to_re_cm;
}


/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 *  \brief The function processes the road model in order to compute the ESS activation data
 * \param[in]  p_road_model            Pointer to input road boundaries
 * \param[in]  p_ess_activation_inputs A struct containing the data needed to compute the ESS activation data
 * \param[out] p_ess_activation_data   Pointer to the output structure for ESS activation data
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 744}
 * \req{30180_SWReqSpec_ADSP_Rating, 751}
 * \req{30180_SWReqSpec_ADSP_Rating, 752}
 * \req{30180_SWReqSpec_ADSP_Rating, 756}
 * \req{30180_SWReqSpec_ADSP_Rating, 754}
 * \req{30180_SWReqSpec_ADSP_Rating, 753}
 * \req{30180_SWReqSpec_ADSP_Rating, 763}
 * \req{30180_SWReqSpec_ADSP_Rating, 762}
 * \req{30180_SWReqSpec_ADSP_Rating, 761}
 * \req{30180_SWReqSpec_ADSP_Rating, 760}
 * \req{30180_SWReqSpec_ADSP_Rating, 759}
 * \req{30180_SWReqSpec_ADSP_Rating, 758}
 * \req{30180_SWReqSpec_ADSP_Rating, 767}
 * \req{30180_SWReqSpec_ADSP_Rating, 766}
 * \req{30180_SWReqSpec_ADSP_Rating, 765}

 *
 * \verification
 * \vrevw
 * \vunit
 */
void ELMO02_ProcessEssActivationData(
        const struct CASP_road_model_S* const p_road_model,
        const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs,
        struct CASP_ess_activation_data_S* const p_ess_activation_data)
{
    /* Data to store the curve radii for lanes at 2 different positions (front bumper and lookahead) */
    struct ELMO_ess_curve_radius_S curve_radius_data;
    /* Pointers to the outer lane boundaries to use for the left/right adjacent lanes */
    /* Dummy boundary to use for init */
    const struct CASP_boundary_S dummy_bnd = { 0 };
    const struct CASP_boundary_S* p_outer_left_lane_bnd  = &dummy_bnd;
    const struct CASP_boundary_S* p_outer_right_lane_bnd = &dummy_bnd;

    /*************************************************/
    /* Usability of the the relevant lane boundaries */
    /*************************************************/
        /* left */
    bool_T is_left_bnd_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_L], p_ess_activation_inputs);
    bool_T is_left_left_bnd_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_LL], p_ess_activation_inputs);
    bool_T is_left_road_edge_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_RBL], p_ess_activation_inputs);
    /* right */
    bool_T is_right_bnd_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_R], p_ess_activation_inputs);
    bool_T is_right_right_bnd_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_RR], p_ess_activation_inputs);
    bool_T is_right_road_edge_usable =
        IsBoundaryUseable4Ess(&p_road_model->boundaries[CASP_BOUNDARY_IDX_RBR], p_ess_activation_inputs);

    /****************************************************/
    /* Crossability of the the relevant lane boundaries */
    /****************************************************/
    /* Lines are considered crossable only if they are dashed */
    p_ess_activation_data->is_left_lane_bound_crossable =
        (CASP_BT_DASHED == p_road_model->boundaries[CASP_BOUNDARY_IDX_L].type);
    p_ess_activation_data->is_right_lane_bound_crossable =
        (CASP_BT_DASHED == p_road_model->boundaries[CASP_BOUNDARY_IDX_R].type);

    /************************************/
    /* Forward the lane types from ROMO */
    /************************************/
    p_ess_activation_data->adj_lane_type_left = p_road_model->adj_lane_type_left;
    p_ess_activation_data->adj_lane_type_right = p_road_model->adj_lane_type_right;

    /****************************************************************************************************/
    /* Check if the left adjacent lane is detected and determine its type and the outer boundary to use */
    /****************************************************************************************************/
    if (is_left_bnd_usable)
    {
        if (is_left_left_bnd_usable)
        {
            g_elmo_ess.left_lane_stability_data.adj_lane_status = ESS_LANE_MARK_ADJ_LANE_BDN;
            p_outer_left_lane_bnd = &p_road_model->boundaries[CASP_BOUNDARY_IDX_LL];
        }
        else if (is_left_road_edge_usable)
        {
            g_elmo_ess.left_lane_stability_data.adj_lane_status = ESS_ROAD_EDGE_ADJ_LANE_BDN;
            p_outer_left_lane_bnd = &p_road_model->boundaries[CASP_BOUNDARY_IDX_RBL];
        }
        else
        {
            /* Do nothing, left_lane_stability_data.adj_lane_status was initialized to ESS_NO_DETECTED_ADJ_LANE */
        }
    }

    /*****************************************************************************************************/
    /* Check if the right adjacent lane is detected and determine its type and the outer boundary to use */
    /*****************************************************************************************************/
    if (is_right_bnd_usable)
    {
        if (is_right_right_bnd_usable)
        {
            g_elmo_ess.right_lane_stability_data.adj_lane_status = ESS_LANE_MARK_ADJ_LANE_BDN;
            p_outer_right_lane_bnd = &p_road_model->boundaries[CASP_BOUNDARY_IDX_RR];
        }
        else if (is_right_road_edge_usable)
        {
            g_elmo_ess.right_lane_stability_data.adj_lane_status = ESS_ROAD_EDGE_ADJ_LANE_BDN;
            p_outer_right_lane_bnd = &p_road_model->boundaries[CASP_BOUNDARY_IDX_RBR];
        }
        else
        {
            /* Do nothing, right_lane_stability_data.adj_lane_status was initialized to ESS_NO_DETECTED_ADJ_LANE */
        }
    }

    /**************************************************/
    /* Determine if left and right lanes are drivable */
    /**************************************************/
    p_ess_activation_data->is_left_lane_drivable =
        IsNextLaneDrivable(&p_road_model->boundaries[CASP_BOUNDARY_IDX_R],
                           &p_road_model->boundaries[CASP_BOUNDARY_IDX_L],
                           p_outer_left_lane_bnd,
                           &p_road_model->boundaries[CASP_BOUNDARY_IDX_RBL],
                           p_ess_activation_inputs,
                           &g_elmo_ess.left_lane_stability_data);

    p_ess_activation_data->is_right_lane_drivable =
        IsNextLaneDrivable(&p_road_model->boundaries[CASP_BOUNDARY_IDX_L],
                           &p_road_model->boundaries[CASP_BOUNDARY_IDX_R],
                           p_outer_right_lane_bnd,
                           &p_road_model->boundaries[CASP_BOUNDARY_IDX_RBR],
                           p_ess_activation_inputs,
                           &g_elmo_ess.right_lane_stability_data);

    /****************************************************/
    /* Determine the curve radii for the relevant lanes */
    /****************************************************/
    /* Ego lane */
    Compute2PtLaneCurveRadius(&p_road_model->boundaries[CASP_BOUNDARY_IDX_L],
                              &p_road_model->boundaries[CASP_BOUNDARY_IDX_R],
                              p_ess_activation_inputs,
                              &g_elmo_ess.ego_lane_curv_filter_data,
                              &curve_radius_data);
    p_ess_activation_data->ego_curve_radius_bump_m  = curve_radius_data.abs_curve_radius_fb_m;
    p_ess_activation_data->ego_curve_radius_looka_m = curve_radius_data.abs_curve_radius_lah_m;

    /* Adjacent left lane */
    Compute2PtLaneCurveRadius(&p_road_model->boundaries[CASP_BOUNDARY_IDX_L],
                              p_outer_left_lane_bnd,
                              p_ess_activation_inputs,
                              &g_elmo_ess.left_lane_curv_filter_data,
                              &curve_radius_data);
    p_ess_activation_data->left_lane_curve_radius_bump_m  = curve_radius_data.abs_curve_radius_fb_m;
    p_ess_activation_data->left_lane_curve_radius_looka_m = curve_radius_data.abs_curve_radius_lah_m;

    /* Adjacent right lane */
    Compute2PtLaneCurveRadius(&p_road_model->boundaries[CASP_BOUNDARY_IDX_R],
                              p_outer_right_lane_bnd,
                              p_ess_activation_inputs,
                              &g_elmo_ess.right_lane_curv_filter_data,
                              &curve_radius_data);
    p_ess_activation_data->right_lane_curve_radius_bump_m  = curve_radius_data.abs_curve_radius_fb_m;
    p_ess_activation_data->right_lane_curve_radius_looka_m = curve_radius_data.abs_curve_radius_lah_m;

    /****************************************************************/
    /* Store the adjacent lane detection statuses to use next cycle */
    /****************************************************************/
    g_elmo_ess.left_lane_stability_data.prev_adj_lane_status = g_elmo_ess.left_lane_stability_data.adj_lane_status;
    g_elmo_ess.right_lane_stability_data.prev_adj_lane_status = g_elmo_ess.right_lane_stability_data.adj_lane_status;

    /****************************************************/
    /* Data for the road edge use cases */
    /****************************************************/
    p_ess_activation_data->dist_left_re_cm  =
        ProcessRoadEdgeData(&p_road_model->boundaries[CASP_BOUNDARY_IDX_RBL],
                            p_ess_activation_inputs,
                            &g_elmo_ess.left_re_detect_timer_ms,
                            is_left_road_edge_usable);
    p_ess_activation_data->dist_right_re_cm =
        ProcessRoadEdgeData(&p_road_model->boundaries[CASP_BOUNDARY_IDX_RBR],
                            p_ess_activation_inputs,
                            &g_elmo_ess.right_re_detect_timer_ms,
                            is_right_road_edge_usable);
}


/**
 * \brief This function performs the reset of the LCS state machine
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 487}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ELMO02_ResetEssActivationData(void)
{
    (void)memset(&g_elmo_ess.left_lane_stability_data, 0, sizeof(g_elmo_ess.left_lane_stability_data));
    (void)memset(&g_elmo_ess.right_lane_stability_data, 0, sizeof(g_elmo_ess.right_lane_stability_data));
    (void)memset(&g_elmo_ess.ego_lane_curv_filter_data, 0, sizeof(g_elmo_ess.ego_lane_curv_filter_data));
    (void)memset(&g_elmo_ess.left_lane_curv_filter_data, 0, sizeof(g_elmo_ess.left_lane_curv_filter_data));
    (void)memset(&g_elmo_ess.right_lane_curv_filter_data, 0, sizeof(g_elmo_ess.right_lane_curv_filter_data));
    g_elmo_ess.left_re_detect_timer_ms  = 0U;
    g_elmo_ess.right_re_detect_timer_ms = 0U;
}


/**
 *\brief This function sets the configuration necessary for the LCS state machine
 * \param[in] p_lcs_config Pointer to LCS configuration structure.
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 467}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ELMO02_SetEssSpecificConfig(const struct ELMO02_ess_specific_cfg_S* p_ess_config)
{
    g_elmo_ess.p_config = p_ess_config;
}
/**
 * end of doxygen command addtogroup
 * \}
 */

