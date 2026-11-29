/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

#ifndef I_OBJC_CAM_INP_COMMON_H
#define I_OBJC_CAM_INP_COMMON_H

#ifdef OBJC_CAM_DSP_INTEGRATION
#include "sys.h"
typedef   uint8     u8;
typedef  uint16    u16;
typedef  uint32    u32;
typedef  int8      si8;
typedef  sint16   si16;
typedef  sint32   si32;
#else
#include "dstdint.h"
#endif /* OBJC_CAM_DSP_INTEGRATION */

#ifdef __cplusplus
extern "C" {
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
/**
 * Number of cameras of the system.
 */
#define OBJC_CAM_MAX_CAMERA    4

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/**
 * Identifies cameras available for feature generation
 * (only applies for surround view cameras where we can safely assume that there will only be 4 of them).
 */
enum OBJC_cam_position_E
{
    /**
     * Identifies the camera that is mounted at the front of vehicle.
     */
    OBJC_CAM_CP_FRONT = 0,
    /**
     * Identifies the camera that is mounted at the right of vehicle.
     */
    OBJC_CAM_CP_RIGHT = 1,
    /**
     * Identifies the camera that is mounted at the rear of vehicle.
     */
    OBJC_CAM_CP_REAR = 2,
    /**
     * Identifies the camera that is mounted at the left of vehicle.
     */
    OBJC_CAM_CP_LEFT = 3,
    /**
     * The position of the camera is unknown or non-initialized.
     */
    OBJC_CAM_CP_UNKNOWN = 4
};

/**
 * Defines the states that describe the current availability of a camera
 */
enum OBJC_cam_availability_E
{
    /**
     * Status of the Camera is unknown (Camera system is in error mode or in init
     * phase)
     */
    OBJC_CAM_CA_UNKNOWN = 0,
    /**
     * Camera performs without restrictions
     */
    OBJC_CAM_CA_FULLY_AVAILABLE = 1,
    /**
     * Camera works with restrictions like low light, rain etc.
     */
    OBJC_CAM_CA_PARTLY_AVAILABLE = 2,
    /**
     * Camera is not available due to bad conditions.
     */
    OBJC_CAM_CA_NOT_AVAILABLE = 3,
    /**
     * Camera does not work due to an error or damage.
     */
    OBJC_CAM_CA_NOT_ACTIVE = 4,
    /**
     * This field shall be used when he algorithm is operating without restrictions  AND operating in ASIL mode.
     */
    OBJC_CAM_CA_FULLY_AVAILABLE_ASIL  = 5
};

/**
 * Identifies cameras availability reason.
 */
enum OBJC_cam_degrad_reason_E
{
     /**
      * The degradation reason is unknown. This degradation reason shall not happen. It
      * can be used if Assertions arise which cause degradation.
      */
    OBJC_CAM_DEGRAD_UNKNOWN = 1,
     /**
      * The degradation reason is due to the image quality. Means for e.g. reduced fps
      * due to low light conditions
      */
    OBJC_CAM_DEGRAD_IQ = 2,
     /**
      * The degradation reason is due to the inavailability of soiling and adverse
      * weather
      */
    OBJC_CAM_DEGRAD_SAW_INAVAIL = 4,
     /**
      * The degradation reason is due to soiling and adverse weather.
      * Amount of Camera soiled tiles < X the bit shall be set where X can be different
      * for the different camera algos.
      */
    OBJC_CAM_DEGRAD_SAW = 8,
     /**
      * The degradation reason is due to an incomplete or wrong calibration.
      */
    OBJC_CAM_DEGRAD_CALIB = 16,
     /**
      * The degradation is comes from glaring due to reflections (currently only PSMD)
      */
    OBJC_CAM_DEGRAD_REFLECTIONS = 32,
     /**
      * The degradation is coming from 3DOD. 3DOD needs a defined driven distance to
      * rely on the optical flow. Is this is not the case no static feature can be
      * created and therefore no active/ sensor freespace.
      */
    OBJC_CAM_DEGRAD_INSUFFICIENT_MOTION = 64
};

/**
 * Mark types of parking slot marking detection.
 */
enum OBJC_cmd_mark_type_E
{
    /**
     * Mark type I-shape.
     */
    OBJC_CMD_MT_I_SHAPE = 0,
    /**
     * Mark type L-shape.
     */
    OBJC_CMD_MT_L_SHAPE = 1,
    /**
     * Mark type T-shape.
     */
    OBJC_CMD_MT_T_SHAPE = 2,
    /**
     * Mark type X-shape.
     */
    OBJC_CMD_MT_X_SHAPE = 3,
    /**
     * Total number of valid shape types.
     */
    OBJC_CMD_MT_VALID_SHAPE_NUM = 4,
    /**
     * Mark type of a line that crosses the boundary of the camera field of view.
     */
    OBJC_CMD_MT_IMPROPER = 5,
    /**
     * A mark with a type that can not be clearly determined or is not initialized.
     */
    OBJC_CMD_MT_UNKNOWN = 6,
    /*
     * Mark type is a double with the ending/ beginning/ intermediate I- Shape
     */
    OBJC_CMD_MT_DOUBLE_I_SHAPE = 7,
    /*
     * Mark type is a double with the ending/ beginning T- Shape
     */
    OBJC_CMD_MT_DOUBLE_T_SHAPE = 8,
    /*
     * Mark type is a double with the improper ending/ beginning
     */
    OBJC_CMD_MT_DOUBLE_IMPROPER = 9,
    /**
     * Total number of shape types.
     */
    OBJC_CMD_MT_SHAPE_NUM = 10
};

/**
 * Definition of a geometric point in 2D.
 */
struct OBJC_cam_point_S
{
    /**
     * x-coordinate
     */
    si16 x_mm;
    /**
     * y-coordinate
     */
    si16 y_mm;
};

/**
 * Mounting position the camera.
 */
struct OBJC_cam_mounting_pos_S
{
    /**
     * Bumper mounting camera position.
     */
    struct OBJC_cam_point_S position;
    /**
     * The orientation of the camera (horizontal).
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
    /**
     * This parameter specifies the height of the sensor position.
     * Unit: mm.
     * Resolution: 1.
     * Range: [0, 1000].
     */
    u16 height_mm;
};

/*============================================================================*
 * Camera input stochastic point definitions.
 *============================================================================*/

/**
 * Structure describing a stochastic point: an error ellipse centered on a point
 * position.
 */
struct OBJC_cam_pt_err_ellipse_S
{
    /**
     * The angle of the error ellipse w.r.t. the vehicle coordinate system.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
    /**
     * The first spatial uncertainty of the point (standard deviation) defining the
     * first axis length of the error ellipse.
     * Unit: mm
     * Resolution: 1
     */
    u16 std_1_mm;
    /**
     * The second spatial uncertainty of the point (standard deviation) defining the
     * second axis length of the error ellipse.
     * Unit: mm
     * Resolution: 1
     */
    u16 std_2_mm;
};

/**
 * Structure describing a stochastic point: an error ellipse centered on a point
 * position.
 */
struct OBJC_cam_stoc_pt_S
{
    /**
     * The object position in vehicle coordinates.
     * Point position.
     * Unit: mm
     * Resolution (x,y): 1
     */
    struct OBJC_cam_point_S pos;
    /**
     * The object position error ellipse.
     * Unit: NA
     * Resolution: NA
     * Range: NA
     */
    struct OBJC_cam_pt_err_ellipse_S err_ellipse;
};


enum OBJC_lane_availability_state_E
{
    OBJC_LANE_AVAILABILITY_STATE_NOT_AVAILABLE = 0,
    OBJC_LANE_AVAILABILITY_STATE_PREDICATED,
    OBJC_LANE_AVAILABILITY_STATE_DETECTED
};

enum OBJC_lane_lanemark_type_E
{
    OBJC_LANE_LANEMARK_TYPE_UNDECIDED = 0,
    OBJC_LANE_LANEMARK_TYPE_SOLID,
    OBJC_LANE_LANEMARK_TYPE_DASHED,
    OBJC_LANE_LANEMARK_TYPE_DLM,
    OBJC_LANE_LANEMARK_TYPE_BOTTS,
    OBJC_LANE_LANEMARK_TYPE_DECELERATION,
    OBJC_LANE_LANEMARK_TYPE_HOV_LANE,
    OBJC_LANE_LANEMARK_TYPE_ROAD_EDGE
};

enum OBJC_object_state_E
{
    OBJC_OBJECT_STATE_UNKNOWN = 0,
    OBJC_OBJECT_STATE_STANDING,
    OBJC_OBJECT_STATE_STOPPED,
    OBJC_OBJECT_STATE_MOVING,
    OBJC_OBJECT_STATE_ONCOMING
};

enum OBJC_object_class_E
{
    OBJC_OBJECT_CLASS_UNKNOWN = 0,
    OBJC_OBJECT_CLASS_PEDESTRIAN,
    OBJC_OBJECT_CLASS_BIKE, // Assuming TWOWHEELER is the same
    OBJC_OBJECT_CLASS_CAR,
    OBJC_OBJECT_CLASS_TRUCK,
    OBJC_OBJECT_CLASS_ANIMAL,
    OBJC_OBJECT_CLASS_BARRIER,
    OBJC_OBJECT_CLASS_VIRTUAL
};

struct OBJC_cam_val_intrinsics_S
{
    float distortionCoeff[4];

    float codXoffset_px;    //!< Centre of distortion X (pixels)
    float codYoffset_px;    //!< Centre of distortion Y (pixels)
    float width_px;         //!< Width of the raw image (X dimension) (pixels)
    float height_px;        //!< Height of the raw image (X dimension) (pixels)
    u8 flip_hor;            //!< Flip the image horizontally -> Corresponding to image_flip_x_bool
    u8 flip_ver;            //!< Flip the image vertically -> Corresponding to image_flip_y_bool
    float pixelAspectRatio; //!< Aspect ratio of the pixels
    float rotX_rad;         //!< Internal X rotation of the camera (radians)
    float rotZ1_rad;        //!< Internal Z1 rotation of the camera (radians)
    float rotZ2_rad;        //!< Internal Z2 rotation of the camera (radians)

    uint8_t codOrigin; /*0 unused, 1 top left, 2 mid */
    uint64_t opTimestamp_us;  //!< The timestamp when the data was last updated
    u8 valid;               //!< true if the data is verified as valid
};

struct OBJC_cam_val_pos_S
{
    /// The timestamp when the data was last updated.
    /// In case of MTC, it shall be the timestamp of the image frame,
    /// in case of SPR, it shall be the timestamp of the CAN data.
    uint64_t opTimestamp_us;
    u8 valid;             //!< true if the data is verified as valid
    float x_mm;                //!< X position of the camera (mm)
    float y_mm;                //!< Y position of the camera (mm)
    float z_mm;                //!< Z position of the camera (mm)
};

struct OBJC_cam_val_rot_S
{
    uint64_t opTimestamp_us;
    u8 valid;             //!< true if the data is verified as valid
    float x_rad;            //!< X rotation of the camera (radians)
    float z1_rad;            //!< Z1 rotation of the camera (radians)
    float z2_rad;            //!< Z2 rotation of the camera (radians)
};

struct OBJC_cam_val_extrinsics_S
{
    struct OBJC_cam_val_pos_S pos;            //!< Position of the camera
    struct OBJC_cam_val_rot_S rot;            //!< Rotations of the camera
};

struct OBJC_cam_parameters_S
{
    struct OBJC_cam_val_intrinsics_S intrinsics;
    struct OBJC_cam_val_extrinsics_S extrinsics;
    u8 cam_id;
};

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

#ifdef __cplusplus
}    /* extern "C" */
#endif

#endif  /* I_OBJC_CAM_INP_COMMON_H */
