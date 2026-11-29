/**
 * \file dapm_tsk.c
 *
 * \brief implements the DAS execution manager.
 *
 * The DAS execution manager can be configured generically to execute certain blocks of the DAS system.
 * It provides the flexibility to run three different DAS execution blocks:
 * \li Ultra-sonic driver layer,
 * \li Map / Function layer,
 * \li the VCTL control layer
 *
 * in a specific order. It also shall provide configuration possibilities to run all these parts on a
 * distributed environment.
 *
 * The Ultra-sonic driver layer and the Map / Function layer according to the architecture
 * form a synchronous execution path. This synchronicity execution is ensured by the DAS execution manager.
 *
 * Furthermore the VCTL block are considered to run asynchronously to the  ULS/Map/Func execution path.
 *
 * Because of the distributed environment and the asynchronous / synchronous execution flow the DAS execution manager
 * besides executing the jobs will invoke callbacks to receive / send the internal data among the different blocks.
 *
 * The rule of thumb here is:
 * If the execution path is considered to be synchronous and the blocks belonging to this path shall be executed across
 * binary boundaries (as represented by the static configuration of the DAS execution manager) callbacks are invoked
 * and need to be implemented by the application to receive / send the data among the blocks in the path.
 *
 * If the execution path is considered to be synchronous and the blocks belonging to this path shall be executed from
 * within the same binary (as represented by the static configuration of the DAS execution manager) no callbacks are
 * invoked and the data is exchanged internally just by pointers.
 *
 * If the execution path of a block is asychronous to another execution path and data needs to be received across these
 * two execution paths callbacks are invoked and its mandatory to implement them by the application and send / receive
 * the data to the other execution path.
 *
 *  Created on: 19.02.2016
 *      Author: skreyer
 */

#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "dassert.h"

#include "dapm_tsk.h"
#include "dapm_typ.h"
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
#  include "dapm_u_l.h"
#if (F_DPL_DAS_BSD== F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    #if (F_DAS_BLIND_SPOT_DET_1 == F_DAS_ON)
        #    include "dapm_uls.h"
    #endif
#  endif
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  include "dapm_obj.h"
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#  include "dapm_f_l.h"
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#  include "dapm_v_l.h"
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
#  include "dapm_bsd.h"
#endif

#if (F_DAS_ERRT_1 == F_DAS_ON)
#  include "errt.h"
#endif

#if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
#  include "cafm.h"
#endif

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
#  include "avpw.h"
#  include "avpc.h"
#endif

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
#  include "adsm.h"
#endif

#if ((F_DAS_ADSP_PLATFORM_1 == F_DAS_ON) || (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON))
#  include "mtlifloat.h"
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
# include "rutm.h"
#endif

#include "mtlisiconv.h"
/** lists the master and submodules. Such an enumeration value can be used as an index into DAPM internal
 * st_dapm_master_states array to identify errors of the DAS system e.g. within the debugger.
 */
enum DAPM_tsk_block_list_E
{
    DAPM_BL_DAPM_UNKNOWN = 0,
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    DAPM_BL_DAPM_ULS,           /**< represents the Ultra Sonic Detection Master module. */
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    DAPM_BL_DAPM_MAP,           /**< represents the MAP master module block */
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
    DAPM_BL_DAPM_FUN,           /**< represents the Functional / MAP master module block */
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    DAPM_BL_DAPM_CAF,           /**< represents the 360 degree collision avoidance functions master module block */
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    DAPM_BL_DAPM_ADS,           /**< represents the ADSP functions master module block */
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && ((F_DAS_VCT_1 == F_DAS_ON) || (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON))
    DAPM_BL_DAPM_VCT,           /**< represents the Vehicle Control Layer Master module */
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    DAPM_BL_DAPM_BSD,           /**< represents the Blind Spot Detection Master module */
#endif
    DAPM_BL_DAPM_BLOCK_CNT      /**< represents the number of integrated master modules */
};

struct vehicle_inputs_S
{
    struct DAPM_veh_input_S veh_inputs;
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    struct DAPM_uls_veh_input_S uls_veh_inputs;
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_input_S odoc_input;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_ext_input_S odoc_ext_input;
#endif
};
#if((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_ON) || (F_DPL_DAS_ULS == F_DAS_ON)))
struct uls_output_objects_S
{
#  if ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON))
    struct ULFC_feature_freespace_S ffsp[A_DAS_RX_NUM_FEATURE_FREESPACE];
    struct DAPM_uls_output_obj_S tmp_uls_out;
#  endif
    const struct ULFC_feature_freespace_S *dapm_uls_ff_out[A_DAS_RX_NUM_FEATURE_FREESPACE];
    const struct DAPM_uls_output_obj_S *dapm_uls_out;
};
#endif

struct output_objects_S
{
#if (((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)) || \
        ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    const struct VCTC_lat_lot_ctrl_input_S *dapm_fun_out_vct_in;
#endif
#if (((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)) || \
        ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)))
    const struct DAPM_fun_out_uls_in_S *dapm_fun_out_uls_in;
#endif
#if (((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)) || \
        ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    const struct DAPM_vct_output_obj_S *dapm_vct_out;
#endif
    u8 dummy;
};

struct ec_out_iterator_S
{
    u8 master_error_cnt;
    u8 current_master;
};

struct intern_tsk_data_S
{
    bool_T config_block[DAPM_BL_DAPM_BLOCK_CNT];
    bool_T shutdown_block[DAPM_BL_DAPM_BLOCK_CNT];
    bool_T tsk_reentry_check[DAPM_BL_DAPM_BLOCK_CNT];
    u32    init_exec_bitmask;
};

#define BLOCK_ERROR_CODE_CNT_MAX 19
#define END_OF_ERROR_CODES (0xAF)
/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

static struct DAPM_state_data_S st_dapm_tsk_master_states[DAPM_BL_DAPM_BLOCK_CNT];
static struct intern_tsk_data_S st_dapm_tsk_intern_data;

#if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_ON)
static struct DAPM_us_cfg_S st_config_uls;
#endif

#ifdef XDAPM_DBG_ENABLE
#  if ((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_FUN == F_DAS_ON) || (F_DPL_DAS_ULS == F_DAS_ON)))
static bool_T st_use_trace_feature_freespace = FALSE;
static struct ULFC_feature_freespace_S st_trace_feature_freespace[A_DAS_RX_NUM_FEATURE_FREESPACE];
#  endif
#endif

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/

static enum DAPM_state_E GetStateWithHigherPriority(enum DAPM_state_E state1, enum DAPM_state_E state2);

#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
static void GetUlsInput(struct DAPM_uls_input_S *uls_input, const struct DAPM_uls_veh_input_S *veh_input,
                        const struct DAPM_fun_out_uls_in_S *fun_out_uls_in);
static void ExecuteUls(const struct DAPM_uls_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        );
#endif

#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
static void GetFunInput(struct DAPM_fun_input_S *fun_input,
                        const struct DAPM_veh_input_S *veh_input,
                        struct output_objects_S *data_objs
                        );
#  if ((F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
static void GetUlsOutputObjects(struct uls_output_objects_S* uls_output_objs);
#  endif
static void ExecuteFun(const struct DAPM_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        );
#endif

#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
static void GetVctlInput(struct DAPM_vct_input_S *vctl_input, const struct DAPM_veh_input_S *veh_input,
                         const struct VCTC_lat_lot_ctrl_input_S *dapm_fun_out_vct_in);
static void ExecuteVct(const struct DAPM_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        );
#endif

#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
static void GetDsfeInput(struct DAPM_bsd_input_S* const p_bsd_input,
                         const struct DAPM_veh_input_S* const p_veh_input,
                         struct ODOC_output_S* p_local_odometry);
static void ExecuteBsd(const struct DAPM_veh_input_S *p_veh_inputs);
#endif
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

static enum DAPM_state_E GetStateWithHigherPriority(enum DAPM_state_E state1, enum DAPM_state_E state2)
{
    enum DAPM_state_E ret_val;

    /* state error has highest priority */
    if ((state1 == DAPM_STATE_ERROR) || (state2 == DAPM_STATE_ERROR))
    {
        ret_val = DAPM_STATE_ERROR;
    }
    /* then shutdown */
    else if ((state1 == DAPM_STATE_SHUTDOWN) || (state2 == DAPM_STATE_SHUTDOWN))
    {
        ret_val = DAPM_STATE_SHUTDOWN;
    }
    /* then off */
    else if ((state1 == DAPM_STATE_OFF) || (state2 == DAPM_STATE_OFF))
    {
        ret_val = DAPM_STATE_OFF;
    }
    /* then standby */
    else if ((state1 == DAPM_STATE_STANDBY) || (state2 == DAPM_STATE_STANDBY))
    {
        ret_val = DAPM_STATE_STANDBY;
    }
    /* then updating --> in this case both shall be updating */
    else
    {
        ret_val = DAPM_STATE_UPDATING;
        /* ensure that both states are updating in this case */
        XDAPM_ASSERT((state1 == DAPM_STATE_UPDATING) && (state2 == DAPM_STATE_UPDATING));
    }

