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
 * \file alcd_in_out.h
 * \ingroup ALCD
 * \brief ALCD worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_ALCD_IN_OUT_H
#define I_ALCD_IN_OUT_H

#if (F_AD_INT_ALCD == F_DAS_ON)
#include "casp_all.h"
#endif /* (F_AD_INT_ALCD == F_DAS_ON) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ALCD
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct ALCD_input_S
{
#if (F_AD_INT_ALCD == F_DAS_ON)
    const struct CASP_dyn_obj_enrichment_list_S* dyn_obj_enrichment_list;
    const struct CASP_gen_dynamic_object_list_S* dynamic_object_list;
    const struct CASP_ego_path_gen_S* ego_path_gen;
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_road_model_S* road_model;
#endif /* (F_AD_INT_ALCD == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct ALCD_output_S
{
#if (F_AD_INT_ALCD == F_DAS_ON)
    struct CASP_adj_lane_object_info_S* adj_lane_obj_info;
    struct CASP_lane_objects_info_S* lane_obj_info;
#endif /* (F_AD_INT_ALCD == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ALCD_IN_OUT_H */
