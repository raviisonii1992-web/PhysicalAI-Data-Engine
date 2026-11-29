#include "mefc_application_message_v22_v1_eq4.h"

void Decode_MEFC_Application_Message_v22_V1_EQ4_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Application_Message_v22_V1_EQ4_S* const p_value)
{
    u32 crc_computed = CRC_INITSEED;

    p_value->APP_Zero_Byte = data_ptr[0];
    p_value->Application_Message_Version = data_ptr[1];
    p_value->APP_Main_State = data_ptr[2];
    p_value->APP_Sub_State = data_ptr[3];
    p_value->APP_EyeQ_Process_Index = (u32)(data_ptr[4]) | ((u32)(data_ptr[5]) << 8) | ((u32)(data_ptr[6]) << 16) | ((u32)(data_ptr[7]) << 24);
    p_value->APP_EyeQ_Timestamp = (u32)(data_ptr[8]) | ((u32)(data_ptr[9]) << 8) | ((u32)(data_ptr[10]) << 16) | ((u32)(data_ptr[11]) << 24);
    p_value->APP_EyeQ_Current_Timestamp = (u32)(data_ptr[12]) | ((u32)(data_ptr[13]) << 8) | ((u32)(data_ptr[14]) << 16) | ((u32)(data_ptr[15]) << 24);
    p_value->APP_Diagnostics_part_1 = data_ptr[16] | (data_ptr[17] << 8);
    p_value->APP_Diagnostics_part_2 = data_ptr[18] | (data_ptr[19] << 8);
    p_value->APP_Fatal_Error = data_ptr[20];
    p_value->APP_RSRV_1 = data_ptr[21];
    p_value->APP_Minor_Error = data_ptr[22] | (data_ptr[23] << 8);
    p_value->APP_EyeQTemperature1 = data_ptr[24] | (data_ptr[25] << 8);
    p_value->APP_EyeQTemperature2 = data_ptr[26] | (data_ptr[27] << 8);
    p_value->APP_Temperature_DDR = data_ptr[28];
    p_value->APP_RSRV_2 = data_ptr[29];
    p_value->APP_External_Video_Error = data_ptr[30] | (data_ptr[31] << 8);
    p_value->APP_RSRV_4 = data_ptr[32];
    p_value->APP_spiErrors = data_ptr[33];
    p_value->APP_Valid_second_cam_temp_info = data_ptr[34];
    p_value->APP_Valid_cameras_information = data_ptr[35];
    p_value->APP_Camera1_temperature_1 = data_ptr[36];
    p_value->APP_Camera2_temperature_1 = data_ptr[37];
    p_value->APP_Camera3_temperature_1 = data_ptr[38];
    p_value->APP_Camera1_temperature_2 = data_ptr[39];
    p_value->APP_Camera2_temperature_2 = data_ptr[40];
    p_value->APP_Camera3_temperature_2 = data_ptr[41];
    p_value->APP_RSRV_5 = data_ptr[42];
    p_value->APP_RSRV_6 = data_ptr[43];
    p_value->APP_RSRV_7 = data_ptr[44];
    p_value->APP_RSRV_8 = data_ptr[45];
    p_value->APP_RSRV_9 = data_ptr[46];
    p_value->APP_EDR_Status = data_ptr[47];
    p_value->APP_FE_OPTICAL_PATH_DEVICE_ID = data_ptr[48];
    p_value->APP_Extended_SPI_Errors = data_ptr[49];
    p_value->APP_ZQ_Cal_internal_diag1 = data_ptr[50];
    p_value->APP_ZQ_Cal_internal_diag2 = data_ptr[51];
    p_value->APP_Camera1_VideoErrorFlags_pt1 = (u32)(data_ptr[52]) | ((u32)(data_ptr[53]) << 8) | ((u32)(data_ptr[54]) << 16) | ((u32)(data_ptr[55]) << 24);
    p_value->APP_Camera2_VideoErrorFlags_pt1 = (u32)(data_ptr[56]) | ((u32)(data_ptr[57]) << 8) | ((u32)(data_ptr[58]) << 16) | ((u32)(data_ptr[59]) << 24);
    p_value->APP_Camera3_VideoErrorFlags_pt1 = (u32)(data_ptr[60]) | ((u32)(data_ptr[61]) << 8) | ((u32)(data_ptr[62]) << 16) | ((u32)(data_ptr[63]) << 24);
    p_value->APP_Brain_drops_counter = (u32)(data_ptr[64]) | ((u32)(data_ptr[65]) << 8) | ((u32)(data_ptr[66]) << 16) | ((u32)(data_ptr[67]) << 24);
    p_value->APP_appMode = (u32)(data_ptr[68]) | ((u32)(data_ptr[69]) << 8) | ((u32)(data_ptr[70]) << 16) | ((u32)(data_ptr[71]) << 24);
    p_value->APP_Application_version = (u32)(data_ptr[72]) | ((u32)(data_ptr[73]) << 8) | ((u32)(data_ptr[74]) << 16) | ((u32)(data_ptr[75]) << 24);
    p_value->APP_Internal_Camera_Data = (u32)(data_ptr[76]) | ((u32)(data_ptr[77]) << 8) | ((u32)(data_ptr[78]) << 16) | ((u32)(data_ptr[79]) << 24);
    p_value->APP_RSRV_10 = (u32)(data_ptr[80]) | ((u32)(data_ptr[81]) << 8) | ((u32)(data_ptr[82]) << 16) | ((u32)(data_ptr[83]) << 24);
    p_value->APP_Camera1_VideoErrorFlags_pt2 = (u32)(data_ptr[84]) | ((u32)(data_ptr[85]) << 8) | ((u32)(data_ptr[86]) << 16) | ((u32)(data_ptr[87]) << 24);
    p_value->APP_Camera2_VideoErrorFlags_pt2 = (u32)(data_ptr[88]) | ((u32)(data_ptr[89]) << 8) | ((u32)(data_ptr[90]) << 16) | ((u32)(data_ptr[91]) << 24);
    p_value->APP_Camera3_VideoErrorFlags_pt2 = (u32)(data_ptr[92]) | ((u32)(data_ptr[93]) << 8) | ((u32)(data_ptr[94]) << 16) | ((u32)(data_ptr[95]) << 24);
    p_value->APP_SPI_Bus_Load_Tx = (u32)(data_ptr[96]) | ((u32)(data_ptr[97]) << 8) | ((u32)(data_ptr[98]) << 16) | ((u32)(data_ptr[99]) << 24);
    p_value->APP_SPI_Bus_Load_Rx = (u32)(data_ptr[100]) | ((u32)(data_ptr[101]) << 8) | ((u32)(data_ptr[102]) << 16) | ((u32)(data_ptr[103]) << 24);
    p_value->APP_SPI_Retransmit_Tx = (u32)(data_ptr[104]) | ((u32)(data_ptr[105]) << 8) | ((u32)(data_ptr[106]) << 16) | ((u32)(data_ptr[107]) << 24);
    p_value->APP_Internal_Fatal_Error = (u32)(data_ptr[108]) | ((u32)(data_ptr[109]) << 8) | ((u32)(data_ptr[110]) << 16) | ((u32)(data_ptr[111]) << 24);
    p_value->APP_CRC32 = (u32)(data_ptr[112]) | ((u32)(data_ptr[113]) << 8) | ((u32)(data_ptr[114]) << 16) | ((u32)(data_ptr[115]) << 24);

    /* Compute CRC on header data excluding crc bytes */
    crc_computed = MEFC_Get_Crc(&data_ptr[0], 112, crc_computed);
    /* CRC validation */
    p_value->crc_status = MEFC_CRC_UNKNOWN;
    p_value->crc_status = MEFC_ValidateCRC_Computed(p_value->APP_CRC32, crc_computed, p_value->crc_status);

    p_value->is_available = 1;
}

