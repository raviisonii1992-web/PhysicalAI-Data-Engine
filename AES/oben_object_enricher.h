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

/** \file oben_object_enricher.h
 * \ingroup OBEN
 * \brief OBEN Object Enricher header
 */


#ifndef I_OBEN_OBJECT_ENRICHER_H
#define I_OBEN_OBJECT_ENRICHER_H

#include "dfloat.h"

#include "oben.h"
#include "oben_common.h"
#include "oben_dynamic_object.hpp"
#include "oben_vector.hpp"
#include "oben_unordered_map.hpp"
#include "oben_road_model.h"
#include "oben_road_converter.hpp"
#include "oben_ego_path_model.h"
#include "oben_braking_target.h"
#include "oben_stationary_object.h"

#include "plf_cont.h"
#include "casp_rat.h"
#include "errt.h"


namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

/**
* \brief ENUM of EGO Path states
*/
enum EgoInCurveStatus
{
    EGO_into_curve = 0,

    EGO_stable_in_curve = 1,

    EGO_exiting_curve = 2,

    EGO_in_straight_path = 3
};

/**
* \brief class for performing object enrichment
*/
class ObjectEnricher
{

public:
    ObjectEnricher(const full_cfg_S &full_cfg);

    void init(const full_cfg_S& full_cfg);
    void resetObject();
    void EnrichObjects(const struct OBEN_input_S &input, struct OBEN_output_S &output);
    EgoInCurveStatus getPrevEgoInCurveStatus() const;
    void CalcEgoInCurveStatus(const f32 current_path_roc, const EgoInCurveStatus prev_Ego_in_curve_status,
                              const f32 yaw_rate_degps , const f32 vel_long_mps);
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void CollisionTargetEnrichment(const struct OBEN_input_S &input,
                                   struct OBEN_output_S &output);
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
    void DeleteEnrichInfos();

    const unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS> &GetTrackedObjects() const;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    const unordered_map<u8, StationaryObject, CASP_CNSTR_AREA_ELEMENTS_MAX> &GetTrackedCAObjects() const;
    void ca_init();
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

    void updatePrevYawRateDegps(const f32 curr_yaw_rate_degps);
    void updatePrevPathROC(const f32 curr_path_roc_m);
    void updatePrevEgoInCurveStatus();
    void updateCurrPathROC(const f32 current_path_roc);
    bool_T IsValidRoundaboutTarget(DynamicObject &object, const f32 angle_to_path_thrs_deg) const;

    void PerformLaneAssignment(DynamicObject &object, const RoadModel &road) const;

    void DeterminePathAssignment(DynamicObject &object, const RoadModel& road) const;

    void UpdateLaneProbabilities(DynamicObject &object, const RoadModel &road,
                                 const f32& velocity_long_mps, const f32& yaw_rate_degps,
                                 const enum CASP_ego_lane_status_E &elch_status,
                                 const MTLI_cubic_polynomial_f32_S& ego_path_polynomial,
                                 const enum CASP_lane_change_direction_E &elch_direction) const;
    void UpdatePathProbabilities(DynamicObject &object, const EgoPathModel &ego_path,
                                 const si16 steer_wheel_angle_vel_ddegps, const f32 yaw_rate_degps,
                                 const enum CASP_ego_lane_status_E &elch_status) const;
#ifdef XOBEN_DBG_MODU_TEST_ENABLE
    EgoInCurveStatus getCurrEgoInCurveStatus();
    void setCurrEgoInCurveStatus(EgoInCurveStatus curr_ego_in_curve_status);
    f32 W_RAPathProbBoostingFactor(EgoInCurveStatus inCurveStatus);
    bool_T W_OngoingEgoLaneChange() const;
    void W_PerformLanePathAssignment(DynamicObject &object, const RoadModel &road,
                                    const EgoPathModel &ego_path, const CASP_host_state_base_S &host_state,
                                    const enum CASP_ego_lane_status_E &elch_status, const enum CASP_lane_change_direction_E &elch_direction) const;
#endif
private:
    unordered_map<u8, DynamicObject, CASP_EMOD_MAX_NUM_OBJECTS> m_tracked_objects_map;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    unordered_map<u8, StationaryObject, CASP_CNSTR_AREA_ELEMENTS_MAX> m_tracked_ca_objects_map;
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
    bool_T m_ego_lane_change;
    const full_cfg_S *m_full_cfg;
    u8 m_me_object_id;
    u8 m_dyn_obj_id;
    bool_T m_is_collision_trgt_lost;
    bool_T m_road_in_sync;
    bool_T m_path_in_sync;
    f32 m_prev_path_radius_of_curvature_m;
    f32 m_prev_yaw_rate;
    EgoInCurveStatus m_curr_ego_in_curve_status;
    EgoInCurveStatus m_prev_ego_in_curve_status;
    f32 m_curr_path_radius_of_curvature_m;
    RoadConverter m_road_converter;

    void DetermineLaneAssignmentAndStatus(DynamicObject &object, const RoadModel &road) const;

    void UpdateLaneStatus(DynamicObject &object, const RoadModel &road) const;

    void PerformLanePathAssignment(DynamicObject &object, const RoadModel &road,
                                const EgoPathModel &ego_path, const CASP_host_state_base_S &host_state,
                                const enum CASP_ego_lane_status_E &elch_status, const enum CASP_lane_change_direction_E &elch_direction) const;


 #if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    void PerformLanePathAssignment(StationaryObject &object, const RoadModel &road, const EgoPathModel &ego_path,
                                   const CASP_host_state_base_S &host_state,
                                   const enum CASP_ego_lane_status_E &elch_status) const;
 #endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */

    void UpdateTrackedInfos(const CASP_gen_dynamic_object_list_S &dyn_obj_list,
                            CASP_dyn_obj_enrichment_list_S &enrich_list,
                            const CASP_ego_lane_change_S& ego_lane_change,
                            const CASP_road_model_S &road_model
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
                            ,const CASP_fcam_cnstr_area_S* const cnstr_area_obj_list_ptr,
                            CASP_ca_obj_enrichment_list_S &cnstr_area_obj_enr_list
#endif /*(F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
);

    void ShiftLaneAssignmentForElc(const CASP_ego_lane_change_S * const elch_info);

    bool_T OngoingEgoLaneChange() const;

    void StationaryObjOnLaneBound(DynamicObject& object, const RoadModel& road) const;

    static void DetermineOncomingLimits(si16 * const oncoming_vel_lower_limit_cmps,
                                        si16 * const oncoming_vel_upper_limit_cmps,
                                        const OBEN_cfg_S &config, const CASP_host_state_base_S &host_state_gen);
};

/**
 * \}
 */

}
#endif // I_OBEN_OBJECT_ENRICHER_H
