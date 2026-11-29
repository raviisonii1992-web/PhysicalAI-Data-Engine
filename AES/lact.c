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
 * \file lact.c
 * \ingroup LACT
 * \brief LAteral ConTroller for steering torque and wheel angle control for LCS
 * LKA and ELKA functions
 *
 * Architect: Dominik Lenk
 * Owner: Gerald Koudijs
 *
 */


 /******************************************************************************/
 /*                Inclusion of necessary DSTD headers                         */
 /******************************************************************************/
#include "dstdint.h"
#include "dstring.h"
#include "dstdbool.h"
#include "dfloat.h"
#include "tmp_pdf.h"

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "lact.h"
#include "lact_internal.h"
#include "LACT_Model.h"
#ifdef XLACT_DBG_ENABLE
#    include "lact_dbg.h"
#endif /* XLACT_DBG_ENABLE */
#include "lact_nvm.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "errt.h"
#include "casp_gen.h"
#include "mtlisiconv.h"
#include "mtlifloat.h"
#include "mtli.h"

/**
 * \addtogroup LACT
 * \{
 */
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/* Number of breakpoints for speed based lookup */
#define LACT_N_SPEED_BP             (10U)
#define LACT_N_LAT_SPEED_BP         (3U)
#define LACT_N_SW_TORQUE_BP         (10U)
#define LACT_N_POS_RATIO_BP         (4U)

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/

/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
struct lact_data_S
{
    /**
     * worker configuration
     */
    struct LACT_cfg_S config;
    /**
     * non-volatile data
     */
    struct LACT_nv_data_S nv_data;
    /**
     * status of worker
     */
    enum CASP_status_code_E status;
    /**
     * error code of worker
     */
    enum CASP_error_code_E error;
    /**
     * counter for output of worker
     */
    u8 update_count;
    /**
     * flag indicating if variant configuration is set or not
     */
    bool_T var_config_is_set;
    /**
     * flag indicating if worker configuration is set or not
     */
    bool_T config_is_set;
    /**
     * flag indicating if non volatile configuration is set or not
     */
    bool_T nv_data_is_set;
    /**
     * Start up completed flag
     */
    bool_T is_startup_complete;
#ifdef XLACT_DBG_ENABLE
    /**
    * debug_data
    */
    struct LACT_dbg_data_S lact_dbg_data;
#endif

};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/


/**
 * \brief The internal data
 * Collection of all data to be stored in static memory.
 * All static data of the worker shall be part of this struct.
 */
static struct lact_data_S g_lact;
/* Config pointers for autocode */
const struct LACT_cfg_S* gp_lact_cfg = &g_lact.config;
const struct CASP_variant_cfg_S* gp_lact_var_config;
const struct CASP_lat_status_S *gp_lact_lat_status;
const struct CASP_host_state_base_S *gp_lact_host_state_base;
const struct CASP_road_angle_estimation_S *gp_lact_road_angle_estimation;
const struct LACT_nv_data_S *gp_lact_nv_data;
struct CASP_lat_control_S *gp_lact_lat_control;
struct LACT_dbg_data_S *gp_lact_dbg_data;

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
/**
 * \brief Returns the default configuration.
 *
 * \param[inout] p_config: Pointer to component configuration structure.
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 537}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void GetDefaultConfig(struct LACT_cfg_S *p_config);

/**
 * \brief Returns the default non-volatile memory values.
 *
 * \param[out] p_nv_data: Pointer to the non-volatile data structure.
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 541}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void GetDefaultNvData(struct LACT_nv_data_S* p_nv_data);

/**
 * \brief Test if the given non-volatile memory config parameters are valid.
 *
 * For each non volatile data a range check is executed.
 *
 * \param[in] p_nv_data: Pointer to the non-volatile config structure.
 * \return TRUE if nv_config is valid, else FALSE.
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 543}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static bool_T IsNvDataValid(const struct LACT_nv_data_S* p_nv_data);

/**
 * \brief Sets all available output to invalid.
 *
 * The valid flag of all outputs is set to FALSE if the specific output is not a NULL pointer.
 * \param[inout] p_output: Output of the worker
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 551}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void SetOutputInvalid(const struct LACT_output_S *p_output);

/**
 * \brief Main entry point for the output calculation.
 *
 * A null pointer check is performed for all non feedback inputs. If this fails error code CASP_EC_INPUT_NULL is set.
 * Then the calculation of the output is started.
 *
 * \param[in] p_input: The worker input
 * \param[out] p_output: The worker output
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 551}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 553}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 554}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 556}
 *
 * \verification
 * \vrevw
 * \vunit
 */
static void Process(const struct LACT_input_S *p_input,
                    const struct LACT_output_S *p_output);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

static void GetDefaultConfig(struct LACT_cfg_S *p_config)
{
    struct LACT_cfg_S temp_cfg = LACT_CFG_S_DEF;
    *p_config = temp_cfg;
}

static void GetDefaultNvData(struct LACT_nv_data_S* p_nv_data)
{
        p_nv_data->lact_lc_init_integrator = g_lact.config.lc_int_init_val_rad;
}

