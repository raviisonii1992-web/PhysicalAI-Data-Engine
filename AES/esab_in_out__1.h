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
 * \file esab_in_out.h
 * \ingroup ESAB
 * \brief ESAB worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_ESAB_IN_OUT_H
#define I_ESAB_IN_OUT_H

#if ((F_AD_EMER_FUNCTIONS == F_DAS_ON) || \
    (F_AD_LATERAL_CONTROL == F_DAS_ON) || \
    (F_AD_LATERAL_FUNCTIONS == F_DAS_ON))
#include "casp_all.h"
#endif /* ((F_AD_EMER_FUNCTIONS == F_DAS_ON) || \
    (F_AD_LATERAL_CONTROL == F_DAS_ON) || \
    (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ESAB
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct ESAB_input_S
{
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    const struct CASP_emergency_steering_profile_S* emergency_steering_profile;
#endif /* (F_AD_EMER_FUNCTIONS == F_DAS_ON) */
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    const struct CASP_host_state_base_S* host_state_gen;
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    const struct CASP_lateral_planning_S* lat_planning_output;
    const struct CASP_lat_func_S* lateral_function_status;
#endif /* (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct ESAB_output_S
{
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct CASP_lat_status_S* lat_status;
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ESAB_IN_OUT_H */
