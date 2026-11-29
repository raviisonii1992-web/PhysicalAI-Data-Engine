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
/** \file wctl_eful.c
 *
 * \brief Source file of the Work controller eful
 *
 * \addtogroup mw_wctrls
 * @{
 */


/******************************************************************************/ 
/*   This is an auto generated file.                                          */ 
/*   Please do not change its content!                                        */ 
/******************************************************************************/ 

/******************************************************************************/ 
/*                Include common and project definition header                */ 
/******************************************************************************/ 
#include "tmp_pdf.h"                          /* Worker macro defines      */ 
#include "workers_fi.h"                          /* Worker macro defines      */ 
#include <xmwcr_platform_types.h>                /* Standard definitions      */ 
#if (EFUL_W_ENABLE == F_DAS_ON)

/******************************************************************************/ 
/*                      Include headers of the component                      */ 
/******************************************************************************/ 
#include "wctl_eful.h" 
 
/******************************************************************************/ 
/*                            Include other headers                           */ 
/******************************************************************************/ 
#include "eful.h" 
#include <mmgr.h> 
#include <mw_types.h> 
#include <fw_definitions.h> 
#include <mwcr_ids.h> 
#include <dbg_data_types.h> 
#include <dstring.h> 
#include <dassert.h> 
#include <dstdbool.h> 
#include <errm.h> 
/******************************************************************************/ 
/*                   Definition of local symbolic constants                   */ 
/******************************************************************************/ 
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
/**
 * \brief  adj_lane_obj_info history count.
 */
#define ADJ_LANE_OBJ_INFO_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  aeb_ess_input history count.
 */
#define AEB_ESS_INPUT_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  aes_ess_free_path history count.
 */
#define AES_ESS_FREE_PATH_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  collision_target_info history count.
 */
#define COLLISION_TARGET_INFO_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * \brief  common_lat_act_data history count.
 */
#define COMMON_LAT_ACT_DATA_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  ess_activation_data history count.
 */
#define ESS_ACTIVATION_DATA_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  ess_planning_state history count.
 */
#define ESS_PLANNING_STATE_HISTORY_COUNT 1U 
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
/**
 * \brief  hands_off_info history count.
 */
#define HANDS_OFF_INFO_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  hmi_input history count.
 */
#define HMI_INPUT_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  host_state_gen history count.
 */
#define HOST_STATE_GEN_HISTORY_COUNT 1U 
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
/**
 * \brief  oncoming_vehicle_info history count.
 */
#define ONCOMING_VEHICLE_INFO_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  road_model history count.
 */
#define ROAD_MODEL_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  veh_input_signals history count.
 */
#define VEH_INPUT_SIGNALS_HISTORY_COUNT 1U 
#endif

/******************************************************************************/ 
/*           Definition of exported types (typedef, enum, struct, union)      */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*                       Definition of local variables                        */ 
/******************************************************************************/ 
/**
 * \brief eful debug info object per worker
 */
static struct WCTL_Eful_debug_info_S eful_info;
/******************************************************************************/ 
/*                       Declaration of local static functions                */ 
/******************************************************************************/ 
/**
 * check the validity of worker input
 */
static void IsEfulInputValid(const struct EFUL_input_S* in_input,bool_T out_check_result_input[],const u8 in_no_of_inputs); 
/**
 * check the validity of worker output
 */
static void IsEfulOutputValid(const struct EFUL_output_S* in_output,bool_T out_check_result_output[],const u8 in_no_of_outputs); 
#ifdef INTERFACES_INTEGRATION_TEST 
void print_casp_elements(void* input, void* output, enum MWCR_critical_sec_ids_E worker_id); 
#endif
/******************************************************************************/ 
/*                      Definition of exported functions                      */ 
/******************************************************************************/ 

