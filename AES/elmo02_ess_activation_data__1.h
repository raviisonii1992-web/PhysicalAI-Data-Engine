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

/** \file elmo02_ess_activation_data.h
 *
 * Ego lane model (ELMO) Managing ESS activation data
 *
 * Source:    elmo02_ess_activation_data.h
 * Owner:     Riadh Kalthoumi
 * Component: ELMO
 * Target:    PLATFORM
 *
 */

#ifndef ELMO02_ESS_ACTIVATION_DATA_H
#define ELMO02_ESS_ACTIVATION_DATA_H


/******************************************************************************/
/*                Inclusion of necessary DSTD headers                         */
/******************************************************************************/
#include "dstring.h"
#include "dstdbool.h"
#include "dfloat.h"


/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "elmo02_local.h"
#include "DADI_full_cfg_S.h"


/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "casp_rat.h"
#include "casp_lne.h"


/******************************************************************************/
/*               Definition types (typedef, enum, struct, union)              */
/******************************************************************************/
/** Struct storing the data used for computing the ESS activation data */
struct ELMO_ess_activation_inputs_S
{
    f32 front_bumper_pos_m;
    f32 stable_lane_width_m;
    u16 elapsed_time_ms;           /* Time elapsed since the last cycle in ms */
};


/******************************************************************************/
/*                      Declaration of exported functions                     */
/******************************************************************************/
void ELMO02_ProcessEssActivationData(
        const struct CASP_road_model_S* const p_road_model,
        const struct ELMO_ess_activation_inputs_S* const p_ess_activation_inputs,
        struct CASP_ess_activation_data_S* const p_ess_activation_data);

void ELMO02_ResetEssActivationData(void);

void ELMO02_SetEssSpecificConfig(
        const struct ELMO02_ess_specific_cfg_S* p_ess_config);


#endif /* ELMO02_ESS_ACTIVATION_DATA_H */
