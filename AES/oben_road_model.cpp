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

/** \file oben_road_model.cpp
 * \ingroup OBEN
 * \brief OBEN Road Model
 */

#include "dstdbool.h"
#include "dfloat.h"
#include "tmp_pdf.h"

#include "oben_road_model.h"
#include "oben_dynamic_object.hpp"

#include "errt.h"
#include "casp_lne.h"
#include "casp_ego.h"
#include "mtlisiconv.h"


namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

/**
 * \brief Road Model Constructor.
 */
RoadModel::RoadModel(const CASP_road_model_S &road_model, const full_cfg_S &full_cfg):
        m_road_model(&road_model), m_full_cfg(&full_cfg),
        m_left_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_L]),
        m_rght_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_R]),
        m_left_left_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_LL]),
        m_rght_rght_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_RR]),
        m_left_road_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_RBL]),
        m_rght_road_boundary(road_model.boundaries[CASP_BOUNDARY_IDX_RBR]),
        m_tracked_left_left_boundary(road_model.tracked_boundaries[0]),
        m_tracked_left_boundary(road_model.tracked_boundaries[1]),
        m_tracked_rght_boundary(road_model.tracked_boundaries[2]),
        m_tracked_rght_rght_boundary(road_model.tracked_boundaries[3]),
        m_left_lane_radius(0.0F), m_right_lane_radius(0.0F)
{
    ComputeCurveRadius();
}

