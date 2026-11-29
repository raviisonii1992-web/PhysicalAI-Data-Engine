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
 * \file casp_drv.h
 * \ingroup CASP
 * \brief Driver Data
 *
 * File must only be updated by SW Architect. Code style and consistency needs to be respected and verified.
 *
 * Source:    casp_drv.h
 * Architect: Dominik Lenk
 * Owner:     Robert Fiedler
 * User:      aashraf
 * Date:      2026-08-12 09:44:06
 *
 */

#ifndef I_CASP_DRV_H
#define I_CASP_DRV_H

#include "dstdbool.h"
#include "dstdint.h"

#include "casp_ext.h"
#include "casp_fun.h"
#include "casp_me4.h"

#include "plf_cont.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

/**
 * Distraction level of the driver.
 */
enum CASP_driver_distraction_level_E
{
    /**
     * No distraction.
     */
    CASP_DDD_NO = 0,
    /**
     * Possible distraction. Remind driver to react.
     */
    CASP_DDD_LOW = 1,
    /**
     * Distraction very probable. Request immediate driver response.
     */
    CASP_DDD_HIGH = 2,
    /**
     * Warn driver because of system deactivation caused by no driver response.
     */
    CASP_DDD_CRITICAL = 3,
    /**
     * Number of Driver Distraction Levels
     */
    CASP_DDD_NUM_ELEMENTS = 4
};

/**
 * Status of a generic external system (like EPS, ESP, Powertrain or external Odometry).
 */
enum CASP_generic_status_E
{
    /**
     * Status unknown
     */
    CASP_GEN_ST_UNKNOWN = 0,
    /**
     * Status is active (normal operation)
     */
    CASP_GEN_ST_ACTIVE = 1,
    /**
     * Status is error (unable to operate).
     */
    CASP_GEN_ST_ERROR = 2
};

/**
 * Distraction level of the driver.
 */
enum CASP_sensor_status_E
{
    /**
     * Sensor status unknown
     */
    CASP_SES_UNKNOWN = 0,
    /**
     * Sensor status is active (normal operation)
     */
    CASP_SES_ACTIVE = 1,
    /**
     * Sensor status is error mode.
     */
    CASP_SES_ERROR = 2,
    /**
     * Sensor is in calibration mode
     */
    CASP_SES_CALIBRATION = 3,
    /**
     * Sensor is in software update mode
     */
    CASP_SES_UPDATE = 4
};

/**
 */
enum CASP_object_status_E
{
    /**
     */
    CASP_OS_NON_TARGET = 0,
    /**
     */
    CASP_OS_FOLLOWED_VEH = 1,
    /**
     */
    CASP_OS_CUT_IN_VEH = 2,
    /**
     */
    CASP_OS_UNUSED = 3
};

/**
 */
enum CASP_lane_accuracy_E
{
    /**
     */
    CASP_LA_VERY_POOR_QUALITY = 0,
    /**
     */
    CASP_LA_POOR_QUALITY = 1,
    /**
     */
    CASP_LA_MEDIUM_QUALITY = 2,
    /**
     */
    CASP_LA_HIGH_QUALITY = 3
};

/**
 * Describes whether the driver maneuver is done intentionally or not
 */
enum CASP_driver_maneuver_sts_E
{
    /**
     * Unknown driver maneuver
     */
    CASP_DMS_UNKNOWN = 0,
    /**
     * Intentional maneuver done by the driver where the lateral features should be overruled
     */
    CASP_DMS_INTENTIONAL = 1,
    /**
     * Unitentional maneuver done by the driver when the lateral features should be enabled
     */
    CASP_DMS_UNINTENTIONAL = 2,
    /**
     * Declares that the latest detected driver maneuver is completed
     */
    CASP_DMS_MANEUVER_COMPLETE = 3
};

/**
 * Describes driver's intentional maneuver type
 */
