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

#include "oben_dynamic_object.hpp"

namespace OBEN
{
    INLINE static bool_T isTrue(const u8 val)
    {
        return (0U != val);
    }

    DynamicObject::DynamicObject()
        : raw_info(NULL), enrichment_info(NULL), rear_center_pos_m(), lane_index(OBEN_LA_INVALID),
          destination_lane_index(OBEN_LA_INVALID), path_index(OBEN_PA_INVALID),lane_probs(),lane_change_probs(),
          path_probs(),y_left_edge_m(0.0F), y_rght_edge_m(0.0F), dist_to_left_bound_m(F32_MAX),
          dist_to_right_bound_m(F32_MAX), speed_towards_lane(0.0F), prev_change_speed_towards_lane(0.0F), prev_intention_speed_towards_lane(0.0F), enable_lc_speed_cycles(0U),
          hold_lc_speed_cycles(0U), disable_lc_speed_cycles(0U),
          host_lane_bound_counter(0U) ,m_me_object_id(0U), cipv_counter(0U), m_me_lane_assign(CASP_MLA_UNKNOWN),is_oncoming(FALSE),
          distant_from_ego_lane(FALSE), me_cipv(FALSE), blinker_left(FALSE),
          blinker_right(FALSE), lane_change_info(FALSE), lane_change_dest_suppression(FALSE), m_prev_in_driving_tube(FALSE),
          stationary_obj_on_right_bound(FALSE), stationary_obj_on_left_bound(FALSE),
          possible_cutin_left(FALSE), possible_cutin_rght(FALSE), shifted_lc_threshold(FALSE),is_host_lane_bound(FALSE), m_path_cutin(FALSE),
        is_vln_created(FALSE), is_close_path_trgt_cutout(FALSE),is_on_the_rear(FALSE), is_oncoming_lat(FALSE){}

    DynamicObject::~DynamicObject() {}
    
    /**
     * \brief Get Lane Probabilities
     * \return lane_probs
    */
    const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &DynamicObject::GetLaneProbabilities() const
    {
        return lane_probs;
    }

