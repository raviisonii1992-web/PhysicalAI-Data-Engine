/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file espl_in_out.h
 * \ingroup ESPL
 * \brief ESPL worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_ESPL_IN_OUT_H
#define I_ESPL_IN_OUT_H

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
#include "casp_all.h"
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ESPL
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct ESPL_input_S
{
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    const struct CASP_ext_aeb_ess_input_S* aeb_ess_input;
    const struct CASP_aes_ess_free_path_S* aes_ess_free_path;
    const struct CASP_collision_target_S* collision_target_info;
    const struct CASP_ego_path_gen_S* ego_path_gen;
    const struct CASP_emer_func_plan_input_S* emer_func_plan_input;
    const struct CASP_emer_func_status_hmi_S* emergency_function_status;
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_road_model_S* road_model;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct ESPL_output_S
{
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct CASP_emergency_steering_profile_S* emergency_steering_profile;
    struct CASP_ess_planning_status_S* ess_planning_state;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ESPL_IN_OUT_H */