enum CASP_drsm_maneuver_type_E
{
    /**
     * Unknown maneuver type
     */
    CASP_DMT_NOT_APPLICABLE = 0,
    /**
     * Preovertake maneuver
     */
    CASP_DMT_LC_PRE_OVERTAKE = 1,
    /**
     * Post-overtake maneuver
     */
    CASP_DMT_LC_POST_OVERTAKE = 2,
    /**
     * Evasive oncoming maneuver
     */
    CASP_DMT_ONCOMING_EVASIVE = 3,
    /**
     * Merging two split lanes maneuver
     */
    CASP_DMT_LC_MERGE_SPLIT = 4,
    /**
     * Entering a highway maneuver
     */
    CASP_DMT_LC_HIGHWAY_ENTRY = 5,
    /**
     * Avoiding shifted in lane object maneuver
     */
    CASP_DMT_SHIL_OBJECT_AVOIDANCE = 6
};

/**
 * Relevant side related to the current detected driver maneuver
 */
enum CASP_relevant_maneuver_side_E
{
    /**
     * Unknown relevant driver maneuver side
     */
    CASP_RMS_UNKOWN = 0,
    /**
     * Maneuver detected to the left side
     */
    CASP_RMS_LEFT = 1,
    /**
     * Maneuver detected to the right side
     */
    CASP_RMS_RIGHT = 2,
    /**
     * Left, and right sides are valid for the detected driver maneuver
     */
    CASP_RMS_BOTH = 3
};

/**
 * The distraction level of the vehicle occupant
 */
enum CASP_occupant_distraction_lvl_E
{
    /**
     */
    CASP_ODSL_UNAVAILABLE = 0,
    /**
     */
    CASP_ODSL_FOCUSED = 1,
    /**
     */
    CASP_ODSL_DISTRACTED = 2
};

/**
 * The severity of the detected distraction
 */
enum CASP_dms_alert_sts_E
{
    /**
     */
    CASP_DMSA_NO_ALERT = 0,
    /**
     */
    CASP_DMSA_WARNING_ALERT = 1,
    /**
     */
    CASP_DMSA_DANGER_ALERT = 2
};

/**
 * The fatigue level of the vehicle occupant
 */
enum CASP_occupant_fatigue_lvl_E
{
    /**
     */
    CASP_OFL_UNAVAILABLE = 0,
    /**
     */
    CASP_OFL_AWAKE = 1,
    /**
     */
    CASP_OFL_DROWSY = 2,
    /**
     */
    CASP_OFL_MICRO_SLEEP = 3,
    /**
     */
    CASP_OFL_SLEEP = 4
};

/**
 * The Karolinska Sleepiness Scale (KSS) describing the dowsiness level of a person
 */
enum CASP_occupant_drowsy_lvl_E
{
    /**
     */
    CASP_ODL_UNAVAILABLE = 0,
    /**
     */
    CASP_ODL_EXTREMELY_ALERT = 1,
    /**
     */
    CASP_ODL_VERY_ALERT = 2,
    /**
     */
    CASP_ODL_ALERT = 3,
    /**
     */
    CASP_ODL_RATHER_ALERT = 4,
    /**
     */
    CASP_ODL_NEITHER_ALERT_OR_SLEEPY = 5,
    /**
     */
    CASP_ODL_SIGNS_OF_SLEEPINESS = 6,
    /**
     */
    CASP_ODL_SLPY_NO_EFRT_TOBE_AWK = 7,
    /**
     */
    CASP_ODL_SLEEPY = 8,
    /**
     */
    CASP_ODL_VERY_SLEEPY = 9
};

/**
 * The consciousness status of the vehicle occupant
 */
enum CASP_occupant_consciousness_lvl_E
{
    /**
     */
    CASP_OCL_UNAVAILABLE = 0,
    /**
     */
    CASP_OCL_NO_STATE = 1,
    /**
     */
    CASP_OCL_CONSCIOUS = 2,
    /**
     */
    CASP_OCL_UNCONSCIOUS = 3
};

/**
 * The gaze direction of the vehicle occupant
 */
enum CASP_eyes_on_road_sts_E
{
    /**
     */
    CASP_EOR_UNAVAILABLE = 0,
    /**
     */
    CASP_EOR_EYES_OFF_ROAD = 1,
    /**
     */
    CASP_EOR_EYES_ON_ROAD = 2,
    /**
     */
    CASP_EOR_EYES_ON_DRIVING_AREA = 3
};

/**
 * The cancel reason of the Driver Monitoring System (DMS)
 */
