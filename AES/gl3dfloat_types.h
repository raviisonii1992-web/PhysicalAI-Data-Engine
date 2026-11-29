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

/** \file gl3dfloat_types.h
 * \ingroup gl3d
 * \brief GL3D float types declarations
 */

#ifndef I_GL3DFLOAT_TYPES_H
#define I_GL3DFLOAT_TYPES_H

#include "dstdint.h"
#include "dfloat.h"

#ifdef __cplusplus
extern "C"{
#endif

/**
 * \addtogroup gl3d
 * \{
 */

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/

/**
 * \brief Unit quaternion that represents "no rotation". Default initializer for GL3D_quaternion_S structure.
 */
#define GL3D_IDENTITY_QUATERNION {1.0f, 0.0f, 0.0f, 0.0f}

/**
 * \brief Default initializer for GL3D_vector_f32_S structure
 */
#define GL3D_VECTOR_ZERO {0.0f, 0.0f, 0.0f}

/**
 * \brief Default initializer for GL3D_quadrangle_f32_S structure
 *
 * \details Initializes all four 3D floating-point vertices of the quadrangle to zero vectors.
 */
#define GL3D_QUADRANGLE_F32_ZERO      { { GL3D_VECTOR_F32_ZERO, GL3D_VECTOR_F32_ZERO, \
                                          GL3D_VECTOR_F32_ZERO, GL3D_VECTOR_F32_ZERO } }
/**
 * \brief Unit vector that defines X axis
 */
#define GL3D_AXIS_X {1.0f, 0.0f, 0.0f}

/**
 * \brief Unit vector that defines Y axis
 */
#define GL3D_AXIS_Y {0.0f, 1.0f, 0.0f}

/**
 * \brief Unit vector that defines Z axis
 */
#define GL3D_AXIS_Z {0.0f, 0.0f, 1.0f}

/**
 * \brief Maximum number of quadrangles supported in a continuous map mesh
 *
 * \details Defines the fixed array capacity for quads, lane IDs, and area IDs in GL3D_map_mesh_S.
 */
#define GL3D_MAX_NUM_QUADS 1000

/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/

/**
 * \brief 3-dimensional extension of complex numbers which can be used to represent rotations in 3D space
 *
 * Quaternion can be represented in form:
 * a + bi + cj + dk
 *
 * \see https://en.wikipedia.org/wiki/Quaternion
 */
struct GL3D_quaternion_S
{
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};

/**
 * \brief 3-dimensional vector that can be used to represent point in space
 *
 * \details 3D integer vector representation with signed 32-bit coordinates (x, y, z).
 */
struct GL3D_vector_S
{
    si32 x;
    si32 y;
    si32 z;
};

/**
 * \brief 3-dimensional vector that can be used to represent point in space
 */
struct GL3D_vector_f32_S
{
    f32 x;
    f32 y;
    f32 z;
};

/**
 * \brief Generic data structure representing a 3D polygon/quadrangle of 4 vertices.
 *
 * \details Represents a 4-vertex polygon in 3D space with integer coordinates,
 *          ordered as [0] Start-Left, [1] Start-Right, [2] End-Left, [3] End-Right.
 */
struct GL3D_quadrangle_S
{
    /**
     * Array of 4 points forming the 3D polygon.
     * Order: [0] Start-Left, [1] Start-Right, [2] End-Left, [3] End-Right
     */
    struct GL3D_vector_S points[4];
};


/**
 * \brief Generic data structure representing a 3D polygon/quadrangle of 4 vertices.
 *
 * \details Represents a 4-vertex polygon in 3D space with single-precision floating-point coordinates,
 *          ordered as [0] Start-Left, [1] Start-Right, [2] End-Right, [3] End-Left.
 */
struct GL3D_quadrangle_f32_S
{
    /**
     * Array of 4 points forming the 3D polygon.
     * Order: [0] Start-Left, [1] Start-Right, [2] End-right, [3] End-left
     */
    struct GL3D_vector_f32_S points[4];
};

