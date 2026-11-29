#include "mefc_application_message_eq5_v31_v4_eq6l.h"

void Decode_MEFC_Application_Message_EQ5_Element_v31_V4_EQ6L_S(
    const u8* const data_ptr,
    struct MEFC_Application_Message_EQ5_Element_v31_V4_EQ6L_S* const p_value)
{
    p_value->APP_Cam_temperature_1 = data_ptr[0] | (data_ptr[1] << 8);
    p_value->APP_Cam_temperature_2 = data_ptr[2] | (data_ptr[3] << 8);
    p_value->APP_Cam_Video_Error_Flags_1 = (u32)(data_ptr[4]) | ((u32)(data_ptr[5]) << 8) | ((u32)(data_ptr[6]) << 16) | ((u32)(data_ptr[7]) << 24);
    p_value->APP_Cam_Video_Error_Flags_2 = (u32)(data_ptr[8]) | ((u32)(data_ptr[9]) << 8) | ((u32)(data_ptr[10]) << 16) | ((u32)(data_ptr[11]) << 24);
    p_value->APP_Cam_Link_state = data_ptr[12];
    p_value->APP_Cam_ID = data_ptr[13];
    p_value->APP_Cam_RESV1 = data_ptr[14] | (data_ptr[15] << 8);
    p_value->APP_Cam_RESV2 = (u32)(data_ptr[16]) | ((u32)(data_ptr[17]) << 8) | ((u32)(data_ptr[18]) << 16) | ((u32)(data_ptr[19]) << 24);
    p_value->APP_Cam_RESV3 = (u32)(data_ptr[20]) | ((u32)(data_ptr[21]) << 8) | ((u32)(data_ptr[22]) << 16) | ((u32)(data_ptr[23]) << 24);
    p_value->APP_Cam_RESV4 = (u32)(data_ptr[24]) | ((u32)(data_ptr[25]) << 8) | ((u32)(data_ptr[26]) << 16) | ((u32)(data_ptr[27]) << 24);
    p_value->APP_Cam_RESV5 = (u32)(data_ptr[28]) | ((u32)(data_ptr[29]) << 8) | ((u32)(data_ptr[30]) << 16) | ((u32)(data_ptr[31]) << 24);
}

