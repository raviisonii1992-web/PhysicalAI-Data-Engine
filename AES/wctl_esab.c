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
/** \file wctl_esab.c
 *
 * \brief Source file of the Work controller esab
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
#if (ESAB_W_ENABLE == F_DAS_ON)

/******************************************************************************/ 
/*                      Include headers of the component                      */ 
/******************************************************************************/ 
#include "wctl_esab.h" 
 
/******************************************************************************/ 
/*                            Include other headers                           */ 
/******************************************************************************/ 
#include "esab.h" 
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
 * \brief  emergency_steering_profile history count.
 */
#define EMERGENCY_STEERING_PROFILE_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * \brief  host_state_gen history count.
 */
#define HOST_STATE_GEN_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * \brief  lat_planning_output history count.
 */
#define LAT_PLANNING_OUTPUT_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
/**
 * \brief  lateral_function_status history count.
 */
#define LATERAL_FUNCTION_STATUS_HISTORY_COUNT 1U 
#endif

/******************************************************************************/ 
/*           Definition of exported types (typedef, enum, struct, union)      */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*                       Definition of local variables                        */ 
/******************************************************************************/ 
/**
 * \brief esab debug info object per worker
 */
static struct WCTL_Esab_debug_info_S esab_info;
/******************************************************************************/ 
/*                       Declaration of local static functions                */ 
/******************************************************************************/ 
/**
 * check the validity of worker input
 */
static void IsEsabInputValid(const struct ESAB_input_S* in_input,bool_T out_check_result_input[],const u8 in_no_of_inputs); 
/**
 * check the validity of worker output
 */
