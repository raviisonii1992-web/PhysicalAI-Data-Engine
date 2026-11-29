#ifndef I_MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_H
#define I_MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_H

#include "dstdint.h"
#include "dfloat.h"

#include "mefc_common.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_VERSION_BYTE 1
#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_HEADER_SIZE 152
#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_ELEMENT_SIZE 32
#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_MAX_ELEMENTS 1
#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_SIZE_MIN 152
#define MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_SIZE_MAX 184

struct MEFC_Application_Message_EQ5_Element_v31_V2_EQ6L_S
{
    /* Bit offset: 0
       Length: 16 bits
       Range: -128 to 127 deg
       Description:
           Camera first temperature sensor. Note that 127 is the maximal reported value, even if the actual temperature is higher.
    */
    si16 APP_Cam_temperature_1;

    /* Bit offset: 16
       Length: 16 bits
       Range: -128 to 127 deg
       Description:
           Camera second temperature sensor. Note that 127 is the maximal reported value, even if the actual temperature is higher.
    */
    si16 APP_Cam_temperature_2;

    /* Bit offset: 32
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag (referes only to the rpocessed frame)
    */
    u32 APP_Cam_Video_Error_Flags_1;

    /* Bit offset: 64
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           Internal camera error flag (referes only to the rpocessed frame)
    */
    u32 APP_Cam_Video_Error_Flags_2;

    /* Bit offset: 96
       Length: 8 bits
       Value description:
           0=NO_ERROR
           1=ERROR
       Range: 0 to 1 bool
       Description:
           Camera consecutive link error counter. 0 is no error
    */
    u8 APP_Cam_Link_state;

    /* Bit offset: 104
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           The device ID as describe in the project-specific BPP document if relevant for the project
    */
    u8 APP_Cam_ID;

    /* Bit offset: 112
       Length: 16 bits
       Range: 0 to 65535 NA
       Description:
           reserved for future development
    */
    u16 APP_Cam_RESV1;

    /* Bit offset: 128
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_Cam_RESV2;

    /* Bit offset: 160
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_Cam_RESV3;

    /* Bit offset: 192
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_Cam_RESV4;

    /* Bit offset: 224
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_Cam_RESV5;

};

struct MEFC_Application_Message_EQ5_v31_V2_EQ6L_S
{
    /* Bit offset: 0
       Length: 8 bits
       Range: 0 to 255 NA
    */
    u8 APP_Zero_Byte;

    /* Bit offset: 8
       Length: 8 bits
       Value description:
           31
       Range: 31 to 31 version
    */
    u8 Application_Message_Version;

    /* Bit offset: 16
       Length: 8 bits
       Value description:
           0=UNKNOWN
       Range: 0 to 255 NA
       Description:
           Application main state.
    */
    u8 APP_Main_State;

    /* Bit offset: 24
       Length: 8 bits
       Value description:
           See Project specific BPP documentation
       Range: 0 to 255 NA
       Description:
           Application sub-state.
    */
    u8 APP_Sub_State;

    /* Bit offset: 32
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The mode that the application run as define in BPP cfg in the etc.
    */
    u32 APP_Mode;

    /* Bit offset: 64
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           Application version
    */
    u32 APP_RESV0;

    /* Bit offset: 96
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           TAPI frame ID. Used for syncronization with algorithmic output.
    */
    u32 APP_EyeQ_Process_Index;

    /* Bit offset: 128
       Length: 32 bits
       Range: 0 to 4294967295 ms
       Description:
           Time since init of the camera
    */
    u32 APP_Cam_Grab_Timestamp;

    /* Bit offset: 160
       Length: 32 bits
       Range: 0 to 4294967295 ms
       Description:
           Time since init of the EyeQ as used in the protocol
    */
    u32 APP_EyeQ_Protocol_Timestamp;

