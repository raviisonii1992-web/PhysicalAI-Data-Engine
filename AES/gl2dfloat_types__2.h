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

/** \file gl2dfloat_types.h
 * \ingroup gl2d
 * \brief GL2D float types declarations
 */

#ifndef I_GL2DFLOAT_TYPES_H
#define I_GL2DFLOAT_TYPES_H

#include "dfloat.h"
#include "mtlipolyfit_types.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
* \addtogroup gl2d
* \{
*/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/**
 * Generic structure describing a single precision floating point in a cartesian coordinate system.
 */
struct GL2D_point_f32_S
{
    /**
     * X-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 x;
    /**
     * Y-coordinate
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 y;
};

/**
 * Data structure of a basic generic frame in single precision floating point representation.
 * A frame can describe a coordinate system or a pose (=position and orientation).
 */
struct GL2D_frame_f32_S
{
    /**
     * Origin of the frame.
     *
     * x,y
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    struct GL2D_point_f32_S p;
    /**
     * Orientation angle of the frame.
     * Unit: rad
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 angle_rad;
};

/**
 * Tangent structure contains cos and sine of an angle.
 */
struct GL2D_trig_f32_S
{
    /**
     * Cosine value of an angle.
     * Unit: -
     * Resolution: N/A
     * Range: [-1, 1]
     */
    f32 cos_f32;
    /**
     * Sine value of an angle.
     * Unit: -
     * Resolution: N/A
     * Range: [-1, 1]
     */
    f32 sin_f32;
} ;

/**
 * Generic structure representing the parameters of a transformation in single precision
 * floating point representation that contains only a rotation.
 * The structure does not specify a center of rotation,
 * which must be defined whenever the structure is used.
 */
struct GL2D_rot_f32_S
{
    /**
     * Sine and cosine of the rotation angle.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-1, 1]
     */
    struct GL2D_trig_f32_S trig;
    /**
     * Rotation angle.
     * Unit: rad
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 angle_rad;
};

/**
 * Generic structure representing the parameters of a transformation in single precision
 * floating point representation that contains only a rotation.
 * The structure does not specify a center of rotation,
 * which must be defined whenever the structure is used.
 */
struct GL2D_rot_f32_ex_S
{
    /**
     * Center of rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_point_f32_S center;
    /**
     * Angle parameters of the rotation.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_f32_S rot;
};
/**
 * Generic structure representing the parameters of a transformation in single precision
 * floating point representation that contains only a translation.
 */
struct GL2D_trans_f32_S
{
    /**
     * Translation in x direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 vx;
    /**
     * Translation in y direction.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 vy;
};

/**
 * Generic structure representing the parameters of a coordinate system or frame
 * transformation in single precision floating point representation.
 */
struct GL2D_trafo_f32_S
{
    /**
     * Rotation
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_rot_f32_S rot;
    /**
     * Translation
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_trans_f32_S trans;
};

/**
 * Generic data structure of a line represented by a point and an angle.
 */
struct GL2D_line_seg_frame_f32_S
{
    /*
     * Line representation
     */
    struct GL2D_frame_f32_S frame;
    /*
     * Length of start segment. The start segment is the segment from the start point
     * of the line segment to the base point of the line.
     */
    f32 start_seg_len;
    /*
     * Length of end segment. The end segment is the segment from the base point of the line
     * to the end point of the line segment.
     */
    f32 end_seg_len;
};

/**
 * Generic data structure of a displacement.
 */
struct GL2D_displacement_f32_S
{
    /**
     * Delta distance.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 ds;
    /**
     * Delta angle.
     * Unit: rad
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 dangle_rad;
};

/**
 * Generic structure describing a point in polar coordinates.
 */
struct GL2D_polar_coord_f32_S
{
    /**
     * Azimuth angle of a point.
     * Unit: rad
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 ang_rad;

    /**
     * Distance between origin and a point.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.4028235e38, 3.4028235e38]
     */
    f32 radius;
};

/**
 * Structure to define an input of four 2D points as input for cubic polynomial
 * fitting.
 * Range of elements is [-MTLI_F32_MAX, MTLI_F32_MAX].
 * Element cannot be equal to -HUGE_VALF or HUGE_VALF.
 */
struct GL2D_cubic_poly_points_f32_S
{
    struct GL2D_point_f32_S points[MTLI_CUBIC_NUM_INPUT_POINTS];
};

/**
 * Frame f32 with respective trigonometric values
 */
struct GL2D_frame_f32_ex_S
{
    /**
     * Basic frame.
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_frame_f32_S frame;

    /**
     * Sine and cosine of the frame angle.
     * Unit: N/A
     * Resolution: N/A
     * Range: [-1, 1]
     */
    struct GL2D_trig_f32_S trig;
};

/**
* \}
*/

#ifdef __cplusplus
}
#endif

#endif  /* I_GL2DFLOAT_TYPES_H */
