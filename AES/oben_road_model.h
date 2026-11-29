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

/** \file oben_road_model.h
 * \ingroup OBEN
 * \brief OBEN Road Model header
 */


#ifndef I_OBEN_ROAD_MODEL_H
#define I_OBEN_ROAD_MODEL_H


#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"

#include "oben_common.h"
#include "oben_road_converter.hpp"

#include "casp_lne.h"
#include "casp_ego.h"
#include "casp_rat.h"
#include "mtlifloat.h"


namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

class DynamicObject;
class StationaryObject;

struct LaneBoundaryPositions
{
    f32 y_left_m;
    f32 y_rght_m;
};

class RoadModel
{
public:
    RoadModel(const CASP_road_model_S &road_model, const full_cfg_S &full_cfg);
    void GetLaneBoundaries(const LaneAssignment &lane_index, DynamicObject &obj,
                           MTLI_cubic_polynomial_f32_S &requested_left_bound_poly,
                           MTLI_cubic_polynomial_f32_S &requested_rght_bound_poly,
                           const bool_T ego_lane_change,
                           const MTLI_cubic_polynomial_f32_S& ego_path_polynomial) const;
    void GetLaneBoundaries(const LaneAssignment &lane_index, const f32 &obj_rear_center_pos_m,
                           MTLI_cubic_polynomial_f32_S &requested_left_bound_poly,
                           MTLI_cubic_polynomial_f32_S &requested_rght_bound_poly) const;
    f32 CalcSpeedTowardsLane(const LaneAssignment &lane, const LaneAssignment &from_lane, const DynamicObject &object, const f32 prev_speed_towards_lane) const;
    f32 ComputeLaneWidthAtDetectEnd(const MTLI_cubic_polynomial_f32_S& left_poly, const MTLI_cubic_polynomial_f32_S& right_poly) const;
    f32 ComputeLaneWidthAtDetectStart() const;
    f32 GetLaneDetectRange() const;
    f32 GetLeftBoundDetectRange() const;
    f32 GetRightBoundDetectRange() const;
    f32 GetLeftLeftBoundDetectRange() const;
    f32 GetRightRightBoundDetectRange() const;
    f32 GetRightBoundDetectStart() const;
    f32 GetLeftBoundDetectStart() const;
    f32 GetLeftBoundOffset() const;
    f32 GetRightBoundOffset() const;
    f32 GetCurveRadius() const;
    f32 GetMinCurveRadius() const;
    f32 GetLeftCurveRadius() const;
    f32 GetRightCurveRadius() const;
    CASP_boundary_S GetLeftLaneBoundary() const;
    CASP_boundary_S GetRightLaneBoundary() const;
    CASP_boundary_S GetLeftRoadBoundary() const;
    CASP_boundary_S GetRightRoadBoundary() const;
    f32 GetLaneMarkingSigma(const f32 x_m, const bool_T is_rear_object) const;
    bool_T IsAvailable(const CASP_motion_type_E motion_type) const;
    bool_T IsAvailable() const;
    bool_T ReliableSceneForLaneAssign(const f32& obj_x_m) const;
    bool_T IsLeftBoundDetected() const;
    bool_T IsRightBoundDetected() const;
    bool_T IsLeftBoundDashed() const;
    bool_T IsRightBoundDashed() const;
    bool_T IsLeftBoundVirtual() const;
    bool_T IsRightBoundVirtual() const;
    bool_T IsLeftLeftBoundDetected() const;
    bool_T IsRightRightBoundDetected() const;
    bool_T IsCurveDiffPlausible() const;
    bool_T IsRoadBoundaryClose(const CASP_boundary_S &road_boundary, const CASP_boundary_S &lane_boundary, const DynamicObject& obj) const;
    const MTLI_cubic_polynomial_f32_S& GetLeftLanepoly(const bool_T obj_is_on_rear) const;
    const MTLI_cubic_polynomial_f32_S& GetRightLanepoly(const bool_T obj_is_on_rear) const;
    bool_T IsRearTrackedRoadAvaialble() const;

private:
    const CASP_road_model_S *const m_road_model;
    const full_cfg_S *const m_full_cfg;
    const CASP_boundary_S &m_left_boundary;
    const CASP_boundary_S &m_rght_boundary;
    const CASP_boundary_S &m_left_left_boundary;
    const CASP_boundary_S &m_rght_rght_boundary;
    const CASP_boundary_S &m_left_road_boundary;
    const CASP_boundary_S &m_rght_road_boundary;
    const CASP_tracked_boundary_S &m_tracked_left_boundary;
    const CASP_tracked_boundary_S &m_tracked_rght_boundary;
    const CASP_tracked_boundary_S &m_tracked_left_left_boundary;
    const CASP_tracked_boundary_S &m_tracked_rght_rght_boundary;;
    f32 m_left_lane_radius;
    f32 m_right_lane_radius;
    RoadConverter m_road_converter;
    
    void PerformVln(
        DynamicObject& obj,
        MTLI_cubic_polynomial_f32_S &ego_left_bound_poly_narrowed,
        MTLI_cubic_polynomial_f32_S &ego_rght_bound_poly_narrowed,
        const MTLI_cubic_polynomial_f32_S& ego_path_poly) const;
    void ComputeCurveRadius();
};

/**
 * \}
 */

}


#endif // I_OBEN_ROAD_MODEL_H
