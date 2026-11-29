/****************************************************
 *  \file dadi.h EBAR.h
 *  \ingroup EBAR
 *  \brief Emergency Braking Arbitration Component
 *  Created on: 16-Dez-2022 16:59:42                      
 *  Implementation of the Class EBAR       
 *  Original author: Dominik Lenk                     
 ****************************************************/

#ifndef I_EBAR_H
#define I_EBAR_H

#include "dstdbool.h"
#include "dstdint.h"


#ifdef EBAR_SIL_ENABLE
#include "ebar_sdf.h"
#endif /* EBAR_SIL_ENABLE */

#ifdef __cplusplus
extern "C" {
#endif

/**
 * \addtogroup EBAR
 * \{
 */

/**
 * Enumeration defining Worker Error States
 */
enum EBAR_error_code_E
{
    /**
     * A critical error has occurred inside the module.
     */
    EBAR_EC_CRITICAL = 0,
    /**
     * No error, module is running in normal mode.
     */
    EBAR_EC_NONE = 1,
    /**
     * One or more of the required worker configuration sets are not valid (parameters
     * are not inside the required range or required interface has not been called).
     */
    EBAR_EC_CONFIG_INVALID = 2,
    /**
     * This error is set after the call of MODU_Init(). It will stay until all config
     * types are set and MODU_Reset() is called.
     */
    EBAR_EC_SETUP_INCOMPLETE = 3,
    /**
     * This error is set if MODU_Update() was called while the worker state is not
     * EBAR_SC_STANDBY.
     */
    EBAR_EC_NOT_IN_STANDBY = 4,
    /**
     * One or several MODU_Update() mandatory input values are null.
     */
    EBAR_EC_INPUT_NULL = 5,
    /**
     * One or several MODU_Update() available input values are not in the specified
     * range or are corrupted.
     */
    EBAR_EC_INPUT_INVALID = 6,
    /**
     * One or several MODU_Update() output values are null.
     */
    EBAR_EC_OUTPUT_NULL = 7,
    /**
     * One or several MODU_Update() output values are not in the specified range or
     * are corrupted.
     */
    EBAR_EC_OUTPUT_INVALID = 8
};

/**
 * Enumeration defining worker states.
 */
enum EBAR_status_code_E
{
    /**
     * Worker is in error state. Details about the error can be found by calling
     * EBAR_GetError().
     *
     * ATTENTION: It is required to call EBAR_Reset() before further processing can be
     * done and to get a valid output again.
     */
    EBAR_SC_ERROR = 0,
    /**
     * Standby state of the module. Everything is set up correctly but no data is
     * processed currently.
     */
    EBAR_SC_STANDBY = 1,
    /**
     * Module is currently generating output data from input data.
     */
    EBAR_SC_UPDATING = 2
};


/**
 * \brief Enum listing the possible results for the EBAR arbitration.
 */
enum EBAR_arbitration_status_E
{
    /**
     * Indicates that neither V-AEB nor F-AEB request is used as output (e.g. no
     * braking/warning).
     */
    EBAR_AS_NONE = 0,
    /**
     * Indicates that the Vision AEB request is used as output.
     */
    EBAR_AS_VAEB = 1,
    /**
     * Indicates that the Fusion AEB request is used as output.
     */
    EBAR_AS_FAEB = 2
};

/**
 * Emergency brake warning for the HMI (based on CAFC enum with same name)
 */
enum EBAR_brake_hmi_warning_E
{
    /**
     * No Warning
     */
    EBAR_BHW_WARNING_OFF = 0,
    /**
     * Only break display warning
     */
    EBAR_BHW_WARNING_DISPLAY,
    /**
     * Break audio warning
     */
    EBAR_BHW_WARNING_AUDIO,
    /**
     * Break haptic warning
     */
    EBAR_BHW_WARNING_HAPTIC
};

/**
 * Emergency braking state (based on CAFC enum with same name)
 */
enum EBAR_brake_request_state_E
{
    /**
     * No braking
     */
    EBAR_BRS_OFF = 0,
    /**
     * Prefill the breaks
     */
    EBAR_BRS_PREFILL,
    /**
     * Brake for driver warning
     */
    EBAR_BRS_WARN_BRAKE,
    /**
     * Do partial braking
     */
    EBAR_BRS_PART_BRAKE,
    /**
     * Do full braking
     */
    EBAR_BRS_FULL_BRAKE,
    /**
     * Do driver brake support
     */
    EBAR_BRS_DBS_BRAKE
};

enum EBAR_camera_degradation_status_E
{
    /* 
     * No degrdation reported 
     */
    EBAR_CDS_NORMAL = 0,
    /* 
     * Degrdation reported 
     */
    EBAR_CDS_DEGRADED,
    /* 
     * Partially blocked
     */
    EBAR_CDS_PARTIALLY_BLOCKED,
    /* 
     * Fully blocked
     */
    EBAR_CDS_FULLY_BLOCKED
};

enum EBAR_radar_blockage_status_E
{
    /* 
     * No degrdation reported 
     */
    EBAR_RDS_NORMAL = 0,
    /* 
     * Blockage reported
     */
    EBAR_RDS_BLOCKED
};

/**
 * \brief Configuration structure for EBAR
 */
struct EBAR_cfg_S
{
    /**
     * Minimum velocity to allow F-AEB braking.
     *
     * Note: 556 cm/s is equivalent to 20 km/h
     *
     * Default: 556U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 min_velocity_faeb_cmps;
    /**
     * Maximum velocity to allow F-AEB braking.
     *
     * Note: 1806 cm/s is equivalent to 65 km/h
     *
     * Default: 1806U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 max_velocity_faeb_cmps;
    /**
     * Maximum speed reduction in case of F-AEB braking.
     *
     * Note: 417 cm/s is equivalent to 15 km/h
     *
     * Default: 417U
     * Range: [0U, 65535U]
     * Unit: cm/s
     */
    u16 max_speed_reduction_faeb_cmps;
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
 * \brief Debug structure for EBAR
 */
struct EBAR_dbg_data_S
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
    enum EBAR_brake_hmi_warning_E internal_faeb_hmi_state;
    /**
     * Brake request state for FAEB.
     * unit: None
     */
    enum EBAR_brake_request_state_E internal_faeb_brake_request_state;
    /**
     * flag indicating if FAEB deceleration is valid
     */
    bool_T is_faeb_dec_valid;
} ;

/**
 * \brief EBAR type for defining the result of the arbitration.
 */
struct EBAR_arbitration_result_S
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
    enum EBAR_arbitration_status_E arbitration_status;
    /**
     * The final brake state (after arbitration).
     */
    enum EBAR_brake_request_state_E decel_state;
    /**
     * The final brake warning (after arbitration).
     */
    enum EBAR_brake_hmi_warning_E hmi_state;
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
 *  \brief Generic type defining the vehicle signals needed by EBAR.
 */
struct EBAR_vehicle_input_S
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
 * \brief Generic type defining the AEB input signals coming into EBAR for
 * arbitration.
 */
struct EBAR_aeb_input_S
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
     * ID of the AEB target.
     * Might be the ME CIPV ID or the CAFS/OBJD ID, depending on the source.
     * Only relevant if is_target_available is TRUE
     */
    u16 time_to_collision_ms;
    /**
     * Requested AEB deceleration
     */
    si16 decel_request_cmps2;
    /**
     * Brake state of the AEB function
     */
    enum EBAR_brake_request_state_E decel_state;
    /**
     * Warning state of the AEB function
     */
    enum EBAR_brake_hmi_warning_E hmi_state;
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

struct EBAR_sensor_status_S
{
    /**
     * Timestamp of data creation.
     */
    u32 timestamp_us;
    /* 
     * Degradation/blockage reported by the front camera
     */
    enum EBAR_camera_degradation_status_E fc_degradation_status;
    /* 
     * Degradation/blockage reported by the radar
     */
    enum EBAR_radar_blockage_status_E radar_blockage_status;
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
 * Standard input structure containing pointers to input buffers
 */
struct EBAR_input_S
{
    /**
     * AEB request coming from V-AEB.
     */
    struct EBAR_aeb_input_S *vision_aeb_input;
    /**
     * AEB request coming from F-AEB.
     */
    struct EBAR_aeb_input_S *fusion_aeb_input;
    /**
     * Information from vehicle bus, like velocity.
     */
    struct EBAR_vehicle_input_S *vehicle_input;
    /**
     * Sensor status information (camera degradation and radar blockage).
     */
    struct EBAR_sensor_status_S *sensor_status;
} ;


/**
 * Standard output structure containing pointers to output buffers
 */
struct EBAR_output_S
{
    /**
     * The arbitration result (indicates whether V-AEB, F-AEB or no request is used as
     * final output, requested deceleration, TTC, target id, ...).
     */
    struct EBAR_arbitration_result_S *arbitration_result;
} ;


/**
 * \brief Update function of the worker. The output data is derived from the
 * given input data.
 * It is required to set all worker configuration types and to call
 * EBAR_Reset() before the first call of this function.
 * It is required that the worker is in state EBAR_SC_STANDBY before the call of
 * this function.
 * It is required to call EBAR_GetState() and EBAR_GetError() afterwards to
 * check if an error occurred during execution of the function.
 * It is required to call EBAR_Reset() in case the worker goes into state
 * EBAR_SC_ERROR after the call of this function.
 *
 * \param[in] input: Input data for the worker
 * \param[in] output: Output data of the worker
 */
void EBAR_Update(const struct EBAR_input_S input, struct EBAR_output_S output);
/**
 * \brief This function initializes the worker.
 *
 *  This shall be the very first worker interface called. The worker
 * state is set to the initial value EBAR_SC_ERROR. Only the correct sequence
 * (setting required configurations followed by EBAR_Reset()) allows the
 * transition to worker state EBAR_SC_STANDBY which allows calling EBAR_Update().
 */
void EBAR_Init(void);
/**
 * \brief This function performs the complete reset of the worker.
 * This function sets all worker internal variables to initial
 * default values (except for variables related to the initialization data).
 * 
 * It is required to call this function at startup before the first call of
 * EBAR_Update() or when the system shall be reset.
 * It is required that all worker initialization data (worker configuration, non-
 * volatile data, variant configuration) is set and valid before the this function
 * is called. If this function fails it will not be possible to call
 * EBAR_Update().
 */
void EBAR_Reset(void);
/**
 * \brief Set the worker configuration.
 *  It is mandatory to set a valid configuration to the worker.
 *
 * \param[in] p_config: Pointer to worker configuration structure.
 * \return TRUE if configuration was set successfully, FALSE if one or more
 * configuration values are outside the valid range or configuration points to
 * NULL.
 */
bool_T EBAR_SetConfig(const struct EBAR_cfg_S *p_config);
/**
 * \brief Get the configuration parameters of the worker.
 * When no configuration parameters are set the default
 * configuration parameters are returned.
 *
 * * \param[out] p_config: Pointer to the worker configuration structure.
 */
void EBAR_GetConfig(struct EBAR_cfg_S *p_config);
/**
 * \brief Get the worker state.
 *
 * \return The state of the worker.
 */
enum EBAR_status_code_E EBAR_GetState(void);
/**
 * \brief Get the worker error code.
 *  An error is returned only once. After the call of this function
 * the error code is reset to EBAR_EC_NONE if the worker status is not
 * EBAR_SC_ERROR.
 * \return The worker error code.
 */
enum EBAR_error_code_E EBAR_GetError(void);

/**
 * \brief Get the worker debug information.
 *
 * \param[out] p_dbg_data: Pointer to the worker debug data structure.
 */
void EBAR_GetDebugData(struct EBAR_dbg_data_S *p_dbg_data);


/**
 * \}
 */

#ifdef __cplusplus
}
#endif

#endif /*I_EBAR_H*/