enum CASP_dms_cancel_reason_E
{
    /**
     */
    CASP_DCR_NONE = 0,
    /**
     */
    CASP_DCR_TEMP_OBSTRUCTION = 1,
    /**
     */
    CASP_DCR_TEMP_DIRTY = 2,
    /**
     */
    CASP_DCR_FACE_MASKED = 3,
    /**
     */
    CASP_DCR_EYES_MASKED = 4,
    /**
     */
    CASP_DCR_LED_UNAVAILABLE = 5,
    /**
     */
    CASP_DCR_OVERHEAT = 6,
    /**
     */
    CASP_DCR_PERM_FAILURE = 7
};

/**
 * Describes the synthesized driver attentiveness status based on
 * the DMS camera system.
 */
enum CASP_driver_attentive_status_E
{
    /**
     */
    CASP_DAS_UNKNOWN = 0,
    /**
     */
    CASP_DAS_ATTENTIVE = 1,
    /**
     */
    CASP_DAS_TRANSIENT_LONG = 2,
    /**
     */
    CASP_DAS_TRANSIENT_SHORT = 3,
    /**
     */
    CASP_DAS_NON_TRANSIENT_DROWSY = 4,
    /**
     */
    CASP_DAS_NON_TRANSIENT_SLEEP = 5,
    /**
     */
    CASP_DAS_UNRESPONSIVE = 6
};

/**
 * Driver feedback related to ACC set speed, speed limits and distance (timegap).
 * Note: This struct was formerly called CASP_driver_info_S.
 */
struct CASP_acc_speed_distance_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     */
    u32 timestamp_us;
    /**
     * Unit of the speed values inside this struct.
     */
    enum CASP_speed_unit_E acc_set_speed_unit;
    /**
     * The set speed to be displayed to the driver.
     * 
     * Unit (km/h or m/h) is defined by signal acc_set_speed_unit
     * 
     * Range: [0, 255]
     */
    u8 acc_set_speed;
    /**
     * The index of the used set distance (timegap), related to the set distance arrays inside TRAC config.
     * 
     * Range: [0, 7]
     */
    u8 acc_set_dist_index;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0U, 255U]
     */
    u8 update_count;
    /**
     * ID of the current speed limit. The value and distance of the speed limit can be looked up using the id from the
     * speed limits provided in the struct: CASP_acc_ego_model_info_S.speed_limit_list_ego_lane
     */
    u8 pacc_spd_limit_current_id;
    /**
     * ID of the next speed limit. The value and distance of the speed limit can be looked up using the id from the
     * speed limits provided in the struct: CASP_acc_ego_model_info_S.speed_limit_list_ego_lane
     */
    u8 pacc_spd_limit_next_id;
    /**
     * ID of the next next speed limit. The value and distance of the speed limit can be looked up using the id from
     * the speed limits provided in the struct: CASP_acc_ego_model_info_S.speed_limit_list_ego_lane
     */
    u8 pacc_spd_limit_next_next_id;
    /**
     * Speed limit to be confirmed by the driver if 'pacc_spd_lim_confirm_req' is TRUE. Unit (km/h or m/h) is defined
     * by signal acc_set_speed_unit. 0 indicates no speed limit available. The value and distance of the speed limit
     * can be looked up using the id from the the speed limits provided in the struct:
     * CASP_acc_ego_model_info_S.speed_limit_list_ego_lane
     */
    u8 pacc_spd_limit_to_confirm_id;
    /**
     * Whether pACC was activated (by request of the driver).
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_enabled;
    /**
     * Whether pACC is currently active (pacc_enabled + additional conditions like ACC enabled).
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_active;
    /**
     * TRUE when a primary ACC target is available.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T primary_target_available;
    /**
     * Flag if current speed limit is confirmed. This status flag reflects the input to DIVA:
     * speed_limit_confirmation_status
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_spd_limit_current_is_conf;
    /**
     * Flag if next speed limit is confirmed. This status flag reflects the input to DIVA:
     * speed_limit_confirmation_status
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_spd_limit_next_is_conf;
    /**
     * Flag if next next speed limit is confirmed. This status flag reflects the input to DIVA:
     * speed_limit_confirmation_status
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_spd_limit_next_next_is_conf;
    /**
     * Flag if driver has to confirm the speed limit defined by 'pacc_speed_limit_to_confirm'. If this flag is false,
     * there is no need of checking the following two signals.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T pacc_spd_lim_confirm_req;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
};

/**
 */
