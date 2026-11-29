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

/** \file oben_object_enricher.cpp
 * \ingroup OBEN
 * \brief OBEN Object Enricher
 */

#include <utility>

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"
#include "tmp_pdf.h"
#include "oben.h"

#include "oben_road_model.h"
#include "oben_ego_path_model.h"
#include "oben_vector.hpp"
#include "oben_unordered_map.hpp"
#include "oben_object_enricher.h"
#include "oben_braking_target.h"
#include "oben_stationary_object.h"

#include "mtlifloat.h"


namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

 ObjectEnricher::ObjectEnricher(const full_cfg_S &full_cfg): m_full_cfg(&full_cfg), m_ego_lane_change(FALSE),
                  m_me_object_id(0U), m_dyn_obj_id(U8_MAX), m_is_collision_trgt_lost(TRUE),
                  m_road_in_sync(FALSE), m_path_in_sync(FALSE), m_prev_path_radius_of_curvature_m(F32_MAX),
                  m_prev_yaw_rate(F32_MAX), m_curr_ego_in_curve_status(EGO_in_straight_path),
                  m_prev_ego_in_curve_status(EGO_in_straight_path),m_curr_path_radius_of_curvature_m(F32_MAX)
{
};

/**
 * \brief Initiialisation.
 * \param[in] config
 */
void ObjectEnricher::init(const full_cfg_S& full_cfg)
{
    m_full_cfg = &full_cfg;
    m_ego_lane_change = FALSE;
    m_curr_path_radius_of_curvature_m = F32_MAX;
    m_prev_path_radius_of_curvature_m = F32_MAX;
    m_prev_yaw_rate = F32_MAX;
    m_prev_ego_in_curve_status = EGO_in_straight_path;
    m_curr_ego_in_curve_status = EGO_in_straight_path;
}
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
void ObjectEnricher::ca_init()
{
    m_tracked_ca_objects_map.clear();
}
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

/**
 * \brief Resetting all internal computed varaibles.
 *
 */

void ObjectEnricher::resetObject()
{
    m_ego_lane_change = FALSE;
    m_me_object_id = 0U;
    m_dyn_obj_id = U8_MAX;
    m_is_collision_trgt_lost = TRUE;
    m_curr_path_radius_of_curvature_m = F32_MAX;
    m_prev_path_radius_of_curvature_m = F32_MAX;
    m_prev_ego_in_curve_status = EGO_in_straight_path;
    m_curr_ego_in_curve_status = EGO_in_straight_path;
    m_prev_yaw_rate = F32_MAX;
    m_tracked_objects_map.clear();
}

/**
 * \brief Calculate current yaw rate threshold according to the EGO velocity
 *
 * \return yaw rate threshold in deg/s
 */
static f32 GetYawRateStableThreshold(const f32& delta_Y, const f32& delta_steerWheel_rad, const f32& velocity_long_mps)
{
    f32 yaw_rate_threshold_degps = 0.0F;
    yaw_rate_threshold_degps = velocity_long_mps * ( (1.0F - MTLI_CosF32Rad(delta_steerWheel_rad)) / delta_Y);
    yaw_rate_threshold_degps = yaw_rate_threshold_degps * (180.0F/MTLI_PI_F32);
    return yaw_rate_threshold_degps;
}

static f32 CalculateMinDistance(DynamicObject& object, const RoadModel& road,
                                const MTLI_cubic_polynomial_f32_S& poly,
                                const LaneAssignment &lane_index,
                                const bool_T& left_boundary, const bool_T& right_boundary,
                                const bool_T is_ego_path_straight,
                                const bool_T ego_lanes_available,
                                const OBEN_cfg_S& cfg,
                                bool_T& is_center)
{
    const f32 l = static_cast<f32>(object.GetLength()) * MTLI_CM_TO_M_F32;
    const f32 obj_heading = object.OrientationMrad() * MTLI_MRAD_TO_RAD_F32;
    const f32 x_rear = object.X();
    const f32 y_rear = object.Y();
    f32 ret_val = 0.0F;
    const f32 x_center = x_rear + ((l / 2.0F) * MTLI_CosF32Rad(obj_heading));
    const f32 y_center = y_rear + ((l / 2.0F) * MTLI_SinF32Rad(obj_heading));
    const f32 dist_from_rear = CalculateDistance(x_rear, y_rear, poly);
    const f32 dist_from_center = CalculateDistance(x_center, y_center, poly);

    const f32 ego_leftbound_end = (TRUE == road.IsLeftBoundDetected())? road.GetLeftLaneBoundary().detect_end_m : 0.0F;
    const f32 ego_rghtbound_end = (TRUE == road.IsRightBoundDetected())? road.GetRightLaneBoundary().detect_end_m : 0.0F;

    const bool_T possible_cutin_rght= object.GetPossibleCutInRight();
    const bool_T possible_cutin_left= object.GetPossibleCutInLeft();
    /*
    * on right boundary of ego lane or left boundary of right lane, centre of the object is more inside the ego lane
    * distance from rear is negative value and distance from centre is positive value
    * +ve orientation on ego right boundary then truck is cutting in
    * choose positive dist_from_center which leads to higher probability for ego lane assignment
    */
    if ( ((dist_from_rear < 0.0F) && (dist_from_center > 0.0F))
        &&(obj_heading > 0.0F)
        &&(x_rear < (ego_rghtbound_end + 10.0F))
        &&(  ((TRUE == right_boundary) && (OBEN_LA_EGO == lane_index))
           ||((TRUE == left_boundary)  && (OBEN_LA_RGHT == lane_index)))
       )
    {
        ret_val = dist_from_center;
        object.SetPossibleCutInRight(TRUE);
        is_center = TRUE;
    }

    /*let distance to right boundary of right lane calculated from centre since possible_cutin_rght is set to TRUE */
    else if ( (TRUE == right_boundary)
            &&(OBEN_LA_RGHT == lane_index)
            &&(possible_cutin_rght)
            )
    {
        ret_val= dist_from_center;
        is_center = TRUE;
    }

    /* conditions for setting flag "possible_cut_in_right" to false when both centre and rear points become inside ego lane*/
    else if (  ((dist_from_rear > 0.0F) && (dist_from_center > 0.0F))
            && (possible_cutin_rght)
            && ((TRUE == right_boundary) &&(OBEN_LA_EGO == lane_index))
            )
    {
        if (dist_from_center > dist_from_rear)
        {
            ret_val = dist_from_center;
            is_center = TRUE;
        }
        else
        {
            ret_val = dist_from_rear;
            is_center = FALSE;
        }
        object.SetPossibleCutInRight(FALSE);
    }
    /*
    * on left boundary of ego lane or right boundary of left lane, centre of the object is more inside the ego lane
    * distance from rear is positive value and distance from centre is negative value
    * -ve orientation on ego left boundary then truck is cutting in
    * choose negative dist_from_center which leads to higher probability for ego lane assignments
    */
    else if ( ((dist_from_rear > 0.0F) && (dist_from_center < 0.0F))
            &&(obj_heading < 0.0F)
            &&(x_rear < (ego_leftbound_end + 10.0F))
            &&( ((TRUE == right_boundary) && (OBEN_LA_LEFT == lane_index))
                || ((TRUE == left_boundary) && (OBEN_LA_EGO == lane_index)))
            )
    {
        ret_val = dist_from_center;
        object.SetPossibleCutInLeft(TRUE);
        is_center = TRUE;
    }
    /*let distance to left boundary of left lane calculated from centre since possible_cutin_left is set to TRUE */
    else if ( (TRUE == left_boundary)
            &&(OBEN_LA_LEFT == lane_index)
            &&(possible_cutin_left)
            )
    {
        ret_val= dist_from_center;
        is_center = TRUE;
    }

    /* conditions for setting flag "possible_cut_in_left" to false when both centre and rear points become inside ego lane*/
    else if (  ((dist_from_rear < 0.0F) && (dist_from_center < 0.0F))
            && (possible_cutin_left)
            && (  (TRUE == right_boundary)
                &&(OBEN_LA_LEFT == lane_index)
               )
            )
    {
        ret_val = dist_from_center;
        is_center = TRUE;
        object.SetPossibleCutInLeft(FALSE);
    }

    /* detect cutout based on path under those conditions so object's distance to path will be calculated from front instead of rear*/
    /*from here, the conditions are relevant only for computing distance from path */
    else if ((FALSE == object.GetClosePathTrgtCutOutFlag())
        && (CASP_C_PEDESTRIAN != object.GetClass())
        && (OBEN_PA_EGO == object.GetPathAssignment())
        && (TRUE == is_ego_path_straight)
        && (TRUE == ego_lanes_available)
        && (CASP_C_TRUCK != object.GetClass())
        && (CASP_MT_DYNAMIC == object.GetMotionType())
        && (object.X() < (road.GetLaneDetectRange() - 1.0F))
        && (object.X() <= (static_cast<f32>(cfg.path_cutout_long_dist_max_m)))
        && (object.getObjAngleToPathDeg() >= (static_cast<f32>(cfg.path_cutout_atp_deg)))
        && (MTLI_AbsF32(object.YAbsSpeed()) >= (static_cast<f32>(cfg.path_cutout_lat_spd_cmps) * MTLI_CM_TO_M_F32)))
    {
        object.SetClosePathTrgtCutOutFlag(TRUE);
        const f32 x_front = x_rear + (l * MTLI_CosF32Rad(obj_heading));
        const f32 y_front = y_rear + (l * MTLI_SinF32Rad(obj_heading));
        ret_val = CalculateDistance(x_front, y_front, poly);
    }

    /* hysteresis for cutout based on path logics*/
    else if  ((TRUE == object.GetClosePathTrgtCutOutFlag())
        && (CASP_C_PEDESTRIAN != object.GetClass())
        && (TRUE == is_ego_path_straight)
        && (TRUE == ego_lanes_available)
        && (CASP_C_TRUCK != object.GetClass())
        && (CASP_MT_DYNAMIC == object.GetMotionType())
        && (object.X() < (road.GetLaneDetectRange() - 1.0F))
        && (object.X() <= (static_cast<f32>(cfg.path_cutout_long_dist_max_m)))
        && (object.getObjAngleToPathDeg() >= (static_cast<f32>(cfg.path_cutout_atp_hyst_deg)))
        && (MTLI_AbsF32(object.YAbsSpeed()) >= (static_cast<f32>(cfg.path_cutout_lat_spd_hyst_cmps) * MTLI_CM_TO_M_F32)))
    {
        const f32 x_front = x_rear + (l * MTLI_CosF32Rad(obj_heading));
        const f32 y_front = y_rear + (l * MTLI_SinF32Rad(obj_heading));
        ret_val = CalculateDistance(x_front, y_front, poly);
    }

    else if(  (CASP_C_PEDESTRIAN != object.GetClass())
            &&(MTLI_AbsF32(dist_from_center) < MTLI_AbsF32(dist_from_rear)))
    {
        ret_val = dist_from_center;
        is_center = TRUE;
        if ((FALSE == left_boundary) && (FALSE == right_boundary))
        {
            object.SetClosePathTrgtCutOutFlag(FALSE);
        }
    }
    /*pedestrian should always enter this condition */
    else
    {
        ret_val = dist_from_rear;
        is_center = FALSE;
        if (  (CASP_C_PEDESTRIAN != object.GetClass())
            &&(FALSE == left_boundary)
            &&(FALSE == right_boundary)
        )
        {
            object.SetClosePathTrgtCutOutFlag(FALSE);
        }
    }

    return ret_val;
}

static f32 CalculateDistance(DynamicObject& object, const RoadModel &road, const MTLI_cubic_polynomial_f32_S& poly,
                             const LaneAssignment &lane_index, const bool_T& left_boundary, const bool_T& right_boundary,
                             const OBEN_cfg_S& cfg, const bool_T& cutout_angle, bool_T & is_center)
{
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_CALCULATE_DISTANCE);
#endif
    f32 dist_to_lane = 0.0F;
    const f32 dist_thresh_m = static_cast<f32>(cfg.ref_pt_shift_dist_thrsh_cm) * MTLI_CM_TO_M_F32;
    const f32 dist_thresh_stat_m = static_cast<f32>(cfg.ref_pt_shift_dist_thr_stnry_cm) * MTLI_CM_TO_M_F32;
    const si16 max_dyn_orient_lane_diff_thresh = static_cast<si16>(cfg.dyn_ornt_ln_diff_thrs_ddeg);
    const si16 max_dyn_orient_lane_diff_thresh_hyster = static_cast<si16>(cfg.dyn_ornt_ln_diff_thrs_hys_ddeg);
    const si16 lane_angle_diff_orient_ddeg = object.ComputeAngletoLaneBoundary(poly, TRUE);
    const bool_T possible_cutin_left = (  (CASP_C_PEDESTRIAN != object.GetClass())
                                        &&(object.GetPossibleCutInLeft())
                                        &&((OBEN_LA_EGO == lane_index) || (OBEN_LA_LEFT == lane_index))
                                       );
    const bool_T possible_cutin_rght = (  (CASP_C_PEDESTRIAN != object.GetClass())
                                        &&(object.GetPossibleCutInRight())
                                        &&((OBEN_LA_EGO == lane_index) || (OBEN_LA_RGHT == lane_index))
                                       );
    const bool_T possible_cutin = (possible_cutin_left || possible_cutin_rght);

    /*identify the obejcts that are less than 50m
    * use distance from center, if orientation is available
    * to help in early cut in detection
    * mechanism is limited to compute lane change probability for cut in case by excluding target with ego lane assignement
    * also, limited to compute lane probability for cutin case when lane_to_check is set to true
    *in_lane
    */
    const bool_T is_rear_inside_egolane =  (object.GetDistToLeftLaneBound() > 0)
                                       &&(object.GetDistToLeftLaneBound() != SI16_MAX)
                                       &&(object.GetDistToRightLaneBound() > 0)
                                       &&(object.GetDistToRightLaneBound() != SI16_MAX);

    if (  (CASP_C_PEDESTRIAN != object.GetClass())
        &&(FALSE == cutout_angle)
        &&(U16_MAX != object.OrientationUncer())
        &&(  (   (dist_thresh_m  >= object.X())
               ||(  (CASP_MT_STATIONARY == object.GetMotionType())
                  &&(dist_thresh_stat_m >= object.X())) /* increase the long threshold for stationary objects */
             )
           &&(object.X() >= 0.0F))
        &&(  (lane_angle_diff_orient_ddeg >= max_dyn_orient_lane_diff_thresh)
           ||((possible_cutin) && (lane_angle_diff_orient_ddeg >= max_dyn_orient_lane_diff_thresh_hyster)))
        &&(  (OBEN_LA_EGO != object.GetLaneAssignment())
           ||(possible_cutin)
           ||(  (OBEN_LA_EGO == object.GetLaneAssignment())
              &&(CASP_MT_STATIONARY == object.GetMotionType())
              &&(FALSE == is_rear_inside_egolane)
              &&(lane_angle_diff_orient_ddeg >= max_dyn_orient_lane_diff_thresh_hyster) ) /* To avoid FN if the object rear center point is inside EGO lane and center is outside ego lane */
            )
       )
    {
        dist_to_lane = CalculateMinDistance(object, road, poly, lane_index, left_boundary, right_boundary, FALSE, FALSE, cfg, is_center);
    }
    else
    {
        const si16 angle_thresh_ddeg = static_cast<si16>(cfg.stnry_ornt_ln_diff_thrs_deg) * 10;
        bool_T use_center = FALSE;

        if ((CASP_MT_STATIONARY == object.GetMotionType()) && (lane_angle_diff_orient_ddeg > angle_thresh_ddeg))
        {
            const f32 l = static_cast<f32>(object.GetLength()) * MTLI_CM_TO_M_F32;
            const f32 obj_heading = object.OrientationMrad() * MTLI_MRAD_TO_RAD_F32;
            const f32 x_center = object.X() + ((l / 2.0F) * MTLI_CosF32Rad(obj_heading));
            const f32 y_center = object.Y() + ((l / 2.0F) * MTLI_SinF32Rad(obj_heading));

            /* Derive Ego Lane Center polynomial from ego boundaries */
            const MTLI_cubic_polynomial_f32_S& left_ego_poly = road.GetLeftLanepoly(object.IsOnTheRear());
            const MTLI_cubic_polynomial_f32_S& right_ego_poly = road.GetRightLanepoly(object.IsOnTheRear());

            MTLI_cubic_polynomial_f32_S ego_lane_center_poly;
            ego_lane_center_poly.a = (left_ego_poly.a + right_ego_poly.a) * 0.5F;
            ego_lane_center_poly.b = (left_ego_poly.b + right_ego_poly.b) * 0.5F;
            ego_lane_center_poly.c = (left_ego_poly.c + right_ego_poly.c) * 0.5F;
            ego_lane_center_poly.d = (left_ego_poly.d + right_ego_poly.d) * 0.5F;

            const f32 dist_rear_ego = CalculateDistance(object.X(), object.Y(), ego_lane_center_poly);
            const f32 dist_center_ego = CalculateDistance(x_center, y_center, ego_lane_center_poly);

            use_center = MTLI_AbsF32(dist_center_ego) < MTLI_AbsF32(dist_rear_ego);
            if (TRUE == use_center)
            {
                dist_to_lane = CalculateDistance(x_center, y_center, poly);
                is_center = TRUE;
            }
        }

        if (FALSE == use_center)
        {
            dist_to_lane = CalculateDistance(object.X(), object.Y(), poly);
            is_center = FALSE;
        }
    }
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_CALCULATE_DISTANCE);
#endif
    return dist_to_lane;
}


