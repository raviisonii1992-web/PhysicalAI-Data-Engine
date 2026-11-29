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
/** \file oben_braking_target.cpp
 * \ingroup OBEN
 * \brief OBEN braking target
 */

#include "dstdbool.h"
#include "dfloat.h"
#include "dstdint.h"
#include "tmp_pdf.h"

#include "oben_dynamic_object.hpp"
#include "oben_braking_target.h"
#include "oben_unordered_map.hpp"


#include "errt.h"
#include "casp_lne.h"
#include "casp_ego.h"
#include "mtlisiconv.h"
#include "gl2dinle.h"

namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)

/**
 * \brief Braking Target Constructor.
 */

CollisionTarget::CollisionTarget(const bool_T &is_aeb_available,
                                 const full_cfg_S &full_cfg):
                m_is_aeb_available(is_aeb_available),
                m_full_cfg(&full_cfg)
{
    m_front_left_corner.x = 0;
    m_front_left_corner.y = 0;
    m_rear_left_corner.x = 0;
    m_rear_left_corner.y = 0;
    m_front_right_corner.x = 0;
    m_front_right_corner.y = 0;
    m_rear_right_corner.x = 0;
    m_rear_right_corner.y = 0;
    m_overlap_left_cm = 0;
    m_overlap_right_cm = 0;
    m_sin = 0;
    m_cos = 0;
    m_dist_to_collision_cm = SI16_MAX;
    m_orientationMrad =0;
    m_abs_speed_cmps = 0;
}

/**
 * \brief Calculate the sine and cosine of the target vehicle orientation.
 * \param[in] col_trgt
 */
void CollisionTarget::ComputeSinCos(const DynamicObject &col_trgt)
{
    f32 f32_sin;
    f32 f32_cos;
    MTLI_SinCosF32Rad(static_cast<f32>(col_trgt.OrientationMrad()) * MTLI_MRAD_TO_RAD_F32, &f32_sin, &f32_cos);
    m_sin = MTLI_ConvFloorF32ToSi16Inl(f32_sin * static_cast<f32>(MTLI_RES_SINCOS));
    m_cos = MTLI_ConvFloorF32ToSi16Inl(f32_cos * static_cast<f32>(MTLI_RES_SINCOS));
}

/**
* \brief Get the left overlap distance with the target vehicle
* \return m_overlap_left_cm
*/
si16 CollisionTarget::GetOverlapLeft() const
{
    return m_overlap_left_cm;
}

/**
* \brief Get the right overlap distance with the target vehicle
* \return m_overlap_right_cm
*/

si16  CollisionTarget::GetOverlapRight() const
{
    return m_overlap_right_cm;
}

/**
* \brief Get the distance to collision with the target vehicle
* \return m_dist_to_collision
*/
si16 CollisionTarget::GetDistanceToCollision() const
{
    return m_dist_to_collision_cm;
}

/**
 * \brief Calculate the maximum y-cordinate value of the target.
 * \param[out] ymax
 */

si16 CollisionTarget::YMax() const
{
    const si16 ymax = MTLI_MaxSi16(MTLI_MaxSi16(m_front_left_corner.y, m_front_right_corner.y),
                         MTLI_MaxSi16(m_rear_left_corner.y, m_rear_right_corner.y));
    return ymax;

/**
* \brief Calculate the minimum y-cordinate value of the target.
* \param[out] ymin
*/

}
si16 CollisionTarget::YMin() const
{
    const si16 ymin = MTLI_MinSi16(MTLI_MinSi16(m_front_left_corner.y, m_front_right_corner.y),
                         MTLI_MinSi16(m_rear_left_corner.y, m_rear_right_corner.y));
    return ymin;
}

/**
* \brief Calculate the coordinate values of the front left corner of the target.
* \param[in] ref_point
* \param[in] col_trgt
*/

