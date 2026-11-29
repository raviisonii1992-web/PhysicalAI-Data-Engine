#include "dstdint.h"
#include "dassert.h"
#include "dstring.h"
#include "tmp_pdf.h"

#include "serl_dstd.h"
#include "serl_ads_data_ids.h"

#include "serl_ads_lact_dbg.h"



void SA_Dec_struct_LACT_dbg_data_S(
    const u8* const p,
    u32* const p_pos,
    struct LACT_dbg_data_S* const p_value)
{
    p_value->lact_swa_open_loop_100th_deg = Decode_si16(p, p_pos);
    p_value->lact_swa_cmd_out_100th_deg = Decode_si16(p, p_pos);
    p_value->lact_swa_intstraight_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lact_precontrol_torque_mnm = Decode_si16(p, p_pos);
    p_value->lact_haptic_info_torque_mnm = Decode_si16(p, p_pos);
    p_value->lact_control_torque_mnm = Decode_si16(p, p_pos);
    p_value->lact_torque_request_out_mnm = Decode_si16(p, p_pos);
    p_value->lc_swa_pos_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lc_swa_cap_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lc_swa_intcurv_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lc_swa_ffwd_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lc_swa_yawrate_term_100th_deg = Decode_si16(p, p_pos);
    p_value->lc_swa_rbanking_term_100th_deg = Decode_si16(p, p_pos);
    p_value->llc_ffwd_d_term_mnm = Decode_si16(p, p_pos);
    p_value->llc_ffwd_p_term_mnm = Decode_si16(p, p_pos);
    p_value->llc_p_term_mnm = Decode_si16(p, p_pos);
    p_value->llc_d_term_mnm = Decode_si16(p, p_pos);
    p_value->llc_i_term_mnm = Decode_si16(p, p_pos);
    p_value->swa_unfilt_cmd_100th_deg = Decode_si16(p, p_pos);
    p_value->swa_ay_limit_100th_deg = Decode_si16(p, p_pos);
    p_value->llc_control_torque_raw_mnm = Decode_si16(p, p_pos);
    p_value->out_control_torque_filt_mnm = Decode_si16(p, p_pos);
    p_value->out_torque_request_raw_mnm = Decode_si16(p, p_pos);
    p_value->dyn_understeer_gradient_1000th = Decode_u16(p, p_pos);
    p_value->lcs_ratio_up_rate_limit_100th_ps = Decode_u16(p, p_pos);
    p_value->out_torque_based_ratio_perc = Decode_u8(p, p_pos);
    p_value->applied_pos_err_limit_cm = Decode_u8(p, p_pos);
    p_value->applied_cap_err_limit_mrad = Decode_u8(p, p_pos);
}

void SA_Enc_struct_LACT_dbg_data_S(
    u8* const p,
    u32* const p_pos,
    const struct LACT_dbg_data_S* const p_value)
{
    Encode_si16(p, p_pos, p_value->lact_swa_open_loop_100th_deg);
    Encode_si16(p, p_pos, p_value->lact_swa_cmd_out_100th_deg);
    Encode_si16(p, p_pos, p_value->lact_swa_intstraight_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lact_precontrol_torque_mnm);
    Encode_si16(p, p_pos, p_value->lact_haptic_info_torque_mnm);
    Encode_si16(p, p_pos, p_value->lact_control_torque_mnm);
    Encode_si16(p, p_pos, p_value->lact_torque_request_out_mnm);
    Encode_si16(p, p_pos, p_value->lc_swa_pos_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lc_swa_cap_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lc_swa_intcurv_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lc_swa_ffwd_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lc_swa_yawrate_term_100th_deg);
    Encode_si16(p, p_pos, p_value->lc_swa_rbanking_term_100th_deg);
    Encode_si16(p, p_pos, p_value->llc_ffwd_d_term_mnm);
    Encode_si16(p, p_pos, p_value->llc_ffwd_p_term_mnm);
    Encode_si16(p, p_pos, p_value->llc_p_term_mnm);
    Encode_si16(p, p_pos, p_value->llc_d_term_mnm);
    Encode_si16(p, p_pos, p_value->llc_i_term_mnm);
    Encode_si16(p, p_pos, p_value->swa_unfilt_cmd_100th_deg);
    Encode_si16(p, p_pos, p_value->swa_ay_limit_100th_deg);
    Encode_si16(p, p_pos, p_value->llc_control_torque_raw_mnm);
    Encode_si16(p, p_pos, p_value->out_control_torque_filt_mnm);
    Encode_si16(p, p_pos, p_value->out_torque_request_raw_mnm);
    Encode_u16(p, p_pos, p_value->dyn_understeer_gradient_1000th);
    Encode_u16(p, p_pos, p_value->lcs_ratio_up_rate_limit_100th_ps);
    Encode_u8(p, p_pos, p_value->out_torque_based_ratio_perc);
    Encode_u8(p, p_pos, p_value->applied_pos_err_limit_cm);
    Encode_u8(p, p_pos, p_value->applied_cap_err_limit_mrad);
}


/* Encode function for LACT_dbg_data_S */
u32 SERL_ADS_EncodeStruct_LACT_dbg_data_S(
    u8* const byteArray,
    const u32 byteArrayLength,
    const struct LACT_dbg_data_S* const p_value)
{
    u32 pos = 0;
    if (byteArrayLength >= SERL_ADS_LACT_DBG_DATA_S_SIZE)
    {
        u32 tmpPos = 2U;
        Encode_u16( byteArray, &pos, SERL_ADS_ID_LACT_DBG_DATA_S.id );
        pos = 4U;
        Encode_u8( byteArray, &pos, SERL_ADS_ID_LACT_DBG_DATA_S.version );
        if(SERL_ADS_LACT_DBG_DATA_S_SIZE >= U16_MAX)
        {
            pos += 4U;
        }
        SA_Enc_struct_LACT_dbg_data_S(byteArray, &pos, p_value);

        if(SERL_ADS_LACT_DBG_DATA_S_SIZE >= U16_MAX)
        {
            Encode_u16( byteArray, &tmpPos, U16_MAX );
            tmpPos = 5U;
            Encode_u32( byteArray, &tmpPos, pos );
        }
        else
        {
            Encode_u16( byteArray, &tmpPos, (u16)pos );
        }
        _ASSERT((pos <= byteArrayLength) && (pos <= SERL_ADS_LACT_DBG_DATA_S_SIZE));
    }
    else
    {
        _ASSERT(FALSE); /* Not enough space */
    }
    return pos;
}


/* Decode function for LACT_dbg_data_S */
u32 SERL_ADS_DecodeStruct_LACT_dbg_data_S(
    const u8* const byteArray,
    const u32 byteArrayLength,
    struct LACT_dbg_data_S* const p_value)
{
    struct serl_header_S serl_header = {0, 0, 0};
    u32 pos = 0;
    bool_T decode_result;

    decode_result = DecodeSerlHeader(&serl_header, byteArray, &pos, byteArrayLength);
    if ((decode_result == TRUE) && (SERL_ADS_ID_LACT_DBG_DATA_S.version == serl_header.version))
    {
        SA_Dec_struct_LACT_dbg_data_S(byteArray, &pos, p_value);
        _ASSERT(pos <= byteArrayLength);

    }
    else
    {
        _ASSERT(FALSE); /* Unable to parse header or version of SERL item incorrect */
    }
    return pos;
}

