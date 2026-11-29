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

/** \file oben_ego_path_model.h
 * \ingroup OBEN
 * \brief OBEN Ego Path Model header
 */

#ifndef I_OBEN_EGO_PATH_MODEL_H
#define I_OBEN_EGO_PATH_MODEL_H


#include "dstdint.h"
#include "dfloat.h"
#include "dstdbool.h"

#include "oben_common.h"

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

class EgoPathModel
{
public:
    EgoPathModel(const CASP_ego_path_gen_S &ego_path, const f32 ego_speed_mps, const full_cfg_S &full_cfg);

    f32 GetPathPosition(const f32 x_m) const;

    f32 GetPathSigma(const f32 x_m, const bool_T valid_static_obj_infront, bool_T &close_path_object) const;
    
    f32 GetWidth() const;

    struct MTLI_cubic_polynomial_f32_S GetPolynomial() const;

    bool_T ReliableSceneForPathAssign(const si16 steer_wheel_angle_vel_ddegps) const;

private:
    static const f32 MIN_EGO_SPEED_PATH_MODEL_MPS;
    const CASP_ego_path_gen_S *const m_ego_path;
    const full_cfg_S *const m_full_cfg;
    f32 m_ego_speed_mps;
};

/**
 * \}
 */

}

#endif // I_OBEN_EGO_PATH_MODEL_H