/**
 * \details
 *  Initialize the worker.
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,2207}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
void WCTL_EfulInit(void) 
{ 
    u32 i;
    for(i = LOGIC_ZERO; i < (u32)EFUL_TOTAL_INPUTS; ++i) 
    { 
        eful_info.msgs_timestamps.inputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        eful_info.msgs_timestamps.inputs[i].timestamp_us = 0;
    } 
    for(i = LOGIC_ZERO; i < (u32)EFUL_TOTAL_OUTPUTS; ++i) 
    { 
        eful_info.msgs_timestamps.outputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        eful_info.msgs_timestamps.outputs[i].timestamp_us = 0;
    } 
    eful_info.basic_info.m_worker_id = (u32)MWCR_WRID_EFUL;
    EFUL_Init(); 
}  

/**
 * \details
 *  Check the validity of worker input.
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,96}
 * \req{3100_SwReqSpec_MW,2015}
 * \req{3100_SwReqSpec_MW,2016}
 * \req{3100_SwReqSpec_MW,2022}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
static void IsEfulInputValid(const struct EFUL_input_S* in_input, bool_T out_check_result_input[], const u8 in_no_of_inputs) 
{ 
    
    u16 input_index;

    if (out_check_result_input == NULL)
    {
        assert(FALSE);
    }
    else if (in_input == NULL)
    {
        assert(FALSE);
    }
    else if ((in_no_of_inputs == 0U) || (in_no_of_inputs > (u8)EFUL_TOTAL_INPUTS))
    {
        assert(FALSE);
    }
    else 
    {
        
        for(input_index = 0U;input_index < in_no_of_inputs;++input_index)
        {
            out_check_result_input[input_index] = TRUE;
        }
        
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/
        
        /* range_check attribute is not defined in <type> and will be set as false.*/    
    }

}

/**
 * \details
 *  Check the validity of worker output.
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,2030}
 * \req{3100_SwReqSpec_MW,2019}
 * \req{3100_SwReqSpec_MW,2020}
 * \req{3100_SwReqSpec_MW,2021}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
static void IsEfulOutputValid(const struct EFUL_output_S* in_output,bool_T out_check_result_output[], const u8 in_no_of_outputs) 
{ 
    
    u16 output_index;

    if (out_check_result_output == NULL)
    {
        assert(FALSE);
    }
    else if (in_output == NULL)
    {
        assert(FALSE);
    }
    else if ((in_no_of_outputs == 0U) || (in_no_of_outputs > (u8)EFUL_TOTAL_OUTPUTS))
    {
        assert(FALSE);
    }
    else 
    {
        
        for(output_index = 0U;output_index < in_no_of_outputs;++output_index)
        {
            out_check_result_output[output_index] = TRUE;
        }
        
        
        /* range_check attribute is not found in <type> and will be set as false.*/
        
        /* range_check attribute is not found in <type> and will be set as false.*/    
    }

}

/* PRQA S 1290 EOF */ 
/* suppress the error of converting a constant of essentially signed type 
 * to an unsigned integer type, in the following MMGR_getBufferForRead call, no_of_buffers passed argument. 
 * As the assigned values to the required no_of_buffers should already be greater than zero 
 */ 