    /* Bit offset: 192
       Length: 16 bits
       Value description:
           0=APP_OK
           10=RESERVED
           11=APP_CONFIGURATION_ERROR
           12=APP_TIMESYNC2_ERROR
           20=APP_INIT_FAILED
           21=APP_INIT_CAMERA_INIT
           22=APP_INIT_CAMERA_EEPROM
           23=APP_INIT_CAMERA_SER_CONNECTIVITY
           24=APP_INIT_CAMERA_SENSOR_ID_MISMATCH
           30=APP_ASIL_CAMERA_ERROR
           40=APP_CODING_FROM_FLASH_FAILED
           41=APP_INIT_FROM_FLASH_FAILED
           42=APP_CTFF_QUERY_FAILED
           50=APP_I2C_VIDEO_GRAB_FAILED
           52=APP_I2C_TIMEOUT_ERROR
           70=APP_PATTERN_TEST
           80=APP_CAM_PARAMS_CCFT_CRC_FAILED
           90=PV_GENERAL_ERROR
           127=APP_GVPU_STATE_TERMINAL
           129=EDR_WROTE_TO_FLASH
           140=DIAGNOSTICS_ASIL_FAILED
           150=SPIDEV_INIT_FAILED
       Description:
           None rcoverable EyeQ error. Algorithmic processing is halted and only application message is sent. Recovery possible only after a reset. 
           Note - value zero means that there is no error.
    */
    u16 APP_Fatal_Error;

    /* Bit offset: 208
       Length: 16 bits
       Range: 0 to 65535 NA
       Description:
           reserved for future development
    */
    u16 APP_RESV1;

    /* Bit offset: 224
       Length: 32 bits
       Value description:
           See description in 'Diagnostics_EQ5' tab.
       Range: 0 to 4294967295 BITWIZE
       Description:
           Application Diagnostics bits
    */
    u32 APP_Diagnostics_Bits;

    /* Bit offset: 256
       Length: 16 bits
       Range: 0 to 65535 NA
       Description:
           BPP Minor error. 
           A non fatal error reported from one of EyeQ components. In this case, EyeQ main processing loop continues running as usual.
    */
    u16 APP_Minor_Error;

    /* Bit offset: 272
       Length: 16 bits
       Resolution: 0.100000 deg
       Range: -128 to 127 deg
       Description:
           The temperature of the EyeQ (first sensor). In case of failure to reading the temperature sensor, the output will be -128.
    */
    f32 APP_EyeQ_Temperature_1;

    /* Bit offset: 288
       Length: 16 bits
       Resolution: 0.100000 deg
       Range: -128 to 127 deg
       Description:
           The temperature of the EyeQ (second sensor). In case of failure to reading the temperature sensor, the output will be -128.
    */
    f32 APP_EyeQ_Temperature_2;

    /* Bit offset: 304
       Length: 8 bits
       Value description:
           0=INACTIVE
           1=ACTIVE_LICENSE
           2=DEFAULT_LICENSE
           255=GENERAL_ERROR
       Description:
           Licensing status - not implemented yet
    */
    u8 APP_Licensing_Status;

    /* Bit offset: 312
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           reserved for future development
    */
    si8 APP_RESV3;

    /* Bit offset: 320
       Length: 8 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Missing input signals error indicator
    */
    u8 APP_Missing_IN_Signals_Error;

    /* Bit offset: 328
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           Consecutive Missing input signals counter
    */
    u8 APP_Consec_Miss_IN_SIG_Counter;

    /* Bit offset: 336
       Length: 16 bits
       Range: 0 to 65535 counter
       Description:
           The number of the brain drops from the start of the run
    */
    u16 APP_Brain_Drops_Counter;

    /* Bit offset: 352
       Length: 32 bits
       Value description:
           0=(BIT_0)CRC
           1=(BIT_1)SPI_CRC_CONTINUOUS_BIT
           2=(BIT_2)SPI_SEQ_BIT
           3=(BIT_3)SPI_SEQ_CONTINUOUS_BIT
       Range: 0 to 4294967295 BITWIZE
       Description:
           This byte represents the first SPI communication layer status.
           
           A nonzero value of any bit in the SPI status indicates an SPI issue. Note that once set, the bits will not be cleared in the next frames:
           
           bit-0: SPI_CRC_BIT - CRC error occurred.
           bit-1: SPI_CRC_CONTINUOUS_BIT - 3 consecutive CRC errors occurred.
           bit-2: SPI_SEQ_BIT - sequence error occurred.
           bit-3: SPI_SEQ_CONTINUOUS_BIT - 3 consecutive sequence errors occurred.
           Bits 4-7: Reserved.
    */
    u32 APP_SPI_Error_1;

