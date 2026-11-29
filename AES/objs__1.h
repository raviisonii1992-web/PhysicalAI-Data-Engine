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
 * \file objs.h
 * \ingroup OBJS
 * \brief Object fusion supervision
 *
 */

#ifndef I_OBJS_H
#define I_OBJS_H

#include "dstdbool.h"
#include "dstdint.h"
#include "dfloat.h"


#ifdef __cplusplus
extern "C" {
#endif

/**
 * \addtogroup OBJS
 * \{
 */

/******************************************************************************/
/*             Definition of symbolic constants and Macros             */
/******************************************************************************/
/** \brief Maximum number of dynamic external objects. */
#define OBJS_MAX_NUM_EXT_DYN    25U

/** \brief Maximum number of FCV objects. */
#define OBJS_MAX_NUM_FCV   20U

/** \brief Maximum size of the lookup table for Check #8 orientation tolerance. */
#define OBJS_CHECK8_MAX_LUT_SIZE 3U

/** \brief Number of levels for Check #7 LUT. */
#define OBJS_CHECK7_MAX_LUT_SIZE 4U

/******************************************************************************/
/*          Definition of types (typedef, enum, struct, union)          */
/******************************************************************************/
/**
 * \brief Configuration structure for OBJS
 */
struct OBJS_cfg_S
{
    /**
     * \brief X-axis (speed in cm/s) for the Check #8 orientation tolerance lookup table.
     */
    f32 check8_speed_axis_cmps[OBJS_CHECK8_MAX_LUT_SIZE];
    /**
     * \brief Y-axis (tolerance in degrees) for the Check #8 orientation tolerance lookup table.
     */
    f32 check8_tolerance_axis_deg[OBJS_CHECK8_MAX_LUT_SIZE];
    /**
     * Orientation tolerance threshold compared to the Orientation calculated via arctan(rel_y_cmps/rel_x_cmps).
     * Unit: degrees
     */
    f32 orientation_tolerance_threshold;
    /**
     * Alpha factor for the first-order low-pass filter on the absolute velocity angle in Check #8.
     * Range: [0.0, 1.0]. 0.0 means the value never updates, 1.0 means no filtering.
     */
    f32 check8_angle_filter_alpha;
    /**
     * Assumed maximum speed of a rear object, in cm/s.
     * Unit: cm/s
     */
    f32 max_rear_obj_speed_cmps;
    /**
     * Timestamp gap Threshold compared to the CV or radar's timestamp.
     * Unit: ms
     */
    u32 timestamp_gap_threshold_ms;
    /**
     * Minimum distance threshold for the objects.
     * Unit: cm
     */
    u16 min_distance_cm;
    /**
     * Maximum distance threshold for the objects.
     * Unit: cm
     */
    u16 max_distance_cm;
    /**
     * Minimum length threshold for the objects(motorbike,car,truck).
     * Unit: cm
     */
    u16 min_length_cm;
    /**
     * Maximum length threshold for the objects(motorbike,car,truck).
     * Unit: cm
     */
    u16 max_length_cm;
    /**
     * Minimum width threshold for the objects(motorbike,car,truck).
     * Unit: cm
     */
    u16 min_width_cm;
    /**
     * Maximum width threshold for the objects(motorbike,car,truck).
     * Unit: cm
     */
    u16 max_width_cm;
    /**
     * Maximum absolute speed threshold for the objects(motorbike,car,truck).
     * Unit: cm/s
     */
    u16 max_abs_obj_speed_cmps;
    /**
     * Maximum absolute distance threshold for Check11.
     * Unit: cm
     */
    u16 check11_dist_threshold_cm;
    /**
     * Absolute distance threshold to target ahead for Check8.
     * Unit: cm
     */
    u16 ahead_abs_dist_threshold_cm;
    /**
     * Absolute distance threshold to target behind for Check8.
     * Unit: cm
     */
    u16 behind_abs_dist_threshold_cm;
    /**
     * \brief Absolute speed threshold for stationary object check in cm/s for Check #8.
     * \unit cm/s
     */
    u16 check8_stat_abs_spd_thr_cmps;
    /**
     * \brief Ego speed threshold for stationary object check in cm/s for Check #8.
     * \unit cm/s
     */
    u16 check8_stat_ego_spd_thr_cmps;
    /**
     * Lateral distance threshold for Check #8 in mm.
     */
    u16 check8_lateral_dist_threshold_mm;
    /**
     * \brief Time to collision.
     * \unit ms
     */
    u16 ttc_ms;
    /**
     * \brief Relative X velocity threshold for rear objects in cm/s for Check #8.
     * \unit cm/s
     */
    si16 check8_rear_rel_vel_x_thr_cmps;
    /**
     * \brief X-axis (distance in cm) for the Check #7 distance error lookup table.
     * \note Values must be sorted in descending order.
     */
    u16 check7_dist_axis_cm[OBJS_CHECK7_MAX_LUT_SIZE];
    /**
     * \brief Y-axis (error threshold in percent) for the Check #7 distance error lookup table.
     */
    u8 check7_error_threshold_pct[OBJS_CHECK7_MAX_LUT_SIZE];
};

/**
 * \brief Enumeration for EQDS object classification.
 */
enum FCV_object_class_E
{
    /** \brief Unfilled or unknown object type. */
    FCV_CLASS_UNFILLED       = 0,
    /** \brief Car. */
    FCV_CLASS_CAR            = 1,
    /** \brief Truck. */
    FCV_CLASS_TRUCK          = 2,
    /** \brief Motorbike. */
    FCV_CLASS_MOTORBIKE      = 3,
    /** \brief Bicycle. */
    FCV_CLASS_BICYCLE        = 4,
    /** \brief Pedestrian. */
    FCV_CLASS_PEDESTRIAN     = 5,
    /** \brief General object, not otherwise specified. */
    FCV_CLASS_GENERAL_OBJECT = 6,
    /** \brief Animal. */
    FCV_CLASS_ANIMAL         = 7,
    /** \brief Uncertain vehicle type. */
    FCV_CLASS_UNCERTAIN_VCL  = 8,
    /** \brief Two-wheeler (motorbike or bicycle). */
    FCV_CLASS_TWO_WHEELER    = 9
};

/**
 * \brief enum of the target corners positions
 * 
 * \ingroup objs
 */
enum OBJS_sides_E
{
    OBJS_INT_FL = 0,

    OBJS_INT_FR,

    OBJS_INT_RR,

    OBJS_INT_RL
};

/**
 * \brief EQDS object information from ADSP.
 */
struct FCV_object_S
{
    /**
     * \brief Heading of the object.
     */
    f32 obj_heading_rad;
    /**
     * \brief Longitudinal distance to the object.
     */
    si16 obj_long_distance_cm;
    /**
     * \brief Lateral distance to the object.
     */
    si16 obj_lat_distance_cm;
    /**
     * \brief Absolute longitudinal velocity of the object.
     */
    si16 obj_abs_long_velocity_cmps;
    /**
     * \brief Absolute lateral velocity of the object.
     */
    si16 obj_abs_lat_velocity_cmps;
    /**
     * \brief Width of the object.
     */
    u16 obj_width_cm;
    /**
     * \brief Length of the object.
     */
    u16 obj_length_cm;
    /**
     * \brief Object classification.
     * \sa FCV_object_class_E
     */
    enum FCV_object_class_E obj_object_class;
    /**
     * \brief Existence probability of the object.
     * range: [0,100]
     */
    u8 obj_existence_probability;
    /**
     * \brief The detected object ID. Range is 1-255, while 0 indicates that the field in unfilled.
     */
    u8 obj_id;
};

/**
 * \brief objects information
 */
struct OBJS_ext_dyn_object_S
{
    /**
     * Unit: millimeters
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 x_mm;
    /**
     * Unit: millimeters
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 y_mm;
    /**
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 theta_deg;
    /**
     * Unit: millimeters
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 length_mm;
    /**
     * Unit: millimeters
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 width_mm;
    /**
     * Unit: N/A
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 dead_probability;
    /**
     * relative speed of movement of an object to the host vehicle in x direction of the host vehicle's coordinate
     * system
     *
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 rel_vel_x_cmps;
    /**
     * relative speed of movement of an object to the host vehicle in y direction of the host vehicle's coordinate
     * system
     *
     * Range: [-8000, 8000]
     * Unit: Centimeters per Second
     */
    si16 rel_vel_y_cmps;
    /**
     * track_id reflects the array index in which the object is stored
     * Unit: N/A
     * Resolution: 1
     * Range: [0, 255]
     */
    u8 track_id;
    /**
     * Unit: bool
     * Resolution: N/A
     * Range: [TRUE, FALSE]
     */
    bool_T valid;
};

/**
 * \brief OBJS input
 */
struct OBJS_input_S
{
    /**
     * \ref OBJS_ext_dyn_object_S
     */
    struct OBJS_ext_dyn_object_S objects[OBJS_MAX_NUM_EXT_DYN];
    /**
     * \brief EQDS objects from ADSP.
     * \ref FCV_object_S
     */
    struct FCV_object_S fcv_objects[OBJS_MAX_NUM_FCV];
    /**
     * @brief Host vehicle's longitudinal speed.
     *
     * Unit: cm/s
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 host_veh_long_spd_cmps;
    /**
     * @brief Host vehicle's yaw rate.
     *
     * Unit: rad/s
     * Resolution: N/A
     * Range: [-3.402823466e+38F, 3.402823466e+38F]
     */
    f32 host_yaw_rate_rad_s;
    /**
     * @brief Time stamp of the Front Camera's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 com_frame_mcu_ts_start_us;
    /**
     * @brief Time stamp of the Rear Camera's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 s_odt_time_stamp_us;
    /**
     * @brief Time stamp of the side Camera's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 s_bb_time_stamp_us;
    /**
     * @brief Time stamp of the Front Looking Radar's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 time_stamp_mfr_us;
    /**
     * @brief Time stamp of the Front Left Radar's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 time_stamp_fl_us;
    /**
     * @brief Time stamp of the Front Right Radar's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 time_stamp_fr_us;
    /**
     * @brief Time stamp of the Rear Left Radar's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 time_stamp_rl_us;
    /**
     * @brief Time stamp of the Rear Right Radar's FOV.
     *
     * Unit: microseconds
     * Resolution: 1
     * Range: [0, 4294967295]
     */
    u32 time_stamp_rr_us;
    /**
     * The timestamp to which tracked objects in the buffer are related to.
     * Unit: microseconds
     * Resolution: 2
     * Range: [0, 4294967295]
     */
    u32 objects_timestamp_2us;
    /**
     * Unit: N/A
     * Resolution: 1
     * Range: [0, OBJS_MAX_NUM_EXT_DYN]
     */
    u8 num_objects;
};

/**
 * \brief OBJS output
 */
struct OBJS_output_S
{
    /**
     * @brief This flag indicates if there is an error from Object Fusion.
     *
     * This flag is set to TRUE if any of the checks have detected a fault.
     * It combines both debounced and immediate error conditions.
     *
     * Unit: bool
     * Resolution: N/A
     * Range: [TRUE, FALSE]
     */
    bool_T object_fusion_error_flag;
};


/**
 * \brief Debug structure for OBJS
 */
struct OBJS_dbg_data_S
{
    /**
     * Absolute velocity angle for Check #8.
     */
    f32 check8_abs_vel_angle_deg[OBJS_MAX_NUM_EXT_DYN];
    /**
     * Debounce counter for Check #4.
     */
    u8 check4_debounce_counter;
    /**
     * Debounce counter for Check #5.
     */
    u8 check5_debounce_counter;
    /**
     * Debounce counter for Check #7.
     */
    u8 check7_debounce_counter;
    /**
     * Debounce counter for Check #8.
     */
    u8 check8_debounce_counter;
    /**
     * Debounce counter for Check #9.
     */
    u8 check9_debounce_counter;
    /**
     * Debounce counter for Check #10.
     */
    u8 check10_debounce_counter;
    /**
     * Debounce counter for Check #11.
     */
    u8 check11_debounce_counter;
    /**
     * Debounce counter for Check #13.
     */
    u8 check13_debounce_counter;
    /**
     * Debounce counter for Timestamp Refresh Check.
     */
    u8 ts_ref_deb_cnt;
    /**
     * Debounce counter for Timestamp Tolerance Check.
     */
    u8 ts_tol_deb_cnt;
   /**
     * check4 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 4.
     */
    bool_T check4_fault_flag;
    /**
     * check5 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 5.
     */
    bool_T check5_fault_flag;
    /**
     * check7 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 7.
     */
    bool_T check7_fault_flag;
    /**
     * check8 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 8.
     */
    bool_T check8_fault_flag;
    /**
     * check9 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 9.
     */
    bool_T check9_fault_flag;
    /**
     * check10 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 10.
     */
    bool_T check10_fault_flag;
    /**
     * check11 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 11.
     */
    bool_T check11_fault_flag;
    /**
     * check13 fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to check 13.
     */
    bool_T check13_fault_flag;
    /**
     * Timestamp Refresh Check fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to the timestamp refresh check.
     * This check verifies if the timestamps of the input objects are being refreshed as expected.
     */
    bool_T ts_ref_check_fault_flag;
    /**
     * Timestamp Tolerance Check fault flag.
     * This flag is used to indicate if there is a fault in the object detection process related to the timestamp tolerance check.
     * This check verifies if the timestamps of the input objects are within an acceptable tolerance range.
     */
    bool_T ts_tole_check_fault_flag;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;
} ;

/**
 * Enumeration defining Worker Error States
 */
enum OBJS_error_code_E
{
    /**
     * A critical error has occurred inside the module.
     */
    OBJS_EC_CRITICAL = 0,
    /**
     * No error, module is running in normal mode.
     */
    OBJS_EC_NONE = 1,
    /**
     * One or more of the required worker configuration sets are not valid (parameters
     * are not inside the required range or required interface has not been called).
     */
    OBJS_EC_CONFIG_INVALID = 2,
    /**
     * This error is set after the call of MODU_Init(). It will stay until all config
     * types are set and MODU_Reset() is called.
     */
    OBJS_EC_SETUP_INCOMPLETE = 3,
    /**
     * This error is set if MODU_Update() was called while the worker state is not
     * OBJS_SC_STANDBY.
     */
    OBJS_EC_NOT_IN_STANDBY = 4,
    /**
     * One or several MODU_Update() mandatory input values are null.
     */
    OBJS_EC_INPUT_NULL = 5,
    /**
     * One or several MODU_Update() available input values are not in the specified
     * range or are corrupted.
     */
    OBJS_EC_INPUT_INVALID = 6,
    /**
     * One or several MODU_Update() output values are null.
     */
    OBJS_EC_OUTPUT_NULL = 7,
    /**
     * One or several MODU_Update() output values are not in the specified range or
     * are corrupted.
     */
    OBJS_EC_OUTPUT_INVALID = 8
};

/**
 * Enumeration defining worker states.
 */
enum OBJS_status_code_E
{
    /**
     * Worker is in error state. Details about the error can be found by calling
     * OBJS_GetError().
     *
     * ATTENTION: It is required to call OBJS_Reset() before further processing can be
     * done and to get a valid output again.
     */
    OBJS_SC_ERROR = 0,
    /**
     * Standby state of the module. Everything is set up correctly but no data is
     * processed currently.
     */
    OBJS_SC_STANDBY = 1,
    /**
     * Module is currently generating output data from input data.
     */
    OBJS_SC_UPDATING = 2
};


/**
 * \brief Update function of the worker. The output data is derived from the
 * given input data.
 * It is required to set all worker configuration types and to call
 * OBJS_Reset() before the first call of this function.
 * It is required that the worker is in state OBJS_SC_STANDBY before the call of
 * this function.
 * It is required to call OBJS_GetState() and OBJS_GetError() afterwards to
 * check if an error occurred during execution of the function.
 * It is required to call OBJS_Reset() in case the worker goes into state
 * OBJS_SC_ERROR after the call of this function.
 *
 * \param[in] input: Input data for the worker
 * \param[in] output: Output data of the worker
 */
void OBJS_Update(const struct OBJS_input_S *input, struct OBJS_output_S *output);

/**
 * \brief This function initializes the worker.
 *
 *  This shall be the very first worker interface called. The worker
 * state is set to the initial value OBJS_SC_ERROR. Only the correct sequence
 * (setting required configurations followed by OBJS_Reset()) allows the
 * transition to worker state OBJS_SC_STANDBY which allows calling OBJS_Update().
 */
void OBJS_Init(void);

/**
 * \brief This function performs the complete reset of the worker.
 * This function sets all worker internal variables to initial
 * default values (except for variables related to the initialization data).
 * 
 * It is required to call this function at startup before the first call of
 * OBJS_Update() or when the system shall be reset.
 * It is required that all worker initialization data (worker configuration, non-
 * volatile data, variant configuration) is set and valid before the this function
 * is called. If this function fails it will not be possible to call
 * OBJS_Update().
 */
void OBJS_Reset(void);

/**
 * \brief Set the worker configuration.
 *  It is mandatory to set a valid configuration to the worker.
 *
 * \param[in] p_config: Pointer to worker configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if one or more
 * configuration values are outside the valid range or configuration points to
 * NULL.
 */
bool_T OBJS_SetConfig(const struct OBJS_cfg_S *p_config);

/**
 * \brief Get the configuration parameters of the worker.
 * When no configuration parameters are set the default
 * configuration parameters are returned.
 *
 * * \param[out] p_config: Pointer to the worker configuration structure.
 */
void OBJS_GetConfig(struct OBJS_cfg_S *p_config);

/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 */
enum OBJS_status_code_E OBJS_GetState(void);

/**
 * \brief Get the worker error code.
 *  An error is returned only once. After the call of this function
 * the error code is reset to OBJS_EC_NONE if the worker status is not
 * OBJS_SC_ERROR.
 * \return The worker error code.
 */
enum OBJS_error_code_E OBJS_GetError(void);

/**
 * \brief Get the worker debug information.
 *
 * \param[out] p_dbg_data: Pointer to the worker debug data structure.
 */
void OBJS_GetDebugData(struct OBJS_dbg_data_S *p_dbg_data);

/**
 * \}
 */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /*I_OBJS_H*/