    /**
     * \brief Set Lane Probabilities
     * \param[in] lane_prob
     */
    void DynamicObject::SetLaneProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_prob)
    {
        this->lane_probs = lane_prob;
    }

    /**
     * \brief Get Lane Change Probabilities
     * \return lane_change_probs
     */
    const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT>& DynamicObject::GetLaneChangeProbabilities() const
    {
        return lane_change_probs;
    }

    /**
     * \brief Set Lane Change Probabilities
     * \param[in] lane_change_prob
     */
    void DynamicObject::SetLaneChangeProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_change_prob)
    {
        this->lane_change_probs = lane_change_prob;
    }

     /**
     * \brief Get Path Probabilities
     * \return path_probs
     */
    const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT>& DynamicObject::GetPathProbabilities() const
    {
        return path_probs;
    }

    /**
     * \brief Set Path Probabilities
     * \param[in] path_probs
     */
    void DynamicObject::SetPathProbabilities(const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> &path_prob)
    {
        this->path_probs = path_prob;
    }

    /**
     * \brief Calculate the rear center position of the object
     * \return result
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 296}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    GL2D_point_f32_S DynamicObject::ComputeRearCenterPosition() const
    {
        GL2D_point_f32_S result;
        const f32 obj_x_m = static_cast<f32>(raw_info->box.pos_with_covar_matrix.x_cm) * MTLI_CM_TO_M_F32;
        const f32 obj_y_m = static_cast<f32>(raw_info->box.pos_with_covar_matrix.y_cm) * MTLI_CM_TO_M_F32;
        const f32 obj_len_m = static_cast<f32>(raw_info->box.length_cm) * MTLI_CM_TO_M_F32;
        const f32 obj_wid_m = static_cast<f32>(raw_info->box.width_cm) * MTLI_CM_TO_M_F32;
        const f32 obj_orient_rad = static_cast<f32>(raw_info->box.orientation_mrad) * MTLI_MRAD_TO_RAD_F32;
        switch (raw_info->box.reference_point_type)
        {
        case CASP_RPT_FRONT_LEFT_CORNER:
            result.x = (obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * obj_len_m))
                + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = (obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * obj_len_m))
                - (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_FRONT_RIGHT_CORNER:
            result.x = (obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * obj_len_m))
                + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = (obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * obj_len_m))
                + (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_REAR_LEFT_CORNER:
            result.x = obj_x_m + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = obj_y_m - (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_REAR_RIGHT_CORNER:
            result.x = obj_x_m + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = obj_y_m + (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_CENTER_OF_FRONT_EDGE:
            result.x = obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * obj_len_m);
            result.y = obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * obj_len_m);
            break;
        case CASP_RPT_CENTER_OF_LEFT_EDGE:
            result.x = (obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * (obj_len_m / 2.0F)))
                + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = (obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * (obj_len_m / 2.0F)))
                - (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_CENTER_OF_RIGHT_EDGE:
            result.x = (obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * (obj_len_m / 2.0F)))
                + (MTLI_SinF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            result.y = (obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * (obj_len_m / 2.0F)))
                + (MTLI_CosF32Rad(obj_orient_rad) * (obj_wid_m / 2.0F));
            break;
        case CASP_RPT_BOX_CENTER:
            result.x = obj_x_m - (MTLI_CosF32Rad(obj_orient_rad) * (obj_len_m / 2.0F));
            result.y = obj_y_m - (MTLI_SinF32Rad(obj_orient_rad) * (obj_len_m / 2.0F));
            break;
        case CASP_RPT_CENTER_OF_REAR_EDGE:
            result.x = obj_x_m;
            result.y = obj_y_m;
            break;
            
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save off
#endif
        default:
            /* COVERAGE */
            /*<< It is not expected to get here >>*/
            XOBEN_ERRT(FALSE, ERRT_HIGH);
            result.x = obj_x_m;
            result.y = obj_y_m;
            break;
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save on
#endif
        }

        return result;
    }

    /**
     * \brief Calculate left edge, right edge and rear center point of the object
     */
    void DynamicObject::PopulateBasicEnrichmentInfo()
    {
        rear_center_pos_m = ComputeRearCenterPosition();
        y_left_edge_m = rear_center_pos_m.y + ((static_cast<f32>(raw_info->box.width_cm) * MTLI_CM_TO_M_F32) / 2.0F);
        y_rght_edge_m = rear_center_pos_m.y  - ((static_cast<f32>(raw_info->box.width_cm) * MTLI_CM_TO_M_F32) / 2.0F);

        this->enrichment_info->rear_center_point.x_cm = MTLI_ConvFloorF32ToSi16(rear_center_pos_m.x * MTLI_M_TO_CM_F32);
        this->enrichment_info->rear_center_point.y_cm = MTLI_ConvFloorF32ToSi16(rear_center_pos_m.y * MTLI_M_TO_CM_F32);
    }

    /**
     * \brief Set Raw Information of object
     * \param[in] raw_info
     * \param[in] enrichment_info
     */
    void DynamicObject::SetRawInfo( const CASP_dynamic_object_S &raw_infos,
                     CASP_dyn_obj_enrichment_S &enrichment_infos
                   )
    {
        this->raw_info = &raw_infos;
        this->enrichment_info = &enrichment_infos;
        this->enrichment_info->id = raw_infos.track.id;
        PopulateBasicEnrichmentInfo();
    }

     /**
     * \brief Calculates distance to ego lane - max of the 2 distances from lane boundary
     * to the far edge of the object, needed for ACC
     *
     * \param[in] road
     * \param[in] lane_bound_pos_m
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 302}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::ComputeDistanceToEgoLane(const RoadModel &road,
                                  const LaneBoundaryPositions &lane_bound_pos_m)
    {
        if ((TRUE == road.IsLeftBoundDetected()) && (TRUE == road.IsRightBoundDetected()))
        {
            const f32 dist_to_left_m = y_rght_edge_m - lane_bound_pos_m.y_left_m;
            const f32 dist_to_rght_m = lane_bound_pos_m.y_rght_m - y_left_edge_m;
            const f32 distance_to_ego_lane_m = MTLI_MaxF32(dist_to_left_m, dist_to_rght_m);
            enrichment_info->distance_to_ego_lane_cm = MTLI_ConvFloorF32ToSi16(distance_to_ego_lane_m
                * MTLI_M_TO_CM_F32);
        }
        else
        {
            enrichment_info->distance_to_ego_lane_cm = SI16_MAX;
        }
    }

    /**
     * \brief Calculates distance between ego lane boundary and the closer edge of the object
     * for both boundaries. Removed the saturation.
     * Negative values mean that the closest edge has crossed the lane.
     * \param[in] road
     * \param[in] lane_bound_pos_m
     * \param[in] cfg
     */
    void DynamicObject::ComputeDistancesToEgoLaneBoundaries(
        const RoadModel &road,
        const LaneBoundaryPositions &lane_bound_pos_m,
        const OBEN_cfg_S &cfg)
    {
        if ((TRUE == road.IsLeftBoundDetected()) && (TRUE == road.IsRightBoundDetected()))
        {
            const f32 dist_to_left_m = (lane_bound_pos_m.y_left_m - y_left_edge_m);
            const f32 dist_to_rght_m = (y_rght_edge_m - lane_bound_pos_m.y_rght_m);
            enrichment_info->dist_to_ego_lane_left_line_cm = MTLI_ConvFloorF32ToSi16(dist_to_left_m * MTLI_M_TO_CM_F32);
            enrichment_info->dist_to_ego_lane_right_line_cm = MTLI_ConvFloorF32ToSi16(dist_to_rght_m * MTLI_M_TO_CM_F32);

            dist_to_left_bound_m = lane_bound_pos_m.y_left_m - this->Y();
            dist_to_right_bound_m = this->Y() - lane_bound_pos_m.y_rght_m;
        }
        else if (TRUE == road.IsLeftBoundDetected())
        {
            const f32 dist_to_left_m = MTLI_MaxF32(lane_bound_pos_m.y_left_m - y_left_edge_m, 0.0F);
            enrichment_info->dist_to_ego_lane_left_line_cm = MTLI_ConvFloorF32ToSi16(dist_to_left_m * MTLI_M_TO_CM_F32);
            enrichment_info->dist_to_ego_lane_right_line_cm = cfg.default_dist_to_ego_edge_cm;

            dist_to_left_bound_m = lane_bound_pos_m.y_left_m - this->Y();
            dist_to_right_bound_m = F32_MAX;
        }
        else if (TRUE == road.IsRightBoundDetected())
        {
            const f32 dist_to_rght_m = MTLI_MaxF32(y_rght_edge_m - lane_bound_pos_m.y_rght_m, 0.0F);
            enrichment_info->dist_to_ego_lane_left_line_cm = cfg.default_dist_to_ego_edge_cm;
            enrichment_info->dist_to_ego_lane_right_line_cm = MTLI_ConvFloorF32ToSi16(dist_to_rght_m * MTLI_M_TO_CM_F32);

            dist_to_left_bound_m = F32_MAX;
            dist_to_right_bound_m = this->Y() - lane_bound_pos_m.y_rght_m;
        }
        else
        {
            enrichment_info->dist_to_ego_lane_left_line_cm = SI16_MAX;
            enrichment_info->dist_to_ego_lane_right_line_cm = SI16_MAX;

            dist_to_left_bound_m = F32_MAX;
            dist_to_right_bound_m = F32_MAX;
        }
    }

    /**
     * \brief Initialize the Lane Probability Maps.
     *
     * \param[in] config
     */
    void DynamicObject::InitLaneProbabilityMaps()
    {
        const f32 init_prob = 1.0F / static_cast<f32>(RoadConverter::OBEN_LANE_IDX_COUNT);
        this->lane_probs.clear();
        this->lane_change_probs.clear();
        for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
        {
            (void)this->lane_probs.push_back(init_prob);
            (void)this->lane_change_probs.push_back(init_prob);
        }
        (void)this->lane_probs.push_back(0.0F);
        (void)this->lane_change_probs.push_back(0.0F);
    }

    /**
     * \brief Initialize the Path Probability Maps.
     *
     * \param[in] config
     */
    void DynamicObject::InitPathProbabilityMaps()
    {
        const f32 init_prob = 1.0F / static_cast<f32>(RoadConverter::OBEN_PATH_IDX_COUNT);
        for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
        {
            (void)this->path_probs.push_back(init_prob);
        }
        (void)this->path_probs.push_back(0.0F);
    }

    /**
     * \brief Store tracked information for object.
     *
     * \param[in] tracked
     */
    void DynamicObject::CopyTrackedInfo(const DynamicObject &tracked)
    {
        this->SetLaneAssignment(tracked.GetLaneAssignment());
        this->SetPathAssignment(tracked.GetPathAssignment());
        this->SetLaneProbabilities(tracked.GetLaneProbabilities());
        this->SetPathProbabilities(tracked.GetPathProbabilities());
        this->is_oncoming = tracked.is_oncoming;
        this->is_oncoming_lat = tracked.is_oncoming_lat;

        this->m_prev_in_driving_tube = tracked.m_prev_in_driving_tube;
        this->SetStationaryObjOnRightBound(tracked.GetStationaryObjOnRightBound());
        this->SetStationaryObjOnLeftBound(tracked.GetStationaryObjOnLeftBound());
        this->SetHostLaneBoundFlag(tracked.GetHostLaneBoundFlag());
        this->SetHostLaneBoundCounter(tracked.GetHostLaneBoundCounter());
        this->SetVlnFlag(tracked.GetVlnFlag());

        /* Only for non pedestrian classes */
        if (CASP_C_PEDESTRIAN != this->GetClass())
        {
            this->SetLaneChangeProbabilities(tracked.GetLaneChangeProbabilities());
            this->SetLaneChangeDestination(tracked.GetLaneChangeDestination());
            this->SetLaneChangeDestSuppression(tracked.GetLaneChangeDestSuppression());
            this->SetLaneChangeInfo(tracked.GetLaneChangeInfo());
            this->SetEnableLcSpeedCycles(tracked.GetEnableLcSpeedCycles());
            this->SetHoldLcSpeedCycles(tracked.GetHoldLcSpeedCycles());
            this->SetDisableLcSpeedCycles(tracked.GetDisableLcSpeedCycles());
            this->SetPossibleCutInLeft(tracked.GetPossibleCutInLeft());
            this->SetPossibleCutInRight(tracked.GetPossibleCutInRight());
            this->SetShiftedLCThreshold(tracked.GetShiftedLCThreshold());
            this->SetPrevIntentionSpeedTowardsLane(tracked.GetPrevIntentionSpeedTowardsLane());
            this->SetPrevChangeSpeedTowardsLane(tracked.GetPrevChangeSpeedTowardsLane());
            this->SetPathCutin(tracked.GetPathCutin());
            this->SetClosePathTrgtCutOutFlag(tracked.GetClosePathTrgtCutOutFlag());
            this->SetCIPVCounter(tracked.GetCIPVCounter());
        }
    }

    /**
     * \brief Initialize the object.
     *
     * \param[in] raw_info
     * \param[in] enrichment_info
     * \param[in] config
     */
    void DynamicObject::Init(
        const CASP_dynamic_object_S &raw_infos,
        CASP_dyn_obj_enrichment_S &enrichment_infos)
    {
        SetRawInfo(raw_infos, enrichment_infos);

        InitLaneProbabilityMaps();
        InitPathProbabilityMaps();

        SetLaneAssignment(OBEN_LA_INVALID);
        SetPathAssignment(OBEN_PA_INVALID);
        SetLaneChangeDestination(OBEN_LA_INVALID);
        SetLaneChangeDestSuppression(FALSE);
        SetPathCutin(FALSE);
        SetVlnFlag(FALSE);
        SetClosePathTrgtCutOutFlag(FALSE);
        SetMELaneAssigned(FALSE);
        SetCIPVCounter(0U);   
    }

    /**
     * \brief Calculate the distances to ego lane boundaries.
     *
     * \param[in] road
     * \param[in] cfg
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 302}
     * \req{30180_SWReqSpec_ADSP_Rating, 303}
     * \req{30180_SWReqSpec_ADSP_Rating, 304}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::ComputeEgoLaneDistances(const RoadModel &road, const OBEN_cfg_S &cfg, 
                                 const MTLI_cubic_polynomial_f32_S& ego_path_polynomial)
    {
        MTLI_cubic_polynomial_f32_S left_boundary;
        MTLI_cubic_polynomial_f32_S right_boundary;
        LaneBoundaryPositions lane_bound_pos_m;

        road.GetLaneBoundaries(OBEN_LA_EGO, *this, left_boundary, right_boundary, FALSE, ego_path_polynomial);
        lane_bound_pos_m.y_left_m = EvaluatePoly(this->X(), &left_boundary);
        lane_bound_pos_m.y_rght_m = EvaluatePoly(this->X(), &right_boundary);

        ComputeDistanceToEgoLane(road, lane_bound_pos_m);
        ComputeDistancesToEgoLaneBoundaries(road, lane_bound_pos_m, cfg);
    }

    /**
     * \brief Determine if object is driving in the opposite direction.
     *
     * \param[in] oncoming_vel_lower_limit_cmps
     * \param[in] oncoming_vel_upper_limit_cmps
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 299}
     * \req{30180_SWReqSpec_ADSP_Rating, 300}
     * \req{30180_SWReqSpec_ADSP_Rating, 301}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::DetermineOncomingStatus(const si16 oncoming_vel_lower_limit_cmps,
                                 const si16 oncoming_vel_upper_limit_cmps)
    {

        /* is object velocity below the lower limit? */
        if(raw_info->vel_with_covar_matrix.abs_x_cmps < oncoming_vel_lower_limit_cmps)
        {
            this->is_oncoming = TRUE;
            this->is_oncoming_lat = TRUE;
        }
        /* is object velocity above upper limit? */
        else if (raw_info->vel_with_covar_matrix.abs_x_cmps >= oncoming_vel_upper_limit_cmps)
        {
            this->is_oncoming = FALSE;
            this->is_oncoming_lat = FALSE;
        }
        else
        {
            /* keep is_oncoming and is_oncoming_lat flag as in the cycle before */
        }

        this->enrichment_info->is_oncoming = this->is_oncoming;
        this->enrichment_info->is_oncoming_lateral = this->is_oncoming_lat;
    }

    void DynamicObject::setIsOncomingFlag(const bool_T& is_oncoming_flag)
    {
        this->is_oncoming = is_oncoming_flag;
        this->enrichment_info->is_oncoming = this->is_oncoming;
    }

    bool_T DynamicObject::IsOnTheRear() const
    {
        return (this->X() < 0.0F); /* Should do this check only for NOP (ALCD logic),Need to add FI, in Normal ACC, this function should always return false */
    }

    /**
     * \brief Calculate time to collision.
     * \param[in] var_cfg
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 297}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::CalculateTTC(const CASP_variant_cfg_S &var_cfg)
    {
        const f32 epsilon = 0.001F;
        const f32 dist_m = static_cast<f32>(raw_info->box.pos_with_covar_matrix.x_cm) * MTLI_CM_TO_M_F32;
        const f32 rel_vel_mps = static_cast<f32>(raw_info->vel_with_covar_matrix.rel_x_cmps) * MTLI_CM_TO_M_F32;
        f32 ttc_s = F32_MAX;

        /* check that ttc can be calculated and avoid division by zero */
        if ((rel_vel_mps < -epsilon)
             && (dist_m > epsilon))
        {
            const f32 dist_cam_to_rear_axis_m =
                static_cast<f32>(var_cfg.veh_dimensions.dist_cam_to_rear_axis_cm) * MTLI_CM_TO_M_F32;
            const f32 dist_cam_to_front_bumper_m =
                static_cast<f32>(var_cfg.veh_dimensions.dist_cam_to_front_bumper_cm) * MTLI_CM_TO_M_F32;
            const f32 dist_rear_axis_to_front_bump_m = dist_cam_to_rear_axis_m + dist_cam_to_front_bumper_m;
            const f32 distance_to_bumper_m = MTLI_MaxF32(X() - dist_rear_axis_to_front_bump_m, 0.0F);
            ttc_s = (-1.0F * distance_to_bumper_m) / rel_vel_mps;
        }
        else
        {
            /* ttc can not be calculated, keep F32_MAX */
        }

        this->enrichment_info->time_to_collision_s = ttc_s;
    }

    /**
     * \brief Get time to collision.
     */
    f32 DynamicObject::GetTTC() const
    {
        return this->enrichment_info->time_to_collision_s;
    }

    /**
     * \brief Checks whether the objects are inside of ROI
     * \param[in] cfg
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 517}
     *
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::CheckROI(const OBEN_cfg_S& cfg)
    {
        const f32 roi_x_min_m = 0.0F;
        if(!isTrue(cfg.enable_roi_check))
        {
            const f32 x_pos_m = rear_center_pos_m.x;
            this->enrichment_info->is_inside_roi = x_pos_m >= roi_x_min_m;
        }
        else
        {
            const f32 x_pos_m = rear_center_pos_m.x;
            const f32 y_pos_m = rear_center_pos_m.y;
            const f32 roi_y_m = Interpolate(roi_x_min_m, cfg.roi_y_near_m,
                                            cfg.roi_x_max_m, cfg.roi_y_far_m,
                                            x_pos_m);
            this->enrichment_info->is_inside_roi = (x_pos_m >= roi_x_min_m) && (x_pos_m <= cfg.roi_x_max_m)
                                                   && (y_pos_m >= -roi_y_m) && (y_pos_m <= roi_y_m);
        }
    }

    /**
     * \brief Compute the absolute vector speed while the target longitudnal speed is higher than a low
     * speed(absolute) threshold. If it is lower, the longitudnal speed will be returned as the total absolute speed
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 628}
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::ComputeAbsoluteVectorSpeed(const u8 v_x_tgt_thr_for_abs_spd_cmps)
    {
       if (static_cast<si16>(v_x_tgt_thr_for_abs_spd_cmps) < MTLI_AbsSatSi16(raw_info->vel_with_covar_matrix.abs_x_cmps))
       {
           const bool_T is_true = VectorTargetSpeed(raw_info->vel_with_covar_matrix.abs_x_cmps,
                                                  raw_info->vel_with_covar_matrix.abs_y_cmps,
                                                  this->enrichment_info->abs_speed_cmps);
           XOBEN_ERRT(is_true, ERRT_HIGH);
       }
       else
       {
           this->enrichment_info->abs_speed_cmps = raw_info->vel_with_covar_matrix.abs_x_cmps;
       }
    }

    /**
     * \brief Compute the relative vector speed by substracting the host longitudnal velocity from the targets computed
     * absolute speed
     *
     * \requirements
     * \req{30180_SWReqSpec_ADSP_Rating, 630}
     * \verification
     * \vrevw
     * \vunit
     */
    void DynamicObject::ComputeRelativeVectorSpeed(const f32 velocity_long_mps)
    {
        si16 rel_speed_cmps;
        si16 velocity_long_cmps;
        velocity_long_cmps = MTLI_ConvRoundF32ToSi16(velocity_long_mps *  MTLI_M_TO_CM_F32);
        rel_speed_cmps = this->enrichment_info->abs_speed_cmps - velocity_long_cmps;
        this->enrichment_info->rel_speed_cmps = rel_speed_cmps;
    }

    /**
     * \brief Get x-position of rear center.
     *
     * \return x
     */
    f32 DynamicObject::X() const
    {
        return rear_center_pos_m.x;
    }

    /**
     * \brief Get y-position of rear center.
     *
     * \return y
     */
    f32 DynamicObject::Y() const
    {
        return rear_center_pos_m.y;
    }

    /**
     * \brief Get y-position of left edge.
     *
     * \return y_left_edge_m
     */
    f32 DynamicObject::YLeftEdge() const
    {
        return y_left_edge_m;
    }

    /**
     * \brief Get y-position of right edge.
     *
     * \return y_rght_edge_m
     */
    f32 DynamicObject::YRightEdge() const
    {
        return y_rght_edge_m;
    }

    /**
     * \brief Get absolute velocity in x-direction.
     *
     * \return abs_x_mps
     */
    f32 DynamicObject::XAbsSpeed() const
    {
        return static_cast<f32>(raw_info->vel_with_covar_matrix.abs_x_cmps) * MTLI_CM_TO_M_F32;
    }

    /**
     * \brief Get absolute velocity in y-direction.
     *
     * \return abs_y_mps
     */
    f32 DynamicObject::YAbsSpeed() const
    {
        return static_cast<f32>(raw_info->vel_with_covar_matrix.abs_y_cmps) * MTLI_CM_TO_M_F32;
    }

    /**
     * \brief Get relative velocity in y-direction.
     *
     * \return rel_y_mps
     */
    f32 DynamicObject::YRelSpdMps() const
    {
        return static_cast<f32>(raw_info->vel_with_covar_matrix.rel_y_cmps) * MTLI_CM_TO_M_F32;
    }

    /**
     * \brief Get object angle to the path, referenced to front center point if target is not truck, and referenced to rear center point if object is a truck.
     *
     * \return angle to path in deg
     */
    f32 DynamicObject::getObjAngleToPathDeg() const
    {
        return static_cast<f32>(this->enrichment_info->angle_orientation_ego_path_ddeg) * 0.1F;
    }

    /**
     * \brief Get orientation of the object.
     *
     * \return orientation_mrad
     */
    f32 DynamicObject::OrientationMrad() const
    {
        return static_cast<f32>(raw_info->box.orientation_mrad);
    }

    /**
     * \brief Get orientation uncertainity of the object.
     *
     * \return orientation_uncer
     */
    u16 DynamicObject::OrientationUncer() const
    {
        return raw_info->box.orientation_uncer;
    }

    /**
     * \brief Get track ID.
     *
     * \return id
     */
    u8 DynamicObject::Id() const
    {
        return raw_info->track.id;
    }

    /**
     * \brief Get Associated ME ID.
     *
     * \return id
     */
    u16 DynamicObject::MeIndex() const
    {
        return raw_info->extended_data_index[0U];
    }

    /**
     * \brief Set the Associated ME ID.
     * \param[in] pointer to the mobileye object list, me_obj_info_list
     * \return id
     */
    void DynamicObject::SetMeId(const CASP_me4_ext_object_info_list_S &me_obj_info_list)
    {
        if (    (0U != me_obj_info_list.element_count)
             && (raw_info->extended_data_index[0U] < me_obj_info_list.element_count))
        {
            this->m_me_object_id =  me_obj_info_list.object_infos[raw_info->extended_data_index[0U]].object_id;
        }
        else if(U16_MAX != raw_info->extended_data_index[0U])
        {
           XOBEN_ERRT(FALSE, ERRT_HIGH);
        }
        else
        {
            /* COVERAGE */
        }
    }

    /**
     * \brief Get the Associated ME ID.
     *
     * \return id
     */
    u8 DynamicObject::MeId() const
    {
       return this->m_me_object_id;
    }

    /**
     * \brief Get cipv flag info.
     *
     * \return me_cipv
     */
    bool_T DynamicObject::GetMeCipvInfo() const
    {
        return me_cipv;
    }

    /**
     * \brief Set cipv flag info and cipv id.
     */
    void DynamicObject::SetMeCipvInfo(const u8 cipv_id, CASP_dyn_obj_enrichment_list_S& enrich_list)
    {
        if (cipv_id != 0U)
        {
            this->me_cipv = (cipv_id == this->m_me_object_id);
        }
        else
        {
            this->me_cipv = FALSE;
        }

        if((this->me_cipv == TRUE) && (enrich_list.cipv_id == U8_MAX))
        {
            enrich_list.cipv_id = this->Id();
        } 
    }

    /**
     * \brief Get info of right blinker.
     *
     * \return blinker_right
     */
    bool_T DynamicObject::GetRightBlinkerInfo() const
    {
        return blinker_right;
    }

    /**
     * \brief Get info of left blinker.
     *
     * \return blinker_left
     */
    bool_T DynamicObject::GetLeftBlinkerInfo() const
    {
        return blinker_left;
    }

    /**
     * \brief Set blinker info.
     * \param [in] pointer to the mobileye object list, me_obj_info_list
     */
    void DynamicObject::SetBlinkerInfo(const CASP_me4_ext_object_info_list_S &me_obj_info_list)
    {
        const u16 me_index = this->MeIndex();
        if (  (0U != me_obj_info_list.element_count)
            &&(me_index < me_obj_info_list.element_count))
        {
            this->blinker_left  = me_obj_info_list.object_infos[me_index].turn_indicator_left;
            this->blinker_right = me_obj_info_list.object_infos[me_index].turn_indicator_right;
        }
        else if (U16_MAX != me_index)
        {
            XOBEN_ERRT(FALSE, ERRT_HIGH);
        }
        else
        {
            /* COVERAGE */
        }
    }

    /**
     * \brief Set blinker info.
     * \param [in] pointer to the mobileye object list, me_obj_info_list
     */
    void DynamicObject::SetMELaneAssignment(const CASP_me4_ext_object_info_list_S &me_obj_info_list)
    {
        const u16 me_index = this->MeIndex();
        if (  (0U != me_obj_info_list.element_count)
            &&(me_index < me_obj_info_list.element_count))
        {
            this->m_me_lane_assign = me_obj_info_list.object_infos[me_index].lane_assignment;
        }
        else if (U16_MAX != me_index)
        {
            XOBEN_ERRT(FALSE, ERRT_HIGH);
        }
        else
        {
            /* COVERAGE */
        }
    }

    CASP_me4_lane_assignment_E DynamicObject::GetMELaneAssignment() const
    {
        return m_me_lane_assign;
    }

    /**
     * \brief Get lane probability.
     *
     * \param[in] lane_idx
     * \return lane_probs
     */
    f32 DynamicObject::GetLaneProbability(const LaneAssignment& lane_idx) const
    {
        return lane_probs[m_road_converter.NumIndex(lane_idx)];
    }

    /**
     * \brief Set lane probability.
     *
     * \param[in] lane_idx
     * \param[in] probability
     */
    void DynamicObject::SetLaneProbability(const LaneAssignment& lane_idx, const f32 probability)
    {
        lane_probs[m_road_converter.NumIndex(lane_idx)] = probability;
    }

    /**
     * \brief Get lane change probability.
     *
     * \param[in] lane_idx
     * \return lane_probs
     */
    f32 DynamicObject::GetLaneChangeProbability(const LaneAssignment &lane_idx) const
    {
        return lane_change_probs[m_road_converter.NumIndex(lane_idx)];
    }

    /**
     * \brief Set lane change probability.
     *
     * \param[in] lane_idx
     * \param[in] probability
     */
    void DynamicObject::SetLaneChangeProbability(const LaneAssignment &lane_idx, const f32 probability)
    {
        lane_change_probs[m_road_converter.NumIndex(lane_idx)] = probability;
    }

    /**
     * \brief Get path probability.
     *
     * \param[in] path_idx
     * \return path_probs
     */
    f32 DynamicObject::GetPathProbability(const PathAssignment &path_idx) const
    {
        return path_probs[m_road_converter.NumIndex(path_idx)];
    }

    /**
     * \brief Set path probability.
     *
     * \param[in] path_probability
     * \param[in] path_idx
     */
    void DynamicObject::SetPathProbability(const f32 path_probability, const PathAssignment &path_idx)
    {
        this->path_probs[m_road_converter.NumIndex(path_idx)] = path_probability;
    }

    /**
     * \brief Get lane assignment.
     *
     * \return lane_index
     */
    const LaneAssignment &DynamicObject::GetLaneAssignment() const
    {
        return lane_index;
    }

    /**
     * \brief Set lane assignment.
     *
     * \param[in] lane_index
     */
    void DynamicObject::SetLaneAssignment(const LaneAssignment &lane_idx)
    {
        this->lane_index = lane_idx;
        enrichment_info->lane_assignment = m_road_converter.LaneId(lane_idx);
    }

    /**
     * \brief Get path assignment.
     *
     * \return path_index
     */
    const PathAssignment &DynamicObject::GetPathAssignment() const
    {
        return path_index;
    }

    /**
     * \brief Get motion type.
     *
     * \return motion_type
     */
    CASP_motion_type_E DynamicObject::GetMotionType() const
    {
        return raw_info->motion_type;
    }

    /**
     * \brief Get Speed Towards lane
     * \return speed_towards_lane
     */
    f32 DynamicObject::GetChangeSpeedTowardsLane() const
    {
        return speed_towards_lane;
    }

    /**
     * \brief Set Speed towards lane.
     *
     * \param[in] speed_towards_lane_input
     */
    void DynamicObject::SetChangeSpeedTowardsLane(const f32 speed_towards_lane_input) 
    {
        speed_towards_lane = speed_towards_lane_input;
    }

    /**
     * \brief Set Shifted_lane change threshold.
     *
     * \param[in] val
     */
    void DynamicObject::SetShiftedLCThreshold(const bool_T val)
    {
        shifted_lc_threshold = val;
    }

    /**
     * \brief Get Shifted_lane change threshold.
     *
     * \return shifted_lc_threshold
     */
    bool_T DynamicObject::GetShiftedLCThreshold() const
    {
        return shifted_lc_threshold;
    }

    /**
     * \brief Indicates whether the target is inside driving tube in roundabouts or no
     *  Turning to LEFT:
     *      -> consider all targets that are left to the path
     *       -> consider only targets that are in dirving tube (EGO half width + 1 m) that are right to the path refrenced from target position to the path
     *       Turning to RIGHT:
     *       -> consider all targets that are Right to the path
     *       -> consider only targets that are in dirving tube (EGO half width + 1 m) that are left to the path refrenced from target position to the path
     * \return TRUE if target is inside our driving tube, else FALSE 
     */
    bool_T DynamicObject::isInCurvDrivingTube(const f32 obj_width_m, const f32 dist_to_ego_path_m, const f32 yaw_rate_degps, const u16 egoWidth_cm, 
                                              const f32 opp_steering_direction_offset_m, const f32 steering_direction_offset_m)
    {  
        bool_T isInDrivingTube = FALSE;

        if(yaw_rate_degps >= 0.0F)  /* Steering to LEFT*/
        {
           isInDrivingTube = ((dist_to_ego_path_m >= 0.0F)  
                                && (MTLI_AbsF32(dist_to_ego_path_m) <= ((((static_cast<f32>(egoWidth_cm)* MTLI_CM_TO_M_F32) + obj_width_m) * 0.5F ) + steering_direction_offset_m)))
                           ||(MTLI_AbsF32(dist_to_ego_path_m) <= ((static_cast<f32>(egoWidth_cm) * MTLI_CM_TO_M_F32 * 0.5F) + opp_steering_direction_offset_m));
        }
        else /* Steering to RIGHT*/
        {
           isInDrivingTube = ((dist_to_ego_path_m < 0.0F) 
                                && (MTLI_AbsF32(dist_to_ego_path_m) <= ((((static_cast<f32>(egoWidth_cm)* MTLI_CM_TO_M_F32) + obj_width_m) * 0.5F ) + steering_direction_offset_m)))
                           ||(MTLI_AbsF32(dist_to_ego_path_m) <= ((static_cast<f32>(egoWidth_cm) * MTLI_CM_TO_M_F32 * 0.5F) + opp_steering_direction_offset_m));
        }
        return isInDrivingTube;
    }
 
    /**
     * \brief Get classification.
     *
     * \return classification
     */
    CASP_classification_E DynamicObject::GetClass() const
    {
        return raw_info->classification_info.classification;
    }

    /**
     * \brief Set path assignment.
     *
     * \param[in] path_index
     */
    void DynamicObject::SetPathAssignment(const PathAssignment &path_idx)
    {
        this->path_index = path_idx;
        enrichment_info->ego_path_assignment = m_road_converter.LaneId(path_idx);
    }

    /**
     * \brief Set status of lane change.
     *
     * \param[in] destination_lane_index
     */
    void DynamicObject::SetLaneChangeStatus(const LaneAssignment &destination_lane_idx)
    {
        /* lane_index is the lane assignment of object*/
        if (destination_lane_idx == lane_index)
        {
            enrichment_info->status = CASP_LS_STATIC;
        }
        else if (destination_lane_idx == OBEN_LA_EGO)
        {
            enrichment_info->status = CASP_LS_CHANGING_TO_EGO;
        }
        else if (destination_lane_idx == OBEN_LA_LEFT)
        {
           enrichment_info->status = CASP_LS_CHANGING_TO_LEFT;
        }
        else if (destination_lane_idx == OBEN_LA_RGHT)
        {
            enrichment_info->status = CASP_LS_CHANGING_TO_RIGHT;
        }
        else if (destination_lane_idx == OBEN_LA_LEFT_LEFT)
        {
            enrichment_info->status = CASP_LS_CHANGING_TO_OUTS_LEFT;
        }
        else if (destination_lane_idx == OBEN_LA_RGHT_RGHT)
        {
            enrichment_info->status = CASP_LS_CHANGING_TO_OUTS_RIGHT;
        }
        else
        {
            enrichment_info->status = CASP_LS_UNKNOWN;
        }
    }

    /**
     * \brief Get the lane status
     *
     * \return Lane status
     */
    enum CASP_lane_status_E DynamicObject::GetLaneChangeStatus() const
    {
      return enrichment_info->status;
    }

    /**
     * \brief Set status of lane change intention.
     *
     * \param[in] destination_lane_index
     */
    void DynamicObject::SetLaneChangeIntentionStatus(const LaneAssignment &destination_lane_idx)
    {
        if (destination_lane_idx == lane_index)
        {
            enrichment_info->status = CASP_LS_STATIC;
        }
        else if (destination_lane_idx == OBEN_LA_EGO)
        {
            enrichment_info->status = CASP_LS_INTENDED_TO_EGO;
        }
        else if (destination_lane_idx == OBEN_LA_LEFT)
        {
           enrichment_info->status = CASP_LS_INTENDED_TO_LEFT;
        }
        else if (destination_lane_idx == OBEN_LA_RGHT)
        {
            enrichment_info->status = CASP_LS_INTENDED_TO_RIGHT;
        }
        else if (destination_lane_idx == OBEN_LA_LEFT_LEFT)
        {
            enrichment_info->status = CASP_LS_INTENDED_TO_OUTS_LEFT;
        }
        else if (destination_lane_idx == OBEN_LA_RGHT_RGHT)
        {
            enrichment_info->status = CASP_LS_INTENDED_TO_OUTS_RIGHT;
        }
        else
        {
            enrichment_info->status = CASP_LS_UNKNOWN;
        }
    }

    /**
     * \brief Set the destination of lane change maneuver
     * 
     * \param[in] destination_lane_idx
    */
    void DynamicObject::SetLaneChangeDestination(const LaneAssignment &destination_lane_idx){
        this->destination_lane_index = destination_lane_idx;
    }

    /**
     * \brief Get destination of lane change maneuver.
     *
     * \return destination_lane_index
     */
    const LaneAssignment &DynamicObject::GetLaneChangeDestination() const
    {
        return destination_lane_index;
    }

    /**
     * \brief Set value of lane change suppression flag during false cutout
     */
    void DynamicObject::SetLaneChangeDestSuppression(const bool_T &lane_change_dest_suppress)
    {
        this->lane_change_dest_suppression = lane_change_dest_suppress;
    }

    /**
     * \brief Get value of lane change suppression flag during false cutout
     *
     * \return lane_change_dest_suppression
     */
    const bool_T &DynamicObject::GetLaneChangeDestSuppression() const
    {
        return lane_change_dest_suppression;
    }

    /**
     * \brief Set value of is_me_lane_assigned flag
     */
    void DynamicObject::SetMELaneAssigned(const bool_T &oben_lane_assign_overwritten)
    {
        this->enrichment_info->is_me_lane_assigned = oben_lane_assign_overwritten;
    }

    /**
     * \brief Get value of is_me_lane_assigned flag
     *
     * \return is_me_lane_assigned
     */
    bool_T DynamicObject::GetMELaneAssigned() const
    {
        return this->enrichment_info->is_me_lane_assigned;
    }

    /**
     * \brief Set information if object is distant from ego lane.
     */
    void DynamicObject::SetDistantFromEgoLaneInfo(const bool_T distant)
    {
        this->distant_from_ego_lane = distant;
    }

    /**
     * \brief Get information if object is distant from ego lane.
     *
     * \return destination_lane_index
     */
    bool_T DynamicObject::GetDistantFromEgoLaneInfo() const
    {
        return this->distant_from_ego_lane;
    }

    /**
     * \brief Get information of absolute distance between object and left boundary.
     *
     * \return distance_m
     */
    f32 DynamicObject::GetAbsDistanceToLeftBound() const
    {
        return MTLI_AbsF32(dist_to_left_bound_m);
    }

    /**
     * \brief Increment a Counter if boosting ego path probability is triggered due to CIPV.
     *
     */
    void DynamicObject::SetCIPVCounter(const u8 count)
    {
        this->cipv_counter = count;     
    }

    /**
     * \brief Get information of CIPV counter (boosting ego path prob. is triggered due to CIPV).
     *
     * \return cipv_counter
     */
    u8 DynamicObject::GetCIPVCounter() const
    {
        return this->cipv_counter;
    }

    /**
     * \brief Get information of absolute distance between object and right boundary.
     *
     * \return distance_m
     */
    f32 DynamicObject::GetAbsDistanceToRightBound() const
    {
        return MTLI_AbsF32(dist_to_right_bound_m);
    }

    f32 DynamicObject::GetAbsDistanceToEgoLane() const
    {
        return MTLI_AbsF32(static_cast<f32>(enrichment_info->distance_to_ego_lane_cm) * MTLI_CM_TO_M_F32);
    }

    si16 DynamicObject::GetDistanceToEgoLane() const
    {
        return enrichment_info->distance_to_ego_lane_cm;
    }
    
    /**
     * \brief Get width of object.
     *enrichment_info->distance_to_ego_lane_cm
     * \return width_m
     */
    f32 DynamicObject::GetWidth() const
    {
        return static_cast<f32>(this->raw_info->box.width_cm) * MTLI_CM_TO_M_F32;
    }

    /**
     * \brief Get info about lane change.
     *
     * \return lane change info
     */
    bool_T DynamicObject::GetLaneChangeInfo() const
    {
        return lane_change_info;
    }

    /**
     * \brief Set info about lane change.
     */
    void DynamicObject::SetLaneChangeInfo(const bool_T lane_change_inf)
    {
        this->lane_change_info = lane_change_inf;
    }

    /**
     * \brief Get info about lane change enable speed cycles.
     *
     * \return enable_lc_speed_cycles
     */
    u32 DynamicObject::GetEnableLcSpeedCycles() const
    {
        return enable_lc_speed_cycles;
    }

    /**
     * \brief Get info about object's speed towards lane in changing lane status.
     *
     * \return prev_change_speed_towards_lane
     */
    f32 DynamicObject::GetPrevChangeSpeedTowardsLane() const
    {
        return this->prev_change_speed_towards_lane;
    }

    /**
     * \brief Set info about object's speed towards lane.
     *
     * \return void
     */
    void DynamicObject::SetPrevChangeSpeedTowardsLane(const f32 curr_speed_towards_lane)
    {
        this->prev_change_speed_towards_lane = curr_speed_towards_lane;
    }

    /**
     * \brief Get info about object's speed towards lane in intention lane status.
     *
     * \return prev_intention_speed_towards_lane
     */
    f32 DynamicObject::GetPrevIntentionSpeedTowardsLane() const
    {
        return this->prev_intention_speed_towards_lane;
    }

    /**
     * \brief Set info about object's speed towards lane.
     *
     * \return void
     */
    void DynamicObject::SetPrevIntentionSpeedTowardsLane(const f32 curr_speed_towards_lane)
    {
        this->prev_intention_speed_towards_lane = curr_speed_towards_lane;
    }

    /**
     * \brief Set info about lane change enable speed cycles.
     */
    void DynamicObject::SetEnableLcSpeedCycles(const u32 cycles)
    {
        this->enable_lc_speed_cycles = cycles;
    }

    /**
     * \brief Get info about lane change hold speed cycles.
     *
     * \return hold_lc_speed_cycles
     */
    u32 DynamicObject::GetHoldLcSpeedCycles() const
    {
        return hold_lc_speed_cycles;
    }

    /**
     * \brief Set info about lane change hold speed cycles.
     *
     * \return void
     */
    void DynamicObject::SetHoldLcSpeedCycles(const u32 cycles)
    {
        this->hold_lc_speed_cycles = cycles;
    }

    /**
     * \brief Get info about lane change disable speed cycles.
     *
     * \return disable_lc_speed_cycles
     */
    u32 DynamicObject::GetDisableLcSpeedCycles() const
    {
        return disable_lc_speed_cycles;
    }

    /**
     * \brief Set info about lane change disable speed cycles.
     */
    void DynamicObject::SetDisableLcSpeedCycles(const u32 cycles)
    {
        this->disable_lc_speed_cycles = cycles;
    }

    /**
     * \brief Set info about distance to ego path.
     */
    void DynamicObject::SetDistanceToEgoPath(const f32 distance_m)
    {
        this->enrichment_info->distance_to_ego_path_cm =
                MTLI_ConvFloorF32ToSi16(distance_m * MTLI_M_TO_CM_F32);
    }

    /**
     * \brief Get info about distance to ego path.
     */
    f32 DynamicObject::GetDistanceToEgoPathCm() const
    {
        return static_cast<f32>(this->enrichment_info->distance_to_ego_path_cm);
    }

    CASP_reference_point_type_E DynamicObject::GetReferencePoint() const
    {
        return raw_info->box.reference_point_type;
    }

    /**
     * \brief Get Width of the target vehice in cms.
     *
     * \return width_cm
     */
    u16 DynamicObject::GetWidthCm() const
    {
        return raw_info->box.width_cm;
    }
    
    /**
     * \brief Get length of the target vehice in cms.
     *
     * \return length_cm
     */
    u16 DynamicObject::GetLength() const
    {
        return raw_info->box.length_cm;
    }
    
    /**
     * \brief Get x cordinate position of the target vehicle
     *
     * \return x_cm
     */
    si16 DynamicObject::GetX() const
    {
        return raw_info->box.pos_with_covar_matrix.x_cm;
    }
    
    /**
     * \brief Get x cordinate position of the target vehicle
     *
     * \return x_cm
     */
    si16 DynamicObject::GetY() const
    {
        return raw_info->box.pos_with_covar_matrix.y_cm;
    }

    f32 DynamicObject::GetY_m() const
    {
        return static_cast<f32>(raw_info->box.pos_with_covar_matrix.y_cm) * MTLI_CM_TO_M_F32;
    }
    
    /**
     * \brief Get absolute speed vector of the target vehicle
     *
     * \return abs_speed_cmps;
     */
    si16 DynamicObject::GetAbsSpeedCmps() const
    {
        return this->enrichment_info->abs_speed_cmps;
    }

    f32 DynamicObject::GetAbsSpeedMps() const
    {
        const f32 abs_speed_mps = static_cast<f32>(this->enrichment_info->abs_speed_cmps) * MTLI_CM_TO_M_F32;
        return abs_speed_mps;
    }
    
    /**
     * \brief Get the position and areal extent of an object
     *
     * \return box;
     */
    CASP_box_S DynamicObject::GetPositionBox() const
    {
        return this->raw_info->box;
    }

    /**
    * \brief Set the host on lane boundry counter 
    */
    void DynamicObject::SetHostLaneBoundCounter(const u32 counter)
    {
        this->host_lane_bound_counter = counter;
    }

    /**
     * \brief Get the host on lane boundary counter
     * \return host_lane_bound_counter;
     */
    u32 DynamicObject::GetHostLaneBoundCounter() const
    {
        return this->host_lane_bound_counter;
    }

    /**
    * \brief Set the host on lane boundry flag 
    */
    void DynamicObject::SetHostLaneBoundFlag(const bool_T flag)
    {
        this->is_host_lane_bound = flag;
    } 

     /**
     * \brief Get the host on lane boundary flag 
     * \return is_host_lane_bound;
     */
    bool_T DynamicObject::GetHostLaneBoundFlag() const
    {
        return this->is_host_lane_bound;
    }
    
    /**
    * \brief Set the parallel virtual lane created flag
    */
    void DynamicObject::SetVlnFlag(const bool_T vln_flag)
    {
        this->is_vln_created = vln_flag;
    }

    /**
     * \brief Get the parallel virtual lane created flag
     * \return is_vln_created;
     */
    bool_T DynamicObject::GetVlnFlag() const
    {
        return this->is_vln_created;
    }

    /*
    * \brief Set info if close path target object is detected to cutout
    */
    void DynamicObject::SetClosePathTrgtCutOutFlag(const bool_T cpt_cutout_flag)
    {
        this->is_close_path_trgt_cutout = cpt_cutout_flag;
    }

    /*
    * \brief Get info if close path target object is detected to cutout
    */
    bool_T DynamicObject::GetClosePathTrgtCutOutFlag() const
    {
        return this->is_close_path_trgt_cutout;
    }

    /**
     * \brief Get info if object is possibly cutting in to left
    */
    bool_T DynamicObject::GetPossibleCutInLeft() const
    {
        return possible_cutin_left;
    }

    /**
     * \brief Set info if object is possibly cutting in to left 
    */
    void DynamicObject::SetPossibleCutInLeft(const bool_T possible_cut_in_left)
    {
        this->possible_cutin_left = possible_cut_in_left;
    }

     /**
     * \brief Get info if object is possibly cutting in to right 
     *
     * \return possible_cutin_rght
     */
    bool_T DynamicObject::GetPossibleCutInRight() const
    {
        return possible_cutin_rght;
    }

    /**
     * \brief Set info if object is possibly cutting in to right 
    */
    void DynamicObject::SetPossibleCutInRight(const bool_T possible_cut_in_rght)
    {
        this->possible_cutin_rght = possible_cut_in_rght;
    }

    /**
    * \brief Set info if stationary object is on right lane boundary 
    */
    void DynamicObject::SetStationaryObjOnRightBound(const bool_T stationary_obj_on_right_boundary)
    {
        this->stationary_obj_on_right_bound = stationary_obj_on_right_boundary;
    }

    /**
     * \brief Get info if stationary object on right lane boundary 
     *
     * \return possible_cutin_truck_rght;
    */
    bool_T DynamicObject::GetStationaryObjOnRightBound() const
    {
        return stationary_obj_on_right_bound;
    }

    /**
    * \brief Set info if stationary object is on left lane boundary 
     */
    void DynamicObject::SetStationaryObjOnLeftBound(const bool_T stationary_obj_on_left_boundary)
    {
        this->stationary_obj_on_left_bound = stationary_obj_on_left_boundary;
    }

    /**
     * \brief Get info if stationary object on left lane boundary 
     *
     * \return possible_cutin_truck_rght;
    */
    bool_T DynamicObject::GetStationaryObjOnLeftBound() const
    {
        return stationary_obj_on_left_bound;
    }
    
    /**
     * \brief check the object is a valid stationary object to have a lane assignement
     *
     * \return valid_stationary_target
     */
    bool_T DynamicObject::IsValidStationaryObjectScene(const RoadModel &road, const f32& velocity_long_mps) const
    {
        bool_T valid_stationary_object = FALSE;
        const f32 stat_orientation_begin_mrad = -523.0F;
        const f32 stat_orientation_end_mrad = 523.0F;
        const si16 max_lat_dist_to_detect_lane_cm = 150;
        f32 max_object_dist_long_m = 95.0F;
        u8 idx = 0U;
        u8 idx_locked_on = 0U;
        const u8 lut_size = 5U;
        const f32 object_long_dist_m[lut_size]  = { 25.0F, 50.0F, 75.0F, 90.0F, 95.0F};    /* 25.0, 50.0, 75.0, 90.0, 95.0 meters */
        const f32 host_velocity_long_mps[lut_size] = {6.0F, 12.0F, 18.0F, 24.0F, 36.0F}; /* 22,   44,   65,   87,   130 kph approx*/
        for (idx = 0; idx < lut_size; idx++)
        {
            if (velocity_long_mps <= host_velocity_long_mps[idx])
            {
                max_object_dist_long_m = object_long_dist_m[idx];
                idx_locked_on = idx < (lut_size - 1U) ? (idx + 1U) : idx;
                break;
            }
        }
        if(   (!this->IsOnTheRear())
            &&(CASP_MT_STATIONARY == this->GetMotionType())
            &&(  (max_object_dist_long_m >= this->X())
              ||(  (OBEN_LA_INVALID != this->GetLaneAssignment())
                 &&(object_long_dist_m[idx_locked_on] >= this->X())
                )
             )
          )
        {
              if((TRUE == road.IsLeftBoundDetected()) && (TRUE == road.IsRightBoundVirtual()))
              {
                  if (  (this->enrichment_info->dist_to_ego_lane_left_line_cm <= max_lat_dist_to_detect_lane_cm)
                      &&(this->OrientationMrad() >= stat_orientation_begin_mrad)
                      &&(this->OrientationMrad() <= stat_orientation_end_mrad)
                      &&(this->OrientationUncer() != U16_MAX)
                     )
                  {
                      valid_stationary_object = TRUE;
                  }
              }
            else if ((TRUE == road.IsRightBoundDetected()) && (TRUE == road.IsLeftBoundVirtual()))
            {
                if (  (this->enrichment_info->dist_to_ego_lane_right_line_cm <= max_lat_dist_to_detect_lane_cm)
                    &&(this->OrientationMrad() >= stat_orientation_begin_mrad)
                    &&(this->OrientationMrad() <= stat_orientation_end_mrad)
                    &&(this->OrientationUncer() != U16_MAX)
                   )
                {
                    valid_stationary_object = TRUE;
                }
            }
            else
            {
                /* COVERAGE */
            }
        }
        return valid_stationary_object;
    }
    
    /**
     * \brief Get if the object was in the driving tube in previous cycle or not
     *
     * \return TRUE or FALSE;
     */
    bool_T DynamicObject::GetPrevInDrivingTube() const
    {
        return this->m_prev_in_driving_tube;
    }

    void DynamicObject::SetPathCutin(const bool_T flag)
    {
        this->m_path_cutin = flag;
    }

    bool_T DynamicObject::GetPathCutin() const
    {
        return this->m_path_cutin;
    }

    /**
     * \brief Set if the object was in the driving tube in previous cycle or not
     *
     * \return TRUE or FALSE;
     */
    void DynamicObject::SetPrevInDrivingTube(const bool_T result) 
    {
        this->m_prev_in_driving_tube = result;
    }
    
    /**
     * \brief Get the prediction age in ms
     *
     * \return prediction_age_ms;
     */
    u16 DynamicObject::GetPredictionAgeMs() const
    {
        return this->raw_info->track.prediction_age_ms;
    }
    
    /**
     * \brief Delete the enrichment info
     *
     */
    void DynamicObject::DeleteEnrichInfo()
    {
        this->enrichment_info = NULL;
    }
    
    /**
     * \brief computes the angle differences of object's orientation and speed vector angle with the ego predicted path
     * at the object position
     */
    void DynamicObject::ComputeAnglesToEgopath(const CASP_ego_path_gen_S &ego_path)
    {
        f32 path_slope_at_trgt_X;
        f32 path_angle_rad;
        f32 path_angle_diff_speedvector_ddeg;
        f32 path_angle_diff_orient_ddeg;
        f32 speed_vector_angle_rad;
        if(this->GetClass() != CASP_C_TRUCK)
        {
            const f32 objFrontX = this->X() + ((static_cast<f32>(this->GetLength()) * MTLI_CM_TO_M_F32) * MTLI_CosF32Rad(this->OrientationMrad() * MTLI_MRAD_TO_RAD_F32));
            (void)MTLI_EvalDerivPoly3rdDegF32(&path_slope_at_trgt_X,  &ego_path.polynom, objFrontX);
        }
        else
        {
            (void)MTLI_EvalDerivPoly3rdDegF32(&path_slope_at_trgt_X,  &ego_path.polynom, this->X());
        }
        
        path_angle_rad = MTLI_AtanF32Rad(path_slope_at_trgt_X);

        /* calculate the angle difference between the object's speed vector angle and ego path at object's position */

        speed_vector_angle_rad = MTLI_Atan2F32Rad(this->YAbsSpeed(), this->XAbsSpeed());
        path_angle_diff_speedvector_ddeg = MTLI_AbsSatDiffF32(path_angle_rad, speed_vector_angle_rad) * (1800.0F * MTLI_INV_PI_F32);

        /* If orientation is available, calculate the angle difference between the object orientation and ego path at object's position */

        if (this->OrientationUncer() != U16_MAX)
        {
            const f32 orientation_rad = static_cast<f32>(raw_info->box.orientation_mrad) * MTLI_MRAD_TO_RAD_F32;
            path_angle_diff_orient_ddeg = MTLI_AbsSatDiffF32(path_angle_rad, orientation_rad)* (1800.0F * MTLI_INV_PI_F32);
        }
        else
        {
            path_angle_diff_orient_ddeg = static_cast<f32>(SI16_MAX);
        }

        this->enrichment_info->angle_orientation_ego_path_ddeg = MTLI_ConvFloorF32ToSi16(path_angle_diff_orient_ddeg);
        this->enrichment_info->angle_speedvector_ego_path_ddeg = MTLI_ConvFloorF32ToSi16(path_angle_diff_speedvector_ddeg);
    }

    si16 DynamicObject::GetDistToLeftLaneBound() const
    {
        return this->enrichment_info->dist_to_ego_lane_left_line_cm;
    }
    si16 DynamicObject::GetDistToRightLaneBound() const
    {
        return this->enrichment_info->dist_to_ego_lane_right_line_cm;
    }

    /**
     * \brief computes the angle differences of object's orientation with the lane boundary polynomial
     * at the object position
     */
    si16 DynamicObject::ComputeAngletoLaneBoundary(const MTLI_cubic_polynomial_f32_S& lane_polynom, const bool_T& abs_angle_to_lane_flg) const
    {
        f32 lane_slope;
        f32 lane_slope_rad;
        f32 orientation_rad;
        si16 lane_angle_diff_orient_ddeg = 0;
        (void)MTLI_EvalDerivPoly3rdDegF32(&lane_slope,  &lane_polynom, this->X());
        lane_slope_rad  = MTLI_AtanF32Rad(lane_slope);
        orientation_rad = this->OrientationMrad() * MTLI_MRAD_TO_RAD_F32;
        
        if (FALSE == abs_angle_to_lane_flg)
        {
            /* sign is important to detect cutout or cutin object depending on the given lane boundary */
            lane_angle_diff_orient_ddeg = MTLI_ConvFloorF32ToSi16((orientation_rad - lane_slope_rad) * (1800.0F * MTLI_INV_PI_F32));
        }
        else
        {
            lane_angle_diff_orient_ddeg = MTLI_ConvFloorF32ToSi16(
                MTLI_AbsSatDiffF32(lane_slope_rad, orientation_rad) * (1800.0F * MTLI_INV_PI_F32));
        }
        
        return lane_angle_diff_orient_ddeg;
    }

     /**
     * \brief Calculate yaw rate induced by the road curvature.
     *
     * \return yaw rate induced by the road curvature.
     */
    static f32 CalculateRoadBaselineYawRate(const RoadModel &road, const f32 velocity_long_mps)
    {
        f32 yaw_rate_sum = 0.0F;
        f32 valid_count = 0.0F;
        f32 result_yaw_rate = 0.0F;

        /* Check Left Lane */
        if (road.IsLeftBoundDetected() == TRUE)
        {
            const f32 x_mid = (static_cast<f32>(road.GetLeftLaneBoundary().detect_start_m) + static_cast<f32>(road.GetLeftLaneBoundary().detect_end_m)) / 2.0F;
 
            /* Curvature k = 6ax + 2b */
            const f32 curvature = (6.0F * road.GetLeftLaneBoundary().polynomial.a * x_mid)
                            + (2.0F * road.GetLeftLaneBoundary().polynomial.b);

            const f32 yaw_rate = velocity_long_mps * curvature;

            yaw_rate_sum += yaw_rate;
            valid_count += 1.0F;
        }

        /* Check Right Lane */
        if (road.IsRightBoundDetected() == TRUE)
        {
            const f32 x_mid = (static_cast<f32>(road.GetRightLaneBoundary().detect_start_m) + static_cast<f32>(road.GetRightLaneBoundary().detect_end_m)) / 2.0F;
 
            const f32 curvature = (6.0F * road.GetRightLaneBoundary().polynomial.a * x_mid)
                            + (2.0F * road.GetRightLaneBoundary().polynomial.b);

            const f32 yaw_rate = velocity_long_mps * curvature;

            yaw_rate_sum += yaw_rate;
            valid_count += 1.0F;
        }

        if (valid_count > 0.0F)
        {
            const f32 RAD_TO_DEG = 180.0F / MTLI_PI_F32;
            result_yaw_rate = (yaw_rate_sum / valid_count) * RAD_TO_DEG;
        }

        return result_yaw_rate;
    }


    /**
    * \brief Get info if driving on the lane boundary.
    *
    * \return driving on lane bound info
    */
    bool_T DynamicObject::DrivingOnLaneBound(
        const RoadModel &road,
        const f32 &yaw_rate_degps,
        const f32 &velocity_long_mps,
        const enum CASP_ego_lane_status_E &elch_status,
        const f32 host_stable_yaw_rate_thresh_degps,
        const enum CASP_lane_change_direction_E &elch_direction)
    {
        const f32 distance_thrs_host_high = 0.8F;
        const f32 heading_thrs_rad = 0.087F;
        const f32 curve_detect_thrs_degps = 2.0F;
        const f32 local_yaw_rate_thrs = 1.5F;
        bool_T driving_on_lane_bound = FALSE;
        bool_T host_stable_yaw_rate_degps = FALSE;
        f32 distance_thrs_obj_high = 0.8F;
        f32 distance_thrs_low = 0.5F;
        f32 dist_thresh_low_hysteresis = 0.6F;

        /* Calculate what the yaw rate SHOULD be based on road curvature */
        const f32 road_baseline_yaw_degps = CalculateRoadBaselineYawRate(road, velocity_long_mps);

        /* Calculate the deviation */
        const f32 yaw_rate_deviation_degps = yaw_rate_degps - road_baseline_yaw_degps;

        /* Check stability based on DEVIATION */
        host_stable_yaw_rate_degps = MTLI_AbsF32(yaw_rate_deviation_degps) <= host_stable_yaw_rate_thresh_degps;

        const bool_T vision_sees_curve = (MTLI_AbsF32(road_baseline_yaw_degps) > curve_detect_thrs_degps);
        const bool_T car_is_turning = (MTLI_AbsF32(yaw_rate_degps) > local_yaw_rate_thrs);
        const bool_T direction_match = ((road_baseline_yaw_degps * yaw_rate_degps) > 0.0F);

        /* Check if there was a curved road and the host is following it */
        if (vision_sees_curve && car_is_turning && direction_match)
        {
            /* Distant objects on curves have high lateral noise. */
            const f32 obj_long_dist = this->X();

            distance_thrs_low = 0.3F;
            dist_thresh_low_hysteresis = 0.4F;

            if (obj_long_dist > 30.0F)
            {
                distance_thrs_obj_high = 0.3F;
            }
            else
            {
                distance_thrs_obj_high = 0.5F;
            }
        }

        if ((road.IsLeftBoundDetected() == TRUE) && (!this->IsOnTheRear()))
        {
            const f32 host_left_bound_offset = MTLI_AbsF32(road.GetLeftBoundOffset());
            const f32 object_left_bound_offset = this->GetAbsDistanceToLeftBound();

            /* Is the Host pointing parallel to the lane? */
            const f32 left_heading_angle_rad = MTLI_AbsF32(road.GetLeftLaneBoundary().polynomial.c);
            const bool_T is_parallel = (left_heading_angle_rad < heading_thrs_rad);

            if ((((host_left_bound_offset < distance_thrs_host_high)
                  && (((object_left_bound_offset < distance_thrs_obj_high) && (host_stable_yaw_rate_degps))
                      || (TRUE == road.IsLeftBoundVirtual())))
                 || ((host_left_bound_offset < distance_thrs_low) && (host_stable_yaw_rate_degps || is_parallel))
                 || ((host_left_bound_offset < (dist_thresh_low_hysteresis)) && (this->is_host_lane_bound)))
                && (((CASP_ELS_STATIC == elch_status) && (CASP_LCD_NO_CHANGE == elch_direction))
                    || (CASP_ELS_UNKNOWN == elch_status)))
            {
                driving_on_lane_bound = TRUE;
                this->host_lane_bound_counter++;
            }
            else
            {
                /* not driving on left lane bound */
            }
        }
        else
        {
            /* not driving on left lane bound */
        }

        if ((road.IsRightBoundDetected() == TRUE) && (!this->IsOnTheRear()))
        {
            const f32 host_right_bound_offset = MTLI_AbsF32(road.GetRightBoundOffset());
            const f32 object_right_bound_offset = this->GetAbsDistanceToRightBound();

            /* Is the Host pointing parallel to the lane? */
            const f32 right_heading_angle_rad = MTLI_AbsF32(road.GetRightLaneBoundary().polynomial.c);
            const bool_T is_parallel = (right_heading_angle_rad < heading_thrs_rad);

            if ((((host_right_bound_offset < distance_thrs_host_high)
                  && (((object_right_bound_offset < distance_thrs_obj_high) && (host_stable_yaw_rate_degps))
                      || (TRUE == road.IsRightBoundVirtual())))
                 || ((host_right_bound_offset < distance_thrs_low) && (host_stable_yaw_rate_degps || is_parallel))
                 || ((host_right_bound_offset < (dist_thresh_low_hysteresis)) && (this->is_host_lane_bound)))
                && (((CASP_ELS_STATIC == elch_status) && (CASP_LCD_NO_CHANGE == elch_direction))
                    || (CASP_ELS_UNKNOWN == elch_status)))
            {
                driving_on_lane_bound = TRUE;
                this->host_lane_bound_counter++;
            }
            else
            {
                /* not driving on right lane bound */
            }
        }
        else
        {
            /* not driving on right lane bound */
        }
        if((this->host_lane_bound_counter >= 4U) && (driving_on_lane_bound))
        {
            this->SetHostLaneBoundFlag(TRUE);
        }
        else
        {
            this->SetHostLaneBoundFlag(FALSE);
        }
        return driving_on_lane_bound;
    }

    /**
     * \brief computes the angle differences of object's orientation  with the ego lane boundaries
     * at the object position
     */
    si16 DynamicObject::ComputeAngletoLanes(const RoadModel &road) const
    {
        const f32 y_left_edge_m = this->YLeftEdge();
        const f32 y_right_edge_m = this->YRightEdge();
        const f32 y_left_lane_m = EvaluatePoly(this->X(), &road.GetLeftLanepoly(this->IsOnTheRear()));
        const f32 y_right_lane_m = EvaluatePoly(this->X(), &road.GetRightLanepoly(this->IsOnTheRear()));
        si16 lane_angle_orient_diff_ddeg = 0;

        if (   (road.IsRightBoundDetected())
            && ((y_right_lane_m - y_left_edge_m) < 0.0F)
            && (OBEN_LA_RGHT == this->GetLaneAssignment())
            && (road.GetRightCurveRadius() >= 150.0F)
            && (U16_MAX != this->OrientationUncer())
           )
        {
            lane_angle_orient_diff_ddeg = this->ComputeAngletoLaneBoundary(road.GetRightLanepoly(this->IsOnTheRear()), TRUE);
        }
        else if (   (road.IsLeftBoundDetected()) 
                 &&  ((y_right_edge_m - y_left_lane_m) < 0.0F)
                 && (OBEN_LA_LEFT == this->GetLaneAssignment())
                 && (road.GetLeftCurveRadius() >= 150.0F)
                 && (U16_MAX != this->OrientationUncer())
                )
        {
            lane_angle_orient_diff_ddeg =this->ComputeAngletoLaneBoundary(road.GetLeftLanepoly(this->IsOnTheRear()), TRUE);
        }
        else
        {
            /* COVERAGE */
        }
        return lane_angle_orient_diff_ddeg;
    }
