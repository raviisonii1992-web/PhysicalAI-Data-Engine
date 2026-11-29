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
/** \file wctl_oben.c
 *
 * \brief Source file of the Work controller oben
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
#if (OBEN_W_ENABLE == F_DAS_ON)

/******************************************************************************/ 
/*                      Include headers of the component                      */ 
/******************************************************************************/ 
#include "wctl_oben.h" 
 
/******************************************************************************/ 
/*                            Include other headers                           */ 
/******************************************************************************/ 
#include "oben.h" 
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
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
/**
 * \brief  construction_area_objects history count.
 */
#define CONSTRUCTION_AREA_OBJECTS_HISTORY_COUNT 1U 
#endif
/**
 * \brief  dynamic_object_list history count.
 */
#define DYNAMIC_OBJECT_LIST_HISTORY_COUNT 1U 
/**
 * \brief  ego_lane_change history count.
 */
#define EGO_LANE_CHANGE_HISTORY_COUNT 1U 
/**
 * \brief  ego_path_gen history count.
 */
#define EGO_PATH_GEN_HISTORY_COUNT 1U 
/**
 * \brief  host_state_gen history count.
 */
#define HOST_STATE_GEN_HISTORY_COUNT 1U 
/**
 * \brief  me4_ext_object_info_list history count.
 */
#define ME4_EXT_OBJECT_INFO_LIST_HISTORY_COUNT 1U 
/**
 * \brief  road_model history count.
 */
#define ROAD_MODEL_HISTORY_COUNT 1U 

/******************************************************************************/ 
/*           Definition of exported types (typedef, enum, struct, union)      */ 
/******************************************************************************/ 
/******************************************************************************/ 
/*                       Definition of local variables                        */ 
/******************************************************************************/ 
/**
 * \brief oben debug info object per worker
 */
static struct WCTL_Oben_debug_info_S oben_info;
/******************************************************************************/ 
/*                       Declaration of local static functions                */ 
/******************************************************************************/ 
/**
 * check the validity of worker input
 */
static void IsObenInputValid(const struct OBEN_input_S* in_input,bool_T out_check_result_input[],const u8 in_no_of_inputs); 
/**
 * check the validity of worker output
 */