    return ret_val;
}

#if (F_DPL_DAS_ULS == F_DAS_ON)  && (F_DAS_ULS_1 == F_DAS_ON)
/**
 * snapshots the input data necessary to run a ULSD update.
 * \param[out] pointer to a buffer to be filled with the input data necessary for a ULSD update.
 */
static void GetUlsInput(struct DAPM_uls_input_S *uls_input, const struct DAPM_uls_veh_input_S *veh_input,
                        const struct DAPM_fun_out_uls_in_S *fun_out_uls_in)
{
    (void)memset(uls_input, 0, sizeof(*uls_input));

    XDAPM_ASSERT(uls_input != NULL);
    XDAPM_ASSERT(veh_input != NULL);
    XDAPM_ASSERT(fun_out_uls_in != NULL);

    uls_input->fun_uls_in = fun_out_uls_in;
    uls_input->veh_in = veh_input;

    if (st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_ULS] != FALSE)
    {
        uls_input->update_info.goto_updating = TRUE;
        uls_input->update_info.goto_shutdown = FALSE;
        uls_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_ULS] = FALSE;
    }
    if (st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_ULS] != FALSE)
    {
        uls_input->update_info.goto_updating = FALSE;
        uls_input->update_info.goto_shutdown = TRUE;
        uls_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_ULS] = FALSE;
    }
}

static void ExecuteUls(const struct DAPM_uls_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        )
{
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    const struct VCTC_lat_lot_ctrl_input_S *fun_out_vct_in;
#endif
    const struct DAPM_fun_out_uls_in_S *fun_out_uls_in;
    struct DAPM_uls_input_S dapm_uls_input;
    const struct DAPM_uls_output_obj_S* dapm_uls_out;
    const struct ULFC_feature_freespace_S *feature_freespace = NULL;
#  if ((F_DPL_DAS_FUN == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON))
    struct DAPM_fun_out_uls_in_S fun_uls_out;
    (void) memset(&fun_uls_out, 0, sizeof(fun_uls_out));
    XDAPM_RxDapmFunOutDapmUlsIn(&fun_uls_out);
    fun_out_uls_in = &fun_uls_out;
#  else
#    if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
        DAPM_FunGetOutputObjPtrs(
#         if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
                             &fun_out_vct_in,
#         endif
#         if(F_DAS_ULS_1 == F_DAS_ON)
                             &fun_out_uls_in
#         endif
                                    );
#    endif
#  endif
    GetUlsInput(&dapm_uls_input, veh_inputs, fun_out_uls_in);
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    dapm_uls_input.odot_in = odoc_in;
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    dapm_uls_input.odot_ext_in = odoc_ext_in;
#  endif

    DAPM_UlsUpdate(&dapm_uls_input);

    st_dapm_tsk_master_states[DAPM_BL_DAPM_ULS] = DAPM_UlsGetStateData()->state_obj;

#  if (F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
#    if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_OFF)
#      if ((F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON) || (F_DPL_DAS_FUN == F_DAS_OFF))
    DAPM_UlsGetOutputObjPtrs(&dapm_uls_out);
    DAPM_GetMapInput(&feature_freespace);
    if ((feature_freespace != NULL) && (feature_freespace->is_available))
    {
        XDAPM_TxDapmUlsOut(feature_freespace, dapm_uls_out);
    }
#      endif
#    endif
#  endif
}
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
# ifdef XDAPM_DBG_ENABLE
void DAPM_SetMapInputFromTrace(bool_T use_feature_freespace, u32 index, const struct ULFC_feature_freespace_S *feature_freespace)
{
    st_use_trace_feature_freespace = use_feature_freespace;

    if (!st_use_trace_feature_freespace)
        return;

    if (index < A_DAS_RX_NUM_FEATURE_FREESPACE)
    {
        if (feature_freespace == 0)
        {
            memset(&st_trace_feature_freespace[index], 0, sizeof(st_trace_feature_freespace[0]));
        }
        else
        {
            memcpy(&st_trace_feature_freespace[index], feature_freespace, sizeof(st_trace_feature_freespace[0]));
        }
    }
}
# endif

static void GetUlsOutputObjects(struct uls_output_objects_S* uls_output_objs)
{
#  if (((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)) && (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
    struct ULFC_feature_freespace_S *ffsp_pointers[A_DAS_RX_NUM_FEATURE_FREESPACE];
    u8 i;

#    if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_OFF)
#      if (F_DAS_SYNC_ULS_FUN_DATA_TRANS_1 == F_DAS_ON)
    XDAPM_RxDapmUlsOut(&uls_output_objs->dapm_uls_ff_out[0], &uls_output_objs->dapm_uls_out);
#      else
    (void) memset(&uls_output_objs->ffsp, 0, sizeof(uls_output_objs->ffsp));
    for (i = 0; i < A_DAS_RX_NUM_FEATURE_FREESPACE; i++)
    {
        uls_output_objs->dapm_uls_ff_out[i] = &uls_output_objs->ffsp[i];
        ffsp_pointers[i] = &uls_output_objs->ffsp[i];
    }

    XDAPM_RxDapmUlsOut(ffsp_pointers, &uls_output_objs->tmp_uls_out);
    uls_output_objs->dapm_uls_out = &uls_output_objs->tmp_uls_out;
#      endif
#    endif
#  else
#    if (((F_DAS_ULS_FEAT_EXTRACTION_1 == F_DAS_ON) || (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON))&& \
    (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))

#  ifdef XDAPM_DBG_ENABLE
    if (st_use_trace_feature_freespace)
    {
        for (int idx = 0; idx < A_DAS_RX_NUM_FEATURE_FREESPACE; idx++)
        {
            uls_output_objs->dapm_uls_ff_out[idx] = &st_trace_feature_freespace[idx];
        }
    }
    else
#  endif
    {
        DAPM_GetMapInput(&uls_output_objs->dapm_uls_ff_out[0]);
    }
#    endif
#    if ((F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
    DAPM_UlsGetOutputObjPtrs(&uls_output_objs->dapm_uls_out);
#    endif
#  endif
}
#endif /* ((F_DPL_DAS_FUN == F_DAS_ON) && ((F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))) */

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON))
static void ExecuteObj(const struct vehicle_inputs_S* vehicle_inputs)
{
#  if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    uint_fast8_t i;
#  endif
    struct DAPM_obj_input_S obj_input;
#  if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    struct uls_output_objects_S uls_output_objs;
#  endif

    memset(&obj_input, 0, sizeof(obj_input));

#  if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    memset(&uls_output_objs, 0, sizeof(uls_output_objs));
    GetUlsOutputObjects(&uls_output_objs);

    for (i = 0; i < A_DAS_RX_NUM_FEATURE_FREESPACE; i++)
    {
        obj_input.feature_freespace[i] = uls_output_objs.dapm_uls_ff_out[i];
    }
#   if ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON))
    obj_input.uls_out_obj = uls_output_objs.dapm_uls_out;
#   endif
#  endif
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    obj_input.odot_in = &vehicle_inputs->odoc_input;
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    obj_input.odot_ext_in = &vehicle_inputs->odoc_ext_input;
#  endif
    obj_input.gps_data = &vehicle_inputs->veh_inputs.gps_data;

    if (st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_MAP] != FALSE)
    {
        obj_input.update_info.goto_updating = TRUE;
        obj_input.update_info.goto_shutdown = FALSE;
        obj_input.update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_MAP] = FALSE;
    }
    if (st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_MAP] != FALSE)
    {
        obj_input.update_info.goto_updating = FALSE;
        obj_input.update_info.goto_shutdown = TRUE;
        obj_input.update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_MAP] = FALSE;
    }

#  if (F_DAS_FUN_1 == F_DAS_ON)
    obj_input.lsms_out_obj_in = *DAPM_FunGetLsmsOutObjIn(); /* TODO(AM): Fill the stuff here */
#  endif
#  if (F_DAS_AVP_PLATFORM_1 == F_DAS_OFF)
    DAPM_ObjUpdate(&obj_input);
#   endif
}
#endif /* ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)) */

