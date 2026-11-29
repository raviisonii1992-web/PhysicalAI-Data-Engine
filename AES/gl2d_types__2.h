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

/** \file gl2d_types.h
 * \ingroup gl2d
 * \brief GL2D types declarations
 */

#ifndef I_GL2D_TYPES_H
#define I_GL2D_TYPES_H

#include "dstdbool.h"
#include "dstdint.h"
#include "dstdbit.h"
#include "mtli_types.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup gl2d
* \{
*/

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/** This macro specifies the resolution of the slope value of a line as power of 2. */
#define GL2D_LINE_SLOPE_RESOLUTION   (10)

/** This macro specifies the value of the slope of a line, which is parallel to the Y-axis.  */
#define GL2D_LINE_SLOPE_VERTICAL     (32767)

/** This macro specifies the value of the slope of a line, which is parallel to the Y-axis.  */
#define GL2D_LINE_SLOPE_VERTICAL_32     (SI32_MAX)

/** Default initializer for GL2D_point_S and GL2D_point_si32_S structures. */
#define GL2D_POINT_ZERO              { 0, 0 }

/** Default initializer for GL2D_vector_S structure. */
#define GL2D_VECTOR_ZERO             { 0, 0 }

/** Default initializer for GL2D_trig_S structure. */
#define GL2D_TRIG_ZERO               { MTLI_RES_SINCOS, 0 }

/** Default initializer for GL2D_polar_coord_S structure. */
#define GL2D_POLAR_COORD_ZERO        { 0, 0 }

/** Default values to initialize an instance of the line equation if necessary. */
#define GL2D_LINE_EQ_DEFAULT         { 0, 0, FALSE }

/** Default initializer for the generic translation parameters structure. */
#define GL2D_TRANS_NONE              GL2D_VECTOR_ZERO

/** Default initializer for the generic rotation parameters structure. */
#define GL2D_ROT_NONE                { GL2D_TRIG_ZERO, 0 }

/** Default initializer for the extended generic rotation parameters structure. */
#define GL2D_ROT_EX_NONE             { GL2D_POINT_ZERO, GL2D_ROT_NONE }

/** Default initializer for the generic circle structure. */
#define GL2D_CIRCLE_DEFAULT          { GL2D_POINT_ZERO, 0 }

/** Default initializer for the generic circle segment structure. */
#define GL2D_CIRCLE_SEG_DEFAULT      { GL2D_CIRCLE_DEFAULT, 0, 0 }

/** Default initializer for the generic frame structure. */
#define GL2D_FRAME_DEFAULT           { GL2D_POINT_ZERO, 0 }

/** Default initializer for the extended generic frame structure. */
#define GL2D_FRAME_EX_DEFAULT        { GL2D_FRAME_DEFAULT, GL2D_TRIG_ZERO }

/** Default initializer for the generic line segment structure. */
#define GL2D_LINE_SEG_DEFAULT        { GL2D_POINT_ZERO, GL2D_POINT_ZERO }

/** Default initializer for the extended  generic line segment structure. */
#define GL2D_LINE_SEG_EX_DEFAULT     { GL2D_LINE_SEG_DEFAULT, GL2D_TRIG_ZERO, 0 }

/** Default initializer for the generic transformation parameters structure. */
#define GL2D_TRAFO_NONE              { GL2D_ROT_NONE, GL2D_TRANS_NONE }

/** Default initializer for GL2D_quadrangle_S and GL2D_quadrangle32_S structures. */
#define GL2D_QUADRANGLE_ZERO         { { GL2D_POINT_ZERO, GL2D_POINT_ZERO, GL2D_POINT_ZERO, GL2D_POINT_ZERO } }

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/**
 * Enumeration to use while translating a line,
 * to define the direction of translation.
 */
enum GL2D_move_side_E
{
    /** Line translated on its right side */
    GL2D_RIGHT_SIDE = -1,
    /** Line translated on its left side */
    GL2D_LEFT_SIDE = 1
    /** If signes are changed GL2D_MoveLineToParallel32 function
     * to be revisited.
     * */
};

/**
 * Generic structure describing a point in a cartesian coordinate system.
 */
struct GL2D_point_S
{
    /**
     * X-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 x;
    /**
     * Y-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 y;
} ;

/**
 * Generic structure describing a 32bit point in a cartesian coordinate system.
 */
struct GL2D_point32_S
{
    /**
     * X-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 x;
    /**
     * Y-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 y;
} ;

/**
 * Generic structure describing a point in polar coordinates.
 */
struct GL2D_polar_coord_S
{
    /**
     * Azimuth angle of a point.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 angle_u16f;
    /**
     * Distance between origin and a point.
     * Unit: N/A
     * Resolution: N/A
     * Range: [0, U16_MAX]
     */
    u16 radius;
} ;

/**
 * Generic structure describing a point in polar coordinates.
 * 32 bits version.
 */
struct GL2D_polar_coord32_S
{
    /**
     * Distance between origin and a point.
     * Unit: N/A
     * Resolution: N/A
     * Range: [0, U32_MAX]
     */
    u32 radius;
    /**
     * Azimuth angle of a point.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 angle_u16f;
} ;

/**
 * Generic data structure of a multi-purpose 2D vector.
 */
struct GL2D_vector_S
{
    /**
     * X-coordinate.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 x;
    /**
     * Y-coordinate.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 y;
} ;

/**
 * Generic data structure of a multi-purpose 2D vector.
 */
struct GL2D_vector32_S
{
    /**
     * X-coordinate.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 x;
    /**
     * Y-coordinate.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 y;
} ;

/**
 * Tangent structure contains cos and sine of an angle.
 */
struct GL2D_trig_S
{
    /**
     * Cosine value of an angle.
     * Unit: -
     * Resolution: 1 / 2^MTLI_SH_SINCOS
     * Range: [-1, 1]
     */
    si16 cos;
    /**
     * Sine value of an angle.
     * Unit: -
     * Resolution: 1 / 2^MTLI_SH_SINCOS
     * Range: [-1, 1]
     */
    si16 sin;
} ;

/**
 * Generic data structure of a basic line segment.
 */
struct GL2D_line_seg_S
{
    /**
     * Start point of the line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point_S p1;
    /**
     * End point of the line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point_S p2;
} ;

/**
 * Generic data structure of a line segment with sine and cosine.
 * The line is defined as oriented, from the point p1 to the point p2.
 * The angle is defined between the segment [P1, P2] and the X-line.
 * The user can then define a position on right or left side of the oriented line.
 */
struct GL2D_line_seg_ex_S
{
    /**
     * Basic line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_line_seg_S line;
    /**
     * Tangent of the line.
     * The values are :
     * cos = cos(ang)*2^MTLI_SH_SINCOS,
     * sin = sin(ang)*2^MTLI_SH_SINCOS.
     *
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trig_S trig;
    /**
     * Orientation angle of the line.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
} ;

/**
 * Generic data structure of a basic line segment.
 */
struct GL2D_line_seg32_S
{
    /**
     * Start point of the line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point32_S p1;
    /**
     * End point of the line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point32_S p2;
} ;

/**
 * Generic data structure of a line segment with sine and cosine.
 * The line is defined as oriented, from the point p1 to the point p2.
 * The angle is defined between the segment [P1, P2] and the X-line.
 * The user can then define a position on right or left side of the oriented line.
 */
struct GL2D_line_seg_ex32_S
{
    /**
     * Basic line segment.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_line_seg32_S line;
    /**
     * Tangent of the line.
     * The values are :
     * cos = cos(ang)*2^MTLI_SH_SINCOS,
     * sin = sin(ang)*2^MTLI_SH_SINCOS.
     *
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trig_S trig;
    /**
     * Orientation angle of the line.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
} ;

/**
 * Generic structure to represent a line y = slope * x + offset.
 * To specify a vertical line (parallel to the Y-axis) use
 * GL2D_LINE_SLOPE_VERTICAL value for slope and the X value for offset.
 */
struct GL2D_line_eq_S
{
    /**
     * The slope of the line.
     * Unit: -
     * Resolution: 1/ GL2D_LINE_SLOPE_RESOLUTION
     * Range: [SI16_MIN, SI16_MAX] / GL2D_LINE_SLOPE_RESOLUTION
     */
    si16 slope;
    /**
     * The constant offset of the line.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 offset;
    /**
     * A flag specifying if the data is valid or not.
     * Unit: -
     * Resolution: -
     * Range: [TRUE, FALSE]
     */
    bool_T valid;
} ;

/**
 * Generic structure to represent a line y = slope * x + offset.
 * 32 bits version.
 * To specify a vertical line (parallel to the Y-axis) use
 * GL2D_LINE_SLOPE_VERTICAL_32 value for slope and the X value for offset.
 */
struct GL2D_line_eq32_S
{
    /**
     * The slope of the line.
     * Unit: -
     * Resolution: 1/ GL2D_LINE_SLOPE_RESOLUTION
     * Range: [SI32_MIN, SI32_MAX] / GL2D_LINE_SLOPE_RESOLUTION
     */
    si32 slope;
    /**
     * The constant offset of the line.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 offset;
    /**
     * A flag specifying if the data is valid or not.
     * Unit: -
     * Resolution: -
     * Range: [TRUE, FALSE]
     */
    bool_T valid;
} ;

/**
 * Data structure of a basic generic frame. A frame can describe a coordinate
 * system or a pose (=position and orientation).
 */
struct GL2D_frame_S
{
    /**
     * Origin of the frame.
     *
     * x,y
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    struct GL2D_point_S p;
    /**
     * Orientation angle of the frame.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
} ;

/**
 * Data structure of a generic frame with sine and cosine. A frame can describe a
 * coordinate system or a pose (=position and orientation).
 */
struct GL2D_frame_ex_S
{
    /**
     * Basic frame.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_frame_S frame;
    /**
     * Direction of the x-axis. The values are:
     * - cos = cos(frame.ang_u16f)*2^MTLI_SH_SINCOS,
     * - sin = sin(frame.ang_u16f)*2^MTLI_SH_SINCOS.
     * Unit: -
     * Resolution: 1 / 2^MTLI_SH_SINCOS
     * Range: [-1, 1]
     */
    struct GL2D_trig_S trig;
} ;

/**
 * Data structure of a basic generic frame. A frame can describe a coordinate
 * system or a pose (=position and orientation).
 */
struct GL2D_frame32_S
{
    /**
     * Origin of the frame.
     *
     * x,y
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    struct GL2D_point32_S p;
    /**
     * Orientation angle of the frame.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
} ;

/**
 * Data structure of a generic frame with sine and cosine. A frame can describe a
 * coordinate system or a pose (=position and orientation).
 */
struct GL2D_frame32_ex_S
{
    /**
     * Basic frame.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_frame32_S frame;
    /**
     * Direction of the x-axis. The values are:
     * - cos = cos(frame.ang_u16f)*2^MTLI_SH_SINCOS,
     * - sin = sin(frame.ang_u16f)*2^MTLI_SH_SINCOS.
     * Unit: -
     * Resolution: 1 / 2^MTLI_SH_SINCOS
     * Range: [-1, 1]
     */
    struct GL2D_trig_S trig;
} ;

/**
 * Generic data structure of a circle.
 */
struct GL2D_circle_S
{
    /**
     * Center of the circle.
     *
     * x,y
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    struct GL2D_point_S center;
    /**
     * Radius of the circle.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 radius;
} ;

/**
 * Generic data structure of a circle.
 */
struct GL2D_circle32_S
{
    /**
     * Center of the circle.
     *
     * x,y
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    struct GL2D_point32_S center;
    /**
     * Radius of the circle.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 radius;
} ;

/**
 * Generic data structure of a circle segment.
 */
struct GL2D_circle_seg_S
{
    /**
     * Circle.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_circle_S circle;
    /**
     * Angle to the starting point of the segment.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 start_ang_u16f;
    /**
     * Angle to the ending point of the segment.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 end_ang_u16f;
} ;

/**
 * Generic data structure of a circle segment.
 * 32 bits version.
 */
struct GL2D_circle32_seg_S
{
    /**
     * Circle.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_circle32_S circle;
    /**
     * Angle to the starting point of the segment.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 start_ang_u16f;
    /**
     * Angle to the ending point of the segment.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 end_ang_u16f;
} ;

/**
 * Generic structure representing the parameters of a transformation that contains
 * only a rotation.
 * The structure does not specify a center of rotation,
 * which must be defined whenever the structure is used.
 */
struct GL2D_rot_S
{
    /**
     * Sine and cosine of the rotation angle multiplied with 2^MTLI_SH_SINCOS.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trig_S trig;

    /**
     * Rotation angle.
     * Unit: deg
     * Resolution: 360 / 2^16
     * Range: [0, 360[
     */
    u16 ang_u16f;
} ;

/**
 * Generic structure representing the parameters of a transformation that contains
 * only a rotation, defined with its center of rotation.
 */
struct GL2D_rot_ex_S
{
    /**
     * Center of rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point_S center;
    /**
     * Angle parameters of the rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_S rot;
} ;

/**
 * Generic structure representing the parameters of a transformation that contains
 * only a rotation, defined with its center of rotation.
 * 32 bits version.
 */
struct GL2D_rot32_ex_S
{
    /**
     * Center of rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point32_S center;
    /**
     * Angle parameters of the rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_S rot;
} ;


/**
 * Generic structure representing the parameters of a transformation that contains
 * only a translation.
 */
struct GL2D_trans_S
{
    /**
     * Translation in x direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 vx;
    /**
     * Translation in y direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 vy;
} ;

/**
 * Generic structure representing the parameters of a transformation that contains
 * only a translation in 32 bit representation.
 */
struct GL2D_trans32_S
{
    /**
     * Translation in x direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 vx;
    /**
     * Translation in y direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [SI32_MIN, SI32_MAX]
     */
    si32 vy;
} ;

/**
 * Generic structure representing the parameters of a coordinate system or frame
 * transformation.
 */
struct GL2D_trafo_S
{
    /**
     * Rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_S rot;
    /**
     * Translation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trans_S trans;
} ;

/**
 * Generic structure representing the parameters of a coordinate system or frame
 * transformation in 32 bit representation.
 */
struct GL2D_trafo32_S
{
    /**
     * Translation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trans32_S trans;

    /**
     * Rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_S rot;
} ;

/**
 * Bitfield to specify which value of a frame is valid.
 */
struct GL2D_frame_valid_bits_S
{
    /** X value is valid */
    bitfield x : 1;
    /** Y value is valid */
    bitfield y : 1;
    /** Angle value is valid */
    bitfield angle : 1;
};

/**
 * Generic data structure of a basic quadrangle.
 */
struct GL2D_quadrangle_S
{
    /**
     * Array of the four points that form the quadrangle.
     * The quadrangle points have to be given clockwise.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point_S points[4];
};

/**
 * Generic data structure of a basic quadrangle.
 * 32 bits version.
 */
struct GL2D_quadrangle32_S
{
    /**
     * Array of the four points that form the quadrangle.
     * The quadrangle points have to be given clockwise.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point32_S points[4];
};


/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif  /* I_GL2D_TYPES_H */
