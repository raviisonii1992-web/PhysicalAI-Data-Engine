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

/** \file oben_ego_path_model.cpp
 * \ingroup OBEN
 * \brief OBEN Ego Path Model
 */

#include "dstdbool.h"
#include "dfloat.h"
#include "tmp_pdf.h"

#include "oben_ego_path_model.h"

#include "errt.h"
#include "casp_lne.h"
#include "casp_ego.h"


namespace OBEN
{

/**
 * \addtogroup OBEN
 * \{
 */

const f32 EgoPathModel::MIN_EGO_SPEED_PATH_MODEL_MPS = 0.01F;

/**
 * \brief EgoPathModel Constructor
 * \param[in] ego_path
 * \param[in] ego_speed_mps
 * \param[in] full_cfg
 */
EgoPathModel::EgoPathModel(const CASP_ego_path_gen_S &ego_path, const f32 ego_speed_mps, const full_cfg_S &full_cfg)
    :m_ego_path(&ego_path), m_full_cfg(&full_cfg)
{
    /* Limit minimal speed to avoid division by zero */
    this->m_ego_speed_mps = MTLI_MaxF32(ego_speed_mps, MIN_EGO_SPEED_PATH_MODEL_MPS);
}

/**
 * \brief Get Path position at x.
 * \param[in] x_m
 * \return position
 */
f32 EgoPathModel::GetPathPosition(const f32 x_m) const
{
    return EvaluatePoly(x_m, &m_ego_path->polynom);
}

/**
 * \brief Get the distance for which the path can be trusted.
 * \param[in] ego_path
 * \param[in] cfg
 * \return max_x_dist_m_f32
 */
static f32 GetPathTrustRange(const CASP_ego_path_gen_S &ego_path, const OBEN_cfg_S &cfg, const bool_T valid_static_obj_infront)
{
    const f32 max_x_dist_m_f32 = static_cast<f32>(ego_path.max_x_dist_m);
    const f32 ego_path_max_trust_range_static_obj_m = static_cast<f32>(cfg.ego_path_max_trust_range_st_m);
    const f32 ego_path_max_trust_range_m  = (TRUE == valid_static_obj_infront) ?
                                            ego_path_max_trust_range_static_obj_m : cfg.ego_path_max_trust_range_m;
    return MTLI_MinF32(ego_path_max_trust_range_m, max_x_dist_m_f32);
}

/**
 * \brief Calculate the square root of the provided value.
 * \param[in] value
 * \return sqrt_result
 */
static f32 Sqrt(const f32 value)
{
    f32 sqrt_result;
    const bool_T sqrt_success = MTLI_SqrtF32(&sqrt_result, value);
    XOBEN_ERRT((TRUE == sqrt_success), ERRT_ASSERT);
    return sqrt_result;
}

/**
 * \brief Calculate sigma for path.
 * \param[in] x_m
 * \return path_sigma
 */
f32 EgoPathModel::GetPathSigma(const f32 x_m, const bool_T valid_static_obj_infront, bool_T &close_path_object) const
{
    /* sigma_dt = sigma_coeff_path_dt * driving_time(x)^2, if x > path_trust_range_m */
    /* sigma_trust = min(sigma_coeff_path_trust * x^2, sigma_dt), if x <= path_trust_range_m */
    const f32 y_m = GetPathPosition(x_m);
    const f32 path_trust_range_m = GetPathTrustRange(*m_ego_path, m_full_cfg->cfg, valid_static_obj_infront);
    const f32 tot_dist_squared = (x_m * x_m) + (y_m * y_m);
    const f32 tot_dist_m = Sqrt(tot_dist_squared);
    const f32 dt = tot_dist_m / m_ego_speed_mps;
    const f32 sigma_dt = (dt * dt) * m_full_cfg->cfg.sigma_coeff_path_dt;
    f32 path_sigma;
    if (x_m > path_trust_range_m)
    {
        path_sigma = sigma_dt;
    }
    else
    {
        close_path_object = TRUE;
        const f32 sigma_coeff_path_trust = m_full_cfg->cfg.sigma_coeff_path_trust;
        const f32 sigma_trust = (tot_dist_m * tot_dist_m) * sigma_coeff_path_trust;
        path_sigma = MTLI_MinF32(sigma_dt, sigma_trust);
    }
    return path_sigma;
}

/**
 * \brief Get the ego path polynomial.
 * \return polynom
 */
struct MTLI_cubic_polynomial_f32_S EgoPathModel::GetPolynomial() const
{
    return m_ego_path->polynom;
}

/**
 * \brief Check if scene is reliable to calculate a path assignment for this object.
 *
 * \return result
 */
bool_T EgoPathModel::ReliableSceneForPathAssign(const si16 steer_wheel_angle_vel_ddegps) const
{
    const si16 max_steer_wheel_angle_vel_ddegps = 300;
    return MTLI_AbsSatSi16(steer_wheel_angle_vel_ddegps) < max_steer_wheel_angle_vel_ddegps;
}

/**
 * \}
 */

}

