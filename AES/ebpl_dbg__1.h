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

/** \file ebpl_dbg.h
 * \ingroup ebpl
 * \brief Emergency Brake Planning Worker Debug
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    ebpl_dbg.h
 * Architect: Tobias Schwalb
 * Owner:     Andrew Azmy
 * User:      dlenk
 * Date:      2019-12-04 09:57:28
 *
 */

#ifndef I_EBPL_DBG_H
#define I_EBPL_DBG_H

#include "ebpl_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * \addtogroup ebpl
 * \{
 */
#ifdef XEBPL_DBG_ENABLE
/**
 * Debug Data for Emergency Brake Planning
 */
struct EBPL_dbg_data_S
{
    struct EBPL_target_S primary_target;
    struct EBPL_command_daste_S command;
    enum CAFC_collision_target_type_E collision_target_type;

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
    struct EBPL_target_S primary_target_cv;
    struct EBPL_command_daste_S command_cv;
    enum CAFC_collision_target_type_E collision_target_type_cv;
#endif

    si16 host_long_acc_mm_per_s2;
};

/**
 * Get the worker debug information.
 *
 * \param[out] p_dbg_data Pointer to the worker debug data structure.
 */
void EBPL_GetDebugData(struct EBPL_dbg_data_S* p_dbg_data);
/**
 * Get the worker debug information.
 *
 * \param[out] p_primary_target Pointer to the ebpl primary target.
 */
void EBPL_DbgSetPrimaryTarget(struct EBPL_target_S* p_primary_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                              , bool_T external_tracker_mode
#endif
                              );

void EBPL_DbgSetCollisionTargetType(const enum CAFC_collision_target_type_E collision_target_type
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                                    , bool_T external_tracker_mode
#endif
                                    );
/**
 * Get the worker debug information.
 *
 * \param[out] long_acc_mm_per_s2 Pointer to the longitudinal acceleratrion of the host.
 */
void EBPL_DbgSetHostAcceleration(si16 long_acc_mm_per_s2);
/**
 * Get the worker debug information.
 *
 * \param[out] p_daste_command Pointer to brake and warn command structure.
 */
void EBPL_DbgSetCommand(struct EBPL_command_daste_S *p_daste_command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                        , bool_T external_tracker_mode
#endif
                        );

/**
 * Set the forward collision sensitivity.
 *
 * The fcw sensitivity is set by the driver and has an influence on the ttc thresholds for the primary and secondary warning.
 *
 * \param[in] The sensitivity level.
 */
void EBPL_DbgSetFcwSensitivity(const enum CAFC_fcw_sensitivity_E fcw_sensitivity);

/**
 * Get the forward collision sensitivity.
 *
 * The fcw sensitivity is set by  the driver and has an influence on the ttc thresholds for the primary and secondary warning.
 *
 * \return The sensitivity level.
 */
enum CAFC_fcw_sensitivity_E EBPL_DbgGetFcwSensitivity(void);

enum CAFC_collision_target_type_E EBPL_DbgGetCollisionTargetType(void);

void EBPL_GetCollisionTarget(struct EBPL_target_S* const p_collision_target
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                             , bool_T external_tracker_mode
#endif
                             );

#endif

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_EBPL_DBG_H */
/**
 * \}
 */
