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
 * \file casp_ctl.h
 * \ingroup CASP
 * \brief Motion Control Subsystem Definitions
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_ctl.h
 * Architect: Dominik Lenk
 * Owner:     Urs Bohrmann
 * User:      dlenk
 * Date:      2026-01-29 13:23:58
 *
 */

#ifndef I_CASP_CTL_H
#define I_CASP_CTL_H

#include "dfloat.h"
#include "dstdbool.h"
#include "dstdint.h"

#include "casp_fun.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * jerk levels that the controller can choose
 */
enum CASP_jerk_level_E
{
    /**
     */
    CASP_JL_UNKNOWN = 0,
    /**
     */
    CASP_JL_STEADY_STATE = 1,
    /**
     */
    CASP_JL_DYNAMIC_STATE = 2,
    /**
     */
    CASP_JL_APPROACH = 3,
    /**
     */
    CASP_JL_TARGET_ACCELERATING = 4,
    /**
     */
    CASP_JL_SLOW_DECEL = 5,
    /**
     */
    CASP_JL_CRITIC = 6,
    /**
     */
    CASP_JL_ELC = 7,
    /**
     */
    CASP_JL_CC = 8,
    /**
     */
    CASP_JL_TRAPEZOID = 9,
    /**
     */
    CASP_JL_CC_SHORT_TRANS = 10,
    /**
     */
    CASP_JL_CC_LONG_TRANS = 11,
    /**
     */
    CASP_JL_ACTIVED_STOPPED = 12,
    /**
     * Note: Previously called CASP_JL_VIRTUAL
     */
    CASP_JL_LOST = 13,
    /**
     */
    CASP_JL_FAST_TRG = 14,
    /**
     */
    CASP_JL_LOW_SPEED = 15,
    /**
     */
    CASP_JL_CURVE = 16,
    /**
     */
    CASP_JL_CURVE_LOW_SPEED = 17,
    /**
     */
    CASP_JL_CUTOUT = 18,
    /**
     */
    CASP_JL_CURVE_BRK = 19,
    /**
     */
    CASP_JL_CURVE_ACCEL = 20,
    /**
     */
    CASP_JL_CURVE_STDY = 21,
    /**
     */
    CASP_JL_CURVE_REL = 22,
    /**
     */
    CASP_JL_LOW_AGE_TARGET = 23,
    /**
     */
    CASP_JL_TARGET_ACCEL_UNDERTAKE = 24,
    /**
     */
    CASP_JL_SLOW_DECEL_UNDERTAKE = 25,
    /**
     */
    CASP_JL_CRITIC_UNDERTAKE = 26,
    /**
     */
    CASP_JL_NUM_ELEMENTS = 27
};

/**
 */
enum CASP_hold_status_request_E
{
    /**
     */
    CASP_HSR_NONE = 0,
    /**
     */
    CASP_HSR_HOLD = 1,
    /**
     */
    CASP_HSR_LAUNCH = 2,
    /**
     */
    CASP_HSR_STOPPING = 3
};

/**
 */
enum CASP_torque_ctrl_mode_E
{
    /**
     */
    CASP_TCM_NONE = 0,
    /**
     */
    CASP_TCM_EMERGENCY_BRAKE = 1,
    /**
     * Powertrain only (Cruise without brake).
     */
    CASP_TCM_PWT_ONLY = 2,
    /**
     * Brake only (no powertrain, e.g. MRM).
     */
    CASP_TCM_BRAKE_ONLY = 3,
    /**
     */
    CASP_TCM_FULL_CONTROL = 4,
    /**
     */
    CASP_TCM_DRIVER_OVERRIDE = 5
};

/**
 */
enum CASP_fusa_hands_off_violation_E
{
    /**
     * No warning flag raised.
     */
    CASP_FHOV_NONE = 0,
    /**
     * Warning flag level 1.
     */
    CASP_FHOV_LVL1 = 1,
    /**
     * Warning flag level 2.
     */
    CASP_FHOV_LVL2 = 2,
    /**
     * Warning flag level 3.
     */
    CASP_FHOV_LVL3 = 3,
    /**
     * Warning flag level 3, MRM level 1.
     */
    CASP_FHOV_LVL3_MRMLVL1 = 4,
    /**
     * Warning flag level 3, MRM level 2.
     */
    CASP_FHOV_LVL3_MRMLVL2 = 5,
    /**
     * Warning flag level 4.
     */
    CASP_FHOV_LVL4 = 6
};