    /* Bit offset: 384
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes transmitted by EyeQ over SPI since the last application message of the first SPI line
    */
    u32 APP_SPI_Bus_Load_Tx_1;

    /* Bit offset: 416
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes received by EyeQ over SPI since the last application message of the first SPI line
    */
    u32 APP_SPI_Bus_Load_Rx_1;

    /* Bit offset: 448
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes retransmitted by EyeQ over SPI since the last application message of the first SPI line
    */
    u32 APP_SPI_Retransmit_Tx_1;

    /* Bit offset: 480
       Length: 32 bits
       Value description:
           0=(BIT_0)CRC
           1=(BIT_1)SPI_CRC_CONTINUOUS_BIT
           2=(BIT_2)SPI_SEQ_BIT
           3=(BIT_3)SPI_SEQ_CONTINUOUS_BIT
       Range: 0 to 4294967295 BITWIZE
       Description:
           This byte represents the second SPI communication layer status.
           
           A nonzero value of any bit in the SPI status indicates an SPI issue. Note that once set, the bits will not be cleared in the next frames:
           
           bit-0: SPI_CRC_BIT - CRC error occurred.
           bit-1: SPI_CRC_CONTINUOUS_BIT - 3 consecutive CRC errors occurred.
           bit-2: SPI_SEQ_BIT - sequence error occurred.
           bit-3: SPI_SEQ_CONTINUOUS_BIT - 3 consecutive sequence errors occurred.
           Bits 4-7: Reserved.
    */
    u32 APP_SPI_Error_2;

    /* Bit offset: 512
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes transmitted by EyeQ over SPI since the last application message of the second SPI line
    */
    u32 APP_SPI_Bus_Load_Tx_2;

    /* Bit offset: 544
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes received by EyeQ over SPI since the last application message of the second SPI line
    */
    u32 APP_SPI_Bus_Load_Rx_2;

    /* Bit offset: 576
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The number of bytes retransmitted by EyeQ over SPI since the last application message of the second SPI line
    */
    u32 APP_SPI_Retransmit_Tx_2;

    /* Bit offset: 608
       Length: 32 bits
       Range: 0 to 4294967295 NA
    */
    u32 APP_Internal_DBG_Info;

    /* Bit offset: 640
       Length: 32 bits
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
           EDR Status. Generally, 0 means that the EDR is inactive, 1-99 means EDR is active and 100 and above, there was an error in the EDR.
    */
    u32 APP_EDR_Status;

    /* Bit offset: 672
       Length: 32 bits
       Range: 0 to 4294967295 NA
    */
    u32 APP_Internal_Diag_bits;

    /* Bit offset: 704
       Length: 8 bits
       Range: 0 to 255 NA
    */
    u8 APP_RESV4;

    /* Bit offset: 712
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           The ID of the sensor device that have fatal error. This will indicate only if a fatal error raised.
           For EEPROM and SENSOR_MISMATCH fatal errors, it will be per link, and for other fatal errors it will be documented in BPP document in case that it supported.
    */
    u8 APP_FE_OPTICAL_PATH_DEVICE_ID;

    /* Bit offset: 720
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           reserved for future development
    */
    u8 APP_RESV5;

    /* Bit offset: 728
       Length: 8 bits
       Value description:
           0=False
           1=True
       Range: 0 to 255 bool
       Description:
           Relevant only if PDU active.
           True if PDU had sequence error in this frame.
    */
    u8 APP_Is_PDU_Seq_Id_Err;