static void IsObenOutputValid(const struct OBEN_output_S* in_output,bool_T out_check_result_output[],const u8 in_no_of_outputs); 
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
void WCTL_ObenInit(void) 
{ 
    u32 i;
    for(i = LOGIC_ZERO; i < (u32)OBEN_TOTAL_INPUTS; ++i) 
    { 
        oben_info.msgs_timestamps.inputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        oben_info.msgs_timestamps.inputs[i].timestamp_us = 0;
    } 
    for(i = LOGIC_ZERO; i < (u32)OBEN_TOTAL_OUTPUTS; ++i) 
    { 
        oben_info.msgs_timestamps.outputs[i].message_id = (u32)MWCR_MSGID_LAST_ID;
        oben_info.msgs_timestamps.outputs[i].timestamp_us = 0;
    } 
    oben_info.basic_info.m_worker_id = (u32)MWCR_WRID_OBEN;
    OBEN_Init(); 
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
static void IsObenInputValid(const struct OBEN_input_S* in_input, bool_T out_check_result_input[], const u8 in_no_of_inputs) 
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
    else if ((in_no_of_inputs == 0U) || (in_no_of_inputs > (u8)OBEN_TOTAL_INPUTS))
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
static void IsObenOutputValid(const struct OBEN_output_S* in_output,bool_T out_check_result_output[], const u8 in_no_of_outputs) 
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
    else if ((in_no_of_outputs == 0U) || (in_no_of_outputs > (u8)OBEN_TOTAL_OUTPUTS))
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
MWCR_return_type_T WCTL_ObenRun(enum XEVXH_execution_id_E in_execution_id) 
{ 
    static enum MWCR_thread_state_E thread_staus = MWCR_THREAD_IDLE;
    MWCR_return_type_T return_value = (MWCR_return_type_T)E_OK; 
    MWCR_return_type_T mem_status   = (MWCR_return_type_T)E_OK; 

    struct OBEN_input_S input; 
    struct OBEN_output_S output; 

    bool_T OBEN_input_check_results[OBEN_TOTAL_INPUTS]; 
    bool_T OBEN_output_check_results[OBEN_TOTAL_OUTPUTS]; 

    /* Timestamp object */ 
    struct MWCR_timestamp_S timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_aeb_ess_input;
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    struct MMGR_mempool_data_info_S read_data_construction_area_objects;
#endif
    struct MMGR_mempool_data_info_S read_data_dynamic_object_list;
    struct MMGR_mempool_data_info_S read_data_ego_lane_change;
    struct MMGR_mempool_data_info_S read_data_ego_path_gen;
    struct MMGR_mempool_data_info_S read_data_host_state_gen;
    struct MMGR_mempool_data_info_S read_data_me4_ext_object_info_list;
    struct MMGR_mempool_data_info_S read_data_road_model;

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
    void * write_data_ca_obj_enrichment_list = NULL; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
    void * write_data_collision_target_info = NULL; 
#endif
    void * write_data_dyn_obj_enrichment_list = NULL; 
    void * write_data_obj_detection_range = NULL; 

    if(in_execution_id < EVXH_NUM_EVENTS)
    {
        if(thread_staus == MWCR_THREAD_IDLE)
        {
            thread_staus = MWCR_THREAD_RUNNING;
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            (void)memset(&read_data_aeb_ess_input,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            (void)memset(&read_data_construction_area_objects,0, sizeof(struct MMGR_mempool_data_info_S));
#endif
            (void)memset(&read_data_dynamic_object_list,0, sizeof(struct MMGR_mempool_data_info_S));
            (void)memset(&read_data_ego_lane_change,0, sizeof(struct MMGR_mempool_data_info_S));
            (void)memset(&read_data_ego_path_gen,0, sizeof(struct MMGR_mempool_data_info_S));
            (void)memset(&read_data_host_state_gen,0, sizeof(struct MMGR_mempool_data_info_S));
            (void)memset(&read_data_me4_ext_object_info_list,0, sizeof(struct MMGR_mempool_data_info_S));
            (void)memset(&read_data_road_model,0, sizeof(struct MMGR_mempool_data_info_S));

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_AEB_ESS_INPUT, &read_data_aeb_ess_input, AEB_ESS_INPUT_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_CONSTRUCTION_AREA_OBJECTS, &read_data_construction_area_objects, CONSTRUCTION_AREA_OBJECTS_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
#endif
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_DYNAMIC_OBJECT_LIST, &read_data_dynamic_object_list, DYNAMIC_OBJECT_LIST_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EGO_LANE_CHANGE, &read_data_ego_lane_change, EGO_LANE_CHANGE_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_EGO_PATH_GEN, &read_data_ego_path_gen, EGO_PATH_GEN_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_HOST_STATE_GEN, &read_data_host_state_gen, HOST_STATE_GEN_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ME4_EXT_OBJECT_INFO_LIST, &read_data_me4_ext_object_info_list, ME4_EXT_OBJECT_INFO_LIST_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 
            mem_status |= MMGR_GetBufferForRead(MWCR_MSGID_ROAD_MODEL, &read_data_road_model, ROAD_MODEL_HISTORY_COUNT, MWCR_WR_HD_OBEN, MMGR_READ_FROM_NEWEST_TO_OLDEST, in_execution_id); 

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_CA_OBJ_ENRICHMENT_LIST, &write_data_ca_obj_enrichment_list, MWCR_WR_HD_OBEN, in_execution_id); 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_COLLISION_TARGET_INFO, &write_data_collision_target_info, MWCR_WR_HD_OBEN, in_execution_id); 
#endif
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_DYN_OBJ_ENRICHMENT_LIST, &write_data_dyn_obj_enrichment_list, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_GetBufferForWrite(MWCR_MSGID_OBJ_DETECTION_RANGE, &write_data_obj_detection_range, MWCR_WR_HD_OBEN, in_execution_id); 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            input.aeb_ess_input = (struct CASP_ext_aeb_ess_input_S *)read_data_aeb_ess_input.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            input.construction_area_objects = (struct CASP_fcam_cnstr_area_S *)read_data_construction_area_objects.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
#endif
            input.dynamic_object_list = (struct CASP_gen_dynamic_object_list_S *)read_data_dynamic_object_list.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
            input.ego_lane_change = (struct CASP_ego_lane_change_S *)read_data_ego_lane_change.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
            input.ego_path_gen = (struct CASP_ego_path_gen_S *)read_data_ego_path_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
            input.host_state_gen = (struct CASP_host_state_base_S *)read_data_host_state_gen.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
            input.me4_ext_object_info_list = (struct CASP_me4_ext_object_info_list_S *)read_data_me4_ext_object_info_list.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 
            input.road_model = (struct CASP_road_model_S *)read_data_road_model.p_sorted_valid_buffers_Addresses[LOGIC_ZERO]; 

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            output.ca_obj_enrichment_list = (struct CASP_ca_obj_enrichment_list_S *)write_data_ca_obj_enrichment_list; 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            output.collision_target_info = (struct CASP_collision_target_S *)write_data_collision_target_info; 
#endif
            output.dyn_obj_enrichment_list = (struct CASP_dyn_obj_enrichment_list_S *)write_data_dyn_obj_enrichment_list; 
            output.obj_detection_range = (struct CASP_object_detection_range_S *)write_data_obj_detection_range; 

            /* Get Timestamps before and after update per worker */ 
            XMWCR_GetTime(&timestamp_data); 

            oben_info.basic_info.execution_id = in_execution_id; 
            oben_info.basic_info.start_time = timestamp_data; 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (input.aeb_ess_input != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_AEB_ESS_INPUT_ID].timestamp_us = input.aeb_ess_input->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_AEB_ESS_INPUT;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_AEB_ESS_INPUT_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_AEB_ESS_INPUT_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            if (input.construction_area_objects != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_CONSTRUCTION_AREA_OBJECTS_ID].timestamp_us = input.construction_area_objects->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_CONSTRUCTION_AREA_OBJECTS_ID].message_id = (u32)MWCR_MSGID_CONSTRUCTION_AREA_OBJECTS;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_CONSTRUCTION_AREA_OBJECTS_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_CONSTRUCTION_AREA_OBJECTS_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }
#endif
            if (input.dynamic_object_list != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_DYNAMIC_OBJECT_LIST_ID].timestamp_us = input.dynamic_object_list->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_DYNAMIC_OBJECT_LIST_ID].message_id = (u32)MWCR_MSGID_DYNAMIC_OBJECT_LIST;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_DYNAMIC_OBJECT_LIST_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_DYNAMIC_OBJECT_LIST_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }

            if (input.ego_lane_change != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_LANE_CHANGE_ID].timestamp_us = input.ego_lane_change->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_LANE_CHANGE_ID].message_id = (u32)MWCR_MSGID_EGO_LANE_CHANGE;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_LANE_CHANGE_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_LANE_CHANGE_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }

            if (input.ego_path_gen != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_PATH_GEN_ID].timestamp_us = input.ego_path_gen->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_PATH_GEN_ID].message_id = (u32)MWCR_MSGID_EGO_PATH_GEN;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_PATH_GEN_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_EGO_PATH_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }

            if (input.host_state_gen != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_HOST_STATE_GEN_ID].timestamp_us = input.host_state_gen->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_HOST_STATE_GEN;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_HOST_STATE_GEN_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_HOST_STATE_GEN_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }

            if (input.me4_ext_object_info_list != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ME4_EXT_OBJECT_INFO_LIST_ID].timestamp_us = input.me4_ext_object_info_list->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ME4_EXT_OBJECT_INFO_LIST_ID].message_id = (u32)MWCR_MSGID_ME4_EXT_OBJECT_INFO_LIST;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ME4_EXT_OBJECT_INFO_LIST_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ME4_EXT_OBJECT_INFO_LIST_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }

            if (input.road_model != NULL)
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ROAD_MODEL_ID].timestamp_us = input.road_model->timestamp_us;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_ROAD_MODEL;
            }
            else
            {
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ROAD_MODEL_ID].timestamp_us = LOGIC_ZERO;
                oben_info.msgs_timestamps.inputs[OBEN_INPUT_ROAD_MODEL_ID].message_id = (u32)MWCR_MSGID_LAST_ID;
            }


            IsObenInputValid(&input,OBEN_input_check_results, (u8)OBEN_TOTAL_INPUTS);

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(FALSE == OBEN_input_check_results[OBEN_INPUT_AEB_ESS_INPUT_ID])
            {
                input.aeb_ess_input = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_AEB_ESS_INPUT,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            if(FALSE == OBEN_input_check_results[OBEN_INPUT_CONSTRUCTION_AREA_OBJECTS_ID])
            {
                input.construction_area_objects = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_CONSTRUCTION_AREA_OBJECTS,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }
#endif
            if(FALSE == OBEN_input_check_results[OBEN_INPUT_DYNAMIC_OBJECT_LIST_ID])
            {
                input.dynamic_object_list = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_DYNAMIC_OBJECT_LIST,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }

            if(FALSE == OBEN_input_check_results[OBEN_INPUT_EGO_LANE_CHANGE_ID])
            {
                input.ego_lane_change = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EGO_LANE_CHANGE,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }

            if(FALSE == OBEN_input_check_results[OBEN_INPUT_EGO_PATH_GEN_ID])
            {
                input.ego_path_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_EGO_PATH_GEN,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }

            if(FALSE == OBEN_input_check_results[OBEN_INPUT_HOST_STATE_GEN_ID])
            {
                input.host_state_gen = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_HOST_STATE_GEN,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }

            if(FALSE == OBEN_input_check_results[OBEN_INPUT_ME4_EXT_OBJECT_INFO_LIST_ID])
            {
                input.me4_ext_object_info_list = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ME4_EXT_OBJECT_INFO_LIST,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }

            if(FALSE == OBEN_input_check_results[OBEN_INPUT_ROAD_MODEL_ID])
            {
                input.road_model = NULL;

                ERRM_SetLastError(MWCR_MODID_WCTRLS,MWCR_MSGID_ROAD_MODEL,MWCR_WR_HD_OBEN,ERRM_ERRID_INPUT_RANGE_CHK_FAILED, in_execution_id);
            }


            OBEN_Update(input,output); 

#ifdef INTERFACES_INTEGRATION_TEST 
    print_casp_elements(&input, &output, MWCR_CSID_OBEN); 
#endif

            thread_staus = MWCR_THREAD_IDLE;

            IsObenOutputValid(&output, OBEN_output_check_results, (u8)OBEN_TOTAL_OUTPUTS);


            XMWCR_GetTime(&timestamp_data); 

            oben_info.basic_info.stop_time = timestamp_data; 

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            if (output.ca_obj_enrichment_list != NULL)
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_CA_OBJ_ENRICHMENT_LIST_ID].timestamp_us = output.ca_obj_enrichment_list->timestamp_us;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_CA_OBJ_ENRICHMENT_LIST_ID].message_id = (u8)MWCR_MSGID_CA_OBJ_ENRICHMENT_LIST;
            }
            else
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_CA_OBJ_ENRICHMENT_LIST_ID].timestamp_us = 0;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_CA_OBJ_ENRICHMENT_LIST_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if (output.collision_target_info != NULL)
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_COLLISION_TARGET_INFO_ID].timestamp_us = output.collision_target_info->timestamp_us;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_COLLISION_TARGET_INFO_ID].message_id = (u8)MWCR_MSGID_COLLISION_TARGET_INFO;
            }
            else
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_COLLISION_TARGET_INFO_ID].timestamp_us = 0;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_COLLISION_TARGET_INFO_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
#endif
            if (output.dyn_obj_enrichment_list != NULL)
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_DYN_OBJ_ENRICHMENT_LIST_ID].timestamp_us = output.dyn_obj_enrichment_list->timestamp_us;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_DYN_OBJ_ENRICHMENT_LIST_ID].message_id = (u8)MWCR_MSGID_DYN_OBJ_ENRICHMENT_LIST;
            }
            else
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_DYN_OBJ_ENRICHMENT_LIST_ID].timestamp_us = 0;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_DYN_OBJ_ENRICHMENT_LIST_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }
            if (output.obj_detection_range != NULL)
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_OBJ_DETECTION_RANGE_ID].timestamp_us = output.obj_detection_range->timestamp_us;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_OBJ_DETECTION_RANGE_ID].message_id = (u8)MWCR_MSGID_OBJ_DETECTION_RANGE;
            }
            else
            {
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_OBJ_DETECTION_RANGE_ID].timestamp_us = 0;
                oben_info.msgs_timestamps.outputs[OBEN_OUTPUT_OBJ_DETECTION_RANGE_ID].message_id = (u8)MWCR_MSGID_LAST_ID;
            }

            XMWCR_OnEventNotification(MWCR_EVENTID_WORKER_EXECUITION_DONE, (u32)MWCR_WRID_OBEN); 