#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
static void GetFunInput(struct DAPM_fun_input_S *fun_input,
                        const struct DAPM_veh_input_S *veh_input,
                        struct output_objects_S *data_objs
                        )
{
    XDAPM_ASSERT(fun_input != NULL);
    XDAPM_ASSERT(veh_input != NULL);
    XDAPM_ASSERT(data_objs != NULL);
    (void)memset(fun_input, 0, sizeof(*fun_input));
    fun_input->veh_in = veh_input;
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    fun_input->vct_in = data_objs->dapm_vct_out;
#endif

    if (st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_FUN] != FALSE)
    {
        fun_input->update_info.goto_updating = TRUE;
        fun_input->update_info.goto_shutdown = FALSE;
        fun_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_FUN] = FALSE;
    }
    if (st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_FUN] != FALSE)
    {
        fun_input->update_info.goto_updating = FALSE;
        fun_input->update_info.goto_shutdown = TRUE;
        fun_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_FUN] = FALSE;
    }
}
static void ExecuteFun(const struct DAPM_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        )
{
    struct DAPM_fun_input_S dapm_fun_input;
    struct output_objects_S out_objs;

#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    struct DAPM_vct_output_obj_S loc_dapm_vct_out;
#  endif
    (void) memset(&out_objs, 0, sizeof(out_objs));
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    (void) memset(&loc_dapm_vct_out, 0, sizeof(loc_dapm_vct_out));
    XDAPM_RxDapmVctOut(&loc_dapm_vct_out);

    out_objs.dapm_vct_out = &loc_dapm_vct_out;
#  endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_DAPM_FUN_RUNTIME);
#endif
    GetFunInput(&dapm_fun_input,
                veh_inputs,
                &out_objs
                );
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    dapm_fun_input.odot_in = odoc_in;
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    dapm_fun_input.odot_ext_in = odoc_ext_in;
#  endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    dapm_fun_input.odoc_output = DAPM_ObjGetOdomOutput();
    dapm_fun_input.odoc_common_input = DAPM_ObjGetOdomCommonInput();
#endif
    DAPM_FunUpdate(&dapm_fun_input);

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_DAPM_FUN_RUNTIME);
#endif
    st_dapm_tsk_master_states[DAPM_BL_DAPM_FUN] = *DAPM_FunGetStateData();

    DAPM_FunGetOutputObjPtrs(
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
                            &out_objs.dapm_fun_out_vct_in
#  endif
#  if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
                            ,
#  endif
#  if (F_DAS_ULS_1 == F_DAS_ON)
                            &out_objs.dapm_fun_out_uls_in
#  endif
                            );
#  if ((F_DAS_ULS_1 == F_DAS_ON) && ((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)))
    XDAPM_TxDapmFunOutDapmUlsIn(out_objs.dapm_fun_out_uls_in);
#  endif
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    XDAPM_TxDapmFunOutDapmVctIn(out_objs.dapm_fun_out_vct_in);
#  endif
}
#endif

#if ((F_DAS_ADSP_PLATFORM_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
static bool_T InitAdsp(const struct DAPM_dapm_cfg_S* dapm_cfg,
                     const struct DADI_full_cfg_S *dadi_cfg,
                     const struct DAPM_odom_cfg_S* odom_cfg)
{
    bool_T ret_val = FALSE;

    ret_val = ADSM_SetConfig(dadi_cfg);

    if(TRUE == ret_val)
    {
        ret_val = ADSM_Init();
    }

    return ret_val;
}
#endif /* (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON) */

#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
/**
 * snapshots the input data necessary to run a VCTL update.
 * \param[out] pointer to a buffer to be filled with the input data necessary for a VCTL update.
 */
static void GetVctlInput(struct DAPM_vct_input_S *vctl_input, const struct DAPM_veh_input_S *veh_input,
                         const struct VCTC_lat_lot_ctrl_input_S *dapm_fun_out_vct_in)
{
    (void)memset(vctl_input, 0, sizeof(*vctl_input));
    vctl_input->veh_in = veh_input;
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    vctl_input->fun_in = dapm_fun_out_vct_in;
#  endif

    if (st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_VCT] != FALSE)
    {
        vctl_input->update_info.goto_updating = TRUE;
        vctl_input->update_info.goto_shutdown = FALSE;
        vctl_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_VCT] = FALSE;
    }
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if (st_dapm_tsk_master_states[DAPM_BL_DAPM_VCT].state == DAPM_STATE_UPDATING)
    {
        if (vctl_input->fun_in->is_data_valid == FALSE)
        {
            vctl_input->update_info.goto_updating = FALSE;
            vctl_input->update_info.goto_shutdown = FALSE;
            vctl_input->update_info.goto_standby = TRUE;
        }
    }
    else if (st_dapm_tsk_master_states[DAPM_BL_DAPM_VCT].state == DAPM_STATE_STANDBY)
    {
        if (vctl_input->fun_in->is_data_valid != FALSE)
        {
            vctl_input->update_info.goto_updating = TRUE;
            vctl_input->update_info.goto_shutdown = FALSE;
            vctl_input->update_info.goto_standby = FALSE;
        }
    }
    else
    {
        /* for QAC */
    }
#  endif
    if (st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_VCT] != FALSE)
    {
        vctl_input->update_info.goto_updating = FALSE;
        vctl_input->update_info.goto_shutdown = TRUE;
        vctl_input->update_info.goto_standby = FALSE;
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_VCT] = FALSE;
    }
}
#endif

#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
static void ExecuteVct(const struct DAPM_veh_input_S *veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_input_S *odoc_in
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,const struct ODOC_ext_input_S *odoc_ext_in
#  endif
        )
{
    struct DAPM_vct_input_S dapm_vct_input;
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    struct VCTC_lat_lot_ctrl_input_S fun_out_vct_in;
    const struct DAPM_vct_output_obj_S *vct_output_ptr;

    (void) memset(&fun_out_vct_in, 0, sizeof(fun_out_vct_in));
#  endif

    /*get data from Fun*/
#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    XDAPM_RxDapmFunOutDapmVctIn(&fun_out_vct_in);

#  endif //(F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

    GetVctlInput(&dapm_vct_input, veh_inputs, &fun_out_vct_in);
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    dapm_vct_input.odot_in = odoc_in;
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    dapm_vct_input.odot_ext_in = odoc_ext_in;
#  endif

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_DAPM_VCT_RUNTIME);
#  endif
    DAPM_VctUpdate(&dapm_vct_input);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_DAPM_VCT_RUNTIME);
#  endif
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    DAPM_VctGetOutputObjPtrs(&vct_output_ptr);
#  endif
    st_dapm_tsk_master_states[DAPM_BL_DAPM_VCT] = *DAPM_VctGetStateData();

#  if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    XDAPM_TxDapmVctOut(vct_output_ptr);
#  endif
}
#endif

#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
static void GetDsfeInput(struct DAPM_bsd_input_S* const p_bsd_input,
                         const struct DAPM_veh_input_S* const p_veh_input,
                         struct ODOC_output_S* p_local_odometry)
{
    XDAPM_BSD_ERRT(p_bsd_input != NULL, ERRT_ASSERT);
    XDAPM_BSD_ERRT(p_veh_input != NULL, ERRT_ASSERT);

    (void)memset(p_bsd_input, 0, sizeof(*p_bsd_input));

    p_bsd_input->p_odo_in = p_local_odometry;
    DAPM_UlsGetOdomOutput(p_bsd_input->p_odo_in);
    p_bsd_input->p_veh_in = p_veh_input;

    if (st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_BSD] != FALSE)
        {
            p_bsd_input->update_info.goto_updating = TRUE;
            p_bsd_input->update_info.goto_shutdown = FALSE;
            p_bsd_input->update_info.goto_standby = FALSE;
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_BSD] = FALSE;
        }
    if (st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_BSD] != FALSE)
        {
            p_bsd_input->update_info.goto_updating = FALSE;
            p_bsd_input->update_info.goto_shutdown = TRUE;
            p_bsd_input->update_info.goto_standby = FALSE;
            st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_BSD] = FALSE;
        }
}
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
static void ExecuteBsd(const struct DAPM_veh_input_S *p_veh_inputs)
{
    struct DAPM_bsd_input_S dapm_bsd_input;
    struct ODOC_output_S local_odometry;
    struct DAPM_bsd_update_S dapm_bsd_update;

    (void) memset(&dapm_bsd_update, 0, sizeof(dapm_bsd_update));

    GetDsfeInput(&dapm_bsd_input, p_veh_inputs, &local_odometry);

    // Get the sdi data from ulfx
#  if (F_DAS_ULS_FEAT_EXTRACTION_2 == F_DAS_ON)
    DAPM_GetSdiDataObject(&dapm_bsd_update.p_uls_sdi[0]);
#  endif

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_DAPM_BSD_RUNTIME);
#  endif
    DAPM_BsdUpdate(&dapm_bsd_input, &dapm_bsd_update);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_DAPM_BSD_RUNTIME);