/**
 * Provides the reason of the acceleration request
 */
enum CASP_accel_req_reason_E
{
    /**
     */
    CASP_RAQ_NONE = 0,
    /**
     */
    CASP_RAQ_SPEED_LIM = 1,
    /**
     * Adaptive curve control (only output this if host_speed > curve_speed)
     */
    CASP_RAQ_CURVE_ADAPTV = 2,
    /**
     */
    CASP_RAQ_CURVE_PRED = 3,
    /**
     */
    CASP_RAQ_PRE_BOOST = 4,
    /**
     * Deceleration requested by a lateral function (e.g. ELK or MRM)
     */
    CASP_RAQ_LAT_DECEL_REQ = 5,
    /**
     * Acceleration request based on undertake target
     */
    CASP_RAQ_UNDERTAKE_PREVENTION = 6,
    /**
     * Planning strategy to approach an intersection event (T-junction, give way, stop)
     */
    CASP_RAQ_INTERSECTION = 7,
    /**
     * Planning strategy to approach a roundabout event
     */
    CASP_RAQ_ROUNDABOUT = 8,
    /**
     * Planning strategy to approach a highway exit event
     */
    CASP_RAQ_HIGHWAY_EXIT = 9,
    /**
     */
    CASP_RAQ_TOLL_GATES = 10,
    /**
     */
    CASP_RAQ_CROSSING = 11,
    /**
     * Acceleration request based on lane change target
     */
    CASP_RAQ_LANE_CHANGE_TRGT = 12,
    /**
     * Acceleration request based on pedestrian
     */
    CASP_RAQ_PEDESTRIAN = 13,
    /**
     * Acceleration request from external (outside of ADSP)
     */
    CASP_RAQ_EXT_DECEL_REQ = 14
};

/**
 */
struct CASP_lat_control_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Optional
     * \Mapping: Debug interface
     * \Comment: Could be used for debug purposes if necessary
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * \Description: Curvature Request to be used to control the steering of the vehicle in case of an EPS curvature
     * interface
     * \Required: Mandatory for EPS with curvature interface
     * \Mapping: EPS with a curvature interface
     * 
     * Range: [-0.25F, 0.25F]
     * Unit: 1/m
     */
    f32 curvature_request_pm;
    /**
     * \Description: Steer Torque Request
     * \Required: Mandatory for EPS with a torque interface
     * \Mapping: EPS with a torque interface
     * \Comments: Signal should be converted to Nm and sent to an EPS with a torque interface
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: mNm
     */
    si16 lateral_torque_request_mnm;
    /**
     * \Description: Steering wheel Angle Request
     * \Required: Mandatory for EPS with an angle interface
     * \Mapping: EPS with an angle interface
     * \Comments: Signal should be converted to degrees and sent to an EPS with an angle interface
     * 
     * Range: [-2^15, (2^15)-1]
     * Unit: 100th degree
     */
    si16 steering_whl_ang_req_100thdeg;
    /**
     * \Description: The steering_control_factor is computed internally to ramp own the torque command (Fade in, Fade
     * out, Ramp down when the driver applies torque).
     * It can be used for vehicles with a steering wheel angle interfaces to ramp down the request externally.
     * \Required: Mandatory in some EPS interfaces that accept angle request + a torque ramp up/down level.
     * \Mapping: EPS interfaces that accept angle request + a torque ramp up/down level.
     * 
     * Range: [0, 100]
     * Scaling: 1
     */
    u8 steering_control_factor;
    /**
     * \Description: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Required: Optional
     * \Mapping: Debug interface
     * \Comment: Could be used for debug purposes if necessary
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * \Description: True when structure data is correct, False if data is incorrect.
     * \Required: Optional
     * \Mapping: Debug interface
     * \Comment: Could be used for debug purposes if necessary
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 */
struct CASP_longitud_control_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * ACC Target Acceleration/Deceleration
     * 
     * Range: [-2048, 2047]
     * Unit: cm/s^2
     */
    si16 acc_accel_request_cmps2;
    /**
     * ACC Target Acceleration/Deceleration raw
     * 
     * Range: [-2048, 2047]
     * Unit: cm/s^2
     */
    si16 acc_accel_request_raw_cmps2;
    /**
     * real distance
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 acc_real_dist_cm;
    /**
     * target distance
     * 
     * Range: [0, 65535]
     * Unit: cm
     */
    u16 acc_target_dist_cm;
    /**
     * absolute value of maximum jerk limit
     * 
     * Range: [0, 1000]
     * Unit: cm/s^3
     */
    u16 max_jerk_lim_cmps3;
    /**
     * absolute value of minimum jerk limit
     * 
     * Range: [0, 1000]
     * Unit: cm/s^3
     */
    u16 min_jerk_lim_cmps3;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Control mode required in case of control via engine/brake torque.
     */
    enum CASP_torque_ctrl_mode_E torque_control_mode;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * feedback signal from longitudinal controller to planning
 */