/**
 * \brief Path Probability Calculation.
 * \param[in] path_index
 * \param[in] ego_path_sigma
 * \param[in] in_path_thrs_m
 * \param[in] dist_to_ego_path_m
 * \param[in] ego_path_width_m
 * \return result
 */
static f32 ComputePathProbability(const PathAssignment &path_index,
                                  const f32 ego_path_sigma,
                                  const f32 in_path_thrs_m,
                                  const f32 dist_to_ego_path_m,
                                  const f32 ego_path_width_m)
{
    f32 dist_to_path_m = dist_to_ego_path_m;

    f32 path_prob;
    if (path_index == OBEN_PA_LEFT)
    {
        dist_to_path_m -= ego_path_width_m;
        path_prob = ComputeProbability(dist_to_path_m, in_path_thrs_m, ego_path_sigma);
    }
    else if (path_index == OBEN_PA_RGHT)
    {
        dist_to_path_m += ego_path_width_m;
        path_prob = ComputeProbability(-dist_to_path_m, in_path_thrs_m, ego_path_sigma);
    }
    else
    {
        dist_to_path_m = MTLI_AbsF32(dist_to_path_m) - ego_path_width_m;
        path_prob = ComputeProbability(-dist_to_path_m, in_path_thrs_m, ego_path_sigma);
    }

    return path_prob;
}

/**
 * \brief Get threshold depending on lane assignment.
 * \param[in] object
 * \param[in] candidate_ln_idx
 * \param[in] config
 * \return result
 */
static f32 GetLaneChangeThrs(DynamicObject &object,
                             const LaneAssignment &candidate_ln_idx,
                             const RoadModel &road)
{
    f32 result;
    f32 lane_change_thrs_width_factor;
    u8 idx = 0U;
    const u8 lut_size = 5U;
    const f32 trgt_long_dist_m[lut_size]= {60.0F, 80.0F, 90.0F, 110.0F, 140.0F};
    const f32 lane_change_thresh[lut_size] = {1.0F, 0.7F, 0.6F, 0.4F, 0.1F};

   /* If candidate lane idx is ego/left/right, and prev lane assignement is not EGO check
         * the angle diff between tangent of the lane polynom and object orientation
         * if the conditions are true shift the reference point more to the object edge for lane change probability calculations
         */
    si16 lane_angle_orient_diff_ddeg   = 0;
    const si16 max_dyn_orient_thresh_ddeg = 15;
    const f32 max_close_cut_in_dist_m = 50.0F;
    if ( (  (OBEN_LA_EGO == candidate_ln_idx)
         ||(OBEN_LA_LEFT == candidate_ln_idx)
         ||(OBEN_LA_RGHT == candidate_ln_idx)
         )
        &&(OBEN_LA_EGO != object.GetLaneAssignment())
        )
    {
        lane_angle_orient_diff_ddeg = object.ComputeAngletoLanes(road);
    }
    else
    {
        /* coverage */
    }
    if (  (   (object.X() <= max_close_cut_in_dist_m)
            &&(lane_angle_orient_diff_ddeg >= max_dyn_orient_thresh_ddeg))
        ||(   (OBEN_LA_EGO == object.GetLaneChangeDestination())
            &&(TRUE == object.GetShiftedLCThreshold())
          )
       )
    {
        lane_change_thrs_width_factor = 0.35F;
        object.SetShiftedLCThreshold(TRUE);
    }
    else
    {
        if (CASP_C_TRUCK == object.GetClass())
        {
            lane_change_thrs_width_factor = 0.2F;
        }
        else
        {
            lane_change_thrs_width_factor = 0.3F;
        }
        object.SetShiftedLCThreshold(FALSE);
    }
    /* for reducing the cut in cut out sensitivity at far distances */

    for (idx = 0; idx < lut_size; idx++)
    {
        if (object.X() <= trgt_long_dist_m[idx])
        {
            lane_change_thrs_width_factor = lane_change_thresh[idx] * lane_change_thrs_width_factor;
            break;
        }
    }

    if (object.GetLaneAssignment() == candidate_ln_idx)
    {
        result = object.GetWidth() * lane_change_thrs_width_factor;
    }
    else
    {
        result = -object.GetWidth() * lane_change_thrs_width_factor;
    }
    return result;
}

/**
 * \brief Lane Probability Calculation.
 * \param[in, out] object
 * \param[in] road
 * \param[in] lane_index
 * \param[in] in_lane_thrs_m
 * \param[in] cfg
 * \return result
 */
static f32 ComputeLaneProbability(DynamicObject &object, const RoadModel &road,
                                  const LaneAssignment &lane_index, const f32 in_lane_thrs_m, const OBEN_cfg_S& cfg,
                                  const bool_T is_center, f32 dist_to_ego_left_m, f32 dist_to_ego_rght_m)
{
    /* maximum lane width for objects between lane boundaries*/
    if ((dist_to_ego_left_m > 0.0F)
        && (dist_to_ego_rght_m > 0.0F)
        && ((dist_to_ego_left_m + dist_to_ego_rght_m) > cfg.max_lane_width_m))
    {
        const f32 overhang = ((dist_to_ego_left_m + dist_to_ego_rght_m) - cfg.max_lane_width_m) * 0.5F;
        dist_to_ego_left_m -= overhang;
        dist_to_ego_rght_m -= overhang;
    }

    /* check if object distant from ego lane */
    if ((OBEN_LA_EGO == lane_index)
        && (MTLI_IsZeroF32(in_lane_thrs_m) == TRUE)
        && (road.GetLaneDetectRange() >= cfg.dist_info_min_detect_range_m)
        && (road.GetLaneDetectRange() >= (object.X() * 0.7F))) /* Object must be close to the lane detection end */
    {
        object.SetDistantFromEgoLaneInfo((dist_to_ego_left_m < cfg.dist_info_min_dist_m) || (dist_to_ego_rght_m < cfg.dist_info_min_dist_m));
    }
    const f32 l = static_cast<f32>(object.GetLength()) * MTLI_CM_TO_M_F32;
    const f32 obj_heading = object.OrientationMrad() * MTLI_MRAD_TO_RAD_F32;
    const f32 x_center = object.X() + ((l / 2.0F) * MTLI_CosF32Rad(obj_heading));
    const f32 x_pos_m =  (TRUE == is_center) ? x_center : object.X();
    const f32 sigma = road.GetLaneMarkingSigma(x_pos_m, object.IsOnTheRear());
    const f32 p_left = ComputeProbability(dist_to_ego_left_m, in_lane_thrs_m, sigma);
    const f32 p_rght = ComputeProbability(dist_to_ego_rght_m, in_lane_thrs_m, sigma);
    return MTLI_MinF32(p_left, p_rght);
}

/**
 * \brief Get lane with maximum probability.
 * \param[in] object
 * \return index
 */
static const LaneAssignment GetLaneWithMaxP(const DynamicObject& object)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = object.GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if (result.second < p_lane)
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get lane with maximum probability not considering invalid probability.
 * \param[in] object
 * \return index
 */
static const LaneAssignment GetLaneWithMaxPWoInvalid(const DynamicObject& object)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < (RoadConverter::OBEN_LANE_IDX_COUNT-1U); ++i)
    {
        const f32 p_lane = object.GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if (result.second < p_lane)
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get lane change with maximum probability.
 * \param[in] object
 * \return index
 */
static const LaneAssignment GetLaneChangeWithMaxP(const DynamicObject &object)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = object.GetLaneChangeProbability(RoadConverter::LANE_INDICES[i]);
        if (result.second < p_lane)
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get lane with second maximum lane change probability.
 * \param[in] object
 * \param[in] lane_change_with_max_p
 * \return index
 */
static const LaneAssignment GetLaneChangeWithSecondMaxP(const DynamicObject& object, const LaneAssignment& lane_change_with_max_p)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = object.GetLaneChangeProbability(RoadConverter::LANE_INDICES[i]);
        if ((result.second < p_lane) && (RoadConverter::LANE_INDICES[i] != lane_change_with_max_p))
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get lane with maximum probability.
 * \param[in] object
 * \param[in] lane_with_max_p
 * \return index
 */
static const LaneAssignment GetLaneWithSecondMaxP(const DynamicObject& object, const LaneAssignment& lane_with_max_p)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = object.GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if ((result.second < p_lane) && (RoadConverter::LANE_INDICES[i] != lane_with_max_p))
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get lane with third maximum probability.
 * \param[in] object
 * \param[in] lane_with_max_p
 * \param[in] lane_with_second_max_p
 * \return index
 */
static const LaneAssignment GetLaneWithThirdMaxP(const DynamicObject& object, const LaneAssignment& lane_with_max_p,
                                                 const LaneAssignment& lane_with_second_max_p)
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = object.GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if ((result.second < p_lane) &&
            (RoadConverter::LANE_INDICES[i] != lane_with_max_p) &&
            (RoadConverter::LANE_INDICES[i] != lane_with_second_max_p))
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    return result.first;
}


/**
 * \brief Perform lane assignment.
 * \param[in] object
 * \param[in] road
 */