#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_AEB_ESS_INPUT,&read_data_aeb_ess_input, MWCR_WR_HD_OBEN, in_execution_id); 
#endif
#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_CONSTRUCTION_AREA_OBJECTS,&read_data_construction_area_objects, MWCR_WR_HD_OBEN, in_execution_id); 
#endif
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_DYNAMIC_OBJECT_LIST,&read_data_dynamic_object_list, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EGO_LANE_CHANGE,&read_data_ego_lane_change, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_EGO_PATH_GEN,&read_data_ego_path_gen, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_HOST_STATE_GEN,&read_data_host_state_gen, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ME4_EXT_OBJECT_INFO_LIST,&read_data_me4_ext_object_info_list, MWCR_WR_HD_OBEN, in_execution_id); 
            mem_status |= MMGR_ReleaseBufferFromRead(MWCR_MSGID_ROAD_MODEL,&read_data_road_model, MWCR_WR_HD_OBEN, in_execution_id); 

#if (F_AD_CONSTRUCTION_AREA == F_DAS_ON)
            if(write_data_ca_obj_enrichment_list != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_CA_OBJ_ENRICHMENT_LIST, MWCR_WR_HD_OBEN, in_execution_id); 
            } 
#endif
#if (F_AD_EMER_FUNCTIONS == F_DAS_ON)
            if(write_data_collision_target_info != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_COLLISION_TARGET_INFO, MWCR_WR_HD_OBEN, in_execution_id); 
            } 
