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
 * \file oben_in_out.h
 * \ingroup OBEN
 * \brief OBEN worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_OBEN_IN_OUT_H
#define I_OBEN_IN_OUT_H

#include "casp_all.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup OBEN
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct OBEN_input_S
{
    const struct CASP_gen_dynamic_object_list_S* dynamic_object_list;
    const struct CASP_ego_lane_change_S* ego_lane_change;
    const struct CASP_ego_path_gen_S* ego_path_gen;
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_me4_ext_object_info_list_S* me4_ext_object_info_list;
    const struct CASP_road_model_S* road_model;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    const struct CASP_fcam_cnstr_area_S* construction_area_objects;
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    const struct CASP_ext_aeb_ess_input_S* aeb_ess_input;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct OBEN_output_S
{
    struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list;
    struct CASP_object_detection_range_S* obj_detection_range;
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list;
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct CASP_collision_target_S* collision_target_info;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_OBEN_IN_OUT_H */