/**
 * \details
 *  This function is responsible for the run of the worker 
 *  It prepares the memory buffers in order to run the update function of the worker
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,2206}
 * \req{3100_SwReqSpec_MW,2027}
 * \req{3100_SwReqSpec_MW,2028}
 * \req{3100_SwReqSpec_MW,1918}
 * \req{3100_SwReqSpec_MW,1919}
 * \req{3100_SwReqSpec_MW,1920}
 * \req{3100_SwReqSpec_MW,2034}
 * \req{3100_SwReqSpec_MW,2035}
 * \req{3100_SwReqSpec_MW,2036}
 * \req{3100_SwReqSpec_MW,2037}
 * \req{3100_SwReqSpec_MW,2038}
 * \req{3100_SwReqSpec_MW,2039}
 * \req{3100_SwReqSpec_MW,1321}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
MWCR_return_type_T WCTL_EfulRun(enum XEVXH_execution_id_E in_execution_id) 
{ 
    static enum MWCR_thread_state_E thread_staus = MWCR_THREAD_IDLE;
    MWCR_return_type_T return_value = (MWCR_return_type_T)E_OK; 
    MWCR_return_type_T mem_status   = (MWCR_return_type_T)E_OK; 

    struct EFUL_input_S input; 
    struct EFUL_output_S output; 

    bool_T EFUL_input_check_results[EFUL_TOTAL_INPUTS]; 
    bool_T EFUL_output_check_results[EFUL_TOTAL_OUTPUTS]; 

    /* Timestamp object */ 
    struct MWCR_timestamp_S timestamp_data; 

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_adj_lane_obj_info;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_aeb_ess_input;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_aes_ess_free_path;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_collision_target_info;
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_common_lat_act_data;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_ess_activation_data;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_ess_planning_state;
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_hands_off_info;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_hmi_input;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_host_state_gen;
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_oncoming_vehicle_info;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_road_model;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_veh_input_signals;
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void * write_data_emer_func_plan_input = NULL; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void * write_data_emergency_function_status = NULL; 
#endif

    if(in_execution_id < EVXH_NUM_EVENTS)
    {
        if(thread_staus == MWCR_THREAD_IDLE)
        {
            thread_staus = MWCR_THREAD_RUNNING;
#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            (void)memset(&read_data_adj_lane_obj_info,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_aeb_ess_input,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_aes_ess_free_path,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_collision_target_info,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            (void)memset(&read_data_common_lat_act_data,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_ess_activation_data,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_ess_planning_state,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            (void)memset(&read_data_hands_off_info,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_hmi_input,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_host_state_gen,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            (void)memset(&read_data_oncoming_vehicle_info,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_road_model,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_veh_input_signals,0, sizeof(struct MMGR_mempool_data_info_S));
#endif

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ADJ_LANE_OBJ_INFO, &read_data_adj_lane_obj_info, ADJ_LANE_OBJ_INFO_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_AEB_ESS_INPUT, &read_data_aeb_ess_input, AEB_ESS_INPUT_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_AES_ESS_FREE_PATH, &read_data_aes_ess_free_path, AES_ESS_FREE_PATH_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_COLLISION_TARGET_INFO, &read_data_collision_target_info, COLLISION_TARGET_INFO_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_COMMON_LAT_ACT_DATA, &read_data_common_lat_act_data, COMMON_LAT_ACT_DATA_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ESS_ACTIVATION_DATA, &read_data_ess_activation_data, ESS_ACTIVATION_DATA_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ESS_PLANNING_STATE, &read_data_ess_planning_state, ESS_PLANNING_STATE_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HANDS_OFF_INFO, &read_data_hands_off_info, HANDS_OFF_INFO_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HMI_INPUT, &read_data_hmi_input, HMI_INPUT_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HOST_STATE_GEN, &read_data_host_state_gen, HOST_STATE_GEN_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ONCOMING_VEHICLE_INFO, &read_data_oncoming_vehicle_info, ONCOMING_VEHICLE_INFO_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ROAD_MODEL, &read_data_road_model, ROAD_MODEL_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_VEH_INPUT_SIGNALS, &read_data_veh_input_signals, VEH_INPUT_SIGNALS_HISTORY_COUNT, MWCR_WR_HD_EFUL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_EMER_FUNC_PLAN_INPUT, &write_data_emer_func_plan_input, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_EMERGENCY_FUNCTION_STATUS, &write_data_emergency_function_status, MWCR_WR_HD_EFUL, in_execution_id); 
#endif

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            input.adj_lane_obj_info = (struct CASP_adj_lane_object_info_S *)read_data_adj_lane_obj_info.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.aeb_ess_input = (struct CASP_ext_aeb_ess_input_S *)read_data_aeb_ess_input.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.aes_ess_free_path = (struct CASP_aes_ess_free_path_S *)read_data_aes_ess_free_path.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.collision_target_info = (struct CASP_collision_target_S *)read_data_collision_target_info.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            input.common_lat_act_data = (struct CASP_common_lateral_act_data_S *)read_data_common_lat_act_data.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.ess_activation_data = (struct CASP_ess_activation_data_S *)read_data_ess_activation_data.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.ess_planning_state = (struct CASP_ess_planning_status_S *)read_data_ess_planning_state.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            input.hands_off_info = (struct CASP_hands_off_info_S *)read_data_hands_off_info.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.hmi_input = (struct CASP_driver_hmi_input_S *)read_data_hmi_input.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.host_state_gen = (struct CASP_host_state_base_S *)read_data_host_state_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            input.oncoming_vehicle_info = (struct CASP_oncoming_vehicles_info_S *)read_data_oncoming_vehicle_info.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.road_model = (struct CASP_road_model_S *)read_data_road_model.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.veh_input_signals = (struct CASP_veh_input_signals_S *)read_data_veh_input_signals.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            output.emer_func_plan_input = (struct CASP_emer_func_plan_input_S *)write_data_emer_func_plan_input; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            output.emergency_function_status = (struct CASP_emer_func_status_hmi_S *)write_data_emergency_function_status; 
#endif

            /* Get Timestamps before and after update per worker */ 
            XMWCR_GetTime(&timestamp_data); 

            eful_info.basic_info.execution_id = in_execution_id; 
            eful_info.basic_info.start_time = timestamp_data; 

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            if (input.adj_lane_obj_info != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ADJ_LANE_OBJ_INFO_ID].timestamp_us = input.adj_lane_obj_info->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ADJ_LANE_OBJ_INFO_ID].message_id = (u32)MWCR_MSGID_ADJ_LANE_OBJ_INFO;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ADJ_LANE_OBJ_INFO_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ADJ_LANE_OBJ_INFO_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.aeb_ess_input != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AEB_ESS_INPUT_ID].timestamp_us = input.aeb_ess_input->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_AEB_ESS_INPUT;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AEB_ESS_INPUT_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.aes_ess_free_path != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AES_ESS_FREE_PATH_ID].timestamp_us = input.aes_ess_free_path->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AES_ESS_FREE_PATH_ID].message_id = (u32)MWCR_MSGID_AES_ESS_FREE_PATH;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AES_ESS_FREE_PATH_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_AES_ESS_FREE_PATH_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.collision_target_info != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COLLISION_TARGET_INFO_ID].timestamp_us = input.collision_target_info->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COLLISION_TARGET_INFO_ID].message_id = (u32)MWCR_MSGID_COLLISION_TARGET_INFO;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COLLISION_TARGET_INFO_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COLLISION_TARGET_INFO_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (input.common_lat_act_data != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COMMON_LAT_ACT_DATA_ID].timestamp_us = input.common_lat_act_data->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COMMON_LAT_ACT_DATA_ID].message_id = (u32)MWCR_MSGID_COMMON_LAT_ACT_DATA;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COMMON_LAT_ACT_DATA_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_COMMON_LAT_ACT_DATA_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.ess_activation_data != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_ACTIVATION_DATA_ID].timestamp_us = input.ess_activation_data->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_ACTIVATION_DATA_ID].message_id = (u32)MWCR_MSGID_ESS_ACTIVATION_DATA;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_ACTIVATION_DATA_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_ACTIVATION_DATA_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.ess_planning_state != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_PLANNING_STATE_ID].timestamp_us = input.ess_planning_state->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_PLANNING_STATE_ID].message_id = (u32)MWCR_MSGID_ESS_PLANNING_STATE;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_PLANNING_STATE_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ESS_PLANNING_STATE_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            if (input.hands_off_info != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HANDS_OFF_INFO_ID].timestamp_us = input.hands_off_info->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HANDS_OFF_INFO_ID].message_id = (u32)MWCR_MSGID_HANDS_OFF_INFO;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HANDS_OFF_INFO_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HANDS_OFF_INFO_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.hmi_input != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HMI_INPUT_ID].timestamp_us = input.hmi_input->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HMI_INPUT_ID].message_id = (u32)MWCR_MSGID_HMI_INPUT;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HMI_INPUT_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HMI_INPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.host_state_gen != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HOST_STATE_GEN_ID].timestamp_us = input.host_state_gen->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_HOST_STATE_GEN;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HOST_STATE_GEN_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            if (input.oncoming_vehicle_info != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ONCOMING_VEHICLE_INFO_ID].timestamp_us = input.oncoming_vehicle_info->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ONCOMING_VEHICLE_INFO_ID].message_id = (u32)MWCR_MSGID_ONCOMING_VEHICLE_INFO;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ONCOMING_VEHICLE_INFO_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ONCOMING_VEHICLE_INFO_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.road_model != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ROAD_MODEL_ID].timestamp_us = input.road_model->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_ROAD_MODEL;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ROAD_MODEL_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.veh_input_signals != NULL)
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_VEH_INPUT_SIGNALS_ID].timestamp_us = input.veh_input_signals->timestamp_us;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_VEH_INPUT_SIGNALS_ID].message_id = (u32)MWCR_MSGID_VEH_INPUT_SIGNALS;
            }
            else
            {
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_VEH_INPUT_SIGNALS_ID].timestamp_us = LOGIC_ZERO;
                eful_info.msgs_timestamps.inputs[EFUL_INPUT_VEH_INPUT_SIGNALS_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif

            IsEfulInputValid(&input,EFUL_input_check_results, (u8)EFUL_TOTAL_INPUTS);

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_ADJ_LANE_OBJ_INFO_ID])
            {
                input.adj_lane_obj_info = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ADJ_LANE_OBJ_INFO,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_AEB_ESS_INPUT_ID])
            {
                input.aeb_ess_input = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_AEB_ESS_INPUT,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_AES_ESS_FREE_PATH_ID])
            {
                input.aes_ess_free_path = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_AES_ESS_FREE_PATH,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_COLLISION_TARGET_INFO_ID])
            {
                input.collision_target_info = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_COLLISION_TARGET_INFO,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_COMMON_LAT_ACT_DATA_ID])
            {
                input.common_lat_act_data = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_COMMON_LAT_ACT_DATA,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_ESS_ACTIVATION_DATA_ID])
            {
                input.ess_activation_data = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ESS_ACTIVATION_DATA,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_ESS_PLANNING_STATE_ID])
            {
                input.ess_planning_state = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ESS_PLANNING_STATE,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_HANDS_OFF_INFO_ID])
            {
                input.hands_off_info = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HANDS_OFF_INFO,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_HMI_INPUT_ID])
            {
                input.hmi_input = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HMI_INPUT,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_HOST_STATE_GEN_ID])
            {
                input.host_state_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HOST_STATE_GEN,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_ONCOMING_VEHICLE_INFO_ID])
            {
                input.oncoming_vehicle_info = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ONCOMING_VEHICLE_INFO,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_ROAD_MODEL_ID])
            {
                input.road_model = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ROAD_MODEL,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == EFUL_input_check_results[EFUL_INPUT_VEH_INPUT_SIGNALS_ID])
            {
                input.veh_input_signals = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_VEH_INPUT_SIGNALS,MWCR_WR_HD_EFUL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif

            EFUL_Update(input,output); 

#ifdef INTERFACES_INTEGRATION_TEST 
    print_casp_elements(&input, &output, MWCR_CSID_EFUL); 
#endif

            thread_staus = MWCR_THREAD_IDLE;

            IsEfulOutputValid(&output, EFUL_output_check_results, (u8)EFUL_TOTAL_OUTPUTS);


            XMWCR_GetTime(&timestamp_data); 

            eful_info.basic_info.stop_time = timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (output.emer_func_plan_input != NULL)
            {
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMER_FUNC_PLAN_INPUT_ID].timestamp_us = output.emer_func_plan_input->timestamp_us;
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMER_FUNC_PLAN_INPUT_ID].message_id = (u8)MWCR_MSGID_EMER_FUNC_PLAN_INPUT;
            }
            else
            {
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMER_FUNC_PLAN_INPUT_ID].timestamp_us = 0;
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMER_FUNC_PLAN_INPUT_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (output.emergency_function_status != NULL)
            {
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMERGENCY_FUNCTION_STATUS_ID].timestamp_us = output.emergency_function_status->timestamp_us;
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMERGENCY_FUNCTION_STATUS_ID].message_id = (u8)MWCR_MSGID_EMERGENCY_FUNCTION_STATUS;
            }
            else
            {
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMERGENCY_FUNCTION_STATUS_ID].timestamp_us = 0;
                eful_info.msgs_timestamps.outputs[EFUL_OUTPUT_EMERGENCY_FUNCTION_STATUS_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif

            XMWCR_OnEventNotification(MWCR_EVENTID_WORKER_EXECUITION_DONE, (u32)MWCR_WRID_EFUL); 

#if (F_AD_EXT_ALCD == F_DAS_ON) || (F_AD_INT_ALCD == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ADJ_LANE_OBJ_INFO,&read_data_adj_lane_obj_info, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_AEB_ESS_INPUT,&read_data_aeb_ess_input, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_AES_ESS_FREE_PATH,&read_data_aes_ess_free_path, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_COLLISION_TARGET_INFO,&read_data_collision_target_info, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_COMMON_LAT_ACT_DATA,&read_data_common_lat_act_data, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ESS_ACTIVATION_DATA,&read_data_ess_activation_data, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ESS_PLANNING_STATE,&read_data_ess_planning_state, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_HOD_FUNCTION == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HANDS_OFF_INFO,&read_data_hands_off_info, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HMI_INPUT,&read_data_hmi_input, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HOST_STATE_GEN,&read_data_host_state_gen, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_ONCD_INFO == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ONCOMING_VEHICLE_INFO,&read_data_oncoming_vehicle_info, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ROAD_MODEL,&read_data_road_model, MWCR_WR_HD_EFUL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_VEH_INPUT_SIGNALS,&read_data_veh_input_signals, MWCR_WR_HD_EFUL, in_execution_id); 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(write_data_emer_func_plan_input != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_EMER_FUNC_PLAN_INPUT, MWCR_WR_HD_EFUL, in_execution_id); 
            } 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(write_data_emergency_function_status != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_EMERGENCY_FUNCTION_STATUS, MWCR_WR_HD_EFUL, in_execution_id); 
            } 