#  endif

    st_dapm_tsk_master_states[DAPM_BL_DAPM_BSD] = *DAPM_BsdGetStateData();

}
#endif

static void FetchVehicleInputs(
    struct vehicle_inputs_S* vehicle_inputs)
{
    XDAPM_RxVehInput(&vehicle_inputs->veh_inputs);
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON) 
    XDAPM_UlsRxVehInput(&vehicle_inputs->uls_veh_inputs);
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    XDAPM_RxOdocInput(&vehicle_inputs->odoc_input);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    XDAPM_RxOdocExtInput(&vehicle_inputs->odoc_ext_input);
#endif
}
/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

void DAPM_Init(u32 exec_bitmask)
{
    static bool_T is_first_call = TRUE;
    u8 temp_idx;
    if (is_first_call != FALSE)
    {
        st_dapm_tsk_intern_data.init_exec_bitmask = 0;
        is_first_call = FALSE;
    }
#if (F_DPL_DAS_VCT == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
# if (F_DAS_VCT_1 == F_DAS_ON)
        DAPM_VctInit();
# endif
        st_dapm_tsk_intern_data.init_exec_bitmask |= (u32)DAPM_EXEC_DAPM_VCT;
    }
#endif

#if (F_DPL_DAS_FUN == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_FUN) == (u32)DAPM_EXEC_DAPM_FUN)
    {
# if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
        DAPM_ObjInit();
# endif
# if (F_DAS_FUN_1 == F_DAS_ON)
        DAPM_FunInit();
# endif
# if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
        CAFM_Reset();
# endif
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
        ADSM_Reset();
#endif
        st_dapm_tsk_intern_data.init_exec_bitmask |= DAPM_EXEC_DAPM_FUN;
    }

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_FUN) == (u32)DAPM_EXEC_DAPM_FUN)
    {
        AVPW_Reset();
    }
#endif
#endif

#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
        DAPM_UlsInit();
        st_dapm_tsk_intern_data.init_exec_bitmask |= DAPM_EXEC_DAPM_ULS;
    }
#endif

#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_BSD) == DAPM_EXEC_DAPM_BSD)
    {
        DAPM_BsdInit();
        st_dapm_tsk_intern_data.init_exec_bitmask |= (u32)DAPM_EXEC_DAPM_BSD;
    }
#endif
    (void) memset(st_dapm_tsk_intern_data.config_block, 0, sizeof(st_dapm_tsk_intern_data.config_block));
    (void) memset(st_dapm_tsk_intern_data.shutdown_block, 0, sizeof(st_dapm_tsk_intern_data.shutdown_block));
    (void) memset(st_dapm_tsk_master_states, 0, sizeof(st_dapm_tsk_master_states));

    for (temp_idx = 0; temp_idx < DAPM_BL_DAPM_BLOCK_CNT; temp_idx++)
    {
        st_dapm_tsk_master_states[temp_idx].error_code = CAPP_ERR_NONE;
    }
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
#  if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_DAPM_ULS_RUNTIME);
#  endif
#  if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_DAPM_FUN_RUNTIME);
#  endif
#  if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_CAFM_RUNTIME);
#  endif
#  if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_ADSM_40MS_RUNTIME);
    RUTM_InitSingle(XRUTM_ADSM_20MS_RUNTIME);
#  endif
#  if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_DAPM_VCT_RUNTIME);
#  endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_DAPM_BSD_RUNTIME);
#  endif
#endif
    (void) memset(st_dapm_tsk_intern_data.tsk_reentry_check, 0, sizeof(st_dapm_tsk_intern_data.tsk_reentry_check));
}

void DAPM_Update(u32 exec_bitmask)
{
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    if (exec_bitmask == DAPM_EXEC_DAPM_FUN)
    {
        RUTM_StartMeasurement(XRUTM_DAS_40MS_RUNTIME);
    }
    else if (exec_bitmask == DAPM_EXEC_DAPM_ULS)
    {
        RUTM_StartMeasurement(XRUTM_DAS_10MS_RUNTIME);
    }
    else if (exec_bitmask == DAPM_EXEC_DAPM_VCT)
    {
        RUTM_StartMeasurement(XRUTM_DAS_20MS_RUNTIME);
    }
    else
    {
        /* Do nothing */
    }
#endif

    bool_T temp_veh_inputs_ok = FALSE;
    struct vehicle_inputs_S vehicle_inputs;

    (void) memset(&vehicle_inputs, 0, sizeof(vehicle_inputs));

    /* Assert if the execution bit mask is not initialized*/
    XDAPM_ASSERT((st_dapm_tsk_intern_data.init_exec_bitmask & exec_bitmask) == exec_bitmask );

#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    if (((exec_bitmask & DAPM_EXEC_DAPM_BSD) == DAPM_EXEC_DAPM_BSD) &&
            (DAPM_BsdGetStateData()->state != DAPM_STATE_OFF))
    {
        if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_BSD] != FALSE)
        {
            /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
             *                       for the current exec_bitmask */
            XDAPM_BSD_ERRT(FALSE, ERRT_ASSERT);
        }
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_BSD] = TRUE;

#if ((F_DAS_SEND_BSD_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON))
        DAPM_BsdCollectZipyData(
# if ((F_DAS_SEND_BSD_ZPY_DATA_1 == F_DAS_ON) && (F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON))
              DAPM_ZIPY_1_2
# endif
        );
#endif

        XDAPM_RxVehInput(&vehicle_inputs.veh_inputs);

        ExecuteBsd(&vehicle_inputs.veh_inputs);

        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_BSD] = FALSE;
    }
#endif

#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if (((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS) &&
            (DAPM_UlsGetStateData()->state_obj.state != DAPM_STATE_OFF))
    {
        if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ULS] != FALSE)
        {
            /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
             *                       for the current exec_bitmask */
            XDAPM_ULS_ERRT(FALSE, ERRT_ASSERT);
        }
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ULS] = TRUE;

        FetchVehicleInputs(&vehicle_inputs);
        temp_veh_inputs_ok = TRUE;

        ExecuteUls(&vehicle_inputs.uls_veh_inputs
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                ,&vehicle_inputs.odoc_input
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                ,&vehicle_inputs.odoc_ext_input
#endif
        );

        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ULS] = FALSE;
    }
#endif

#if (F_DPL_DAS_FUN == F_DAS_ON)
# if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_FUN) == (u32)DAPM_EXEC_DAPM_FUN)
    {
        if  ((DAPM_ObjGetStateData()->state_obj.state != DAPM_STATE_OFF))
        {
            if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_MAP] != FALSE)
            {
                /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
                 *                       for the current exec_bitmask */
                XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
            }
            st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_MAP] = TRUE;

            if (temp_veh_inputs_ok == FALSE)
            {
                FetchVehicleInputs(&vehicle_inputs);
                temp_veh_inputs_ok = TRUE;
            }

            ExecuteObj(&vehicle_inputs);

            st_dapm_tsk_master_states[DAPM_BL_DAPM_MAP] = DAPM_ObjGetStateData()->state_obj;

            st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_MAP] = FALSE;
        }
#  if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
        else
        {
            DAPM_ObjStopWait();
        }
#  endif /* (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON) */
    }
# endif /* (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

# if (F_DAS_FUN_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN)
    {
        if  (DAPM_FunGetStateData()->state != DAPM_STATE_OFF)
        {
            if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_FUN] != FALSE)
            {
                /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
                *                       for the current exec_bitmask */
                XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            }
            st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_FUN] = TRUE;
#  if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
            DAPM_FunCollectZipy2Data();
#  endif
            if (temp_veh_inputs_ok == FALSE)
            {
                FetchVehicleInputs(&vehicle_inputs);
                temp_veh_inputs_ok = TRUE;
            }



            ExecuteFun(&vehicle_inputs.veh_inputs
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                    ,&vehicle_inputs.odoc_input
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                    ,&vehicle_inputs.odoc_ext_input
#  endif
            );

            st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_FUN] = FALSE;
        }
     
#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
        else
        {
            DAPM_StopWait();
        }
# endif /*(F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)*/
    }
# endif

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN)
    {
        AVPW_Update();
    }
#endif

