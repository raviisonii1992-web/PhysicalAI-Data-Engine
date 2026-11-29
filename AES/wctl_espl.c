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
/** \file wctl_espl.c
 *
 * \brief Source file of the Work controller espl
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
#if (ESPL_W_ENABLE == F_DAS_ON)

/******************************************************************************/ 
/*                      Include headers of the component                      */ 
/******************************************************************************/ 
#include "wctl_espl.h" 
 
/******************************************************************************/ 
/*                            Include other headers                           */ 
/******************************************************************************/ 
#include "espl.h" 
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
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  ego_path_gen history count.
 */
#define EGO_PATH_GEN_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  emer_func_plan_input history count.
 */
#define EMER_FUNC_PLAN_INPUT_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  emergency_function_status history count.
 */
#define EMERGENCY_FUNCTION_STATUS_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  host_state_gen history count.
 */
#define HOST_STATE_GEN_HISTORY_COUNT 1U 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
/**
 * \brief  road_model history count.
 */
#define ROAD_MODEL_HISTORY_COUNT 1U 
#endif

/******************************************************************************/ 
/*           Definition of exported types (typedef, enum, struct, union)      */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*                       Definition of local variables                        */ 
/******************************************************************************/ 
/**
 * \brief espl debug info object per worker
 */
static struct WCTL_Espl_debug_info_S espl_info;
/******************************************************************************/ 
/*                       Declaration of local static functions                */ 
/******************************************************************************/ 
/**
 * check the validity of worker input
 */
static void IsEsplInputValid(const struct ESPL_input_S* in_input,bool_T out_check_result_input[],const u8 in_no_of_inputs); 
/**
 * check the validity of worker output
 */