void ObjectEnricher::PerformLaneAssignment(DynamicObject &object, const RoadModel &road) const
{
    const LaneAssignment& lane_with_max_p = GetLaneWithMaxP(object);
    const f32 p_cand_lane = object.GetLaneProbability(lane_with_max_p);
    const LaneAssignment& prev_lane_idx = object.GetLaneAssignment();

    f32 min_prob_assign = m_full_cfg->cfg.min_prob_assign;
    f32 min_prob_init_assign = m_full_cfg->cfg.min_prob_init_assign;
    f32 min_prob_diff_assign = m_full_cfg->cfg.min_prob_diff_assign;

    if (CASP_C_PEDESTRIAN == object.GetClass())
    {
        min_prob_assign = static_cast<f32>(m_full_cfg->cfg.ped_min_prob_assign) * 0.01F;               /* Different parameter setting for pedestrian */
        min_prob_init_assign = static_cast<f32>(m_full_cfg->cfg.ped_min_prob_init_assign) * 0.01F; /*Different parameter setting for pedestrian */
        min_prob_diff_assign = static_cast<f32>(m_full_cfg->cfg.ped_min_prob_diff_assign) * 0.01F; /* Different parameter setting for pedestrian */
    }
    else
    {
       /* Nothing */
    }

    if ((lane_with_max_p != OBEN_LA_INVALID)
        && (((prev_lane_idx != OBEN_LA_INVALID)
            && (p_cand_lane >= min_prob_assign))
        || ((prev_lane_idx == OBEN_LA_INVALID)
            && (p_cand_lane >= min_prob_init_assign))))
    {

        if (lane_with_max_p != prev_lane_idx)
        {
            const LaneAssignment& lane_with_second_max_p = GetLaneWithSecondMaxP(object, lane_with_max_p);
            const f32 p_second_lane = object.GetLaneProbability(lane_with_second_max_p);

            if (p_cand_lane >= (p_second_lane + min_prob_diff_assign))
            {
                object.SetLaneAssignment(lane_with_max_p);
                object.SetLaneChangeInfo(TRUE);
            }
            else if ((prev_lane_idx != lane_with_max_p)
                    && (prev_lane_idx != lane_with_second_max_p))
            {
                object.SetLaneAssignment(OBEN_LA_INVALID);
            }
            else
            {
                /* keep assignment */
            }
        }
        else
        {
            /* keep assignment */
        }
    }
    /* Pedestarian do not have cipv id , so this will not be activated.
     * But this logic is largely avoiding the flickering, To do, How can a similar logic implemented for pedestriain */
    else if( (object.GetMeCipvInfo() == TRUE) && (CASP_C_PEDESTRIAN != object.GetClass()))
    {
        const LaneAssignment& lane_with_max_p_wo_invalid = GetLaneWithMaxPWoInvalid(object);


        if (lane_with_max_p_wo_invalid == OBEN_LA_EGO)
        {
            object.SetLaneAssignment(OBEN_LA_EGO);
        }
        else
        {
            object.SetLaneAssignment(OBEN_LA_INVALID);
        }
    }
    else
    {
        object.SetLaneAssignment(OBEN_LA_INVALID);
    }

    /* Lane assignement Overriding logics*/
    /* Will not be activated anyway for pedestrian */
    /* Not active for rear side objects, no cipv */

    if(  (  (CASP_C_PEDESTRIAN != object.GetClass())
          &&(object.GetLaneAssignment()== OBEN_LA_LEFT)
          &&(road.IsRoadBoundaryClose(road.GetLeftRoadBoundary(), road.GetLeftLaneBoundary(), object))
          &&(object.GetMotionType() == CASP_MT_DYNAMIC)
          &&(TRUE == object.GetMeCipvInfo())
          && (object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) < 35)
         )
        ||(  (CASP_C_PEDESTRIAN != object.GetClass())
           &&(object.GetLaneAssignment()== OBEN_LA_RGHT)
           &&(road.IsRoadBoundaryClose(road.GetRightRoadBoundary(), road.GetRightLaneBoundary(), object))
           &&(object.GetMotionType() == CASP_MT_DYNAMIC)
           &&(TRUE == object.GetMeCipvInfo())
           &&(object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) > -35)
         )
      )
    {
        object.SetLaneAssignment(OBEN_LA_EGO);
    }
    /* Not active for rear side objects, no cipv */

    if (  (CASP_C_PEDESTRIAN != object.GetClass())
        &&(TRUE == object.GetMeCipvInfo())
        &&(50.0F > object.X())
        &&(0.20F >= object.GetLaneProbability(OBEN_LA_EGO))
        &&(0.65F <= object.GetLaneProbability(OBEN_LA_INVALID))
        &&(OBEN_PA_EGO == object.GetPathAssignment())
        &&(CASP_MT_DYNAMIC == object.GetMotionType())
        &&(FALSE == road.IsAvailable(object.GetMotionType()))
       )
    {
        object.SetLaneAssignment(OBEN_LA_INVALID);
    }

    /* In a highly tight curved road,
    *  object is driving on curved lane boundary
    *  object is not cutting out from lane
    *  probability is flickering between right/left and ego
    *  road is of proper lane width and lane boundary
    */
    if ((road.GetCurveRadius() < 200.0F)  /*highly curved road*/
    &&  (!MTLI_IsZeroF32(road.GetCurveRadius()))
    &&  (road.ComputeLaneWidthAtDetectStart() <= 4.0F) /* proper lane width of a curved road*/
    &&  (   ((object.GetLaneAssignment( )== OBEN_LA_LEFT) && (object.GetAbsDistanceToLeftBound() < 0.25F * object.GetWidth()))
        ||  ((object.GetLaneAssignment() == OBEN_LA_RGHT) && (object.GetAbsDistanceToRightBound() < 0.25F * object.GetWidth()))
        )
    &&  (  (OBEN_LA_EGO == GetLaneWithSecondMaxP(object, lane_with_max_p))
        || ((OBEN_LA_INVALID == GetLaneWithSecondMaxP(object, lane_with_max_p))
         && (OBEN_LA_EGO == GetLaneWithThirdMaxP(object, lane_with_max_p, OBEN_LA_INVALID ))
         && (object.GetLaneProbability(OBEN_LA_EGO) + 0.1F > object.GetLaneProbability(OBEN_LA_INVALID)) /* difference between ego and invalid lane is 0.1*/
            ))
    )
    {
        const f32 vehicle_length_m = (static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_rear_axis_cm)
                            + static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_front_bumper_cm)) * MTLI_CM_TO_M_F32;
        const si16 cutout_angle_ddeg_thrsh = 65;
        bool_T cutout_angle = FALSE;
        bool_T proper_lane_bound = FALSE;
        if  (OBEN_LA_LEFT == object.GetLaneAssignment())
        {
            const si16 angle_to_left_bound_ddeg = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(FALSE), FALSE);
            cutout_angle =  angle_to_left_bound_ddeg >= cutout_angle_ddeg_thrsh;
            proper_lane_bound = (static_cast<f32>(road.GetLeftLaneBoundary().detect_start_m) < vehicle_length_m);
        }
        /* check if object has right lane assignment and it is cutting out with respect to the right lane boundary */
        else /* Right lane assignment */
        {
            const si16 angle_to_rght_bound_ddeg = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(FALSE), FALSE);
            cutout_angle =  angle_to_rght_bound_ddeg <= -cutout_angle_ddeg_thrsh;
            proper_lane_bound = (static_cast<f32>(road.GetRightLaneBoundary().detect_start_m) < vehicle_length_m);
        }
        if ((!cutout_angle) && (proper_lane_bound))
        {
            object.SetLaneAssignment(OBEN_LA_EGO);
        }
    }
    /* this cfg parameter "me_lane_assign_enable" is enabled according to P1
     * for the feature of overwriting OBEN lane assignment with ME lane assignment signal under certain conditions */
    if ((1U == m_full_cfg->cfg.me_lane_assign_enable) && (object.X() >= 0.0F))
    {
        /*
        overwrite OBEN lane assignment with ME lane assignment signal when:
        object is stationary or nearly stationary in a curved road and ME lane assignment signal is Right or Left
        and OBEN lane assignment gives ego OR unknown with ego path assignment
        this is to avoid false selection of parked cars in adjacent lane when object position is not accurate in a curved
        road
        */
        if ( (MTLI_AbsF32(road.GetCurveRadius()) <= static_cast<f32>(m_full_cfg->cfg.mla_curve_radius_thresh_m))
        &&   (!MTLI_IsZeroF32(road.GetCurveRadius()))
        &&   ( (CASP_MT_STATIONARY == object.GetMotionType())
            || ((CASP_MT_DYNAMIC == object.GetMotionType())
                && (MTLI_AbsF32(object.GetAbsSpeedMps()) <= static_cast<f32>(m_full_cfg->cfg.mla_abs_speed_mps))))
        &&   (OBEN_LA_EGO == object.GetLaneAssignment())
        &&   ( (CASP_MLA_RIGHT == object.GetMELaneAssignment())
            || (CASP_MLA_LEFT == object.GetMELaneAssignment()))
           )
        {
            object.SetMELaneAssigned(TRUE);
            if (CASP_MLA_RIGHT == object.GetMELaneAssignment())
            {
                object.SetLaneAssignment(OBEN_LA_RGHT);
            }
            else
            {
                object.SetLaneAssignment(OBEN_LA_LEFT);
            }

        }
        else
        {
            object.SetMELaneAssigned(FALSE);
        }
    }

}

/**
 * \brief Check if the object is within lane detection range.
 * \param[in] object
 * \param[in] road
 * \return result
 */
static bool_T LaneDetectionRangeSufficient(const DynamicObject& object, const RoadModel& road)
{
    const f32 min_detection_range_diff = 1.0F;
    return object.X() <= (road.GetLaneDetectRange() - min_detection_range_diff);
}

static const LaneAssignment DetermineLaneChangeDestination(DynamicObject &object,
                                                       const RoadModel &road,
                                                       const OBEN_cfg_S &cfg,
                                                       const u16 ego_width_cm)
{
    const LaneAssignment* result;
    const LaneAssignment &curr_ln_idx = object.GetLaneAssignment();
    const LaneAssignment &lane_change_max_p = GetLaneChangeWithMaxP(object);
    const bool_T object_not_changing_lane = (  (CASP_LS_UNKNOWN == object.GetLaneChangeStatus())
                                             ||(CASP_LS_STATIC == object.GetLaneChangeStatus()));

    bool_T speed_sufficient = FALSE;
    bool_T speed_hold = FALSE;
    bool_T blinker_on = FALSE;
    bool_T orientation_sufficient = FALSE;
    bool_T lane_detection_range_sufficient = FALSE;
    bool_T dashed_boundary = FALSE;
    bool_T lane_change_dest_suppression= FALSE;

    const bool_T ongoing_lane_change = lane_change_max_p == object.GetLaneChangeDestination();
    const si16 min_orient_lane_change_disable_ddeg = 85;
    const si16 min_orient_lane_change_enable_ddeg = 95;
    const f32 min_detection_range_diff = 1.0F;
    const u8 lut_size = 5U;
    const f32 trgt_long_dist_m[lut_size]= { 60.0F, 80.0F, 90.0F, 110.0F, 140.0F};
    const u32 activation_cycles_lut[lut_size] ={2U, 3U, 4U, 5U, 6U};
    bool_T currentIsInDrivingTube = FALSE;
    const u8 safety_dist_driving_tube_cm =  (TRUE == object.GetPrevInDrivingTube()) ? 15U : 0U;
    currentIsInDrivingTube = MTLI_AbsF32(object.GetDistanceToEgoPathCm()) <= (((static_cast<f32>(ego_width_cm) + (object.GetWidth() * MTLI_M_TO_CM_F32)) * 0.5F) + static_cast<f32>(safety_dist_driving_tube_cm));
    object.SetPrevInDrivingTube(currentIsInDrivingTube);
    const f32 currentSpeedTowardLane = road.CalcSpeedTowardsLane(lane_change_max_p, curr_ln_idx, object, object.GetPrevChangeSpeedTowardsLane());
    object.SetChangeSpeedTowardsLane(currentSpeedTowardLane);
    object.SetPrevChangeSpeedTowardsLane(currentSpeedTowardLane);
    if (ongoing_lane_change == FALSE)
    {
        if (currentSpeedTowardLane > cfg.min_spd_enable_ln_chng_mps)

        {
            u32 min_num_activation_cycles = 6U;
            u32 idx = 0U;
            for (idx = 0; idx < lut_size; idx++)
            {
                if (object.X() <= trgt_long_dist_m[idx])
                {
                    min_num_activation_cycles = activation_cycles_lut[idx];
                    break;
                }
            }
            const u32 cycles = MTLI_MinU32(object.GetEnableLcSpeedCycles(), min_num_activation_cycles);
            speed_sufficient = cycles >= min_num_activation_cycles;
        }
        else
        {
            object.SetEnableLcSpeedCycles(0U);
            speed_sufficient = FALSE;
        }
        object.SetDisableLcSpeedCycles(0U);
        object.SetHoldLcSpeedCycles(0U);
    }
    else
    {
        const u32 min_num_hold_cycles = static_cast<u32>(cfg.min_num_speed_hold_cycles);
        /*ongoing lane change maneuver*/
        if (currentSpeedTowardLane > cfg.min_spd_disable_ln_chng_mps)
        {
            const f32 distance_thrs = (object.GetHoldLcSpeedCycles() >= min_num_hold_cycles) ? 55.0F : 50.0F;
            const bool_T cutting_out_to_right = (curr_ln_idx == OBEN_LA_EGO) && (lane_change_max_p == OBEN_LA_RGHT);
            const bool_T cutting_out_to_left = (curr_ln_idx == OBEN_LA_EGO) && (lane_change_max_p == OBEN_LA_LEFT);

            if((currentSpeedTowardLane < cfg.min_spd_enable_ln_chng_mps)
                && ((TRUE == cutting_out_to_right)
                    || (TRUE == cutting_out_to_left))
                && (object.X() <= distance_thrs))
            {
                const f32 speed_towards_lane_bias_prcnt = static_cast<f32>(cfg.speed_towards_lane_bias_prcnt) * 0.01F;
                const f32 speed_towards_lane_bias_thrs = ((1.0F - speed_towards_lane_bias_prcnt) * cfg.min_spd_disable_ln_chng_mps) + (speed_towards_lane_bias_prcnt * cfg.min_spd_enable_ln_chng_mps);

                if(currentSpeedTowardLane <= speed_towards_lane_bias_thrs)
                {
                    const u32 cycles = MTLI_MinU32(object.GetHoldLcSpeedCycles() + 1U, min_num_hold_cycles);
                    object.SetHoldLcSpeedCycles(cycles);
                    speed_hold = cycles >= min_num_hold_cycles;
                }
                else
                {
                    object.SetHoldLcSpeedCycles(0U);
                    speed_hold = FALSE;
                }
            }
            else
            {
                object.SetHoldLcSpeedCycles(0U);
                speed_hold = FALSE;
            }
            object.SetDisableLcSpeedCycles(0U);
            speed_sufficient = TRUE;
        }
        else
        {
            u32 cycles = MTLI_MinU32(object.GetHoldLcSpeedCycles(), min_num_hold_cycles);
            speed_hold = cycles >= min_num_hold_cycles;
            if(TRUE == speed_hold)
            {
                speed_sufficient = FALSE;
            }
            else
            {
                const u32 min_num_deactivation_cycles = 3U;
                cycles = MTLI_MinU32(object.GetDisableLcSpeedCycles() + 1U, min_num_deactivation_cycles);
                object.SetDisableLcSpeedCycles(cycles);
                speed_sufficient = cycles < min_num_deactivation_cycles;
            }

        }
        object.SetEnableLcSpeedCycles(0U);
    }

    if ((curr_ln_idx == OBEN_LA_EGO)
        && (lane_change_max_p == OBEN_LA_LEFT))
    {
        blinker_on = object.GetLeftBlinkerInfo();
        if (ongoing_lane_change == TRUE)
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) > min_orient_lane_change_disable_ddeg;
        }
        else
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) > min_orient_lane_change_enable_ddeg;
        }
        lane_detection_range_sufficient = object.X() <= (road.GetLeftBoundDetectRange() - min_detection_range_diff);
        dashed_boundary = road.IsLeftBoundDashed();
    }
    else if ((curr_ln_idx == OBEN_LA_RGHT)
        && (lane_change_max_p == OBEN_LA_EGO))
    {
        blinker_on = object.GetLeftBlinkerInfo();
        if (ongoing_lane_change == TRUE)
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) > min_orient_lane_change_disable_ddeg;
        }
        else
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) > min_orient_lane_change_enable_ddeg;
        }
        lane_detection_range_sufficient = object.X() <= (road.GetRightBoundDetectRange() - min_detection_range_diff);
        dashed_boundary = TRUE;

    }
    else if ((curr_ln_idx == OBEN_LA_EGO)
        && (lane_change_max_p == OBEN_LA_RGHT))
    {
        blinker_on = object.GetRightBlinkerInfo();
        if (ongoing_lane_change == TRUE)
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) < -min_orient_lane_change_disable_ddeg;
        }
        else
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) < -min_orient_lane_change_enable_ddeg;
        }
        lane_detection_range_sufficient = object.X() <= (road.GetRightBoundDetectRange() - min_detection_range_diff);
        dashed_boundary = road.IsRightBoundDashed();
    }
    else if ((curr_ln_idx == OBEN_LA_LEFT)
        && (lane_change_max_p == OBEN_LA_EGO))
    {
        blinker_on = object.GetRightBlinkerInfo();
        if (ongoing_lane_change == TRUE)
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) < -min_orient_lane_change_disable_ddeg;
        }
        else
        {
            orientation_sufficient = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) < -min_orient_lane_change_enable_ddeg;
        }
        lane_detection_range_sufficient = object.X() <= (road.GetLeftBoundDetectRange() - min_detection_range_diff);
        dashed_boundary = TRUE;
    }
    else
    {
        /* blinker_on = False */
        /* orientation_sufficient = False*/
        lane_detection_range_sufficient = LaneDetectionRangeSufficient(object, road);
        dashed_boundary = TRUE;
    }

    /* Not active for rear side sobjects */
    if(  (TRUE == object.GetMeCipvInfo())
      &&(  ( (MTLI_AbsF32(road.GetCurveRadius()) <= 700.0F)
          && (!MTLI_IsZeroF32(road.GetCurveRadius()))
          && (object.X() >= 50.0F)
          && ((lane_change_max_p == OBEN_LA_LEFT) ||(lane_change_max_p == OBEN_LA_RGHT))
           )
        || (   (TRUE == road.IsRoadBoundaryClose(road.GetRightRoadBoundary(), road.GetRightLaneBoundary(), object)) 
            && (lane_change_max_p == OBEN_LA_RGHT)
            /* object does not have cutout angle with right lane */
            && (object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE) > -35)
           ) 
          || ( (TRUE == road.IsRoadBoundaryClose(road.GetLeftRoadBoundary(), road.GetLeftLaneBoundary(), object)) 
            && (lane_change_max_p == OBEN_LA_LEFT)
            /* object does not have cutout angle with left lane */
            && (object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE) < 35)
            ) 
        )
     )
    {
        lane_change_dest_suppression = TRUE;
        object.SetLaneChangeDestSuppression(lane_change_dest_suppression);
    }

    else
    {
        object.SetLaneChangeDestSuppression(lane_change_dest_suppression);
    }

    if ((curr_ln_idx == lane_change_max_p)
        || (  (curr_ln_idx == OBEN_LA_INVALID)
            &&(   (object_not_changing_lane)
            /* far unknown lane assigned object in a curved road  -> false changing lane status */
                ||( (object.X() > 90.0F)
                 && (!MTLI_IsZeroF32(road.GetMinCurveRadius()))
                 && (MTLI_AbsF32(road.GetMinCurveRadius()) <= 700.0F))))
        || (object.GetLaneChangeInfo() == TRUE)
        || ((FALSE == lane_detection_range_sufficient)
            && (ongoing_lane_change == FALSE))
        || ((FALSE == speed_sufficient)
            && (FALSE == blinker_on)
            && (FALSE == orientation_sufficient))
        || ((FALSE == dashed_boundary)
            && (FALSE == blinker_on)
            && (ongoing_lane_change == FALSE))
        || ((CASP_MT_STATIONARY == object.GetMotionType())
            || ((CASP_MT_DYNAMIC_NOW_STATIC == object.GetMotionType())
                && (TRUE == currentIsInDrivingTube)))
        ||(lane_change_dest_suppression == TRUE)
        || ((TRUE == speed_hold)
            && (TRUE == currentIsInDrivingTube)))
    {
        result = &curr_ln_idx;
        const f32 width_factor_lane_change = 0.3F;
        const f32 min_obj_bound_dist = width_factor_lane_change * object.GetWidth();

        if ((object.GetLaneChangeInfo() == TRUE)
            && (object.GetAbsDistanceToLeftBound() > min_obj_bound_dist)
            && (object.GetAbsDistanceToRightBound() > min_obj_bound_dist))
        {
            object.SetLaneChangeInfo(FALSE);
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        result = &lane_change_max_p;
    }

    return *result;
}