void Decode_MEFC_Application_Message_EQ5_v31_V4_EQ6L_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Application_Message_EQ5_v31_V4_EQ6L_S* const p_value)
{
    u8 elm_idx;

    u32 crc_computed = CRC_INITSEED;

    u32 raw_decoding_u32;

    si16 raw_decoding_si16;

    p_value->APP_Zero_Byte = data_ptr[0];
    p_value->Application_Message_Version = data_ptr[1];
    p_value->APP_Main_State = data_ptr[2];
    p_value->APP_Sub_State = data_ptr[3];
    p_value->APP_Mode = (u32)(data_ptr[4]) | ((u32)(data_ptr[5]) << 8) | ((u32)(data_ptr[6]) << 16) | ((u32)(data_ptr[7]) << 24);
    p_value->APP_RESV0 = (u32)(data_ptr[8]) | ((u32)(data_ptr[9]) << 8) | ((u32)(data_ptr[10]) << 16) | ((u32)(data_ptr[11]) << 24);
    p_value->APP_EyeQ_Process_Index = (u32)(data_ptr[12]) | ((u32)(data_ptr[13]) << 8) | ((u32)(data_ptr[14]) << 16) | ((u32)(data_ptr[15]) << 24);
    p_value->APP_Cam_Grab_Timestamp = (u32)(data_ptr[16]) | ((u32)(data_ptr[17]) << 8) | ((u32)(data_ptr[18]) << 16) | ((u32)(data_ptr[19]) << 24);
    p_value->APP_EyeQ_Protocol_Timestamp = (u32)(data_ptr[20]) | ((u32)(data_ptr[21]) << 8) | ((u32)(data_ptr[22]) << 16) | ((u32)(data_ptr[23]) << 24);
    p_value->APP_Fatal_Error = data_ptr[24] | (data_ptr[25] << 8);
    p_value->APP_RESV1 = data_ptr[26] | (data_ptr[27] << 8);
    p_value->APP_Diagnostics_Bits = (u32)(data_ptr[28]) | ((u32)(data_ptr[29]) << 8) | ((u32)(data_ptr[30]) << 16) | ((u32)(data_ptr[31]) << 24);
    p_value->APP_Minor_Error = data_ptr[32] | (data_ptr[33] << 8);
    raw_decoding_si16 = data_ptr[34] | (data_ptr[35] << 8);
    p_value->APP_EyeQ_Temperature_1 = raw_decoding_si16 * 0.1f;
    raw_decoding_si16 = data_ptr[36] | (data_ptr[37] << 8);
    p_value->APP_EyeQ_Temperature_2 = raw_decoding_si16 * 0.1f;
    p_value->APP_Licensing_Status = data_ptr[38];
    p_value->APP_RESV3 = data_ptr[39];
    p_value->APP_Missing_IN_Signals_Error = data_ptr[40];
    p_value->APP_Consec_Miss_IN_SIG_Counter = data_ptr[41];
    p_value->APP_Brain_Drops_Counter = data_ptr[42] | (data_ptr[43] << 8);
    p_value->APP_SPI_Error_1 = (u32)(data_ptr[44]) | ((u32)(data_ptr[45]) << 8) | ((u32)(data_ptr[46]) << 16) | ((u32)(data_ptr[47]) << 24);
    p_value->APP_SPI_Bus_Load_Tx_1 = (u32)(data_ptr[48]) | ((u32)(data_ptr[49]) << 8) | ((u32)(data_ptr[50]) << 16) | ((u32)(data_ptr[51]) << 24);
    p_value->APP_SPI_Bus_Load_Rx_1 = (u32)(data_ptr[52]) | ((u32)(data_ptr[53]) << 8) | ((u32)(data_ptr[54]) << 16) | ((u32)(data_ptr[55]) << 24);
    p_value->APP_SPI_Retransmit_Tx_1 = (u32)(data_ptr[56]) | ((u32)(data_ptr[57]) << 8) | ((u32)(data_ptr[58]) << 16) | ((u32)(data_ptr[59]) << 24);
    p_value->APP_SPI_Error_2 = (u32)(data_ptr[60]) | ((u32)(data_ptr[61]) << 8) | ((u32)(data_ptr[62]) << 16) | ((u32)(data_ptr[63]) << 24);
    p_value->APP_SPI_Bus_Load_Tx_2 = (u32)(data_ptr[64]) | ((u32)(data_ptr[65]) << 8) | ((u32)(data_ptr[66]) << 16) | ((u32)(data_ptr[67]) << 24);
    p_value->APP_SPI_Bus_Load_Rx_2 = (u32)(data_ptr[68]) | ((u32)(data_ptr[69]) << 8) | ((u32)(data_ptr[70]) << 16) | ((u32)(data_ptr[71]) << 24);
    p_value->APP_SPI_Retransmit_Tx_2 = (u32)(data_ptr[72]) | ((u32)(data_ptr[73]) << 8) | ((u32)(data_ptr[74]) << 16) | ((u32)(data_ptr[75]) << 24);
    p_value->APP_Internal_DBG_Info = (u32)(data_ptr[76]) | ((u32)(data_ptr[77]) << 8) | ((u32)(data_ptr[78]) << 16) | ((u32)(data_ptr[79]) << 24);
    p_value->APP_EDR_Status = (u32)(data_ptr[80]) | ((u32)(data_ptr[81]) << 8) | ((u32)(data_ptr[82]) << 16) | ((u32)(data_ptr[83]) << 24);
    p_value->APP_Internal_Diag_bits = (u32)(data_ptr[84]) | ((u32)(data_ptr[85]) << 8) | ((u32)(data_ptr[86]) << 16) | ((u32)(data_ptr[87]) << 24);
    p_value->APP_RESV4 = data_ptr[88];
    p_value->APP_FE_OPTICAL_PATH_DEVICE_ID = data_ptr[89];
    p_value->APP_RESV5 = data_ptr[90];
    p_value->APP_Is_PDU_Seq_Id_Err = data_ptr[91];
    p_value->APP_Extended_SPI_Errors = data_ptr[92] | (data_ptr[93] << 8);
    p_value->APP_PDU_Seq_Id_Errs_Counter = data_ptr[94] | (data_ptr[95] << 8);
    p_value->APP_RESV6 = data_ptr[96] | (data_ptr[97] << 8);
    p_value->App_External_Video_Error = data_ptr[98] | (data_ptr[99] << 8);
    p_value->APP_Internal_Fatal_Error = (u32)(data_ptr[100]) | ((u32)(data_ptr[101]) << 8) | ((u32)(data_ptr[102]) << 16) | ((u32)(data_ptr[103]) << 24);
    p_value->App_Internal_Camera_Data = (u32)(data_ptr[104]) | ((u32)(data_ptr[105]) << 8) | ((u32)(data_ptr[106]) << 16) | ((u32)(data_ptr[107]) << 24);
    p_value->APP_TX_Pdu_Counter = (u32)(data_ptr[108]) | ((u32)(data_ptr[109]) << 8) | ((u32)(data_ptr[110]) << 16) | ((u32)(data_ptr[111]) << 24);
    p_value->APP_RX_Pdu_Counter = (u32)(data_ptr[112]) | ((u32)(data_ptr[113]) << 8) | ((u32)(data_ptr[114]) << 16) | ((u32)(data_ptr[115]) << 24);
    raw_decoding_u32 = (u32)(data_ptr[116]) | ((u32)(data_ptr[117]) << 8) | ((u32)(data_ptr[118]) << 16) | ((u32)(data_ptr[119]) << 24);
    memcpy(&p_value->APP_Temperature_DDR_ch0 , &raw_decoding_u32 , 4);
    raw_decoding_u32 = (u32)(data_ptr[120]) | ((u32)(data_ptr[121]) << 8) | ((u32)(data_ptr[122]) << 16) | ((u32)(data_ptr[123]) << 24);
    memcpy(&p_value->APP_Temperature_DDR_ch1 , &raw_decoding_u32 , 4);
    p_value->APP_RESV9 = (u32)(data_ptr[124]) | ((u32)(data_ptr[125]) << 8) | ((u32)(data_ptr[126]) << 16) | ((u32)(data_ptr[127]) << 24);
    p_value->APP_RESV10 = (u32)(data_ptr[128]) | ((u32)(data_ptr[129]) << 8) | ((u32)(data_ptr[130]) << 16) | ((u32)(data_ptr[131]) << 24);
    p_value->APP_RESV11 = (u32)(data_ptr[132]) | ((u32)(data_ptr[133]) << 8) | ((u32)(data_ptr[134]) << 16) | ((u32)(data_ptr[135]) << 24);
    p_value->APP_RESV12 = (u32)(data_ptr[136]) | ((u32)(data_ptr[137]) << 8) | ((u32)(data_ptr[138]) << 16) | ((u32)(data_ptr[139]) << 24);
    p_value->APP_RESV13 = (u32)(data_ptr[140]) | ((u32)(data_ptr[141]) << 8) | ((u32)(data_ptr[142]) << 16) | ((u32)(data_ptr[143]) << 24);
    p_value->APP_CRC32 = (u32)(data_ptr[144]) | ((u32)(data_ptr[145]) << 8) | ((u32)(data_ptr[146]) << 16) | ((u32)(data_ptr[147]) << 24);
    p_value->APP_Valid_Cameras = (u32)(data_ptr[148]) | ((u32)(data_ptr[149]) << 8) | ((u32)(data_ptr[150]) << 16) | ((u32)(data_ptr[151]) << 24);

    /* Compute CRC on header data excluding crc bytes */
    crc_computed = MEFC_Get_Crc(&data_ptr[0], 144, crc_computed);
    crc_computed = MEFC_Get_Crc(&data_ptr[148], 4, crc_computed);

    const u16 max_elm = (msg_size - MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_HEADER_SIZE) / MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_ELEMENT_SIZE;
    for (elm_idx = 0; (elm_idx < 11) && (elm_idx < max_elm); elm_idx++)
    {
        const u16 ptr_elm_start_pos = MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_HEADER_SIZE + (elm_idx * MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_ELEMENT_SIZE);
        if ((1 << elm_idx) & p_value->APP_Valid_Cameras)
        {
            Decode_MEFC_Application_Message_EQ5_Element_v31_V4_EQ6L_S(&data_ptr[ptr_elm_start_pos], &p_value->elements[elm_idx]);
            crc_computed = MEFC_Get_Crc(&data_ptr[ptr_elm_start_pos], MEFC_APPLICATION_MESSAGE_EQ5_V31_V4_EQ6L_ELEMENT_SIZE, crc_computed);
        }
        else
            (void) memset(&p_value->elements[elm_idx], 0, sizeof(struct MEFC_Application_Message_EQ5_Element_v31_V4_EQ6L_S));
    }

    /* CRC validation */
    p_value->crc_status = MEFC_CRC_UNKNOWN;
    p_value->crc_status = MEFC_ValidateCRC_Computed(p_value->APP_CRC32, crc_computed, p_value->crc_status);

    p_value->is_available = 1;
}