# if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    if (((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN) &&
            (CAFM_GetState() != DAPM_STATE_OFF))
    {
        struct CAFM_input_S cafm_input;

        if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_CAF] != FALSE)
        {
            /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
             *                       for the current exec_bitmask */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_CAF] = TRUE;

        memset(&cafm_input, 0, sizeof(cafm_input));

        cafm_input.p_odoc_common_input = DAPM_ObjGetOdomCommonInput();
        cafm_input.p_odoc_output = DAPM_ObjGetOdomOutput();

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_CAFM_RUNTIME);
#  endif

        CAFM_Update(&cafm_input);

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_CAFM_RUNTIME);
#  endif

        CAFM_GetStateData(&st_dapm_tsk_master_states[DAPM_BL_DAPM_CAF]);

        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_CAF] = FALSE;
    }
# endif

# if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    if (((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN) &&
            (ADSM_GetState() != CAPP_STATE_ERROR))
    {
        if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ADS] != FALSE)
        {
            /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
             *                       for the current exec_bitmask */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ADS] = TRUE;

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_ADSM_40MS_RUNTIME);
#  endif

        ADSM_Update_40ms_Task();

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_ADSM_40MS_RUNTIME);
#  endif

        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_ADS] = FALSE;
    }
# endif

#endif /* (F_DPL_DAS_FUN == F_DAS_ON) */


#if (F_DPL_DAS_VCT == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
#if (F_DAS_VCT_1 == F_DAS_ON) || (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
        if (st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_VCT] != FALSE)
        {
            /* Reentrancy exception: The function doesn't support reentrancy or thread safeness
             *                       for the current exec_bitmask */
            XDAPM_ASSERT(FALSE);
        }
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_VCT] = TRUE;

#  if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
        if (ADSM_GetState() != CAPP_STATE_ERROR)
        {
#    if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_ADSM_20MS_RUNTIME);
#    endif
            ADSM_Update_20ms_Task();
#    if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_ADSM_20MS_RUNTIME);
#    endif
        }
#  endif /* (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON) */

#  if (F_DAS_VCT_1 == F_DAS_ON)
        if (DAPM_VctGetStateData()->state != DAPM_STATE_OFF)
        {
#if (F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
            DAPM_VctCollectZipyData(
#       if ((F_DAS_SEND_VCT_ZPY_DATA_1 == F_DAS_ON) && (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON))
                DAPM_ZIPY_1_2
#       endif
            );
#    endif
            if (temp_veh_inputs_ok == FALSE)
            {
                FetchVehicleInputs(&vehicle_inputs);
                temp_veh_inputs_ok = TRUE;
            }

            ExecuteVct(&vehicle_inputs.veh_inputs
#    if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                       ,&vehicle_inputs.odoc_input
#    endif
#    if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                       ,&vehicle_inputs.odoc_ext_input
#    endif
            );
        }
#  endif /*(F_DAS_VCT_1 == F_DAS_ON) */
        st_dapm_tsk_intern_data.tsk_reentry_check[DAPM_BL_DAPM_VCT] = FALSE;
# endif /*(F_DAS_VCT_1 == F_DAS_ON) || (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON) */
    }
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) && (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON))
    if (exec_bitmask & DAPM_EXEC_DAPM_FUN)
    {
# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_DAS_CORE1_END_WAIT);
# endif

        /* Wait for task1 to complete before finishing */
        DAPM_ObjFinishTask1AndReturn();

# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_DAS_CORE1_END_WAIT);
# endif
    }
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    if (exec_bitmask == DAPM_EXEC_DAPM_FUN)
    {
        RUTM_StopMeasurement(XRUTM_DAS_40MS_RUNTIME);
    }
    else if (exec_bitmask == DAPM_EXEC_DAPM_ULS)
    {
        RUTM_StopMeasurement(XRUTM_DAS_10MS_RUNTIME);
    }
    else if (exec_bitmask == DAPM_EXEC_DAPM_VCT)
    {
        RUTM_StopMeasurement(XRUTM_DAS_20MS_RUNTIME);
    }
    else
    {
        /* Do nothing */
    }
#endif
}

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
void DAPM_Cyclic40msTask1(void)
{
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_DAS_40MS_CORE2_RUNTIME);
#endif

#if ((F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_MAP_PLATFORM_1 == F_DAS_ON))
    DAPM_ObjUpdateTask1();
# endif
#  if ((F_DPL_DAS_FUN  == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON))
    DAPM_FunUpdateTask1();
# endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_DAS_40MS_CORE2_RUNTIME);
#endif
}
#endif

void DAPM_Shutdown(u32 exec_bitmask)
{
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_ULS] = TRUE;
    }
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN)
    {
#  if (F_DAS_FUN_1 == F_DAS_ON)
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_FUN] = TRUE;
# endif
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_MAP] = TRUE;
# endif
    }
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_VCT] = TRUE;
    }
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_BSD) == DAPM_EXEC_DAPM_BSD)
    {
        st_dapm_tsk_intern_data.shutdown_block[DAPM_BL_DAPM_BSD] = TRUE;
    }
#endif
}

enum DAPM_state_E DAPM_GetState(u32 exec_bitmask)
{
    /* initialize with lowest priority */
    enum DAPM_state_E ret_val = DAPM_STATE_UPDATING;

#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
        ret_val = GetStateWithHigherPriority(ret_val, st_dapm_tsk_master_states[DAPM_BL_DAPM_ULS].state);
    }
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_FUN) == (u32)DAPM_EXEC_DAPM_FUN)
    {
#  if (F_DAS_FUN_1 == F_DAS_ON)
        ret_val = GetStateWithHigherPriority(ret_val, st_dapm_tsk_master_states[DAPM_BL_DAPM_FUN].state);
#  endif
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
        ret_val = GetStateWithHigherPriority(ret_val, st_dapm_tsk_master_states[DAPM_BL_DAPM_MAP].state);
#  endif
    }
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
        ret_val = GetStateWithHigherPriority(ret_val, st_dapm_tsk_master_states[DAPM_BL_DAPM_VCT].state);
    }
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_BSD) == DAPM_EXEC_DAPM_BSD)
    {
        ret_val = GetStateWithHigherPriority(ret_val, st_dapm_tsk_master_states[DAPM_BL_DAPM_BSD].state);
    }
#endif

    return ret_val;
}

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
/* Get DAS Functional Safety error code
*
* \return DAS Functional Safety error code
* \param[in] exec_bitmask
*/
enum CAPP_fusa_error_code_E DAPM_GetErrorFuSa(u32 exec_bitmask)
{
    /* initialize with lowest priority */
    enum CAPP_fusa_error_code_E ret_val = CAPP_FSERR_NONE;

#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
        ret_val = CAPP_FSERR_NONE;
    }
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN)
    {
#  if (F_DAS_FUN_1 == F_DAS_ON)
        ret_val = st_dapm_tsk_master_states[DAPM_BL_DAPM_FUN].error_code_fusa;
#  endif
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
        ret_val = st_dapm_tsk_master_states[DAPM_BL_DAPM_MAP].error_code_fusa;
#  endif
    }
#endif
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
        ret_val = CAPP_FSERR_NONE;
    }
#endif
#if (F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_BSD) == DAPM_EXEC_DAPM_BSD)
    {
        ret_val = CAPP_FSERR_NONE;
    }
#endif

    return ret_val;
}
#endif

enum CAPP_error_code_E DAPM_GetError(void)
{
    u8 temp_idx;
    enum CAPP_error_code_E ret_value = CAPP_ERR_NONE;

    /* 1.) check for critical errors (CAPP_ERR_CRITICAL) */
    for (temp_idx = 0; temp_idx < DAPM_BL_DAPM_BLOCK_CNT; temp_idx++)
    {
        if (st_dapm_tsk_master_states[temp_idx].error_code == CAPP_ERR_CRITICAL)
        {
            ret_value = CAPP_ERR_CRITICAL;
        }
    }
    if (ret_value == CAPP_ERR_NONE)
    {
        /* 2.) check for config failed errors (CAPP_ERR_CFG_FAILED) */
        for (temp_idx = 0; temp_idx < DAPM_BL_DAPM_BLOCK_CNT; temp_idx++)
        {
            if (st_dapm_tsk_master_states[temp_idx].error_code == CAPP_ERR_CFG_FAILED)
            {
                ret_value = CAPP_ERR_CFG_FAILED;
            }
        }
    }
    if (ret_value == CAPP_ERR_NONE)
    {
        /* 3.) check for config incomplete errors (CAPP_ERR_CFG_INCOMPLETE) */
        for (temp_idx = 0; temp_idx < DAPM_BL_DAPM_BLOCK_CNT; temp_idx++)
        {
            if (st_dapm_tsk_master_states[temp_idx].error_code == CAPP_ERR_CFG_INCOMPLETE)
            {
                ret_value = CAPP_ERR_CFG_INCOMPLETE;
            }
        }
    }

