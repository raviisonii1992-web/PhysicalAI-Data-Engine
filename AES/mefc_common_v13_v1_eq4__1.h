#ifndef I_MEFC_COMMON_V13_V1_EQ4_H
#define I_MEFC_COMMON_V13_V1_EQ4_H

#include "dstdint.h"
#include "dfloat.h"

#include "mefc_common.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_COMMON_V13_V1_EQ4_VERSION_BYTE 8
#define MEFC_COMMON_V13_V1_EQ4_SIZE_MAX 72

struct MEFC_Common_v13_V1_EQ4_S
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
           13
       Range: 13 to 13 version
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
       Range: 0 to 18446744073709551616 us
       Description:
           Timestamp of start of exposure grabbing expressed in MCU time system. Represents the image that the technologies measurements working in 36 FPS report in this frame
    */
    u64 COM_Frame_MCU_TS_Start;

    /* Bit offset: 160
       Length: 64 bits
       Range: 0 to 18446744073709551616 us
       Description:
           Timestamp of the start exposure of the slow processing technologies expressed in MCU time system
    */
    u64 COM_Frame_MCU_TS_Start_Slow;

    /* Bit offset: 224
       Length: 64 bits
       Range: 0 to 18446744073709551616 us
       Description:
           Feedback of last clock sync timestamp sent to EyeQ from MCU
    */
    u64 COM_Last_MCU_Sync_TS;

    /* Bit offset: 288
       Length: 22 bits
       Offset: -100000 us
       Range: -100000 to 100000 us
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
       Length: 32 bits
       Offset: -2.14748e+09 us
       Range: -2147483647 to 2147483647 us
       Description:
           Delta time between the MCU timestamp and the EyeQ timestamp
    */
    si32 COM_Delta_Sync;

    /* Bit offset: 352
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Index of the frame by frame processed number. Only images processed by algo are assigned a number and so the output will be sequential
    */
    u32 COM_EyeQ_Frame_ID;

    /* Bit offset: 384
       Length: 32 bits
       Range: 0 to 4294967295 counter
       Description:
           Actual grab index from camera, however, not every image is processed by algo. This may not be sequential as some frames are dropped --this is what the logger sees on the headers
    */
    u32 COM_Cam_Frame_ID;

    /* Bit offset: 416
       Length: 2 bits
       Value description:
           0=DAY
           1=NA
           2=NIGHT
       Description:
           Check Enum Values
    */
    u8 COM_DayTime_Indicator;

    /* Bit offset: 418
       Length: 1 bits
       Value description:
           0=NOT_ACTIVE
           1=ACTIVE
       Description:
           Is HIL mode active
    */
    u8 COM_HIL_Mode_Status;

    /* Bit offset: 419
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
           in EyeQ5:
           0=Color 8mp
           1=Texture2mp image
           2=Color 8mp
           3=Texture2mp image
    */
    u8 COM_Exposure_Type;

    /* Bit offset: 422
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Region_Code is not available.
    */
    u8 COM_Region_Code_V;

    /* Bit offset: 423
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

    /* Bit offset: 428
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Driving_Side is not available.
    */
    u8 COM_Driving_Side_V;

    /* Bit offset: 429
       Length: 8 bits
       Value description:
           0=UNKNOWN
           1=LEFT
           2=RIGHT
       Description:
           Indicates driving side.
    */
    u8 COM_Driving_Side;

    /* Bit offset: 437
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           Validator set to false if the product signal COM_Is_HighSpeed_Road is not available.
    */
    u8 COM_Is_HighSpeed_Road_V;

    /* Bit offset: 438
       Length: 1 bits
       Value description:
           0=FALSE
           1=TRUE
       Range: 0 to 1 bool
       Description:
           TSR Responsibility: If detected, highway semantics and high driving speed signal will be set to true
    */
    u8 COM_Is_HighSpeed_Road;

    /* Bit offset: 439
       Length: 1 bits
       Value description:
           NA
       Range: 0 to 1 NA
       Description:
           NA
    */
    u8 COM_Buffer_C0;

    /* Bit offset: 440
       Length: 2 bits
       Value description:
           NA
       Range: 0 to 2 NA
       Description:
           NA
    */
    u8 COM_Buffer_C1;

    /* Bit offset: 442
       Length: 6 bits
       Range: 0 to 0 NA
    */
    u8 Reserved_4;

    /* Bit offset: 448
       Length: 7 bits
       Value description:
           NA
       Resolution: 0.010000 NA
       Range: 0 to 1 NA
       Description:
           NA
    */
    f32 COM_Buffer_C2;

    /* Bit offset: 455
       Length: 2 bits
       Value description:
           0=REPORT_36
           1=REPORT_9_18_36
       Description:
           Indicates where we are in the FPS reporting cycle. The default mode is 36 FPS (0=REPORT_36) . When 9/18/36 FPS is enabled the signal will indicate (1=REPORT_9_18_36)
    */
    u8 COM_ReportingCycleMode;

    /* Bit offset: 457
       Length: 23 bits
       Range: 0 to 0 NA
    */
    u32 Reserved_5;

    /* Bit offset: 480
       Length: 32 bits
       Value description:
           0=(BIT_0)CALIBRATION_DYNAMIC
           1=(BIT_1)CALIBRATION_DYNAMIC_MC
           2=(BIT_2)CAR_OUTPUT
           3=(BIT_3)COMMON
           4=(BIT_4)CONSTRUCTION_AREA
           5=(BIT_5)DEBUG
           6=(BIT_6)DFA
           7=(BIT_7)DS_TRAFFIC_SIGNS
           8=(BIT_8)EGO_MOTION
           9=(BIT_9)FAIL_SAFE
           10=(BIT_10)FCF_CV
           11=(BIT_11)FCF_VD
           12=(BIT_12)FCF_VRU
           13=(BIT_13)FREE_SPACE
           14=(BIT_14)HAZARDS
           15=(BIT_15)HLB
           16=(BIT_16)LAND_MARKS
           17=(BIT_17)LANES_ADJACENT
           18=(BIT_18)LANES_APPLICATIONS
           19=(BIT_19)LANES_HOST
           20=(BIT_20)LANES_ROAD_EDGE
           21=(BIT_21)LDW
           22=(BIT_22)LIGHT_SCENE_RFL
           23=(BIT_23)LIGHT_SCENE_STL
           24=(BIT_24)LIGHT_SCENE_VCL
           25=(BIT_25)OBJECTS
           26=(BIT_26)OBJECTS_ADVANCED
           27=(BIT_27)OCR
           28=(BIT_28)ROAD_GEOMETRY_APPS
           29=(BIT_29)ROAD_MODEL
           30=(BIT_30)ROAD_PROFILE
           31=(BIT_31)SAFETY_DIAGNOSTICS
       Range: 0 to 4294967295 BITWIZE
       Description:
           Indicate the protocol cycles of protocols in every frame. Reports all the output messages that can be reported in the frame, and not only the messages that are reported.
    */
    u32 COM_ProtocolCycle_1;

    /* Bit offset: 512
       Length: 32 bits
       Value description:
           0=(BIT_0)SEMANTIC_JUNCTION
           1=(BIT_1)SEMANTIC_LANES_DESCRIPTION
           2=(BIT_2)SEMANTIC_LINES
           3=(BIT_3)SEMANTIC_MARKS
           4=(BIT_4)TFL_SPOTS
           5=(BIT_5)TFL_STRUCTURE
           6=(BIT_6)TRAFFIC_SIGNS
           7=(BIT_7)FCF_CV_DYN
           8=(BIT_8)FCF_VD_DYN
           9=(BIT_9)FCF_VRU_DYN
           10=(BIT_10)Lanes_CCM
           11=(BIT_11)ACCURATE_SPEED
           12=(BIT_12)RESERVED
           13=(BIT_13)RESERVED
           14=(BIT_14)RESERVED
           15=(BIT_15)RESERVED
           16=(BIT_16)RESERVED
           17=(BIT_17)RESERVED
           18=(BIT_18)RESERVED
           19=(BIT_19)RESERVED
           20=(BIT_20)RESERVED
           21=(BIT_21)RESERVED
           22=(BIT_22)RESERVED
           23=(BIT_23)RESERVED
           24=(BIT_24)RESERVED
           25=(BIT_25)RESERVED
           26=(BIT_26)RESERVED
           27=(BIT_27)RESERVED
           28=(BIT_28)RESERVED
           29=(BIT_29)RESERVED
           30=(BIT_30)RESERVED
           31=(BIT_31)RESERVED
       Range: 0 to 4294967295 BITWIZE
       Description:
           Indicates the cycles of protocols in every frame. Reports all the output messages that can be reported in the frame (and not only the messages that are reported).
    */
    u32 COM_ProtocolCycle_2;

    /* Bit offset: 544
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

    /* Bit offset: 546
       Length: 30 bits
       Range: 0 to 0 NA
    */
    u32 Reserved_6;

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

void Decode_MEFC_Common_v13_V1_EQ4_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_Common_v13_V1_EQ4_S* const p_value);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_COMMON_V13_V1_EQ4_H */