bool_T CollisionTarget::ComputeFrontLeftCorner(
        const CASP_reference_point_type_E &ref_point, const DynamicObject &col_trgt)
{
    bool_T is_true = TRUE;
    const si16 target_width_cm = static_cast<si16>(col_trgt.GetWidthCm());
    const si16 half_width_target_cm = target_width_cm/2;
    const si16 length_target_cm = static_cast<si16>(col_trgt.GetLength());
    const si16 half_length_target_cm = length_target_cm/2;
    m_front_left_corner.x = col_trgt.GetX();
    m_front_left_corner.y = col_trgt.GetY();
    switch(ref_point)
    {
        case(CASP_RPT_FRONT_LEFT_CORNER):
        {
            /* Directly use the value of the reference point in this case */
            break;
        }
        case(CASP_RPT_REAR_LEFT_CORNER):
        {
            /* Move the reference point in full length to the back direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, length_target_cm, m_cos, m_sin);
            break;
        }
        case(CASP_RPT_REAR_RIGHT_CORNER):
        {
            /* Move the reference point in full length to the back direction */
            /* Move the reference point in full width to the right direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, length_target_cm, m_cos, m_sin);
            is_true = GL2D_MovePtInl(&m_front_left_corner, target_width_cm, m_sin, m_cos ) &&
                is_true;
            break;
        }
        case(CASP_RPT_FRONT_RIGHT_CORNER):
        {
            /* Move the reference point in full width to the right direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, target_width_cm, m_sin, m_cos);
            break;
        }
        case(CASP_RPT_CENTER_OF_FRONT_EDGE):
        {
            /* Move the reference point half the width to the right direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_width_target_cm, m_sin, m_cos);
            break;
        }
        case(CASP_RPT_CENTER_OF_LEFT_EDGE):
        {
            /* Move the reference point half the length to the back direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_length_target_cm, m_cos, m_sin);
            break;
        }
        case(CASP_RPT_CENTER_OF_REAR_EDGE):
        {
            /* Move the reference point half the width to the right direction */
            /* Move the reference point in full length to the back direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_width_target_cm, m_sin, m_cos);
            is_true = GL2D_MovePtInl(&m_front_left_corner, length_target_cm , m_cos, m_sin) &&
             is_true;
            break;
        }
        case(CASP_RPT_CENTER_OF_RIGHT_EDGE):
        {
            /* Move the reference point in full width to the right direction */
            /* Move the reference point in half the length to the back direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, target_width_cm, m_sin, m_cos);
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_length_target_cm , m_cos, m_sin) &&
             is_true;
            break;
        }
        case(CASP_RPT_BOX_CENTER):
        {
            /* Move the reference point half the width to the right direction */
            /* Move the reference point in half the length to the back direction */
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_width_target_cm, m_sin, m_cos);
            is_true = GL2D_MovePtInl(&m_front_left_corner, half_length_target_cm , m_cos, m_sin) &&
             is_true;
            break;
        }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save off
#endif
        default:
        {
            /* COVERAGE */
            /* The program should not come here */
            XOBEN_ERRT(FALSE, ERRT_HIGH);
            break;
        }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
    #pragma BullseyeCoverage save on
#endif
    }
    return is_true;
}

/**
* \brief Calculate the cordinate values of the front right, rear righ and left corners of the target.
* \param[in] col_trgt
*/

bool_T CollisionTarget::ComputeCorners(const DynamicObject &col_trgt)
{
    bool_T is_true = TRUE;
    const si16 target_width_cm = static_cast<si16>(col_trgt.GetWidthCm());
    const si16 length_target_cm = static_cast<si16>(col_trgt.GetLength());
    m_rear_left_corner = m_front_left_corner;
    is_true = GL2D_MovePtInl(&m_rear_left_corner, -length_target_cm, m_cos, m_sin);
    m_rear_right_corner = m_front_left_corner;
    is_true = GL2D_MovePtInl(&m_rear_right_corner, -length_target_cm, m_cos, m_sin) && is_true;
    is_true = GL2D_MovePtInl(&m_rear_right_corner,-target_width_cm,m_sin, m_cos) && is_true;
    m_front_right_corner = m_front_left_corner;
    is_true = GL2D_MovePtInl(&m_front_right_corner,-target_width_cm, m_sin, m_cos) && is_true;
    return is_true;
}

/**
* \brief Calculate the left and rigt overlap distance with the target vehicle.
* \param[in] col_trgt
*/

