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
/** \file ebpl_target_analysis.h
 * \ingroup ebpl
 * \brief target analysis
 */
#ifndef I_EBPL_TARGETS_ANALYSIS_H
#define I_EBPL_TARGETS_ANALYSIS_H

#include "ebpl_cfg.h"
#include "ebpl_types.h"

#include "cafc.h"

/**
 * \addtogroup ebpl
 * \{
 */
#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

u8 EBPL_UpdateTargetAnalysis(const struct CAFC_collision_target_list_S *target_list,
                               const struct EBPL_host_data_S *host_data_in,
                               struct EBPL_command_S *output_command,
                               const enum CAFC_fcw_sensitivity_E fcw_sensitivity
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                               , const bool_T external_tracker_mode
#endif
                               );

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
bool_T EBPL_PrmaryTgtInCvFoV(void);
#endif

/**
 * \}
 */
#ifdef __cplusplus
}
#endif
#endif /* I_EBPL_TARGETS_ANALYSIS_H */
