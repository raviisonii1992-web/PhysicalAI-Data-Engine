#ifndef I_MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_H
#define I_MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_H

#include "dstdint.h"
#include "dfloat.h"

#include "mefc_common.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_VERSION_BYTE 1
#define MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_SIZE_MAX 116

struct MEFC_Application_Message_v27_V3_EQ4_S
{
    /* Bit offset: 0
       Length: 8 bits
       Range: 0 to 0 NA
    */
    u8 APP_Zero_Byte;

    /* Bit offset: 8
       Length: 8 bits
       Value description:
           27
       Range: 27 to 27 version
    */
    u8 Application_Message_Version;

    /* Bit offset: 16
       Length: 8 bits
       Value description:
           0=UNKNOWN
           1=See Project specific BPP documentation
       Range: 0 to 255 NA
       Description:
           Application main state.
    */
    u8 APP_Main_State;

    /* Bit offset: 24
       Length: 8 bits
       Value description:
           See Project specific BPP documentation
           Examples:
           SPTAC_READY_CLOSE  etc.
       Range: 0 to 255 NA
       Description:
           Application sub-state.
    */
    u8 APP_Sub_State;

    /* Bit offset: 32
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           TAPI frame ID. Used for syncronization with algorithmic output.
    */
    u32 APP_EyeQ_Process_Index;

    /* Bit offset: 64
       Length: 32 bits
       Range: 0 to 4294967295 ms
       Description:
           Time since init of the camera
    */
    u32 APP_EyeQ_Timestamp;

    /* Bit offset: 96
       Length: 32 bits
       Range: 0 to 4294967295 ms
       Description:
           Time since init of the EyeQ
    */
    u32 APP_EyeQ_Current_Timestamp;

    /* Bit offset: 128
       Length: 16 bits
       Value description:
           See description in 'Application_Diagnostics_EQ4' tab.
       Range: 0 to 65535 BITWIZE
       Description:
           Application Diagnostics (first short)
    */
    u16 APP_Diagnostics_part_1;

    /* Bit offset: 144
       Length: 16 bits
       Value description:
           See description in 'Application_Diagnostics_EQ4' tab.
       Range: 0 to 65535 BITWIZE
       Description:
           Application Diagnostics (second short)
    */
    u16 APP_Diagnostics_part_2;

    /* Bit offset: 160
       Length: 8 bits
       Value description:
           0=APP_OK
           10=APP_FS_ERROR
           11=APP_CONFIGURATION_ERROR
           20=APP_INIT_FAILED
           21=APP_INIT_CAMERA_INIT
           22=APP_INIT_CAMERA_EEPROM
           23=APP_INIT_CAMERA_SER_CONNECTIVITY
           24=APP_INIT_CAMERA_SENSOR_ID_MISMATCH
           30=ASIL_CAMERA_ERROR
           40=APP_CODING_FROM_FLASH_FAILED
           41=APP_INIT_FROM_FLASH_FAILED
           50=APP_I2C_VIDEO_GRAB_FAILED
           52=APP_I2C_TIMEOUT_ERROR
           70=APP_PATTERN_TEST
           80=APP_CAM_PARAMS_CCFT_CRC_FAILED
           81=PLL_COMPARISON_ERROR
           82=APP_CPS_STL_FAILED
           83=APP_DDR_DRIFT_COMPARISON_FAILED
           90=PV_GENERAL_ERROR
           127=APP_GVPU_STATE_TERMINAL
           129=EDR_WROTE_TO_FLASH
           140=DIAGNOSTICS_ASIL_FAILED
           230=MISSING_WHEEL_RADII_ERR
           231=MISSING_TICK_SIZE_ERR
           232=GENERIC_BRAIN_FATAL_ERROR
       Description:
           None rcoverable EyeQ error. Algorithmic processing is halted and only application message is sent. Recovery possible only after a reset. 
           Note - value zero means that there is no error.
    */
    u8 APP_Fatal_Error;

