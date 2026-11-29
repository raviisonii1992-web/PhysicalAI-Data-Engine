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

/** \file oncd_loc.h
 * \ingroup ONCD
 * \brief ONCD common header
 */

#ifndef I_ONCD_LOC_H
#define I_ONCD_LOC_H

#include "dstdbool.h"
#include "casp_gen.h"

/**
 * \addtogroup ONCD
 * \{
 */


#ifdef __cplusplus
extern "C" {
#endif

/**
 * \brief Data structure for configuration
 */
struct ONCD_full_config_S
{
    const struct ONCD_cfg_S *calibration;
    const struct CASP_variant_cfg_S *variant;
};

#ifdef __cplusplus
}
#endif
#endif /* I_ONCD_LOC_H */

/**
 * \}
 */
