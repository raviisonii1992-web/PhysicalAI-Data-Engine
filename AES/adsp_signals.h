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
 
 
/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

#ifndef I_ADSP_SIGNALS_H
#define I_ADSP_SIGNALS_H

#include "casp_all.h"
#include "mwcr_ids.h"
#include "dadi_dbg_types.h"
#include "tmp_pdf.h"

#ifndef APP_PLUGIN_LIB
#   ifdef APP_PLUGIN_EXPORT
#       define APP_PLUGIN_LIB __declspec(dllexport)
#   else
#       define APP_PLUGIN_LIB __declspec(dllimport)
#   endif
#endif

class ASIG
{
public:
    /**
     * Interface which resets content of all buffers from the middleware
     */
    static void ASIG_ResetStaticData();

    /**
     * Interface to register EITP items
     */
    static void ASIG_RegisterEitpItems();

    /**
     * Is called everytime when the system created an updated version of the output structure with the given id.
     * \param[in] data_id - id of the data.
     * \param[in] p_data  - pointer to the data.
     */
    static void ASIG_InternalSignals(enum MWCR_messages_ids_E data_id, const void *p_data);


    /**
     * Is called everytime when the system created an updated version of the output structure with the given id.
     * \param[in] data_id - id of the data.
     * \param[in] p_data  - pointer to the data.
     */
    static void ASIG_DebugSignals(enum DADI_debug_output_E data_id, const void* p_data);

private:
    ASIG() {}
};