#endif

            if(mem_status != (MWCR_return_type_T)E_OK)
            {
                return_value = (MWCR_return_type_T)E_NOK;
            }

        }
        else
        {
            return_value = (MWCR_return_type_T)E_NOK;
        }

    }
    else
    {
        return_value = (MWCR_return_type_T)E_NOK;
    }
    return return_value; 
}  

/**
 * \details
 *  This function passes the struct containing start and end timestamps saved for the worker out
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,1923}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
void WCTL_EfulGetDebugInfo(struct WCTL_Eful_debug_info_S * out_p_data) 
{ 
    if(out_p_data != NULL)
    {
        *out_p_data = eful_info; 
    }
    else
    {
        assert(FALSE);
    }
} 

/**
 * \details
 *  This function set the Worker's State
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,1947}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
/**
 * \details
 *  This function sets the configuration of worker
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,1945}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
bool_T WCTL_EfulSetConfig(const struct EFUL_cfg_S * in_ptr_config)
{ 
    bool_T return_value = FALSE;

    if(in_ptr_config != NULL)
    {
        return_value = EFUL_SetConfig(in_ptr_config);
    }
    return return_value;
}

/**
 * \details
 *  This function gets the configuration of worker
 *
 * \requirements
 * \req{3100_SwReqSpec_MW,1945}
 *
 * \tests
 * \verifstrategy{SwUnitTest}
 *
 */
bool_T WCTL_EfulGetConfig(struct EFUL_cfg_S * out_ptr_config)
{ 
    bool_T return_value = TRUE;
    if(out_ptr_config != NULL)
    {
        EFUL_GetConfig(out_ptr_config);
    }
    else
    {
        return_value = FALSE;
    }
    return return_value;
}

#endif
/** @} */
