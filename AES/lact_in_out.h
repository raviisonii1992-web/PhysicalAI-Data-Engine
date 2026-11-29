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
 * \file lact_in_out.h
 * \ingroup LACT
 * \brief LACT worker Input/Output definition
 *
 * This file was generated automatically. Do not change it manually!
 *
 */

#ifndef I_LACT_IN_OUT_H
#define I_LACT_IN_OUT_H

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
#include "casp_all.h"
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup LACT
 * \{
 */

/**
 * Standard input structure containing pointers to input buffers
 */
struct LACT_input_S
{
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    const struct CASP_host_state_base_S* host_state_gen;
    const struct CASP_lat_status_S* lat_status;
    const struct CASP_road_angle_estimation_S* road_angle_estimation;
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */
};

/**
 * Standard output structure containing pointers to output buffers
 */
struct LACT_output_S
{
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct CASP_lat_control_S* lat_control;
#endif /* (F_AD_LATERAL_CONTROL == F_DAS_ON) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_LACT_IN_OUT_H */