struct CASP_loct_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * acceleration request info as feedback to planning (with increased accuracy)
     * 
     * Range: [-20480, 20470]
     * Unit: mm/s^2
     */
    si16 accel_request_mmps2;
    /**
     * jerk level chosen by controller in the previous cycle
     */
    enum CASP_jerk_level_E jerk_level;
    /**
     * Enum to indicate the reason of the current acceleration request (e.g. undertake prevention, brake for curve,
     * ...)
     */
    enum CASP_accel_req_reason_E accel_request_reason;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * True when the acceleration request of the planning worker was used to calculate the output acceleration request
     * of the controller, False otherwise.
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T planning_inp_was_used;
    /**
     * Flag set to true when ego is exiting a roundabout. Based on odometry evaluation in LOCT
     * 
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T roundabout_exit_flag;
    /**
     * Flag set to true when ego is driving in a roundabout. Based on odometry evaluation in LOCT
     *
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T host_in_roundabout;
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
struct CASP_lot_torque_input_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: Yes
     * \Mapping: To be mapped to the time stamp of the data that is written into the structure.
     * \Comment:
     * 
     * Range: [0, 2^32-1]
     * Unit: microsecond
     */
    u32 timestamp_us;
    /**
     * \Description: Current brake cylinder pressure
     * \Required: Yes, if one of the both following conditions are fulfilled:
     *     1. brk_whl_trq_est_nm cannot be provided.
     *     2. req_whl_brk_trq_nm is used for braking (no deceleration interface).
     * \Mapping: Mapping to the brake pressure of the vehicle.
     * \Comment: Brake pressure can be used as replacement for brk_whl_trq_est_nm, in case the signal is not
     * (accurately) available. If brake pressure is used, the following parameters need to be configured:
     * var_cfg.brake_pressure_2_torque_cm3 & rles_cfg.brake_pressure_interface = TRUE
     * 
     * Range: [0, 12600]
     * Unit: kPa
     * Scaling: 1
     */
    si16 brk_pressure_kpa;
    /**
     * \Description: Current applied brake torque on wheel level.
     * \Required: If req_whl_brk_trq_nm is used for braking (no deceleration interface). Alternatively to this signal
     * brk_pressure_kpa can be filled.
     * \Mapping: Mapping to the actual brake torque feedback from the vehicle.
     * \Comment: Used for mass estimation (optionally if rles_cfg.mass_est_use_brake_torque == TRUE) and initialization
     * of the brake torque request. Configure  rles_cfg.brake_pressure_interface = FALSE
     * 
     * Range: [0, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 brk_whl_trq_est_nm;
    /**
     * \Description: Minimum current applied powertrain torque to drive off without rollback.
     * \Required: Optional
     * \Mapping: Minimum value of actual powertrain torque before the hold request can be released without rollback
     * during uphill launch. The signal is available in some specific vehicle architectures. If not available, the
     * value shall be filled with zero.
     * \Comment: Some brake systems provide this value and it can be mapped to this interface for more robust rollback
     * prevention. If not available, only the internal slope estimation will be used to put a threshold on powertrain
     * torque before releasing the hold request.
     * 
     * Range: [-32768, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 min_whl_trq_for_release_nm;
    /**
     * \Description: Minimum powertrain torque that can currently be requested.
     * \Required: Yes
     * \Mapping: The minimum powertrain wheel torque shall be provided as feedback by the powertrain. In case the
     * powertrain torque is provided on engine or crankshaft level, scaling with the gear ratio in the P1 layer is
     * necessary. The same holds if the powertrain torque is provided as a percentage of the maximum powertrain torque.
     * \Comment: The powertrain wheel torque request will be saturated to this value. Besides that, this determines the
     * switching point between engine torque and the brake request.
     * 
     * Range: [-32768, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 min_pwt_whl_trq_nm;
    /**
     * \Description: Maximum powertrain torque that can currently be requested.
     * \Required: Yes
     * \Mapping: The maximum powertrain wheel torque shall be provided as feedback by the powertrain. In case the
     * powertrain torque is provided on engine or crankshaft level, scaling with the gear ratio is necessary in the P1
     * layer. The same holds if the powertrain torque is provided as a percentage of the maximum powertrain torque.
     * \Comment: The powertrain wheel torque request will be saturated to this value.
     * 
     * Range: [-32768, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 max_pwt_whl_trq_nm;
    /**
     * \Description: Current applied wheel torque by the powertrain.
     * \Required: Yes
     * \Mapping: The actual powertrain wheel torque shall be provided as feedback by the powertrain. In case the
     * powertrain torque is provided on engine or crankshaft level, scaling with the gear ratio in the P1 layer is
     * necessary. The same holds if the powertrain torque is provided as a percentage of the maximum powertrain torque.
     * \Comment: The actual powertrain torque is used for estimation and control purposes.
     * 
     * Range: [-32768, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 est_pwt_whl_trq_nm;
    /**
     * \Description: Update count, increments at every update of the structure.
     * \Required: Yes
     * \Mapping: Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * \Comment: Used to determine if new data is available.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * \Description: Flag indicating if the brake wheel torque request is applied by the brake system.
     * \Required: If req_whl_brk_trq_nm is used for braking (no deceleration interface). 
     * \Mapping: Any condition that indicates that the req_whl_brk_trq_nm target or reference value is not realized by
     * the brake system, shall lead to this flag to be false.
     * \Comment: Used to avoid controller wind-up.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T is_brk_trq_transferred;
    /**
     * \Description: Flag indicating if the brake wheel torque request is applied by the brake system.
     * \Required: Yes
     * \Mapping: Any condition, except a gear change, that indicates that the req_whl_pwt_trq_nm target/reference is
     * not realized by the powertrain system, shall lead to this flag to be false.
     * \Comment: Used to avoid controller wind-up.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T is_pwt_trq_transferred;
    /**
     * \Description: Flag indicating if the vehicle brake system is currently holding the vehicle.
     * \Required: If the brake request shall be disabled in standstill to avoid overheating of the brake pump.
     * \Mapping: The vehicle shall provide feedback that hold_status_request is realized. If not, the brake request
     * will remain true in the standstill phases. Alternatively the signal can be faked in the P1 layer.
     * \Comment: Disabling the brake request (is_brk_ctrl_req) in standstill to avoid overheating of the brake pump. If
     * the flag is set always to false, the braking request will remain active in standstill.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T is_vehicle_hold;
    /**
     * \Description: Flag if the drivetrain is currently changing gear.
     * \Required: Yes, except some CVT, HEV and EV vehicles.
     * \Mapping: To the signal indicating that a gear change is in progress.
     * \Comment: Used to avoid controller wind-up.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T is_gear_shift_in_progress;
    /**
     * \Description: Flag indicating if the data in the structure contains valid data that can be used for further
     * processing.
     * \Required: Yes
     * \Mapping: True when structure data is correct, False if data is invalid.
     * \Comment:
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Longitudinal FuSa input:
 * -external error flags
 * -velocity
 * -brake pressed
 * 
 * All information needs to be provided as ASIL B.
 */