#ifdef XOBEN_DBG_MODU_TEST_ENABLE

    DynamicObject::DynamicObject(CASP_dyn_obj_enrichment_S *enrichment_info_struct)
        : raw_info(NULL), enrichment_info(enrichment_info_struct), rear_center_pos_m(), lane_index(OBEN_LA_INVALID),
        destination_lane_index(OBEN_LA_INVALID), path_index(OBEN_PA_INVALID),lane_probs(),lane_change_probs(),
        path_probs(),y_left_edge_m(0.0F), y_rght_edge_m(0.0F), dist_to_left_bound_m(F32_MAX),
        dist_to_right_bound_m(F32_MAX), speed_towards_lane(0.0F), prev_change_speed_towards_lane(0.0F), prev_intention_speed_towards_lane(0.0F) ,enable_lc_speed_cycles(0U), disable_lc_speed_cycles(0U),
        m_me_object_id(0U), cipv_counter(0U), m_me_lane_assign(CASP_MLA_UNKNOWN),is_oncoming(FALSE),
        distant_from_ego_lane(FALSE), me_cipv(FALSE), blinker_left(FALSE),
        blinker_right(FALSE), lane_change_info(FALSE), shifted_lc_threshold(FALSE){}

    void DynamicObject::setObjAngleToPathDeg(si16 angle_to_path_deg)
    {
        this->enrichment_info->angle_orientation_ego_path_ddeg = angle_to_path_deg * 10;
    }
    void DynamicObject::setMeCipv(bool_T value)
    {
        this->me_cipv = value;
    }
    void DynamicObject::SetDistanceToLeftLaneBound(const f32 left_dist)
    {
        dist_to_left_bound_m = left_dist;
    }
    void DynamicObject::SetDistanceToRightLaneBound(const f32 rght_dist)
    {
        dist_to_right_bound_m = rght_dist;
    }
    void DynamicObject::SetDistanceToEgoLaneLeft(const si16 left_dist_cm)
    {
        this->enrichment_info->dist_to_ego_lane_left_line_cm = left_dist_cm;
    }
    void DynamicObject::SetDistanceToEgoLaneRight(const si16 rght_dist_cm)
    {
        this->enrichment_info->dist_to_ego_lane_right_line_cm = rght_dist_cm;
    }
    
#endif
}
