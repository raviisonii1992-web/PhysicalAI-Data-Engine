#include "mefc_fcf_aes_dyn_v3_v5_eq6l.h"

void Decode_MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S(
    const u8* const data_ptr,
    struct MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S* const p_value,
    enum MEFC_CRC_check_state_E* const crc_status)
{
    si16 raw_decoding_si16;

    u16 raw_decoding_u16;

    p_value->FCF_AES_DYN_Element_CRC = (u32)(data_ptr[0]) | ((u32)(data_ptr[1]) << 8) | ((u32)(data_ptr[2]) << 16) | ((u32)(data_ptr[3]) << 24);
    raw_decoding_u16 = data_ptr[4] | (data_ptr[5] << 8);
    p_value->FCF_AES_DYN_ReqDecelEgo = (raw_decoding_u16 * 0.1f) - 12.8f;
    raw_decoding_u16 = data_ptr[6] | (data_ptr[7] << 8);
    p_value->FCF_AES_DYN_TarLatDisRgtNxtLnEgo = (raw_decoding_u16 * 0.01f) - 5.0f;
    raw_decoding_u16 = data_ptr[8] | (data_ptr[9] << 8);
    p_value->FCF_AES_DYN_TarLatDisLftNxtLnEgo = (raw_decoding_u16 * 0.01f) - 5.0f;
    raw_decoding_u16 = data_ptr[10] | (data_ptr[11] << 8);
    p_value->FCF_AES_DYN_TarLatDisToRgtNxtLn = (raw_decoding_u16 * 0.01f) - 5.0f;
    raw_decoding_u16 = data_ptr[12] | (data_ptr[13] << 8);
    p_value->FCF_AES_DYN_TarLatDisToLftNxtLn = (raw_decoding_u16 * 0.01f) - 5.0f;
    p_value->FCF_AES_DYN_LaneAvailable = (data_ptr[14] & 0x0F);
    p_value->Reserved_3 = (data_ptr[14] >> 4) | (data_ptr[15] << 4);
    raw_decoding_u16 = data_ptr[16] | (data_ptr[17] << 8);
    p_value->FCF_AES_DYN_FreePathNextLnRgt = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[18] | (data_ptr[19] << 8);
    p_value->FCF_AES_DYN_FreePathNextLnLft = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[20] | (data_ptr[21] << 8);
    p_value->FCF_AES_DYN_FreePathNextLnThr = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[22] | (data_ptr[23] << 8);
    p_value->FCF_AES_DYN_FreePathInLnRgt = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[24] | (data_ptr[25] << 8);
    p_value->FCF_AES_DYN_FreePathInLnLft = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[26] | (data_ptr[27] << 8);
    p_value->FCF_AES_DYN_FreePathInLnThr = raw_decoding_u16 * 0.1f;
    raw_decoding_u16 = data_ptr[28] | (data_ptr[29] << 8);
    p_value->FCF_AES_DYN_SteerOfsRgt = raw_decoding_u16 * 0.01f;
    raw_decoding_u16 = data_ptr[30] | (data_ptr[31] << 8);
    p_value->FCF_AES_DYN_SteerOfsLft = raw_decoding_u16 * 0.01f;
    raw_decoding_u16 = data_ptr[32] | (data_ptr[33] << 8);
    p_value->FCF_AES_DYN_TarLatDisToRgtLn = (raw_decoding_u16 * 0.01f) - 5.0f;
    raw_decoding_u16 = data_ptr[34] | (data_ptr[35] << 8);
    p_value->FCF_AES_DYN_TarLatDisToLftLn = (raw_decoding_u16 * 0.01f) - 5.0f;
    raw_decoding_u16 = data_ptr[36] | (data_ptr[37] << 8);
    p_value->FCF_AES_DYN_TarLatDisToRgtLnEgo = (raw_decoding_u16 * 0.01f) - 10.0f;
    raw_decoding_u16 = data_ptr[38] | (data_ptr[39] << 8);
    p_value->FCF_AES_DYN_TarLatDisToLftLnEgo = (raw_decoding_u16 * 0.01f) - 10.0f;
    p_value->FCF_AES_DYN_SteerAllowNextLn = (data_ptr[40] & 0x0F);
    p_value->FCF_AES_DYN_SteerAllowInLn = (data_ptr[40] >> 4);
    p_value->FCF_AES_DYN_TgtType = (data_ptr[41] & 0x0F);
    raw_decoding_u16 = (data_ptr[41] >> 4) | (data_ptr[42] << 4) | ((data_ptr[43] & 0x0F) << 12);
    p_value->FCF_AES_DYN_TTC = raw_decoding_u16 * 0.01f;
    p_value->Reserved_4 = (data_ptr[43] >> 4);
    p_value->FCF_AES_DYN_Alert = (u32)(data_ptr[44]) | ((u32)(data_ptr[45]) << 8) | ((u32)(data_ptr[46]) << 16) | ((u32)(data_ptr[47]) << 24);
    raw_decoding_u16 = data_ptr[48] | (data_ptr[49] << 8);
    p_value->FCF_AES_DYN_TTC_Thresh = raw_decoding_u16 * 0.01f;
    raw_decoding_si16 = data_ptr[50] | (data_ptr[51] << 8);
    p_value->FCF_AES_DYN_TargetDistance = (raw_decoding_si16 * 0.1f) - 1.0f;
    p_value->FCF_AES_DYN_TargetID = data_ptr[52];
    raw_decoding_u16 = data_ptr[53] | (data_ptr[54] << 8);
    p_value->FCF_AES_DYN_EgoEdgeLeftToLane = raw_decoding_u16 * 0.01f;
    p_value->Reserved_5 = data_ptr[55];
    raw_decoding_u16 = data_ptr[56] | (data_ptr[57] << 8);
    p_value->FCF_AES_DYN_EgoEdgeRightToLane = raw_decoding_u16 * 0.01f;
    raw_decoding_u16 = data_ptr[58] | (data_ptr[59] << 8);
    p_value->FCF_AES_DYN_EndFreePathLatDist = raw_decoding_u16 * 0.01f;