static void IsEsplOutputValid(const struct ESPL_output_S* in_output,bool_T out_check_result_output[],const u8 in_no_of_outputs); 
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
void WCTL_EsplInit(void) 
{ 
    u32 i;
    for(i = LOGIC_ZERO; i < (u32)ESPL_TOTAL_INPUTS; ++i) 
    { 
        espl_info.msgs_timestamps.inputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        espl_info.msgs_timestamps.inputs[i].timestamp_us = 0;
    } 
    for(i = LOGIC_ZERO; i < (u32)ESPL_TOTAL_OUTPUTS; ++i) 
    { 
        espl_info.msgs_timestamps.outputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        espl_info.msgs_timestamps.outputs[i].timestamp_us = 0;
    } 
    espl_info.basic_info.m_worker_id = (u32)MWCR_WRID_ESPL;
    ESPL_Init(); 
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
static void IsEsplInputValid(const struct ESPL_input_S* in_input, bool_T out_check_result_input[], const u8 in_no_of_inputs) 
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
    else if ((in_no_of_inputs == 0U) || (in_no_of_inputs > (u8)ESPL_TOTAL_INPUTS))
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
static void IsEsplOutputValid(const struct ESPL_output_S* in_output,bool_T out_check_result_output[], const u8 in_no_of_outputs) 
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
    else if ((in_no_of_outputs == 0U) || (in_no_of_outputs > (u8)ESPL_TOTAL_OUTPUTS))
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
MWCR_return_type_T WCTL_EsplRun(enum XEVXH_execution_id_E in_execution_id) 
{ 
    static enum MWCR_thread_state_E thread_staus = MWCR_THREAD_IDLE;
    MWCR_return_type_T return_value = (MWCR_return_type_T)E_OK; 
    MWCR_return_type_T mem_status   = (MWCR_return_type_T)E_OK; 

    struct ESPL_input_S input; 
    struct ESPL_output_S output; 

    bool_T ESPL_input_check_results[ESPL_TOTAL_INPUTS]; 
    bool_T ESPL_output_check_results[ESPL_TOTAL_OUTPUTS]; 

    /* Timestamp object */ 
    struct MWCR_timestamp_S timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_aeb_ess_input;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_aes_ess_free_path;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_collision_target_info;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_ego_path_gen;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_emer_func_plan_input;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_emergency_function_status;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_host_state_gen;
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_road_model;
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void * write_data_emergency_steering_profile = NULL; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void * write_data_ess_planning_state = NULL; 
#endif

    if(in_execution_id < EVXH_NUM_EVENTS)
    {
        if(thread_staus == MWCR_THREAD_IDLE)
        {
            thread_staus = MWCR_THREAD_RUNNING;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_aeb_ess_input,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_aes_ess_free_path,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_collision_target_info,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_ego_path_gen,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_emer_func_plan_input,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_emergency_function_status,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_host_state_gen,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_road_model,0, sizeof(struct MMGR_mempool_data_info_S));
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_AEB_ESS_INPUT, &read_data_aeb_ess_input, AEB_ESS_INPUT_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_AES_ESS_FREE_PATH, &read_data_aes_ess_free_path, AES_ESS_FREE_PATH_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_COLLISION_TARGET_INFO, &read_data_collision_target_info, COLLISION_TARGET_INFO_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EGO_PATH_GEN, &read_data_ego_path_gen, EGO_PATH_GEN_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EMER_FUNC_PLAN_INPUT, &read_data_emer_func_plan_input, EMER_FUNC_PLAN_INPUT_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EMERGENCY_FUNCTION_STATUS, &read_data_emergency_function_status, EMERGENCY_FUNCTION_STATUS_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HOST_STATE_GEN, &read_data_host_state_gen, HOST_STATE_GEN_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ROAD_MODEL, &read_data_road_model, ROAD_MODEL_HISTORY_COUNT, MWCR_WR_HD_ESPL, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_EMERGENCY_STEERING_PROFILE, &write_data_emergency_steering_profile, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_ESS_PLANNING_STATE, &write_data_ess_planning_state, MWCR_WR_HD_ESPL, in_execution_id); 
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
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.ego_path_gen = (struct CASP_ego_path_gen_S *)read_data_ego_path_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.emer_func_plan_input = (struct CASP_emer_func_plan_input_S *)read_data_emer_func_plan_input.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.emergency_function_status = (struct CASP_emer_func_status_hmi_S *)read_data_emergency_function_status.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.host_state_gen = (struct CASP_host_state_base_S *)read_data_host_state_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.road_model = (struct CASP_road_model_S *)read_data_road_model.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            output.emergency_steering_profile = (struct CASP_emergency_steering_profile_S *)write_data_emergency_steering_profile; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            output.ess_planning_state = (struct CASP_ess_planning_status_S *)write_data_ess_planning_state; 
#endif

            /* Get Timestamps before and after update per worker */ 
            XMWCR_GetTime(&timestamp_data); 

            espl_info.basic_info.execution_id = in_execution_id; 
            espl_info.basic_info.start_time = timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.aeb_ess_input != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AEB_ESS_INPUT_ID].timestamp_us = input.aeb_ess_input->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_AEB_ESS_INPUT;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AEB_ESS_INPUT_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.aes_ess_free_path != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AES_ESS_FREE_PATH_ID].timestamp_us = input.aes_ess_free_path->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AES_ESS_FREE_PATH_ID].message_id = (u32)MWCR_MSGID_AES_ESS_FREE_PATH;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AES_ESS_FREE_PATH_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_AES_ESS_FREE_PATH_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.collision_target_info != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_COLLISION_TARGET_INFO_ID].timestamp_us = input.collision_target_info->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_COLLISION_TARGET_INFO_ID].message_id = (u32)MWCR_MSGID_COLLISION_TARGET_INFO;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_COLLISION_TARGET_INFO_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_COLLISION_TARGET_INFO_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.ego_path_gen != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EGO_PATH_GEN_ID].timestamp_us = input.ego_path_gen->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EGO_PATH_GEN_ID].message_id = (u32)MWCR_MSGID_EGO_PATH_GEN;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EGO_PATH_GEN_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EGO_PATH_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.emer_func_plan_input != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMER_FUNC_PLAN_INPUT_ID].timestamp_us = input.emer_func_plan_input->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMER_FUNC_PLAN_INPUT_ID].message_id = (u32)MWCR_MSGID_EMER_FUNC_PLAN_INPUT;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMER_FUNC_PLAN_INPUT_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMER_FUNC_PLAN_INPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.emergency_function_status != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMERGENCY_FUNCTION_STATUS_ID].timestamp_us = input.emergency_function_status->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMERGENCY_FUNCTION_STATUS_ID].message_id = (u32)MWCR_MSGID_EMERGENCY_FUNCTION_STATUS;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMERGENCY_FUNCTION_STATUS_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_EMERGENCY_FUNCTION_STATUS_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.host_state_gen != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_HOST_STATE_GEN_ID].timestamp_us = input.host_state_gen->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_HOST_STATE_GEN;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_HOST_STATE_GEN_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.road_model != NULL)
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_ROAD_MODEL_ID].timestamp_us = input.road_model->timestamp_us;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_ROAD_MODEL;
            }
            else
            {
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_ROAD_MODEL_ID].timestamp_us = LOGIC_ZERO;
                espl_info.msgs_timestamps.inputs[ESPL_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif

            IsEsplInputValid(&input,ESPL_input_check_results, (u8)ESPL_TOTAL_INPUTS);

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_AEB_ESS_INPUT_ID])
            {
                input.aeb_ess_input = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_AEB_ESS_INPUT,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_AES_ESS_FREE_PATH_ID])
            {
                input.aes_ess_free_path = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_AES_ESS_FREE_PATH,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_COLLISION_TARGET_INFO_ID])
            {
                input.collision_target_info = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_COLLISION_TARGET_INFO,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_EGO_PATH_GEN_ID])
            {
                input.ego_path_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EGO_PATH_GEN,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_EMER_FUNC_PLAN_INPUT_ID])
            {
                input.emer_func_plan_input = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EMER_FUNC_PLAN_INPUT,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_EMERGENCY_FUNCTION_STATUS_ID])
            {
                input.emergency_function_status = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EMERGENCY_FUNCTION_STATUS,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_HOST_STATE_GEN_ID])
            {
                input.host_state_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HOST_STATE_GEN,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESPL_input_check_results[ESPL_INPUT_ROAD_MODEL_ID])
            {
                input.road_model = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ROAD_MODEL,MWCR_WR_HD_ESPL,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif

            ESPL_Update(input,output); 

#ifdef INTERFACES_INTEGRATION_TEST 
    print_casp_elements(&input, &output, MWCR_CSID_ESPL); 
#endif

            thread_staus = MWCR_THREAD_IDLE;

            IsEsplOutputValid(&output, ESPL_output_check_results, (u8)ESPL_TOTAL_OUTPUTS);


            XMWCR_GetTime(&timestamp_data); 

            espl_info.basic_info.stop_time = timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (output.emergency_steering_profile != NULL)
            {
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_EMERGENCY_STEERING_PROFILE_ID].timestamp_us = output.emergency_steering_profile->timestamp_us;
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_EMERGENCY_STEERING_PROFILE_ID].message_id = (u8)MWCR_MSGID_EMERGENCY_STEERING_PROFILE;
            }
            else
            {
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_EMERGENCY_STEERING_PROFILE_ID].timestamp_us = 0;
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_EMERGENCY_STEERING_PROFILE_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (output.ess_planning_state != NULL)
            {
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_ESS_PLANNING_STATE_ID].timestamp_us = output.ess_planning_state->timestamp_us;
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_ESS_PLANNING_STATE_ID].message_id = (u8)MWCR_MSGID_ESS_PLANNING_STATE;
            }
            else
            {
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_ESS_PLANNING_STATE_ID].timestamp_us = 0;
                espl_info.msgs_timestamps.outputs[ESPL_OUTPUT_ESS_PLANNING_STATE_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif

            XMWCR_OnEventNotification(MWCR_EVENTID_WORKER_EXECUITION_DONE, (u32)MWCR_WRID_ESPL); 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_AEB_ESS_INPUT,&read_data_aeb_ess_input, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_AES_ESS_FREE_PATH,&read_data_aes_ess_free_path, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_COLLISION_TARGET_INFO,&read_data_collision_target_info, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EGO_PATH_GEN,&read_data_ego_path_gen, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EMER_FUNC_PLAN_INPUT,&read_data_emer_func_plan_input, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EMERGENCY_FUNCTION_STATUS,&read_data_emergency_function_status, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HOST_STATE_GEN,&read_data_host_state_gen, MWCR_WR_HD_ESPL, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ROAD_MODEL,&read_data_road_model, MWCR_WR_HD_ESPL, in_execution_id); 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(write_data_emergency_steering_profile != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_EMERGENCY_STEERING_PROFILE, MWCR_WR_HD_ESPL, in_execution_id); 
            } 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(write_data_ess_planning_state != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_ESS_PLANNING_STATE, MWCR_WR_HD_ESPL, in_execution_id); 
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
void WCTL_EsplGetDebugInfo(struct WCTL_Espl_debug_info_S * out_p_data) 
{ 
    if(out_p_data != NULL)
    {
        *out_p_data = espl_info; 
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
bool_T WCTL_EsplSetConfig(const struct ESPL_cfg_S * in_ptr_config)
{ 
    bool_T return_value = FALSE;

    if(in_ptr_config != NULL)
    {
        return_value = ESPL_SetConfig(in_ptr_config);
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
bool_T WCTL_EsplGetConfig(struct ESPL_cfg_S * out_ptr_config)
{ 
    bool_T return_value = TRUE;
    if(out_ptr_config != NULL)
    {
        ESPL_GetConfig(out_ptr_config);
    }
    else
    {
        return_value = FALSE;
    }
    return return_value;
}

#endif
/** @} */