    return ret_value;
}

extern bool_T DAPM_SetDasCfg(const struct DAPM_config_S *das_cfg,
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                             const struct DADI_full_cfg_S *dadi_cfg,
#endif
                             u32 exec_bitmask)
{
    bool_T ret_val = TRUE;
    XDAPM_ASSERT(das_cfg != NULL);
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
#if (F_DAS_ULS_RAW_DATA_ONLY_1 == F_DAS_ON)
            XDAPM_GetInputFromApp(&st_config_uls);
            ret_val = DAPM_UlsSetCfg(&st_config_uls);
#else
            ret_val = DAPM_UlsSetCfg(&das_cfg->ulsm_cfg, &das_cfg->odom_cfg
                                             , &das_cfg->ulfm_cfg
                                             , &das_cfg->dapm_cfg);
#endif

        st_dapm_tsk_master_states[DAPM_BL_DAPM_ULS] = DAPM_UlsGetStateData()->state_obj;

        if (ret_val != FALSE)
        {
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_ULS] = TRUE;
        }
    }
#endif
#if (F_DPL_DAS_FUN == F_DAS_ON)
# if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    if ((ret_val != FALSE) && ((exec_bitmask & (u32)DAPM_EXEC_DAPM_FUN) == (u32)DAPM_EXEC_DAPM_FUN))
    {
        ret_val = DAPM_ObjSetCfg(&das_cfg->dapm_cfg,
                                 &das_cfg->odom_cfg,
                                 &das_cfg->objm_cfg);
        st_dapm_tsk_master_states[DAPM_BL_DAPM_MAP] = DAPM_ObjGetStateData()->state_obj;
        if (ret_val != FALSE)
        {
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_MAP] = TRUE;
        }
    }
# endif /* (F_DAS_MAP_PLATFORM_1 == F_DAS_ON) */

#if (F_DAS_FUN_1 == F_DAS_ON)
    if ((ret_val != FALSE) && ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN))
    {
        ret_val = DAPM_FunSetCfg(&das_cfg->dapm_cfg
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
                ,&das_cfg->film_cfg
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
                ,&das_cfg->mopm_cfg
#  endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
                ,&das_cfg->colm_cfg
#  endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
                ,&das_cfg->vdim_cfg
#endif
                ,&das_cfg->odom_cfg
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
                ,&das_cfg->gmpm_cfg
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
                ,&das_cfg->tanm_cfg
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
                ,&das_cfg->colm_cfg.pflw_cfg
 #endif
                );
        st_dapm_tsk_master_states[DAPM_BL_DAPM_FUN] = *DAPM_FunGetStateData();
        if (ret_val != FALSE)
        {
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_FUN] = TRUE;
        }
    }
# endif /* (F_DAS_FUN_1 == F_DAS_ON) */


#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
    if ((ret_val != FALSE) && ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN))
    {
        struct AVPW_cfg_S avpwCfg;
        // get default avpm cfg
        AVPW_GetConfig(&avpwCfg);

        avpwCfg.dapm_cfg = *das_cfg;

        //set config
        AVPW_SetConfig(&avpwCfg);

        AVPW_Init();
    }
#endif

