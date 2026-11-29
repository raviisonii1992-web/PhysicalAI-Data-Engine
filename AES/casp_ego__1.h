/*============================================================================*/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Laiernstrasse 12                                                         */
/*   74321 Bietigheim-Bissingen                                               */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/*============================================================================*/

/**
 * \file casp_ego.h
 * \ingroup CASP
 * \brief Odometrie Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_ego.h
 * Architect: Dominik Lenk
 * Owner:     Dominik Lenk
 * User:      aharbi
 * Date:      2026-06-01 09:52:00
 *
 */

#ifndef I_CASP_EGO_H
#define I_CASP_EGO_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_mat.h"

#include "mtlifloat_types.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 */
enum CASP_drive_system_E
{
    /**
     * 2 Wheel drive and drive axle is rear
     */
    CASP_DS_2WD_REAR = 0,
    /**
     * 2 Wheel drive and drive axle is front
     */
    CASP_DS_2WD_FRONT = 1,
    /**
     * 4 Wheel drive and drive axle is front and rear
     */
    CASP_DS_4WD = 2
};

/**
 * Generic enumeration for driving direction.
 */
enum CASP_dr_dir_E
{
    /**
     * Moving backward or recommended driving direction is backward.
     */
    CASP_DD_BACKWARD = -1,
    /**
     * Direction is unknown or no driving direction recommendation.
     */
    CASP_DD_UNKNOWN = 0,
    /**
     * Moving forward or recommended driving direction is forward.
     */
    CASP_DD_FORWARD = 1
};

/**
 */
enum CASP_gear_state_E
{
    /**
     */
    CASP_GEAR_ST_INVALID = 0,
    /**
     * TODO
     */
    CASP_GEAR_ST_PARK = 1,
    /**
     * TODO
     */
    CASP_GEAR_ST_REVERSE = 2,
    /**
     * TODO
     */
    CASP_GEAR_ST_NEUTRAL = 3,
    /**
     * TODO
     */
    CASP_GEAR_ST_DRIVE = 4
};

/**
 * Source of the steering friction parameter
 */
enum CASP_friction_source_status_E
{
    /**
     * Real-time estimation from current cycle
     */
    CASP_FSS_CURRENT_RLS = 0,
    /**
     * Held estimation from previous cycle
     */
    CASP_FSS_PREVIOUS_RLS = 1,
    /**
     * Stored value loaded from non-volatile memory
     */
    CASP_FSS_NVM = 2,
    /**
     * Default value from factory temperature table
     */
    CASP_FSS_FACTORY = 3
};

/**
 */