#ifdef __cplusplus
extern "C" {
#endif
/**
 * Interface to access class method
 */
void ASIG_InternalSignalsC(enum MWCR_messages_ids_E data_id, const void *p_data);
/**
 * Interface to access class method
 */
void ASIG_DebugSignalsC(enum DADI_debug_output_E data_id, const void *p_data);
#ifdef __cplusplus
}
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the acc_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_acc_info_S* getACC_INFO(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the acc_speed_dist_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_acc_speed_distance_info_S* getACC_SPEED_DIST_INFO(int cycle = 1);
#endif

#if (F_AD_FUSA_LONG == F_DAS_ON) || (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the acc_state_hmi buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_acc_state_hmi_S* getACC_STATE_HMI(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the accf_gen_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_accf_generic_input_S* getACCF_GEN_INPUT(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the accf_gen_output buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_accf_generic_outputs_S* getACCF_GEN_OUTPUT(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the aeb_ess_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ext_aeb_ess_input_S* getAEB_ESS_INPUT(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the aes_ess_free_path buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_aes_ess_free_path_S* getAES_ESS_FREE_PATH(int cycle = 1);
#endif

#if (F_AD_HOD_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the air_temperature buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_temperature_sensor_input_S* getAIR_TEMPERATURE(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the drv_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_driver_state_S* getDRV_STATUS(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the ego_path_gen buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ego_path_gen_S* getEGO_PATH_GEN(int cycle = 1);

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the emer_func_plan_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_emer_func_plan_input_S* getEMER_FUNC_PLAN_INPUT(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the emergency_function_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_emer_func_status_hmi_S* getEMERGENCY_FUNCTION_STATUS(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the emergency_steering_profile buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_emergency_steering_profile_S* getEMERGENCY_STEERING_PROFILE(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the ess_planning_state buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ess_planning_status_S* getESS_PLANNING_STATE(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the ext_lat_logic_flags buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ext_lat_logic_flags_S* getEXT_LAT_LOGIC_FLAGS(int cycle = 1);
#endif

#if (F_AD_HOD_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the hands_off_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_hands_off_info_S* getHANDS_OFF_INFO(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the hmi_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_driver_hmi_input_S* getHMI_INPUT(int cycle = 1);

/**
 * @brief Interface which returns content of the host_state_gen buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_host_state_base_S* getHOST_STATE_GEN(int cycle = 1);

#if (F_AD_ROUTE_PLANNING == F_DAS_ON) || (F_AD_SLCA_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the lane_change_plan_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lane_change_plan_status_S* getLANE_CHANGE_PLAN_STATUS(int cycle = 1);
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON) || (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_control buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_control_S* getLAT_CONTROL(int cycle = 1);
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON) || (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_decel_req buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_decel_request_S* getLAT_DECEL_REQ(int cycle = 1);
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_fusa_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_fusa_input_S* getLAT_FUSA_INPUT(int cycle = 1);
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_fusa_output buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_fusa_output_S* getLAT_FUSA_OUTPUT(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_planning_output buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lateral_planning_S* getLAT_PLANNING_OUTPUT(int cycle = 1);
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lat_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_status_S* getLAT_STATUS(int cycle = 1);
#endif

#if (F_AD_FUSA_LATERAL == F_DAS_ON) || (F_AD_LATERAL_FUNCTIONS == F_DAS_ON) || (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the lateral_function_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lat_func_S* getLATERAL_FUNCTION_STATUS(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lcs_traject_plan_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lcs_traject_plan_status_S* getLCS_TRAJECT_PLAN_STATUS(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lka_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_rdm_info_S* getLKA_INFO(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lka_traject_plan_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lka_traject_plan_status_S* getLKA_TRAJECT_PLAN_STATUS(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the loct_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_loct_info_S* getLOCT_INFO(int cycle = 1);
#endif

#if (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the long_plan_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_long_plan_status_S* getLONG_PLAN_STATUS(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the long_planning_output buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_long_planning_S* getLONG_PLANNING_OUTPUT(int cycle = 1);
#endif

#if (F_AD_FUSA_LONG == F_DAS_ON) || (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
/**
 * @brief Interface which returns content of the longitud_control buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_longitud_control_S* getLONGITUD_CONTROL(int cycle = 1);
#endif

#if (F_AD_FUSA_LONG == F_DAS_ON)
/**
 * @brief Interface which returns content of the lot_fusa_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lot_fusa_input_S* getLOT_FUSA_INPUT(int cycle = 1);
#endif

#if (F_AD_FUSA_LONG == F_DAS_ON)
/**
 * @brief Interface which returns content of the lot_fusa_output buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lot_fusa_output_S* getLOT_FUSA_OUTPUT(int cycle = 1);
#endif

#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lot_torque_control buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lot_torque_control_S* getLOT_TORQUE_CONTROL(int cycle = 1);
#endif

#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
/**
 * @brief Interface which returns content of the lot_torque_input buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lot_torque_input_S* getLOT_TORQUE_INPUT(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the me4_failsafe_signals buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_me4_failsafe_S* getME4_FAILSAFE_SIGNALS(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the planning_to_dmod buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_planning_to_dmod_S* getPLANNING_TO_DMOD(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the road_angle_estimation buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_road_angle_estimation_S* getROAD_ANGLE_ESTIMATION(int cycle = 1);

#if (F_AD_LOT_TORQUE_CTRL == F_DAS_ON)
/**
 * @brief Interface which returns content of the road_load_estimation buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_road_load_estimation_S* getROAD_LOAD_ESTIMATION(int cycle = 1);
#endif

#if (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the route_plan buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_route_plan_S* getROUTE_PLAN(int cycle = 1);
#endif

#if (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the route_plan_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_route_plan_status_S* getROUTE_PLAN_STATUS(int cycle = 1);
#endif

#if (F_AD_SLCA_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the slca_hmi_out buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_slca_hmi_output_S* getSLCA_HMI_OUT(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the veh_input_signals buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_veh_input_signals_S* getVEH_INPUT_SIGNALS(int cycle = 1);

#if (F_AD_LONG_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the acc_ego_model_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_acc_ego_model_info_S* getACC_EGO_MODEL_INFO(int cycle = 1);
#endif

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
/**
 * @brief Interface which returns content of the adj_lane_obj_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_adj_lane_object_info_S* getADJ_LANE_OBJ_INFO(int cycle = 1);
#endif

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
/**
 * @brief Interface which returns content of the ca_obj_enrichment_list buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ca_obj_enrichment_list_S* getCA_OBJ_ENRICHMENT_LIST(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the collision_target_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_collision_target_S* getCOLLISION_TARGET_INFO(int cycle = 1);
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON) || (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the common_lat_act_data buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_common_lateral_act_data_S* getCOMMON_LAT_ACT_DATA(int cycle = 1);
#endif

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
/**
 * @brief Interface which returns content of the construction_area_objects buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_fcam_cnstr_area_S* getCONSTRUCTION_AREA_OBJECTS(int cycle = 1);
#endif

#if (F_AD_CROSSING_TARGETS == F_DAS_ON)
/**
 * @brief Interface which returns content of the crossing_target buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_crossing_target_S* getCROSSING_TARGET(int cycle = 1);
#endif

#if (F_AD_MAP_FUSION == F_DAS_ON)
/**
 * @brief Interface which returns content of the digital_map buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_map_horizon_info_S* getDIGITAL_MAP(int cycle = 1);
#endif

#if (F_AD_MAP_FUSION == F_DAS_ON)
/**
 * @brief Interface which returns content of the digital_map_reco buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_map_horizon_info_S* getDIGITAL_MAP_RECO(int cycle = 1);
#endif

#if (F_AD_EXT_DMS == F_DAS_ON)
/**
 * @brief Interface which returns content of the dms_driver_state buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_dms_driver_state_S* getDMS_DRIVER_STATE(int cycle = 1);
#endif

#if (F_AD_DRSM_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the driver_state_monitor buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_drsm_driver_state_S* getDRIVER_STATE_MONITOR(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the dyn_obj_enrichment_list buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_dyn_obj_enrichment_list_S* getDYN_OBJ_ENRICHMENT_LIST(int cycle = 1);

/**
 * @brief Interface which returns content of the dynamic_object_list buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_gen_dynamic_object_list_S* getDYNAMIC_OBJECT_LIST(int cycle = 1);

/**
 * @brief Interface which returns content of the ego_lane_change buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ego_lane_change_S* getEGO_LANE_CHANGE(int cycle = 1);

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * @brief Interface which returns content of the elk_activation_data buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_elk_activation_data_S* getELK_ACTIVATION_DATA(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the elmo_ref_polynomials buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_elmo_ref_polynomials_S* getELMO_REF_POLYNOMIALS(int cycle = 1);
#endif

#if (F_AD_ONCD_INFO == F_DAS_ON)
/**
 * @brief Interface which returns content of the eshil_target_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_eshil_target_info_S* getESHIL_TARGET_INFO(int cycle = 1);
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the ess_activation_data buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ess_activation_data_S* getESS_ACTIVATION_DATA(int cycle = 1);
#endif

#if (F_AD_CROSSING_TARGETS == F_DAS_ON)
/**
 * @brief Interface which returns content of the ext_collision_targets buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_ext_collision_targets_S* getEXT_COLLISION_TARGETS(int cycle = 1);
#endif

#if (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
/**
 * @brief Interface which returns content of the fused_speed_limits buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_fused_speed_limit_info_S* getFUSED_SPEED_LIMITS(int cycle = 1);
#endif

#if (F_AD_HOD_NN_ALGO == F_DAS_ON)
/**
 * @brief Interface which returns content of the hands_off_info_nn buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_hands_off_info_nn_S* getHANDS_OFF_INFO_NN(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the lane_boundaries buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_gen_lane_boundaries_S* getLANE_BOUNDARIES(int cycle = 1);

#if (F_AD_INT_ALCD == F_DAS_ON) || (F_AD_ROUTE_PLANNING == F_DAS_ON)
/**
 * @brief Interface which returns content of the lane_obj_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lane_objects_info_S* getLANE_OBJ_INFO(int cycle = 1);
#endif

#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * @brief Interface which returns content of the lcs_activation_data buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_lcs_activation_data_S* getLCS_ACTIVATION_DATA(int cycle = 1);
#endif

#if (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_LONG_TARGETS == F_DAS_ON) || (F_AD_VEH_FOLLOW == F_DAS_ON)
/**
 * @brief Interface which returns content of the long_targets buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_long_targets_S* getLONG_TARGETS(int cycle = 1);
#endif

#if (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
/**
 * @brief Interface which returns content of the me4_common_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_me4_common_info_S* getME4_COMMON_INFO(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the me4_ext_object_info_list buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_me4_ext_object_info_list_S* getME4_EXT_OBJECT_INFO_LIST(int cycle = 1);

#if (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
/**
 * @brief Interface which returns content of the me4_traffic_sign_list buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_me4_traffic_sign_list_S* getME4_TRAFFIC_SIGN_LIST(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the obj_detection_range buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_object_detection_range_S* getOBJ_DETECTION_RANGE(int cycle = 1);

#if (F_AD_LONG_CONTROL == F_DAS_ON) || (F_AD_LONG_TARGETS == F_DAS_ON)
/**
 * @brief Interface which returns content of the obstruction_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_obstruction_info_S* getOBSTRUCTION_INFO(int cycle = 1);
#endif

#if (F_AD_ONCD_INFO == F_DAS_ON)
/**
 * @brief Interface which returns content of the oncoming_vehicle_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_oncoming_vehicles_info_S* getONCOMING_VEHICLE_INFO(int cycle = 1);
#endif

/**
 * @brief Interface which returns content of the road_model buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_road_model_S* getROAD_MODEL(int cycle = 1);

#if (F_AD_SHIFT_IN_LANE == F_DAS_ON)
/**
 * @brief Interface which returns content of the shil_status buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_shil_status_S* getSHIL_STATUS(int cycle = 1);
#endif

#if (F_AD_ROUTE_PLANNING == F_DAS_ON) || (F_AD_SLCA_FUNCTION == F_DAS_ON)
/**
 * @brief Interface which returns content of the slca_activation_data buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_slca_activation_data_S* getSLCA_ACTIVATION_DATA(int cycle = 1);
#endif

#if (F_AD_EXT_TRAFFIC_RULES == F_DAS_ON) || (F_AD_INT_TRAFFIC_RULES == F_DAS_ON)
/**
 * @brief Interface which returns content of the traffic_rules buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_traffic_rules_S* getTRAFFIC_RULES(int cycle = 1);
#endif

#if (F_AD_EXT_TRAFFIC_SIGNS == F_DAS_ON)
/**
 * @brief Interface which returns content of the traffic_signs_on_path buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_traffic_signs_on_path_S* getTRAFFIC_SIGNS_ON_PATH(int cycle = 1);
#endif

#if (F_AD_VEH_FOLLOW == F_DAS_ON)
/**
 * @brief Interface which returns content of the vehicle_following_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_vehicle_following_info_S* getVEHICLE_FOLLOWING_INFO(int cycle = 1);
#endif

#if (F_AD_ONCD_INFO == F_DAS_ON)
/**
 * @brief Interface which returns content of the vru_lane_info buffer from the middleware
 * For the case of DAS_AD ADSP runs two 20ms cycles in one DAS_AD 40ms step, To get data of the first 20ms cycle, we 
 * return its data from the EITP item requestALL list.
 * Since the EITP list is stored in reverse-chronological order, Cycle 0 retrieves the second instance of the EITP list,
 * while Cycle 1 (latest, default) returns from the middleware.
 * @param cycle specifies which ADSP 20ms cycle output data to be returned
 */
const struct CASP_vru_lane_info_S* getVRU_LANE_INFO(int cycle = 1);
#endif

/* Interface which returns content of the DADI_dbg_w_errors_S buffer from DADI*/
const struct DADI_dbg_w_errors_S* getDADI_DBG_W_ERRORS();

#endif /* I_ADSP_SIGNALS_H */