/**
 * \brief Perform virtual lane narrowing.
 *
 * \param[in] obj
 * \param[out] ego_left_bound_poly_narrowed
 * \param[out] ego_rght_bound_poly_narrowed
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 278}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void RoadModel::PerformVln(
    DynamicObject& obj,
    MTLI_cubic_polynomial_f32_S &ego_left_bound_poly_narrowed,
    MTLI_cubic_polynomial_f32_S &ego_rght_bound_poly_narrowed,
    const MTLI_cubic_polynomial_f32_S &ego_path_poly) const
{
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_PERFORM_VLN);
#endif
    const f32 half_ego_width_m = (static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.vehicle_width_cm) * 0.5F) * MTLI_CM_TO_M_F32;
    f32 max_half_lane_width_m;
    f32 width_add_m;
    
    ego_left_bound_poly_narrowed = m_left_boundary.polynomial;
    ego_rght_bound_poly_narrowed = m_rght_boundary.polynomial;
    
    if ((CASP_MT_STATIONARY == obj.GetMotionType()) && (CASP_C_PEDESTRIAN != obj.GetClass()))
    {
        width_add_m = Lookup(m_full_cfg->cfg.long_dist_vln_static_m, m_full_cfg->cfg.max_add_width_vln_static_m,
            OBEN_VLN_LOOKUP_SIZE, obj.X());
    }
    else
    {
        width_add_m = Lookup(m_full_cfg->cfg.long_dist_vln_dynamic_m, m_full_cfg->cfg.max_add_width_vln_dynamic_m,
            OBEN_VLN_LOOKUP_SIZE, obj.X());
    }

    max_half_lane_width_m = half_ego_width_m + width_add_m;
    
    const f32 left_offset = MTLI_MaxF32(ego_left_bound_poly_narrowed.d - max_half_lane_width_m, 0.0F);
    const f32 right_offset = MTLI_AbsF32(MTLI_MinF32(ego_rght_bound_poly_narrowed.d + max_half_lane_width_m, 0.0F));

    const f32 poly_y_left = EvaluatePoly(obj.X(), &ego_left_bound_poly_narrowed);
    const f32 poly_y_right = EvaluatePoly(obj.X(), &ego_rght_bound_poly_narrowed);
    const f32 lane_width_obj = poly_y_left - poly_y_right;

    const f32 min_lane_width_m = 2.75F;
    const f32 eps = 0.01F;

    if ((lane_width_obj - left_offset - right_offset) >= min_lane_width_m)
    {
        const f32 shortest_bound_detect_end_m = (this->GetRightBoundDetectRange()) <= (this->GetLeftBoundDetectRange())? 
                                                (this->GetRightBoundDetectRange()) : (this->GetLeftBoundDetectRange());
        const f32 host_lw_before_narrowing = ego_left_bound_poly_narrowed.d - ego_rght_bound_poly_narrowed.d;
        const f32 lane_width_thresh_m = Lookup(m_full_cfg->cfg.vlane_obj_long_dist_m, m_full_cfg->cfg.add_to_host_lane_width_thrs_m, 
                                                OBEN_VLANE_LOOKUP_SIZE, obj.X());

        ego_left_bound_poly_narrowed.d -= left_offset;
        ego_rght_bound_poly_narrowed.d += right_offset;
        
        /*check that lane width at object position is wider than lane width at host position 
         *by enough threshold whic may lead to abnormal boundary at object's position */     
        if ((obj.X() < shortest_bound_detect_end_m)
            && (lane_width_obj >= (host_lw_before_narrowing + lane_width_thresh_m)))
        {
            const f32 poly_y_path = EvaluatePoly(obj.X(), &ego_path_poly);
            const f32 lane_width_obj_wo_quarter_m = (3.0F* lane_width_obj)/ 4.0F;
            const f32 host_lw_after_narrowing = ego_left_bound_poly_narrowed.d - ego_rght_bound_poly_narrowed.d;      

            /* check that path is on left of rght boundary else intersection takes place between path and boundary at
            or before object's position */
            const f32 right_bound_path_dist_m = (poly_y_path > poly_y_right)? (poly_y_path - poly_y_right) : 0.0F; 
            const bool_T rght_bound_path_intersect = (poly_y_path > poly_y_right)? FALSE : TRUE; 

            /* check that path is on right of left boundary else intersection takes place between path and boundary at
            or before object's position */
            const f32 left_bound_path_dist_m = (poly_y_path < poly_y_left)? (poly_y_left - poly_y_path) : 0.0F; 
            const bool_T left_bound_path_intersect = (poly_y_path < poly_y_left)? FALSE: TRUE; 

            /* check that path is far enough from right boundary 
            and ego path is directing to left or left boundary is perfectly straight */
            if ((FALSE == obj.GetVlnFlag())
             && (CASP_LQ_DETECTED == m_left_boundary.quality) 
             && (right_bound_path_dist_m >= lane_width_obj_wo_quarter_m)
             && ((TRUE == left_bound_path_intersect)
                 || ((left_bound_path_dist_m - left_offset) <= (host_lw_after_narrowing/4.0F))
                 || (this->GetLeftCurveRadius()>= 1000.0F)))                                                                     
            {
                /*create right virtual lane parallel to the most trusted left lane boundary*/
                obj.SetVlnFlag(TRUE);
                ego_rght_bound_poly_narrowed.a = ego_left_bound_poly_narrowed.a;
                ego_rght_bound_poly_narrowed.b = ego_left_bound_poly_narrowed.b;
                ego_rght_bound_poly_narrowed.c = ego_left_bound_poly_narrowed.c;
            }

            /* check that path is far enough from left boundary 
            and ego path is directing to right or right boundary is perfectly straight */
            else if ((FALSE == obj.GetVlnFlag())
                  && (CASP_LQ_DETECTED == m_rght_boundary.quality) 
                  && (left_bound_path_dist_m >= lane_width_obj_wo_quarter_m)
                  && ((TRUE == rght_bound_path_intersect)
                    || ((right_bound_path_dist_m - right_offset) <= (host_lw_after_narrowing/4.0F))
                    || (this->GetRightCurveRadius() >= 1000.0F)))                     
            {
                /*create left virtual lane parallel to the most trusted right lane boundary*/
                obj.SetVlnFlag(TRUE);
                ego_left_bound_poly_narrowed.a = ego_rght_bound_poly_narrowed.a ;
                ego_left_bound_poly_narrowed.b = ego_rght_bound_poly_narrowed.b ;
                ego_left_bound_poly_narrowed.c = ego_rght_bound_poly_narrowed.c ;
            }

            /* hysteresis part */
            else if ((TRUE == obj.GetVlnFlag())
                  && (CASP_LQ_DETECTED == m_left_boundary.quality)
                  && (right_bound_path_dist_m >= (lane_width_obj_wo_quarter_m - 0.1F))
                  && ((TRUE == left_bound_path_intersect)
                    || ((left_bound_path_dist_m - left_offset) <= ((host_lw_after_narrowing/4.0F) + 0.1F))
                    || (this->GetLeftCurveRadius() >= 900.0F)))           
            {
                ego_rght_bound_poly_narrowed.a = ego_left_bound_poly_narrowed.a;
                ego_rght_bound_poly_narrowed.b = ego_left_bound_poly_narrowed.b;
                ego_rght_bound_poly_narrowed.c = ego_left_bound_poly_narrowed.c;
            }

            /* hysteresis part */
            else if ((TRUE == obj.GetVlnFlag())
                     && (CASP_LQ_DETECTED == m_rght_boundary.quality) 
                     && (left_bound_path_dist_m >= (lane_width_obj_wo_quarter_m - 0.1F))
                     && ((TRUE == rght_bound_path_intersect)
                        || ((right_bound_path_dist_m - right_offset) <= ((host_lw_after_narrowing/4.0F)+ 0.1F))
                        || (this->GetRightCurveRadius() >= 900.0F)))               
            {
                ego_left_bound_poly_narrowed.a = ego_rght_bound_poly_narrowed.a ;
                ego_left_bound_poly_narrowed.b = ego_rght_bound_poly_narrowed.b ;
                ego_left_bound_poly_narrowed.c = ego_rght_bound_poly_narrowed.c ;
            }

            else
            {
                obj.SetVlnFlag(FALSE);
            }
        }
        else
        {
            /* For Coverage*/
        }
    }
    else if ((lane_width_obj <= min_lane_width_m)
            || ((left_offset + right_offset) < eps))
    {
        /* keep boundaries */
    }
    else
    {
        ego_left_bound_poly_narrowed.d -= ((lane_width_obj - min_lane_width_m) * (left_offset / (left_offset + right_offset)));
        ego_rght_bound_poly_narrowed.d += ((lane_width_obj - min_lane_width_m) * (right_offset / (left_offset + right_offset)));

        if (   (obj.GetY_m() >= 0.0F)
            && (((obj.GetY_m() + (obj.YAbsSpeed() * 2.0F)) - ego_left_bound_poly_narrowed.d) <= 0.0F)
           )
        {
            ego_left_bound_poly_narrowed.d = m_left_boundary.polynomial.d;
        }
        else if (   (obj.GetY_m() <= 0.0F)
                 && (((obj.GetY_m() + (obj.YAbsSpeed() * 2.0F)) + ego_rght_bound_poly_narrowed.d) >= 0.0F)
                )
        {
            ego_rght_bound_poly_narrowed.d =  m_rght_boundary.polynomial.d;
        }
        else
        {
            /* coverage */
        }
    }
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_PERFORM_VLN);
#endif
}
/**
 * \brief Compute the width of the lane at the detect end.
 *
 * \param[in] left_poly
 * \param[in] right_poly
 * \param[out] lane width at the detect end
 */

f32 RoadModel::ComputeLaneWidthAtDetectEnd(
    const MTLI_cubic_polynomial_f32_S &left_poly,
    const MTLI_cubic_polynomial_f32_S &right_poly) const
{
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_LANE_WIDTH_AT_DETECT_END);
#endif
    const f32 detect_end_m = MTLI_MinF32(this->GetLeftBoundDetectRange(), this->GetRightBoundDetectRange());
    const f32 poly_y_left_m = EvaluatePoly(detect_end_m, &left_poly);
    const f32 poly_y_right_m = EvaluatePoly(detect_end_m, &right_poly);
    const f32 lane_width_at_detect_end_m = MTLI_AbsF32(poly_y_left_m - poly_y_right_m);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_COMPUTE_LANE_WIDTH_AT_DETECT_END);
#endif
    return lane_width_at_detect_end_m;
}

/**
 * \brief Compute the width of the lane at the start of detection (ego position).
 */
