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
/** \file oben_stationary_object.cpp
 * \ingroup OBEN
 * \brief OBEN stationary object
 */

#include "dstdbool.h"
#include "dfloat.h"
#include "dstdint.h"
#include "tmp_pdf.h"
#include "oben_vector.hpp"
#include "oben_stationary_object.h"
#include "oben_unordered_map.hpp"


#include "errt.h"
#include "casp_lne.h"
#include "casp_ego.h"
#include "mtlisiconv.h"
#include "gl2dinle.h"


namespace OBEN
{
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)

INLINE static bool_T isTrue(const u8 val)
{
    return (0U != val);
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
                                   const f32& ego_path_sigma,
                                   const f32& in_path_thrs_m,
                                   const f32& dist_to_ego_path_m,
                                   const f32& ego_path_width_m)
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
 * \brief Stationary object Constructor.
 */
StationaryObject::StationaryObject():
    m_raw_ca_info(NULL), m_enrichment_ca_info(NULL), m_lane_probs(), m_path_probs(),
    m_lane_w_max_prob(OBEN_LA_INVALID, 0.0F), m_lane_w_secmax_prob(OBEN_LA_INVALID, 0.0F),
    m_path_w_max_prob(OBEN_PA_INVALID, 0.0F),m_path_w_secmax_prob(OBEN_PA_INVALID, 0.0F),
    m_lane_index(OBEN_LA_INVALID), m_path_index(OBEN_PA_INVALID), m_dist_to_ego_path_m(0.0F),
    m_distant_from_ego_lane(FALSE), m_lane_change_info(FALSE), m_y_left_edge_cm(0), m_y_right_edge_cm(0)
{

}
StationaryObject::~StationaryObject()
{}
/**
 * \brief Initialize the Lane Probability Maps.
 *
 * \param[in] config
 */
void StationaryObject::InitLaneProbabilityMaps()
{
    const f32 init_prob = 1.0F / static_cast<f32>(RoadConverter::OBEN_LANE_IDX_COUNT);
    this->m_lane_probs.clear();
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        (void)this->m_lane_probs.push_back(init_prob);
    }
    (void)this->m_lane_probs.push_back(0.0F);
}

/**
 * \brief Initialize the Path Probability Maps.
 *
 * \param[in] config
 */
void StationaryObject::InitPathProbabilityMaps()
{
    const f32 init_prob = 1.0F / static_cast<f32>(RoadConverter::OBEN_PATH_IDX_COUNT);
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        (void)this->m_path_probs.push_back(init_prob);
    }
    (void)this->m_path_probs.push_back(0.0F);
}

/**
 * \brief Set lane assignment.
 *
 * \param[in] lane_index
 */
void StationaryObject::SetLaneAssignment(const LaneAssignment &lane_idx)
{
    this->m_lane_index = lane_idx;
    m_enrichment_ca_info->lane_assignment = m_road_converter.LaneId(lane_idx);
}

/**
     * \brief Set path assignment.
     *
     * \param[in] path_index
     */
void StationaryObject::SetPathAssignment(const PathAssignment &path_idx)
{
    this->m_path_index = path_idx;
    m_enrichment_ca_info->ego_path_assignment = m_road_converter.LaneId(path_idx);
}


void StationaryObject::PopulateBasicEnrichmentInfo(const CASP_cnstr_area_object_S &raw_ca_info,
                                                   CASP_ca_obj_enrichment_S &enrichment_ca_info)
{
    si16 obj_width_cm = 0;
    const bool_T istrue = MTLI_CastU16ToSi16(&obj_width_cm, raw_ca_info.width_cm);
    XOBEN_ERRT(istrue, ERRT_HIGH);
    this->m_raw_ca_info = &raw_ca_info;
    this->m_enrichment_ca_info = &enrichment_ca_info;

    this->m_enrichment_ca_info->ca_pos.x_cm = raw_ca_info.x_cm;
    this->m_enrichment_ca_info->ca_pos.y_cm = raw_ca_info.y_cm;

    this->m_enrichment_ca_info->height_cm = raw_ca_info.height_cm;
    this->m_enrichment_ca_info->width_cm =raw_ca_info.width_cm;
    this->m_enrichment_ca_info->id = raw_ca_info.id;
    this->m_enrichment_ca_info->ca_obj_type = raw_ca_info.type;


    this->m_y_left_edge_cm = raw_ca_info.y_cm + (obj_width_cm / 2);
    this->m_y_right_edge_cm = raw_ca_info.y_cm - (obj_width_cm / 2);
}

