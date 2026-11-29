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
 * \file espl_dbg.h
 * \ingroup ESPL
 * \brief ADSP Entry Function Logic Worker Configuration
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    espl_dbg.h
 * Architect: Dominik Lenk
 * Owner:     Fabian Nuber
 * User:      fnuber
 * Date:      2025-01-14 13:17:06
 *
 */

#ifndef I_ESPL_DBG_H
#define I_ESPL_DBG_H

#include "dstdint.h"

#include "gl2dfloat_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ESPL
 * \{
 */

/**
 */
struct ESPL_dbg_data_S
{
    /**
     * ego motion estimation during emergency steering is active
     */
    struct GL2D_frame_f32_S ego_motion_est;
    /**
     * blocking ID why evasion trajectory was not possible to plan
     */
    u8 act_blocking_id;
    /**
     */
    u8 max_lat_acc_10th_mps2;
    /**
     */
    u8 opt_init_lat_acc_10th_mps2;
    /**
     */
    u8 opt_nb_steps;
};


/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_ESPL_DBG_H */