# if (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON)
    if ((ret_val != FALSE) && ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN))
    {
        struct CAPP_vehicle_geometry_S veh_geo_for_cafc;
        struct CAFM_cfg_S temp_cafs_cfg;

        /* CAFM requires the vehicle parameters to be set so that the other
         * parameters returned by CAFM_GetCfg() can be computed */
        DAPM_SvcFillVehicleGeometry(&veh_geo_for_cafc, &das_cfg->dapm_cfg);
        CAFM_SetVehCfg(&veh_geo_for_cafc);

        CAFM_GetCfg(&temp_cafs_cfg);

#if ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
        temp_cafs_cfg.colt_cfg.vaeb_enabled = das_cfg->cafm_cfg.colt_cfg.vaeb_enabled;
        temp_cafs_cfg.colt_cfg.max_decel_full_brake_fwd_cmps2 = das_cfg->cafm_cfg.colt_cfg.max_decel_full_brake_fwd_cmps2;
        temp_cafs_cfg.colt_cfg.max_decel_full_brake_bwd_cmps2 = das_cfg->cafm_cfg.colt_cfg.max_decel_full_brake_bwd_cmps2;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_proc_delay_fwd_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_processing_delay_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw1_late_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw1_late_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw1_std_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw1_std_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw1_early_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw1_early_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw2_late_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw2_late_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw2_std_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw2_std_ms;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_fcw2_early_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_fcw2_early_ms;
        temp_cafs_cfg.ebpl_cfg.lin_safety_margin_host_speed_start_cmps = das_cfg->cafm_cfg.ebpl_cfg.lin_safety_margin_host_speed_start_cmps;
        temp_cafs_cfg.ebpl_cfg.lin_safety_margin_host_speed_end_cmps = das_cfg->cafm_cfg.ebpl_cfg.lin_safety_margin_host_speed_end_cmps;
        temp_cafs_cfg.ebpl_cfg.safety_margin_hs_cm = das_cfg->cafm_cfg.ebpl_cfg.safety_margin_hs_cm;
        temp_cafs_cfg.ebpl_cfg.safety_margin_ls_cm = das_cfg->cafm_cfg.ebpl_cfg.safety_margin_ls_cm;
        temp_cafs_cfg.ebpl_cfg.ttc_incr_proc_delay_bwd_ms = das_cfg->cafm_cfg.ebpl_cfg.ttc_incr_proc_delay_bwd_ms;
        temp_cafs_cfg.ebpl_cfg.partial_brake_decel_cmps2 = das_cfg->cafm_cfg.ebpl_cfg.partial_brake_decel_cmps2;
        temp_cafs_cfg.ebpl_cfg.safety_margin_backward_cm = das_cfg->cafm_cfg.ebpl_cfg.safety_margin_backward_cm;
        temp_cafs_cfg.ebpl_cfg.max_brake_radar_only_obj = das_cfg->cafm_cfg.ebpl_cfg.max_braking_for_radar_only_target;
        temp_cafs_cfg.ebpl_cfg.brake_jerk_dmps3 = das_cfg->cafm_cfg.ebpl_cfg.brake_decel_jerk_dmps3;

#   if (F_DAS_CAFS_RCTA_1 == F_DAS_ON)
        temp_cafs_cfg.colt_cfg.rcta.info_zone_start_dist_cm = das_cfg->cafm_cfg.rcta_cfg.info_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.rcta.info_zone_size_time_ms = das_cfg->cafm_cfg.rcta_cfg.info_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.rcta.info_zone_tte_ms = das_cfg->cafm_cfg.rcta_cfg.info_zone_tte_ms;
        temp_cafs_cfg.colt_cfg.rcta.warn_zone_start_dist_cm = das_cfg->cafm_cfg.rcta_cfg.warn_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.rcta.warn_zone_size_time_ms = das_cfg->cafm_cfg.rcta_cfg.warn_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.rcta.warn_zone_tte_ms = das_cfg->cafm_cfg.rcta_cfg.warn_zone_tte_ms;
        temp_cafs_cfg.colt_cfg.rcta.warn2_zone_start_dist_cm = das_cfg->cafm_cfg.rcta_cfg.warn2_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.rcta.warn2_zone_size_time_ms = das_cfg->cafm_cfg.rcta_cfg.warn2_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.rcta.warn2_zone_tte_ms = das_cfg->cafm_cfg.rcta_cfg.warn2_zone_tte_ms;
        temp_cafs_cfg.colt_cfg.rcta.activation_speed_kph = das_cfg->cafm_cfg.rcta_cfg.activation_speed_kph;
        temp_cafs_cfg.colt_cfg.rcta.distance_behind_bumper_cm = das_cfg->cafm_cfg.rcta_cfg.distance_behind_bumper_cm;
        temp_cafs_cfg.colt_cfg.rcta.target_speed_max_kph = das_cfg->cafm_cfg.rcta_cfg.target_speed_max_kph;
        temp_cafs_cfg.colt_cfg.rcta.pd_speed_min_kph = das_cfg->cafm_cfg.rcta_cfg.pd_speed_min_kph;
        temp_cafs_cfg.colt_cfg.rcta.cta_tolerance_angle_deg = das_cfg->cafm_cfg.rcta_cfg.cta_tolerance_angle_deg;
#   endif // (F_DAS_CAFS_RCTA_1 == F_DAS_ON)

#   if (F_DAS_CAFS_FCTA_1 == F_DAS_ON)
        temp_cafs_cfg.colt_cfg.fcta.info_zone_start_dist_cm = das_cfg->cafm_cfg.fcta_cfg.info_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.fcta.info_zone_size_time_ms = das_cfg->cafm_cfg.fcta_cfg.info_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.fcta.info_zone_sens_levels_tte_ms[0] = das_cfg->cafm_cfg.fcta_cfg.info_zone_tte_ms;
        temp_cafs_cfg.colt_cfg.fcta.info_zone_sens_levels_tte_ms[1] = das_cfg->cafm_cfg.fcta_cfg.info_zone_tte_mid_ms;
        temp_cafs_cfg.colt_cfg.fcta.info_zone_sens_levels_tte_ms[2] = das_cfg->cafm_cfg.fcta_cfg.info_zone_tte_high_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn_zone_start_dist_cm = das_cfg->cafm_cfg.fcta_cfg.warn_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.fcta.warn_zone_size_time_ms = das_cfg->cafm_cfg.fcta_cfg.warn_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn_zone_sens_levels_tte_ms[0] = das_cfg->cafm_cfg.fcta_cfg.warn_zone_tte_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn_zone_sens_levels_tte_ms[1] = das_cfg->cafm_cfg.fcta_cfg.warn_zone_tte_mid_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn_zone_sens_levels_tte_ms[2] = das_cfg->cafm_cfg.fcta_cfg.warn_zone_tte_high_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn2_zone_start_dist_cm = das_cfg->cafm_cfg.fcta_cfg.warn2_zone_start_dist_cm;
        temp_cafs_cfg.colt_cfg.fcta.warn2_zone_size_time_ms = das_cfg->cafm_cfg.fcta_cfg.warn2_zone_size_time_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn2_zone_sens_levels_tte_ms[0] = das_cfg->cafm_cfg.fcta_cfg.warn2_zone_sens_levels_tte_low_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn2_zone_sens_levels_tte_ms[1] = das_cfg->cafm_cfg.fcta_cfg.warn2_zone_sens_levels_tte_mid_ms;
        temp_cafs_cfg.colt_cfg.fcta.warn2_zone_sens_levels_tte_ms[2] = das_cfg->cafm_cfg.fcta_cfg.warn2_zone_sens_levels_tte_high_ms;
        temp_cafs_cfg.colt_cfg.fcta.activation_speed_min_kph = das_cfg->cafm_cfg.fcta_cfg.activation_speed_min_kph;
        temp_cafs_cfg.colt_cfg.fcta.activation_speed_max_kph = das_cfg->cafm_cfg.fcta_cfg.activation_speed_max_kph;
        temp_cafs_cfg.colt_cfg.fcta.distance_behind_bumper_cm = das_cfg->cafm_cfg.fcta_cfg.distance_behind_bumper_cm;
        temp_cafs_cfg.colt_cfg.fcta.target_speed_max_kph = das_cfg->cafm_cfg.fcta_cfg.target_speed_max_kph;
        temp_cafs_cfg.colt_cfg.fcta.pd_speed_min_kph = das_cfg->cafm_cfg.fcta_cfg.pd_speed_min_kph;
        temp_cafs_cfg.colt_cfg.fcta.cta_tolerance_angle_deg = das_cfg->cafm_cfg.fcta_cfg.cta_tolerance_angle_deg;
#   endif // (F_DAS_CAFS_FCTA_1 == F_DAS_ON)

#endif // ((F_DAS_CAFS_AEB_1 == F_DAS_ON) || (F_DAS_CAFS_RCTA_1 == F_DAS_ON) || (F_DAS_CAFS_FCTA_1 == F_DAS_ON))
#if (F_DAS_CAFS_RCWA_1 == F_DAS_ON)
        temp_cafs_cfg.rcwm_cfg.ttc_lvl1_thrs_msec = das_cfg->cafm_cfg.rcwm_cfg.ttc_lvl1_thrs_ms;
        temp_cafs_cfg.rcwm_cfg.ttc_lvl2_thrs_msec = das_cfg->cafm_cfg.rcwm_cfg.ttc_lvl2_thrs_ms;
        // temp_cafs_cfg.rcwm_cfg.rel_vel_lvl1_thrs_min_cmps = das_cfg->cafm_cfg.rcwm_cfg.rel_vel_min_lvl1_thrs_ttc_trans_cmps;
        // temp_cafs_cfg.rcwm_cfg.rel_vel_lvl1_thrs_max_cmps = das_cfg->cafm_cfg.rcwm_cfg.rel_vel_max_lvl1_thrs_ttc_trans_cmps;
        // temp_cafs_cfg.rcwm_cfg.rel_vel_cutoff_thrs_ttc_transition_cmps = das_cfg->cafm_cfg.rcwm_cfg.rel_vel_cutoff_lvl2_thrs_ttc_trans_cmps;
#endif
#if (F_DAS_CAFS_LCAS_1 == F_DAS_ON)
        temp_cafs_cfg.lcas_cfg.LcasCvwTtcThresholdMs = das_cfg->cafm_cfg.cvw_cfg.ttc_warn_alert_ms;
        temp_cafs_cfg.lcas_cfg.LcasCvwTtcThreshCityModeMs = das_cfg->cafm_cfg.cvw_cfg.ttc_city_warn_alert_ms;
        temp_cafs_cfg.lcas_cfg.LcasCvwMinCurveRadiusCm = das_cfg->cafm_cfg.cvw_cfg.cvw_min_curve_radius_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMinRangeLongitudinalCm = das_cfg->cafm_cfg.bsd_cfg.dist_eyellipse_to_rear_axle_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMaxRangeLateralCm = das_cfg->cafm_cfg.bsd_cfg.warn_zone_lat_max_range_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMaxRangeLateralHystCm = das_cfg->cafm_cfg.bsd_cfg.warn_zone_lat_max_hyst_range_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMinTargetSpeedCmps = das_cfg->cafm_cfg.bsd_cfg.min_target_speed_cmps;
        temp_cafs_cfg.lcas_cfg.LcasBswMinCurveRadiusCm = das_cfg->cafm_cfg.bsd_cfg.bsd_min_curve_radius_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMinRangeLongitudinalHystCm = das_cfg->cafm_cfg.bsd_cfg.warn_zone_long_min_hyst_range_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMinRangeLateralHystCm = das_cfg->cafm_cfg.bsd_cfg.warn_zone_lat_min_hyst_range_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMaxRangeLongitudinalHystCm = das_cfg->cafm_cfg.bsd_cfg.warn_zone_long_max_hyst_range_cm;
        temp_cafs_cfg.lcas_cfg.LcasBswMaxRelSpeedCmps = -((si16)(das_cfg->cafm_cfg.bsd_cfg.rel_vel_threshold_sys_overtake_cmps));


#endif
#if (F_DAS_CAFS_DOWS_1 == F_DAS_ON)
        temp_cafs_cfg.dows_cfg.DowsTtcThresholdActMs = das_cfg->cafm_cfg.dows_cfg.ttc_warn_alert_ms;
        temp_cafs_cfg.dows_cfg.DowsMaxOrientThrsMrad = (u16)(MTLI_ConvDegToRad(das_cfg->cafm_cfg.dows_cfg.target_delta_orient_valid_u16f) * 1000.0f);
        temp_cafs_cfg.dows_cfg.DowsMinPDSpeedActCmps = das_cfg->cafm_cfg.dows_cfg.min_pd_speed_act_cmps;
        temp_cafs_cfg.dows_cfg.DowsMaxTargetSpeedCmps = das_cfg->cafm_cfg.dows_cfg.target_max_valid_speed_cmps;
        temp_cafs_cfg.dows_cfg.DowsMaxRangeLatWarnMustCm  = (u16)((f32)(veh_geo_for_cafc.width_mm)*MTLI_MM_TO_CM_F32*0.5F) + das_cfg->cafm_cfg.dows_cfg.warnzone_max_lat_range_cm;
        temp_cafs_cfg.dows_cfg.DowsRearBoundLongWarnMustCm  = -((si16)((f32)(veh_geo_for_cafc.rear_axle_to_rear_mm)*MTLI_MM_TO_CM_F32) + (si16)(das_cfg->cafm_cfg.dows_cfg.warnzone_max_rear_range_cm));
        temp_cafs_cfg.dows_cfg.DowsFrontLimLongCollMustCm  = das_cfg->cafm_cfg.dows_cfg.collisionzone_front_limit_cm;
        temp_cafs_cfg.dows_cfg.DowsMaxRangeLatWarnHystCm  = (u16)((f32)(veh_geo_for_cafc.width_mm)*MTLI_MM_TO_CM_F32*0.5F) + das_cfg->cafm_cfg.dows_cfg.max_hyst_lat_range_cm;
        temp_cafs_cfg.dows_cfg.DowsTtcThreshold_lvl2Ms = das_cfg->cafm_cfg.dows_cfg.ttc_lvl2_alert_ms;
        temp_cafs_cfg.dows_cfg.DowsMaxSpeedActCmps = das_cfg->cafm_cfg.dows_cfg.min_speed_act_cmps ;
        

#endif

#if (F_DAS_CAFS_MOIS_1 == F_DAS_ON)
        temp_cafs_cfg.mois_cfg.ego.ttc_movingOff_ms = das_cfg->cafm_cfg.mois_cfg.ttc_warning_1_ms;
        temp_cafs_cfg.mois_cfg.ego.ttc_lowSpeed_ms = das_cfg->cafm_cfg.mois_cfg.ttc_warning_2_ms;
        temp_cafs_cfg.mois_cfg.ego.mois_parameters.moving_off_zone_x_max_cm = (f32)das_cfg->cafm_cfg.mois_cfg.moving_off_zone_x_max_cm;
        temp_cafs_cfg.mois_cfg.ego.mois_parameters.mois_zone_lowspeed_length_cm = (f32)das_cfg->cafm_cfg.mois_cfg.mois_zone_lowspeed_length_cm;
        temp_cafs_cfg.mois_cfg.ego.mois_parameters.moving_off_zone_dl_cm = (f32)das_cfg->cafm_cfg.mois_cfg.moving_off_zone_dl_cm;
#endif

#if (F_DAS_CAFS_BSIS_MOIS_1 == F_DAS_ON)
        temp_cafs_cfg.bsis_cfg.ttc_cross_3_ms = das_cfg->cafm_cfg.bsis_cfg.ttc_cross_3_ms;
        temp_cafs_cfg.bsis_cfg.ttc_cross_4_ms = das_cfg->cafm_cfg.bsis_cfg.ttc_cross_4_ms;
        temp_cafs_cfg.bsis_cfg.ttc_warning_1_ms = das_cfg->cafm_cfg.bsis_cfg.ttc_warning_1_ms;
        temp_cafs_cfg.bsis_cfg.ttc_warning_2_ms = das_cfg->cafm_cfg.bsis_cfg.ttc_warning_2_ms;
        temp_cafs_cfg.bsis_cfg.zone_1_start_delta_dist_cm = das_cfg->cafm_cfg.bsis_cfg.zone_1_start_delta_dist_cm;
        temp_cafs_cfg.bsis_cfg.zone_1_end_delta_dist_cm = das_cfg->cafm_cfg.bsis_cfg.zone_1_end_delta_dist_cm;
        temp_cafs_cfg.bsis_cfg.zone2_x_min_cm = das_cfg->cafm_cfg.bsis_cfg.zone_2_x_min_cm;
        temp_cafs_cfg.bsis_cfg.zone2_x_max_cm = das_cfg->cafm_cfg.bsis_cfg.zone_2_x_max_cm;
        temp_cafs_cfg.bsis_cfg.zone1_width_mm = das_cfg->cafm_cfg.bsis_cfg.zone1_width_mm;
        temp_cafs_cfg.bsis_cfg.zone3_width_mm = das_cfg->cafm_cfg.bsis_cfg.zone3_width_mm;
        temp_cafs_cfg.bsis_cfg.zone1_dl_mm = das_cfg->cafm_cfg.bsis_cfg.zone1_dl_mm;
        temp_cafs_cfg.bsis_cfg.zone3_dl_mm = das_cfg->cafm_cfg.bsis_cfg.zone3_dl_mm;
        temp_cafs_cfg.bsis_cfg.v_ego_min_kmh = das_cfg->cafm_cfg.bsis_cfg.v_ego_min_kmh;
        temp_cafs_cfg.bsis_cfg.v_ego_max_kmh = das_cfg->cafm_cfg.bsis_cfg.v_ego_max_kmh;
        temp_cafs_cfg.bsis_cfg.v_target_min_kmh = das_cfg->cafm_cfg.bsis_cfg.v_target_min_kmh;
        temp_cafs_cfg.bsis_cfg.v_target_max_kmh = das_cfg->cafm_cfg.bsis_cfg.v_target_max_kmh;
        temp_cafs_cfg.bsis_cfg.vehicle_category = (enum BSIS_vehicle_category_E)das_cfg->cafm_cfg.bsis_cfg.vehicle_category;
        temp_cafs_cfg.bsis_cfg.zone1_x_min_cm = das_cfg->cafm_cfg.bsis_cfg.zone1_x_min_cm;
        temp_cafs_cfg.bsis_cfg.zone1_x_max_cm = das_cfg->cafm_cfg.bsis_cfg.zone1_x_max_cm;


#endif

        CAFM_SetCfg(&temp_cafs_cfg);

        CAFM_Init();
        ret_val = (bool_T)(CAFM_GetState() != DAPM_STATE_ERROR);
        CAFM_GetStateData(&st_dapm_tsk_master_states[DAPM_BL_DAPM_CAF]);
    }
