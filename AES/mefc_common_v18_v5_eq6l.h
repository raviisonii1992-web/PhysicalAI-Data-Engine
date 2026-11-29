#ifndef I_MEFC_COMMON_V18_V5_EQ6L_H
#define I_MEFC_COMMON_V18_V5_EQ6L_H

#include "dstdint.h"
#include "dfloat.h"

#include "mefc_common.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_COMMON_V18_V5_EQ6L_VERSION_BYTE 8
#define MEFC_COMMON_V18_V5_EQ6L_SIZE_MAX 68

struct MEFC_Common_v18_V5_EQ6L_S
{
    /* Bit offset: 0
       Length: 8 bits
       Range: 0 to 255 NA
       Description:
           in case Set to FF message is not available.
    */
    u8 COM_Zero_byte;

    /* Bit offset: 8
       Length: 24 bits
       Range: 0 to 0 NA
    */
    u32 Reserved_1;

    /* Bit offset: 32
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           Calculated over all header signals. From the signal after the CRC until the last signal in the message
    */
    u32 COM_CRC;

    /* Bit offset: 64
       Length: 8 bits
       Value description:
           18
       Range: 18 to 18 version
       Description:
           What version of this protocol we are up to
    */
    u8 COM_Protocol_Version;

    /* Bit offset: 72
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           Synchronizes between the messages in the same frame
    */
    u8 COM_Sync_Frame_ID;

    /* Bit offset: 80
       Length: 16 bits
       Range: 0 to 0 NA
    */
    u16 Reserved_2;

    /* Bit offset: 96
       Length: 64 bits
       Range: 0 to 18446744073709551616 microS
       Description:
           Timestamp of start of exposure grabbing expressed in MCU time system. Represents the image that the technologies measurements working in 36 FPS report in this frame
    */
    u64 COM_Frame_MCU_TS_Start;

    /* Bit offset: 160
       Length: 64 bits
       Range: 0 to 18446744073709551616 microS
       Description:
           Timestamp of the start exposure of the slow processing technologies expressed in MCU time system
    */
    u64 COM_Frame_MCU_TS_Start_Slow;

    /* Bit offset: 224
       Length: 64 bits
       Range: 0 to 18446744073709551616 microS
       Description:
           Feedback of last clock sync timestamp sent to EyeQ from MCU
    */
    u64 COM_Last_MCU_Sync_TS;

    /* Bit offset: 288
       Length: 22 bits
       Offset: -100000 microS
       Range: -100000 to 100000 microS
       Description:
           Skew between actual clock sync time that was sent to EyeQ and what EyeQ was expecting. If internal error exceeds signal limits, signal is clamped to its maximum.
    */
    si32 COM_Last_Clock_Sync_Skew;

    /* Bit offset: 310
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           If Skew found is larger than that defined in the configuration as an error or data corruption, this bit is turned on to True
    */
    u8 COM_Last_Clock_Sync_Error;

    /* Bit offset: 311
       Length: 9 bits
       Range: 0 to 0 NA
    */
    u16 Reserved_3;

    /* Bit offset: 320
       Length: 64 bits
       Offset: -9.22337e+18 microS
       Range: -9223372036854775808 to 9223372036854775808 microS
       Description:
           Delta time between the MCU timestamp and the EyeQ timestamp
    */
    si64 COM_Delta_Sync;

    /* Bit offset: 384
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Index of the frame by frame processed number. Only images processed by algo are assigned a number and so the output will be sequential
    */
    u32 COM_EyeQ_Frame_ID;

    /* Bit offset: 416
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Actual grab index from camera, however, not every image is processed by algo. This may not be sequential as some frames are dropped --this is what the logger sees on the headers
    */
    u32 COM_Cam_Frame_ID;

    /* Bit offset: 448
       Length: 2 bits
       Value description:
           0=DAY
           1=NA
           2=NIGHT
       Description:
           Check Enum Values
    */
    u8 COM_DayTime_Indicator;