u8 StationaryObject::Id() const
{
    return m_raw_ca_info->id;
}

/**
     * \brief Get lane probability.
     *
     * \param[in] lane_idx
     * \return lane_probs
     */
f32 StationaryObject::GetLaneProbability(const LaneAssignment& lane_idx) const
{
    return m_lane_probs[m_road_converter.NumIndex(lane_idx)];
}
/**
     * \brief Set lane probability.
     *
     * \param[in] lane_idx
     * \param[in] probability
     */
void StationaryObject::SetLaneProbability(const LaneAssignment& lane_idx, const f32 probability)
{
    m_lane_probs[m_road_converter.NumIndex(lane_idx)] = probability;
}

/**
     * \brief Get path probability.
     *
     * \param[in] path_idx
     * \return path_probs
     */
f32 StationaryObject::GetPathProbability(const PathAssignment &path_idx) const
{
    return m_path_probs[m_road_converter.NumIndex(path_idx)];
}
/**
     * \brief Set path probability.
     *
     * \param[in] path_probability
     * \param[in] path_idx
     */
void StationaryObject::SetPathProbability(const f32 path_probability, const PathAssignment &path_idx)
{
    this->m_path_probs[m_road_converter.NumIndex(path_idx)] = path_probability;
}
/**
     * \brief Set Lane Probabilities
     * \param[in] lane_prob
     */
void StationaryObject::SetLaneProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_prob)
{
    this->m_lane_probs = lane_prob;
}
/**
     * \brief Get Lane Probabilities
     * \return lane_probs
     */
const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT>& StationaryObject::GetLaneProbabilities() const
{
    return m_lane_probs;
}
/**
     * \brief Get Path Probabilities
     * \return path_probs
     */
const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT>& StationaryObject::GetPathProbabilities() const
{
    return m_path_probs;
}
/**
     * \brief Set Path Probabilities
     * \param[in] path_probs
     */
void StationaryObject::SetPathProbabilities(const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> &path_prob)
{
    this->m_path_probs = path_prob;
}
const LaneAssignment StationaryObject::GetLaneAssignment() const
{
    return this->m_lane_index;
}
const PathAssignment StationaryObject::GetPathAssignment() const
{
    return this->m_path_index;
}

void StationaryObject::CopyTrackedInfo(const StationaryObject &tracked)
{
    this->SetLaneAssignment(tracked.GetLaneAssignment());
    this->SetPathAssignment(tracked.GetPathAssignment());
    this->SetLaneProbabilities(tracked.GetLaneProbabilities());
    this->SetPathProbabilities(tracked.GetPathProbabilities());
}

void StationaryObject::Init(const CASP_cnstr_area_object_S &raw_ca_info,
                            CASP_ca_obj_enrichment_S &enrichment_ca_info)
{
    PopulateBasicEnrichmentInfo(raw_ca_info, enrichment_ca_info);
    InitLaneProbabilityMaps();
    InitPathProbabilityMaps();

    SetLaneAssignment(OBEN_LA_INVALID);
    SetPathAssignment(OBEN_PA_INVALID);
}

void StationaryObject::SetPathWithMaxProbability()
{
    std::pair<PathAssignment, f32> result(OBEN_PA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const f32 p_path_idx = this->GetPathProbability(RoadConverter::PATH_INDICES[i]);
        if (result.second < p_path_idx)
        {
            result.second = p_path_idx;
            result.first = RoadConverter::PATH_INDICES[i];
        }
    }
    this->m_path_w_max_prob.first = result.first;
    this->m_path_w_max_prob.second = result.second;
}