static bool_T IsNvDataValid(const struct LACT_nv_data_S* p_nv_data)
{
    bool_T nv_data_valid = FALSE;

#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
    if (g_lact.config_is_set)
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage restore
#endif
    {
        if ( (MTLI_AbsF32(p_nv_data->lact_lc_init_integrator) * MTLI_RAD_TO_MRAD_F32) <= (f32)g_lact.config.lc_int_max_mrad)
        {
            nv_data_valid = TRUE;
        }
    }

    return nv_data_valid;
}

static void SetOutputInvalid(const struct LACT_output_S *p_output)
{
    if (NULL != p_output->lat_control)
    {
        p_output->lat_control->valid = FALSE;
    }
}

static void Process(const struct LACT_input_S *p_input,
                    const struct LACT_output_S *p_output)
{
    if ( !g_lact.is_startup_complete
         && ( (NULL == p_input->lat_status) || !p_input->lat_status->valid
              || (NULL == p_input->road_angle_estimation) || !p_input->road_angle_estimation->valid
              || (NULL == p_input->host_state_gen) || !p_input->host_state_gen->valid)
        )
    {
        p_output->lat_control->valid = TRUE;
        p_output->lat_control->update_count = g_lact.update_count;
        if ((NULL != p_input->host_state_gen) && (TRUE == p_input->host_state_gen->valid))
        {
            p_output->lat_control->timestamp_us = p_input->host_state_gen->timestamp_us;
        }
        else
        {
            p_output->lat_control->timestamp_us = 0U;
        }
        p_output->lat_control->lateral_torque_request_mnm = 0;
        p_output->lat_control->steering_control_factor = 0U;
        p_output->lat_control->steering_whl_ang_req_100thdeg = 0;

        g_lact.error = CASP_EC_INPUT_INVALID;
    }
    else if (   (p_input->lat_status != NULL)
             && (p_input->road_angle_estimation != NULL)
             && (p_input->host_state_gen != NULL))
    {
        /* update lact model */
        gp_lact_road_angle_estimation = p_input->road_angle_estimation;
        gp_lact_host_state_base = p_input->host_state_gen;
        gp_lact_lat_status = p_input->lat_status;
        gp_lact_lat_control = p_output->lat_control;

        LACT_Model_step();

        p_output->lat_control->update_count = g_lact.update_count;
        p_output->lat_control->timestamp_us = p_input->host_state_gen->timestamp_us;

        /* set error code */
        if ((!p_input->host_state_gen->valid) ||
            (!p_input->road_angle_estimation->valid) ||
            (!p_input->lat_status->valid))
        {
            g_lact.error = CASP_EC_INPUT_INVALID; /* output only invalid when a input is invalid */
        }
        
        /* set error code output invalid if the model ouputs invalid output */
        if (!p_output->lat_control->valid)
        {
            g_lact.error = CASP_EC_OUTPUT_INVALID;
        }

         g_lact.is_startup_complete = TRUE;
    }
    else
    {
        g_lact.error = CASP_EC_INPUT_NULL;
        /* the output is marked as invalid already at the beginning of LACT_Update() */
        XLACT_ERRT(NULL != p_input->road_angle_estimation, ERRT_HIGH);
        XLACT_ERRT(NULL != p_input->host_state_gen, ERRT_HIGH);
        XLACT_ERRT(NULL != p_input->lat_status, ERRT_HIGH);
    }
}