struct CASP_lot_fusa_input_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * vehicle speed
     * 
     * Range: [0, 12000]
     * Unit: cm/s
     */
    u16 vehicle_speed_cmps;
    /**
     * throttle position
     * 
     * Range: [0, 1000]
     * Unit: decipercentage
     */
    u16 throttle_pos_dpcnt;
    /**
     * Longitudinal acceleration of the ego vehicle
     * 
     * Range: [-2450, 2445]
     */
    si16 longitud_accel_cmps2;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Element
     */
    u8 update_count;
    /**
     * TRUE indicates that inhibit needs to be triggered based on the brake (e.g. brake pressed or brake in error).
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T inhibit_by_brake;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Longitudinal FuSa related input data (to be provided as ASIL B).
 */
struct CASP_lot_fusa_input_S
{
    /**
     * The ASIL B data.
     */
    struct CASP_lot_fusa_input_data_S asil_data;
    /**
     * Timestamp when the data was created.
     * Note: This timestamp is not CRC protected. It is required for some automated MW mechanisms. Any ASIL relevant
     * checks on timestamps need to be performed based on the data inside 'asil_data'.
     */
    u32 timestamp_us;
    /**
     * The 8-bit CRC of the asil_data part
     */
    u8 crc8;
    /**
     * Important: This is the valid flag required by some MW mechanisms at the moment.
     * It is not CRC protected and MUST not be used in case of FuSa data. The correct, protected, valid flag is inside
     * 'asil_data', this needs to be used!
     */
    bool_T valid;
};