struct CASP_blinker_status_info_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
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
     * Range: [false, true]
     * Unit: Abstract
     */
    bool_T valid;
    /**
     */
    enum CASP_blinker_info_E blinker_info;
};

/**
 */
struct CASP_external_odometrie_S
{
    /**
     * Yaw rate from the platform odometry
     * 
     * Range: [-2^31, (2^31)-1]
     * Unit: Milliradiants per Second
     */
    si32 ext_odom_yaw_rate_mradps;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * longitudinal velocity from the platform odometry
     * 
     * Range: [-32768, 32767]
     * Unit: Centimeters per Second
     */
    si16 ext_odom_long_ego_vel_cmps;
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
 * Distraction level of the driver
 */
struct CASP_driver_distraction_state_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Distruction of the driver
     */
    enum CASP_driver_distraction_level_E tjaf_distraction_level;
    /**
     * Indicator for the distraction level of the driver according LKAS functionality
     */
    enum CASP_driver_distraction_level_E lkas_distraction_level;
    /**
     * TRUE if road departure mitigation shall be deactivated due to driver distraction
     * 
     * Range: [false, true]
     */
    bool_T deactivate_rdmf;
    /**
     * TRUE if driver does not touch the steering wheel
     * 
     * Range: [false, true]
     */
    bool_T hands_off_detected;
};

/**
 */
struct CASP_driver_hmi_output_S
{
    /**
     * Whether high way assist is currently active.
     */
    struct CASP_func_state_S hwa_state;
    /**
     * Whether lane keep assist is currently active.
     */
    struct CASP_func_state_S lkas_state;
    /**
     * Whether adaptive curse control is currently active.
     */
    struct CASP_func_state_S acc_state;
    /**
     * Whether automatic emergency brake is currently active.
     */
    struct CASP_func_state_S aeb_state;
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, (2^32)-1]
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     */
    bool_T valid;
    /**
     * Overall distraction warning given to the driver
     */
    enum CASP_driver_distraction_level_E overall_distraction_level;
};

/**
 */
struct CASP_driver_state_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Velocity shown on the HMI for the driver
     * 
     * Range: [0, 8500]
     * Unit: cm/s
     */
    si16 displayed_velocity_cmps;
    /**
     * Upcoming speed limit for information (possibly one coming after next).
     * Planning shall provide a feedback about the required control distance to reach this speed (but not act on this
     * value by acceleration/deceleration!).
     * 
     * The feedback is required to determine when the speed limit confirmation request shall be shown to the driver.
     * 
     * 0 shall be used to indicate no feedback is required from planning.
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 info_speed_limit_cmps;
    /**
     * The next speed limit.
     * Planning shall provide a feedback about the required control distance to reach this speed (but not act on this
     * value by acceleration/deceleration!).
     * 
     * The feedback is required to determine when this speed limit shall be assigned as set_speed to planning.
     * 
     * 0 shall be used to indicate no feedback is required from planning.
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 next_speed_limit_cmps;
    /**
     * Set speed for ACC.
     * This is the value that should be used by planning. 
     * It can be a combination of driver set speed and reduced speed based on traffic signs.
     * 
     * Range: [0U, 8500U]
     * Unit: cm/s
     */
    u16 acc_set_speed_cmps;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Index of the driver intended distance to ACC target.
     * This index matches to the set distance tables in the TRAC config.
     * 
     * Range: [0, (CASP_MAX_NUM_SET_DIST-1U)]
     */
    u8 acc_set_dist_idx;
    /**
     * Defines up to 5 driver modes. The driver mode is specified by P1 and mapped to the corresponding level of the
     * config parameters for LOCT/TRAC
     * 
     * Range: [0, 4]
     */
    u8 driver_mode;
    /**
     * Current request for planning on desired speed. Relevant to determine planning/control strategy.
     */
    enum CASP_desired_speed_request_E desired_speed_request;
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
struct CASP_hmi_object_S
{
    /**
     * Object angle
     * 
     * Range: [-1280, 1270]
     * Unit: Milliradiants
     */
    si16 angle_mrad;
    /**
     * object position x
     * 
     * Range: [-150, 18960]
     * Unit: Centimeters
     */
    si16 pos_x_cm;
    /**
     * object position y
     * 
     * Range: [-20480, 20470]
     * Unit: Centimeters
     */
    si16 pos_y_cm;
    /**
     * object id
     * 
     * Range: [0, 31]
     * Unit: Elements
     */
    u8 id;
    /**
     * object classification
     */
    enum CASP_me4_classification_E classifcation;
    /**
     * object status
     */
    enum CASP_object_status_E status;
};