/**
 * \brief Reads the integrator value and stored in in the NVM.
 *
 * Called in the generated code for NVM storage.
 * \param[in] integrator_val: inegrator value to be stored in the NVM
 *
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 542}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void LACT_store_nvm_data(f32  integrator_val)
{
    g_lact.nv_data.lact_lc_init_integrator = integrator_val;
    XLACT_StoreNonVolatileData((const void*)&g_lact.nv_data, MWCR_WRID_LACT);
}


/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 531}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 533}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void LACT_Init(void)
{
    /* Reset that worker configurations were set. */
    g_lact.config_is_set = FALSE;
    g_lact.var_config_is_set = FALSE;
    g_lact.nv_data_is_set = FALSE;

    g_lact.status = CASP_SC_ERROR;
    g_lact.error = CASP_EC_SETUP_INCOMPLETE;
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 535}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T LACT_SetVariantConfig(const struct CASP_variant_cfg_S* p_config)
{
    bool_T ret_val = FALSE;

    if (NULL != p_config)
    {
        /* Store only the pointer for saving resources. Global pointer needed for MBD components. */
        gp_lact_var_config = p_config;
        g_lact.var_config_is_set = TRUE;
        ret_val = TRUE;
    }
    else
    {
        XLACT_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 538}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void LACT_GetConfig(struct LACT_cfg_S* p_config)
{
    if (NULL != p_config)
    {
        if (g_lact.config_is_set)
        {
            /* there is already a valid config, return it */
            *p_config = g_lact.config;
        }
        else
        {
            /* Return default config */
            GetDefaultConfig(p_config);
        }
    }
    else
    {
        XLACT_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 539}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T LACT_SetConfig(const struct LACT_cfg_S* p_config)
{
    bool_T config_valid = FALSE;

    if (NULL != p_config)
    {
        g_lact.config = *p_config;
        g_lact.config_is_set = TRUE;
        config_valid = TRUE;
    }
    else
    {
        XLACT_ERRT(FALSE, ERRT_HIGH);
    }

    return config_valid;
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 543}
 *
 * \verification
 * \vrevw
 * \vunit
 */
bool_T LACT_SetNonVolatileData(const struct LACT_nv_data_S* p_nv_data, bool_T valid)
{
    bool_T ret_val = FALSE;

    if (NULL != p_nv_data)
    {
        if (g_lact.config_is_set && g_lact.var_config_is_set)
        {
            if (!valid || !IsNvDataValid(p_nv_data))
            {
                ret_val = !valid;

                /* throw error if nv data is not valid (range check) */
                XLACT_ERRT(ret_val, ERRT_HIGH);

                /* if no nv data is stored, retrieve default one */
                if (!g_lact.nv_data_is_set)
                {
                    /* Load default nv data values. */
                    GetDefaultNvData(&g_lact.nv_data);
                    g_lact.nv_data_is_set = TRUE;

                    /* Request to store the default nv_data into nvm. */
                    XLACT_StoreNonVolatileData((const void*)&g_lact.nv_data, MWCR_WRID_LACT);
                }
            }
            else
            {
                /* save valid nvm data */
                ret_val = TRUE;
                g_lact.nv_data = *p_nv_data;
                g_lact.nv_data_is_set = TRUE;
            }
        }
        else
        {
            /* configuration is required to receive default nv data */
            XLACT_ERRT(FALSE, ERRT_HIGH);
            ret_val = FALSE;
        }
    }
    else
    {
        XLACT_ERRT(FALSE, ERRT_HIGH);
    }

    return ret_val;
}


/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 545}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 546}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void LACT_Reset(void)
{
    if (   (g_lact.var_config_is_set)
        && (g_lact.config_is_set)
        && (g_lact.nv_data_is_set)
        )
    {
        g_lact.update_count = 0U;
        /* initialize model */
        LACT_Model_initialize();

        gp_lact_nv_data = &g_lact.nv_data;
#ifdef XLACT_DBG_ENABLE
        gp_lact_dbg_data = &g_lact.lact_dbg_data;
#endif


        g_lact.status = CASP_SC_STANDBY;
        g_lact.error = CASP_EC_NONE;

        g_lact.is_startup_complete = FALSE;

    }
    else
    {
        g_lact.status = CASP_SC_ERROR;
        g_lact.error = CASP_EC_CONFIG_INVALID;
    }
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 551}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 555}
 *
 * \verification
 * \vrevw
 * \vunit
 */
void LACT_Update(const struct LACT_input_S input,
                 struct LACT_output_S output)
{
    /* invalidate all output */
    SetOutputInvalid(&output);

    if (CASP_SC_STANDBY == g_lact.status)
    {
        /* check all outputs */
        if (NULL != output.lat_control)
        {
            g_lact.status = CASP_SC_UPDATING;

            Process(&input, &output);
            ++g_lact.update_count;

            /* reset status to stand-by */
            g_lact.status = CASP_SC_STANDBY;
        }
        else
        {
            g_lact.error = CASP_EC_OUTPUT_NULL;
            g_lact.status = CASP_SC_ERROR;
            XLACT_ERRT(NULL != output.lat_control, ERRT_HIGH);
        }
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save off
#endif
    else if (CASP_SC_ERROR != g_lact.status)
    {
        /* COVERAGE */
        /* it is not expected to have parallel execution */
        g_lact.error = CASP_EC_NOT_IN_STANDBY;
        g_lact.status = CASP_SC_ERROR;
    }
#if defined(_BullseyeCoverage) && _BullseyeCoverage
#pragma BullseyeCoverage save on
#endif
    else
    {
        /* keep old error code */
    }
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 548}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_status_code_E LACT_GetState(void)
{
    return g_lact.status;
}

/**
 * \requirements
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 530}
 * \req{30190_SWReqSpec_ADSP_Motion_Control, 549}
 *
 * \verification
 * \vrevw
 * \vunit
 */
enum CASP_error_code_E LACT_GetError(void)
{
    enum CASP_error_code_E ret_val = g_lact.error;

    if (CASP_SC_ERROR != g_lact.status)
    {
        /* Reset error code to none after reading. Error is not permanent. */
        g_lact.error = CASP_EC_NONE;
    }

    return ret_val;
}

#ifdef XLACT_DBG_ENABLE
void LACT_GetDebugData(struct LACT_dbg_data_S* p_dbg_data)
{
    if (NULL != p_dbg_data)
    {
        *p_dbg_data = g_lact.lact_dbg_data;
    }
    else
    {
        XLACT_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif

/**
 * end of doxygen command ingroup
 * \}
 */