/**
 * Lateral FuSa input:
 * 
 * All information needs to be provided as ASIL B.
 */
struct CASP_lat_fusa_input_data_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Torque applied on the steering wheel (TSC name: DriverSteeringWheelTorque)
     * To detect driver take over request.
     * 
     * Range: [-32768, 32767]
     * Unit: mNm
     */
    si16 steer_wheel_torque_mnm;
    /**
     * Steering wheel velocity.
     * TSC name: SteeringWheelRotationSpeed
     * 
     * Range: [-32768, 32767]
     * Unit: ddeg/s
     */
    si16 steer_wheel_vel_ddegps;
    /**
     * Lateral Acceleration Signal from P1/ external ECU e.g. from IMU
     * TSC name: TransversalAccelCorrected
     * 
     * Range: [-32768, 32767]
     */
    si16 lat_accel_cmps2;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Element
     */
    u8 update_count;
    /**
     * TRUE if it has been detected that the driver has the hands on the steering wheel.
     * TSC name:  LCS_DriverHandsOnWheel
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T driver_hands_on_wheel;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Lateral FuSa related input data (to be provided as ASIL B).
 */
struct CASP_lat_fusa_input_S
{
    /**
     * The ASIL B data.
     */
    struct CASP_lat_fusa_input_data_S asil_data;
    /**
     * Timestamp when the data was created.
     * Note: This timestamp is not CRC protected. It is required for some automated MW mechanisms. Any ASIL relevant
     * checks on timestamps need to be performed based on the data inside 'asil_data'.
     */
    u32 timestamp_us;
    /**
     * The 8-bit CRC of the asil_data part
     */
    u8 crc8;
    /**
     * Important: This is the valid flag required by some MW mechanisms at the moment.
     * It is not CRC protected and MUST not be used in case of FuSa data. The correct, protected, valid flag is inside
     * 'asil_data', this needs to be used!
     */
    bool_T valid;
};

/**
 */
