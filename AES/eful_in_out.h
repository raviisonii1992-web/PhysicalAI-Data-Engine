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
 * \file eful_in_out.h
 * \ingroup EFUL
 * \brief EFUL worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_EFUL_IN_OUT_H
#define I_EFUL_IN_OUT_H

#if ((F_AD_EMER_FUNCTIONS == F_DAS_ON) || \
    (F_AD_EXT_ALCD == F_DAS_ON) || \
    (F_AD_HOD_FUNCTION == F_DAS_ON) || \
    (F_AD_INT_ALCD == F_DAS_ON) || \
    (F_AD_LATERAL_CONTROL == F_DAS_ON) || \
    (F_AD_ONCD_INFO == F_DAS_ON))
#include "casp_all.h"
#endif /* ((F_AD_EMER_FUNCTIONS == F_DAS_ON) || \
    (F_AD_EXT_ALCD == F_DAS_ON) || \
    (F_AD_HOD_FUNCTION == F_DAS_ON) || \
    (F_AD_INT_ALCD == F_DAS_ON) || \
    (F_AD_LATERAL_CONTROL == F_DAS_ON) || \
    (F_AD_ONCD_INFO == F_DAS_ON)) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup EFUL
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct EFUL_input_S
{
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    const struct CASP_ext_aeb_ess_input_S* aeb_ess_input;
    const struct CASP_aes_ess_free_path_S* aes_ess_free_path;
    const struct CASP_collision_target_S* collision_target_info;
    const struct CASP_ess_activation_data_S* ess_activation_data;
    const struct CASP_ess_planning_status_S* ess_planning_state;
    const struct CASP_driver_hmi_input_S* hmi_input;
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_road_model_S* road_model;
    const struct CASP_veh_input_signals_S* veh_input_signals;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if ((F_AD_EXT_ALCD == F_DAS_ON) || \
    (F_AD_INT_ALCD == F_DAS_ON))
    const struct CASP_adj_lane_object_info_S* adj_lane_obj_info;
#endif /* ((F_AD_EXT_ALCD == F_DAS_ON) || \
    (F_AD_INT_ALCD == F_DAS_ON)) */
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
    const struct CASP_hands_off_info_S* hands_off_info;
#endif /* (F_AD_HOD_FUNCTION == F_DAS_ON) */
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    const struct CASP_common_lateral_act_data_S* common_lat_act_data;
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */
#if (F_AD_ONCD_INFO == F_DAS_ON)
    const struct CASP_oncoming_vehicles_info_S* oncoming_vehicle_info;
#endif /* (F_AD_ONCD_INFO == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct EFUL_output_S
{
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct CASP_emer_func_plan_input_S* emer_func_plan_input;
    struct CASP_emer_func_status_hmi_S* emergency_function_status;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EFUL_IN_OUT_H */
