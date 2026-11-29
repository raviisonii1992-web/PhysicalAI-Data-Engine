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

/****************************************************
 *  \file ebar02.h
 *  \ingroup EBAR02
 *  \brief Emergency Braking Arbitration Component
 *  Created on: 23-AUG-2026 13:31:00                      
 *  Header file for Emergency Braking Arbiration Logic (EBAR02)       
 *  Original author: Dominik Lenk                     
 ****************************************************/

#ifndef I_EBAR02_H
#define I_EBAR02_H

#include "dstdbool.h"
#include "dstdint.h"


#ifdef EBAR02_SIL_ENABLE
#include "ebar02_sdf.h"
#endif /* EBAR02_SIL_ENABLE */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \addtogroup EBAR02
 * \{
 */

/**
 * \brief Enumeration defining Worker Error States
 */
enum EBAR02_error_code_E
{
    /**
     * A critical error has occurred inside the module.
     */
    EBAR02_EC_CRITICAL = 0,
    /**
     * No error, module is running in normal mode.
     */
    EBAR02_EC_NONE = 1,
    /**
     * One or more of the required worker configuration sets are not valid (parameters
     * are not inside the required range or required interface has not been called).
     */
    EBAR02_EC_CONFIG_INVALID = 2,
    /**
     * This error is set after the call of EBAR02_Init(). It will stay until all config
     * types are set and EBAR02_Reset() is called.
     */
    EBAR02_EC_SETUP_INCOMPLETE = 3,
    /**
     * Reserved/Unused.
     */
    EBAR02_EC_NOT_IN_STANDBY = 4,
    /**
     * One or several EBAR02_Update() mandatory input values are null.
     */
    EBAR02_EC_INPUT_NULL = 5,
    /**
     * One or several EBAR02_Update() available input values are not in the specified
     * range or are corrupted.
     */
    EBAR02_EC_INPUT_INVALID = 6,
    /**
     * One or several EBAR02_Update() output values are null.
     */
    EBAR02_EC_OUTPUT_NULL = 7,
    /**
     * One or several EBAR02_Update() output values are not in the specified range or
     * are corrupted.
     */
    EBAR02_EC_OUTPUT_INVALID = 8
};

/**
 * \brief Enumeration defining worker states.
 */
enum EBAR02_status_code_E
{
    /**
     * Worker is in error state. Details about the error can be found by calling
     * EBAR02_GetError().
     *
     * ATTENTION: It is required to call EBAR02_Reset() before further processing can be
     * done and to get a valid output again.
     */
    EBAR02_SC_ERROR = 0,
    /**
     * Standby state of the module. Everything is set up correctly but no data is
     * processed currently.
     */
    EBAR02_SC_STANDBY = 1,
    /**
     * Module is currently generating output data from input data.
     */
    EBAR02_SC_UPDATING = 2
};


/**
 * \brief Enum listing the possible results for the EBAR02 arbitration.
 */
enum EBAR02_arbitration_status_E
{
    /**
     * Indicates that neither V-AEB nor F-AEB request is used as output (e.g. no
     * braking/warning).
     */
    EBAR02_AS_NONE = 0,
    /**
     * Indicates that the Vision AEB request is used as output.
     */
    EBAR02_AS_VAEB = 1,
    /**
     * Indicates that the Fusion AEB request is used as output.
     */
    EBAR02_AS_FAEB = 2
};

/**
 * \brief Emergency brake warning for the HMI (based on CAFC enum with same name)
 */
enum EBAR02_brake_hmi_warning_E
{
    /**
     * No Warning
     */
    EBAR02_BHW_WARNING_OFF = 0,
    /**
     * Only brake display warning
     */
    EBAR02_BHW_WARNING_DISPLAY = 1,
    /**
     * Brake audio warning
     */
    EBAR02_BHW_WARNING_AUDIO = 2,
    /**
     * Brake haptic warning
     */
    EBAR02_BHW_WARNING_HAPTIC = 3
};

/**
 * \brief Emergency braking state (based on CAFC enum with same name)
 */
enum EBAR02_brake_request_state_E
{
    /**
     * No braking
     */
    EBAR02_BRS_OFF = 0,
    /**
     * Prefill the brakes
     */
    EBAR02_BRS_PREFILL = 1,
    /**
     * Brake for driver warning
     */
    EBAR02_BRS_WARN_BRAKE = 2,
    /**
     * Do partial braking
     */
    EBAR02_BRS_PART_BRAKE = 3,
    /**
     * Do full braking
     */
    EBAR02_BRS_FULL_BRAKE = 4,
    /**
     * Do driver brake support
     */
    EBAR02_BRS_DBS_BRAKE = 5
};

/**
* \brief Enumeration defining the camera degradation and blockage states.
*/
enum EBAR02_camera_degradation_status_E
{
    /** 
     * No degradation reported 
     */
    EBAR02_CDS_NORMAL = 0,
    /** 
     * Degradation reported 
     */
    EBAR02_CDS_DEGRADED = 1,
    /** 
     * Partially blocked
     */
    EBAR02_CDS_PARTIALLY_BLOCKED = 2,
    /** 
     * Fully blocked
     */
    EBAR02_CDS_FULLY_BLOCKED = 3,
    /** 
     * Fault: Wind Shield Failsafe
     */
    EBAR02_CDS_FAULT_WIND_SHIELD_FAILSAFE = 4,
    /** 
     * Fault: Out of Focus Failsafe
     */
    EBAR02_CDS_FAULT_OUT_OF_FOCUS_FAILSAFE = 5,
    /** 
     * Fault: Out of Calibration Failsafe
     */
    EBAR02_CDS_FAULT_OUT_OF_CALIBRATION_FAILSAFE = 6
};

/**
* \brief Enumeration defining the radar blockage states.
*/
enum EBAR02_radar_blockage_status_E
{
    /** 
     * No blockage reported 
     */
    EBAR02_RDS_NORMAL = 0,
    /** 
     * Blockage reported
     */
    EBAR02_RDS_BLOCKED = 1
};

/**
 * \brief Configuration structure for EBAR02
 */
struct EBAR02_cfg_S
{
    /**
     * Minimum velocity to allow F-AEB braking.
     *
     * Note: 695 cm/s is equivalent to 25 km/h
     *
     * Default: 695U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 min_velocity_faeb_cmps;
    /**
     * Maximum velocity to allow F-AEB braking.
     *
     * Note: 2223 cm/s is equivalent to 80 km/h
     *
     * Default: 2223U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 max_velocity_faeb_cmps;
    /**
     * Maximum speed reduction in case of F-AEB braking (Normal camera state).
     *
     * Note: 1806 cm/s is equivalent to 65 km/h
     *
     * Default: 1806U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 max_speed_red_faeb_normal_cmps;
    /**
     * Maximum speed reduction in case of F-AEB braking (Degraded camera state).
     *
     * Note: 666 cm/s is equivalent to 24 km/h
     *
     * Default: 666U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 max_speed_red_faeb_degrad_cmps;
    /**
     * Maximum brake force to be applied in case of F-AEB braking.
     *
     * Note: Only negative values are allowed. -500 is equivalent to an acceleration of -5 m/s^2.
     *
     * Default: -500
     * Range: [-32768, 0]
     * Unit: cm/s^2
     */
    si16 max_brake_force_faeb_cmps2;
} ;

/**
 * \brief Debug structure for EBAR02
 */
struct EBAR02_dbg_data_S
{
    /**
     * Speed reduction caused by FAEB
     * unit: cm/s
     */
    u16 faeb_spd_reduction_val_cmps;
    /**
     * Requested deceleration of FAEB
     * unit: cm/s^2
     */
    si16 internal_faeb_decel_request_cmps2;
    /**
     * HMI warning state for FAEB. 
     * unit: None
     */
    enum EBAR02_brake_hmi_warning_E internal_faeb_hmi_state;
    /**
     * Brake request state for FAEB.
     * unit: None
     */
    enum EBAR02_brake_request_state_E internal_faeb_brake_request_state;
    /**
     * flag indicating if FAEB deceleration is valid
     */
    bool_T is_faeb_dec_valid;
} ;

/**
 * \brief EBAR02 type for defining the result of the arbitration.
 */
struct EBAR02_arbitration_result_S
{
    /**
     * Timestamp of data creation.
     */
    u32 timestamp_us;
    /**
     * The final AEB target ID (after arbitration).
     */
    u32 target_id;
    /**
     * final time_to_collision after arbitration
     */
    u16 time_to_collision_ms;
    /**
     * The final requested deceleration (after arbitration).
     */
    si16 decel_request_cmps2;
    /**
     * Whether V-AEB or F-AEB won the arbitration (or neither).
     */
    enum EBAR02_arbitration_status_E arbitration_status;
    /**
     * The final brake state (after arbitration).
     */
    enum EBAR02_brake_request_state_E decel_state;
    /**
     * The final brake warning (after arbitration).
     */
    enum EBAR02_brake_hmi_warning_E hmi_state;
    /**
     * Alive counter of the struct content.
     * To be increased by one each time the data is updated.
     */
    u8 update_count;
    /**
     * Indicates whether the data in this struct is valid.
     * Data can only be used in case of TRUE.
     */
    bool_T valid;
} ;

/**
 *  \brief Generic type defining the vehicle signals needed by EBAR02.
 */
struct EBAR02_vehicle_input_S
{
    /**
     * Timestamp of data creation.
     */
    u32 timestamp_us;
    /**
     * Vehicle speed in centimeters per second
     */
    u16 vehicle_speed_cmps;
    /**
     * Alive counter of the struct content.
     * To be increased by one each time the data is updated.
     */
    u8 update_count;
    /**
     * Indicates whether the data in this struct is valid.
     * Data can only be used in case of TRUE.
     */
    bool_T valid;
} ;

/**
 * \brief Generic type defining the AEB input signals coming into EBAR02 for
 * arbitration.
 */
struct EBAR02_aeb_input_S
{
    /**
     * Timestamp of data creation.
     */
    u32 timestamp_us;
    /**
     * ID of the AEB target.
     * Might be the ME CIPV ID or the CAFS/OBJD ID, depending on the source.
     * Only relevant if is_target_available is TRUE
     */
    u32 target_id;
    /**
     * Time to collision of the AEB target in milliseconds.
     */
    u16 time_to_collision_ms;
    /**
     * Requested AEB deceleration
     */
    si16 decel_request_cmps2;
    /**
     * Brake state of the AEB function
     */
    enum EBAR02_brake_request_state_E decel_state;
    /**
     * Warning state of the AEB function
     */
    enum EBAR02_brake_hmi_warning_E hmi_state;
    /**
     * Alive counter of the struct content.
     * To be increased by one each time the data is updated.
     */
    u8 update_count;
    /**
     * Flag to indicate if the target data is valid or not (target_id and ttc)
     */
    bool_T is_target_available;
    /**
     * Indicates whether the data in this struct is valid.
     * Data can only be used in case of TRUE.
     */
    bool_T valid;
} ;

/**
 * \brief Structure containing the current health and blockage status of the sensors. 
 */
struct EBAR02_sensor_status_S
{
    /**
     * Timestamp of data creation.
     */
    u32 timestamp_us;
    /**
     * Degradation/blockage reported by the front camera
     */
    enum EBAR02_camera_degradation_status_E fc_degradation_status;
    /** 
     * Degradation/blockage reported by the radar
     */
    enum EBAR02_radar_blockage_status_E radar_blockage_status;
    /**
     * Alive counter of the struct content.
     * To be increased by one each time the data is updated.
     */
    u8 update_count;
    /**
     * Indicates whether the data in this struct is valid.
     * Data can only be used in case of TRUE.
     */
    bool_T valid;
} ;

/**
 * \brief Standard input structure containing pointers to input buffers
 */
struct EBAR02_input_S
{
    /**
     * AEB request coming from V-AEB.
     */
    struct EBAR02_aeb_input_S *vision_aeb_input;
    /**
     * AEB request coming from F-AEB.
     */
    struct EBAR02_aeb_input_S *fusion_aeb_input;
    /**
     * Information from vehicle bus, like velocity.
     */
    struct EBAR02_vehicle_input_S *vehicle_input;
    /**
     * Sensor status information (camera degradation and radar blockage).
     */
    struct EBAR02_sensor_status_S *sensor_status;
} ;


/**
 * \brief Standard output structure containing pointers to output buffers
 */
struct EBAR02_output_S
{
    /**
     * The arbitration result (indicates whether V-AEB, F-AEB or no request is used as
     * final output, requested deceleration, TTC, target id, ...).
     */
    struct EBAR02_arbitration_result_S *arbitration_result;
} ;


/**
 * \brief Update function of the worker. The output data is derived from the
 * given input data.
 * It is required to set all worker configuration types and to call
 * EBAR02_Reset() before the first call of this function.
 * It is required that the worker is in state EBAR02_SC_STANDBY before the call of
 * this function.
 * It is required to call EBAR02_GetState() and EBAR02_GetError() afterwards to
 * check if an error occurred during execution of the function.
 * It is required to call EBAR02_Reset() in case the worker goes into state
 * EBAR02_SC_ERROR after the call of this function.
 *
 * \param[in] input: Input data for the worker
 * \param[out] output: Output data of the worker
 */
void EBAR02_Update(const struct EBAR02_input_S input, struct EBAR02_output_S output);
/**
 * \brief This function initializes the worker.
 *
 *  This shall be the very first worker interface called. The worker
 * state is set to the initial value EBAR02_SC_ERROR. Only the correct sequence
 * (setting required configurations followed by EBAR02_Reset()) allows the
 * transition to worker state EBAR02_SC_STANDBY which allows calling EBAR02_Update().
 */
void EBAR02_Init(void);
/**
 * \brief This function performs the complete reset of the worker.
 * This function sets all worker internal variables to initial
 * default values (except for variables related to the initialization data).
 * 
 * It is required to call this function at startup before the first call of
 * EBAR02_Update() or when the system shall be reset.
 * It is required that the worker configuration is set and valid before 
 * this function is called. If this function fails it will not be possible to call
 * EBAR02_Update().
 */
void EBAR02_Reset(void);
/**
 * \brief Set the worker configuration.
 *  It is mandatory to set a valid configuration to the worker.
 *
 * \param[in] p_config: Pointer to worker configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if one or more
 * configuration values are outside the valid range or configuration points to
 * NULL.
 */
bool_T EBAR02_SetConfig(const struct EBAR02_cfg_S *p_config);
/**
 * \brief Get the configuration parameters of the worker.
 * When no configuration parameters are set the default
 * configuration parameters are returned.
 *
 * \param[out] p_config: Pointer to the worker configuration structure.
 */
void EBAR02_GetConfig(struct EBAR02_cfg_S *p_config);
/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 */
enum EBAR02_status_code_E EBAR02_GetState(void);
/**
 * \brief Get the worker error code.
 *  An error is returned only once. After the call of this function
 * the error code is reset to EBAR02_EC_NONE if the worker status is not
 * EBAR02_SC_ERROR.
 * \return The worker error code.
 */
enum EBAR02_error_code_E EBAR02_GetError(void);

/**
 * \brief Get the worker debug information.
 *
 * \param[out] p_dbg_data: Pointer to the worker debug data structure.
 */
void EBAR02_GetDebugData(struct EBAR02_dbg_data_S *p_dbg_data);


/**
 * \}
 */

#ifdef __cplusplus
}
#endif

#endif /*I_EBAR02_H*/

