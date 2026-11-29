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
 * \file lact_internal.h
 * \ingroup LACT
 * \brief Manual header file for the LACT module
 *
 * Source:    lact_internal.h
 * Architect: Dominik Lenk
 * Owner:     Gerald Koudijs
 * Date:      2021-06-15
 *
 */

#ifndef I_LACT_INTERNAL_H_
#define I_LACT_INTERNAL_H_

#include "dfloat.h"
#include "lact.h"

/* define input and output pointers used in the model */
extern const struct CASP_lat_status_S *gp_lact_lat_status;
extern const struct CASP_host_state_base_S *gp_lact_host_state_base;
extern const struct CASP_road_angle_estimation_S *gp_lact_road_angle_estimation;
extern const struct LACT_nv_data_S *gp_lact_nv_data;
extern struct CASP_lat_control_S *gp_lact_lat_control;
extern struct LACT_dbg_data_S *gp_lact_dbg_data;

/* enable Debug output in Model based code */
#ifdef XLACT_DBG_ENABLE
#define LACT_DEBUG_EMB 1
#else
#define LACT_DEBUG_EMB 0
#endif

void LACT_store_nvm_data(f32  integrator_val);

#endif /* I_LACT_INTERNAL_H_ */