/**
 * \brief Triangular 3D mesh element defined by three vertices and plane equation coefficients.
 *
 * \details Represents a single triangle in 3D space with three 3D floating-point vertices
 *          (p1, p2, p3) and plane equation coefficients (a, b, c, d) satisfying ax + by + cz + d = 0.
 */
struct GL3D_mesh_triangle_S
{
    /* Utilizing the native GL3D vector struct to avoid raw arrays */
    struct GL3D_vector_f32_S p1;
    struct GL3D_vector_f32_S p2;
    struct GL3D_vector_f32_S p3;

    /* Plane Equation: Ax + By + Cz + D = 0 */
    f32 a;
    f32 b;
    f32 c;
    f32 d;
};

/**
 * \brief Mesh segment structure consisting of two triangles.
 *
 * \details Represents a segment composed of two adjacent 3D mesh triangles (tri1 and tri2)
 *          forming a 3D surface mesh element.
 */
struct GL3D_mesh_seg_S
{
    struct GL3D_mesh_triangle_S tri1;
    struct GL3D_mesh_triangle_S tri2;
};

/**
 * \brief 3-dimensional frame that represents point in space + orientation of that point
 */
struct GL3D_frame_f32_S
{
    struct GL3D_vector_f32_S p;
    struct GL3D_quaternion_S quat;
};

/**
 * \brief Rotation expressed in terms of Tait-Bryan angles (variant of Euler angles)
 *
 * Tait-Bryan angles are used here since they are more commonly used and easier to visualise
 *
 * \see https://en.wikipedia.org/wiki/Euler_angles#Tait%E2%80%93Bryan_angles
 */
struct GL3D_tb_angles_f32_S
{
    /**
     * \brief Rotation around Z axis.
     *
     * Positive direction of rotation is defined as a rotation from positive X axis to positive Y axis
     */
    f32 yaw;
    /**
     * \brief Rotation around Y' axis
     *
     * (Y axis rotated by "yaw" degrees around Z axis)
     *
     * Positive direction of rotation is defined as a rotation from positive Z axis to positive X axis
     *
     * NOTE: in a right-handed coord. system orientation with Z axis pointed upwards,
     * the pitch is NEGATIVE when the angle is pointed upwards
     */
    f32 pitch;
    /**
     * \brief Rotation around X'' axis
     *
     * (X axis rotated by "yaw" degrees around Z axis, and then "pitch" degrees around Y' axis)
     *
     * Positive direction of rotation is defined as a rotation from positive Y axis to positive Z axis
     */
    f32 roll;
};

/**
 * \brief Rotation by a specific angle around an axis defined by unit vector (x, y, z)
 *
 * \see https://en.wikipedia.org/wiki/Axis%E2%80%93angle_representation
 */
struct GL3D_axis_angle_f32_S
{
    struct GL3D_vector_f32_S axis;
    f32 angle;
};

/**
 * \brief Represents the continuous 3D surface mesh of the active route or local map
 *
 * \details Contains an array of sequential 3D quadrangles defining the drivable surface,
 *          along with corresponding topological lane and area IDs and the active quad count.
 */
struct GL3D_map_mesh_S
{
    /* Array of sequential quads making up the map surface */
    struct GL3D_quadrangle_S quads[GL3D_MAX_NUM_QUADS];

    /* Topological ID of the lane each quad belongs to */
    u32 lane_ids[GL3D_MAX_NUM_QUADS];

    /* Topological ID of the parent area each quad belongs to */
    u32 area_ids[GL3D_MAX_NUM_QUADS];

    /* Number of active quads in this mesh */
    u16 num_quads;
};

/**
 * \brief Camera intrinsic parameters for 3D-to-2D image projection
 *
 * \details Standard pinhole camera model intrinsic parameters for projecting
 *          3D points in the camera optical frame into 2D image coordinates.
 */
struct GL3D_camera_intrinsics_f32_S
{
    f32 fx; /**< Focal length in X (pixels) */
    f32 fy; /**< Focal length in Y (pixels) */
    f32 cx; /**< Principal point X (image center in pixels) */
    f32 cy; /**< Principal point Y (image center in pixels) */
};

/**
 * \}
 */

#ifdef __cplusplus
}
#endif

#endif  /* I_GL3DFLOAT_TYPES_H */