# endif /* (F_DAS_CAFS_PLATFORM_1 == F_DAS_ON) */

# if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    if ((ret_val != FALSE) && ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN))
    {
        ret_val = InitAdsp(&das_cfg->dapm_cfg, dadi_cfg, &das_cfg->odom_cfg);
        //ADSM_GetStateData(&st_dapm_tsk_master_states[DAPM_BL_DAPM_ADS]);
    }
# endif
#endif /* (F_DPL_DAS_FUN == F_DAS_ON) */

#if ((F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON) && (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON))
    if ((ret_val != FALSE) && ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT))
    {
        ret_val = DAPM_VctSetCfg(&das_cfg->vctm_cfg, &das_cfg->odom_cfg,
                                 &das_cfg->iebm_cfg,
                                 &das_cfg->dapm_cfg);
        st_dapm_tsk_master_states[DAPM_BL_DAPM_VCT] = *DAPM_VctGetStateData();
        if (ret_val != FALSE)
        {
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_VCT] = TRUE;
        }
    }
#endif
#if ((F_DPL_DAS_BSD == F_DAS_ON) && (F_DAS_BSD_1 == F_DAS_ON))
    if ((ret_val != FALSE) && ((exec_bitmask & (u32)DAPM_EXEC_DAPM_BSD) == (u32)DAPM_EXEC_DAPM_BSD))
    {
        ret_val = DAPM_BsdSetCfg(&das_cfg->dsfm_cfg, &das_cfg->dapm_cfg);
        st_dapm_tsk_master_states[DAPM_BL_DAPM_BSD] = *DAPM_BsdGetStateData();
        if (ret_val != FALSE)
        {
            st_dapm_tsk_intern_data.config_block[DAPM_BL_DAPM_BSD] = TRUE;
        }
    }
#endif
    return ret_val;
}

bool_T DAPM_IsSafetyFaultDetected(u32 exec_bitmask)
{
    bool_T result = FALSE;
    bool_T temp_uls_is_safety_fault_detect = FALSE;
    bool_T temp_fun_is_safety_fault_detect = FALSE;
    bool_T temp_vct_is_safety_fault_detect = FALSE;
    bool_T temp_is_called = FALSE;


    if ((exec_bitmask & DAPM_EXEC_DAPM_ULS) == DAPM_EXEC_DAPM_ULS)
    {
#if (F_DPL_DAS_ULS == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON)
        temp_is_called = TRUE;
        temp_uls_is_safety_fault_detect = DAPM_UlsIsSafetyFaultDetected();
#endif
    }

    if ((exec_bitmask & DAPM_EXEC_DAPM_FUN) == DAPM_EXEC_DAPM_FUN)
    {
#if (F_DPL_DAS_FUN == F_DAS_ON) && (F_DAS_FUN_1 == F_DAS_ON)
        temp_is_called = TRUE;
        temp_fun_is_safety_fault_detect = DAPM_FunIsSafetyFaultDetected();
#endif
    }

    if ((exec_bitmask & (u32)DAPM_EXEC_DAPM_VCT) == (u32)DAPM_EXEC_DAPM_VCT)
    {
#if (F_DPL_DAS_VCT == F_DAS_ON) && (F_DAS_VCT_1 == F_DAS_ON)
        temp_is_called = TRUE;
        temp_vct_is_safety_fault_detect = DAPM_VctIsSafetyFaultDetected();
#endif
    }

    /* SM_DAPM_Is_Safety_Fault_Detected_Selection_Valid (SM_62) */
    if (temp_is_called == FALSE)
    {
        result = TRUE;
    }
    else
    {
        result = temp_uls_is_safety_fault_detect ||
                 temp_fun_is_safety_fault_detect ||
                 temp_vct_is_safety_fault_detect;
    }

    return result;
}

