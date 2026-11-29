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
 * \file oncd_in_out.h
 * \ingroup ONCD
 * \brief ONCD worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_ONCD_IN_OUT_H
#define I_ONCD_IN_OUT_H

#if ((F_AD_CONSTRUCTION_AREA == F_DAS_ON) || \
    (F_AD_ONCD_INFO == F_DAS_ON))
#include "casp_all.h"
#endif /* ((F_AD_CONSTRUCTION_AREA == F_DAS_ON) || \
    (F_AD_ONCD_INFO == F_DAS_ON)) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ONCD
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct ONCD_input_S
{
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    const struct CASP_ca_obj_enrichment_list_S* ca_obj_enrichment_list;
#endif /* (F_AD_CONSTRUCTION_AREA == F_DAS_ON) */
#if (F_AD_ONCD_INFO == F_DAS_ON)
    const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list;
    const struct CASP_gen_dynamic_object_list_S* dynamic_object_list;
    const struct CASP_ego_path_gen_S* ego_path_gen;
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_road_model_S* road_model;
#endif /* (F_AD_ONCD_INFO == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct ONCD_output_S
{
#if (F_AD_ONCD_INFO == F_DAS_ON)
    struct CASP_eshil_target_info_S* eshil_target_info;
    struct CASP_oncoming_vehicles_info_S* oncoming_vehicle_info;
    struct CASP_vru_lane_info_S* vru_lane_info;
#endif /* (F_AD_ONCD_INFO == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ONCD_IN_OUT_H */