/**
 * \brief Determines the destination lane of the lane change intention
 *
 * \param[in] object
 * \param[in] road
 * \param[in] cfg
 * \return Destination lane if there's a lane change intention, current assigned lane otherwise.
*/
static const LaneAssignment DetermineLaneChangeIntention(DynamicObject &object,
                                                     const RoadModel &road,
                                                     const OBEN_cfg_S &cfg)
{
    const LaneAssignment &curr_lane_idx = object.GetLaneAssignment();
    const LaneAssignment &lane_change_max_p = GetLaneChangeWithMaxP(object);
    const LaneAssignment &lane_change_second_max_p = GetLaneChangeWithSecondMaxP(object, lane_change_max_p);

    const LaneAssignment &relevant_lane_idx = lane_change_max_p != curr_lane_idx ? lane_change_max_p : lane_change_second_max_p;
    const LaneAssignment *result;
    const f32 min_prob_intention = 0.2F;

    const u8 lut_size = 5U;
    const f32 trgt_long_dist_m[lut_size]= { 60.0F, 80.0F, 90.0F, 110.0F, 140.0F};
    const u32 activation_cycles_lut[lut_size] ={2U, 3U, 4U, 5U, 6U};

    if (object.GetLaneChangeProbability(relevant_lane_idx) < min_prob_intention)
    {
        result = &curr_lane_idx;
    }
    else
    {
        const f32 speedTowardsLane = road.CalcSpeedTowardsLane(relevant_lane_idx, curr_lane_idx, object, object.GetPrevIntentionSpeedTowardsLane());
        object.SetPrevIntentionSpeedTowardsLane(speedTowardsLane);
        const bool_T ongoing_lane_change = relevant_lane_idx == object.GetLaneChangeDestination();
        bool_T speed_sufficient = FALSE;

        u32 min_num_activation_cycles = 6U;
        u32 idx = 0U;
        for (idx = 0; idx < lut_size; idx++)
        {
            if (object.X() <= trgt_long_dist_m[idx])
            {
                min_num_activation_cycles = activation_cycles_lut[idx];
                break;
            }
        }

        if(ongoing_lane_change == FALSE)
        {
            if (speedTowardsLane > cfg.min_spd_enable_ln_chng_mps)
            {
                const u32 cycles = MTLI_MinU32(object.GetEnableLcSpeedCycles() + 1U, min_num_activation_cycles);
                object.SetEnableLcSpeedCycles(cycles);
                speed_sufficient = cycles >= min_num_activation_cycles;
            }
            else
            {
                object.SetEnableLcSpeedCycles(0U);
                speed_sufficient = FALSE;
            }
        }
        else
        {
            if(speedTowardsLane < cfg.min_spd_disable_ln_chng_mps)
            {
                object.SetEnableLcSpeedCycles(0U);
                speed_sufficient = FALSE;
            }
            else
            {
                speed_sufficient = object.GetEnableLcSpeedCycles() >= min_num_activation_cycles;
            }
        }

        result = (TRUE == speed_sufficient) ? &relevant_lane_idx : &curr_lane_idx;

    }
    return *result;
}

/**
 * \brief Update of lane change destination.
 * \param[in] object
 * \param[in] road
 */
void ObjectEnricher::UpdateLaneStatus(DynamicObject &object, const RoadModel &road) const
{
    LaneAssignment lane_change_destination;

    if ((FALSE == OngoingEgoLaneChange())
     && (FALSE == object.GetMELaneAssigned()))
    {
        object.SetLaneChangeStatus(object.GetLaneChangeDestination());
        lane_change_destination = DetermineLaneChangeDestination(
            object, road, m_full_cfg->cfg, m_full_cfg->var_cfg->veh_dimensions.vehicle_width_cm);
        if (lane_change_destination != object.GetLaneAssignment())
        {
            if(object.GetLaneChangeStatus() == CASP_LS_STATIC)
            {
                /* The lane status has to be in INTENTION before going to CHANGING.*/
                object.SetLaneChangeIntentionStatus(lane_change_destination);
            }
            else
            {
                object.SetLaneChangeStatus(lane_change_destination);
            }
        }
        else
        {
            lane_change_destination = DetermineLaneChangeIntention(object, road, m_full_cfg->cfg);
            object.SetLaneChangeIntentionStatus(lane_change_destination);
        }
    }
    else
    {
        lane_change_destination = object.GetLaneAssignment();
    }

    object.SetLaneChangeDestination(lane_change_destination);
}

/**
 * \brief Set lane assignment and lane change destination of object if possible.
 * \param[in] object
 * \param[in] road
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 281}
 * \req{30180_SWReqSpec_ADSP_Rating, 282}
 * \req{30180_SWReqSpec_ADSP_Rating, 520}
 * \req{30180_SWReqSpec_ADSP_Rating, 288}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ObjectEnricher::DetermineLaneAssignmentAndStatus(DynamicObject &object, const RoadModel &road) const
{
    PerformLaneAssignment(object, road);
    if (CASP_C_PEDESTRIAN != object.GetClass())
    {
        UpdateLaneStatus(object, road);
    }
    else
    {
        /* lane change status is not active for pedestrians*/
    }

}

/**
 * \brief CaLculate the minimum distance of the object to the ego path and set this info.
 * \param[in] object
 * \param[in] ego_path_polynomial
 */
static void calculateAndSetDistToEgoPath(DynamicObject &object, const RoadModel& road, const struct MTLI_cubic_polynomial_f32_S& ego_path_polynomial,
                                         const bool_T is_ego_path_straight, const bool_T ego_lanes_available,
                                         const OBEN_cfg_S& cfg, bool_T& is_center)
{
    const f32 dist_to_ego_path_m = CalculateMinDistance(object, road, ego_path_polynomial, OBEN_LA_INVALID, FALSE, FALSE,
                                                        is_ego_path_straight, ego_lanes_available, cfg, is_center);
    object.SetDistanceToEgoPath(dist_to_ego_path_m);
}

/**
 * \brief Getter to previous cycle Ego path state
 */
EgoInCurveStatus ObjectEnricher::getPrevEgoInCurveStatus() const
{
    return m_prev_ego_in_curve_status;
}

/**
 * \brief update the previous cycle ego yaw rate with the current
 */
void ObjectEnricher::updatePrevYawRateDegps(const f32 curr_yaw_rate_degps)
{
    m_prev_yaw_rate = curr_yaw_rate_degps;
}

/**
 * \brief update the previous cycle path radius of curvature with the current
 */
void ObjectEnricher::updatePrevPathROC(const f32 curr_path_roc_m)
{
    m_prev_path_radius_of_curvature_m = curr_path_roc_m;
}

/**
 * \brief Decides which boosting factor is valid depending on current inCurveStatus
 * \param[in] inCurveStatus
 */
static f32 RAPathProbBoostingFactor(const EgoInCurveStatus inCurveStatus)
{
    f32 prob_boosting = 1.0F; /* initial factor as multiply 1 won't affect */
    switch(inCurveStatus)
    {
        case(EGO_in_straight_path):
        /*Do nothing*/
        break;

        case(EGO_into_curve):
        prob_boosting = 1.2F;
        break;

        case(EGO_stable_in_curve):
        prob_boosting = 1.7F;
        break;

        case(EGO_exiting_curve):
        prob_boosting = 1.7F;
        break;

        default:
        /*Do nothing*/
        break;
    }
    return prob_boosting;
}

/**
 * \brief update the previous cycle Ego path state with the current
 */
void ObjectEnricher::updatePrevEgoInCurveStatus()
{
    m_prev_ego_in_curve_status = m_curr_ego_in_curve_status;
}

/**
 * \brief update the current cycle path radius of curvature after it gets calculated
 * \param[in] current_path_roc
 */
void ObjectEnricher::updateCurrPathROC(const f32 current_path_roc)
{
    m_curr_path_radius_of_curvature_m = current_path_roc;
}

/**
 * \brief CaLculate the Ego path behavior state in curves/straight path
 * \param[in] current_path_roc
 * \param[in] prev_Ego_in_curve_status
 * \param[in] yaw_rate_degps
 * \param[in] vel_long_mps
 */
void ObjectEnricher::CalcEgoInCurveStatus(const f32 current_path_roc, const EgoInCurveStatus prev_Ego_in_curve_status , const f32 yaw_rate_degps , const f32 vel_long_mps)
{
    EgoInCurveStatus inCurveStatus = EGO_in_straight_path;
    bool_T positive_trend = FALSE;
    bool_T negative_trend = FALSE;

    if(yaw_rate_degps >= 0.0F)
    {
        positive_trend = (yaw_rate_degps - m_prev_yaw_rate) >= 0.0F;
        negative_trend = (yaw_rate_degps - m_prev_yaw_rate) < 0.0F;
    }
    else
    {
        positive_trend = (yaw_rate_degps - m_prev_yaw_rate) <= 0.0F;
        negative_trend = (yaw_rate_degps - m_prev_yaw_rate) > 0.0F;
    }


    switch(prev_Ego_in_curve_status)
    {
        case EGO_in_straight_path:

            if( (( MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) >= static_cast<f32>(m_full_cfg->cfg.straight_to_intocurve_pc_diff))
                    && (TRUE == positive_trend))    &&
                    (current_path_roc <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m)))
                {
                    inCurveStatus = EGO_into_curve;
                }
            else
                {
                    /* Do nothing*/
                }
            break;

        case EGO_into_curve:

            if( ((MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) <= (static_cast<f32>(m_full_cfg->cfg.incrv_to_stblincrv_pc_diff_10th) * 0.1F))
                        && (TRUE == positive_trend)) &&
                        (current_path_roc <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m)))
                {
                    inCurveStatus = EGO_stable_in_curve;
                }
            else if( (( MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) > static_cast<f32>(m_full_cfg->cfg.straight_to_intocurve_pc_diff))
                    && (TRUE == positive_trend))    &&
                    (current_path_roc <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m)))
                {
                    inCurveStatus = EGO_into_curve;
                }
            else
                {
                    inCurveStatus = EGO_into_curve;
                }
            if ( (MTLI_AbsF32(yaw_rate_degps) <= 1.0F) || (vel_long_mps <= (static_cast<f32>(m_full_cfg->cfg.ra_min_long_vel_pc_kph) * MTLI_KPH_TO_MPS_F32)) )
                {
                    inCurveStatus = EGO_in_straight_path;
                }
            else
            {
                /* Do nothing*/
            }
            break;

        case EGO_stable_in_curve:

            if( (( MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) > static_cast<f32>(m_full_cfg->cfg.stblincrv_to_outcrv_pc_diff))
                    && (TRUE == negative_trend))    &&
                    (current_path_roc <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m)))
                {
                    inCurveStatus = EGO_exiting_curve;
                }
            else if( ((MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) <= (static_cast<f32>(m_full_cfg->cfg.incrv_to_stblincrv_pc_diff_10th) * 0.1F))
                        && (TRUE == positive_trend)) &&
                        (current_path_roc <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m)))
                {
                    inCurveStatus = EGO_stable_in_curve;
                }
            else
                {
                    inCurveStatus = EGO_stable_in_curve;
                }
            if ( (MTLI_AbsF32(yaw_rate_degps) <= 1.0F) || (vel_long_mps <= (static_cast<f32>(m_full_cfg->cfg.ra_min_long_vel_pc_kph) * MTLI_KPH_TO_MPS_F32)) )
                {
                    inCurveStatus = EGO_in_straight_path;
                }
            else
            {
                /* Do nothing*/
            }
            break;

        case EGO_exiting_curve:

            if(current_path_roc > static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m))
                {
                    inCurveStatus = EGO_in_straight_path;
                }
            else if( (MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) > static_cast<f32>(m_full_cfg->cfg.stblincrv_to_outcrv_pc_diff))
                    && (TRUE == negative_trend))
                {
                    inCurveStatus = EGO_exiting_curve;
                }
            else if( (MTLI_AbsSatDiffF32(current_path_roc, m_prev_path_radius_of_curvature_m) <= (static_cast<f32>(m_full_cfg->cfg.incrv_to_stblincrv_pc_diff_10th) * 0.1F))
                                    && (TRUE == positive_trend))
                {
                    inCurveStatus = EGO_stable_in_curve;
                }
            else
                {
                    inCurveStatus = EGO_exiting_curve;
                }
            break;
        default:
            inCurveStatus = EGO_in_straight_path;
            break;
    }
    m_curr_ego_in_curve_status = inCurveStatus;
}

/**
 * \brief objecect validation to have EGO probability boosted or not inside roundabouts
 * \param[in] object
 */
bool_T ObjectEnricher::IsValidRoundaboutTarget(DynamicObject &object,
                                               const f32 angle_to_path_thrs_deg) const
{
    bool_T validRoundaboutTarget = FALSE;
    const bool_T path_roc_sufficient = m_curr_path_radius_of_curvature_m <= static_cast<f32>(m_full_cfg->cfg.ra_min_path_curve_pc_m);

    if((m_curr_ego_in_curve_status == EGO_into_curve) &&
        (object.GetMeCipvInfo() == TRUE)              &&
        (TRUE == path_roc_sufficient))
    {
        validRoundaboutTarget = TRUE;
    }
    else if((m_curr_ego_in_curve_status == EGO_stable_in_curve)
         && ((object.GetMeCipvInfo() == TRUE)
                || (object.getObjAngleToPathDeg() <= angle_to_path_thrs_deg))
         && (TRUE == path_roc_sufficient))
    {
        validRoundaboutTarget = TRUE;
    }
    else if ((m_curr_ego_in_curve_status == EGO_exiting_curve)
            && (object.getObjAngleToPathDeg() <= angle_to_path_thrs_deg)
            && (TRUE == path_roc_sufficient))
    {
        validRoundaboutTarget = TRUE;
    }
    else
    {
        /* COVERAGE */
    }

    return validRoundaboutTarget;
}