/**
 */
struct CASP_hmi_extended_output_S
{
    /**
     */
    struct CASP_hmi_object_S hmi_objects[CASP_MAX_HMI_EXT_OUTPUT_OBJS];
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, 2^32-1]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * lane points
     * 
     * Range: [-20480, 20470]
     * Unit: Centimeters
     */
    si16 ego_lane_center_data_cm[CASP_MAX_HMI_EXT_OUTPUT_EGO_LANE_CENTER_DAT_CMS];
    /**
     * 
     * Range: [0, 20460]
     * Unit: Centimeters
     */
    u16 acc_target_dist_hmi_cm;
    /**
     * Lane Width
     * 
     * Range: [0, 630]
     * Unit: Centimeters
     */
    u16 ego_lane_width_cm;
    /**
     * Last x position of lane with high accuracy
     * 
     * Range: [0, 63]
     * Unit: Elements
     */
    u8 ego_lane_high_accuracy_pos_x;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, 255]
     * Unit: Elements
     */
    u8 update_count;
    /**
     * Left Side Line Change  0=Lane Change False  1=Lane Change True
     * 
     * Range: [false, true]
     */
    bool_T ego_left_lane_change;
    /**
     * Right Side Line Change  0=Lane Change False  1=Lane Change True
     * 
     * Range: [false, true]
     */
    bool_T ego_right_lane_change;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [false, true]
     */
    bool_T valid;
    /**
     * Driving lane left line detection accuracy (reliability)
     */
    enum CASP_lane_accuracy_E ego_lane_left_line_accuracy;
    /**
     * Driving lane right line detection accuracy (reliability)
     */
    enum CASP_lane_accuracy_E ego_lane_right_line_accuracy;
};

/**
 * Driver State Monitor
 */
struct CASP_drsm_driver_state_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0, U32_MAX]
     * Unit: Microseconds
     */
    u32 timestamp_us;
    /**
     * Describes whether the driver maneuver is done intentionally or not
     */
    enum CASP_driver_maneuver_sts_E driver_maneuver_sts;
    /**
     * Describes driver maneuver type
     */
    enum CASP_drsm_maneuver_type_E maneuver_type;
    /**
     * Relevant side related to the current detected driver maneuver
     */
    enum CASP_relevant_maneuver_side_E relevant_side;
    /**
     * Synthesized driver attentiveness status based on DMS camera signals.
     */
    enum CASP_driver_attentive_status_E driver_attentive_status;
    /**
     * Pass-through signal indicating the specific failure 
     * or cancellation reason reported by the DMS camera.
     */
    enum CASP_dms_cancel_reason_E dms_cancel_reason;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, U8_MAX]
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
 * DMS Driver State
 */
struct CASP_dms_driver_state_S
{
    /**
     * Represents the point in time when the associated information item was created.
     * 
     * Range: [0U, U32_MAX]
     * Unit: us
     */
    u32 timestamp_us;
    /**
     * Cyclic counter that is incremented by 1 on each subsequent update of an information item.
     * 
     * Range: [0, U8_MAX]
     */
    u8 update_count;
    /**
     * True when structure data is correct, False if data is incorrect.
     * 
     * Range: [FALSE, TRUE]
     */
    bool_T valid;
    /**
     */
    enum CASP_occupant_distraction_lvl_E distraction_lvl_sts;
    /**
     */
    enum CASP_dms_alert_sts_E distraction_alert_sts;
    /**
     */
    enum CASP_occupant_fatigue_lvl_E fatigue_lvl_status;
    /**
     */
    enum CASP_dms_alert_sts_E fatigue_alert_status;
    /**
     */
    enum CASP_occupant_drowsy_lvl_E drowsy_lvl_sts;
    /**
     */
    enum CASP_occupant_consciousness_lvl_E consciousness_sts;
    /**
     */
    enum CASP_eyes_on_road_sts_E eyes_on_road_sts;
    /**
     */
    enum CASP_dms_cancel_reason_E dms_cancel_reason;
};


#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* I_CASP_DRV_H */
