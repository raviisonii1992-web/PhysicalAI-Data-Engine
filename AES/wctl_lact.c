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
/** \file wctl_lact.c
 *
 * \brief Source file of the Work controller lact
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
#if (LACT_W_ENABLE == F_DAS_ON)

/******************************************************************************/ 
/*                      Include headers of the component                      */ 
/******************************************************************************/ 
#include "wctl_lact.h" 
 
/******************************************************************************/ 
/*                            Include other headers                           */ 
/******************************************************************************/ 
#include "lact.h" 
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
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * \brief  host_state_gen history count.
 */
#define HOST_STATE_GEN_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * \brief  lat_status history count.
 */
#define LAT_STATUS_HISTORY_COUNT 1U 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
/**
 * \brief  road_angle_estimation history count.
 */
#define ROAD_ANGLE_ESTIMATION_HISTORY_COUNT 1U 
#endif

/******************************************************************************/ 
/*           Definition of exported types (typedef, enum, struct, union)      */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*                       Definition of local variables                        */ 
/******************************************************************************/ 
/**
 * \brief lact debug info object per worker
 */
static struct WCTL_Lact_debug_info_S lact_info;
/******************************************************************************/ 
/*                       Declaration of local static functions                */ 
/******************************************************************************/ 
/**
 * check the validity of worker input
 */
static void IsLactInputValid(const struct LACT_input_S* in_input,bool_T out_check_result_input[],const u8 in_no_of_inputs); 
/**
 * check the validity of worker output
 */