    /* Bit offset: 736
       Length: 16 bits
       Value description:
           0=(0)SPI_LOGGING_ERROR_BIT
           1=(1)SPI_QUEUE_ERROR_BIT
           2=(2)SPI_RESERVED_ERROR_BIT
           3=(3)SPI_BAD_SIZE_ERROR_BIT
           4=(4)SPI_SEQ_ERROR_BIT
           5=(5)SPI_MISSING_FRAMES_ERROR_BIT
           6=(6)SPI_HEADERS_ERROR_BIT
           7=(7)SPI_NO_FREE_BUFFERS_ERROR_BIT
           8=(8)SPI_LOGGING_ERROR_BIT_CH2
           9=(9)SPI_QUEUE_ERROR_BIT_CH2
           10=(10)SPI_RESERVED_ERROR_BIT_CH2
           11=(11)SPI_BAD_SIZE_ERROR_BIT_CH2
           12=(12)SPI_SEQ_ERROR_BIT_CH2
           13=(13)SPI_MISSING_FRAMES_ERROR_BIT_CH2
           14=(14)SPI_HEADERS_ERROR_BIT_CH2
           15=(7)SPI_NO_FREE_BUFFERS_ERROR_BIT_CH2
       Range: 0 to 65535 BITWIZE
       Description:
           More errors of the SPI channels.
    */
    u16 APP_Extended_SPI_Errors;

    /* Bit offset: 752
       Length: 16 bits
       Range: 0 to 65535 counter
       Description:
           Relevant only if PDU is active.
           counter of the number of PDU's sequence errors from the start of the run.
    */
    u16 APP_PDU_Seq_Id_Errs_Counter;

    /* Bit offset: 768
       Length: 16 bits
       Range: 0 to 65535 NA
       Description:
           reserved for future development
    */
    u16 APP_RESV6;

    /* Bit offset: 784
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
    u16 App_External_Video_Error;

    /* Bit offset: 800
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           For ME / EQ  internal use only
    */
    u32 APP_Internal_Fatal_Error;

    /* Bit offset: 832
       Length: 32 bits
       Range: 0 to 4294967295 BITWIZE
       Description:
           For ME / EQ  internal use only
    */
    u32 App_Internal_Camera_Data;

    /* Bit offset: 864
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Relevant only if PDU is active.
           Counter for the number of packets that are outputted from the EyeQ.
    */
    u32 APP_TX_Pdu_Counter;

    /* Bit offset: 896
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Relevant only if PDU is active.
           Counter for the number of packets that are inputted from the EyeQ.
    */
    u32 APP_RX_Pdu_Counter;

    /* Bit offset: 928
       Length: 32 bits
       Value description:
           -2=MR4_NOT_SUPPORTED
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
           DDR Temperture range enumeration of channel 0.
           More information on BPP-base-communication-protocol.doc
    */
    si32 APP_Temperature_DDR_ch0;

    /* Bit offset: 960
       Length: 32 bits
       Value description:
           -2=MR4_NOT_SUPPORTED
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
           DDR Temperture range enumeration of channel 1.
           More information on BPP-base-communication-protocol.doc
    */
    si32 APP_Temperature_DDR_ch1;

    /* Bit offset: 992
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_RESV9;

    /* Bit offset: 1024
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_RESV10;

    /* Bit offset: 1056
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_RESV11;

    /* Bit offset: 1088
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_RESV12;

    /* Bit offset: 1120
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           reserved for future development
    */
    u32 APP_RESV13;

    /* Bit offset: 1152
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           The range of the CRC is whole the message not include the App_CRC32 it self. This is not include the pedding of the SPI and non relevant Application_Message_EQ5_Elements.
    */
    u32 APP_CRC32;

    /* Bit offset: 1184
       Length: 32 bits
       Value description:
           0=(BIT_0)VALID
       Range: 0 to 65535 BITWIZE
       Description:
           The supported cameras . Each supported Camera will have it's bit on.
           0 Not Valid, 1 Valid. The unsupported cameras will not output data in a Application_Message_EQ5_Elements block.
    */
    u32 APP_Valid_Cameras;

    /* Array of elements */
    struct MEFC_Application_Message_EQ5_Element_v31_V2_EQ6L_S elements[MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_MAX_ELEMENTS];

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

void Decode_MEFC_Application_Message_EQ5_Element_v31_V2_EQ6L_S(
    const u8* const data_ptr,
    struct MEFC_Application_Message_EQ5_Element_v31_V2_EQ6L_S* const p_value);

void Decode_MEFC_Application_Message_EQ5_v31_V2_EQ6L_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Application_Message_EQ5_v31_V2_EQ6L_S* const p_value);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_APPLICATION_MESSAGE_EQ5_V31_V2_EQ6L_H */
