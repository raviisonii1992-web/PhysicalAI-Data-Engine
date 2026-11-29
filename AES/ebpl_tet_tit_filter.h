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
/** \file ebpl_tet_tit_filter.h
 * \ingroup ebpl
 * \brief TET TIT filter
 */
#ifndef I_EBPL_TET_TIT_FILTER_H
#define I_EBPL_TET_TIT_FILTER_H

#include "ebpl_types.h"
/**
 * \addtogroup ebpl
 * \{
 */
#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

void EBPL_ApplyTetTitFilter(struct EBPL_command_S *output_command, const struct EBPL_target_S *target_in,
                            const struct EBPL_host_data_S *host_data_in
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                            , const bool_T external_tracker_mode
#endif
                            );

void EBPL_InitTetTit(void);
/**
 * \}
 */
#ifdef __cplusplus
}
#endif
#endif /* I_EBPL_TET_TIT_FILTER_H */
