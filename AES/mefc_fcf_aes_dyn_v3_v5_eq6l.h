#ifndef I_MEFC_FCF_AES_DYN_V3_V5_EQ6L_H
#define I_MEFC_FCF_AES_DYN_V3_V5_EQ6L_H

#include "dstdint.h"
#include "dfloat.h"

#include "mefc_common.h"
#ifdef __cplusplus
extern "C"{
#endif

#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_VERSION_BYTE 1
#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_HEADER_SIZE 12
#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_ELEMENT_SIZE 60
#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_MAX_ELEMENTS 8
#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_SIZE_MIN 13
#define MEFC_FCF_AES_DYN_V3_V5_EQ6L_SIZE_MAX 492

struct MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S
{
    /* Bit offset: 0
       Length: 32 bits
       Range: 0 to 4294967295 NA
       Description:
           Calculated over all element signals. From the first signal in the element until the last signal (before this CRC)
    */
    u32 FCF_AES_DYN_Element_CRC;

    /* Bit offset: 32
       Length: 16 bits
       Resolution: 0.100000 m_per_s2
       Offset: -12.8 m_per_s2
       Range: -12.8 to 12.8 m_per_s2
       Description:
           The required deceleration represents the longitudinal deceleration that the ego vehicle must apply, at the current time, in order to avoid a collision with the identified critical object
    */
    f32 FCF_AES_DYN_ReqDecelEgo;

    /* Bit offset: 48
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from the target’s right edge to the right adjacent lane at the collision point (TTC=X).
           If an object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisRgtNxtLnEgo;

    /* Bit offset: 64
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from the target’s left edge to the left adjacent lane at the collision point (TTC=X).
           If an object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to the lane mark, used for ESS
    */
    f32 FCF_AES_DYN_TarLatDisLftNxtLnEgo;

    /* Bit offset: 80
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from the target’s right edge to the right adjacent lane at the collision point (TTC=0).
           If an object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisToRgtNxtLn;

    /* Bit offset: 96
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from the targets left edge to the left adjacent lane at the collision point (TTC=0).
           If an object exists in that lateral direction, the distance is measured to the object; otherwise, it is measured to the lane mark, used for ESS
    */
    f32 FCF_AES_DYN_TarLatDisToLftNxtLn;

    /* Bit offset: 112
       Length: 4 bits
       Value description:
           0=NO_AVAILABILITY
           1=LEFT_AVAILABLE
           2=RIGHT_AVAILABLE
           3=BOTH_AVAILABLE
       Description:
           Lane mark availiblity
    */
    u8 FCF_AES_DYN_LaneAvailable;

    /* Bit offset: 116
       Length: 12 bits
       Range: 0 to 0 NA
    */
    u16 Reserved_3;

    /* Bit offset: 128
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in next lane to the right.
    */
    f32 FCF_AES_DYN_FreePathNextLnRgt;

    /* Bit offset: 144
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in next lane to the left.
    */
    f32 FCF_AES_DYN_FreePathNextLnLft;

    /* Bit offset: 160
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in next lane threshold
    */
    f32 FCF_AES_DYN_FreePathNextLnThr;

    /* Bit offset: 176
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in lane to the right.
    */
    f32 FCF_AES_DYN_FreePathInLnRgt;

    /* Bit offset: 192
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in lane to the left.
    */
    f32 FCF_AES_DYN_FreePathInLnLft;

    /* Bit offset: 208
       Length: 16 bits
       Resolution: 0.100000 m
       Range: 0 to 200 m
       Description:
           Free path after the collision point in lane threshold
    */
    f32 FCF_AES_DYN_FreePathInLnThr;

    /* Bit offset: 224
       Length: 16 bits
       Resolution: 0.010000 m
       Range: 0 to 10 m
       Description:
           The required lateral offset for steering to the right for avoidance
    */
    f32 FCF_AES_DYN_SteerOfsRgt;

    /* Bit offset: 240
       Length: 16 bits
       Resolution: 0.010000 m
       Range: 0 to 10 m
       Description:
           The required lateral offset for steering to the left for avoidance
    */
    f32 FCF_AES_DYN_SteerOfsLft;

    /* Bit offset: 256
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from right edge of the to right lane at collision point (TTC=0) location
           Negative value means that the target edge is outside of the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisToRgtLn;

    /* Bit offset: 272
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -5 m
       Range: -5 to 5 m
       Description:
           Lateral distance from left edge of target to left lane at collision point (TTC=0) location
           Negative value means that the target edge is outside of the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisToLftLn;

    /* Bit offset: 288
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -10 m
       Range: -10 to 10 m
       Description:
           Lateral distance from right edge of target to right lane at current ego (TTC=x) location
           Negative value means that the target edge is outside of the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisToRgtLnEgo;

    /* Bit offset: 304
       Length: 16 bits
       Resolution: 0.010000 m
       Offset: -10 m
       Range: -10 to 10 m
       Description:
           Lateral distance from left edge of target to left lane at current ego (TTC=x) location
           Negative value means that the target edge is outside of the lane mark
    */
    f32 FCF_AES_DYN_TarLatDisToLftLnEgo;

    /* Bit offset: 320
       Length: 4 bits
       Value description:
           0=NOT_ALLOWED
           1=ALLOWED_LEFT_LANE
           2=ALLOWED_RIGHT_LANE
           3=ALLOWED_BOTH_SIDES
       Description:
           There is enough space within the next lane (left, right, both) to allow steering and enough freespace (TTC beyond object) for steering
    */
    u8 FCF_AES_DYN_SteerAllowNextLn;

    /* Bit offset: 324
       Length: 4 bits
       Value description:
           0=NOT_ALLOWED
           1=ALLOWED_LEFT_IN_LANE
           2=ALLOWED_RIGHT_IN_LANE
       Description:
           There is enough space within the lane mark to allow steering and enough freespace (TTC beyond object) for steering Assuming AES can't happen to both sides of the object within the ego lane marks
    */
    u8 FCF_AES_DYN_SteerAllowInLn;

    /* Bit offset: 328
       Length: 4 bits
       Value description:
           0=CAR
           1=TRUCK
           2=BIKE
           3=BICYCLE
           4=PEDESTRIAN
           5=GENERAL_OBJECT
           6=ANIMAL
           7=UNCERTAIN_VCL
           8=TWO_WHEELER
       Description:
           Target object type:
    */
    u8 FCF_AES_DYN_TgtType;

    /* Bit offset: 332
       Length: 16 bits
       Resolution: 0.010000 s
       Range: 0 to 10 s
       Description:
           Time to collision (same calculation as AEB)
    */
    f32 FCF_AES_DYN_TTC;

    /* Bit offset: 348
       Length: 4 bits
       Range: 0 to 0 NA
    */
    u8 Reserved_4;

    /* Bit offset: 352
       Length: 32 bits
       Value description:
           39720=NO_ALERT
           43605=ALERT
       Description:
           AES level alert indication (might be part of AEB alert)
    */
    u32 FCF_AES_DYN_Alert;

    /* Bit offset: 384
       Length: 16 bits
       Resolution: 0.010000 s
       Range: 0 to 10 s
       Description:
           TTC used threshold
    */
    f32 FCF_AES_DYN_TTC_Thresh;

    /* Bit offset: 400
       Length: 16 bits
       Resolution: 0.100000 m
       Offset: -1 m
       Range: -1 to 200 m
       Description:
           Headway distance to the target in meters
    */
    f32 FCF_AES_DYN_TargetDistance;

    /* Bit offset: 416
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           ID of object(Vehicle, VRU.. Etc) for which the activation was issued
    */
    u8 FCF_AES_DYN_TargetID;

    /* Bit offset: 424
       Length: 16 bits
       Resolution: 0.010000 m
       Range: 0 to 20 m
       Description:
           This is the distance measured from the left edge of the ego vehicle to the lane boundary.
    */
    f32 FCF_AES_DYN_EgoEdgeLeftToLane;

    /* Bit offset: 440
       Length: 8 bits
       Range: 0 to 0 NA
    */
    u8 Reserved_5;

    /* Bit offset: 448
       Length: 16 bits
       Resolution: 0.010000 m
       Range: 0 to 20 m
       Description:
           This is the distance measured from the right edge of the ego vehicle to the lane boundary.
    */
    f32 FCF_AES_DYN_EgoEdgeRightToLane;

    /* Bit offset: 464
       Length: 16 bits
       Resolution: 0.010000 m
       Range: 0 to 20 m
       Description:
           This is the lateral distance at the end of the free path, calculated after the collision point, used to determine whether sufficient space remains to continue the maneuver beyond the target.
    */
    f32 FCF_AES_DYN_EndFreePathLatDist;

};

struct MEFC_FCF_AES_DYN_v3_V5_EQ6L_S
{
    /* Bit offset: 0
       Length: 8 bits
       Range: 0 to 255 
       Description:
           In case set to FF message is not available
    */
    u8 FCF_AES_DYN_Zero_Byte;

    /* Bit offset: 8
       Length: 8 bits
       Value description:
           3
       Range: 3 to 3 version
       Description:
           Denotes the protocol version
    */
    u8 FCF_AES_DYN_Protocol_Version;

    /* Bit offset: 16
       Length: 8 bits
       Range: 0 to 255 counter
       Description:
           Synchronization between messages in same frame
    */
    u8 FCF_AES_DYN_Sync_ID;

    /* Bit offset: 24
       Length: 8 bits
       Range: 0 to 0 NA
    */
    u8 Reserved_1;

    /* Bit offset: 32
       Length: 32 bits
       Range: 0 to 4294967295 
       Description:
           Calculated over all header signals. From the signal after the CRC until the first signal in the elements
    */
    u32 FCF_AES_DYN_Header_CRC;

    /* Bit offset: 64
       Length: 4 bits
       Range: 0 to 8 counter
       Description:
           Indicates the total number of alert levels available
    */
    u8 FCF_AES_DYN_Count;

    /* Bit offset: 68
       Length: 28 bits
       Range: 0 to 0 NA
    */
    u32 Reserved_2;

    /* Array of elements */
    struct MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S elements[MEFC_FCF_AES_DYN_V3_V5_EQ6L_MAX_ELEMENTS];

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

void Decode_MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S(
    const u8* const data_ptr,
    struct MEFC_FCF_AES_DYN_Element_v3_V5_EQ6L_S* const p_value,
    enum MEFC_CRC_check_state_E* const crc_status);

void Decode_MEFC_FCF_AES_DYN_v3_V5_EQ6L_S(
    const u8* const data_ptr,
    const u16 msg_size,
    struct MEFC_FCF_AES_DYN_v3_V5_EQ6L_S* const p_value);

#ifdef __cplusplus
}
#endif

#endif /* I_MEFC_FCF_AES_DYN_V3_V5_EQ6L_H */
