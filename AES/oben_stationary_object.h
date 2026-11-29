#ifndef OBEN_STATIONARY_OBJECT_H
#define OBEN_STATIONARY_OBJECT_H

#include "dfloat.h"

#include "tmp_pdf.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"
#include "gl2dfloat.h"

#include "oben_vector.hpp"
#include "oben_road_model.h"
#include "oben_road_converter.hpp"
#include "oben_ego_path_model.h"

#include "casp_obj.h"
#include "casp_ego.h"
#include "casp_lne.h"
#include "plf_cont.h"
#include "errt.h"

namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
class StationaryObject
{
private:
    const CASP_cnstr_area_object_S *m_raw_ca_info;
    CASP_ca_obj_enrichment_S *m_enrichment_ca_info;

    vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> m_lane_probs;
    vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> m_path_probs;

    std::pair<LaneAssignment, f32> m_lane_w_max_prob;
    std::pair<LaneAssignment, f32> m_lane_w_secmax_prob;
    std::pair<PathAssignment, f32> m_path_w_max_prob;
    std::pair<PathAssignment, f32> m_path_w_secmax_prob;

    LaneAssignment m_lane_index;
    PathAssignment m_path_index;
    RoadConverter m_road_converter;

    f32 m_dist_to_ego_path_m;
    bool_T m_distant_from_ego_lane;
    bool_T m_lane_change_info;
    si16 m_y_left_edge_cm;
    si16 m_y_right_edge_cm;


public:
    StationaryObject();
    virtual ~StationaryObject();
    void InitLaneProbabilityMaps();
    void InitPathProbabilityMaps();
    void SetLaneAssignment(const LaneAssignment &lane_idx);
    void SetPathAssignment(const PathAssignment &path_idx);
    void Init(const CASP_cnstr_area_object_S &raw_ca_info, CASP_ca_obj_enrichment_S &enrichment_ca_info);
    void PopulateBasicEnrichmentInfo(const CASP_cnstr_area_object_S &raw_ca_info,
                                      CASP_ca_obj_enrichment_S &enrichment_ca_info);
    void CopyTrackedInfo(const StationaryObject &tracked);
    const LaneAssignment GetLaneAssignment() const;
    const PathAssignment GetPathAssignment() const;
    const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT>& GetPathProbabilities() const;
    const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &GetLaneProbabilities() const;
    u8 Id() const;
    void SetDistanceToEgoPath(const f32& dist_to_ego_path_m);
    void DetermineLaneAssignment(const OBEN_cfg_S& cfg);

    void DeterminePathAssignment(const OBEN_cfg_S& cfg);
    si16 GetX() const;
    si16 GetY() const;
    void PerformLanePathAssignment(
        const RoadModel &road,
        const OBEN_cfg_S& cfg,
        const EgoPathModel &ego_path,
        const CASP_host_state_base_S &host_state,
        const bool_T road_in_sync,
        const bool_T path_in_sync
        );
    void CalculateDistanceToEgoPath(const struct MTLI_cubic_polynomial_f32_S& ego_path_poly);


    const f32 CalculateLaneProbability(const RoadModel &road,
                                     const LaneAssignment &lane_index,
                                     const OBEN_cfg_S& cfg
                                );

    void UpdateLaneProbabilities(const RoadModel &road, const OBEN_cfg_S& cfg,
                                 const bool_T road_in_sync);

    void UpdatePathProbabilities(const EgoPathModel &ego_path,
                                 const si16 steer_wheel_angle_vel_ddegps,
                                 const OBEN_cfg_S& cfg,
                                 const bool_T path_in_sync);

    void SetPathProbability(const f32 path_probability, const PathAssignment &path_idx);
    f32 GetPathProbability(const PathAssignment &path_idx) const;

    void SetLaneProbability(const LaneAssignment& lane_idx, const f32 probability);
    f32 GetLaneProbability(const LaneAssignment& lane_idx) const;

    void SetPathProbabilities(const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> &path_prob);
    void SetLaneProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_prob);
    void SetLaneWithMaxProbability();
    void SetLaneWithSecMaxProbability();
    void SetPathWithMaxProbability();
    void SetPathWithSecMaxProbability();

    void SetDistantFromEgoLaneInfo(const bool_T distant_from_ego_lane);
    bool_T GetDistantFromEgoLaneInfo() const;
    bool_T GetLaneChangeInfo() const;
    void SetLaneChangeInfo(const bool_T lane_change_info);
    const f32 GetDistanceToEgoPath() const;

    void ComputeEgoLaneDistances(const RoadModel &road,
                                 const OBEN_cfg_S &cfg);
    void CheckROI(const OBEN_cfg_S& cfg);
    void CalculateTTC(const CASP_variant_cfg_S &var_cfg, const f32& host_long_vel_mps);

};

#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
}
#endif // OBEN_STATIONARY_OBJECT_H