/**
 * \brief Update the lane probabilities for the object.
 *
 * \param[in] object
 * \param[in] road
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 277}
 * \req{30180_SWReqSpec_ADSP_Rating, 278}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ObjectEnricher::UpdateLaneProbabilities(DynamicObject &object, const RoadModel &road,
                                             const f32& velocity_long_mps, const f32& yaw_rate_degps,
                                             const enum CASP_ego_lane_status_E &elch_status,
                                             const MTLI_cubic_polynomial_f32_S& ego_path_polynomial,
                                             const enum CASP_lane_change_direction_E &elch_direction) const
{
    f32 new_lane_probs[RoadConverter::OBEN_LANE_IDX_COUNT];
    f32 new_lane_change_probs[RoadConverter::OBEN_LANE_IDX_COUNT];
    f32 lane_prob_total = 0.0F;
    f32 lane_change_prob_total = 0.0F;
    bool_T is_center = FALSE;

    const f32 changing_lane_delta_Y_m = 4.0F;
    const f32 changing_lane_delta_heading_rad = 0.122173;  /* 7 degree */

    const f32 min_prob = 0.0001F;
    const bool_T ongoing_ego_lane_change = OngoingEgoLaneChange();
    const bool_T road_available = road.IsAvailable(object.GetMotionType());
    StationaryObjOnLaneBound(object, road);
    const f32 host_stable_yaw_rate_thresh_degps = GetYawRateStableThreshold(changing_lane_delta_Y_m, changing_lane_delta_heading_rad, velocity_long_mps);
    const bool_T driving_on_lane_bound = object.DrivingOnLaneBound(
        road, yaw_rate_degps, velocity_long_mps, elch_status, host_stable_yaw_rate_thresh_degps, elch_direction);
    const bool_T valid_stationary_object_scene = object.IsValidStationaryObjectScene(road, velocity_long_mps);
    const bool_T stationary_obj_on_lane_bound = (object.GetStationaryObjOnLeftBound()) || (object.GetStationaryObjOnRightBound());
    bool_T cutout_angle = FALSE;

    const bool_T is_rear_road_tracked = road.IsRearTrackedRoadAvaialble();

    if (   (CASP_C_TRUCK == object.GetClass())
        && (U16_MAX != object.OrientationUncer()))
    {
        /* check if object has left lane assignment and it is cutting out with respect to the left lane boundary */
        if  ((OBEN_LA_LEFT == object.GetLaneAssignment()) )
        {
            const si16 angle_to_left_bound_ddeg = object.ComputeAngletoLaneBoundary(road.GetLeftLanepoly(object.IsOnTheRear()), FALSE);
            cutout_angle =  angle_to_left_bound_ddeg >= static_cast<si16>(m_full_cfg->cfg.truck_cutout_angle_ddeg_thrs);
        }
        /* check if object has right lane assignment and it is cutting out with respect to the right lane boundary */
        else if ((OBEN_LA_RGHT == object.GetLaneAssignment()))
        {
            const si16 angle_to_rght_bound_ddeg = object.ComputeAngletoLaneBoundary(road.GetRightLanepoly(object.IsOnTheRear()), FALSE);
            cutout_angle =  angle_to_rght_bound_ddeg <= -static_cast<si16>(m_full_cfg->cfg.truck_cutout_angle_ddeg_thrs);
        }
        else
        {
            /* For Coverage */
        }
    }

    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const LaneAssignment current_lane_index = RoadConverter::LANE_INDICES[i];
        const f32 lane_prob = object.GetLaneProbability(current_lane_index);
        const f32 lane_change_prob = object.GetLaneChangeProbability(current_lane_index);

        f32 curr_lane_change_prob;
        const f32 obj_x_m = object.X();
        const f32 high_speed_threshold_mps = static_cast<f32>(m_full_cfg->cfg.high_host_speed_thrs_kph) * MTLI_KPH_TO_MPS_F32;
        const bool_T is_host_high_speed = (velocity_long_mps >= high_speed_threshold_mps);
        const bool_T is_vru =  (  (CASP_C_MOTORBIKE == object.GetClass())
                                ||(CASP_C_BICYCLE ==object.GetClass())
                                ||(CASP_C_PEDESTRIAN == object.GetClass())
                               );
        const bool_T two_wheelers =  (  (CASP_C_MOTORBIKE == object.GetClass())
                                      ||(CASP_C_BICYCLE ==object.GetClass()) );

        if (   (  (TRUE == road_available)
                ||(TRUE ==valid_stationary_object_scene)
                ||((is_rear_road_tracked) && (object.IsOnTheRear())))
            && (TRUE == m_road_in_sync)
            && (FALSE == driving_on_lane_bound)
            && (FALSE == stationary_obj_on_lane_bound)
            && (current_lane_index != OBEN_LA_INVALID))
        {
            MTLI_cubic_polynomial_f32_S left_boundary;
            MTLI_cubic_polynomial_f32_S right_boundary;
            road.GetLaneBoundaries(current_lane_index, object, left_boundary, right_boundary, ongoing_ego_lane_change,
                                   ego_path_polynomial);

            const f32 dist_to_ego_left_m = -CalculateDistance(object, road, left_boundary, current_lane_index, TRUE, FALSE,
                                                              m_full_cfg->cfg, cutout_angle, is_center);
            const f32 dist_to_ego_rght_m = CalculateDistance(object, road, right_boundary, current_lane_index, FALSE, TRUE,
                                                             m_full_cfg->cfg, cutout_angle, is_center);
            const f32 curr_lane_prob = ComputeLaneProbability(object, road, current_lane_index,
                                                              0.0F, m_full_cfg->cfg, is_center,
                                                              dist_to_ego_left_m, dist_to_ego_rght_m);
            if ((!is_vru) 
             || (two_wheelers && is_host_high_speed))
            {
                const f32 lane_change_thrs = GetLaneChangeThrs(object, current_lane_index, road);
                curr_lane_change_prob = ComputeLaneProbability(object, road, current_lane_index,
                                                               lane_change_thrs, m_full_cfg->cfg,is_center,
                                                               dist_to_ego_left_m, dist_to_ego_rght_m);
            }
            else
            {
                curr_lane_change_prob = 0.16667F;
            }

            new_lane_probs[i] = ComputeNewCumulativeProbability(lane_prob, curr_lane_prob, m_full_cfg->cfg);
            new_lane_change_probs[i] = ComputeNewCumulativeProbability(lane_change_prob, curr_lane_change_prob, m_full_cfg->cfg);
        }
        else if (  ( TRUE == driving_on_lane_bound)
                 &&(( TRUE == object.GetMeCipvInfo()) || (CASP_C_PEDESTRIAN == object.GetClass()))
                 &&( OBEN_PA_EGO == object.GetPathAssignment())
                 &&( current_lane_index == OBEN_LA_INVALID)
                )
        {
            const f32 lane_prob_factor = 1.095F;
            const f32 lane_change_prob_factor = 1.095F;
            const f32 min_prob_cipv = 0.17F;

            new_lane_probs[i] = MTLI_MaxF32(lane_prob, min_prob_cipv) * lane_prob_factor;
            new_lane_change_probs[i] = lane_change_prob * lane_change_prob_factor;
        }
        else if (((FALSE == road.ReliableSceneForLaneAssign(obj_x_m))
                    || (FALSE == m_road_in_sync)
                    || (TRUE == driving_on_lane_bound)
                    || (TRUE == stationary_obj_on_lane_bound))
                && (current_lane_index == OBEN_LA_INVALID))
        {
            const f32 lane_prob_factor = 1.045F;
            const f32 lane_change_prob_factor = 1.095F;
            const bool_T active_dolb_flag = (  (TRUE == object.GetHostLaneBoundFlag())
                                             &&(100.0F >= object.X())
                                            );
            const f32 min_prob_wo_cipv =( (  (50.0F >= object.X())
                                           &&(object.GetHostLaneBoundFlag())
                                           &&(  (  (OBEN_PA_EGO == object.GetPathAssignment())
                                                 &&(CASP_MT_DYNAMIC == object.GetMotionType()))
                                              ||(OBEN_LA_LEFT == object.GetLaneAssignment())
                                              ||(OBEN_LA_RGHT == object.GetLaneAssignment())))
                                         ||(active_dolb_flag)) ? 0.17F: 0.0001F;




            new_lane_probs[i] = MTLI_MaxF32(lane_prob, min_prob_wo_cipv) * lane_prob_factor;
            new_lane_change_probs[i] = (active_dolb_flag) ? (MTLI_MaxF32(lane_change_prob, min_prob_wo_cipv) * lane_change_prob_factor)
                                                           :(lane_change_prob * lane_change_prob_factor);
        }
        else
        {
            const f32 lane_prob_factor = 0.9F;
            const f32 lane_change_prob_factor = 0.85F;

            new_lane_probs[i] = lane_prob * lane_prob_factor;
            new_lane_change_probs[i] = lane_change_prob * lane_change_prob_factor;
        }

        new_lane_probs[i] = MTLI_MaxF32(new_lane_probs[i], min_prob);

        if (   (object.GetLaneChangeInfo() == FALSE)
             &&(ongoing_ego_lane_change == FALSE)
             &&((!is_vru) 
             || (two_wheelers && is_host_high_speed))
           )
        {
            new_lane_change_probs[i] = MTLI_MaxF32(new_lane_change_probs[i], min_prob);
        }
        else
        {
            new_lane_change_probs[i] = 1.0F;
        }

        lane_prob_total += new_lane_probs[i];
        lane_change_prob_total += new_lane_change_probs[i];
    }
    if (FALSE == driving_on_lane_bound)
    {
        object.SetHostLaneBoundCounter(0U);
    }

    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        object.SetLaneProbability(RoadConverter::LANE_INDICES[i], new_lane_probs[i]/ lane_prob_total);
        object.SetLaneChangeProbability(RoadConverter::LANE_INDICES[i], new_lane_change_probs[i]/ lane_change_prob_total);
    }
}