#endif
            if(write_data_dyn_obj_enrichment_list != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_DYN_OBJ_ENRICHMENT_LIST, MWCR_WR_HD_OBEN, in_execution_id); 
            }
            if(write_data_obj_detection_range != NULL) 
            { 
               mem_status |= MMGR_ReleaseBufferFromWrite(MWCR_MSGID_OBJ_DETECTION_RANGE, MWCR_WR_HD_OBEN, in_execution_id); 
            }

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
void WCTL_ObenGetDebugInfo(struct WCTL_Oben_debug_info_S * out_p_data) 
{ 
    if(out_p_data != NULL)
    {
        *out_p_data = oben_info; 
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
bool_T WCTL_ObenSetConfig(const struct OBEN_cfg_S * in_ptr_config)
{ 
    bool_T return_value = FALSE;

    if(in_ptr_config != NULL)
    {
        return_value = OBEN_SetConfig(in_ptr_config);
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
bool_T WCTL_ObenGetConfig(struct OBEN_cfg_S * out_ptr_config)
{ 
    bool_T return_value = TRUE;
    if(out_ptr_config != NULL)
    {
        OBEN_GetConfig(out_ptr_config);
    }
    else
    {
        return_value = FALSE;
    }
    return return_value;
}

#endif
/** @} */