f32 RoadModel::ComputeLaneWidthAtDetectStart() const
{
    return MTLI_AbsF32(m_left_boundary.polynomial.d - m_rght_boundary.polynomial.d);
}

/**
 * \brief Get left anf right boundary for lane with provided lane_index.
 *
 * \param[in] lane_index
 * \param[in] obj
 * \param[out] requested_left_bound_poly
 * \param[out] requested_rght_bound_poly
 */
void RoadModel::GetLaneBoundaries(const LaneAssignment &lane_index,
                                  DynamicObject& obj,
                                  MTLI_cubic_polynomial_f32_S& requested_left_bound_poly,
                                  MTLI_cubic_polynomial_f32_S& requested_rght_bound_poly,
                                  const bool_T ego_lane_change,
                                  const MTLI_cubic_polynomial_f32_S& ego_path_polynomial) const
{
    MTLI_cubic_polynomial_f32_S ego_left_bound_poly;
    MTLI_cubic_polynomial_f32_S ego_rght_bound_poly;
    MTLI_cubic_polynomial_f32_S virtual_rght_bound_poly;
    MTLI_cubic_polynomial_f32_S virtual_left_bound_poly;

    const u16 dist_rear_axis_to_front_bump_cm = m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_front_bumper_cm
        + m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_rear_axis_cm;
    const f32 vehicle_length_m = static_cast<f32>(dist_rear_axis_to_front_bump_cm) * MTLI_CM_TO_M_F32;

    if (   (!ego_lane_change)
        && (this->GetLeftBoundDetectStart() <= vehicle_length_m)
        && (this->GetRightBoundDetectStart() <= vehicle_length_m)
        && (!obj.IsOnTheRear())
        && (1U == m_full_cfg->cfg.enable_vln_two_wheelers))
    {
        PerformVln(obj, ego_left_bound_poly, ego_rght_bound_poly, ego_path_polynomial);
    }
    else
    {
        ego_left_bound_poly = m_left_boundary.polynomial;
        ego_rght_bound_poly = m_rght_boundary.polynomial;
    }
    const f32 max_lane_width_m = 4.5F;
    const f32 ego_lane_width = MTLI_MinF32(m_left_boundary.polynomial.d - m_rght_boundary.polynomial.d, max_lane_width_m);
    const f32 lane_width_at_detect_end = MTLI_MinF32(
        this->ComputeLaneWidthAtDetectEnd(ego_left_bound_poly, ego_rght_bound_poly), max_lane_width_m);
    
    virtual_left_bound_poly = ego_rght_bound_poly;
    virtual_left_bound_poly.d += lane_width_at_detect_end;
    virtual_rght_bound_poly = ego_left_bound_poly;
    virtual_rght_bound_poly.d -= lane_width_at_detect_end;
    
    if ((OBEN_LA_LEFT_LEFT == lane_index) && (!obj.IsOnTheRear()))
    {
        if ( (TRUE == this->IsLeftLeftBoundDetected()) &&
             (this->GetLeftLeftBoundDetectRange() >= (obj.X() + (static_cast<f32>(obj.GetLength()) * 0.5F * MTLI_CM_TO_M_F32))) &&
             ( m_left_left_boundary.polynomial.d < (m_left_boundary.polynomial.d + ego_lane_width) ))
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += (ego_lane_width * 2.0F);           /*virtual shifted LLL*/
            requested_rght_bound_poly = m_left_left_boundary.polynomial;    /*detected LL*/
        }
        else
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += (ego_lane_width * 2.0F);
            requested_rght_bound_poly = m_left_boundary.polynomial;
            requested_rght_bound_poly.d += ego_lane_width;
        }
        if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
            && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj.X() > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
                requested_left_bound_poly.d += (ego_lane_width * 2.0F);
                requested_rght_bound_poly = virtual_left_bound_poly;
                requested_rght_bound_poly.d += ego_lane_width;
            }
        }
    }
    else if ((OBEN_LA_LEFT == lane_index) && (!obj.IsOnTheRear()))
    {
        if ( (TRUE == this->IsLeftBoundDetected()) &&
             (FALSE == this->IsLeftBoundVirtual()) && 
             (TRUE == this->IsLeftLeftBoundDetected()) && 
             (this->GetLeftLeftBoundDetectRange() >= (obj.X() + (static_cast<f32>(obj.GetLength()) * 0.5F * MTLI_CM_TO_M_F32))) &&
             ( m_left_left_boundary.polynomial.d < (m_left_boundary.polynomial.d + ego_lane_width) ))
        {
            requested_left_bound_poly = m_left_left_boundary.polynomial;
            requested_rght_bound_poly = ego_left_bound_poly;
        }
        else
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += ego_lane_width;
            requested_rght_bound_poly = ego_left_bound_poly;
        }
        if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
            && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj.X() > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
                requested_left_bound_poly.d += ego_lane_width;
                requested_rght_bound_poly = virtual_left_bound_poly;
            }
        }
    }
    else if ((OBEN_LA_EGO == lane_index) && (!obj.IsOnTheRear()))
    {
        requested_left_bound_poly = ego_left_bound_poly;
        requested_rght_bound_poly = ego_rght_bound_poly;
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj.X() > this->GetRightBoundDetectRange())
            {
                requested_rght_bound_poly = virtual_rght_bound_poly;
            }
        }
        else if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
                 && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj.X() > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
            }
        }
        else
        {
            /* COVERAGE*/
        }
    }
    else if ((OBEN_LA_RGHT == lane_index) && (!obj.IsOnTheRear()))
    {
        if ( (TRUE == this->IsRightBoundDetected()) &&
             (FALSE == this->IsRightBoundVirtual()) && 
             (TRUE == this->IsRightRightBoundDetected()) &&
             (this->GetRightRightBoundDetectRange() >= (obj.X() + (static_cast<f32>(obj.GetLength()) * 0.5F * MTLI_CM_TO_M_F32))) &&
             ( m_rght_rght_boundary.polynomial.d > (m_rght_boundary.polynomial.d - ego_lane_width)) )
        {
            requested_left_bound_poly = ego_rght_bound_poly;
            requested_rght_bound_poly = m_rght_rght_boundary.polynomial;
        }
        else
        {
            requested_left_bound_poly = ego_rght_bound_poly;
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width;
        }
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj.X() > this->GetRightBoundDetectRange())
            {
                requested_left_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly.d -= ego_lane_width;
            }
        }
    }
    else if ((OBEN_LA_RGHT_RGHT == lane_index) && (!obj.IsOnTheRear()))
    {
        if ((TRUE == this->IsRightRightBoundDetected()) &&
            (this->GetRightRightBoundDetectRange() >= (obj.X() + (static_cast<f32>( obj.GetLength()) * 0.5F * MTLI_CM_TO_M_F32))) &&
            ( m_rght_rght_boundary.polynomial.d > (m_rght_boundary.polynomial.d - ego_lane_width ) ))
        {
            requested_left_bound_poly = m_rght_rght_boundary.polynomial;    /*detected RR*/
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width * 2.0F;           /*virtual shifted RRR*/
        }
        else
        {
            requested_left_bound_poly = m_rght_boundary.polynomial;
            requested_left_bound_poly.d -= ego_lane_width;
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width * 2.0F;
        }
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj.X() > this->GetRightBoundDetectRange())
            {
                requested_left_bound_poly = virtual_rght_bound_poly;
                requested_left_bound_poly.d -= ego_lane_width;
                requested_rght_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly.d -= ego_lane_width * 2.0F;
            }
        }
    }
    else if (  ((obj.IsOnTheRear()) && (this->IsRearTrackedRoadAvaialble()))
             &&(OBEN_LA_LEFT_LEFT == lane_index))
    {
        requested_left_bound_poly = m_tracked_left_boundary.polynomial;
        requested_left_bound_poly.d += ego_lane_width * 2.0F;
        requested_rght_bound_poly = m_tracked_left_boundary.polynomial;
        requested_rght_bound_poly.d += ego_lane_width;
    }
    else if (  ((obj.IsOnTheRear()) && (this->IsRearTrackedRoadAvaialble()))
             &&(OBEN_LA_LEFT == lane_index))
    {
        requested_left_bound_poly = m_tracked_left_boundary.polynomial;
        requested_left_bound_poly.d += ego_lane_width;
        requested_rght_bound_poly = m_tracked_left_boundary.polynomial;
    }
    else if (  ((obj.IsOnTheRear()) && (this->IsRearTrackedRoadAvaialble()))
             &&(OBEN_LA_EGO == lane_index))
    {
        requested_left_bound_poly = m_tracked_left_boundary.polynomial;
        requested_rght_bound_poly = m_tracked_rght_boundary.polynomial;
    }
    else if (  ((obj.IsOnTheRear()) && (this->IsRearTrackedRoadAvaialble()))
             && (OBEN_LA_RGHT == lane_index))
    {
        requested_left_bound_poly = m_tracked_rght_boundary.polynomial;
        requested_rght_bound_poly = m_tracked_rght_boundary.polynomial;
        requested_rght_bound_poly.d -= ego_lane_width;
    }
    else if (  ((obj.IsOnTheRear()) && (this->IsRearTrackedRoadAvaialble()))
             &&(OBEN_LA_RGHT_RGHT == lane_index))
    {
        requested_left_bound_poly = m_tracked_rght_boundary.polynomial;
        requested_left_bound_poly.d -= ego_lane_width;
        requested_rght_bound_poly = m_tracked_rght_boundary.polynomial;
        requested_rght_bound_poly.d -= ego_lane_width * 2.0F;
    }
    else
    {
        /* Fallback to ego lane when lane id is unexpected or rear tracked road is unavailable */
        const bool_T is_valid_lane =   (OBEN_LA_LEFT_LEFT == lane_index) 
                                    || (OBEN_LA_LEFT == lane_index)
                                    || (OBEN_LA_EGO == lane_index) 
                                    || (OBEN_LA_RGHT == lane_index)
                                    || (OBEN_LA_RGHT_RGHT == lane_index);

        XOBEN_ERRT(is_valid_lane, ERRT_HIGH);

        requested_left_bound_poly = ego_left_bound_poly;
        requested_rght_bound_poly = ego_rght_bound_poly;
    }
}