void StationaryObject::SetPathWithSecMaxProbability()
{
    std::pair<PathAssignment, f32> result(OBEN_PA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const f32 p_path = this->GetPathProbability(RoadConverter::PATH_INDICES[i]);
        if ((result.second < p_path) && (RoadConverter::PATH_INDICES[i] != this->m_path_w_max_prob.first))
        {
            result.second = p_path;
            result.first = RoadConverter::PATH_INDICES[i];
        }
    }
    this->m_path_w_secmax_prob.first = result.first;
    this->m_path_w_secmax_prob.second = result.second;
}

void StationaryObject::CalculateDistanceToEgoPath(const struct MTLI_cubic_polynomial_f32_S& ego_path_poly )
{
    const f32 x_obj_m = static_cast<f32>(this->GetX()) * MTLI_CM_TO_M_F32;
    const f32 y_obj_m = static_cast<f32>(this->GetY()) * MTLI_CM_TO_M_F32;
    const f32 dist_to_ego_path_m = CalculateDistance(x_obj_m, y_obj_m, ego_path_poly);
    SetDistanceToEgoPath(dist_to_ego_path_m);

}

void StationaryObject::PerformLanePathAssignment(
    const RoadModel &road,
    const OBEN_cfg_S& cfg,
    const EgoPathModel &ego_path,
    const CASP_host_state_base_S &host_state,
    const bool_T road_in_sync,
    const bool_T path_in_sync
    )
{
    this->CalculateDistanceToEgoPath(ego_path.GetPolynomial());
    this->UpdateLaneProbabilities(road, cfg, road_in_sync);
    this->DetermineLaneAssignment(cfg);
    this->UpdatePathProbabilities(ego_path, host_state.steer_wheel_angle_vel_ddegps, cfg, path_in_sync);
    this->DeterminePathAssignment(cfg);
#if (defined (XOBEN_DBG_ENABLE))
    const u32 ind = OBEN_dbg_data->num_ca_infos;
    OBEN_dbg_data->num_ca_infos++;
    OBEN_dbg_data->ca_info[ind].id = this->Id();

    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        OBEN_dbg_data->ca_info[ind].lane_probs[i] = MTLI_ConvRoundF32ToU8(
            this->GetLaneProbability(RoadConverter::LANE_INDICES[i]) * 100.0F);
    }
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        OBEN_dbg_data->ca_info[ind].path_probs[i] = MTLI_ConvRoundF32ToU8(
            this->GetPathProbability(RoadConverter::PATH_INDICES[i]) * 100.0F);
    }
#endif /* (defined (XOBEN_DBG_ENABLE)) */
}

void StationaryObject::SetDistanceToEgoPath(const f32& dist_to_ego_path_m)
{
    this->m_dist_to_ego_path_m = dist_to_ego_path_m;
    this->m_enrichment_ca_info->distance_to_ego_path_cm = MTLI_ConvFloorF32ToSi16(dist_to_ego_path_m * MTLI_M_TO_CM_F32);
}
const f32 StationaryObject::GetDistanceToEgoPath() const
{
    return this->m_dist_to_ego_path_m;
}

si16 StationaryObject::GetX() const
{
    return m_raw_ca_info->x_cm;
}

si16 StationaryObject::GetY() const
{
    return m_raw_ca_info->y_cm;
}
/**
     * \brief Get info about lane change.
     *
     * \return lane change info
     */
bool_T StationaryObject::GetLaneChangeInfo() const
{
    return m_lane_change_info;
}

/**
     * \brief Set info about lane change.
     */
void StationaryObject::SetLaneChangeInfo(const bool_T lane_change_info)
{
    this->m_lane_change_info = lane_change_info;
}

