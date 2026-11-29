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

/** \file DAPM_CANFD.H
 *
 * Encoding functions for CANFD
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Omar Mokhtar          </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                 </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public               </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                  </td></tr>
 * </table>
 */

#ifndef _DAPM_CANFD_H
#define _DAPM_CANFD_H

#include "zpyc.h"

#ifdef __cplusplus
extern "C"
{
#endif
#if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)

/**
 * @brief
 * Adds ZPYC iebm debug data
 *
 * @param[in] p_data: Pointer to zpyc iebm debug data
 */
void DAPM_CanfdAddIebmData(const struct ZPYC_iebm_data_S* p_data);

/**
 * @brief
 * Adds ZPYC vctl debug data
 *
 * @param[in] p_data: Pointer to zpyc vctl debug data
 */
void DAPM_CanfdAddVctlData(const struct ZPYC_vctl_data_S* p_data);

/**
 * @brief
 * Adds ZPYC vct devIds data
 *
 * @param[in] p_data: Pointer to zpyc vct_devIDs data
 */

void DAPM_VctCanfdGetCompressedZpyData(u8** data, u16 *size);
#endif
extern void XDAPM_SendVctDevIDs(u8* data, u16 size);
void DAPM_CanfdSendVctDevIds(const struct ZPYC_vct_devids_S* p_data);

#ifdef __cplusplus
}
#endif

#endif /* _DAPM_CANFD_H */