/**
 * \brief Update the path probability for the object.
 *
 * \param[in] object
 * \param[in] ego_path
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 292}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void ObjectEnricher::UpdatePathProbabilities(DynamicObject &object,
                                             const EgoPathModel &ego_path,
                                             const si16 steer_wheel_angle_vel_ddegps,
                                             const f32 yaw_rate_degps,
                                             const enum CASP_ego_lane_status_E &elch_status) const
{
    f32 new_path_probs[RoadConverter::OBEN_PATH_IDX_COUNT];
    f32 path_prob_total = 0.0F;
    bool_T close_path_object = FALSE;
    const f32 min_prob = 0.0001F;
    const bool_T distant_from_ego_lane = object.GetDistantFromEgoLaneInfo();
    const PathAssignment path_assignment = object.GetPathAssignment();
    const bool_T reliable_path_scene = ego_path.ReliableSceneForPathAssign(steer_wheel_angle_vel_ddegps);
    const bool_T is_vru = (   (CASP_C_BICYCLE == object.GetClass())
                           || (CASP_C_MOTORBIKE == object.GetClass())
                           || (CASP_C_PEDESTRIAN == object.GetClass()));

    const f32 obj_lateral_overlap_ego_prcnt =
        (1.0F
         - ((MTLI_AbsF32(object.Y())
             / (((static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.vehicle_width_cm) * MTLI_CM_TO_M_F32)
                 + object.GetWidth())
                * 0.5F))))
        * 100.0F;

    const f32 ncipv_stationary_rel_speed_mps = static_cast<f32>(m_full_cfg->cfg.obj_rel_spd_kph_10th) * 0.1F * MTLI_KPH_TO_MPS_F32;
    const bool_T static_obj_infront = ( (CASP_MT_STATIONARY == object.GetMotionType()) &&
                                        (CASP_C_PEDESTRIAN != object.GetClass()) &&
                                        (obj_lateral_overlap_ego_prcnt >= static_cast<f32>(m_full_cfg->cfg.obj_lat_ovrlp_ego_prcnt)) &&
                                        (object.YRelSpdMps() <= ncipv_stationary_rel_speed_mps));

    f32 ego_path_sigma = ego_path.GetPathSigma(object.X(), static_obj_infront, close_path_object);
    const f32 dist_to_ego_path_m = object.GetDistanceToEgoPathCm() * MTLI_CM_TO_M_F32;
    f32 angle_to_path_thrs_deg = (path_assignment != OBEN_PA_EGO) ? static_cast<f32>(m_full_cfg->cfg.ra_min_angle_to_path_thrs_deg) : static_cast<f32>(m_full_cfg->cfg.ra_max_angle_to_path_thrs_deg);
    angle_to_path_thrs_deg = (object.GetClass() == CASP_C_TRUCK) ? (angle_to_path_thrs_deg - 5.0F) : angle_to_path_thrs_deg;


    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const PathAssignment current_path_index = RoadConverter::PATH_INDICES[i];
        const f32 path_prob = object.GetPathProbability(current_path_index);

        if ((FALSE == distant_from_ego_lane)
            && (TRUE == m_path_in_sync)
            && (current_path_index != OBEN_PA_INVALID))
        {
            f32 in_path_thrs_m;
            if ((path_assignment == current_path_index)
                || ((path_assignment == OBEN_PA_INVALID)
                    && (current_path_index != OBEN_PA_EGO)))
            {
                in_path_thrs_m = m_full_cfg->cfg.in_to_out_path_thrs_m;
            }
            else if(  (TRUE == object.GetHostLaneBoundFlag())
                     &&(current_path_index == OBEN_PA_EGO)
                     &&(TRUE == object.GetMeCipvInfo())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment()))
            {
                in_path_thrs_m = m_full_cfg->cfg.dolb_cipv_in_path_thrs_m;
            }
            else
            {
                in_path_thrs_m = m_full_cfg->cfg.out_to_in_path_thrs_m;
            }
            if (  (TRUE == close_path_object)
                &&(TRUE == static_obj_infront)
               )
            {
                ego_path_sigma = ego_path_sigma * 0.1F;
                in_path_thrs_m = in_path_thrs_m * 0.5F;
            }

            /* detecting close path cut in targets */

            if(   (CASP_C_PEDESTRIAN != object.GetClass())
                &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                &&(OBEN_PA_LEFT == path_assignment)
                &&(OBEN_PA_LEFT == current_path_index)
                &&(   (object.YAbsSpeed() <= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_enable_cmps) * -1.0F * MTLI_CM_TO_M_F32))
                    ||(   (TRUE == object.GetPathCutin())
                        &&(object.YAbsSpeed() <= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_hyster_cmps) * MTLI_CM_TO_M_F32))))
                &&(  (static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_max_m) >= object.X())
                   ||(  (TRUE == object.GetPathCutin())
                      &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m) >= object.X())))
              )
            {
                in_path_thrs_m = m_full_cfg->cfg.out_to_in_path_thrs_m; /*  prob decreasing */
                object.SetPathCutin(TRUE);
            }
            else if (  (CASP_C_PEDESTRIAN != object.GetClass())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                     &&(OBEN_PA_LEFT == path_assignment)
                     &&(OBEN_PA_EGO == current_path_index)
                     &&(  (object.YAbsSpeed() <= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_enable_cmps) * -1.0F * MTLI_CM_TO_M_F32))
                        ||(  (TRUE == object.GetPathCutin())
                           &&(object.YAbsSpeed() <= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_hyster_cmps) * MTLI_CM_TO_M_F32))))
                     &&(  (static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_max_m) >= object.X())
                        ||(  (TRUE == object.GetPathCutin())
                           &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m)>= object.X())))
                    )
            {
                in_path_thrs_m = m_full_cfg->cfg.in_to_out_path_thrs_m; /*  prob increasing */
                object.SetPathCutin(TRUE);
            }
            else if (  (CASP_C_PEDESTRIAN != object.GetClass())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                     &&(OBEN_PA_RGHT == path_assignment)
                     &&(OBEN_PA_RGHT == current_path_index)
                     &&(  (object.YAbsSpeed() >= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_enable_cmps) * MTLI_CM_TO_M_F32))
                       ||(  (TRUE == object.GetPathCutin())
                          &&(object.YAbsSpeed() >= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_hyster_cmps) * MTLI_CM_TO_M_F32))))
                     &&(  (static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_max_m) >= object.X())
                       ||(  (TRUE == object.GetPathCutin())
                          &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m) >= object.X())))
                   )
            {
                in_path_thrs_m = m_full_cfg->cfg.out_to_in_path_thrs_m; /*  prob decreasing */
                object.SetPathCutin(TRUE);
            }
            else if (  (CASP_C_PEDESTRIAN != object.GetClass())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                     &&(OBEN_PA_RGHT == path_assignment)
                     &&(OBEN_PA_EGO == current_path_index)
                     &&(  (object.YAbsSpeed() >= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_enable_cmps) * MTLI_CM_TO_M_F32))
                        ||(  (TRUE == object.GetPathCutin())
                           &&(object.YAbsSpeed() >= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_hyster_cmps) * MTLI_CM_TO_M_F32))))
                     &&(  (static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_max_m) >= object.X())
                        ||(  (TRUE == object.GetPathCutin())
                           &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m) >= object.X())))
                    )
            {
                in_path_thrs_m = m_full_cfg->cfg.in_to_out_path_thrs_m; /*  prob increasing */
                object.SetPathCutin(TRUE);
            }
            else if (  (CASP_C_PEDESTRIAN != object.GetClass())
                     &&(TRUE == object.GetPathCutin())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                     &&(OBEN_PA_EGO == path_assignment)
                     &&(OBEN_PA_EGO == current_path_index)
                     &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m) >= object.X())
                    )
            {
                in_path_thrs_m = m_full_cfg->cfg.in_to_out_path_thrs_m; /*  prob increasing */
                object.SetPathCutin(FALSE);
            }
            else if (  (CASP_C_PEDESTRIAN != object.GetClass())
                     &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                     &&(TRUE == object.GetPathCutin())
                     &&(  (  (OBEN_PA_LEFT == path_assignment)
                           &&(object.YAbsSpeed() >= (static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_disable_cmps) * MTLI_CM_TO_M_F32))
                           &&(OBEN_PA_LEFT == current_path_index))
                        ||(  (OBEN_PA_RGHT == path_assignment)
                           &&(object.YAbsSpeed() <=(static_cast<f32>(m_full_cfg->cfg.path_cutin_lat_spd_disable_cmps) * -1.0F * MTLI_CM_TO_M_F32))
                           &&(OBEN_PA_RGHT == current_path_index))
                       )
                     &&(static_cast<f32>(m_full_cfg->cfg.path_cutin_long_dist_hyster_m) >= object.X())

                    )
            {
                object.SetPathCutin(FALSE);
                in_path_thrs_m = m_full_cfg->cfg.in_to_out_path_thrs_m; /*  prob increasing */
            }
            else
            {
                /* do nothing */
            }
            /* artf3052623: shrink the width of ego path in case the object is a two wheeler by 25% */
            const f32 ego_path_width_twowlr_m = 0.75F * (m_full_cfg->cfg.ego_path_lane_width_m);
            f32 ego_path_width_m = (TRUE == is_vru) ? ego_path_width_twowlr_m  : m_full_cfg->cfg.ego_path_lane_width_m;

            /* Adaptively widen ego path width by 15% for trucks to account for their larger physical envelope */
            if ((CASP_C_TRUCK == object.GetClass()) && (CASP_MT_DYNAMIC == object.GetMotionType()))
            {
                ego_path_width_m = 1.15F * (m_full_cfg->cfg.ego_path_lane_width_m);
            }

            const f32 vehicle_length =
                (static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_rear_axis_cm)
                 + static_cast<f32>(m_full_cfg->var_cfg->veh_dimensions.dist_cam_to_front_bumper_cm))
                * MTLI_CM_TO_M_F32;
            if ((object.X() - vehicle_length) < 0.0F)
            {
              /* artf2580917: shrink the width of path assignment to ego in case the object is next to ego by 20% */
              ego_path_width_m = 0.8F * (m_full_cfg->cfg.ego_path_lane_width_m);
            }
            const f32 curr_path_prob = ComputePathProbability(current_path_index, ego_path_sigma,
                                                              in_path_thrs_m, dist_to_ego_path_m,
                                                              ego_path_width_m);
            new_path_probs[i] = ComputeNewCumulativeProbability(path_prob, curr_path_prob, m_full_cfg->cfg);
        }
        else if(((TRUE == distant_from_ego_lane)
                    || (FALSE == reliable_path_scene)
                    || (FALSE == m_path_in_sync))
                && (current_path_index == OBEN_PA_INVALID))
        {
            const f32 path_prob_factor = 1.35F;
            new_path_probs[i] = path_prob * path_prob_factor;
        }
        else
        {
            const f32 path_prob_factor = 0.9F;
            new_path_probs[i] = path_prob * path_prob_factor;
        }

        if(  (CASP_C_PEDESTRIAN != object.GetClass())
           &&(current_path_index == OBEN_PA_EGO)
           &&(CASP_MT_DYNAMIC == object.GetMotionType())
           &&(TRUE == object.isInCurvDrivingTube(object.GetWidth(), dist_to_ego_path_m, yaw_rate_degps, m_full_cfg->var_cfg->veh_dimensions.vehicle_width_cm,
                    static_cast<f32>(m_full_cfg->cfg.ra_opp_str_direction_offset_m), static_cast<f32>(m_full_cfg->cfg.ra_str_direction_offset_m)))
           &&(TRUE == IsValidRoundaboutTarget(object, angle_to_path_thrs_deg)))
        {
            const f32 RA_path_prob_boosting_factor = RAPathProbBoostingFactor(m_curr_ego_in_curve_status);
            const f32 updated_old_prob = path_prob * RA_path_prob_boosting_factor;
            const f32 updated_new_prob = new_path_probs[i] * RA_path_prob_boosting_factor;
            new_path_probs[i] = MTLI_MaxF32(updated_old_prob, updated_new_prob);
            object.SetCIPVCounter(0U);
        }
        else if(  (CASP_C_PEDESTRIAN != object.GetClass())
               && (m_curr_ego_in_curve_status == EGO_in_straight_path)
               && (  (object.GetMeCipvInfo() == TRUE)
               /* cipv is false*/
                  || (  (object.getObjAngleToPathDeg() <= 3.0F) /* tightly aligned to path*/
                      &&(OBEN_LA_INVALID == object.GetLaneAssignment())
                      &&(25U == object.GetCIPVCounter())
                     )
                 )
               )
        {
            /*
            * reset counter to zero when obj is cipv and elch is triggered to avoid boosting logic trigger
            * in the upcoming cycles when cipv is lost and host already changed its lane (changing or intention)
            */
            if (   (CASP_ELS_STATIC != elch_status)
                && (CASP_ELS_UNKNOWN != elch_status))
            {
                object.SetCIPVCounter(0U);
            }
            /* counter for cipv signal for 1 second*/
            else if   ((object.GetMeCipvInfo())
                   &&  (OBEN_PA_EGO == current_path_index) /*this condition is to increment once the counter for same object*/
                   &&  (object.GetCIPVCounter() < 25U))
            {
                object.SetCIPVCounter(object.GetCIPVCounter() + 1U);
            }
            else
            {
                /* Keep counter as it is */
            }

            if (current_path_index == OBEN_PA_EGO)
            {
                const f32 p_cipv_given_ego = 0.7F;
                new_path_probs[i] *= p_cipv_given_ego;
            }
            else
            {
                const f32 p_cipv_given_not_ego = 0.3F;
                new_path_probs[i] *= p_cipv_given_not_ego;
            }
        }
        else
        {
            object.SetCIPVCounter(0U);
        }

        new_path_probs[i] = MTLI_MaxF32(new_path_probs[i], min_prob);

        path_prob_total += new_path_probs[i];

    }

    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        object.SetPathProbability(new_path_probs[i]/ path_prob_total, RoadConverter::PATH_INDICES[i]);
    }

}

/**
 * \brief Get index of path with maximum probability.
 *
 * \param[in] object
 * \return index
 */
static const PathAssignment GetPathIdxWithMaxP(const DynamicObject &object)
{
    std::pair<PathAssignment, f32> result(OBEN_PA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const f32 p_path_idx = object.GetPathProbability(RoadConverter::PATH_INDICES[i]);
        if (result.second < p_path_idx)
        {
            result.second = p_path_idx;
            result.first = RoadConverter::PATH_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get index of path with maximum probability without considering invalid.
 *
 * \param[in] object
 * \return index
 */
static const PathAssignment GetPathIdxWithMaxPWoInvalid(const DynamicObject& object)
{
    std::pair<PathAssignment, f32> result(OBEN_PA_INVALID, 0.0F);
    for (u8 i = 0U; i < (RoadConverter::OBEN_PATH_IDX_COUNT-1U); ++i)
    {
        const f32 p_path_idx = object.GetPathProbability(RoadConverter::PATH_INDICES[i]);
        if (result.second < p_path_idx)
        {
            result.second = p_path_idx;
            result.first = RoadConverter::PATH_INDICES[i];
        }
    }
    return result.first;
}

/**
 * \brief Get index of path with second max probability.
 * \param[in] object
 * \param[in] path_with_max_p
 * \return index
 */
static const PathAssignment GetPathIdxWithSecondMaxP(const DynamicObject& object, const PathAssignment& path_with_max_p)
{
    std::pair<PathAssignment, f32> result(OBEN_PA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const f32 p_path = object.GetPathProbability(RoadConverter::PATH_INDICES[i]);
        if ((result.second < p_path) && (RoadConverter::PATH_INDICES[i] != path_with_max_p))
        {
            result.second = p_path;
            result.first = RoadConverter::PATH_INDICES[i];
        }
    }
    return result.first;
}

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

/**
 * \brief Select the collision target id based on the external aeb trigger source
 * if trigger source is front camera, collision target id is mobil eye object id.
 * if trigger source is fusion aeb, collision target id is track id.
 *
 * \param[in] aeb_trigger_source
 * \param[in] me_object_id
 * \param[in] track_object_id
 * \return collision target id
 */

static u8 selectCollisonTargetID(const enum CASP_aeb_trigger_source_E& aeb_trigger_source,
                                  const u8 me_object_id,
                                  const u8 track_object_id)
{
    u8 collision_trgt_id = U8_MAX;
    if (CASP_ATS_FC_ONLY == aeb_trigger_source)
    {
        collision_trgt_id = me_object_id;
    }
    else if (CASP_ATS_FUSION == aeb_trigger_source)
    {
        collision_trgt_id = track_object_id;
    }
    else
    {
        /* COVERAGE */
    }
    return collision_trgt_id;
}

#endif

/**
 * \brief Determine path assignment for an object.
 *
 * \param[in,out] object
 *
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 294}
 * \req{30180_SWReqSpec_ADSP_Rating, 295}
 * \req{30180_SWReqSpec_ADSP_Rating, 519}
 * \verification
 * \vrevw
 * \vunit
 */
void ObjectEnricher::DeterminePathAssignment(DynamicObject &object, const RoadModel& road) const
{
    const PathAssignment& path_with_max_p = GetPathIdxWithMaxP(object);
    const f32 p_cand_path = object.GetPathProbability(path_with_max_p);
    const PathAssignment& prev_path_idx = object.GetPathAssignment();

    f32 min_path_prob_assign = m_full_cfg->cfg.min_prob_path_assign;
    f32 min_prob_init_path_assign = m_full_cfg->cfg.min_prob_init_path_assign;
    f32 min_prob_diff_path_assign =  m_full_cfg->cfg.min_prob_diff_path_assign;

    if (CASP_C_PEDESTRIAN == object.GetClass())
    {
        min_path_prob_assign = static_cast<f32>(m_full_cfg->cfg.ped_min_prob_path_assign) * 0.01F;          /* Different config parameter for pedestrian */
        min_prob_init_path_assign = static_cast<f32>(m_full_cfg->cfg.ped_min_prob_init_path_assign) * 0.01F;/* Different config parameter for pedestrian, */
        min_prob_diff_path_assign =  static_cast<f32>(m_full_cfg->cfg.ped_min_prob_diff_path_assign) * 0.01F;/* Different config parameter for pedestrian */
    }
    else
    {
       /* Coverage */
    }

    if ((path_with_max_p != OBEN_PA_INVALID)
        && (((prev_path_idx != OBEN_PA_INVALID)
            && (p_cand_path >= min_path_prob_assign))
        || ((prev_path_idx == OBEN_PA_INVALID)
            && (p_cand_path >= min_prob_init_path_assign))))
    {
        const PathAssignment& path_with_second_max_p = GetPathIdxWithSecondMaxP(object, path_with_max_p);
        const f32 p_second_path = object.GetPathProbability(path_with_second_max_p);

        if (p_cand_path >= (p_second_path + min_prob_diff_path_assign))
        {
            object.SetPathAssignment(path_with_max_p);
        }
        else if ((prev_path_idx != path_with_max_p)
            && (prev_path_idx != path_with_second_max_p))
        {
            object.SetPathAssignment(OBEN_PA_INVALID);
        }
        else
        {
            /* keep assignment*/
        }
    }
    /* Pedestrian will not enter the else if part of the code as CIPV of pedestrian is always false */
    else if (object.GetMeCipvInfo() == TRUE)
    {
        const PathAssignment& path_with_max_p_wo_invalid = GetPathIdxWithMaxPWoInvalid(object);

        if (path_with_max_p_wo_invalid == OBEN_PA_EGO)
        {
            object.SetPathAssignment(OBEN_PA_EGO);
        }
        else
        {
            object.SetPathAssignment(OBEN_PA_INVALID);
        }
    }
    else
    {
        object.SetPathAssignment(OBEN_PA_INVALID);
    }
    /* this cfg parameter "me_lane_assign_enable" is enabled according to P1
     * for the feature of overwriting OBEN lane assignment with ME lane assignment signal under certain conditions */
    if (1U == m_full_cfg->cfg.me_lane_assign_enable)
    {
        /*
        overwrite OBEN lane assignment with ME lane assignment signal when:
        object is stationary or nearly stationary in a curved road and ME lane assignment signal is Right or Left
        and OBEN lane assignment gives ego OR unknown with ego path assignment
        this is to avoid false selection of parked cars in adjacent lane when object position is not accurate in a curved
        road
        */
        if ( (MTLI_AbsF32(road.GetCurveRadius()) <= static_cast<f32>(m_full_cfg->cfg.mla_curve_radius_thresh_m))
        &&   (!MTLI_IsZeroF32(road.GetCurveRadius()))
        &&   ((CASP_MT_STATIONARY == object.GetMotionType())
            ||((CASP_MT_DYNAMIC == object.GetMotionType())
                && (MTLI_AbsF32(object.GetAbsSpeedMps()) <= static_cast<f32>(m_full_cfg->cfg.mla_abs_speed_mps))))
        &&   ((OBEN_LA_INVALID == object.GetLaneAssignment()) && (OBEN_PA_EGO == object.GetPathAssignment()))
        &&   ((CASP_MLA_RIGHT == object.GetMELaneAssignment())
            ||(CASP_MLA_LEFT == object.GetMELaneAssignment()))
        )
        {
            if (CASP_MLA_RIGHT == object.GetMELaneAssignment())
            {
                object.SetLaneAssignment(OBEN_LA_RGHT);
            }
            else
            {
                object.SetLaneAssignment(OBEN_LA_LEFT);
            }

        }
    }

}

/**
 * \brief Calculate the probabilities and perform lane assignment and path assignment for an object.
 *
 * \param[in,out] object
 * \param[in] road
 * \param[in] ego_path
 */
void ObjectEnricher::PerformLanePathAssignment(
    DynamicObject &object,
    const RoadModel &road,
    const EgoPathModel &ego_path,
    const CASP_host_state_base_S &host_state,
    const enum CASP_ego_lane_status_E &elch_status,
    const enum CASP_lane_change_direction_E &elch_direction
) const
{
    bool_T is_center = FALSE;
    calculateAndSetDistToEgoPath(object, road, ego_path.GetPolynomial(), m_curr_ego_in_curve_status == EGO_in_straight_path,
        (road.IsLeftBoundDetected() == TRUE) && (road.IsRightBoundDetected() == TRUE), m_full_cfg->cfg, is_center);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_LANE_PROBABILITIES);
#endif
    UpdateLaneProbabilities(object, road, host_state.velocity_long_mps, host_state.yaw_rate_degps, elch_status, ego_path.GetPolynomial(), elch_direction);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_LANE_PROBABILITIES);
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_LANE_ASSIGNMENT_AND_STATUS);
#endif
    DetermineLaneAssignmentAndStatus(object, road);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_LANE_ASSIGNMENT_AND_STATUS);
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_PATH_PROBABILITIES);
#endif
    UpdatePathProbabilities(object, ego_path, host_state.steer_wheel_angle_vel_ddegps, host_state.yaw_rate_degps, elch_status);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_UPDATE_PATH_PROBABILITIES);
    ZADSP_StartOrResumeMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_PATH_ASSIGNMENT);
