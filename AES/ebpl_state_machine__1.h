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
/** \file ebpl_state_machine.h
 * \ingroup ebpl
 * \brief state machine of ebpl
 */
#ifndef I_EBPL_STATE_MACHINE_H
#define I_EBPL_STATE_MACHINE_H

#include "ebpl_types.h"
/**
 * \addtogroup ebpl
 * \{
 */
#ifdef __cplusplus
extern "C"
{
#endif /* __cplusplus */

void EBPL_UpdateStateMachine(const struct EBPL_host_data_S *host_data_in,
                             struct EBPL_command_S *output_command
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                             , const bool_T external_tracker_mode
#endif
                             );
void EBPL_InitStateMachine(void);

#ifdef __cplusplus
}
#endif
#endif /* I_EBPL_STATE_MACHINE_H*/
/**
 * \}
 */
