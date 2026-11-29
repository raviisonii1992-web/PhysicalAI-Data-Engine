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

/** \file cafc.h
 *
 * \ingroup cafc
 * \brief   CAFC configurations.
 *
 */
 
#ifndef I_CAFC_H
#define I_CAFC_H

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"
#include "gl2dfloat_types.h"
#include "objc.h"

#ifdef __cplusplus
extern "C"{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
#define CAFC_PEDESTRIAN_ID_OFFSET        100U
#define CAFC_TURTLE_N_PTS                 20U

#define CAFC_MIN_DIST_TURTLE_PTS_MM     5000
/* Squared distance between points in the saved ego history path */
#define CAFC_MIN_DIST_TURTLE_PTS_SQ_MM2 (f32)(CAFC_MIN_DIST_TURTLE_PTS_MM * CAFC_MIN_DIST_TURTLE_PTS_MM)

#define CAFC_MAX_NUM_DYN_FEATURES       (OBJC_MAX_NUM_EXT_DYN_OBJS + OBJC_MAX_NUM_DYN_OBJECTS)
/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/

/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
/**
 * Sensitivity level for forward collision warning (FCW).
 * The higher the sensitivity level, the higher the ttc threshold and thus
 * the earlier the driver warning.
 */
enum CAFC_fcw_sensitivity_E
{
    /**
     * FCW sensitivity low, i.e. late warning.
     */
    CAFC_FCW_SENSITIVITY_LOW = 0,
    /**
     * FCW sensitivity mid, i.e. standard warning time.
     */
    CAFC_FCW_SENSITIVITY_MID = 1,
    /**
     * FCW sensitivity high, i.e. early warning.
     */
    CAFC_FCW_SENSITIVITY_HIGH = 2
};

/**
 */
enum CAFC_reference_point_type_E
{
    /**
     * The reference point is located at the left corner of the front edge. The front edge is defined by the
     * orientation of the box to be the edge in the direction of movement. This defines also left and right as seen in
     * the direction of the orientation.
     */
    CAFC_RPT_FRONT_LEFT_CORNER = 0,
    /**
     * The reference point is located at the right corner of the front edge. The front edge is defined by the
     * orientation of the box to be the edge in the direction of movement.. This defines also left and right as seen in
     * the direction of the orientation.
     */
    CAFC_RPT_FRONT_RIGHT_CORNER,
    /**
     * The reference point is located at the right corner of the rear edge. The rear edge is defined to be the opposite
     * to the front edge. As for the front edge left and right are defined with respect to the direction of the
     * orientation (direction of movement).
     */
    CAFC_RPT_REAR_RIGHT_CORNER,
    /**
     * The reference point is located at the left corner of the rear edge. The rear edge is defined to be the opposite
     * to the front edge. As for the front edge left and right are defined with respect to the direction of the
     * orientation (direction of movement).
     */
    CAFC_RPT_REAR_LEFT_CORNER,
    /**
     * The reference point is located at the center of the front edge. The front edge is defined by the orientation of
     * the box  to be the edge in the direction of movement
     */
    CAFC_RPT_CENTER_OF_FRONT_EDGE,
    /**
     * The reference point is located at the center of the right edge. The right edge is defined by the orientation of
     * the box to be the edge at the left side  in the direction of movement
     */
    CAFC_RPT_CENTER_OF_RIGHT_EDGE,
    /**
     * The reference point is located at the center of the rear edge. The rear edge is defined to be the opposite to
     * the front edge.
     */
    CAFC_RPT_CENTER_OF_REAR_EDGE,
    /**
     * The reference point is located at the center of the left edge. The left edge is defined by the orientation of
     * the box to be the edge at the left side  in the direction of movement.
     */
    CAFC_RPT_CENTER_OF_LEFT_EDGE,
    /**
     * The reference point is located at the center of the box.
     */
    CAFC_RPT_BOX_CENTER
};

enum CAFC_alert_level_E
{
    CAFC_ALERT_NONE = 0,
    CAFC_ALERT_INFO,
    CAFC_ALERT_WARN_LV1,
    CAFC_ALERT_WARN_LV2 /* This level is not used by all projects. Depends on the CAFS configuration */
};

struct CAFC_alert_object_S
{
    /**
     * X Position of the object in cm
     */
    si32 x_cm;
    /**
     * Y Position of the object in cm
     */
    si32 y_cm;
    /**
     * Longitudinal distance to collision, the distance needed to be driven for collision to happen, currently used for RCW.
     */
    si32 dtc_long_mm;
    /**
     * Relative velocity of the object (along x axis) in cm/s
     */
    si16 rel_vel_x_cmps;
    /**
     * Relative velocity of the object (along y axis) in cm/s
     */
    si16 rel_vel_y_cmps;
     /**
     * Longitiudnal acceleration of the object (along x axis) in mm/s^2
     */
    si16 long_acc_mm_p_s2;
    /**
     * Lateral acceleration of the object (along y axis) in mm/s^2
     */
    si16 lat_acc_mm_p_s2;
    /**
     * Length of the object in cm
     */
    u16 length_cm;
    /**
     * Width of the object in cm
     */
    u16 width_cm;
    /**
     * Orientation of the object in u16f
     */
    u16 theta_u16f;
    /**
     * Time to entry of the object into the driving tube (or warning zone in case of CAFS).
     */
    u16 tte_ms;
    /**
     * ID of the object as provided by the tracker. In case the internal tracker is used:
     * ID from 0 to 99 indicates that it is a extended target
     * ID from 100 to 200 indicates that it is a pedestrian
     *              (to get the corresponding information from OBJD subtract 100 and all the PD interface).
     */
    u8 id;
    /**
     * Classification of the type of object
     */
    enum OBJC_dyn_obj_type_E classification;
    /**
     * Existence probability (%) of the object
     */
    u8 existence_probability;
    /**
     * Says if the alert object is valid.
     * Note: There can be a CTA alert with no valid object due to hysteresis.
     */
    bool_T is_valid;
};

struct CAFC_cta_alert_info_S
{
    struct CAFC_alert_object_S left_alert_object;
    struct CAFC_alert_object_S right_alert_object;
    enum CAFC_alert_level_E left_alert;
    enum CAFC_alert_level_E right_alert;
    bool_T is_active;
};

/**
 * Target cta information
 */
enum CAFC_target_cta_E
{
    /**
     * Target is not perpendicular to the host driving tube
     */
    CAFC_CTA_NONE = 0,
    /**
     * Target is perpendicular to the host driving tube and it is coming from the left of the host.
     */
    CAFC_CTA_LEFT,
    /**
     * Target is perpendicular to the host driving tube and it is coming from the right of the host.
     */
    CAFC_CTA_RIGHT
};

/**
 * Emergency braking state
 */
enum CAFC_brake_request_state_E
{
    /**
     * No braking
     */
    CAFC_BRS_OFF = 0,
    /**
     * Prefill the breaks
     */
    CAFC_BRS_PREFILL,
    /**
     * Brake for driver warning
     */
    CAFC_BRS_WARN_BRAKE,
    /**
     * Do partial braking
     */
    CAFC_BRS_PART_BRAKE,
    /**
     * Do full braking
     */
    CAFC_BRS_FULL_BRAKE,
    /**
     * Do driver brake support
     */
    CAFC_BRS_DBS_BRAKE
};

/**
 * Emergency brake warning for the HMI
 */
enum CAFC_brake_hmi_warning_E
{
    /**
     * No Warning
     */
    CAFC_BHW_WARNING_OFF = 0,
    /**
     * Only break display warning
     */
    CAFC_BHW_WARNING_DISPLAY,
    /**
     * Break audio warning
     */
    CAFC_BHW_WARNING_AUDIO,
    /**
     * Break haptic warning
     */
    CAFC_BHW_WARNING_HAPTIC
};

struct CAFS_dt_intersection_pt_info_S
{
    /**
     * The corrected time to intersection for the ego vehicle.
     *
     * Range: [0, (2^16)-1]
     */
    u16 time_to_intersection_ms;
    /**
     * The distance from the ego vehicle to the intersection point of the target with the DT.
     *
     * Range: [0, (2^16)-1]
     */
    si16 distance_to_intersection_cm;
    /**
     * The time the target needs to reach this intersection.
     *
     * Range: [0, (2^16)-1]
     */
    u16 target_tti_ms;
};

/**
 * Object with potential collision course to host vehicle
 */
struct CAFC_collision_target_S
{
    /**
     * Represents the point in time when the associated information item was created.
     *
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_2us;
    /**
     * Relevant map object data
     */
    struct CAFC_alert_object_S object_data;
    /**
     * Info about the host and target at the point where the target enters the DT
     */
    struct CAFS_dt_intersection_pt_info_S pt_of_entry;
    /**
     * Info about the host and target at the point where the target enters the intervall when the relative velocity has to be used
     */
    struct CAFS_dt_intersection_pt_info_S pt_of_entry_rel;
    /**
     * Info about the host and target at the point where the target exits the DT
     */
    struct CAFS_dt_intersection_pt_info_S pt_of_exit;
    /* Keep TTC and DTC here for now, for e.g. RCW which also uses this interface. */
    /**
     * The time remaining for the ego vehicle to have a collision with the target if the vehicle maintained the same
     * velocity and acceleration values.
     *
     * Range: [0, (2^16)-1]
     */
    u16 time_to_collision_ms;
    /**
     * The time remaining for the ego vehicle to have a collision with the target if the vehicle stopped braking now
     * i.e. resumed normal driving with accel = 0.
     *
     * Range: [0, (2^16)-1]
     */
    u16 time_to_collision_no_brake_ms;
    /**
     * The distance from the ego vehicle to the collision point with the target.
     *
     * Range: [0, (2^16)-1]
     */
    u16 distance_to_collision_cm;
    /**
     * The target velocity at the entry point of the relative velocity time intervall projected onto the host driving tube orientation at that point.
     * Unit: centimeter per second
     */
    si16 projected_target_velocity_cmps;
    /**
     * The angle at which the target enters the host DT.
     */
    u16 target_angel_at_poe_rel_u16;
    /**
     * Indicator of target location for CTA.
     */
    enum CAFC_target_cta_E target_cta_info;
    /**
     * True when there is a collsion between host and target which can be avoided, Flase if there is no collision, or it can't be avoided.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T has_collision;
    /**
     * Flag is revelvant for EBPL only:
     * True when the obejct was filtered out for some reason, false if it is not filtered.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_filtered;
    /**
     * Flag is relevant for EBPL only and only if CV aeb is run on top of aeb based on internal tracker data.
     * Flag indicating whether the alert object can potentially bee seen by cv.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T in_cv_fov;
    /**
     * Flag is relevant for EBPL only:
     * For systems that should only brake on objects outside the Front Cam FoV,
     * only keep the primary target if the front cam is agnostic about this object, i.e. dead prob ~50%.
     * else set it to invalid. This will prevent EBPL from initiating a new brake event on it.
     * (but EBPL can continue an ongoing brake event)
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T is_valid;
};

/**
 * List of all objects with potential collision with host
 */
struct CAFC_collision_target_list_S
{
    /**
     * Array containing all objects
     */
    struct CAFC_collision_target_S coll_target_list[OBJC_MAX_NUM_EXT_DYN_OBJS + OBJC_MAX_NUM_DYN_OBJECTS];
    /**
     * Number of objects inside the list
     */
    u8 num_targets;
};


/**
 * Control break signal
 */
struct CAFC_brake_control_S
{
    /**
     * Represents the point in time when the associated information item was created.
     *
     * Range: [0, 2^32-1]
     * Unit: 2us
     */
    u32 timestamp_2us;
    /**
     * Function output value of requested deceleration of the host vehicle to be sent to the host vehicles braking
     * system.
     *
     * Range: [-2^15, (2^15)-1]
     * Unit: cm/s^2
     */
    si16 decel_request_cmps2;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     *
     * Range: [0, 255]
     * Unit: Count
     */
    u8 update_count;
    /**
     * If deceleration request value is valid and should be sent to the host vehicles braking system.
     */
    enum CAFC_brake_request_state_E decel_state;
    /**
     * HMI Warning braking state
     */
    enum CAFC_brake_hmi_warning_E hmi_state;
    /**
     * Valid has to be True. Data validity is currently not checked.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

struct CAFC_longitud_control_S
{
    /**
     * Represents the point in time when the associated information item was created.
     *
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * ACC Target Acceleration/Deceleration
     *
     * Range: [-2048, 2047]
     * Unit: Centimeters per Squaresecond
     */
    si16 acc_accel_request_cmps2;
    /**
     * real distance
     *
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 acc_real_dist_cm;
    /**
     * ACC set speed
     *
     * Range: [0, 7083]
     * Unit: Centimeters per Second
     */
    u16 acc_setspeed_cmps;
    /**
     * target distance
     *
     * Range: [0, 65535]
     * Unit: Centimeters
     */
    u16 acc_target_dist_cm;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     *
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

struct CAFC_rear_ego_path_S
{
    struct GL2D_point32_S turtle_points_m[CAFC_TURTLE_N_PTS];
};

struct CAFC_alert_status_S
{
    /* Bit 0-2: Reserved */
    /* Bit 3-4: Right alert */
    /* Bit 5-6: Left alert */
    /* Bit 7: System state */
    /* Blind spot warning */
    u8 bsw;
    /* Closing vehicle warning */
    u8 cvw;
    /* Front cross traffic alert */
    u8 fcta;
    /* Rear cross traffic alert */
    u8 rcta;
    /* Door opening warning system */
    u8 dows;
    /* Rear collision warning */
    u8 rcw;
    /* Blind spot information system */
    u8 bsis;
    /* Blind spot information system - trailer */
    u8 bsis_trailer;
    /* Moving off information system */
    u8 mois;
};

enum CAFC_collision_target_type_E
{
    CAFC_COLLISION_TARGET_UNKNOWN,
    CAFC_COLLISION_TARGET_STATIC,
    CAFC_COLLISION_TARGET_PEDESTRIAN,
    CAFC_COLLISION_TARGET_EXTENDED,
    CAFC_COLLISION_TARGET_ERROR
};

struct CAFC_collision_target_info_S
{
    enum CAFC_collision_target_type_E collision_target_type;
    u16 ego_veh_speed_100thkph;
    u8 idx;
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
#if (F_DAS_CAFS_AEB_1 == F_DAS_ON)
void CAFC_GetCollisionTarget(
    struct CAFC_collision_target_S* const p_collision_target);

void CAFC_GetCollisionTargetList(struct CAFC_collision_target_list_S* const p_collision_target_list);
void CAFC_GetSideTargetList(struct CAFC_collision_target_list_S* const p_side_target_list);

#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
void CAFC_GetCollisionTargetCv(struct CAFC_collision_target_S* const p_collision_target);
#endif

void CAFC_GetBrakeControlInfo(
    struct CAFC_brake_control_S* const p_brake_control);

# ifdef XCAFS_DBG_ENABLE
enum CAFC_collision_target_type_E CAFC_GetCollisionTargetType(void);
const struct CAFC_collision_target_info_S* CAFC_GetCollisionTargetInfo(void);
#  if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
enum CAFC_collision_target_type_E CAFC_GetCollisionTargetTypeCv(void);
const struct CAFC_collision_target_info_S* CAFC_GetCollisionTargetInfoCv(void);
bool_T IsBrakeControlOverwrittenByCvAeb(void);
#  endif /* (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON) */
# endif /* XCAFS_DBG_ENABLE */
#endif

#if ((F_DAS_CAFS_LCAS_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_DOWS_1 == F_DAS_ON) || (F_DAS_CAFS_RCWA_1 == F_DAS_ON) || (F_DAS_CAFS_MOIS_1 == F_DAS_ON) || (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON))
void CAFC_GetAlertStatus(struct CAFC_alert_status_S* const p_alert_status);
#endif

void CAFC_SetObjectInfo(struct CAFC_alert_object_S* const object,
                        const u8 cta_track_id,
                        const u16 tte_ms,
                        const f32 host_speed_cmps,
                        const f32 host_yaw_rate_rad_s
#if (F_DAS_CAFS_CV_AEB_1 == F_DAS_ON)
                        ,const bool_T external_tracker_mode
#endif
                        );

void CAFC_GetRelativeRearEgoPath(
    struct CAFC_rear_ego_path_S* p_rear_ego_path_ego,
    const struct GL2D_frame32_S* p_current_frame);

#if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
void CAFC_GetRctaAlert(struct CAFC_cta_alert_info_S* alert);
#endif /* (F_DAS_CAFS_RCTA_1 == F_DAS_ON) */

#if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
void CAFC_GetFctaAlert(struct CAFC_cta_alert_info_S* alert);
#endif /* (F_DAS_CAFS_FCTA_1 == F_DAS_ON) */

#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
void CAFC_GetDowAlert(struct CAFC_cta_alert_info_S* alert);
#endif /* (F_DAS_CAFS_DOWS_1 == F_DAS_ON) */

#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
void CAFC_GetRcwmCollisionTargetInfo(
    struct CAFC_alert_object_S* const p_collision_target);
#endif /* (F_DAS_CAFS_RCWA_1 == F_DAS_ON) */

#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
void CAFC_GetBswAlert(struct CAFC_cta_alert_info_S* const alert);
void CAFC_GetCvwAlert(struct CAFC_cta_alert_info_S* const alert);
#endif /* (F_DAS_CAFS_LCAS_1 == F_DAS_ON) */


#ifdef __cplusplus
}
#endif

#endif  /* I_CAFC_H */