#endif
    DeterminePathAssignment(object, road);
#ifdef XOBEN_ENABLE_RUNTIME
    ZADSP_SuspendMeasurement(XRUTM_RUNTIME_OBEN_DETERMINE_PATH_ASSIGNMENT);
#endif
#if (defined (XOBEN_DBG_ENABLE))
    const u32 ind = OBEN_dbg_data->num_object_infos;
    OBEN_dbg_data->num_object_infos++;
    OBEN_dbg_data->object_info[ind].id = object.Id();

    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        OBEN_dbg_data->object_info[ind].lane_probs[i] = object.GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        OBEN_dbg_data->object_info[ind].lane_change_probs[i] = object.GetLaneChangeProbability(RoadConverter::LANE_INDICES[i]);
    }
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        OBEN_dbg_data->object_info[ind].path_probs[i] = object.GetPathProbability(RoadConverter::PATH_INDICES[i]);
    }
    OBEN_dbg_data->object_info[ind].speed_towards_rel_lane_cmps = static_cast<si16>(object.GetChangeSpeedTowardsLane() * 100.0F);
#endif /* (defined (XOBEN_DBG_ENABLE)) */
}


/**
 * \brief Update the tracked objects from last cycle.
 *
 * \param[in] dyn_obj_list
 * \param[in] enrich_list
 */
void ObjectEnricher::UpdateTrackedInfos(const CASP_gen_dynamic_object_list_S &dyn_obj_list,
                                        CASP_dyn_obj_enrichment_list_S &enrich_list,
                                        const CASP_ego_lane_change_S &ego_lane_change,
                                        const CASP_road_model_S &road_model
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                                        ,const CASP_fcam_cnstr_area_S * const cnstr_area_obj_list_ptr,
                                        CASP_ca_obj_enrichment_list_S &cnstr_area_obj_enr_list
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
                                        )
{
    unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS> new_tracked_objects_map;
    const u8 dyn_obj_count = MTLI_MinU8(dyn_obj_list.num_objects, static_cast<u8>(CASP_EMOD_MAX_NUM_OBJECTS));
    for (u8 i = 0U; i < dyn_obj_count; ++i)
    {

        DynamicObject new_tracked_object;
        new_tracked_object.Init(dyn_obj_list.objects[i], enrich_list.object_enrichment[i]);
        if (m_tracked_objects_map.ContainsKey(new_tracked_object.Id()))
        {
            const DynamicObject &old_tracked_obj = m_tracked_objects_map[new_tracked_object.Id()];
            new_tracked_object.CopyTrackedInfo(old_tracked_obj);
        }
        (void)new_tracked_objects_map.Insert(new_tracked_object.Id(), new_tracked_object);
    }
    m_tracked_objects_map = new_tracked_objects_map;

    /* Should we initialize and track the ca object map, if there is a non zero element count */

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    if (cnstr_area_obj_list_ptr->valid)
    {
        const u8 ca_obj_count = MTLI_MinU8(cnstr_area_obj_list_ptr->num_objects, CASP_CNSTR_AREA_ELEMENTS_MAX);
        unordered_map<u8, StationaryObject, CASP_CNSTR_AREA_ELEMENTS_MAX> new_tracked_ca_objects_map;
        for (u8 i = 0U; i < ca_obj_count; ++i)
        {
            StationaryObject new_tracked_ca_object;
            new_tracked_ca_object.Init(cnstr_area_obj_list_ptr->objects[i], cnstr_area_obj_enr_list.ca_obj_enrichment[i]); //define init function for StationaryObject Class
            if(m_tracked_ca_objects_map.ContainsKey(new_tracked_ca_object.Id()))
            {
                const StationaryObject &old_tracked_ca_obj = m_tracked_ca_objects_map[new_tracked_ca_object.Id()];
                new_tracked_ca_object.CopyTrackedInfo(old_tracked_ca_obj);
            }
            (void)new_tracked_ca_objects_map.Insert(new_tracked_ca_object.Id(), new_tracked_ca_object);
        }
        this->m_tracked_ca_objects_map = new_tracked_ca_objects_map;
    }

#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */


    if (    (road_model.boundaries[CASP_BOUNDARY_IDX_L].type == CASP_BT_NONE)
         || (road_model.boundaries[CASP_BOUNDARY_IDX_L].quality == CASP_LQ_NOT_AVAILABLE)
         || (road_model.boundaries[CASP_BOUNDARY_IDX_R].type == CASP_BT_NONE)
         || (road_model.boundaries[CASP_BOUNDARY_IDX_R].quality == CASP_LQ_NOT_AVAILABLE)
       )
    {
        m_ego_lane_change = FALSE;
    }
    else if (((ego_lane_change.status == CASP_ELS_STATIC)
               || (ego_lane_change.status == CASP_ELS_UNKNOWN))
            && (ego_lane_change.lane_change_direction == CASP_LCD_NO_CHANGE))
    {
        const f32 ego_lane_change_finish_dist_m = 0.9F;

        if ((m_ego_lane_change)
            && (road_model.boundaries[CASP_BOUNDARY_IDX_L].polynomial.d > ego_lane_change_finish_dist_m)
            && (road_model.boundaries[CASP_BOUNDARY_IDX_R].polynomial.d < -ego_lane_change_finish_dist_m))
        {
            m_ego_lane_change = FALSE;
        }
        else
        {
            /* COVERAGE */
        }
    }
    else
    {
        m_ego_lane_change = TRUE;
    }

}

/**
 * \brief Shift existing lane assignment if there is an ego lane change.
 *
 * \param[in] elc_direction
 */
