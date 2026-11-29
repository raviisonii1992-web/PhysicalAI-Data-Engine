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
 * \file lact_nvm.h
 * \ingroup LACT
 * \brief
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    lact_nvm.h
 * Architect: Dominik Lenk
 * Owner:     Gerald Koudijs
 * User:      dlenk
 * Date:      2021-07-15 14:06:46
 *
 */

#ifndef I_LACT_NVM_H
#define I_LACT_NVM_H

#include "dfloat.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup LACT
 * \{
 */

/**
 */
struct LACT_nv_data_S
{
    /**
     * initial value for the offset compensation
     * 
     * Range: [-F32_MAX, F32_MAX]
     */
    f32 lact_lc_init_integrator;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_LACT_NVM_H */
