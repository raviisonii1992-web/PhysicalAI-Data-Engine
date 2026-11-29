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

/** \file DAPM_FUN.H
 *
 * Distibuted integration of the functional modules into DAPM.
 */
/* %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Thorsten Seifert, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public                          </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

#ifndef I_DAPM_F_V_H
#define I_DAPM_F_V_H

#include "dstdint.h"
#include "dstdbool.h"

#include "capp.h"
#include "vctc.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * the output object for the dapm_vct mini DAPM necessary for integration into the application of the mini-DAPM.
 */
struct DAPM_vct_output_obj_S
{
    enum VCTC_abort_criterion_E abort_criterion;
    enum CAPP_target_reached_E stt_reached;
    enum CAPP_dr_dir_E cmd_transmission_dir;
    u8 cycle_counter;
    bool_T is_data_valid;
    bool_T is_emergency_brake_imminent;
    bool_T is_emergency_brake_requested;
    bool_T is_torque_request_idl;
};

#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
/**
 * external operator data provided by AVP app outside LSMS.
 * \param[out] fun_out_vct_in a pointer to buffer holding external operator data
 */
extern void XDAPM_GetExtManCtrlData(struct VCTC_lat_lot_ctrl_input_S * const p_fun_out_vct_in);
#endif

#ifdef __cplusplus
}
#endif

#endif /* I_DAPM_F_V_H */