/**
 * \brief Get left anf right boundary for lane with provided lane_index.
 *
 * \param[in] lane_index
 * \param[in] stationary object
 * \param[out] requested_left_bound_poly
 * \param[out] requested_rght_bound_poly
 */
void RoadModel::GetLaneBoundaries(const LaneAssignment &lane_index,
                                  const f32 &obj_rear_center_pos_m,
                                  MTLI_cubic_polynomial_f32_S& requested_left_bound_poly,
                                  MTLI_cubic_polynomial_f32_S& requested_rght_bound_poly) const
{
    MTLI_cubic_polynomial_f32_S ego_left_bound_poly;
    MTLI_cubic_polynomial_f32_S ego_rght_bound_poly;
    MTLI_cubic_polynomial_f32_S virtual_rght_bound_poly;
    MTLI_cubic_polynomial_f32_S virtual_left_bound_poly;

    ego_left_bound_poly = m_left_boundary.polynomial;
    ego_rght_bound_poly = m_rght_boundary.polynomial;

    const f32 max_lane_width_m = 4.5F;
    const f32 ego_lane_width = MTLI_MinF32(m_left_boundary.polynomial.d - m_rght_boundary.polynomial.d, max_lane_width_m);
    const f32 lane_width_at_detect_end = MTLI_MinF32(
        this->ComputeLaneWidthAtDetectEnd(ego_left_bound_poly, ego_rght_bound_poly), max_lane_width_m);

    virtual_left_bound_poly = ego_rght_bound_poly;
    virtual_left_bound_poly.d += lane_width_at_detect_end;
    virtual_rght_bound_poly = ego_left_bound_poly;
    virtual_rght_bound_poly.d -= lane_width_at_detect_end;

    //TODO: return invalid lane if ego lane is not detected

    if (OBEN_LA_LEFT_LEFT == lane_index)
    {
        if ( (TRUE == this->IsLeftLeftBoundDetected()) &&
            (this->GetLeftLeftBoundDetectRange() >= (obj_rear_center_pos_m + 5.0F)) &&
            ( m_left_left_boundary.polynomial.d < (m_left_boundary.polynomial.d + ego_lane_width) ))
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += (ego_lane_width * 2.0F);           /*virtual shifted LLL*/
            requested_rght_bound_poly = m_left_left_boundary.polynomial;    /*detected LL*/
        }
        else
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += (ego_lane_width * 2.0F);
            requested_rght_bound_poly = m_left_boundary.polynomial;
            requested_rght_bound_poly.d += ego_lane_width;
        }
        if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
            && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
                requested_left_bound_poly.d += (ego_lane_width * 2.0F);
                requested_rght_bound_poly = virtual_left_bound_poly;
                requested_rght_bound_poly.d += ego_lane_width;
            }
        }
    }
    else if (OBEN_LA_LEFT == lane_index)
    {
        if ( (TRUE == this->IsLeftBoundDetected()) &&
            (FALSE == this->IsLeftBoundVirtual()) &&
            (TRUE == this->IsLeftLeftBoundDetected()) &&
            (this->GetLeftLeftBoundDetectRange() >= (obj_rear_center_pos_m + 5.0F)) &&
            ( m_left_left_boundary.polynomial.d < (m_left_boundary.polynomial.d + ego_lane_width) ))
        {
            requested_left_bound_poly = m_left_left_boundary.polynomial;
            requested_rght_bound_poly = ego_left_bound_poly;
        }
        else
        {
            requested_left_bound_poly = m_left_boundary.polynomial;
            requested_left_bound_poly.d += ego_lane_width;
            requested_rght_bound_poly = ego_left_bound_poly;
        }
        if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
            && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
                requested_left_bound_poly.d += ego_lane_width;
                requested_rght_bound_poly = virtual_left_bound_poly;
            }
        }
    }
    else if (OBEN_LA_EGO == lane_index)
    {
        requested_left_bound_poly = ego_left_bound_poly;
        requested_rght_bound_poly = ego_rght_bound_poly;
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetRightBoundDetectRange())
            {
                requested_rght_bound_poly = virtual_rght_bound_poly;
            }
        }
        else if (   (this->GetRightBoundDetectRange() > this->GetLeftBoundDetectRange())
                 && (CASP_LQ_DETECTED == m_rght_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetLeftBoundDetectRange())
            {
                requested_left_bound_poly = virtual_left_bound_poly;
            }
        }
        else
        {
            /* COVERAGE*/
        }
    }
    else if (OBEN_LA_RGHT == lane_index)
    {
        if ( (TRUE == this->IsRightBoundDetected()) &&
            (FALSE == this->IsRightBoundVirtual()) &&
            (TRUE == this->IsRightRightBoundDetected()) &&
            (this->GetRightRightBoundDetectRange() >= (obj_rear_center_pos_m + 5.0F)) &&
            ( m_rght_rght_boundary.polynomial.d > (m_rght_boundary.polynomial.d - ego_lane_width)) )
        {
            requested_left_bound_poly = ego_rght_bound_poly;
            requested_rght_bound_poly = m_rght_rght_boundary.polynomial;
        }
        else
        {
            requested_left_bound_poly = ego_rght_bound_poly;
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width;
        }
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetRightBoundDetectRange())
            {
                requested_left_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly.d -= ego_lane_width;
            }
        }
    }
    else if (OBEN_LA_RGHT_RGHT == lane_index)
    {
        if ((TRUE == this->IsRightRightBoundDetected()) &&
            (this->GetRightRightBoundDetectRange() >= (obj_rear_center_pos_m + 5.0F)) &&
            ( m_rght_rght_boundary.polynomial.d > (m_rght_boundary.polynomial.d - ego_lane_width ) ))
        {
            requested_left_bound_poly = m_rght_rght_boundary.polynomial;    /*detected RR*/
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width * 2.0F;           /*virtual shifted RRR*/
        }
        else
        {
            requested_left_bound_poly = m_rght_boundary.polynomial;
            requested_left_bound_poly.d -= ego_lane_width;
            requested_rght_bound_poly = m_rght_boundary.polynomial;
            requested_rght_bound_poly.d -= ego_lane_width * 2.0F;
        }
        if (   (this->GetLeftBoundDetectRange() > this->GetRightBoundDetectRange())
            && (CASP_LQ_DETECTED == m_left_boundary.quality))
        {
            if (obj_rear_center_pos_m > this->GetRightBoundDetectRange())
            {
                requested_left_bound_poly = virtual_rght_bound_poly;
                requested_left_bound_poly.d -= ego_lane_width;
                requested_rght_bound_poly = virtual_rght_bound_poly;
                requested_rght_bound_poly.d -= ego_lane_width * 2.0F;
            }
        }
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save off
#endif
    else
    {
        /* COVERAGE */
        /*<< It is not expected to get here >>*/
        /* Unexpected lane id, use ego lane */
        XOBEN_ERRT(FALSE, ERRT_HIGH);
        requested_left_bound_poly = ego_left_bound_poly;
        requested_rght_bound_poly = ego_rght_bound_poly;
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save on
#endif
}

/**
 * \brief Calculates the value of the derivative of polynomial in point x.
 *
 * \param[in] polynomial
 * \param[in] x
 * \return result
 */
static inline f32 EvalDerivPoly(const MTLI_cubic_polynomial_f32_S& polynomial, const f32 x)
{
    f32 result;
    const bool_T eval_success = MTLI_EvalDerivPoly3rdDegF32(&result, &polynomial, x);
    XOBEN_ERRT(eval_success, ERRT_LOW);
    return result;
}

/**
 * \brief Calculate the velocity towards the curve.
 *
 * \param[in] polynomial
 * \param[in] x_obj_m
 * \param[in] v_x_mps
 * \param[in] v_y_mps
 * \return speed_towards_curve_mps
 */
static inline f32 CalcSpeedTowardsCurve(const MTLI_cubic_polynomial_f32_S& polynomial,
    const f32 x_obj_m, const f32 v_x_mps, const f32 v_y_mps
)
{
    const f32 dy_dx = EvalDerivPoly(polynomial, x_obj_m);
    f32 sqrt_1_plus_dy_dx_2 = 0.0F;
    const bool_T sqrt_success = MTLI_SqrtF32(&sqrt_1_plus_dy_dx_2, 1.0F + (dy_dx * dy_dx));
    const bool_T sqrt_zero = MTLI_IsZeroF32(sqrt_1_plus_dy_dx_2);
    f32 speed_towards_curve_mps = 0.0F;

    if ((TRUE == sqrt_success) && (FALSE == sqrt_zero))
    {
        /* speed_towards_curve = -vx * dy_dx / sqrt(1. + dy_dx^2) + vy / sqrt(1. + dy_dx^2) */
        speed_towards_curve_mps = ((-v_x_mps * dy_dx) / sqrt_1_plus_dy_dx_2) + (v_y_mps / sqrt_1_plus_dy_dx_2);
    }
    else
    {
        XOBEN_ERRT(FALSE, ERRT_ASSERT);
    }
    return speed_towards_curve_mps;
}

/**
 * \brief Calculate the velocity from_lane to lane.
 *
 * \param[in] lane
 * \param[in] from_lane
 * \param[in] object
 * \return result
 */
f32 RoadModel::CalcSpeedTowardsLane(
    const LaneAssignment &lane,
    const LaneAssignment &from_lane,
    const DynamicObject &object,
    const f32 prev_speed_towards_lane) const
{
    f32 speed_towards_lane = 0.0F;
    const CASP_boundary_S *relevant_bound;
    const u8 enable_lpf = m_full_cfg->cfg.speed_towards_lane_lpf_enable;
    f32 alpha = 1.0F;

    if ((lane == from_lane)
        || (lane == OBEN_LA_INVALID)
        || (from_lane == OBEN_LA_INVALID))
    {
        speed_towards_lane = 0.0F;
    }
    else if (TRUE == m_road_converter.IsOnTheLeftOf(lane, from_lane)) /* moving to left */
    {
        if (m_road_converter.IsOnTheLeftOf(from_lane, OBEN_LA_RGHT)) /* from ego to left */
        {
            alpha = (1U == enable_lpf) ? m_full_cfg->cfg.speed_towards_lane_lpf_alpha : 1.0F;
            relevant_bound = &m_left_boundary;  
        }
        else  /* from right to ego */
        {
            relevant_bound = &m_rght_boundary;   
        }
        speed_towards_lane = CalcSpeedTowardsCurve(relevant_bound->polynomial, object.X(), 
                                                   object.XAbsSpeed(), object.YAbsSpeed());
    }
    else /* moving to right */
    {
        if (m_road_converter.IsOnTheLeftOf(from_lane, OBEN_LA_EGO))  /* from left to ego */
        {
            relevant_bound = &m_left_boundary;   
        }
        else /* from ego to right */
        {
            alpha = (1U == enable_lpf) ? m_full_cfg->cfg.speed_towards_lane_lpf_alpha : 1.0F;
            relevant_bound = &m_rght_boundary; 
        }
        speed_towards_lane = -1.0F * CalcSpeedTowardsCurve(relevant_bound->polynomial, object.X(),
                                                           object.XAbsSpeed(), object.YAbsSpeed());
    }
    if((1U == enable_lpf) &&
       (prev_speed_towards_lane > speed_towards_lane) &&
       (speed_towards_lane > 0.0F))
    {
        alpha = 1.0F;
    }
    const f32 filteredSpeedTowardsLane = (alpha * speed_towards_lane) + ((1.0F - alpha) * prev_speed_towards_lane);

    return filteredSpeedTowardsLane;
}

/**
 * \brief Calculate the lane detection range.
 *
 * \return result
 */
f32 RoadModel::GetLaneDetectRange() const
{
    return static_cast<f32>(MTLI_MinU8(m_left_boundary.detect_end_m,
        m_rght_boundary.detect_end_m));
}

/**
 * \brief Get detection range of left boundary.
 *
 * \return result
 */
f32 RoadModel::GetLeftBoundDetectRange() const
{
    return static_cast<f32>(m_left_boundary.detect_end_m);
}

/**
 * \brief Get detection range of right boundary.
 *
 * \return result
 */
f32 RoadModel::GetRightBoundDetectRange() const
{
    return static_cast<f32>(m_rght_boundary.detect_end_m);
}

/**
 * \brief Get detection range of left left boundary.
 *
 * \return result
 */
f32 RoadModel::GetLeftLeftBoundDetectRange() const
{
    return static_cast<f32>(m_left_left_boundary.detect_end_m);
}

/**
 * \brief Get detection range of right right boundary.
 *
 * \return result
 */
f32 RoadModel::GetRightRightBoundDetectRange() const
{
    return static_cast<f32>(m_rght_rght_boundary.detect_end_m);
}

/*
*/
f32 RoadModel::GetRightBoundDetectStart() const
{
    return static_cast<f32>(m_rght_boundary.detect_start_m);
}

/*
*/
f32 RoadModel::GetLeftBoundDetectStart() const
{
    return static_cast<f32>(m_left_boundary.detect_start_m);
}

/**
 * \brief Get offset of left boundary.
 *
 * \return d
 */
f32 RoadModel::GetLeftBoundOffset() const
{
    return m_left_boundary.polynomial.d;
}

/**
 * \brief Get offset of right boundary.
 *
 * \return d
 */
f32 RoadModel::GetRightBoundOffset() const
{
    return m_rght_boundary.polynomial.d;
}


CASP_boundary_S RoadModel::GetLeftLaneBoundary() const
{
    return m_left_boundary;
}
    
CASP_boundary_S RoadModel::GetRightLaneBoundary() const
{
    return m_rght_boundary;
}

CASP_boundary_S RoadModel::GetLeftRoadBoundary() const
{
    return m_left_road_boundary;
}

CASP_boundary_S RoadModel::GetRightRoadBoundary() const
{
    return m_rght_road_boundary;
}

/**
 * \brief Calculate the curvature of the poly at the given point.
 * \param[in] poly
 * \param[in] point
 * \return result
 *
 */
static inline f32 CalcCurvature(const struct MTLI_cubic_polynomial_f32_S &poly, const u8 &point)
{
    const f32 curvature = MTLI_AbsF32((6.0F * poly.a * static_cast<f32>(point)) + (2.0F * poly.b));
    return curvature;
}

/**
 * \brief Calculate the radius of the left and right lane boundary.
 *
 *
 */

void RoadModel::ComputeCurveRadius()
{
    /* Maximum absolute curvature value and its corresponding minimum absolute curve radius value
     * calculated over the validity range of the boundary */
    f32 left_max_abs_curvature_m = 0.0F;
    f32 rght_max_abs_curvature_m = 0.0F;

    /* The maximum curvature value is guaranteed to be either at the start or the end of the validity range */
    if(TRUE == IsLeftBoundDetected())
    {
        left_max_abs_curvature_m = CalcCurvature(m_left_boundary.polynomial, m_left_boundary.detect_start_m);
        left_max_abs_curvature_m = MTLI_MaxF32(left_max_abs_curvature_m,
                                           CalcCurvature(m_left_boundary.polynomial, m_left_boundary.detect_end_m));
    }
    if (TRUE == IsRightBoundDetected())
    {
        rght_max_abs_curvature_m = CalcCurvature(m_rght_boundary.polynomial, m_rght_boundary.detect_start_m);
        rght_max_abs_curvature_m = MTLI_MaxF32(rght_max_abs_curvature_m,
                                           CalcCurvature(m_rght_boundary.polynomial, m_rght_boundary.detect_end_m));
    }

    /* Road radius = 1/curvature, so a near zero curvature should give us a very high radius value
     * so keep the return value as initialized in that case */
    if (!MTLI_IsZeroF32(left_max_abs_curvature_m))
    {
        m_left_lane_radius = 1.0F / left_max_abs_curvature_m;
    }
    if (!MTLI_IsZeroF32(rght_max_abs_curvature_m))
    {
        m_right_lane_radius = 1.0F / rght_max_abs_curvature_m;
    }
}
f32 RoadModel::GetCurveRadius() const
{
    f32 curve_radius;
    curve_radius= MTLI_MaxF32 (m_left_lane_radius, m_right_lane_radius);
    return curve_radius;
}

f32 RoadModel::GetMinCurveRadius() const
{
    f32 curve_radius;
    curve_radius= MTLI_MinF32 (m_left_lane_radius, m_right_lane_radius);
    return curve_radius;
}


f32 RoadModel::GetLeftCurveRadius() const
{
    return m_left_lane_radius;

}
f32 RoadModel::GetRightCurveRadius() const
{
    return m_right_lane_radius;
}

bool_T RoadModel::IsRoadBoundaryClose(const CASP_boundary_S &road_boundary, const CASP_boundary_S &lane_boundary, const DynamicObject& obj) const
{
    bool_T road_boundary_close = FALSE;
    
    if ((CASP_BT_NONE != road_boundary.type) && (obj.X() <= static_cast<f32>(road_boundary.detect_end_m)))
    {
        if ((CASP_BT_NONE != lane_boundary.type) && (obj.X() <= static_cast<f32>(lane_boundary.detect_end_m)) )
        {
            const f32 width_m = MTLI_AbsF32(EvaluatePoly(obj.X(), &lane_boundary.polynomial) - EvaluatePoly(obj.X(), &road_boundary.polynomial));
            road_boundary_close = width_m <= (obj.GetWidth() + 0.30F);              
        }

        /* if object is at position more than the detect end of the lane boundary and it is close to the road barrier*/
        else 
        {  
            const f32 target_to_boundary_thrs = (obj.GetWidth()/2.0F) + 0.20F;
            const f32 y_bound_road = EvaluatePoly(obj.X(), &road_boundary.polynomial);
            road_boundary_close = MTLI_AbsF32(obj.Y() - y_bound_road) <= target_to_boundary_thrs;
        }
    }
    else 
    {
        /* road_boundary_close = FALSE */
    }
    return road_boundary_close;
}

/**
 * \brief Get sigma for calculation of lane probability.
 *
 * \param[in] x_m
 * \return result
 */
f32 RoadModel::GetLaneMarkingSigma(const f32 x_m, const bool_T is_rear_object) const
{
    /* sigma = sigma_coeff_ln_detected * x^2 + e^((x - lane_detection_range) * sigma_coeff_ln_extrap) */

    f32 powResult;
    f32 exp_power;
    f32 max_detect_end_m;
    if ((is_rear_object) && (this->IsRearTrackedRoadAvaialble())) /* Rear objects */
    {
        /* select the closest start point of the rear tracked lanes boundaries */
        max_detect_end_m = MTLI_AbsF32(static_cast<f32>(MTLI_MaxSi16(m_tracked_left_boundary.start_m, m_tracked_rght_boundary.start_m)));
        exp_power = (MTLI_AbsF32(x_m) - max_detect_end_m) * m_full_cfg->cfg.sigma_coeff_ln_extrap;
    }
    else
    {
        max_detect_end_m = static_cast<f32>(MTLI_MaxU8(m_left_boundary.detect_end_m, m_rght_boundary.detect_end_m));
        exp_power = (x_m - max_detect_end_m) * m_full_cfg->cfg.sigma_coeff_ln_extrap;
        if (   (m_left_boundary.quality != CASP_LQ_DETECTED)
            || (m_rght_boundary.quality != CASP_LQ_DETECTED))
        {
            exp_power = (x_m - GetLaneDetectRange()) * m_full_cfg->cfg.sigma_coeff_ln_extrap;
        }
    }

    const bool_T pow_success = MTLI_ExpF32(&powResult, exp_power);
    XOBEN_ERRT(pow_success, ERRT_LOW);
    return (m_full_cfg->cfg.sigma_coeff_ln_detected * (x_m * x_m)) + powResult;
}

/**
 * \brief Check if left boundary was detected.
 *
 * \return result
 */
bool_T RoadModel::IsLeftBoundDetected() const
{   
    return (m_left_boundary.type != CASP_BT_NONE)
        && (m_left_boundary.quality != CASP_LQ_NOT_AVAILABLE)
        && (m_left_boundary.func_lane_usability != CASP_FLU_LAT);
}

/**
 * \brief Check if right boundary was detected.
 *
 * \return result
 */
bool_T RoadModel::IsRightBoundDetected() const
{
    return (m_rght_boundary.type != CASP_BT_NONE)
        && (m_rght_boundary.quality != CASP_LQ_NOT_AVAILABLE)
        && (m_rght_boundary.func_lane_usability != CASP_FLU_LAT);
}

/**
 * \brief Check if right right boundary was detected.
 *
 * \return result
 */
bool_T RoadModel::IsRightRightBoundDetected() const
{
    return (m_rght_rght_boundary.type != CASP_BT_NONE)
        && (m_rght_rght_boundary.quality == CASP_LQ_DETECTED);
}

/**
 * \brief Check if left left boundary was detected.
 *
 * \return result
 */
bool_T RoadModel::IsLeftLeftBoundDetected() const
{
    return (m_left_left_boundary.type != CASP_BT_NONE)
        && (m_left_left_boundary.quality == CASP_LQ_DETECTED);
}

/**
 * \brief Check if left boundary is dashed.
 *
 * \return result
 */
bool_T RoadModel::IsLeftBoundDashed() const
{
    return (m_left_boundary.type == CASP_BT_DASHED)
            || (m_left_boundary.type == CASP_BT_UNDECIDED)
            || (m_left_boundary.type == CASP_BT_DOUBLED);
}

/**
 * \brief Check if right boundary is dashed.
 *
 * \return result
 */
bool_T RoadModel::IsRightBoundDashed() const
{
    return (m_rght_boundary.type == CASP_BT_DASHED)
            || (m_rght_boundary.type == CASP_BT_UNDECIDED)
            || (m_rght_boundary.type == CASP_BT_DOUBLED);
}

/**
 * \brief Check if left boundary is virtual.
 *
 * \return result
 */
bool_T RoadModel::IsLeftBoundVirtual() const
{
    return ((m_left_boundary.type != CASP_BT_NONE) &&
            (m_left_boundary.quality == CASP_LQ_VIRTUAL) &&
            (m_left_boundary.origin == CASP_LO_CONSTRUCTED));
}

/**
 * \brief Check if right boundary is virtual.
 *
 * \return result
 */
bool_T RoadModel::IsRightBoundVirtual() const
{
    return ((m_rght_boundary.type != CASP_BT_NONE) &&
            (m_rght_boundary.quality == CASP_LQ_VIRTUAL) &&
            (m_rght_boundary.origin == CASP_LO_CONSTRUCTED));
}

bool_T RoadModel::IsRearTrackedRoadAvaialble() const
{
    return (  ( m_road_model->tracked_boundaries[1].start_m != m_road_model->tracked_boundaries[1].end_m)
            &&(m_road_model->tracked_boundaries[2].start_m != m_road_model->tracked_boundaries[2].end_m));
}

/**
 * \brief Check if road is available for lane assignment calculation.
 *
 * \return result
 */
bool_T RoadModel::IsAvailable(const CASP_motion_type_E motion_type) const
{
    bool_T is_road_available = FALSE;
    if(CASP_MT_STATIONARY == motion_type)
    {
        if((TRUE == IsLeftBoundDetected()) 
        && (TRUE == IsRightBoundDetected())
        && (FALSE == IsRightBoundVirtual())
        && (FALSE == IsLeftBoundVirtual()))
        {
            is_road_available = TRUE;
        }
    }
    else 
    {
        if((TRUE == IsLeftBoundDetected())
        && (TRUE == IsRightBoundDetected()))
        {
            is_road_available = TRUE;
        }
    }
    return is_road_available;
}
/**
 * \brief Check if road is available for lane assignment calculation.
 *
 * \return result
 */
bool_T RoadModel::IsAvailable() const
{
    bool_T is_road_available = FALSE;
    if( (TRUE == IsLeftBoundDetected())
      &&(TRUE == IsRightBoundDetected()))
    {
        is_road_available = TRUE;
    }

    return is_road_available;
}

/**
 * \brief Check if scene is reliable to calculate a lane assignment for this object.
 *
 * \return result
 */
bool_T RoadModel::ReliableSceneForLaneAssign(const f32& obj_x_m) const
{
    const f32 min_detection_range_diff = 1.0F;
    const f32 max_lane_width_m = 4.5F;
    const f32 ego_lane_width = m_left_boundary.polynomial.d - m_rght_boundary.polynomial.d;

    return (TRUE == IsLeftBoundDetected())
        && (TRUE == IsRightBoundDetected())
        && (FALSE == IsLeftBoundVirtual())         
        && (FALSE == IsRightBoundVirtual()) 
        && (obj_x_m < (GetLaneDetectRange() - min_detection_range_diff))
        && (ego_lane_width < max_lane_width_m);
}
/**
 * \brief Check if curve is reliable to calculate a lane assignment for an object with single lane.
 *
 * \return result
 */
bool_T RoadModel::IsCurveDiffPlausible() const
{
    const f32 curve_diff = 50.0F;
    return MTLI_AbsF32(m_left_lane_radius - m_right_lane_radius) <= curve_diff;
}

const MTLI_cubic_polynomial_f32_S& RoadModel::GetLeftLanepoly(const bool_T obj_is_on_rear) const
{
    return ((obj_is_on_rear) && (this->IsRearTrackedRoadAvaialble())) ? this->m_tracked_left_boundary.polynomial:this->m_left_boundary.polynomial;
}
const MTLI_cubic_polynomial_f32_S& RoadModel::GetRightLanepoly(const bool_T obj_is_on_rear) const
{
    return ((obj_is_on_rear) && (this->IsRearTrackedRoadAvaialble())) ? this->m_tracked_rght_boundary.polynomial:this->m_rght_boundary.polynomial;
}

/**
 * \}
 */

}