    /* Bit offset: 450
       Length: 1 bits
       Value description:
           0=NOT_ACTIVE
           1=ACTIVE
       Description:
           Is HIL mode active
    */
    u8 COM_HIL_Mode_Status;

    /* Bit offset: 451
       Length: 3 bits
       Value description:
           0=IMG1
           1=IMG2
           2=IMG3
           3=IMG4
       Description:
           Which exposure is this?
           In EyeQ4:
           0=TEXTURE_T0
           1=COLOR_C0
           2=TEXTURE_T1
           3=COLOR_C1
           In EyeQ5:
           0=Color 8mp
           1=Texture2mp image
           2=Color 8mp
           3=Texture2mp image
           In EyeQ6:
           0=Image1
           1=Image2
           2=Image3
    */
    u8 COM_Exposure_Type;

    /* Bit offset: 454
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Region_Code is not available.
    */
    u8 COM_Region_Code_V;

    /* Bit offset: 455
       Length: 5 bits
       Value description:
           0=WORLD
           1=EUROPE
           2=GULF
           3=USA
           4=CANADA
           5=JAPAN
           6=CHINA
           7=SOUTH_AFRICA
           8=KOREA
           9=AUSTRALIA_AND_NZ
           10=UK
           11=INDIA
           12=ISRAEL
           13=LATIN
           14=IRELAND
           15=ASEAN
       Description:
           Region code required for sgin accuracy
    */
    u8 COM_Region_Code;

    /* Bit offset: 460
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Driving_Side is not available.
    */
    u8 COM_Driving_Side_V;

    /* Bit offset: 461
       Length: 8 bits
       Value description:
           0=UNKNOWN
           1=LEFT
           2=RIGHT
       Description:
           Indicates driving side.
    */
    u8 COM_Driving_Side;

    /* Bit offset: 469
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Is_HighSpeed_Road is not available.
    */
    u8 COM_Is_HighSpeed_Road_V;

    /* Bit offset: 470
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           TSR Responsibility: If detected, highway semantics and high driving speed signal will be set to true
    */
    u8 COM_Is_HighSpeed_Road;

    /* Bit offset: 471
       Length: 2 bits
       Value description:
           0=UNKNOWN
           1=HIGHWAY
           2=INTERURBAN
           3=URBAN
       Description:
           The type of the road based on Scene understanding
    */
    u8 COM_Road_Type;

    /* Bit offset: 473
       Length: 7 bits
       Range: 0 to 0 NA
    */
    u8 Reserved_4;

    /* Bit offset: 480
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           number of GPIO toggles EQ has performed so far
    */
    u32 COM_Toggle_Num;

    /* Bit offset: 512
       Length: 8 bits
       Value description:
           0=TS_INACTIVE
           1=TS_ACTIVE
           2=DELTA_RESPONSE
           10=NO_HOST_TIME
           11=READ_BEFORE_TOGGLE
           12=GIC_TIME_ERROR
           13=READ_DEVICE_FAILED
           14=CNTR_NOT_SUPPORTED
           200=GENERAL_ERROR
           202=INIT_ERROR
           203=E_TIMER_DEVICE_CANNOT_OPEN
           204=E_TIMER_NOT_INIT
           255=MAX_ISR_DELTA
       Description:
           TS2 status
    */
    u8 COM_Time_Sync_2_Status;

    /* Bit offset: 520
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           EyeQ4 sync frame with Application message, legacy implementation
    */
    u8 COM_Sync_Frame_ID_EyeQ4;

    /* Bit offset: 528
       Length: 4 bits
       Value description:
           0=INIT
           1=IN_SYNC_ASILB
           2=IN_SYNC_QM
           3=OUT_OF_SYNC
           4=RESERVED
           5=ERROR
       Description:
           EyeQ synchronization status via gPTP
    */
    u8 COM_Time_Sync_gPTP_Status;

    /* Bit offset: 532
       Length: 12 bits
       Range: 0 to 0 NA
    */
    u16 Reserved_5;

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

void Decode_MEFC_Common_v18_V5_EQ6L_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Common_v18_V5_EQ6L_S* const p_value);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_COMMON_V18_V5_EQ6L_H */