void ObjectEnricher::ShiftLaneAssignmentForElc(const CASP_ego_lane_change_S * const elch_info)
{
    if (elch_info->lane_change_direction != CASP_LCD_NO_CHANGE)
    {
        unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS>::iterator obj_iter;
        for (obj_iter = m_tracked_objects_map.begin(); obj_iter != m_tracked_objects_map.end(); ++obj_iter)
        {
            const DynamicObject obj_cpy = obj_iter->second;
            DynamicObject &obj = obj_iter->second;
            obj.InitLaneProbabilityMaps();
            for (u16 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
            {
                obj.SetLaneProbability(m_road_converter.GetAfterElc(RoadConverter::LANE_INDICES[i], elch_info->lane_change_direction),
                    obj_cpy.GetLaneProbability(RoadConverter::LANE_INDICES[i]));
                if (CASP_C_PEDESTRIAN != obj.GetClass())
                {
                    obj.SetLaneChangeProbability(m_road_converter.GetAfterElc(RoadConverter::LANE_INDICES[i], elch_info->lane_change_direction),
                                                 obj_cpy.GetLaneChangeProbability(RoadConverter::LANE_INDICES[i]));

                }
            }
            obj_iter->second.SetLaneAssignment(
                m_road_converter.GetAfterElc(obj_iter->second.GetLaneAssignment(), elch_info->lane_change_direction));
            if (CASP_C_PEDESTRIAN != obj.GetClass())
            {
                obj_iter->second.SetLaneChangeDestination(
                    m_road_converter.GetAfterElc(obj_iter->second.GetLaneChangeDestination(), elch_info->lane_change_direction));
            }

        }
    }
}

/**
 * \brief Determine lower and upper velocity limit for oncoming object detection.
 *
 * \param[in] config
 * \param[in] host_state_gen
 * \param[out] oncoming_vel_lower_limit_cmps
 * \param[out] oncoming_vel_upper_limit_cmps
 */
void ObjectEnricher::DetermineOncomingLimits(si16 * const oncoming_vel_lower_limit_cmps,
                                             si16 * const oncoming_vel_upper_limit_cmps,
                                             const OBEN_cfg_S &config,
                                             const CASP_host_state_base_S &host_state_gen)
{
    const f32 abs_host_vel_long_mps = MTLI_AbsF32(host_state_gen.velocity_long_mps);
    const f32 abs_host_acc_long_mmpss = MTLI_AbsF32(static_cast<f32>(host_state_gen.acceleration_long_mmpss));

    const si16 oncoming_vel_lower_limit_vel_cmps = MTLI_ConvRoundF32ToSi16(
        Lookup(config.host_vel_long_onc_mps, config.oncoming_vel_lower_limit_cmps,
            OBEN_ONC_LOOKUP_SIZE, abs_host_vel_long_mps));

    const si16 oncoming_vel_upper_limit_vel_cmps = MTLI_ConvRoundF32ToSi16(
        Lookup(config.host_vel_long_onc_mps, config.oncoming_vel_upper_limit_cmps,
            OBEN_ONC_LOOKUP_SIZE, abs_host_vel_long_mps));

    const si16 oncoming_vel_lower_limit_acc_cmps = MTLI_ConvRoundF32ToSi16(
        Lookup(config.host_acc_long_onc_mmpss, config.oncoming_vel_lower_limit_cmps,
            OBEN_ONC_LOOKUP_SIZE, abs_host_acc_long_mmpss));

    const si16 oncoming_vel_upper_limit_acc_cmps = MTLI_ConvRoundF32ToSi16(
        Lookup(config.host_acc_long_onc_mmpss, config.oncoming_vel_upper_limit_cmps,
            OBEN_ONC_LOOKUP_SIZE, abs_host_acc_long_mmpss));

    *oncoming_vel_lower_limit_cmps = MTLI_MinSi16(oncoming_vel_lower_limit_vel_cmps,
                                                  oncoming_vel_lower_limit_acc_cmps);

    *oncoming_vel_upper_limit_cmps = MTLI_MinSi16(oncoming_vel_upper_limit_vel_cmps,
                                                  oncoming_vel_upper_limit_acc_cmps);
}

/**
 * \brief Main update method to calculate the object enrichment information.
 *
 * \param[in] input
 * \param[out] output
 *
 * \req{30180_SWReqSpec_ADSP_Rating, 292}
 * \req{30180_SWReqSpec_ADSP_Rating, 294}
 * \req{30180_SWReqSpec_ADSP_Rating, 295}
 * \req{30180_SWReqSpec_ADSP_Rating, 277}
 * \req{30180_SWReqSpec_ADSP_Rating, 278}
 * \req{30180_SWReqSpec_ADSP_Rating, 282}
 * \req{30180_SWReqSpec_ADSP_Rating, 519}
 * \req{30180_SWReqSpec_ADSP_Rating, 520}
 */
void ObjectEnricher::EnrichObjects( const struct OBEN_input_S &input,
                                    struct OBEN_output_S &output
                                  )
{
    const u32 MAX_TIME_DIFF_US = 200000U;
    si16 maxLongDistance_cm = 0;
    bool_T no_error;
    m_road_in_sync = MTLI_MinDeltaU32(input.dynamic_object_list->timestamp_us, input.road_model->timestamp_us) <= MAX_TIME_DIFF_US;
    m_path_in_sync = MTLI_MinDeltaU32(input.dynamic_object_list->timestamp_us, input.ego_path_gen->timestamp_us) <= MAX_TIME_DIFF_US;

    typedef unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS>::iterator obj_entry_it_type;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
        typedef unordered_map<u8, StationaryObject, CASP_CNSTR_AREA_ELEMENTS_MAX>::iterator stnry_objt_itr_type;
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/
    const RoadModel road(*input.road_model, *m_full_cfg);
    const EgoPathModel ego_path(*input.ego_path_gen, input.host_state_gen->velocity_long_mps, *m_full_cfg);
    const MTLI_cubic_polynomial_f32_S ego_path_poly = ego_path.GetPolynomial();

    UpdateTrackedInfos(*input.dynamic_object_list, *output.dyn_obj_enrichment_list, // create object and copy the object infos from previous cycle
                       *input.ego_lane_change, *input.road_model
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                       ,input.construction_area_objects, *output.ca_obj_enrichment_list
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/
                       );

    ShiftLaneAssignmentForElc(input.ego_lane_change);

    si16 oncoming_vel_lower_limit_cmps = 0;
    si16 oncoming_vel_upper_limit_cmps = 0;
    DetermineOncomingLimits(&oncoming_vel_lower_limit_cmps, &oncoming_vel_upper_limit_cmps,
                            m_full_cfg->cfg, *input.host_state_gen);

    for (obj_entry_it_type obj_entry_it = m_tracked_objects_map.begin();
        obj_entry_it != m_tracked_objects_map.end(); ++obj_entry_it)
    {
        obj_entry_it->second.SetMeId(*input.me4_ext_object_info_list);
        if (CASP_C_PEDESTRIAN != obj_entry_it->second.GetClass())
        {
            obj_entry_it->second.SetBlinkerInfo(*input.me4_ext_object_info_list);
            obj_entry_it->second.SetMeCipvInfo(input.me4_ext_object_info_list->id_cipv, *output.dyn_obj_enrichment_list);
            obj_entry_it->second.DetermineOncomingStatus(oncoming_vel_lower_limit_cmps,
                                                         oncoming_vel_upper_limit_cmps);
            /* set ME cipv as not oncoming */
            if (TRUE == obj_entry_it->second.GetMeCipvInfo())
            {
                obj_entry_it->second.setIsOncomingFlag(FALSE);
            }
        }
        obj_entry_it->second.ComputeAbsoluteVectorSpeed(m_full_cfg->cfg.v_x_tgt_thr_for_abs_spd_cmps);
        obj_entry_it->second.ComputeRelativeVectorSpeed(input.host_state_gen->velocity_long_mps);
        obj_entry_it->second.CalculateTTC(*m_full_cfg->var_cfg);
        obj_entry_it->second.ComputeEgoLaneDistances(road, m_full_cfg->cfg, ego_path_poly);
        obj_entry_it->second.ComputeAnglesToEgopath(*input.ego_path_gen);
        obj_entry_it->second.SetMELaneAssignment(*input.me4_ext_object_info_list);
        PerformLanePathAssignment(obj_entry_it->second, road, ego_path,
                                 *input.host_state_gen, input.ego_lane_change->status, input.ego_lane_change->lane_change_direction);
        obj_entry_it->second.CheckROI(m_full_cfg->cfg);
        if(obj_entry_it->second.GetX() > maxLongDistance_cm)
        {
            maxLongDistance_cm = obj_entry_it->second.GetX();
        }
    }
    output.obj_detection_range->farthest_object_detect_cm = maxLongDistance_cm;
    no_error = MTLI_CastU16ToU8(&output.dyn_obj_enrichment_list->num_object_enrichment, m_tracked_objects_map.size());
    XOBEN_ERRT(no_error, ERRT_ASSERT);
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    for(stnry_objt_itr_type stnry_obj_it = m_tracked_ca_objects_map.begin();
         stnry_obj_it != m_tracked_ca_objects_map.end(); ++stnry_obj_it)
    {
        stnry_obj_it->second.PerformLanePathAssignment(road, m_full_cfg->cfg, ego_path,
                                  *input.host_state_gen,
                                   m_road_in_sync, m_path_in_sync);
        stnry_obj_it->second.ComputeEgoLaneDistances(road, m_full_cfg->cfg);
        stnry_obj_it->second.CheckROI(m_full_cfg->cfg);
        stnry_obj_it->second.CalculateTTC(*m_full_cfg->var_cfg, input.host_state_gen->velocity_long_mps);

    }
    if ((NULL != input.construction_area_objects) && (input.construction_area_objects->valid))
    {
        no_error = MTLI_CastU16ToU8(&output.ca_obj_enrichment_list->ca_obj_count, m_tracked_ca_objects_map.size());
        XOBEN_ERRT(no_error, ERRT_ASSERT);
    }
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/
}

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

/**
 * \brief Main ESS method to compute distance to collsion, overlap left and right distances of collision target.
 *
 * \param[in] input
 * \param[out] output
 * \requirements
 * \req{30180_SWReqSpec_ADSP_Rating, 632}
 * \req{30180_SWReqSpec_ADSP_Rating, 637}
 * \req{30180_SWReqSpec_ADSP_Rating, 683}
 * \req{30180_SWReqSpec_ADSP_Rating, 684}
 * \verification
 * \vrevw
 * \vunit
 */


void ObjectEnricher::CollisionTargetEnrichment(const struct OBEN_input_S &input,
                                               struct OBEN_output_S &output)
{
    if(input.aeb_ess_input->is_aeb_available)
    {
        typedef unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS>::iterator collision_target_it;
        collision_target_it col_trgt;
        collision_target_it dyn_trgt;
        DynamicObject col_trgt_info;
        bool_T is_col_trgt_lost = TRUE;
        u8 collision_trgt_id   = U8_MAX;
        const u8 aeb_trgt_id    = input.aeb_ess_input->aeb_target_id;
        const enum  CASP_aeb_trigger_source_E aeb_trigger_source = input.aeb_ess_input->aeb_trigger_source;
        for(col_trgt = m_tracked_objects_map.begin(); col_trgt != m_tracked_objects_map.end(); ++col_trgt)
        {
            const u8 me_object_id    = col_trgt->second.MeId();
            const u8 track_object_id = col_trgt->second.Id();
            const bool_T is_aeb_trgt_id_valid = (  ((U8_MAX != aeb_trgt_id)  && (CASP_ATS_FUSION == aeb_trigger_source))
                                           ||((0U != aeb_trgt_id) && (CASP_ATS_FC_ONLY == aeb_trigger_source))
                                          );
            collision_trgt_id = selectCollisonTargetID(aeb_trigger_source, me_object_id, track_object_id);

            /* select the target from dynamic object list
             *  if 1) aeb target id  and ME id are matching and  aeb_trigger_source is CASP_ATS_FC_ONLY
             *     2) aeb target id  and track object id are matching and  aeb_trigger_source is CASP_ATS_FUSION
             */
            if ((collision_trgt_id == aeb_trgt_id) && (is_aeb_trgt_id_valid))
            {
                const u8 dyn_obj_id = col_trgt->second.Id();
                col_trgt_info = col_trgt->second;
                is_col_trgt_lost = FALSE;
                m_dyn_obj_id = dyn_obj_id;
                m_is_collision_trgt_lost = is_col_trgt_lost;
                break;
            }
            /* if aeb target is not matching, The system should keep on collision target based on dynamic
             * object ID as long as the target is present in dynamic object list */
            else if ((col_trgt == (m_tracked_objects_map.end() - 1)) && (FALSE == m_is_collision_trgt_lost))
            {      
                for (dyn_trgt = m_tracked_objects_map.begin(); dyn_trgt != m_tracked_objects_map.end(); ++dyn_trgt)
                {
                    if (dyn_trgt->second.Id() == m_dyn_obj_id)
                    {
                        col_trgt_info = dyn_trgt->second;
                        is_col_trgt_lost = FALSE;
                        m_is_collision_trgt_lost = is_col_trgt_lost;
                        break;
                    }
                    else if (dyn_trgt == (m_tracked_objects_map.end() - 1))
                    {
                        is_col_trgt_lost = TRUE;
                        m_is_collision_trgt_lost = is_col_trgt_lost;
                    }
                    else
                    {
                        /* do nothing */
                    }
                }
            }
            else
            {
                    /* do nothing */
            }
        }
        if(FALSE == is_col_trgt_lost)
        {
            CollisionTarget collision_target(input.aeb_ess_input->is_aeb_available,
                                             *m_full_cfg);
            collision_target.ComputeOverlapDist(col_trgt_info);
            collision_target.ComputeDistanceToCollision(col_trgt_info.GetTTC(), input.host_state_gen->velocity_long_mps);
            collision_target.ComputeOrientationMrad(col_trgt_info);
            output.collision_target_info->overlap_left_cm = collision_target.GetOverlapLeft();
            output.collision_target_info->overlap_right_cm = collision_target.GetOverlapRight();
            output.collision_target_info->distance_to_collision_cm = collision_target.GetDistanceToCollision();
            if (col_trgt_info.GetPredictionAgeMs() > 0)
            {
                is_col_trgt_lost = TRUE;
            }
            output.collision_target_info->is_collision_target_lost = is_col_trgt_lost;
            output.collision_target_info->track_id = m_dyn_obj_id;
            output.collision_target_info->time_to_collision_ms =
                    MTLI_ConvFloorF32ToU16(col_trgt_info.GetTTC() * 1000.0F);
            output.collision_target_info->box = col_trgt_info.GetPositionBox();
            output.collision_target_info->box.orientation_mrad = collision_target.GetOrientationMrad();
            output.collision_target_info->abs_speed_cmps = collision_target.AbsSpeedCmps(col_trgt_info);
            output.collision_target_info->long_speed_cmps = MTLI_ConvRoundF32ToSi16(col_trgt_info.XAbsSpeed() * MTLI_M_TO_CM_F32);
            output.collision_target_info->lat_speed_cmps = MTLI_ConvRoundF32ToSi16(col_trgt_info.YAbsSpeed() * MTLI_M_TO_CM_F32);
            output.collision_target_info->classification = col_trgt_info.GetClass();
        }
        else
        {
            output.collision_target_info->is_collision_target_lost = is_col_trgt_lost;
            output.collision_target_info->track_id = U8_MAX;
            output.collision_target_info->distance_to_collision_cm = SI16_MAX;
        }
    }
    else
    {
        /* do nothing */
    }
}
#endif  /* (F_AD_EMER_FUNCTIONS == F_DAS_ON)) */

/**
 * \brief Get tracked objects.
 *
 * \return m_tracked_objects_map
 */

const unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS> &ObjectEnricher::GetTrackedObjects() const
{
    return m_tracked_objects_map;
}

/**
 * \brief Get info about ego lane change.
 *
 * \return ego lane change info
 */
bool_T ObjectEnricher::OngoingEgoLaneChange() const
{
    return m_ego_lane_change;
}

/**
 * \brief Get info stationary object on lane boundary.
 *
 */
void ObjectEnricher::StationaryObjOnLaneBound(DynamicObject& object, const RoadModel& road) const
{
    const f32 distance_thrs_high = 0.525F;
    const f32 distance_thrs_low = 0.4F;
    const LaneAssignment& prev_lane_idx = object.GetLaneAssignment();
    const f32 length = static_cast<f32>(object.GetLength()) * MTLI_CM_TO_M_F32;
    const f32 sufficient_obj_pos =  object.X() + length + 1.0F;
    /* Threshold below which the lane is considered too narrow to trust boundary boosting */
    const f32 min_valid_lane_width_m = 2.5F;
    /* Calculate current ego lane width at the host vehicle (d-parameter offset) */
    f32 ego_lane_width_m = 3.5F;

    if (road.IsLeftBoundDetected() && road.IsRightBoundDetected())
    {
        // Get left lane offset and right lane offset
        const CASP_boundary_S left_bnd = road.GetLeftLaneBoundary();
        const CASP_boundary_S right_bnd = road.GetRightLaneBoundary();
        ego_lane_width_m = left_bnd.polynomial.d - right_bnd.polynomial.d;
    }

    // Only apply the boundary logic if the lane is reasonably wide
    if (ego_lane_width_m >= min_valid_lane_width_m)
    {
        // Calculate object geometric center
        const f32 obj_heading = object.OrientationMrad() * MTLI_MRAD_TO_RAD_F32;
        const f32 x_center = object.X() + ((length / 2.0F) * MTLI_CosF32Rad(obj_heading));
        const f32 y_center = object.Y() + ((length / 2.0F) * MTLI_SinF32Rad(obj_heading));

        // Get EGO lane boundary polynomials
        const MTLI_cubic_polynomial_f32_S& left_poly = road.GetLeftLanepoly(FALSE);
        const MTLI_cubic_polynomial_f32_S& right_poly = road.GetRightLanepoly(FALSE);

        // Calculate positive orthogonal distances from target center (y_center) to both boundaries
        // Left boundary is above y_center (so returns negative, negated here for positive distance)
        const f32 dist_to_left_m = -CalculateDistance(x_center, y_center, left_poly);
        // Right boundary is below y_center (so returns positive, kept as-is)
        const f32 dist_to_right_m = CalculateDistance(x_center, y_center, right_poly);

        // Check if the distance from the target center to both boundaries is equal to half-lane width within 75 cm tolerance
        const f32 half_lane_width = ego_lane_width_m * 0.5F;
        const f32 centering_tolerance_m = 0.5F; // 50 cm offset tolerance
        const bool_T is_center_inside_lane = (CASP_MT_STATIONARY == object.GetMotionType())
                                          && (MTLI_AbsF32(dist_to_left_m - half_lane_width) <= centering_tolerance_m)
                                          && (MTLI_AbsF32(dist_to_right_m - half_lane_width) <= centering_tolerance_m);

        if (TRUE == is_center_inside_lane)
        {
            object.SetStationaryObjOnLeftBound(FALSE);
            object.SetStationaryObjOnRightBound(FALSE);
        }
        else
        {
            if ((road.IsLeftBoundDetected() == TRUE) && (!object.IsOnTheRear()))
            {
                const f32 object_left_bound_offset_m = object.GetAbsDistanceToLeftBound();

                if  (  (FALSE == object.GetStationaryObjOnLeftBound())
                    && (CASP_MT_STATIONARY == object.GetMotionType())
                    && (object_left_bound_offset_m < distance_thrs_low)
                    && (sufficient_obj_pos < (road.GetLeftBoundDetectRange()))
                    && (prev_lane_idx != OBEN_LA_EGO)
                    )
                {
                    object.SetStationaryObjOnLeftBound(TRUE);
                }

                else if (  (TRUE == object.GetStationaryObjOnLeftBound()) 
                        && (CASP_MT_STATIONARY == object.GetMotionType())
                        && (object_left_bound_offset_m < distance_thrs_high) 
                        && (object.X() < (road.GetLeftBoundDetectRange()))
                        )
                {
                    object.SetStationaryObjOnLeftBound(TRUE);
                }

                else
                {
                    object.SetStationaryObjOnLeftBound(FALSE);
                }
            }
        
            if (  (road.IsRightBoundDetected() == TRUE)
                &&(!object.IsOnTheRear()))
            {
                const f32 object_right_bound_offset_m = object.GetAbsDistanceToRightBound();

                if  (  (FALSE == object.GetStationaryObjOnRightBound())
                    && (CASP_MT_STATIONARY == object.GetMotionType())
                    && (object_right_bound_offset_m < distance_thrs_low)
                    && (sufficient_obj_pos < (road.GetRightBoundDetectRange()))
                    && (prev_lane_idx != OBEN_LA_EGO)
                    )
                {
                    object.SetStationaryObjOnRightBound(TRUE);
                }

                else if (  (TRUE == object.GetStationaryObjOnRightBound())
                        && (CASP_MT_STATIONARY == object.GetMotionType())
                        && (object_right_bound_offset_m <= distance_thrs_high)
                        && (object.X() < (road.GetRightBoundDetectRange()))
                        )
                {
                    object.SetStationaryObjOnRightBound(TRUE);
                }

                else
                {
                    object.SetStationaryObjOnRightBound(FALSE);
                }
            }
        }
    }
    else
    {
        /* If the lane is too narrow, force the boundary flags to FALSE so the
         * object remains strongly associated with the ego lane. */
        object.SetStationaryObjOnLeftBound(FALSE);
        object.SetStationaryObjOnRightBound(FALSE);
    }
}

/**
 * \brief Delete enrichment infos.
 *
 */

        void ObjectEnricher::DeleteEnrichInfos()
        {
            typedef unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS>::iterator obj_entry_it_type;
            for (obj_entry_it_type obj_entry_it = m_tracked_objects_map.begin();
                 obj_entry_it != m_tracked_objects_map.end();
                 ++obj_entry_it)
            {
                obj_entry_it->second.DeleteEnrichInfo();
            }

}
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
const unordered_map<u8, StationaryObject, CASP_CNSTR_AREA_ELEMENTS_MAX> &ObjectEnricher::GetTrackedCAObjects() const
{
    return m_tracked_ca_objects_map;
}
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON)*/

#ifdef XOBEN_DBG_MODU_TEST_ENABLE
    /**
     * \brief get the current cycle Ego path state
     */
    EgoInCurveStatus ObjectEnricher::getCurrEgoInCurveStatus()
    {
        return m_curr_ego_in_curve_status;
    }

    /**
     * \brief set the current cycle Ego path state
     */
    void ObjectEnricher::setCurrEgoInCurveStatus(EgoInCurveStatus curr_ego_in_curve_status)
    {
        m_curr_ego_in_curve_status = curr_ego_in_curve_status;
    }

    /**
     * \brief wrapper for static function RAPathProbBoostingFactor
     */
    f32 ObjectEnricher::W_RAPathProbBoostingFactor(EgoInCurveStatus inCurveStatus)
    {
        const EgoInCurveStatus status = inCurveStatus;
    return RAPathProbBoostingFactor(status);
    }

    bool_T ObjectEnricher::W_OngoingEgoLaneChange() const
    {
        return OngoingEgoLaneChange();
    }

    void ObjectEnricher::W_PerformLanePathAssignment(DynamicObject &object, const RoadModel &road, 
                                                    const EgoPathModel &ego_path, const CASP_host_state_base_S &host_state, 
                                                    const enum CASP_ego_lane_status_E &elch_status, const enum CASP_lane_change_direction_E &elch_direction) const 
    {
        PerformLanePathAssignment(object, road, ego_path, host_state, elch_status, elch_direction); 
    }

#endif

/**
 * \}
 */

}