static void IsLactOutputValid(const struct LACT_output_S* in_output,bool_T out_check_result_output[],const u8 in_no_of_outputs); 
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
void WCTL_LactInit(void) 
{ 
    u32 i;
    for(i = LOGIC_ZERO; i < (u32)LACT_TOTAL_INPUTS; ++i) 
    { 
        lact_info.msgs_timestamps.inputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        lact_info.msgs_timestamps.inputs[i].timestamp_us = 0;
    } 
    lact_info.msgs_timestamps.outputs[0].message_id = (u32)MWCR_MSGID_LAST_ID;
    lact_info.msgs_timestamps.outputs[0].timestamp_us = 0;
    lact_info.basic_info.m_worker_id = (u32)MWCR_WRID_LACT;
    LACT_Init(); 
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
static void IsLactInputValid(const struct LACT_input_S* in_input, bool_T out_check_result_input[], const u8 in_no_of_inputs) 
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
    else if ((in_no_of_inputs == 0U) || (in_no_of_inputs > (u8)LACT_TOTAL_INPUTS))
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
static void IsLactOutputValid(const struct LACT_output_S* in_output,bool_T out_check_result_output[], const u8 in_no_of_outputs) 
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
    else if ((in_no_of_outputs == 0U) || (in_no_of_outputs > (u8)LACT_TOTAL_OUTPUTS))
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
MWCR_return_type_T WCTL_LactRun(enum XEVXH_execution_id_E in_execution_id) 
{ 
    static enum MWCR_thread_state_E thread_staus = MWCR_THREAD_IDLE;
    MWCR_return_type_T return_value = (MWCR_return_type_T)E_OK; 
    MWCR_return_type_T mem_status   = (MWCR_return_type_T)E_OK; 

    struct LACT_input_S input; 
    struct LACT_output_S output; 

    bool_T LACT_input_check_results[LACT_TOTAL_INPUTS]; 
    bool_T LACT_output_check_results[LACT_TOTAL_OUTPUTS]; 

    /* Timestamp object */ 
    struct MWCR_timestamp_S timestamp_data; 

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_host_state_gen;
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_lat_status;
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_road_angle_estimation;
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
    void * write_data_lat_control = NULL; 
#endif

    if(in_execution_id < EVXH_NUM_EVENTS)
    {
        if(thread_staus == MWCR_THREAD_IDLE)
        {
            thread_staus = MWCR_THREAD_RUNNING;
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            (void)memset(&read_data_host_state_gen,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            (void)memset(&read_data_lat_status,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            (void)memset(&read_data_road_angle_estimation,0, sizeof(struct MMGR_mempool_data_info_S));
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HOST_STATE_GEN, &read_data_host_state_gen, HOST_STATE_GEN_HISTORY_COUNT, MWCR_WR_HD_LACT, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_LAT_STATUS, &read_data_lat_status, LAT_STATUS_HISTORY_COUNT, MWCR_WR_HD_LACT, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ROAD_ANGLE_ESTIMATION, &read_data_road_angle_estimation, ROAD_ANGLE_ESTIMATION_HISTORY_COUNT, MWCR_WR_HD_LACT, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_LAT_CONTROL, &write_data_lat_control, MWCR_WR_HD_LACT, in_execution_id); 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            input.host_state_gen = (struct CASP_host_state_base_S *)read_data_host_state_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            input.lat_status = (struct CASP_lat_status_S *)read_data_lat_status.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            input.road_angle_estimation = (struct CASP_road_angle_estimation_S *)read_data_road_angle_estimation.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            output.lat_control = (struct CASP_lat_control_S *)write_data_lat_control; 
#endif

            /* Get Timestamps before and after update per worker */ 
            XMWCR_GetTime(&timestamp_data); 

            lact_info.basic_info.execution_id = in_execution_id; 
            lact_info.basic_info.start_time = timestamp_data; 

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (input.host_state_gen != NULL)
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_HOST_STATE_GEN_ID].timestamp_us = input.host_state_gen->timestamp_us;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_HOST_STATE_GEN;
            }
            else
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_HOST_STATE_GEN_ID].timestamp_us = LOGIC_ZERO;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (input.lat_status != NULL)
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_LAT_STATUS_ID].timestamp_us = input.lat_status->timestamp_us;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_LAT_STATUS_ID].message_id = (u32)MWCR_MSGID_LAT_STATUS;
            }
            else
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_LAT_STATUS_ID].timestamp_us = LOGIC_ZERO;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_LAT_STATUS_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (input.road_angle_estimation != NULL)
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_ROAD_ANGLE_ESTIMATION_ID].timestamp_us = input.road_angle_estimation->timestamp_us;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_ROAD_ANGLE_ESTIMATION_ID].message_id = (u32)MWCR_MSGID_ROAD_ANGLE_ESTIMATION;
            }
            else
            {
                lact_info.msgs_timestamps.inputs[LACT_INPUT_ROAD_ANGLE_ESTIMATION_ID].timestamp_us = LOGIC_ZERO;
                lact_info.msgs_timestamps.inputs[LACT_INPUT_ROAD_ANGLE_ESTIMATION_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif

            IsLactInputValid(&input,LACT_input_check_results, (u8)LACT_TOTAL_INPUTS);

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(FALSE == LACT_input_check_results[LACT_INPUT_HOST_STATE_GEN_ID])
            {
                input.host_state_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HOST_STATE_GEN,MWCR_WR_HD_LACT,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(FALSE == LACT_input_check_results[LACT_INPUT_LAT_STATUS_ID])
            {
                input.lat_status = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_LAT_STATUS,MWCR_WR_HD_LACT,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(FALSE == LACT_input_check_results[LACT_INPUT_ROAD_ANGLE_ESTIMATION_ID])
            {
                input.road_angle_estimation = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ROAD_ANGLE_ESTIMATION,MWCR_WR_HD_LACT,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif

            LACT_Update(input,output); 

#ifdef INTERFACES_INTEGRATION_TEST 
    print_casp_elements(&input, &output, MWCR_CSID_LACT); 
#endif

            thread_staus = MWCR_THREAD_IDLE;

            IsLactOutputValid(&output, LACT_output_check_results, (u8)LACT_TOTAL_OUTPUTS);


            XMWCR_GetTime(&timestamp_data); 

            lact_info.basic_info.stop_time = timestamp_data; 

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if (output.lat_control != NULL)
            {
                lact_info.msgs_timestamps.outputs[LACT_OUTPUT_LAT_CONTROL_ID].timestamp_us = output.lat_control->timestamp_us;
                lact_info.msgs_timestamps.outputs[LACT_OUTPUT_LAT_CONTROL_ID].message_id = (u8)MWCR_MSGID_LAT_CONTROL;
            }
            else
            {
                lact_info.msgs_timestamps.outputs[LACT_OUTPUT_LAT_CONTROL_ID].timestamp_us = 0;
                lact_info.msgs_timestamps.outputs[LACT_OUTPUT_LAT_CONTROL_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif

            XMWCR_OnEventNotification(MWCR_EVENTID_WORKER_EXECUITION_DONE, (u32)MWCR_WRID_LACT); 

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HOST_STATE_GEN,&read_data_host_state_gen, MWCR_WR_HD_LACT, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_LAT_STATUS,&read_data_lat_status, MWCR_WR_HD_LACT, in_execution_id); 
#endif
#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ROAD_ANGLE_ESTIMATION,&read_data_road_angle_estimation, MWCR_WR_HD_LACT, in_execution_id); 
#endif

#if (F_AD_LATERAL_CONTROL == F_DAS_ON)
            if(write_data_lat_control != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_LAT_CONTROL, MWCR_WR_HD_LACT, in_execution_id); 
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
void WCTL_LactGetDebugInfo(struct WCTL_Lact_debug_info_S * out_p_data) 
{ 
    if(out_p_data != NULL)
    {
        *out_p_data = lact_info; 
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
bool_T WCTL_LactSetConfig(const struct LACT_cfg_S * in_ptr_config)
{ 
    bool_T return_value = FALSE;

    if(in_ptr_config != NULL)
    {
        return_value = LACT_SetConfig(in_ptr_config);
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
bool_T WCTL_LactGetConfig(struct LACT_cfg_S * out_ptr_config)
{ 
    bool_T return_value = TRUE;
    if(out_ptr_config != NULL)
    {
        LACT_GetConfig(out_ptr_config);
    }
    else
    {
        return_value = FALSE;
    }
    return return_value;
}

#endif
/** @} */