    /* Bit offset: 168
       Length: 8 bits
       Value description:
           0=INACTIVE
           1=ACTIVE_LICENSE
           2=DEFAULT_LICENSE
           255=GENERAL_ERROR
       Description:
           Licensing status - not implemented yet.
    */
    u8 APP_Licensing_Status;

    /* Bit offset: 176
       Length: 16 bits
       Value description:
           0=BM_OK
           1=BM_ERROR
           5001=BM_EM_ERROR
           5002=BM_EM_ERR_FAILED_LOAD_SETTING
           5003=BM_EM_ERR_FAILED_LOAD_REGISTRY
           5004=BM_EM_ERR_FAILED_INIT_REGISTRY
           5005=BM_EM_ERR_FAILED_INIT
           5006=BM_EM_ERR_FAILED_INIT_BB
           5007=BM_EM_ERR_FAILED_INIT_BB_REG
           5008=BM_EM_ERR_FAILED_OPEN_BLACKBOX
           5009=BM_EM_ERR_FAILED_INIT_EP
           5010=BM_EM_ERR_FAILED_POST_INIT_EP
           5011=BM_EM_ERR_FAILED_INIT_CREATE_LOGGER
           5012=BM_EM_ERR_FAILED_INIT_IL
           5013=BM_EM_ERR_FAILED_CHECK_REG_VERSIONS
           5014=BM_EM_ERR_FAILED_NB_OPERATION
           5015=BM_EM_ERR_FAILED_RECREATE_REGISTRY
           5016=BM_EM_ERR_IMAGE_EXPOSURE_NOT_FOUND
       Description:
           BPP Minor error. 
           A non fatal error reported from one of EyeQ components. In this case, EyeQ main processing loop continues running as usual.
           
           NOTE: For now mapped only to EDR errors.
    */
    u16 APP_Minor_Error;

    /* Bit offset: 192
       Length: 16 bits
       Range: -128 to 127 deg
       Description:
           The temperature of the EyeQ (first sensor)
    */
    si16 APP_EyeQTemperature1;

    /* Bit offset: 208
       Length: 16 bits
       Range: -128 to 127 deg
       Description:
           The temperature of the EyeQ (second sensor)
    */
    si16 APP_EyeQTemperature2;

    /* Bit offset: 224
       Length: 8 bits
       Value description:
           -1=TEMP_ERROR
           0=RANGE_OK
           1=BELOW_SPEC
           2=ABOVE_SPEC
           3=ABOVE_85C
           4=TEMP_EVEN_COLDER
           5=TEMP_COOL
           6=TEMP_RANGE_WARM
           7=TEMP_RANGE_EVEN_WARMER
       Description:
           DDR Temperture range enumeration.
           More information on BPP-base-communication-protocol.doc
    */
    si8 APP_Temperature_DDR;

    /* Bit offset: 232
       Length: 8 bits
       Range: 0 to 255 NA
    */
    u8 APP_RSRV_2;

    /* Bit offset: 240
       Length: 16 bits
       Value description:
           0x0=NO_ERROR
           0x620=ASIL_TEMPRATURE_UNDER
           0x621=ASIL_TEMPRATURE_OVER
           0x622=ASIL_VOLTAGE_1_2_UNDER
           0x623=ASIL_VOLTAGE_1_2_OVER
           0x624=ASIL_VOLTAGE_1_8_UNDER
           0x625=ASIL_VOLTAGE_1_8_OVER
           0x626=ASIL_VOLTAGE_2_8_UNDER
           0x627=ASIL_VOLTAGE_2_8_OVER
       Description:
           Error that extend the fatal error, in case of fatal error of a camera.
    */
    u16 APP_External_Video_Error;

    /* Bit offset: 256
       Length: 8 bits
       Range: 0 to 255 NA
    */
    u8 APP_RSRV_4;