void CollisionTarget::ComputeOverlapDist(const DynamicObject &col_trgt)
{
    const CASP_reference_point_type_E ref_point = col_trgt.GetReferencePoint();
    ComputeSinCos(col_trgt);
    if(ComputeFrontLeftCorner(ref_point, col_trgt))
    {
        if(ComputeCorners(col_trgt))
        {
            m_overlap_left_cm  = YMax();
            m_overlap_right_cm = -YMin();
        }
        else
        {
            XOBEN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        XOBEN_ERRT(FALSE, ERRT_HIGH);
    }

}

/**
* \brief Calculate the distance to collision with the target vehicle.
*/
void CollisionTarget::ComputeDistanceToCollision(const f32 &ttc, const f32& velocity_long_mps)
{
    
    if (MTLI_AbsF32(ttc - F32_MAX) <= 0.0001F)
    {
        m_dist_to_collision_cm = SI16_MAX;
    }
    else
    {
        const f32 dist_to_collision_m = ttc * velocity_long_mps;
        m_dist_to_collision_cm = MTLI_ConvFloorF32ToSi16Inl(dist_to_collision_m * MTLI_M_TO_CM_F32);
    }
   
}

/**
* \brief Returns the Absolute speed of the collision target.Absolute will be 0 if absolute speed of the dyn object is less
* than a low speed threshold, (180)
* \param[in] col_trgt
* \return m_abs_speed_cmps, absolute speed of the collsion target
*/
si16 CollisionTarget::AbsSpeedCmps(const DynamicObject &col_trgt)
{
    const u16 low_speed_threshold_cmps = m_full_cfg->cfg.coltrgt_lowspd_thrs_cmps;
    const bool_T is_vru = (CASP_C_PEDESTRIAN == col_trgt.GetClass()) || (CASP_C_BICYCLE == col_trgt.GetClass());
    if (is_vru)
    {
        const f32 xspd_cmps = col_trgt.XAbsSpeed() * MTLI_M_TO_CM_F32;
        const f32 yspd_cmps = col_trgt.YAbsSpeed() * MTLI_M_TO_CM_F32;
        si16 abs_speed_cmps = 0;
        const bool_T is_true = VectorTargetSpeed(xspd_cmps,
                                                 yspd_cmps,
                                                 abs_speed_cmps);
        XOBEN_ERRT(is_true, ERRT_HIGH);
        this->m_abs_speed_cmps = static_cast<si16>(MTLI_AbsSi16(abs_speed_cmps));
    }
    else if (low_speed_threshold_cmps >= MTLI_AbsSi16(col_trgt.GetAbsSpeedCmps()))
    {
        this->m_abs_speed_cmps = 0;
    }
    else
    {
        this->m_abs_speed_cmps = static_cast<si16>(MTLI_AbsSi16(col_trgt.GetAbsSpeedCmps()));
    }
    return this->m_abs_speed_cmps;
}

/**
* \brief Calculate the orientation of the collision target.
*/
void CollisionTarget::ComputeOrientationMrad(const DynamicObject& col_trgt)
{
    /* Max uncert. means that ME doesn't provide the orientation, so we can depend on velocity */
    if (col_trgt.OrientationUncer() == U16_MAX)
    {
        const f32 min_reliable_vel = static_cast<f32>(m_full_cfg->cfg.coltgt_min_vel_spd_angle_cmps) * MTLI_CM_TO_M_F32;
        if ((MTLI_AbsF32(col_trgt.YAbsSpeed())) > min_reliable_vel)
        {
            m_orientationMrad = MTLI_ConvFloorF32ToSi16Inl(
                        MTLI_Atan2F32Rad(col_trgt.YAbsSpeed(), col_trgt.XAbsSpeed()) * MTLI_RAD_TO_MRAD_F32);
        }
    }
    else
    {
        m_orientationMrad = MTLI_ConvFloorF32ToSi16Inl(col_trgt.OrientationMrad());
    }
}

/**
* \brief Get the left orientationMrad with the collsiion target vehicle
* \return m_overlap_left_cm
*/

si16 CollisionTarget::GetOrientationMrad() const
{
    return m_orientationMrad;
}


#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

/**
 * \}
 */

}