const f32 StationaryObject::CalculateLaneProbability(const RoadModel &road, const LaneAssignment &lane_index,
                                                   const OBEN_cfg_S& cfg)
{
    MTLI_cubic_polynomial_f32_S left_boundary;
    MTLI_cubic_polynomial_f32_S right_boundary;
    const f32 x_obj_m = static_cast<f32>(this->GetX()) * MTLI_CM_TO_M_F32;
    const f32 y_obj_m = static_cast<f32>(this->GetY()) * MTLI_CM_TO_M_F32;
    road.GetLaneBoundaries(lane_index, x_obj_m, left_boundary, right_boundary);
    f32 dist_to_ego_left_m = -CalculateDistance(x_obj_m, y_obj_m, left_boundary);
    f32 dist_to_ego_rght_m = CalculateDistance(x_obj_m, y_obj_m, right_boundary);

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
        && (road.GetLaneDetectRange() >= cfg.dist_info_min_detect_range_m)
        && (road.GetLaneDetectRange() >= (x_obj_m * 0.7F))) /* Object must be close to the lane detection end */
    {
        this->SetDistantFromEgoLaneInfo((dist_to_ego_left_m < cfg.dist_info_min_dist_m) || (dist_to_ego_rght_m < cfg.dist_info_min_dist_m));
    }
    const f32 sigma = road.GetLaneMarkingSigma(x_obj_m, FALSE);
    const f32 p_left = ComputeProbability(dist_to_ego_left_m, 0.0F, sigma);
    const f32 p_rght = ComputeProbability(dist_to_ego_rght_m, 0.0F, sigma);
    return MTLI_MinF32(p_left, p_rght);
}

void StationaryObject::UpdateLaneProbabilities(const RoadModel &road, const OBEN_cfg_S& cfg,
                                               const bool_T road_in_sync)
{
    f32 new_lane_probs[RoadConverter::OBEN_LANE_IDX_COUNT];
    f32 lane_prob_total = 0.0F;
    const f32 min_prob = 0.0001F;
    const f32 x_obj_m = static_cast<f32>(this->GetX()) * MTLI_CM_TO_M_F32;
    const bool_T road_available = road.IsAvailable();
    for (u8 i = 0; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i )
    {
        const LaneAssignment current_lane_index = RoadConverter::LANE_INDICES[i];
        const f32 lane_prob = this->GetLaneProbability(current_lane_index);
        if (  (TRUE == road_available)
            &&(TRUE == road_in_sync)
            &&(current_lane_index != OBEN_LA_INVALID))
        {
            const f32 curr_lane_prob = CalculateLaneProbability(road, current_lane_index, cfg);
            new_lane_probs[i] = ComputeNewCumulativeProbability(lane_prob, curr_lane_prob, cfg);
        }
        else if( (  (FALSE == road.ReliableSceneForLaneAssign(x_obj_m))
                  ||(FALSE == road_in_sync)
                 )
               &&(current_lane_index == OBEN_LA_INVALID))
        {
            const f32 lane_prob_factor = 1.045F;
            new_lane_probs[i] = lane_prob * lane_prob_factor;
        }
        else
        {
            const f32 lane_prob_factor = 0.9F;
            new_lane_probs[i] = lane_prob * lane_prob_factor;
        }
        new_lane_probs[i] = MTLI_MaxF32(new_lane_probs[i], min_prob);
        lane_prob_total += new_lane_probs[i];       
    }
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        this->SetLaneProbability(RoadConverter::LANE_INDICES[i], new_lane_probs[i]/ lane_prob_total);
    }
}

/**
 * \brief Get lane with maximum probability.
 * \param[in] object
 * \return index
 */

void StationaryObject::SetLaneWithMaxProbability()
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = this->GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if (result.second < p_lane)
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    this->m_lane_w_max_prob.first = result.first;
    this->m_lane_w_max_prob.second = result.second;
}

/**
 * \brief Get lane with maximum probability.
 * \param[in] object
 * \param[in] lane_with_max_p
 * \return index
 */

