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

/** \file oben_braking_target.h
 * \ingroup OBEN
 * \brief OBEN Braking Target header
 */

#ifndef OBEN_BRAKING_TARGET_H
#define OBEN_BRAKING_TARGET_H


#include "dstdint.h"
#include "dstdbool.h"

#include "oben_unordered_map.hpp"
#include "oben_common.h"
#include "oben_dynamic_object.hpp"

#include "casp_lne.h"
#include "casp_ego.h"
#include "casp_rat.h"

namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
class CollisionTarget : public DynamicObject
{

public:
    CollisionTarget(const bool_T &is_aeb_available,
                    const full_cfg_S &full_cfg);

    /**
    * \brief Calculate the distance to collision with the target vehicle.
    * \param[in] col_trgt
    * \requirements
    * \req{30180_SWReqSpec_ADSP_Rating, 632}
    * \verification
    * \vrevw
    * \vunit
    */
    void ComputeDistanceToCollision(const f32 &ttc, const f32& velocity_long_mps);
    /**
    * \brief Calculate the left and rigt overlap distance with the target vehicle.
    * \param[in] col_trgt
    * \requirements
    * \req{30180_SWReqSpec_ADSP_Rating, 632}
    * \verification
    * \vrevw
    * \vunit
    */
    void ComputeOverlapDist(const DynamicObject &col_trgt);
    void ComputeOrientationMrad(const DynamicObject& col_trgt);
    si16 GetOverlapLeft() const;
    si16 GetOverlapRight() const;
    si16 GetDistanceToCollision() const;
    si16 AbsSpeedCmps(const DynamicObject& col_trgt);
    si16 GetOrientationMrad() const;

private:
    const full_cfg_S *const m_full_cfg;
    GL2D_point_S m_front_left_corner;
    GL2D_point_S m_rear_left_corner;
    GL2D_point_S m_front_right_corner;
    GL2D_point_S m_rear_right_corner;
    si16 m_overlap_left_cm;
    si16 m_overlap_right_cm;
    si16 m_sin;
    si16 m_cos;
    si16 m_dist_to_collision_cm;
    const bool_T m_is_aeb_available;
    si16 m_abs_speed_cmps;
    si16 m_orientationMrad;

    bool_T ComputeFrontLeftCorner(const CASP_reference_point_type_E &ref_point, const DynamicObject &col_trgt);
    bool_T ComputeCorners(const DynamicObject &col_trgt);
    void ComputeSinCos(const DynamicObject &col_trgt);
    si16 YMax() const;
    si16 YMin() const;
};
#endif /*(F_AD_EMER_FUNCTIONS == F_DAS_ON)*/

/**
 * \}
 */
}

#endif // OBEN_BRAKING_TARGET_H