    /* Bit offset: 264
       Length: 8 bits
       Value description:
           0=(BIT_0)CRC
           1=(BIT_1)SPI_CRC_CONTINUOUS_BIT
           2=(BIT_2)SPI_SEQ_BIT
           3=(BIT_3)SPI_SEQ_CONTINUOUS_BIT
       Range: 0 to 255 BITWIZE
       Description:
           This byte represents the SPI communication layer status.
           
           A nonzero value of any bit in the SPI status indicates an SPI issue. Note that once set, the bits will not be cleared in the next frames:
           
           bit-0: SPI_CRC_BIT - CRC error occurred.
           bit-1: SPI_CRC_CONTINUOUS_BIT - 3 consecutive CRC errors occurred.
           bit-2: SPI_SEQ_BIT - sequence error occurred.
           bit-3: SPI_SEQ_CONTINUOUS_BIT - 3 consecutive sequence errors occurred.
           Bits 4-7: Reserved.
    */
    u8 APP_spiErrors;

    /* Bit offset: 272
       Length: 8 bits
       Value description:
           0=(BIT_0)VALID
       Range: 0 to 255 BITWIZE
       Description:
           The supported camera's second temperature . Each supported Camera will have it's bit on.
           0=Not Valid, 1- Valid.
    */
    u8 APP_Valid_second_cam_temp_info;

    /* Bit offset: 280
       Length: 8 bits
       Value description:
           0=(BIT_0)VALID
       Range: 0 to 255 BITWIZE
       Description:
           The supported cameras . Each supported Camera will have it's bit on.
           0=Not Valid, 1- Valid
    */
    u8 APP_Valid_cameras_information;

    /* Bit offset: 288
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           Camera1 temperature. Note that 127 is the maximal reported value, even if the actual temperature is higher.
    */
    si8 APP_Camera1_temperature_1;

    /* Bit offset: 296
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           As described for camera1
    */
    si8 APP_Camera2_temperature_1;

    /* Bit offset: 304
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           As described for camera1
    */
    si8 APP_Camera3_temperature_1;

    /* Bit offset: 312
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           Camera1 temperature second sensor. Note that 127 is the maximal reported value, even if the actual temperature is higher.
    */
    si8 APP_Camera1_temperature_2;

    /* Bit offset: 320
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           As described for camera1
    */
    si8 APP_Camera2_temperature_2;

    /* Bit offset: 328
       Length: 8 bits
       Range: -128 to 127 deg
       Description:
           As described for camera1
    */
    si8 APP_Camera3_temperature_2;

    /* Bit offset: 336
       Length: 8 bits
       Range: -128 to 127 NA
    */
    si8 APP_RSRV_5;

    /* Bit offset: 344
       Length: 8 bits
       Range: -128 to 127 NA
    */
    si8 APP_RSRV_6;

    /* Bit offset: 352
       Length: 8 bits
       Range: -128 to 127 NA
    */
    si8 APP_RSRV_7;

    /* Bit offset: 360
       Length: 8 bits
       Range: -128 to 127 NA
    */
    si8 APP_RSRV_8;

    /* Bit offset: 368
       Length: 8 bits
       Range: -128 to 127 NA
    */
    si8 APP_RSRV_9;

    /* Bit offset: 376
       Length: 8 bits
       Value description:
           0=PS_EDR_INACTIVE
           1=PS_ALWAYS_DUMP
           2=PS_EXECUTE_PENDING
           3=PS_EXECUTE_PROCESSING
           4=PS_EXECUTE_DONE
           100=PS_ERROR_LB_NOT_FOUND
           101=PS_ERROR_MANAGER_NOT_FOUND
           102=PS_INIT_NOT_CALLED
           103=PS_FAILED_TO_START_THREAD
       Description:
           EDR Status. Generally, 0 means that the EDR is inactive, 1-99 means EDR is active and 100 and above, there was an error in the EDR. This signal relevant to enhanced EDR only.
    */
    si8 APP_EDR_Status;

