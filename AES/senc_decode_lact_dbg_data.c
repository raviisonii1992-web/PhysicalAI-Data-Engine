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

/** \file senc_decode_lact_dbg_data.c
 * \ingroup BDEC
 * \brief Auto Generated Header to decode struct LACT_dbg_data_S.
 *
 * This file was generated automatically. Do not change it manually!
 *
 * Source:    senc_decode_lact_dbg_data.c
 * Architect: -
 * Owner:     -
 * User:      -
 * Date:      -
 *
 */

#include "dassert.h"
#include "dstdint.h"
#include "dstdbool.h"
#include "dstring.h"

#include "tmp_pdf.h"

#include "senc_decode_lact_dbg_data.h"



u32 SENC_DecodeLactDbgData(struct LACT_dbg_data_S *data, const u8 bytebuffer[], u32 maxlength)
{
    u32 bufferlength;
    u32 csize;

    assert(sizeof(si16) == (2));
    assert(sizeof(u16) == (2));
    assert(sizeof(u32) == (4));
    assert(sizeof(u8) == (1));

    bufferlength = 0U;

    /* Following code is based on: */
    /*  optimize bool = False */
    /*  optimize enum = False */
    
    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_swa_open_loop_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_swa_cmd_out_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_swa_intstraight_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_precontrol_torque_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_haptic_info_torque_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_control_torque_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lact_torque_request_out_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_pos_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_cap_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_intcurv_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_ffwd_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_yawrate_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lc_swa_rbanking_term_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_ffwd_d_term_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_ffwd_p_term_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_p_term_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_d_term_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_i_term_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->swa_unfilt_cmd_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->swa_ay_limit_100th_deg, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->llc_control_torque_raw_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->out_control_torque_filt_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(si16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->out_torque_request_raw_mnm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->dyn_understeer_gradient_1000th, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u16);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->lcs_ratio_up_rate_limit_100th_ps, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->out_torque_based_ratio_perc, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->applied_pos_err_limit_cm, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    csize = sizeof(u8);
    assert((bufferlength + csize) <= maxlength);
    (void)memcpy(&data->applied_cap_err_limit_mrad, &bytebuffer[bufferlength], csize);
    bufferlength += csize;

    return bufferlength;
}