struct CASP_vel_S
{
    /**
     * Longitudinal component.
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 x_cmps;
    /**
     * Lateral component.
     * 
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 y_cmps;
};

/**
 */
struct CASP_accel_S
{
    /**
     * Longitudinal component.
     * 
     * Range: [-1000, 1000]
     * Unit: Centimeters per Squaresecond
     */
    si16 x_cmps2;
    /**
     * Lateral component.
     * 
     * Range: [-1000, 1000]
     * Unit: Centimeters per Squaresecond
     */
    si16 y_cmps2;
};

/**
 */
struct CASP_accel_sensor_S
{
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T calibration_completed;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T error;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T failed;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T inhibit;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T status_abnormal;
};

/**
 */
struct CASP_accel_sensor_status_S
{
    /**
     */
    struct CASP_accel_sensor_S lat;
    /**
     */
    struct CASP_accel_sensor_S longitud;
};

/**
 */
struct CASP_yaw_rate_status_S
{
    /**
     * 
     * Range: [-103, 152]
     * Unit: Celsius
     */
    si16 temperature;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T calibration_complete;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T sensor_abnormal;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T sensor_error;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T sensor_failed;
    /**
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T sensor_inhibit;
};

/**
 */
struct CASP_ego_path_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct CASP_polynomial_S polynom;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * maximum distance in longitudinal direction
     * 
     * Range: [0, 255]
     * Unit: Meters
     */
    u8 max_x_dist_m;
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

/**
 */
struct CASP_ego_path_gen_S
{
    /**
     * 
     * Unit: Multi-Dimension
     */
    struct MTLI_cubic_polynomial_f32_S polynom;
    /**
     * current curvature the host is driving in. Can be based on yaw rate, wheel angle and/or lateral acceleration,
     * unit: 1/m
     * 
     * Range: [0.F, 1.F]
     * Unit: 1/m
     */
    f32 current_curvature_1m;
    /**
     * predicted curvature of the ego path, unit: 1/m
     * 
     * Range: [0.F, 1.F]
     * Unit: 1/m
     */
    f32 predicted_curvature_1m;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * 
     * Range: [0, 255]
     * Unit: Meters
     */
    u8 max_x_dist_m;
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

/**
 */
struct CASP_host_state_S
{
    /**
     * Current host vehicles acceleration represented by longitudinal and lateral component in cartesian coordinates.
     * 
     * Unit: Centimeters per Squaresecond
     */
    struct CASP_accel_S accel_cmps2;
    /**
     * Current host vehicle velocity represented by longitudinal and lateral component in cartesian coordinates.
     * 
     * Unit: Centimeters per Second
     */
    struct CASP_vel_S vel_cmps;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Steering angle offset
     * 
     * Range: [-6000, 6000]
     * Unit: Decidegree
     */
    si16 steer_angle_offset_ddeg;
    /**
     * Current angular orientation of the host vehicles steering wheel angle
     * origin is defined by the orientation of the steering wheel when driving straight. Defined as positive if the
     * steering wheel is turned with the meaning to drive a left turn in forward direction.
     * 
     * Range: [-6000, 6000]
     * Unit: Decidegree
     */
    si16 steer_wheel_angle_ddeg;
    /**
     * Current change rate of the host vehicles steering wheel angle.
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Decidegree per Second
     */
    si16 steer_wheel_angle_vel_ddegps;
    /**
     * steering wheel torque
     * 
     * Range: [-10000, 10000]
     * Unit: Millinewtonmeters
     */
    si16 steer_wheel_torque_mnm;
    /**
     * Change rate of the host vehicles orientation.
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Milliradiants per Second
     */
    si16 yaw_rate_mradps;
    /**
     * yaw rate offset
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: Milliradiants per Second
     */
    si16 yaw_rate_offset_mradps;
    /**
     * driver hands off time
     * 
     * Range: [0, 65535]
     * Unit: Milliseconds
     */
    u16 hands_off_time_ms;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * rear wheels blockage detected flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T rear_wheels_blockage_detected;
    /**
     * spinning wheel detected flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T spinning_wheel_detected;
    /**
     * standstill detected flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T stand_still_detected;
    /**
     * steering wheel offset abnormal flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T steer_wheel_offset_abnormal;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     * vehicle speed valid flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T vehicle_speed_valid;
    /**
     * yaw rate abnormal flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T yaw_rate_abnormal;
    /**
     * yaw rate offset abnormal flag
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T yaw_rate_offset_abnormal;
};

/**
 */
struct CASP_host_state_base_S
{
    /**
     * Change rate of the host vehicles orientation.
     * 
     * Unit: deg/s
     */
    f32 yaw_rate_degps;
    /**
     * Bias of the change rate of the host vehicles orientation.
     * 
     * Unit: deg/s
     */
    f32 yaw_rate_offset_degps;
    /**
     * Longitudinal component of current host vehicle velocity represented in cartesian coordinates.
     * 
     * Unit: m/s
     */
    f32 velocity_long_mps;
    /**
     * Lateral component of current host vehicle velocity represented in cartesian coordinates.
     * 
     * Unit: m/s
     */
    f32 velocity_lat_mps;
    /**
     * Timestamp
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Current angular orientation of the host vehicles steering wheel angle
     * origin is defined by the orientation of the steering wheel when driving straight. Defined as positive if the
     * steering wheel is turned with the meaning to drive a left turn in forward direction.
     * 
     * Range: [-6000, 6000]
     * Unit: ddeg
     */
    si16 steer_wheel_angle_ddeg;
    /**
     * Bias of the current change rate of the host vehicles steering wheel angle (positive is turning to the left).
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: ddeg
     */
    si16 steer_wheel_angle_offset_ddeg;
    /**
     * Current change rate of the host vehicles steering wheel angle (positive is turning to the left).
     * 
     * Range: [-2^15, (2^15)-1]
     */
    si16 steer_wheel_angle_vel_ddegps;
    /**
     * Torque applied on the steering wheel.
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: mNm
     */
    si16 steer_wheel_torque_mnm;
    /**
     * Longitudinal component of current host vehicle acceleration represented in cartesian coordinates.
     * 
     * Range: [-10000, 10000]
     * Unit: mm/s^2
     */
    si16 acceleration_long_mmpss;
    /**
     * Lateral component of current host vehicle acceleration represented in cartesian coordinates.
     * 
     * Range: [-10000, 10000]
     * Unit: mm/s^2
     */
    si16 acceleration_lat_mmpss;
    /**
     * Driver hands off time.
     * TODO: This is added here to enable switch from XJMB host state to host state base, it might have to move to a
     * struct coming from DMOD/DIVA once EGMO replaces ODOM.
     * 
     * Range: [0U, 65535U]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_10th_s;
    /**
     * The computed hands off time computed by the internal hands off algorithm
     * In case there is no external hands_off_time used, this signal will have the same value as
     * 'hands_off_time_10th_s'.
     * 
     * Range: [0U, 65535U]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_internal_10th_s;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * Direction of driving
     */
    enum CASP_dr_dir_E driving_direction;
    /**
     * Information whether the turn indicator is set.
     */
    enum CASP_blinker_info_E blinker_info;
    /**
     * Is in standstill
     * 
     * Range: [false, true]
     */
    bool_T standstill;
    /**
     * If the odometrie is valid and can be used, i.e. this refers on wheel_spinning, rear_wheel_blockage or
     * valid_vehicle_speed
     * 
     * Range: [false, true]
     */
    bool_T odometrie_valid;
    /**
     * steering wheel offset abnormal flag
     * 
     * Range: [false, true]
     */
    bool_T steer_wheel_offset_abnormal;
    /**
     * yaw rate abnormal flag
     * 
     * Range: [false, true]
     */
    bool_T yaw_rate_abnormal;
    /**
     * yaw rate offset abnormal flag
     * 
     * Range: [false, true]
     */
    bool_T yaw_rate_offset_abnormal;
    /**
     * Output valid
     * 
     * Range: [false, true]
     */
    bool_T valid;
};

/**
 * Online calibration status of hands-off detection
 */
struct CASP_online_calibration_status_S
{
    /**
     * Friction compensated steering wheel torque.
     *
     * Range: [-32.768F, 32.767F]
     * Unit: Nm
     */
    f32 corrected_torque;
    /**
     * Source of the steering friction parameter
     */
    enum CASP_friction_source_status_E friction_source_status;
    /**
     * Frequency-based touch detection status for online calibration.
     *
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T is_online_hands_on;
};

/**
 * Driver hands off steering wheel info
 */
struct CASP_hands_off_info_S
{
    /**
     * Operational status of the online calibration pipeline.
     */
    struct CASP_online_calibration_status_S online_calib_status;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, U32_MAX]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * The hands off time computed by HOD module based on external HOD signal. In case there is no external
     * hands_off_time used, this signal will have the same value as 'hands_off_time_internal_10th_s'
     * 
     * Range: [0U, U16_MAX]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_10th_s;
    /**
     * The hands off time computed by the internal hands off algorithm.
     * 
     * Range: [0U, U16_MAX]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_internal_10th_s;
    /**
     * The hands off time computed by the neural network based approach.
     * Note: Forwarded based on input from HODN (if available).
     * 
     * Range: [0U, U16_MAX]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_nn_10th_s;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, U8_MAX]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 * Hands Off information calculated by the neural network
 */
struct CASP_hands_off_info_nn_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, U32_MAX]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * The hands off time computed by the neural network based approach.
     * 
     * Range: [0U, U16_MAX]
     * Unit: s
     * Scaling: 0.1
     */
    u16 hands_off_time_nn_10th_s;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, U8_MAX]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_road_load_estimation_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Acceleration when no torque applied to the wheels.
     * 
     * Range: [-10000, 10000]
     * Unit: mm/s^2
     */
    si16 coast_acceleration_mmpss;
    /**
     * Mimimum acceleration when slowing down with powertrain.
     * 
     * Range: [-10000, 10000]
     * Unit: mm/s^2
     */
    si16 pwt_brake_acceleration_mmpss;
    /**
     * Estimated vehicle weight
     * 
     * Range: [0, 10000]
     * Unit: kg
     */
    u16 estimated_vehicle_mass_kg;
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

/**
 */
struct CASP_road_angle_estimation_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Estimated gradient.
     * Positive values indicate going uphill, negative downhill.
     * 
     * Range: [-10000, 10000]
     * Unit: %
     * Scaling: 0.01
     */
    si16 estimated_gradient_100thperc;
    /**
     * Estimated road banking angle.
     * Clockwise angle, i.e. positive angle reflects road with slope going down towards the right.
     * 
     * Range: [-500, 500]
     * Unit: mrad
     */
    si16 estimated_banking_mrad;
    /**
     * Filtered longitudinal acceleration, also slope compensated
     * 
     * Range: [-10000, 10000]
     * Unit: mm/s^2
     */
    si16 acceleration_long_filtered_mmpss;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, 255U]
     * Unit: Element
     */
    u8 update_count;
    /**
     * Whether the value provided via 'estimated_gradient_100thperc' should be considered valid.
     * If FALSE the estimation is not active or has some issue which prevents it outputting usable values.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T estimated_gradient_valid;
    /**
     * Whether the value provided via 'estimated_banking_mrad' should be considered valid.
     * If FALSE the estimation is not active or has some issue which prevents it outputting usable values.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T estimated_banking_valid;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_EGO_H */