    /* Bit offset: 384
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           The ID of the sensor device that have fatal error. This will indicate only if a fatal error raised.
           For EEPROM and SENSOR_MISMATCH fatal errors, it will be per link, and for other fatal errors it will be documented in BPP document in case that it supported.
    */
    u8 APP_FE_OPTICAL_PATH_DEVICE_ID;

    /* Bit offset: 392
       Length: 8 bits
       Value description:
           0=(0)SPI_LOGGING_ERROR_BIT
           1=(1)SPI_QUEUE_ERROR_BIT
           2=(2)SPI_RESERVED_ERROR_BIT
           3=(3)SPI_BAD_SIZE_ERROR_BIT
           4=(4)SPI_SEQ_ERROR_BIT
           5=(5)SPI_MISSING_FRAMES_ERROR_BIT
           6=(6)SPI_HEADERS_ERROR_BIT
           7=(7)SPI_NO_FREE_BUFFERS_ERROR_BIT
       Range: 0 to 255 BITWIZE
       Description:
           More errors of the SPI
    */
    u8 APP_Extended_SPI_Errors;

    /* Bit offset: 400
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           For ME / EQ  internal use only
    */
    u8 APP_ZQ_Cal_internal_diag1;

    /* Bit offset: 408
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           For ME / EQ  internal use only
    */
    u8 APP_ZQ_Cal_internal_diag2;

    /* Bit offset: 416
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera1_VideoErrorFlags_pt1;

    /* Bit offset: 448
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera2_VideoErrorFlags_pt1;

    /* Bit offset: 480
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera3_VideoErrorFlags_pt1;

    /* Bit offset: 512
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           The total number of brain drops
    */
    u32 APP_Brain_drops_counter;

    /* Bit offset: 544
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The app mode that configured in the FFS - for ME / EQ  internal use only
    */
    u32 APP_appMode;

    /* Bit offset: 576
       Length: 32 bits
       Range: 0 to 4294967295 NA
    */
    u32 APP_RSRV_10;

    /* Bit offset: 608
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           For ME / EQ  internal use only
    */
    u32 APP_Internal_Camera_Data;

    /* Bit offset: 640
       Length: 32 bits
       Range: 0 to 4294967295 NA
    */
    u32 APP_RSRV_11;

    /* Bit offset: 672
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera1_VideoErrorFlags_pt2;

    /* Bit offset: 704
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera2_VideoErrorFlags_pt2;

    /* Bit offset: 736
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag
    */
    u32 APP_Camera3_VideoErrorFlags_pt2;

    /* Bit offset: 768
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes transmitted by EyeQ over SPI since the last application message
    */
    u32 APP_SPI_Bus_Load_Tx;

    /* Bit offset: 800
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes received by EyeQ over SPI since the last application message
    */
    u32 APP_SPI_Bus_Load_Rx;

    /* Bit offset: 832
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes retransmitted by EyeQ over SPI since the last application message
    */
    u32 APP_SPI_Retransmit_Tx;

    /* Bit offset: 864
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           For ME / EQ  internal use only
    */
    u32 APP_Internal_Fatal_Error;

    /* Bit offset: 896
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The range of the CRC is whole the message not include the App_CRC32 it self.
    */
    u32 APP_CRC32;

    /* Flag that determines whether this item was received */
    u8 is_available;
    /* Enum indicating the state of the signal crc 
       Value description:
         0=MEFC_CRC_UNKNOWN
         1=MEFC_CRC_CORRECT
         2=MEFC_CRC_INCORRECT
     */
    enum MEFC_CRC_check_state_E crc_status;
};

void Decode_MEFC_Application_Message_v27_V3_EQ4_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Application_Message_v27_V3_EQ4_S* const p_value);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_APPLICATION_MESSAGE_V27_V3_EQ4_H */