static void IsEsabOutputValid(const struct ESAB_output_S* in_output,bool_T out_check_result_output[],const u8 in_no_of_outputs); 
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
void WCTL_EsabInit(void) 
{ 
    u32 i;
    for(i = LOGIC_ZERO; i < (u32)ESAB_TOTAL_INPUTS; ++i) 
    { 
        esab_info.msgs_timestamps.inputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        esab_info.msgs_timestamps.inputs[i].timestamp_us = 0;
    } 
    esab_info.msgs_timestamps.outputs[0].message_id = (u32)MWCR_MSGID_LAST_ID;
    esab_info.msgs_timestamps.outputs[0].timestamp_us = 0;
    esab_info.basic_info.m_worker_id = (u32)MWCR_WRID_ESAB;
    ESAB_Init(); 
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
static void IsEsabInputValid(const struct ESAB_input_S* in_input, bool_T out_check_result_input[], const u8 in_no_of_inputs) 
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
    else if ((in_no_of_inputs == 0U) || (in_no_of_inputs > (u8)ESAB_TOTAL_INPUTS))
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
static void IsEsabOutputValid(const struct ESAB_output_S* in_output,bool_T out_check_result_output[], const u8 in_no_of_outputs) 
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
    else if ((in_no_of_outputs == 0U) || (in_no_of_outputs > (u8)ESAB_TOTAL_OUTPUTS))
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
MWCR_return_type_T WCTL_EsabRun(enum XEVXH_execution_id_E in_execution_id) 
{ 
    static enum MWCR_thread_state_E thread_staus = MWCR_THREAD_IDLE;
    MWCR_return_type_T return_value = (MWCR_return_type_T)E_OK; 
    MWCR_return_type_T mem_status   = (MWCR_return_type_T)E_OK; 

    struct ESAB_input_S input; 
    struct ESAB_output_S output; 

    bool_T ESAB_input_check_results[ESAB_TOTAL_INPUTS]; 
    bool_T ESAB_output_check_results[ESAB_TOTAL_OUTPUTS]; 

    /* Timestamp object */ 
    struct MWCR_timestamp_S timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_emergency_steering_profile;
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_host_state_gen;
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_lat_planning_output;
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_lateral_function_status;
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    void * write_data_lat_status = NULL; 
#endif

    if(in_execution_id < EVXH_NUM_EVENTS)
    {
        if(thread_staus == MWCR_THREAD_IDLE)
        {
            thread_staus = MWCR_THREAD_RUNNING;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_emergency_steering_profile,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            (void)memset(&read_data_host_state_gen,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_lat_planning_output,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_lateral_function_status,0, sizeof(struct MMGR_mempool_data_info_S));
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EMERGENCY_STEERING_PROFILE, &read_data_emergency_steering_profile, EMERGENCY_STEERING_PROFILE_HISTORY_COUNT, MWCR_WR_HD_ESAB, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HOST_STATE_GEN, &read_data_host_state_gen, HOST_STATE_GEN_HISTORY_COUNT, MWCR_WR_HD_ESAB, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_LAT_PLANNING_OUTPUT, &read_data_lat_planning_output, LAT_PLANNING_OUTPUT_HISTORY_COUNT, MWCR_WR_HD_ESAB, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_LATERAL_FUNCTION_STATUS, &read_data_lateral_function_status, LATERAL_FUNCTION_STATUS_HISTORY_COUNT, MWCR_WR_HD_ESAB, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_LAT_STATUS, &write_data_lat_status, MWCR_WR_HD_ESAB, in_execution_id); 
#endif

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.emergency_steering_profile = (struct CASP_emergency_steering_profile_S *)read_data_emergency_steering_profile.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            input.host_state_gen = (struct CASP_host_state_base_S *)read_data_host_state_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            input.lat_planning_output = (struct CASP_lateral_planning_S *)read_data_lat_planning_output.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            input.lateral_function_status = (struct CASP_lat_func_S *)read_data_lateral_function_status.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            output.lat_status = (struct CASP_lat_status_S *)write_data_lat_status; 
#endif

            /* Get Timestamps before and after update per worker */ 
            XMWCR_GetTime(&timestamp_data); 

            esab_info.basic_info.execution_id = in_execution_id; 
            esab_info.basic_info.start_time = timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.emergency_steering_profile != NULL)
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_EMERGENCY_STEERING_PROFILE_ID].timestamp_us = input.emergency_steering_profile->timestamp_us;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_EMERGENCY_STEERING_PROFILE_ID].message_id = (u32)MWCR_MSGID_EMERGENCY_STEERING_PROFILE;
            }
            else
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_EMERGENCY_STEERING_PROFILE_ID].timestamp_us = LOGIC_ZERO;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_EMERGENCY_STEERING_PROFILE_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (input.host_state_gen != NULL)
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_HOST_STATE_GEN_ID].timestamp_us = input.host_state_gen->timestamp_us;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_HOST_STATE_GEN;
            }
            else
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_HOST_STATE_GEN_ID].timestamp_us = LOGIC_ZERO;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            if (input.lat_planning_output != NULL)
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LAT_PLANNING_OUTPUT_ID].timestamp_us = input.lat_planning_output->timestamp_us;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LAT_PLANNING_OUTPUT_ID].message_id = (u32)MWCR_MSGID_LAT_PLANNING_OUTPUT;
            }
            else
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LAT_PLANNING_OUTPUT_ID].timestamp_us = LOGIC_ZERO;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LAT_PLANNING_OUTPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            if (input.lateral_function_status != NULL)
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LATERAL_FUNCTION_STATUS_ID].timestamp_us = input.lateral_function_status->timestamp_us;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LATERAL_FUNCTION_STATUS_ID].message_id = (u32)MWCR_MSGID_LATERAL_FUNCTION_STATUS;
            }
            else
            {
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LATERAL_FUNCTION_STATUS_ID].timestamp_us = LOGIC_ZERO;
                esab_info.msgs_timestamps.inputs[ESAB_INPUT_LATERAL_FUNCTION_STATUS_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif

            IsEsabInputValid(&input,ESAB_input_check_results, (u8)ESAB_TOTAL_INPUTS);

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESAB_input_check_results[ESAB_INPUT_EMERGENCY_STEERING_PROFILE_ID])
            {
                input.emergency_steering_profile = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EMERGENCY_STEERING_PROFILE,MWCR_WR_HD_ESAB,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(FALSE == ESAB_input_check_results[ESAB_INPUT_HOST_STATE_GEN_ID])
            {
                input.host_state_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HOST_STATE_GEN,MWCR_WR_HD_ESAB,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESAB_input_check_results[ESAB_INPUT_LAT_PLANNING_OUTPUT_ID])
            {
                input.lat_planning_output = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_LAT_PLANNING_OUTPUT,MWCR_WR_HD_ESAB,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            if(FALSE == ESAB_input_check_results[ESAB_INPUT_LATERAL_FUNCTION_STATUS_ID])
            {
                input.lateral_function_status = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_LATERAL_FUNCTION_STATUS,MWCR_WR_HD_ESAB,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif

            ESAB_Update(input,output); 

#ifdef INTERFACES_INTEGRATION_TEST 
    print_casp_elements(&input, &output, MWCR_CSID_ESAB); 
#endif

            thread_staus = MWCR_THREAD_IDLE;

            IsEsabOutputValid(&output, ESAB_output_check_results, (u8)ESAB_TOTAL_OUTPUTS);


            XMWCR_GetTime(&timestamp_data); 

            esab_info.basic_info.stop_time = timestamp_data; 

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (output.lat_status != NULL)
            {
                esab_info.msgs_timestamps.outputs[ESAB_OUTPUT_LAT_STATUS_ID].timestamp_us = output.lat_status->timestamp_us;
                esab_info.msgs_timestamps.outputs[ESAB_OUTPUT_LAT_STATUS_ID].message_id = (u8)MWCR_MSGID_LAT_STATUS;
            }
            else
            {
                esab_info.msgs_timestamps.outputs[ESAB_OUTPUT_LAT_STATUS_ID].timestamp_us = 0;
                esab_info.msgs_timestamps.outputs[ESAB_OUTPUT_LAT_STATUS_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif

            XMWCR_OnEventNotification(MWCR_EVENTID_WORKER_EXECUITION_DONE, (u32)MWCR_WRID_ESAB); 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EMERGENCY_STEERING_PROFILE,&read_data_emergency_steering_profile, MWCR_WR_HD_ESAB, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HOST_STATE_GEN,&read_data_host_state_gen, MWCR_WR_HD_ESAB, in_execution_id); 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_LAT_PLANNING_OUTPUT,&read_data_lat_planning_output, MWCR_WR_HD_ESAB, in_execution_id); 
#endif
#if (F_AD_LATERAL_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_LATERAL_FUNCTION_STATUS,&read_data_lateral_function_status, MWCR_WR_HD_ESAB, in_execution_id); 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(write_data_lat_status != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_LAT_STATUS, MWCR_WR_HD_ESAB, in_execution_id); 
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
void WCTL_EsabGetDebugInfo(struct WCTL_Esab_debug_info_S * out_p_data) 
{ 
    if(out_p_data != NULL)
    {
        *out_p_data = esab_info; 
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
bool_T WCTL_EsabSetConfig(const struct ESAB_cfg_S * in_ptr_config)
{ 
    bool_T return_value = FALSE;

    if(in_ptr_config != NULL)
    {
        return_value = ESAB_SetConfig(in_ptr_config);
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
bool_T WCTL_EsabGetConfig(struct ESAB_cfg_S * out_ptr_config)
{ 
    bool_T return_value = TRUE;
    if(out_ptr_config != NULL)
    {
        ESAB_GetConfig(out_ptr_config);
    }
    else
    {
        return_value = FALSE;
    }
    return return_value;
}

#endif
/** @} */
