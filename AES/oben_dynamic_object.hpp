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

/** \file oben_dynamic_object.hpp
 * \ingroup OBEN
 * \brief OBEN Dynamic Object header
 */

#ifndef I_OBEN_DYNAMIC_OBJECT_H
#define I_OBEN_DYNAMIC_OBJECT_H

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

class DynamicObject
{
 private:
    const CASP_dynamic_object_S *raw_info;
    CASP_dyn_obj_enrichment_S *enrichment_info;
    GL2D_point_f32_S rear_center_pos_m;

    LaneAssignment lane_index;
    LaneAssignment destination_lane_index;
    PathAssignment path_index;
    RoadConverter m_road_converter;

    vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> lane_probs;
    vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> lane_change_probs;
    vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> path_probs;

    f32 y_left_edge_m;
    f32 y_rght_edge_m;
    f32 dist_to_left_bound_m;
    f32 dist_to_right_bound_m;
    f32 speed_towards_lane;
    f32 prev_change_speed_towards_lane;
    f32 prev_intention_speed_towards_lane;
    u32 enable_lc_speed_cycles;
    u32 hold_lc_speed_cycles;
    u32 disable_lc_speed_cycles;
    u32 host_lane_bound_counter;
    u8 m_me_object_id;
    u8 cipv_counter;
    CASP_me4_lane_assignment_E m_me_lane_assign;
    bool_T is_oncoming;
    bool_T distant_from_ego_lane;
    bool_T me_cipv;
    bool_T blinker_left;
    bool_T blinker_right;
    bool_T lane_change_info;
    bool_T lane_change_dest_suppression;
    bool_T m_prev_in_driving_tube;
    bool_T stationary_obj_on_right_bound;
    bool_T stationary_obj_on_left_bound;
    bool_T possible_cutin_left;
    bool_T possible_cutin_rght;
    bool_T shifted_lc_threshold;
    bool_T is_host_lane_bound;
    bool_T m_path_cutin;
    bool_T is_vln_created;
    bool_T is_close_path_trgt_cutout;
    bool_T is_on_the_rear;
    bool_T is_oncoming_lat;
   