    /* Element's CRC validation */
    *crc_status = MEFC_ValidateCRC(&data_ptr[4], 56, p_value->FCF_AES_DYN_Element_CRC, *crc_status);
}

void Decode_MEFC_FCF_AES_DYN_v3_V5_EQ6L_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_FCF_AES_DYN_v3_V5_EQ6L_S* const p_value)
{
    u8 elm_idx;

    p_value->FCF_AES_DYN_Zero_Byte = data_ptr[0];
    p_value->FCF_AES_DYN_Protocol_Version = data_ptr[1];
    p_value->FCF_AES_DYN_Sync_ID = data_ptr[2];
    p_value->Reserved_1 = data_ptr[3];
    p_value->FCF_AES_DYN_Header_CRC = (u32)(data_ptr[4]) | ((u32)(data_ptr[5]) << 8) | ((u32)(data_ptr[6]) << 16) | ((u32)(data_ptr[7]) << 24);
    p_value->FCF_AES_DYN_Count = (data_ptr[8] & 0x0F);
    p_value->Reserved_2 = ((u32)(data_ptr[8]) >> 4) | ((u32)(data_ptr[9]) << 4) | ((u32)(data_ptr[10]) << 12) | ((u32)(data_ptr[11]) << 20);

    /* CRC validation */
    p_value->crc_status = MEFC_CRC_UNKNOWN;
    p_value->crc_status = MEFC_ValidateCRC(&data_ptr[8], 4, p_value->FCF_AES_DYN_Header_CRC, p_value->crc_status);

    const u16 max_elm = (msg_size - MEFC_FCF_AES_DYN_V3_V5_EQ6L_HEADER_SIZE) / MEFC_FCF_AES_DYN_V3_V5_EQ6L_ELEMENT_SIZE;
    for (elm_idx = 0; (elm_idx < 8) && (elm_idx < max_elm); elm_idx++)
    {
        const u16 ptr_elm_start_pos = MEFC_FCF_AES_DYN_V3_V5_EQ6L_HEADER_SIZE + (elm_idx * MEFC_FCF_AES_DYN_V3_V5_EQ6L_ELEMENT_SIZE);
        Decode_MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S(&data_ptr[ptr_elm_start_pos], &p_value->elements[elm_idx], &p_value->crc_status);
    }

    p_value->is_available = 1;
}