void StationaryObject::SetLaneWithSecMaxProbability()
{
    std::pair<LaneAssignment, f32> result(OBEN_LA_INVALID, 0.0F);
    for (u8 i = 0U; i < RoadConverter::OBEN_LANE_IDX_COUNT; ++i)
    {
        const f32 p_lane = this->GetLaneProbability(RoadConverter::LANE_INDICES[i]);
        if ((result.second < p_lane) && (RoadConverter::LANE_INDICES[i] != this->m_lane_w_max_prob.first))
        {
            result.second = p_lane;
            result.first = RoadConverter::LANE_INDICES[i];
        }
    }
    this->m_lane_w_secmax_prob.first = result.first;
    this->m_lane_w_secmax_prob.second = result.second;
}


void StationaryObject::DetermineLaneAssignment(const OBEN_cfg_S& cfg)
{
    this->SetLaneWithMaxProbability();
    const LaneAssignment& prev_lane_idx = this->GetLaneAssignment();
     if ((this->m_lane_w_max_prob.first != OBEN_LA_INVALID)
         && (((prev_lane_idx != OBEN_LA_INVALID)
             && (this->m_lane_w_max_prob.second >= (static_cast<f32>(cfg.ca_min_prob_assign) * 0.01F)))
            || ((prev_lane_idx == OBEN_LA_INVALID)
                && (this->m_lane_w_max_prob.second >= (static_cast<f32>(cfg.ca_min_prob_init_assign) * 0.01F)))))
    {

        if (this->m_lane_w_max_prob.first != prev_lane_idx)
        {
            this->SetLaneWithSecMaxProbability();
            if (this->m_lane_w_max_prob.second >= (this->m_lane_w_secmax_prob.second + (static_cast<f32>(cfg.ca_min_prob_diff_assign) * 0.01F)))
            {
                this->SetLaneAssignment(this->m_lane_w_max_prob.first);
                this->SetLaneChangeInfo(TRUE);
            }
            else if ((prev_lane_idx != this->m_lane_w_max_prob.first)
                     && (prev_lane_idx != this->m_lane_w_secmax_prob.first))
            {
                this->SetLaneAssignment(OBEN_LA_INVALID);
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
    else
    {
        this->SetLaneAssignment(OBEN_LA_INVALID);
    }

}

void StationaryObject::UpdatePathProbabilities(const EgoPathModel &ego_path,
                                               const si16 steer_wheel_angle_vel_ddegps,
                                               const OBEN_cfg_S& cfg,
                                               const bool_T path_in_sync)
{
    f32 new_path_probs[RoadConverter::OBEN_PATH_IDX_COUNT];
    f32 path_prob_total = 0.0F;
    bool_T close_path_object = FALSE;
    const f32 min_prob = 0.0001F;
    const bool_T distant_from_ego_lane = this->GetDistantFromEgoLaneInfo();
    const PathAssignment path_assignment = this->GetPathAssignment();
    const bool_T reliable_path_scene = ego_path.ReliableSceneForPathAssign(steer_wheel_angle_vel_ddegps);
    const f32 obj_x_m = static_cast<f32>(this->GetX()) * MTLI_CM_TO_M_F32;
    f32 ego_path_sigma = ego_path.GetPathSigma(obj_x_m, FALSE, close_path_object);
    const f32 dist_to_ego_path_m = this->GetDistanceToEgoPath();
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        const PathAssignment current_path_index = RoadConverter::PATH_INDICES[i];
        const f32 path_prob = this->GetPathProbability(current_path_index);
        if (   (FALSE == distant_from_ego_lane)
            && (TRUE == path_in_sync)
            && (current_path_index != OBEN_PA_INVALID))
        {
            f32 in_path_thrs_m;
            if ((path_assignment == current_path_index)
                || ((path_assignment == OBEN_PA_INVALID)
                    && (current_path_index != OBEN_PA_EGO)))
            {
                in_path_thrs_m = cfg.ca_in_to_out_path_thrs_m;
            }
            else
            {
                in_path_thrs_m = cfg.ca_out_to_in_path_thrs_m;
            }
            if (TRUE == close_path_object)
            {
                ego_path_sigma = ego_path_sigma * 0.1F;
                in_path_thrs_m = in_path_thrs_m * 0.5F;
            }
            const f32 ego_path_width_m = cfg.ca_ego_path_lane_width_m;
            const f32 curr_path_prob = ComputePathProbability(current_path_index, ego_path_sigma,
                                                              in_path_thrs_m, dist_to_ego_path_m,
                                                              ego_path_width_m);

            new_path_probs[i] = ComputeNewCumulativeProbability(path_prob, curr_path_prob, cfg);
        }
        else if(((TRUE == distant_from_ego_lane)
                    || (FALSE == reliable_path_scene)
                    || (FALSE == path_in_sync))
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
        new_path_probs[i] = MTLI_MaxF32(new_path_probs[i], min_prob);
        path_prob_total += new_path_probs[i];
    }
    for (u8 i = 0U; i < RoadConverter::OBEN_PATH_IDX_COUNT; ++i)
    {
        this->SetPathProbability(new_path_probs[i]/ path_prob_total, RoadConverter::PATH_INDICES[i]);
    }

}
void StationaryObject::DeterminePathAssignment(const OBEN_cfg_S& cfg)
{
    this->SetPathWithMaxProbability();
    const PathAssignment& prev_path_idx = this->GetPathAssignment();

    if ((this->m_path_w_max_prob.first != OBEN_PA_INVALID)
        && (((prev_path_idx != OBEN_PA_INVALID)
             && (this->m_path_w_max_prob.second >= (static_cast<f32>(cfg.ca_min_prob_path_assign) * 0.01F)))
            || ((prev_path_idx == OBEN_PA_INVALID)
                && (this->m_path_w_max_prob.second >= (static_cast<f32>(cfg.ca_min_prob_init_path_assign) * 0.01F)))))
    {
        this->SetPathWithSecMaxProbability();

        if (this->m_path_w_max_prob.second >= (this->m_path_w_secmax_prob.second + (static_cast<f32>(cfg.ca_min_prob_diff_path_assign) * 0.01F)))
        {
            this->SetPathAssignment(this->m_path_w_max_prob.first);
        }
        else if ((prev_path_idx != this->m_path_w_max_prob.first)
                 && (prev_path_idx != this->m_path_w_secmax_prob.first))
        {
            this->SetPathAssignment(OBEN_PA_INVALID);
        }
        else
        {
            /* keep assignment*/
        }
    }
    else
    {
        this->SetPathAssignment(OBEN_PA_INVALID);
    }
}

bool_T StationaryObject::GetDistantFromEgoLaneInfo() const
{
    return this->m_distant_from_ego_lane;
}
void StationaryObject::SetDistantFromEgoLaneInfo(const bool_T distant_from_ego_lane)
{
    this->m_distant_from_ego_lane = distant_from_ego_lane;
}

void StationaryObject::ComputeEgoLaneDistances(const RoadModel &road,
                                               const OBEN_cfg_S &cfg)
{
    MTLI_cubic_polynomial_f32_S left_boundary;
    MTLI_cubic_polynomial_f32_S right_boundary;
    LaneBoundaryPositions lane_bound_pos_m;
    const f32 x_obj_m = static_cast<f32>(this->GetX()) * MTLI_CM_TO_M_F32;

    road.GetLaneBoundaries(OBEN_LA_EGO, x_obj_m , left_boundary, right_boundary);
    lane_bound_pos_m.y_left_m = EvaluatePoly(x_obj_m, &left_boundary);
    lane_bound_pos_m.y_rght_m = EvaluatePoly(x_obj_m, &right_boundary);
    const si16 left_lane_bound_y_cm = MTLI_ConvFloorF32ToSi16(lane_bound_pos_m.y_left_m * MTLI_M_TO_CM_F32);
    const si16 right_lane_bound_y_cm = MTLI_ConvFloorF32ToSi16(lane_bound_pos_m.y_rght_m * MTLI_M_TO_CM_F32);
    if ((TRUE == road.IsLeftBoundDetected()) && (TRUE == road.IsRightBoundDetected()))
    {
        this->m_enrichment_ca_info->dist_to_ego_lane_left_line_cm = left_lane_bound_y_cm - m_y_left_edge_cm;
        this->m_enrichment_ca_info->dist_to_ego_lane_right_line_cm = m_y_right_edge_cm - right_lane_bound_y_cm;
    }
    else if (TRUE == road.IsLeftBoundDetected())
    {
        this->m_enrichment_ca_info->dist_to_ego_lane_left_line_cm = left_lane_bound_y_cm - m_y_left_edge_cm;
        this->m_enrichment_ca_info->dist_to_ego_lane_right_line_cm = cfg.ca_def_dist_to_ego_edge_cm;
    }
    else if (TRUE == road.IsRightBoundDetected())
    {
        this->m_enrichment_ca_info->dist_to_ego_lane_left_line_cm = cfg.ca_def_dist_to_ego_edge_cm;
        this->m_enrichment_ca_info->dist_to_ego_lane_right_line_cm = m_y_right_edge_cm - right_lane_bound_y_cm;
    }
    else
    {
        this->m_enrichment_ca_info->dist_to_ego_lane_left_line_cm = SI16_MAX;
        this->m_enrichment_ca_info->dist_to_ego_lane_right_line_cm  = SI16_MAX;
    }
}

void StationaryObject::CheckROI(const OBEN_cfg_S& cfg)
{
    if(!isTrue(cfg.enable_roi_check))
    {
        const si16 roi_x_min_cm = 0;
        this->m_enrichment_ca_info->is_inside_roi = this->m_raw_ca_info->x_cm >= roi_x_min_cm;
    }
    else
    {
        const f32 roi_x_min_m = 0.0F;
        const f32 x_pos_m = static_cast<f32>(this->m_raw_ca_info->x_cm) * MTLI_CM_TO_M_F32;
        const f32 y_pos_m = static_cast<f32>(this->m_raw_ca_info->y_cm) * MTLI_CM_TO_M_F32;
        const f32 roi_y_m = Interpolate(roi_x_min_m, cfg.roi_y_near_m,
                                        cfg.roi_x_max_m, cfg.roi_y_far_m,
                                        x_pos_m);
        this->m_enrichment_ca_info->is_inside_roi = (x_pos_m >= roi_x_min_m) && (x_pos_m <= cfg.roi_x_max_m)
                                               && (y_pos_m >= -roi_y_m) && (y_pos_m <= roi_y_m);
    }
}
/**
 * \brief Calculate time to collision for stationary object.
 * \param[in] var_cfg
 *
 * \requirements
 *
 *
 * \verification
 * \vrevw
 * \vunit
 */
void StationaryObject::CalculateTTC(const CASP_variant_cfg_S &var_cfg, const f32& host_long_vel_mps)
{
    const f32 epsilon = 0.001F;
    const f32 dist_m = static_cast<f32>(this->m_raw_ca_info->x_cm) * MTLI_CM_TO_M_F32;
    f32 ttc_s = F32_MAX;

    /* check that ttc can be calculated and avoid division by zero */
    if ((host_long_vel_mps > epsilon) && (dist_m > epsilon))
    {
        const f32 dist_cam_to_rear_axis_m =
            static_cast<f32>(var_cfg.veh_dimensions.dist_cam_to_rear_axis_cm) * MTLI_CM_TO_M_F32;
        const f32 dist_cam_to_front_bumper_m =
            static_cast<f32>(var_cfg.veh_dimensions.dist_cam_to_front_bumper_cm) * MTLI_CM_TO_M_F32;
        const f32 dist_rear_axis_to_front_bump_m = dist_cam_to_rear_axis_m + dist_cam_to_front_bumper_m;
        const f32 distance_to_bumper_m = MTLI_MaxF32(dist_m - dist_rear_axis_to_front_bump_m, 0.0F);
        ttc_s = distance_to_bumper_m / host_long_vel_mps;
    }
    else
    {
        /* ttc can not be calculated, keep F32_MAX */
    }

    this->m_enrichment_ca_info->time_to_collision_s = ttc_s;
}

#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
}

/**
 * \addtogroup OBEN
 * \{
 */