    const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &GetLaneProbabilities() const;
    void SetLaneProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_prob);
    const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT>& GetLaneChangeProbabilities() const;
    void SetLaneChangeProbabilities(const vector<f32, RoadConverter::OBEN_LANE_IDX_COUNT> &lane_change_prob);
    const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT>& GetPathProbabilities() const;
    void SetPathProbabilities(const vector<f32, RoadConverter::OBEN_PATH_IDX_COUNT> &path_prob);
    GL2D_point_f32_S ComputeRearCenterPosition() const;
    void PopulateBasicEnrichmentInfo();
    void SetRawInfo( const CASP_dynamic_object_S &raw_infos, CASP_dyn_obj_enrichment_S &enrichment_infos);
    void ComputeDistanceToEgoLane(const RoadModel &road, const LaneBoundaryPositions &lane_bound_pos_m);
    void ComputeDistancesToEgoLaneBoundaries(const RoadModel &road, const LaneBoundaryPositions &lane_bound_pos_m,
                                             const OBEN_cfg_S &cfg);

 public:

    DynamicObject();

    virtual ~DynamicObject();

    void InitLaneProbabilityMaps();

    void InitPathProbabilityMaps();

    void CopyTrackedInfo(const DynamicObject &tracked);

    void Init(const CASP_dynamic_object_S &raw_infos, CASP_dyn_obj_enrichment_S &enrichment_infos);

    void ComputeEgoLaneDistances(const RoadModel &road, const OBEN_cfg_S &cfg, 
                                 const MTLI_cubic_polynomial_f32_S& ego_path_polynomial);

    si16 ComputeAngletoLanes(const RoadModel &road) const;

    void DetermineOncomingStatus(const si16 oncoming_vel_lower_limit_cmps,
                                 const si16 oncoming_vel_upper_limit_cmps);

    void setIsOncomingFlag(const bool_T& is_oncoming_flag);

    bool_T IsOnTheRear() const;

    void CalculateTTC(const CASP_variant_cfg_S &var_cfg);

    f32 GetTTC() const;

    void CheckROI(const OBEN_cfg_S& cfg);

    void ComputeAbsoluteVectorSpeed(const u8 v_x_tgt_thr_for_abs_spd_cmps);

    void ComputeRelativeVectorSpeed(const f32 velocity_long_mps);

    f32 X() const;

    f32 Y() const;

    f32 YLeftEdge() const;

    f32 YRightEdge() const;

    f32 XAbsSpeed() const;

    f32 YAbsSpeed() const;

    f32 YRelSpdMps() const;

    f32 getObjAngleToPathDeg() const;

    f32 OrientationMrad() const;

    u16 OrientationUncer() const;

    u8 Id() const;

    u8 prob() const;

    u16 MeIndex() const;

    void SetMeId(const CASP_me4_ext_object_info_list_S &me_obj_info_list);

    u8 MeId() const;

    bool_T GetMeCipvInfo() const;

    void SetMeCipvInfo(const u8 cipv_id, CASP_dyn_obj_enrichment_list_S& enrich_list);

    bool_T GetRightBlinkerInfo() const;

    bool_T GetLeftBlinkerInfo() const;

    void SetBlinkerInfo(const CASP_me4_ext_object_info_list_S &me_obj_info_list);

    void SetMELaneAssignment(const CASP_me4_ext_object_info_list_S &me_obj_info_list);

    CASP_me4_lane_assignment_E GetMELaneAssignment() const;

    f32 GetLaneProbability(const LaneAssignment& lane_idx) const;

    void SetLaneProbability(const LaneAssignment& lane_idx, const f32 probability);

    f32 GetLaneChangeProbability(const LaneAssignment &lane_idx) const;

    void SetLaneChangeProbability(const LaneAssignment &lane_idx, const f32 probability);

    f32 GetPathProbability(const PathAssignment &path_idx) const;

    void SetPathProbability(const f32 path_probability, const PathAssignment &path_idx);

    const LaneAssignment &GetLaneAssignment() const;

    void SetLaneAssignment(const LaneAssignment &lane_idx);

    const PathAssignment &GetPathAssignment() const;

    CASP_motion_type_E GetMotionType() const;

    f32 GetChangeSpeedTowardsLane() const;

    void SetChangeSpeedTowardsLane(const f32 speed_towards_lane_input);

    void SetShiftedLCThreshold(const bool_T val);

    bool_T GetShiftedLCThreshold() const;

    static bool_T isInCurvDrivingTube(const f32 obj_width_m, const f32 dist_to_ego_path_m, const f32 yaw_rate_degps, const u16 egoWidth_cm, 
                               const f32 opp_steering_direction_offset_m, const f32 steering_direction_offset_m);
    
    CASP_classification_E GetClass() const;

    void SetPathAssignment(const PathAssignment &path_idx);

    void SetLaneChangeStatus(const LaneAssignment &destination_lane_idx);

    enum CASP_lane_status_E GetLaneChangeStatus() const;

    void SetLaneChangeIntentionStatus(const LaneAssignment &destination_lane_idx);

    void SetLaneChangeDestination(const LaneAssignment &destination_lane_idx);

    const LaneAssignment &GetLaneChangeDestination() const;

    void SetLaneChangeDestSuppression(const bool_T &lane_change_dest_suppress);

    const bool_T &GetLaneChangeDestSuppression() const;

    void SetMELaneAssigned(const bool_T &oben_lane_assign_overwritten);

    bool_T GetMELaneAssigned() const;

    void SetDistantFromEgoLaneInfo(const bool_T distant);

    bool_T GetDistantFromEgoLaneInfo() const;

    f32 GetAbsDistanceToLeftBound() const;

    void SetCIPVCounter(const u8 count);

    u8 GetCIPVCounter() const;

    f32 GetAbsDistanceToRightBound() const;

    f32 GetAbsDistanceToEgoLane() const;

    si16 GetDistanceToEgoLane() const;

    f32 GetWidth() const;

    bool_T GetLaneChangeInfo() const;

    void SetLaneChangeInfo(const bool_T lane_change_inf);

    u32 GetEnableLcSpeedCycles() const;

    f32 GetPrevChangeSpeedTowardsLane() const;

    void SetPrevChangeSpeedTowardsLane(const f32 curr_speed_towards_lane);

    f32 GetPrevIntentionSpeedTowardsLane() const;

    void SetPrevIntentionSpeedTowardsLane(const f32 curr_speed_towards_lane);

    void SetEnableLcSpeedCycles(const u32 cycles);

    u32 GetHoldLcSpeedCycles() const;

    void SetHoldLcSpeedCycles(const u32 cycles);

    u32 GetDisableLcSpeedCycles() const;

    void SetDisableLcSpeedCycles(const u32 cycles);

    void SetDistanceToEgoPath(const f32 distance_m);

    f32 GetDistanceToEgoPathCm() const;

    CASP_reference_point_type_E GetReferencePoint() const;

    u16 GetWidthCm() const;

    u16 GetLength() const;

    si16 GetX() const;

    si16 GetY() const;

    f32 GetY_m() const;

    si16 GetAbsSpeedCmps() const;

    f32 GetAbsSpeedMps() const;

    CASP_box_S GetPositionBox() const;

    void SetHostLaneBoundCounter(const u32 counter);

    u32 GetHostLaneBoundCounter() const;

    void SetHostLaneBoundFlag(const bool_T flag); 

    bool_T GetHostLaneBoundFlag() const;
    
    void SetVlnFlag(const bool_T vln_flag);

    bool_T GetVlnFlag() const;

    void SetClosePathTrgtCutOutFlag(const bool_T cpt_cutout_flag);

    bool_T GetClosePathTrgtCutOutFlag() const;

    bool_T GetPossibleCutInLeft() const;

    void SetPossibleCutInLeft(const bool_T possible_cut_in_left);

    bool_T GetPossibleCutInRight() const;

    void SetPossibleCutInRight(const bool_T possible_cut_in_rght);

    void SetStationaryObjOnRightBound(const bool_T stationary_obj_on_right_boundary);

    bool_T GetStationaryObjOnRightBound() const;

    void SetStationaryObjOnLeftBound(const bool_T stationary_obj_on_left_boundary);

    bool_T GetStationaryObjOnLeftBound() const;
    
    bool_T IsValidStationaryObjectScene(const RoadModel &road, const f32& velocity_long_mps) const;
    
    bool_T GetPrevInDrivingTube() const;

    void SetPathCutin(const bool_T flag);

    bool_T GetPathCutin() const;

    void SetPrevInDrivingTube(const bool_T result); 

    u16 GetPredictionAgeMs() const;

    void DeleteEnrichInfo();

    void ComputeAnglesToEgopath(const CASP_ego_path_gen_S &ego_path);
    si16 GetDistToLeftLaneBound() const;
    si16 GetDistToRightLaneBound() const;

    si16 ComputeAngletoLaneBoundary(const MTLI_cubic_polynomial_f32_S& lane_polynom, const bool_T& abs_angle_to_lane_flg) const;

    bool_T DrivingOnLaneBound(const RoadModel &road, const f32 &yaw_rate_degps,
                              const f32 &velocity_long_mps, const enum CASP_ego_lane_status_E &elch_status,
                              const f32 host_stable_yaw_rate_thresh_degps, const enum CASP_lane_change_direction_E &elch_direction);


#ifdef XOBEN_DBG_MODU_TEST_ENABLE

    DynamicObject(CASP_dyn_obj_enrichment_S *enrichment_info_struct);
    void setObjAngleToPathDeg(si16 angle_to_path_deg);
    void setMeCipv(bool_T value);
    void SetDistanceToLeftLaneBound(const f32 left_dist);
    void SetDistanceToRightLaneBound(const f32 rght_dist);
    void SetDistanceToEgoLaneLeft(const si16 left_dist_cm);
    void SetDistanceToEgoLaneRight(const si16 rght_dist_cm);
    

#endif
};

/**
 * \}
 */

}

#endif // I_OBEN_DYNAMIC_OBJECT_H