struct CASP_lot_fusa_out_ctrl_S
{
    /**
     * QM brake wheel torque requested.
     * This is the forwarded value from FUSA input which was used for the safety checks (to add E2E protection).
     * 
     * Range: [-20000, 20000]
     * Unit: Nm
     */
    si16 req_whl_brk_trq_nm;
    /**
     * QM ACC Target Acceleration/Deceleration.
     * This is the forwarded value from FUSA input which was used for the safety checks (to add E2E protection).
     * 
     * Range: [-2048, 2048]
     * Unit: cm/s^2
     */
    si16 acc_accel_request_cmps2;
    /**
     * QM wheel torque request to the powertrain.
     * This is the forwarded value from FUSA input which was used for the safety checks (to add E2E protection).
     * 
     * Range: [-20000, 20000]
     * Unit: Nm
     */
    si16 req_whl_pwt_trq_nm;
    /**
     * QM ACC state.
     * This is the forwarded value from FUSA input which was used for the safety checks (to add E2E protection).
     */
    enum CASP_acc_state_info_E acc_state;
    /**
     * A flag to indicate if lot_torque_control input has been available for FUSA or not and hence if the calculated
     * signals  req_whl_pwt_trq_nm and req_whl_brk_trq_nm are valid or not
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T fusa_lotq_available;
};

/**
 */
struct CASP_lot_fusa_out_flags_S
{
    /**
     * Flag set corresponding to the Check to ensure ACC inactive in case of brake pedal pressed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T acc_active_while_drv_braking;
    /**
     * Flag set corresponding to the Check to ensure no Brake request when throttle pedal is pressed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T brk_while_drv_overide;
    /**
     * Flag set corresponding to the Check for QM inactive state/override state plausibility
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T ptf_fusa_internal_failure;
    /**
     * Flag set corresponding to the ACC unavailability during system initialization
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T acc_initializing;
    /**
     * Flag set corresponding to the Acceleration limit check on target acceleration
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T target_accel_limit_violation;
    /**
     * Flag set corresponding to the Deceleration limit check on target acceleration
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T target_decel_limit_violation;
    /**
     * Flag set corresponding to the Jerk limit check on deceleration limit check on target acceleration
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T target_jerk_limit_violation;
    /**
     * Flag set corresponding to the MRM Deceleration limit check on target acceleration
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T target_elka_mrm_lim_violation;
    /**
     * Flag set corresponding to the Acceleration limit check on current acceleration computed from vehicle speed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T current_accel_limit_violation;
    /**
     * Flag set corresponding to the Deceleration limit check on current acceleration computed from vehicle speed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T current_decel_limit_violation;
    /**
     * Flag set corresponding to the Brake jerk limit check on current jerk computed from acceleration
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T current_jerk_limit_violation;
    /**
     * Flag set corresponding to the MRM Deceleration limit check on current acceleration computed from vehicle speed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T current_elka_mrm_lim_violation;
};

/**
 * Longitudinal FuSa output:
 * -long. torque request (limited)
 * -ACC state (according to state transition table)
 * 
 * Output will be provided as ASIL B.
 */
struct CASP_lot_fusa_output_data_S
{
    /**
     * The QM control requests forwarded to add E2E protection.
     */
    struct CASP_lot_fusa_out_ctrl_S ctrl_output;
    /**
     * The longitudinal safety flags set by FUSA worker.
     */
    struct CASP_lot_fusa_out_flags_S safety_flags;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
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
     * FALSE will be used to indicate safe state in case an internal issue was detected, e.g.:
     * -corruption of internal memory
     * -CRC error for inputs
     * -invalid config
     * -worker incorrect initialized
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Longitudinal FuSa related output data.
 */
struct CASP_lot_fusa_output_S
{
    /**
     * The ASIL B data.
     */
    struct CASP_lot_fusa_output_data_S asil_data;
    /**
     * Timestamp when the data was created.
     * Note: This timestamp is not CRC protected. It is required for some automated MW mechanisms. Any ASIL relevant
     * checks on timestamps need to be performed based on the data inside 'asil_data'.
     */
    u32 timestamp_us;
    /**
     * The 8-bit CRC of the asil_data part
     */
    u8 crc8;
    /**
     * Important: This is the valid flag required by some MW mechanisms at the moment.
     * It is not CRC protected and MUST not be used in case of FuSa data. The correct, protected, valid flag is inside
     * 'asil_data', this needs to be used!
     */
    bool_T valid;
};

/**
 */
struct CASP_lat_fusa_out_ctrl_S
{
    /**
     * QM steering wheel angle torque request + E2E protection.
     * 
     * Forwarded from CASP_lat_control_S
     * 
     * Range: [-32768, 32767]
     * Unit: degree
     * Scaling: 0.01
     */
    si16 lateral_torque_request_mnm;
    /**
     * QM steering wheel angle request + E2E protection.
     * 
     * Forwarded from CASP_lat_control_S
     * 
     * Range: [-32768, 32767]
     * Unit: degree
     * Scaling: 0.01
     */
    si16 steering_whl_ang_req_100thdeg;
    /**
     * QM steering control factor + E2E protection.
     * 
     * The steering_control_factor is computed internally to ramp down the torque command (Fade in, Fade out, Ramp down
     * when the driver applies torque).
     * It can be used for vehicles with a steering wheel angle interfaces to ramp down the request externally.
     * 
     * Forwarded from CASP_lat_control_S
     * 
     * Range: [0, 100U]
     * Unit: Abstract
     * Scaling: 1
     */
    u8 steering_control_factor;
    /**
     * QM lateral function state + E2E protection.
     * 
     * Forwarded from CASP_lat_func_S.lat_func_state (LCS state).
     */
    enum CASP_lcs_state_E lat_func_state;
};

/**
 */
struct CASP_lat_fusa_out_flags_S
{
    /**
     * LCSHODHandsOff Flag: Set corresponding to the check to ensure driver is having Hands On steering wheel based on
     * LCS_DriverHandsOnWheel signal
     * Enumeration indicates level of warning raised.
     */
    enum CASP_fusa_hands_off_violation_E hands_off_timing_violation;
    /**
     * LCSDrvTakeOver Flag: Flag set corresponding to the driver request to take over based on
     * DriverSteeringWheelTorque or SteeringWheelRotationSpeed
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T driver_take_over;
    /**
     * CurrentLatAcc_Limit_Violation Flag: Flag set corresponding to the lateral Acceleration limit check on current
     * acceleration derived from TransversalAccelCorrected(lateral Acceleration)
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T lat_acc_violated;
    /**
     * CurrentLatJerk_Limit_Violation Flag: Flag set corresponding to the lateral jerk limit check on current jerk
     * computed from TransversalAccelCorrected(lateral Acceleration)
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T lat_jerk_violated;
    /**
     * RampUp_Limit_Violation Flag: Flag set corresponding to the check to ensure % of Max Steering Torque stay within
     * threshold while ramp-up phase and post ramp-up phase
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T ramp_up_limit_violation;
    /**
     * PTF_FuSa_Internal_Failure Flag: Flag set corresponding to the Check for QM inactive state, Internal
     * configuration/data corruption, Invalid input received.
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T ptf_fusa_internal_failure;
};

/**
 * Lateral FuSa output.
 * Output will be provided as ASIL B.
 */
struct CASP_lat_fusa_output_data_S
{
    /**
     * The QM control/HMI requests forwarded to add E2E protection.
     */
    struct CASP_lat_fusa_out_ctrl_S ctrl_output;
    /**
     * The lateral safety flags set by FUSA worker.
     */
    struct CASP_lat_fusa_out_flags_S safety_flags;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: us
     */
    u32 timestamp_us;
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
     * FALSE will be used to indicate safe state in case an internal issue was detected, e.g.:
     * -corruption of internal memory
     * -CRC error for inputs
     * -invalid config
     * -worker incorrect initialized
     * 
     * Range: [FALSE, TRUE]
     * Unit: Abstract
     */
    bool_T valid;
};

/**
 * Longitudinal FuSa related output data.
 */
struct CASP_lat_fusa_output_S
{
    /**
     * The ASIL B data.
     */
    struct CASP_lat_fusa_output_data_S asil_data;
    /**
     * Timestamp when the data was created.
     * Note: This timestamp is not CRC protected. It is required for some automated MW mechanisms. Any ASIL relevant
     * checks on timestamps need to be performed based on the data inside 'asil_data'.
     */
    u32 timestamp_us;
    /**
     * The 8-bit CRC of the asil_data part
     */
    u8 crc8;
    /**
     * Important: This is the valid flag required by some MW mechanisms at the moment.
     * It is not CRC protected and MUST not be used in case of FuSa data. The correct, protected, valid flag is inside
     * 'asil_data', this needs to be used!
     */
    bool_T valid;
};

/**
 */
struct CASP_lot_torque_control_S
{
    /**
     * \Description: Represents the point in time when the associated information item was created.
     * \Required: SW Integration.
     * \Mapping: SW Integration.
     * \Comment:
     * 
     * Range: [0, 2^32-1]
     * Unit: microsecond
     */
    u32 timestamp_us;
    /**
     * \Description: Brake torque request target or reference value on wheel level to the brake system.
     * \Required: Optional.
     * \Mapping: 
     *     1. Brake wheel torque interface: the signal shall be mapped to the equivalent signals on the vehicle side.
     *     2. Deceleration brake interface: The signal can be neglected.
     * \Comment:
     * 
     * Range: [0, 20000]
     * Unit: N*m
     * Scaling: 1
     */
    si16 req_whl_brk_trq_nm;
    /**
     * \Description: The powertrain wheel torque target/reference value to the powertrain system.
     * \Required: Yes.
     * \Mapping: 
     *     1. Powertrain wheel torque interface: the signal shall be mapped to the equivalent signals on the vehicle
     * side.
     *     2. Engine or crankshaft torque interface: the P1 layer shall scale the request with the gear ratio.
     *     3. Engine percentage interface: : the P1 layer shall scale the request.
     * 
     * Additional conditions can be used in the P1 layer disable/override the powertrain request, e.g. when
     * is_brk_ctrl_req == true or is_creeping_ctrl_req == true. There are scenarios where the torque controller can
     * request a combination of brake and powertrain torque, but it might not be supported or lead to undesired
     * behavior in some vehicle architectures.
     * \Comment:
     * 
     * Range: [-20000, 32767]
     * Unit: N*m
     * Scaling: 1
     */
    si16 req_whl_pwt_trq_nm;
    /**
     * \Description: A brake torque sent to the powertrain to control the creeping. This is when the minimum engine
     * torque (engine stall) is positive and the desired control point lies between negative (braking) torque and the
     * minimum powertrain torque.
     * \Required: Optional.
     * \Mapping: 
     *     1. Wheel torque interface: this signal can be given to the powertrain ecu to control the creeping. If the
     * powertrain does not support this functionality, the signal can be neglected.
     *     2. Deceleration interface: this signal can be neglected.
     * \Comment:
     * 
     * Range: [0, 5000]
     * Unit: N*m
     * Scaling: 1
     */
    si16 req_whl_creeping_trq_nm;
    /**
     * \Description: Update count, increments at every update of the structure.
     * \Required: SW integration.
     * \Mapping: SW integration.
     * \Comment:
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * \Description: Hold and drive request for stop and go management.
     * \Required: Optional 
     * \Mapping: Enumeration to handle the Stop and Go states on vehicle side. Values are:
     * CASP_HSR_NONE: Normal driving, no action expected.
     * CASP_HSR_HOLD: Request the brake system to hold the vehicle. The vehicle shall not move anymore. Feedback when
     * the vehicle is in hold shall be provided via CASP_lot_torque_input_S.is_vehicle_hold input.
     * CASP_HSR_LAUNCH: Value to indicate that the vehicle shall start moving and release the hold state. Could be
     * mapped to the drive off flag if available in the vehicle architecture.
     * CASP_HSR_STOPPING: Value to indicate that the vehicle stop is immentent. Could be mapped to a declaration to
     * stop flag, if available on the vehicle side.
     * \Comment:
     */
    enum CASP_hold_status_request_E hold_status_request;
    /**
     * \Description: Indicates if braking shall be applied and req_whl_brk_trq_nm indicates a target/reference value to
     * be applied.
     * \Required: Yes.
     * \Mapping: 
     *     1. Brake wheel torque interface: the signal shall be mapped to an equivalent on vehicle side.
     *     2. Deceleration interface: this signal shall be used to enable the deceleration interface.
     * (is_deceleration_interface_req = is_brk_ctrl_req || is_creeping_ctrl_req).
     * \Required: Optional 
     * \Comment:
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_brk_ctrl_req;
    /**
     * \Description: Indicates if the powertrain is required to provide a torque. The signal req_whl_pwt_trq_nm
     * indicates a target or reference value to be applied.
     * \Required: Yes.
     * \Mapping: The signal shall be mapped to an equivalent signal on vehicle side. Additional conditions can be used
     * in the P1 layer disable or override the powertrain request, e.g. when is_brk_ctrl_req == true or
     * is_creeping_ctrl_req == true. There are scenarios where the torque controller can request a combination of brake
     * and powertrain torque, but it might not be supported or lead to undesired behavior in some vehicle
     * architectures.
     * \Comment:
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_pwt_ctrl_req;
    /**
     * \Description: Indicates if creeping control is needed (control below the minimum powertrain torque and above a
     * brake torque).  The signal req_whl_creeping_trq_nm indicates a target or reference value to be applied.
     * \Required: Optional.
     * \Mapping: 
     *     1. Wheel torque interface: this signal can be given to the powertrain ecu to control the creeping. If the
     * powertrain does not support this functionality, the signal can be neglected.
     *     2. Deceleration interface: this signal shall be used to enable the deceleration interface.
     * (is_deceleration_interface_req = is_brk_ctrl_req || is_creeping_ctrl_req).
     * \Comment:
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T is_creeping_ctrl_req;
    /**
     * \Description: Indicates if the structure contains valid data.
     * \Required: SW integration.
     * \Mapping: SW integration.
     * \Comment:
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_CTL_H */
