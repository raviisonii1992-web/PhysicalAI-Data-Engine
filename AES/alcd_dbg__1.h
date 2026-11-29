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
 * \file alcd_dbg.h
 * \ingroup ALCD
 * \brief
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    alcd_dbg.h
 * Architect: Dominik Lenk
 * Owner:     
 * User:      dlenk
 * Date:      2022-11-22 11:58:30
 *
 */

#ifndef I_ALCD_DBG_H
#define I_ALCD_DBG_H

#include "dstdint.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ALCD
 * \{
 */

/**
 */
struct ALCD_dbg_data_S
{
    /**
     * Overtaking : The horizontal position of the nearest valid object in the left rear
     */
    si16 rear_closet_leobj_poy_cm;
    /**
     * Overtaking : The longitudinal position of the nearest valid object in the left rear
     */
    si16 rear_closet_leobj_pox_cm;
    /**
     * Overtaking : The nearest valid object in the left rear ttc
     */
    u16 rear_closet_leobj_ttc_ms;
    /**
     * Overtaking :  The longitudinal position of the nearest valid object on the right rear
     */
    si16 rear_closet_riobj_pox_cm;
    /**
     * Overtaking : The horizontal position of the nearest valid object on the right rear
     */
    si16 rear_closet_riobj_poy_cm;
    /**
     * Overtaking : Right rear nearest valid object ttc
     */
    u16 rear_closet_riobj_ttc_ms;
    /**
     * oncoming : The horizontal position of the nearest valid object in the left front
     */
    si16 front_closet_leobj_pox_cm;
    /**
     * oncoming : The longitudinal position of the nearest valid object in the left  front
     */
    si16 front_closet_leobj_poy_cm;
    /**
     * oncoming : The nearest valid object in the left front
     */
    u16 front_closet_leobj_ttc_ms;
    /**
     * oncoming : The horizontal position of the nearest valid object in the left front
     */
    si16 front_closet_riobj_pox_cm;
    /**
     * oncoming : The horizontal position of the nearest valid object in the left front
     */
    si16 front_closet_riobj_poy_cm;
    /**
     * oncoming : Right front nearest valid object
     */
    u16 front_closet_riobj_ttc_ms;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ALCD_DBG_H */
