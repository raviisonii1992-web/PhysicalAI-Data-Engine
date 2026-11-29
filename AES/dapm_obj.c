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

/** \file DAPM_OBJ.C
 *
 * \brief integrates the OBJD subsystem into DAPM.
 *
 * %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> Thorsten Seifert, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PUDT%                </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> TARGET:    </td> <td> All                             </td></tr>
 * </table>
 */

/******************************************************************************/
/*              Include of common and project definitions header              */
/******************************************************************************/
#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "dassert.h"
#include "tmp_pdf.h"

#if (F_DAS_FUN_1 == F_DAS_ON)
#include "dapm_fun.h"
#endif

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
# include "dapm_obj.h"
#endif

#if(F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
#  include "dapm_uls_typ.h"
#endif

#ifndef I_DAPM_SDF_H
#   error dapm_sdf.h must be included in tmp_pdf.h
#endif

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
# if (A_DAS_MAX_NUM_STATIC_POINTS < 150)
#  error For parking systems, it is not possible to set A_DAS_MAX_NUM_STATIC_POINTS to less than 150.
# endif
#endif

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "dapm_obj.h"
#include "dapm_svc.h"
#include "dapm_typ.h"
#include "dapm_cfg.h"

#include "mtlifloat.h"

#if(F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# include "ooca.h"
# include "serl_dstd.h"
# include "serl_odo_data_ids.h"
# include "serl_odo_oocc.h"
# if (F_DAS_WCCA_1 == F_DAS_ON)
#  include "serl_odo_oocc_wcca_nvm.h"
# endif
# if (F_DAS_SWOF_1 == F_DAS_ON)
#  include "serl_odo_oocc_swof_nvm.h"
# endif
#endif

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
#  include "odom.h"
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
#  include "odom_ext.h"
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
#  include "objc_kol.h"
#endif

#include "serl_dstd.h"
/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "objm.h"
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
#include "objm_slm.h"
#endif /* (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON) */
#if (F_DAS_MAP_LOC_FUSION_1 == F_DAS_ON)
#  include "objm_vloc.h"
#endif
#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
# include "objc_ops.h"
#endif
#include "errt.h"
#include "capp.h"
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
#    include "rutm.h"
#endif
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/

/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/**
 * defines the static data of the mini DAPM dapm_obj.
 */
struct loc_dapm_obj_intern_data_S
{
#if ((F_DAS_ERRT_1 == F_DAS_ON) && (F_DAS_FUN_1 != F_DAS_ON))
    struct DAPM_svc_errt_data_S errt_data;
#endif
#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# if(F_DAS_SWOF_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_swof;
#endif
#if (F_DAS_WCCA_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_wcca;
# endif
#endif /* (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    enum DAPM_odom_mode_E ext_or_int_odom;
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    enum CAPP_state_E odom_state;
    enum CAPP_error_code_E odom_err_code;
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_input_S odoc_in;
# if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    struct ODOC_input_S odoc_in_original;
# endif
    struct ODOM_data_S odom_instance;
    struct ODOM_cfg_S odom_cfg_instance;
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_ext_input_S odoc_ext_in;
    struct ODOM_ext_data_S odom_ext_instance;
    struct ODOM_ext_cfg_S odom_ext_cfg_instance;
#endif
    enum DAPM_active_maneuver_E last_active_maneuver;
    struct DAPM_obj_state_data_S objd_state_data;
    struct OBJM_input_S input_objm;             /**< holds the OBJD input data statically for XCP diagnostics. */

#if (((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)) && (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
    u8 cyc_count_uls_out_fun_in_old;
    u8 num_cycles_wo_data;
#endif

#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
    /**
     * Driven distance since last trajectory pt creation and bool to denote if the car has driven.
     * Information needed to request SLAM to add trajectory points.
     */
    u32 driven_dist_mm;
    bool_T has_driven_dist;
#endif

    bool_T clear_map_request;
};


/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

/** holds the mini DAPMs internal static data. */
static struct loc_dapm_obj_intern_data_S st_dapm_obj_intern_data;

#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
static u8 s_oops_nvm_data[OOPS_NVM_BUFFER_SIZE];
static u8 s_oops_nvm_data_size = 0;
static bool_T s_oops_nvm_data_valid = FALSE;
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
static struct ODOC_output_S* st_odom_instance_output = &st_dapm_obj_intern_data.odom_ext_instance.output;
static const struct ODOC_common_input_S* st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_ext_in.common_input;
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
static struct ODOC_output_S* const st_odom_instance_output = &st_dapm_obj_intern_data.odom_instance.output;
static const struct ODOC_common_input_S* const st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_in.common_input;
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
static struct ODOC_output_S* const st_odom_instance_output = &st_dapm_obj_intern_data.odom_ext_instance.output;
static const struct ODOC_common_input_S* const st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_ext_in.common_input;
#endif
/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static void UpdateDapmObj(const struct DAPM_obj_input_S *dapm_obj_input);
static bool_T InternalObjSetCfg(const struct DAPM_objm_cfg_S *p_objd_cfg,
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                      const struct DAPM_odom_cfg_S *p_odot_cfg,
                      const struct ODOC_vehicle_config_S *p_odom_cfg_instance,
                      const struct ODOC_cfg_str_steer_table_S* p_odm_str_cfg,
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                      const struct ODOC_vehicle_ext_config_S *p_odom_ext_cfg_instance,
#endif
                      const struct DAPM_dapm_cfg_S *p_dapm_cfg);
static bool_T InitObjd(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_objm_cfg_S *p_dapm_objm_cfg
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                    , const struct DAPM_odom_cfg_S *p_odot_cfg
#endif
#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
                   ,const struct LOHA_cfg_S* const p_loha_cfg
#endif
                    );
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
#if (F_DAS_SECTOR_1 == F_DAS_ON)
//static void CheckAndResetSidesAndRear(const struct internal_obj_input_S *objd_input,
//                                      const struct DAPM_obj_update_S *objd_update_data,
//                                      struct OBJM_ctrl_logic_S* const objd_ctrl_data);
#endif
#endif

static void UpdateObjd(const struct DAPM_obj_input_S *objd_input);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON && F_DAS_WCCA_1 == F_DAS_ON)
static void FillWccaCfg(struct OOCA_cfg_wcca_S *wcca_cfg, const struct DAPM_odom_cfg_S *odom_cfg,
        const struct DAPM_dapm_cfg_S *dapm_cfg)
{
    wcca_cfg->cfg_avg.cnt_wheel_circum_max = odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.cnt_wheel_circum_max;
    wcca_cfg->cfg_avg.cnt_wheel_circum_min = odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.cnt_wheel_circum_min;
    wcca_cfg->cfg_avg.min_wheel_circum_deviation_mm =
            odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.min_wheel_circum_deviation_mm;
    wcca_cfg->cfg_avg.req_cnt_reset = odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.req_cnt_reset;
    wcca_cfg->cfg_avg.req_diff_reset_mm = odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.req_diff_reset_mm;
    wcca_cfg->cfg_avg.safety_10thpercent = odom_cfg->ooca_cfg.wcca_cfg.cfg_avg.safety_10thpercent;
    wcca_cfg->cfg_x1.max_speed_100th_kph = odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.max_speed_kmh * 100U;
    wcca_cfg->cfg_x1.max_value = odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.max_value;
    wcca_cfg->cfg_x1.max_wheel_angle_grad = odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.max_wheel_angle_grad;
    wcca_cfg->cfg_x1.max_yaw_rate_grad = odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.max_yaw_rate_grad;
    wcca_cfg->cfg_x1.min_driven_way_mm =
            (u32) odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.min_driven_way_m * 1000U;
    wcca_cfg->cfg_x1.min_speed_100th_kph =
            (u16) odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.min_speed_kmh * 100U;
    wcca_cfg->cfg_x1.min_value = odom_cfg->ooca_cfg.wcca_cfg.cfg_x1.min_value;
    wcca_cfg->cfg_x2.calc_weighting = odom_cfg->ooca_cfg.wcca_cfg.calc_weight;
    wcca_cfg->cfg_x2.max_delta_speed_100th_m_s =
            odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.max_delta_speed_100th_m_s;
    wcca_cfg->cfg_x2.max_force_100th_m_rad_s_2 =
            odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.max_force_100th_m_rad_s_2;
    wcca_cfg->cfg_x2.max_speed_100th_kph =
            (u16) odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.max_speed_kmh * 100U;
    wcca_cfg->cfg_x2.max_value = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.max_value;
    wcca_cfg->cfg_x2.max_yaw_rate_grad = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.max_yaw_rate_grad;
    wcca_cfg->cfg_x2.min_bins = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.min_bins;
    wcca_cfg->cfg_x2.min_calc_steps = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.min_calc_steps;
    wcca_cfg->cfg_x2.min_speed_100th_kph =
            (u16) odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.min_speed_kmh * 100U;
    wcca_cfg->cfg_x2.min_value = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.min_value;
    wcca_cfg->cfg_x2.min_yaw_rate_grad = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.min_yaw_rate_grad;
    wcca_cfg->cfg_x2.speed_factor = odom_cfg->ooca_cfg.wcca_cfg.cfg_x2.speed_factor;
    wcca_cfg->default_wheel_circum_mm = dapm_cfg->vehicle_cfg.default_wheel_circ_front_mm;
    wcca_cfg->veh_config.default_wheel_circ_rear_mm =
            dapm_cfg->vehicle_cfg.default_wheel_circ_rear_mm;
    wcca_cfg->enable_average_calculation = odom_cfg->ooca_cfg.wcca_cfg.enable_avg_calc;
    wcca_cfg->max_wheel_circum_mm = odom_cfg->int_veh_cfg.max_wheel_circum_mm;
    wcca_cfg->min_wheel_circum_mm = odom_cfg->int_veh_cfg.min_wheel_circum_mm;
    wcca_cfg->track_width_offset_mm = odom_cfg->ooca_cfg.wcca_cfg.track_width_offset_mm;
    wcca_cfg->veh_config.track_width_rear_mm = dapm_cfg->vehicle_cfg.track_width_rear_mm;
}
#endif

static bool_T InitOocaAndOdot(const struct DAPM_odom_cfg_S *odom_cfg, const struct DAPM_dapm_cfg_S *dapm_cfg)
{
#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    struct OOCA_config_S temp_ooca_cfg;
#endif

    bool_T ret_val = TRUE;

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    (void) memset(&(st_dapm_obj_intern_data.odom_cfg_instance), 0, sizeof(st_dapm_obj_intern_data.odom_cfg_instance));
    DAPM_SvcFillCommonOdomCfg(&(st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg.veh_common_cfg),
            &(st_dapm_obj_intern_data.odom_cfg_instance.cast_cfg.cast_common_cfg), odom_cfg, dapm_cfg);
    DAPM_SvcFillInternalOdomCfg(&st_dapm_obj_intern_data.odom_cfg_instance, odom_cfg, dapm_cfg);
    ODOM_Init(&st_dapm_obj_intern_data.odom_instance, &st_dapm_obj_intern_data.odom_cfg_instance);
    if (st_dapm_obj_intern_data.odom_instance.state == CAPP_STATE_ERROR)
    {
        ret_val = FALSE;
    }
#endif

#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    (void) memset(&(st_dapm_obj_intern_data.odom_ext_cfg_instance), 0,
        sizeof(st_dapm_obj_intern_data.odom_ext_cfg_instance));
    DAPM_SvcFillCommonOdomCfg(&(st_dapm_obj_intern_data.odom_ext_cfg_instance.veh_cfg.veh_common_cfg),
            &(st_dapm_obj_intern_data.odom_ext_cfg_instance.cast_cfg.cast_common_cfg), odom_cfg, dapm_cfg);
    DAPM_SvcFillExternalOdomCfg(&st_dapm_obj_intern_data.odom_ext_cfg_instance, odom_cfg);
    ODOM_ExtInit(&st_dapm_obj_intern_data.odom_ext_instance, &st_dapm_obj_intern_data.odom_ext_cfg_instance);
    if (st_dapm_obj_intern_data.odom_ext_instance.state == CAPP_STATE_ERROR)
    {
        ret_val = FALSE;
    }
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_ODOM_RUNTIME);
#endif

    if (ret_val != FALSE)
    {
#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
        /*OOCA_cfg if both internal and external odometry are active the WWCA will be configured for
         * internal odometry*/
        OOCA_GetCfg(&temp_ooca_cfg);
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        /*the external odometry only support occa, only vehicle_common_config is filled*/
        (void*) memcpy(&temp_ooca_cfg.vehicle_cfg.veh_common_cfg,
                &st_dapm_obj_intern_data.odom_ext_cfg_instance.veh_cfg.veh_common_cfg,
                sizeof(temp_ooca_cfg.vehicle_cfg.veh_common_cfg));
#  endif
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
        (void) memcpy(&temp_ooca_cfg.vehicle_cfg, &st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg,
                sizeof(temp_ooca_cfg.vehicle_cfg));
#  endif
        temp_ooca_cfg.ooca_estimation_mode =
            (enum OOCA_odo_cfg_estimation_mode_E) odom_cfg->ooca_cfg.ooca_estimation_mode;

#  if (F_DAS_SWOF_1 == F_DAS_ON)
        temp_ooca_cfg.swof_cfg.min_speed_to_store_100th_kph =
                odom_cfg->ooca_cfg.swof_cfg.min_veh_speed_to_store_kmh * 100U;
        temp_ooca_cfg.swof_cfg.max_speed_to_store_100th_kph =
                odom_cfg->ooca_cfg.swof_cfg.max_veh_speed_to_store_kmh * 100U;
        temp_ooca_cfg.swof_cfg.max_steer_moment_10th_nm =
                odom_cfg->ooca_cfg.swof_cfg.max_steer_moment_10th_nm;
        temp_ooca_cfg.swof_cfg.max_wheel_angle_offset_u16f =
                odom_cfg->ooca_cfg.swof_cfg.max_wheel_angle_offset_u16f;
        temp_ooca_cfg.swof_cfg.max_wheel_angle_vel_u16f_s =
                odom_cfg->ooca_cfg.swof_cfg.max_wheel_angle_vel_u16f_s;
        temp_ooca_cfg.swof_cfg.min_delta_offset_to_store_u16f =
                odom_cfg->ooca_cfg.swof_cfg.min_delta_offset_to_store_u16f;
        temp_ooca_cfg.swof_cfg.min_speed_100th_kph =
                odom_cfg->ooca_cfg.swof_cfg.min_veh_speed_kmh * 100U;
        temp_ooca_cfg.swof_cfg.max_wheel_angle_u16f =
                odom_cfg->ooca_cfg.swof_cfg.max_wheel_angle_u16f;
#  endif

#  if (F_DAS_WCCA_1 == F_DAS_ON)
        FillWccaCfg(&temp_ooca_cfg.wcca_cfg, odom_cfg, dapm_cfg);
#  endif

        OOCA_SetCfg(&temp_ooca_cfg);
        OOCA_Init();
        if (OOCA_GetState() == CAPP_STATE_ERROR)
        {
            ret_val = FALSE;
        }
#endif
    }

    return ret_val;
}

static void UpdateOdotOoca(
    const struct DAPM_obj_input_S* dpm_obj_input)
{
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_ODOM_RUNTIME);
#endif

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    struct OOCA_input_S ooca_input;
    (void) memset(&ooca_input, 0, sizeof(ooca_input));
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if ((st_dapm_obj_intern_data.last_active_maneuver != dpm_obj_input->lsms_out_obj_in.curr_active_maneuver)
            && (st_dapm_obj_intern_data.last_active_maneuver == DAPM_AM_NONE))
    {
#    if (F_DAS_ODOMETRY_1 == F_DAS_ON)
        ODOM_ResetDrDistAgainstGear(st_odom_instance_output);
#    endif
#    if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        ODOM_ExtResetDrDistAgainstGear(st_odom_instance_output);
#    endif
    }

    st_dapm_obj_intern_data.last_active_maneuver = dpm_obj_input->lsms_out_obj_in.curr_active_maneuver;
#  endif
#endif

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.odoc_in = *dpm_obj_input->odot_in;

# if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    struct OOPS_offset_buffer_S odom_offsets;
#  if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    si32 wheel_circum_mm = 0;
#  endif

    st_dapm_obj_intern_data.odoc_in_original = *dpm_obj_input->odot_in;

    OBJC_OpsGetOdomOffsets(&odom_offsets);

    for (u8 i = 0; i < odom_offsets.offsets.num_entries; i++)
    {
        if (i < OOPS_OFFSET_MAX)
        {
            const struct OOPS_offset_entry_S* const p_entry = &odom_offsets.offsets.entries[i];
            const enum OOPS_offset_state_E state = p_entry->state;

            if ((OOPS_OFFSET_INITVAL == state) || (OOPS_OFFSET_CALIBRATED == state))
            {
                const enum OOPS_offset_type_E type = p_entry->type;
                si32 offset = p_entry->value;
                struct ODOC_common_input_S* const p_odoc_common_input = &st_dapm_obj_intern_data.odoc_in.common_input;

                if ((OOPS_OFFSET_SWOF == type) && (TRUE == p_odoc_common_input->steer_wheel_angle.valid))
                {
                    p_odoc_common_input->steer_wheel_angle.angle -= offset;
                }
                else if ((OOPS_OFFSET_YAW == type) && (TRUE == p_odoc_common_input->yaw_rate.valid))
                {
                    p_odoc_common_input->yaw_rate.yaw_rate_u16f_s -= offset;
                }
                else if ((OOPS_OFFSET_LONG_ACC == type) && (TRUE == p_odoc_common_input->accelerations.long_acc.is_valid))
                {
                    p_odoc_common_input->accelerations.long_acc.acc_mm_per_s2 -= offset;
                }
                else if ((OOPS_OFFSET_LAT_ACC == type) && (TRUE == p_odoc_common_input->accelerations.lat_acc.is_valid))
                {
                    p_odoc_common_input->accelerations.lat_acc.acc_mm_per_s2 -= offset;
                }
                else if (OOPS_WHEEL_SIZE == type)
                {
                    st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg.wheel_circum_mm = offset;
#  if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
                    wheel_circum_mm = offset;
#  endif
                }
                else
                {
                    /* Unknown offset */
                    XDAPM_OBJ_ERRT(FALSE, ERRT_HIGH);
                }
            }
        }
        else
        {
            /* Wrong index */
            XDAPM_OBJ_ERRT(FALSE, ERRT_HIGH);
        }
    }
# endif

    ODOM_Update(&st_dapm_obj_intern_data.odom_instance, &st_dapm_obj_intern_data.odom_cfg_instance, &st_dapm_obj_intern_data.odoc_in);
#endif

#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.odoc_ext_in = *dpm_obj_input->odot_ext_in;
    ODOM_ExtUpdate(&st_dapm_obj_intern_data.odom_ext_instance, &st_dapm_obj_intern_data.odom_ext_cfg_instance,
            dpm_obj_input->odot_ext_in);
#endif
#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)))
    ooca_input.wheel_angle.timestamp_512us = st_odom_instance_common_input->
            steer_wheel_angle.timestamp_2us / 256U;

#  if (F_DAS_SWOF_1 == F_DAS_ON)
    ooca_input.steering_moment_10th_nm = st_odom_instance_common_input->steering_moment.
            steering_moment_10th_nm;
#  endif

    /*ooca: fill common part*/
    ooca_input.abs_veh_speed_100th_kph =
            st_odom_instance_output->veh_speed_100thkph;
    ooca_input.wheel_angle.wheel_angle_u16f = st_odom_instance_output->front_wheel_angle_u16f;
#endif

#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && (F_DAS_WCCA_1 == F_DAS_ON))
#  if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    const struct ODOC_common_input_S* const p_original_common_input = &st_dapm_obj_intern_data.odoc_in_original.common_input;
#  else
    const struct ODOC_common_input_S* const p_original_common_input = st_odom_instance_common_input;
#  endif
    ooca_input.wcca_inp.driving_direction = st_odom_instance_output->warn_dir;
    if (p_original_common_input->brake_intervention.valid != FALSE)
    {
        ooca_input.wcca_inp.slip_detected = p_original_common_input->brake_intervention.
                is_active;
    }
    ooca_input.wcca_inp.yaw_rate = p_original_common_input->yaw_rate;
    ooca_input.wcca_inp.wheel_speeds = st_dapm_obj_intern_data.odoc_in.wheel_speeds;
#endif

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    OOCA_Update(&ooca_input);

# if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    OOCA_GetCurrentOdomCfg(&st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg);

#  if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    if (0 != wheel_circum_mm)
    {
        st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg.wheel_circum_mm = wheel_circum_mm;
    }
#  endif
# endif
# if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    OOCA_GetCurrentExtOdomCfg(&st_dapm_obj_intern_data.odom_ext_cfg_instance.veh_cfg);
# endif
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_ODOM_RUNTIME);
#endif
}

void DAPM_ObjUpdate(const struct DAPM_obj_input_S *dapm_obj_input)
{
    UpdateOdotOoca(dapm_obj_input);
    UpdateDapmObj(dapm_obj_input);
}

#if (F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
void DAPM_SetWheelCircumferenceMm(u16 circumference)
{   
    st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg.wheel_circum_mm = circumference;
}
#endif

/**
 * initializes the OBJD-subsystem and all of its submodules out of the external OBJD-configuration space.
 * \param[in] p_dapm_cfg a pointer to the buffer where the external DAPM configuration parameters are read from.
 * \param[in] p_dapm_objm_cfg a pointer to the buffer where the external OBJD configuration parameters are read from.
 * \return \li \c TRUE if OBJD was successfully initialized, \li \c FALSE otherwise.
 */
static bool_T InitObjd(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_objm_cfg_S *p_dapm_objm_cfg
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                      ,const struct DAPM_odom_cfg_S *p_odot_cfg
#endif
#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
                       ,const struct LOHA_cfg_S* const p_loha_cfg
#endif
                      )
{
    struct OBJM_cfg_S objm_cfg;

    (void) memset(&objm_cfg, 0, sizeof(struct OBJM_cfg_S));
    /* MODULE CONFIG OBJM */
    /* PMRG */
    /* get PMRG module defaults */
    OBJM_GetCfg(&objm_cfg);

    XDAPM_OBJ_ERRT(p_dapm_cfg != NULL, ERRT_ASSERT);
    XDAPM_OBJ_ERRT(p_dapm_objm_cfg != NULL, ERRT_ASSERT);

#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    XDAPM_OBJ_ERRT(p_odot_cfg != NULL, ERRT_ASSERT);
#  endif

#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    /* SENSOR CONFIG */
    DAPM_SvcFillUlfcSensorGrps(&objm_cfg.uls_sens_cfg, p_dapm_cfg);
#endif

    /* VEHICLE CONFIG */
    DAPM_SvcFillVehicleGeometry(&objm_cfg.vehicle_geometry, p_dapm_cfg);

#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    objm_cfg.sta_map_ext_cfg.submerging_zone_front_mm                = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_zone_front_cm * 10U;
    objm_cfg.sta_map_ext_cfg.submerging_zone_rear_mm                 = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_zone_rear_cm * 10U;
    objm_cfg.sta_map_ext_cfg.submerging_zone_sides_mm                = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_zone_sides_cm * 10U;
    objm_cfg.sta_map_ext_cfg.submerging_zone_corner_front_mm         = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_zone_corner_front_cm * 10U;
    objm_cfg.sta_map_ext_cfg.submerging_zone_corner_rear_mm          = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_zone_corner_rear_cm * 10U;
    objm_cfg.sta_map_ext_cfg.guard_zone_under_vehicle_mm             = (si16)p_dapm_objm_cfg->fusl_cfg.guard_zone_under_vehicle_cm * -10;
    objm_cfg.sta_map_ext_cfg.submerging_tracing_threshold_mm         = (u16)p_dapm_objm_cfg->fusl_cfg.submerging_tracing_threshold_cm * 10U;
    objm_cfg.sta_map_ext_cfg.ss_rst_time_1s                          = p_dapm_cfg->standstill_reset_time_1s;
    objm_cfg.sta_map_ext_cfg.del_submrg_pnts_stndstl                 = (bool_T) p_dapm_cfg->del_submrg_pnts_stndstl;
    objm_cfg.sta_map_ext_cfg.submering_corner_zone_offset_y_front_mm = (si16)p_dapm_objm_cfg->fusl_cfg.submering_corner_zone_offset_y_front_cm *10;
    objm_cfg.sta_map_ext_cfg.submering_corner_zone_offset_y_rear_mm  = (si16)p_dapm_objm_cfg->fusl_cfg.submering_corner_zone_offset_y_rear_cm *10;
#endif

#if (F_DAS_ODOMETRY_1  == F_DAS_ON)
    {
        struct ODOM_cfg_S loc_odom_cfg;

        (void) memset(&(loc_odom_cfg.veh_cfg.veh_common_cfg), 0, sizeof(loc_odom_cfg.veh_cfg.veh_common_cfg));
        DAPM_SvcFillCommonOdomCfg(&(loc_odom_cfg.veh_cfg.veh_common_cfg), &(loc_odom_cfg.cast_cfg.cast_common_cfg),
            p_odot_cfg, p_dapm_cfg);
        DAPM_SvcFillInternalOdomCfg(&loc_odom_cfg, p_odot_cfg, p_dapm_cfg);

        objm_cfg.veh_cfg = loc_odom_cfg.veh_cfg;
    }
#endif/* #if (F_DAS_ODOMETRY_1  == F_DAS_ON) */

#if (F_DAS_KOOL_1 == F_DAS_ON)
#if (F_DAS_ODOMETRY_1  == F_DAS_ON)
    objm_cfg.kol_ext_cfg.wheel_circum_min_mm = p_odot_cfg->int_veh_cfg.min_wheel_circum_mm;
    objm_cfg.kol_ext_cfg.wheel_circum_max_mm = p_odot_cfg->int_veh_cfg.max_wheel_circum_mm;
#endif/* #if (F_DAS_ODOMETRY_1  == F_DAS_ON) */

#if (F_DAS_ODOMETRY_1  == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_ON)
    switch (p_dapm_cfg->odom_mode)
    {
    case DAPM_OM_INTERNAL:
        objm_cfg.kol_cfg.odom_mode = OBJC_KOL_INTERNAL_ODOM;
        break;
    case DAPM_OM_EXTERNAL:
        objm_cfg.kol_cfg.odom_mode = OBJC_KOL_EXTERNAL_ODOM;
        break;
    default:
        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
        break;
    }
#endif/* #if (F_DAS_ODOMETRY_1  == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_ON) */
#if (F_DAS_ODOMETRY_1  == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_OFF)
    objm_cfg.kol_cfg.odom_mode = OBJC_KOL_INTERNAL_ODOM;
#endif/* #if (F_DAS_ODOMETRY_1  == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_OFF) */
#if (F_DAS_ODOMETRY_1  == F_DAS_OFF) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_ON)
    objm_cfg.kol_cfg.odom_mode = OBJC_KOL_EXTERNAL_ODOM;
#endif/* #if (F_DAS_ODOMETRY_1  == F_DAS_OFF) && (F_DAS_EXTERNAL_ODOMETRY_1  == F_DAS_ON) */

#endif/* #if (F_DAS_KOOL_1 == F_DAS_ON) */

#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON) || (F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON))
    objm_cfg.loha_cfg = *p_loha_cfg;
#endif

    /* Set OBJD configuration */
    OBJM_SetCfg(&objm_cfg);

    /* Initalize OBJD */
    OBJM_Init();

    return (bool_T) (OBJM_GetState() == CAPP_STATE_UPDATING);
}

/**
 * updates the COLA subsystem according to the passed mini DAPM input data along with OBJD dependency data.
 * \param[in] objd_input a pointer to a buffer containing the mini DAPMs input data.
 * \param[in] objd_update_data a pointer to a buffer containing the OBJD dependencies.
 */
static void UpdateObjd(const struct DAPM_obj_input_S *objd_input)

{
#if (F_DAS_MAP_LOC_SLAM_1   == F_DAS_ON) && (F_DAS_MAP_LOC_CAMERA_1  == F_DAS_ON)
#    ifdef DASTE_ENVIRONMENT
    struct OBJC_slm_vslam_input_S tmp_vsm_in;
#    endif /* DASTE_ENVIRONMENT */
#endif /* (F_DAS_MAP_LOC_SLAM_1   == F_DAS_ON) && (F_DAS_MAP_LOC_CAMERA_1  == F_DAS_ON) */

#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    struct OBJC_vslm_input_S vslam_data = {0};
#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
#endif /* (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON) */

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_OBJM_RUNTIME);
#endif /* (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON) */

#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
    (void) memcpy(st_dapm_obj_intern_data.input_objm.static_uls_inp, objd_input->feature_freespace,
            sizeof(objd_input->feature_freespace));
#endif /* (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON) */

    st_dapm_obj_intern_data.input_objm.objm_control_logic.clear_map_flag = FALSE;

    if (st_dapm_obj_intern_data.clear_map_request != FALSE)
    {
        st_dapm_obj_intern_data.input_objm.objm_control_logic.clear_map_flag = TRUE;
        st_dapm_obj_intern_data.clear_map_request = FALSE;
    }

#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    /* calculate driven way with active reverse gear and delete features in front of the car if it is bigger
     * than car-length + clear-distance */
    st_dapm_obj_intern_data.input_objm.objm_control_logic.clear_dist_flag = FALSE;
    if (objd_input->lsms_out_obj_in.clear_map_beyond_dist > 0U)
    {
       st_dapm_obj_intern_data.input_objm.objm_control_logic.clear_dist_flag = TRUE;
       st_dapm_obj_intern_data.input_objm.objm_control_logic.clear_dist_mm = objd_input->lsms_out_obj_in.clear_map_beyond_dist;
    }
#endif /* (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON) */

#if (F_DAS_KOOL_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.kool_input = objd_input->lsms_out_obj_in.kool_slot_input;
#endif /* (F_DAS_KOOL_1 == F_DAS_ON) */

    st_dapm_obj_intern_data.input_objm.timestamp_2us = st_odom_instance_output->veh_pos_si32.timestamp_2us;

#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    if ( (objd_input->lsms_out_obj_in.p_vloc_traj_inp != NULL) &&
         (objd_input->lsms_out_obj_in.p_vloc_meas_inp != NULL) )
    {
        st_dapm_obj_intern_data.input_objm.vloc_traj_inp = *(objd_input->lsms_out_obj_in.p_vloc_traj_inp);
        /* TODO: can we pass pointer instead? this structure is quite large to copy */
         st_dapm_obj_intern_data.input_objm.vloc_meas_inp = *(objd_input->lsms_out_obj_in.p_vloc_meas_inp);
    }
#endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */

#if (F_DAS_MAP_LOC_SLAM_1   == F_DAS_ON)

#  if (F_DAS_MAP_LOC_CAMERA_1  == F_DAS_ON)

#    ifdef DASTE_ENVIRONMENT
    /* for DASTE, provide the message to OBJD/VMAP to allow using VMAP behavior as reference */
    XDAPM_RxVslamInput(&tmp_vsm_in);

    st_dapm_obj_intern_data.input_objm.p_vslam_input = &tmp_vsm_in;
#    else /* target hardware */
    /* for target hardware, spare the execution of VSLAM message related things in VMAP */
    st_dapm_obj_intern_data.input_objm.p_vslam_input = NULL;
#    endif

#  endif /* (F_DAS_MAP_LOC_CAMERA_1  == F_DAS_ON) */

//    st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add =
//            objd_input->lsms_out_obj_in.traj_points_to_add;
//    st_dapm_obj_intern_data.input_objm.slm_trj_inp.num_last_traj_points_to_delete =
//            objd_input->lsms_out_obj_in.num_newest_wp_to_delete;
//    st_dapm_obj_intern_data.input_objm.slm_trj_inp.num_first_traj_points_to_delete =
//            objd_input->lsms_out_obj_in.num_oldest_wp_to_delete;

    st_dapm_obj_intern_data.input_objm.slm_trj_inp.delete_all_traj_points = FALSE;
#endif /* (F_DAS_MAP_LOC_SLAM_1   == F_DAS_ON)  */

#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)

# if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.objm_control_logic.pmo_flag = FALSE;

    if (objd_input->lsms_out_obj_in.request_pmo_reset_event != FALSE)
    {
        st_dapm_obj_intern_data.input_objm.objm_control_logic.pmo_flag = TRUE;
    }
# endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */

# if (F_DAS_SECTOR_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.objm_control_logic.deletion_areas = objd_input->lsms_out_obj_in.deletion_areas;
# endif /* (F_DAS_SECTOR_1 == F_DAS_ON) */

#endif /* (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON) */

#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.objm_control_logic.non_uls_low_obj_fs_distance_cm =
            objd_input->lsms_out_obj_in.non_uls_low_obj_fs_distance_cm;
#endif /* (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) */

    /* Set odometry output structure pointer to be sent to OBJD */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_dapm_obj_intern_data.input_objm.p_odoc_output = st_odom_instance_output;
#endif /* ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)) */

    /* Set odometry input structures pointers to be sent to OBJD */
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.p_odoc_input = &st_dapm_obj_intern_data.odoc_in;

# if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.p_odoc_original_input = &st_dapm_obj_intern_data.odoc_in_original;
# endif /* (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON) */

# if (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.p_delta_wheel_pulses = &st_dapm_obj_intern_data.odom_instance.vmd_data.delta_wheel_pulses;
# endif /* (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON) */

    st_dapm_obj_intern_data.input_objm.slope_ang_rad = st_dapm_obj_intern_data.odom_instance.slp_data.slope_det.x3k_slope_rad; /* for now */
    st_dapm_obj_intern_data.input_objm.is_slope_valid = st_dapm_obj_intern_data.odom_instance.slp_data.slope_det.is_valid;
#endif /* (F_DAS_ODOMETRY_1 == F_DAS_ON) */

#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.p_odoc_ext_input = &st_dapm_obj_intern_data.odoc_ext_in;
#endif /* (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

    /* Set used odometry mode to be sent to OBJD */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_obj_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL)
    {
        st_dapm_obj_intern_data.input_objm.is_internal_odom_used = FALSE;
    }
    else
    {
        st_dapm_obj_intern_data.input_objm.is_internal_odom_used = TRUE;
    }
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.is_internal_odom_used = TRUE;
#elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.is_internal_odom_used = FALSE;
#endif

#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))

    // uncomment when vtrm will be used with loha
#    if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
    {
        /* retrieve output data from vslam */
        // XDAPM_RxVslamInput(&vslam_data.vslam_input);


        // VTRM_Vslam1HandleRxMsg(&vslam_data,
        //                         &st_odom_instance_output->veh_pos_si32);
    }
#    endif /* (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */

#    if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#      if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    {
        /* retrieve output data from vslam */
        // XDAPM_RxVslamP4uhInput(&vslam_data.vslam_p4uh_localizations,
        //                        &vslam_data.vslam_p4uh_recording,
        //                        &vslam_data.vslam_p4uh_status);

        // uncomment when vtrm will be used with loha
        // VTRM_Vslam2HandleP4uhRxMsg(&vslam_data,
        //                            &st_odom_instance_output->veh_pos_si32);
    }
#      endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#      if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    {

        /* retrieve output data from vslam */
        // XDAPM_RxVslamBdaInput(&vslam_data.vslam_bda_localization,
        //                       &vslam_data.vslam_bda_recording,
        //                       &vslam_data.vslam_bda_status);

        // VTRM_Vslam2HandleBdaRxMsg(&vslam_data,
        //                           &st_odom_instance_output->veh_pos_si32);
    }
#      endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#    endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

    st_dapm_obj_intern_data.input_objm.loha_inp.p_loha_slam_input = &vslam_data;

#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */

    if (NULL != objd_input->lsms_out_obj_in.p_loha_ctrl_inp)
    {
        st_dapm_obj_intern_data.input_objm.loha_inp.input_control = *objd_input->lsms_out_obj_in.p_loha_ctrl_inp;
    }
#endif /* (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON) */

#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON) && (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)  
    /* Add trajectory point */
    if( (st_dapm_obj_intern_data.has_driven_dist && (st_odom_instance_output->veh_pos_si32.s_mm - st_dapm_obj_intern_data.driven_dist_mm) > OBJC_LOHA_REFERENCE_POST_DIST_MM) || !st_dapm_obj_intern_data.has_driven_dist)
    {
        st_dapm_obj_intern_data.has_driven_dist = TRUE;
        st_dapm_obj_intern_data.driven_dist_mm = st_odom_instance_output->veh_pos_si32.s_mm;

        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.num_pts = 1;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.max_num_pts = OBJC_LOM_SLM_MAX_TRAJ_POINTS_U16;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.pts[0].pt.ang_u16f = 0;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.pts[0].pt.p.y = 0;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.pts[0].pt.p.x = 0;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.pts[0].attributes.driven_dist_mm = st_odom_instance_output->veh_pos_si32.s_mm;
        st_dapm_obj_intern_data.input_objm.slm_trj_inp.traj_points_to_add.pts[0].attributes.timestamp_2us = st_odom_instance_output->veh_pos_si32.timestamp_2us;
    }
#endif

#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
    st_dapm_obj_intern_data.input_objm.gnss_data = *objd_input->gps_data;
#endif

    OBJM_Update(&st_dapm_obj_intern_data.input_objm);

#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON)
    if(OBJM_IsPcluInErrorState() != FALSE)
    {
        /* in case of PCLU error due to corrupted linked list, reset the map */
        // st_dapm_obj_intern_data.man_op_data.requests.clear_map = TRUE;
        // TODO(AM): Clear map here
    }
#endif /* (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON) */


        // uncomment when vtrm will be used with loha

#  if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
            {
                // VTRM_Vslam1HandleTxMsg(&(LOHA_GetVslamCmd()->vslam_cmd));

                // XDAPM_TxVslamOutput(&(LOHA_GetVslamCmd()->vslam_cmd));
            }
#  endif /*(F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */
#  if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#    if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            {
                // VTRM_Vslam2HandleP4uhTxMsg(&(LOHA_GetVslamCmd()->vslam_p4uh_cmd),
                //                            &st_odom_instance_output->veh_pos_si32);

                // XDAPM_TxVslamP4uhOutput(&(LOHA_GetVslamCmd()->vslam_p4uh_cmd));
            }
#    endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            {
                // VTRM_Vslam2HandleBdaTxMsg(&(LOHA_GetVslamCmd()->vslam_bda_cmd),
                //                           &st_odom_instance_output->veh_pos_si32);

                // XDAPM_TxVslamBdaOutput(&(LOHA_GetVslamCmd()->vslam_bda_cmd));
            }
#    endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_OBJM_RUNTIME);
#endif /* (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON) */
}

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 * initializes the module. Has to be called at system startup. Brings the mini DAPM into state #DAPM_STATE_OFF.
 */
void DAPM_ObjInit(void)
{

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    u8 i = 0;

const enum XRUTM_runtime_jobs_E locRutmEntries[] = {
    XRUTM_OBJM_RUNTIME
    ,XRUTM_RUNTIME_SENSOR_INPUT
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_FUSP_UPDATE
#endif
#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1  == F_DAS_ON)
        ,XRUTM_RUNTIME_PCLU_UPDATE
#endif
#if (F_DAS_MAP_FREESPACE_GRID_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_FSGM_UPDATE
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_KOOL_ODOM_UPDATE
#endif
#if (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_CAML_UPDATE
#endif
#if (F_DAS_MAP_HOST_MOV_EST_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_ROME_UPDATE
#endif
#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_OOPS_UPDATE
#endif
#if (F_DAS_MAP_INT_OBJ_TRACKER_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_TREX_UPDATE
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_BOFU_UPDATE
#endif
#if (F_DAS_MAP_BOUNDARY_FUSION_2 == F_DAS_ON)
        ,XRUTM_RUNTIME_BOFU02_UPDATE
#endif
#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_LSPP_UPDATE
#endif
#if (F_DAS_MAP_NFORM_STATIC_INPUT_2 == F_DAS_ON)
        ,XRUTM_RUNTIME_NTOL_UPDATE
#endif
#if (F_DAS_MAP_INT_PD_TRACKER_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_FUSD_UPDATE
#endif
#if (F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_SCAR_UPDATE
#endif
#if (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON)
        ,XRUTM_RUNTIME_UFSP_UPDATE
#endif
    };

    for(i = 0; i < sizeof(locRutmEntries) / sizeof(locRutmEntries[0]); i++)
    {
        RUTM_InitSingle(locRutmEntries[i]);
    }
#endif /* F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON */

    (void)memset(&st_dapm_obj_intern_data, 0, sizeof(st_dapm_obj_intern_data));

#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && (F_DAS_SWOF_1 == F_DAS_ON))
    st_dapm_obj_intern_data.nvm_set_swof.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_obj_intern_data.nvm_set_swof.call_cnt = 0;
#endif
#if ((F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) && (F_DAS_WCCA_1 == F_DAS_ON))
    st_dapm_obj_intern_data.nvm_set_wcca.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_obj_intern_data.nvm_set_wcca.call_cnt = 0;
#endif
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
    st_dapm_obj_intern_data.has_driven_dist = FALSE;
    st_dapm_obj_intern_data.driven_dist_mm = 0;
#endif

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    OOCA_Reset();
#endif

    OBJM_Reset();


#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_obj_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL)
    {
        st_odom_instance_output = &st_dapm_obj_intern_data.odom_ext_instance.output;
        st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_ext_in.common_input;
    }
    else
    {
        st_odom_instance_output = &st_dapm_obj_intern_data.odom_instance.output;
        st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_in.common_input;
    }
#endif

#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    (void)memset(&s_oops_nvm_data[0], 0, sizeof(s_oops_nvm_data));
    s_oops_nvm_data_size = 0;
    s_oops_nvm_data_valid = FALSE;
#endif
}

/**
 * executes the update of the OBJD subsystem. Has to be called cyclically. Brings the mini DAPM into state
 * #DAPM_STATE_UPDATING or #DAPM_STATE_ERROR depending on the state of the subsystem.
 * \param[in] p_dapm_obj_input a pointer to a buffer containing the input data necessary to execute an update.
 * \param[in] p_dapm_obj_update_data a pointer to a buffer containing the dependency data necessary to execute an
 * update.
 */
static void UpdateDapmObj(const struct DAPM_obj_input_S *dapm_obj_input)
{
    DAPM_SvcSwitchStatePre(&st_dapm_obj_intern_data.objd_state_data.state_obj, &dapm_obj_input->update_info);
    st_dapm_obj_intern_data.objd_state_data.state_obj.safety_flag = FALSE;

    /* SM_DAPM_Block_Communication_Delay (SM_64) */
#if (((F_DPL_DAS_ULS == F_DAS_OFF) || (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)) && (F_DAS_MAP_ULS_INPUT_1 == F_DAS_ON))
    if (st_dapm_obj_intern_data.cyc_count_uls_out_fun_in_old == dapm_obj_input->uls_out_obj->cycle_counter)
    {
        st_dapm_obj_intern_data.num_cycles_wo_data++;
    }
    else
    {
        st_dapm_obj_intern_data.num_cycles_wo_data = 0;
    }
    if (st_dapm_obj_intern_data.num_cycles_wo_data >= (80U / A_DAS_FUN_CYCLE_TIME_MS))
    {
        st_dapm_obj_intern_data.objd_state_data.state_obj.safety_flag = TRUE;
        XDAPM_OBJ_ERRT(FALSE, ERRT_HIGH);
    }
    st_dapm_obj_intern_data.cyc_count_uls_out_fun_in_old = dapm_obj_input->uls_out_obj->cycle_counter;
#endif

    /* execute module actions according to engaged state */
    switch (st_dapm_obj_intern_data.objd_state_data.state_obj.state)
    {
    case DAPM_STATE_OFF:
    case DAPM_STATE_STANDBY:
    case DAPM_STATE_ERROR:
#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
        OBJM_StopWait();
#endif
        break;
    case DAPM_STATE_UPDATING:
        (void) memset(&st_dapm_obj_intern_data.input_objm, 0, sizeof(st_dapm_obj_intern_data.input_objm));

        UpdateObjd(dapm_obj_input);

        break;
    case DAPM_STATE_SHUTDOWN:
#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
        OBJM_StopWait();
#endif
        DAPM_ObjInit();
        break;
    default:
#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
        OBJM_StopWait();
#endif
        /* transmitted state not implemented */
        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
        break;
    }

    {
        enum CAPP_state_E state = OBJM_GetState();
        enum CAPP_error_code_E err_code = OBJM_GetError();

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        enum CAPP_state_E odom_state;
        enum CAPP_error_code_E odom_err_code;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        if (st_dapm_obj_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL)
        {
            odom_state    = st_dapm_obj_intern_data.odom_ext_instance.state;
            odom_err_code = st_dapm_obj_intern_data.odom_ext_instance.err_code;
        }
        else
        {
            odom_state    = st_dapm_obj_intern_data.odom_instance.state;
            odom_err_code = st_dapm_obj_intern_data.odom_instance.err_code;
        }
#  elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
        odom_state    = st_dapm_obj_intern_data.odom_instance.state;
        odom_err_code = st_dapm_obj_intern_data.odom_instance.err_code;
#  else
        odom_state    = st_dapm_obj_intern_data.odom_ext_instance.state;
        odom_err_code = st_dapm_obj_intern_data.odom_ext_instance.err_code;
#  endif

        st_dapm_obj_intern_data.odom_state = odom_state;
        st_dapm_obj_intern_data.odom_err_code = odom_err_code;

        if (odom_state < state)
        {
            state = odom_state;
            err_code = odom_err_code;
        }
#endif

        /* interface IsSafetyFaultDetected() is not available in OBJD, all issues are handled as error */
        DAPM_SvcSwitchStatePost(&st_dapm_obj_intern_data.objd_state_data.state_obj, state,
                err_code, FALSE);
    }

#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON)
    if(OBJM_IsPcluInErrorState() && 
      (st_dapm_obj_intern_data.objd_state_data.state_obj.state != DAPM_STATE_SHUTDOWN) &&
      (st_dapm_obj_intern_data.objd_state_data.state_obj.state != DAPM_STATE_OFF))
    {
        st_dapm_obj_intern_data.objd_state_data.state_obj.state      = DAPM_STATE_UPDATING;
        st_dapm_obj_intern_data.objd_state_data.state_obj.error_code = CAPP_ERR_NONE;
    }
#endif

}

/**
 * configures the mini DAPM dapm_obj. It brings the mini DAPM into state #DAPM_STATE_STANDBY if the passed
 * configuration was valid and accepted or to #DAPM_STATE_ERROR otherwise.
 * \param[in] p_objd_cfg a pointer to a buffer containing the configuration for the OBJD subsystem.
 * \param[in] p_odot_cfg a pointer to a buffer containing the configuration for the ODOT subsystem.
 *            (only required if \b F_DAS_KOOL_1 is active)
 * \param[in] p_dapm_cfg a pointer to a buffer containing the common DAPM configuration.
 * \return \li \c TRUE if the passed configuration was accepted, \li \c FALSE otherwise.
 */
static bool_T InternalObjSetCfg(const struct DAPM_objm_cfg_S *p_objd_cfg,
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                      const struct DAPM_odom_cfg_S *p_odot_cfg,
                      const struct ODOC_vehicle_config_S *p_odom_cfg_instance,
                      const struct ODOC_cfg_str_steer_table_S* p_odm_str_cfg,
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
                      const struct ODOC_vehicle_ext_config_S *p_odom_ext_cfg_instance,
#endif
                      const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    bool_T ret_val = FALSE;

    XDAPM_OBJ_ERRT(p_objd_cfg != NULL, ERRT_ASSERT);
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    XDAPM_OBJ_ERRT(p_odot_cfg != NULL, ERRT_ASSERT);
    XDAPM_OBJ_ERRT(p_odom_cfg_instance != NULL, ERRT_ASSERT);
    XDAPM_OBJ_ERRT(p_odm_str_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    XDAPM_OBJ_ERRT(p_odom_ext_cfg_instance != NULL, ERRT_ASSERT);
#endif
    XDAPM_OBJ_ERRT(p_dapm_cfg != NULL, ERRT_ASSERT);

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_dapm_obj_intern_data.ext_or_int_odom = (enum DAPM_odom_mode_E)p_dapm_cfg->odom_mode;

    if (st_dapm_obj_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL)
    {
        st_odom_instance_output = &st_dapm_obj_intern_data.odom_ext_instance.output;
        st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_ext_in.common_input;
    }
    else
    {
        st_odom_instance_output = &st_dapm_obj_intern_data.odom_instance.output;
        st_odom_instance_common_input = &st_dapm_obj_intern_data.odoc_in.common_input;
    }
#endif

    if (st_dapm_obj_intern_data.objd_state_data.state_obj.state == DAPM_STATE_OFF)
    {
#if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
        OBJM_SlmSetSlamSourceCfg(p_dapm_cfg->slam_source);
        OBJM_SlmInit();

#  if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
        switch (p_dapm_cfg->odom_mode)
        {
        case DAPM_OM_INTERNAL:
            OBJM_SlmSetCfgInt(p_odom_cfg_instance, p_odm_str_cfg);
            break;
        case DAPM_OM_EXTERNAL:
            OBJM_SlmSetCfgExt(p_odom_ext_cfg_instance);
            break;
        default:
            /* only allow internal or external slm odom mode */
            XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
            break;
        }
#  elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        OBJM_SlmSetCfgExt(p_odom_ext_cfg_instance);
#  elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
        OBJM_SlmSetCfgInt(p_odom_cfg_instance, p_odm_str_cfg);
#  endif
         /** \todo VMAP_GetState shall be introduced */
#endif /* (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON) */

#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
        struct LOHA_cfg_S loha_cfg;
        (void) memset(&loha_cfg, 0, sizeof(struct LOHA_cfg_S));
# if (F_DAS_MAP_LOC_SEMANTIC_1 == F_DAS_ON)
        loha_cfg.lom_to_maze_cfg.visibility_bm = p_objd_cfg->lom_to_maze_cfg.visibility_bm;
# endif
# if (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON)
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
         loha_cfg.slm_cfg.odm_str_cfg = *p_odm_str_cfg;
         loha_cfg.slm_cfg.odm_cfg = *p_odom_cfg_instance;
#   endif
#  if(F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
         loha_cfg.slm_cfg.odm_cfg_ext = *p_odom_ext_cfg_instance;
#   endif
 
#   if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
         switch(p_dapm_cfg->odom_mode)
         {
             case DAPM_OM_INTERNAL:
                 loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_INTERNAL;
                 break;
             case DAPM_OM_EXTERNAL:
                 loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_EXTERNAL;
                 break;
             default:
                 loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_NONE;
                 XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
                 break;
         }
#   elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
         loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_EXTERNAL;
#   elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
         loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_INTERNAL;
#   else
         loha_cfg.slm_cfg.odom_mode = OBJC_SLM_ODOM_NONE;
#   endif
# endif /* (F_DAS_MAP_LOC_SLAM_1 == F_DAS_ON) */
#endif
        if (InitObjd(p_dapm_cfg, p_objd_cfg
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
                  , p_odot_cfg
#endif /* (F_DAS_ODOMETRY_1 == F_DAS_ON) */
 #if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
                  ,&loha_cfg
#endif
                  ) != FALSE)
        {
            ret_val = TRUE;
            st_dapm_obj_intern_data.objd_state_data.state_obj.state = DAPM_STATE_STANDBY;
            st_dapm_obj_intern_data.objd_state_data.state_obj.error_code = CAPP_ERR_NONE;
            st_dapm_obj_intern_data.objd_state_data.state_obj.safety_flag = FALSE;
        }
        else
        {
            st_dapm_obj_intern_data.objd_state_data.state_obj.state = DAPM_STATE_ERROR;
            st_dapm_obj_intern_data.objd_state_data.state_obj.error_code = CAPP_ERR_CFG_FAILED;
            st_dapm_obj_intern_data.objd_state_data.state_obj.safety_flag = TRUE;
        }
    }
    else
    {
        /* only allow reconfiguration in state DAPM_STATE_OFF!! */
        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
    }

    return ret_val;
}

bool_T DAPM_ObjSetCfg(const struct DAPM_dapm_cfg_S *dapm_cfg,
                      const struct DAPM_odom_cfg_S *odom_cfg,
                      const struct DAPM_objm_cfg_S *objm_cfg)
{
    bool_T ret_val = TRUE;

#if ((F_DAS_ERRT_1 == F_DAS_ON) && (F_DAS_FUN_1 != F_DAS_ON))
    if (DAPM_SvcInitializeErrt(&st_dapm_obj_intern_data.errt_data,
        (enum ERRT_error_handle_level_E)dapm_cfg->errt_error_level_thresh) == FALSE)
    {
        ret_val = FALSE;
    }
#endif

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_cfg_str_steer_table_S str_table;
    uint_fast8_t temp_idx;
    const uint_fast8_t num_entries = sizeof(str_table.swa)/sizeof(str_table.swa[0]);

    for (temp_idx = 0; temp_idx < num_entries; temp_idx++)
    {
        str_table.swa[temp_idx] = dapm_cfg->steer_in_out_front_tbl[temp_idx];
        str_table.steer_to_fwa_fwd[temp_idx] = (si16) dapm_cfg->wheel_ang_front_fw_tbl_u16f[temp_idx];
        str_table.steer_to_fwa_bwd[temp_idx] = (si16) dapm_cfg->wheel_ang_front_bw_tbl_u16f[temp_idx];
    }
    str_table.num_entries = (u8)num_entries;
#endif

    InitOocaAndOdot(odom_cfg, dapm_cfg);

    ret_val = ret_val && InternalObjSetCfg(objm_cfg,
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
            odom_cfg,
            &st_dapm_obj_intern_data.odom_cfg_instance.veh_cfg,
            &str_table,
#endif
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
            &st_dapm_obj_intern_data.odom_ext_cfg_instance.veh_cfg,
#endif
            dapm_cfg);

    return ret_val;
}

/**
 * returns the state data for this mini-DAPM.
 * \return a pointer holding the state data of this mini-DAPM.
 */
const struct DAPM_obj_state_data_S *DAPM_ObjGetStateData(void)
{
    return &st_dapm_obj_intern_data.objd_state_data;
}

void DAPM_ObjGetOdomState(enum CAPP_state_E* state, enum CAPP_error_code_E* error)
{
    *state = st_dapm_obj_intern_data.odom_state;
    *error = st_dapm_obj_intern_data.odom_err_code;
}

/**
 * sets the fusion mode. Use the following bitmasks to specify the sources for sensor fusion:
 * \li OBJC_SRC_BM_ULS,
 * \li OBJC_SRC_BM_CAM_3DOD,
 * \li OBJC_SRC_BM_CAM_PD,
 * \li OBJC_SRC_BM_RADAR,
 * \li OBJC_SRC_BM_SCALA.
 *
 */
void DAPM_SetFusSensorSources(u8 sta_sens_src_bm, u8 dyn_sens_src_bm, u8 dyn_ext_sens_src_bm)
{
    OBJM_SetFusSensorSources(sta_sens_src_bm, dyn_sens_src_bm, dyn_ext_sens_src_bm, 0);
}

#if ((F_DAS_ERRT_1 == F_DAS_ON) && (F_DAS_FUN_1 != F_DAS_ON))
void DAPM_FunErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8 *p_filename, const u16 line)
{
    ERRT_Trigger(&st_dapm_obj_intern_data.errt_data.errt_instance, expr, level, p_filename, line);
}
#endif

#ifdef XODOM_DBG_ENABLE
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
const struct ODOM_data_S *XODOM_GetOdomData(void)
{
    return &st_dapm_obj_intern_data.odom_instance;
}
const struct ODOM_cfg_S *XODOM_GetOdomConfig(void)
{
    return &st_dapm_obj_intern_data.odom_cfg_instance;
}
#  endif
const struct ODOC_output_S *XODOM_GetOutput(void)
{
    return st_odom_instance_output;
}
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
const struct ODOM_ext_data_S* XODOM_ExtGetOdomData(void)
{
    return &st_dapm_obj_intern_data.odom_ext_instance;
}
#  endif
#endif /* XODOM_DBG_ENABLE */


#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
bool_T DAPM_ObjIsInExtOdomMode(void)
{
    return (st_dapm_obj_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL);
}
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
/**
 * returns a pointer to the buffer which contains the output computed by the odometry module.
 * \return the pointer to the buffer containing the odometry results.
 */
const struct ODOC_output_S *DAPM_ObjGetOdomOutput(void)
{
    return st_odom_instance_output;
}

#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
const struct ODOC_input_S* DAPM_ObjGetOdomIntInput(void)
{
    return &st_dapm_obj_intern_data.odoc_in;
}
const struct ODOC_input_S* DAPM_ObjGetOriginalOdomIntInput(void)
{
#  if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
    return &st_dapm_obj_intern_data.odoc_in_original;
#  else
    return &st_dapm_obj_intern_data.odoc_in;
#  endif
}
#endif

#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
const struct ODOC_ext_input_S* DAPM_ObjGetOdomExtInput(void)
{
    return &st_dapm_obj_intern_data.odoc_ext_in;
}
#endif

const struct ODOC_common_input_S *DAPM_ObjGetOdomCommonInput(void)
{
    return st_odom_instance_common_input;
}

/**
 * returns the current global vehicle position.
 * \param[out] p_pos a pointer to a buffer to be filled with the current vehicle position.
 */
void DAPM_GetGlobalVehiclePosition(struct CAPP_position32_S *p_pos)
{
    *p_pos = st_odom_instance_output->veh_pos_si32;
}

/**
 * provides the information if a vehicle standstill is recognized by the system.
 * \return \li \c TRUE if a vehicle standstill is recognized by the system, \li \c FALSE otherwise.
 */
bool_T DAPM_IsVehicleStandstill(void)
{
    return st_odom_instance_output->fast_standstill;
}

/**
 * returns the current vehicle speed as calculated by the system.
 * \return the vehicle speed (1 Bit = 1/100 km/h).
 */
u16 DAPM_GetSpeed100thKmh(void)
{
    return st_odom_instance_output->veh_speed_100thkph;
}

/**
 * returns the information if the odometry calculation can be considered as correct or not.
 * \return \li \c TRUE if odometrie calculations are correct, \li \c FALSE otherwise.
 */
bool_T DAPM_IsOdometrieCorrect(void)
{
    return st_odom_instance_output->is_reliable;
}
#endif
/**
 * requests a clearing of the map and resetting of all detected parking slots. The request is executed within
 * the next OBJM cycle.
 */
void DAPM_ClearMap(void)
{
    st_dapm_obj_intern_data.clear_map_request = TRUE;
}

#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
# if ((F_DAS_SWOF_1 == F_DAS_ON) || (F_DAS_WCCA_1 == F_DAS_ON))
static bool_T IsDataCorrect(const u8* byte_array, const struct SERL_ODO_data_id_S serl_das_data)
{
    bool_T result = FALSE;
    u32 pos = 0;
    u16 id = 0;
    u8 version = 0;

    id = Decode_u16(byte_array,&pos);
    pos = 4;
    version = Decode_u8(byte_array, &pos);

    result = (serl_das_data.id == id)?TRUE:FALSE;
    result &= (serl_das_data.version == version)?TRUE:FALSE;

    return result;
}
# endif /* ((F_DAS_SWOF_1 == F_DAS_ON) || (F_DAS_WCCA_1 == F_DAS_ON)) */

# if (F_DAS_SWOF_1 == F_DAS_ON)
/**
 * \brief Provides the data to be stored in NVM for SWOF.
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_OOCC_swof_nvm_data_crc_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving

 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                Submodule ODOM couldn't prepare the data.
 */
bool_T DAPM_GetNvmSwofData(u8* byte_array, u32* byte_array_length)
{
    bool_T result = FALSE;
    struct OOCC_swof_nvm_data_crc_S swof_nvm_data_crc;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if(*byte_array_length >= SERL_ODO_OOCC_SWOF_NVM_DATA_CRC_S_SIZE)
        {
            (void) memset(&swof_nvm_data_crc, 0, sizeof(swof_nvm_data_crc));
            result = OOCA_GetNvmWriteSwofData(&swof_nvm_data_crc.swof_nvm_data);

            if(result != FALSE)
            {
                *byte_array_length = SERL_ODO_EncodeStruct_OOCC_swof_nvm_data_crc_S(byte_array,
                        *byte_array_length,
                        &swof_nvm_data_crc);
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * Function receives the data from NVM for SWOF.
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmSwofData(const u8* byte_array, const u32 byte_array_length)
{
    bool_T result = FALSE;
    bool_T is_data_valid = FALSE;
    struct OOCC_swof_nvm_data_crc_S swof_nvm_data_crc;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_ODO_ID_OOCC_SWOF_NVM_DATA_CRC_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&swof_nvm_data_crc, 0, sizeof(swof_nvm_data_crc));
            (void) SERL_ODO_DecodeStruct_OOCC_swof_nvm_data_crc_S(byte_array,
                    byte_array_length,
                    &swof_nvm_data_crc);

            if(swof_nvm_data_crc.enc_crc_16b == swof_nvm_data_crc.dec_crc_16b)
            {
                OOCA_SetNvmReadSwofData(&swof_nvm_data_crc.swof_nvm_data);
                result = TRUE;
                st_dapm_obj_intern_data.nvm_set_swof.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_obj_intern_data.nvm_set_swof.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_obj_intern_data.nvm_set_swof.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_obj_intern_data.nvm_set_swof.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_obj_intern_data.nvm_set_swof.call_cnt++;

    return result;
}
# endif /* (F_DAS_SWOF_1 == F_DAS_ON) */

# if (F_DAS_WCCA_1 == F_DAS_ON)
/**
 * \brief Provides the data to be stored in NVM for WCCA.
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_OOCC_wcca_nvm_data_crc_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving

 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                Submodule ODOM couldn't prepare the data.
 */
bool_T DAPM_GetNvmWccaData(u8* byte_array, u32* byte_array_length)
{
    bool_T result = FALSE;
    struct OOCC_wcca_nvm_data_crc_S wcca_nvm_data_crc;

    if (NULL != byte_array && NULL != byte_array_length)
    {

        if(*byte_array_length >= SERL_ODO_OOCC_WCCA_NVM_DATA_CRC_S_SIZE)
        {
            (void) memset(&wcca_nvm_data_crc, 0, sizeof(wcca_nvm_data_crc));
            result = OOCA_GetNvmWriteWccaData(&wcca_nvm_data_crc.wcca_nvm_data);

            if(result != FALSE)
            {
                *byte_array_length = SERL_ODO_EncodeStruct_OOCC_wcca_nvm_data_crc_S(byte_array,
                        *byte_array_length,
                        &wcca_nvm_data_crc);
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * Function receives the data from NVM for WCCA.
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmWccaData(const u8* byte_array, const u32 byte_array_length)
{
    bool_T result = FALSE;
    bool_T is_data_valid = FALSE;
    struct OOCC_wcca_nvm_data_crc_S wcca_nvm_data_crc;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_ODO_ID_OOCC_WCCA_NVM_DATA_CRC_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&wcca_nvm_data_crc, 0, sizeof(wcca_nvm_data_crc));
            (void) SERL_ODO_DecodeStruct_OOCC_wcca_nvm_data_crc_S(byte_array,
                    byte_array_length,
                    &wcca_nvm_data_crc);

            if(wcca_nvm_data_crc.enc_crc_16b == wcca_nvm_data_crc.dec_crc_16b)
            {
                OOCA_SetNvmReadWccaData(&wcca_nvm_data_crc.wcca_nvm_data);
                result = TRUE;
                st_dapm_obj_intern_data.nvm_set_wcca.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_obj_intern_data.nvm_set_wcca.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_obj_intern_data.nvm_set_wcca.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_obj_intern_data.nvm_set_wcca.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_obj_intern_data.nvm_set_wcca.call_cnt++;

    return result;
}
# endif /* (F_DAS_WCCA_1 == F_DAS_ON) */
#endif /* (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) */

/**
 * @brief Provide the timestamp of the last valid ULS input to the map
 * @return Returns the timestamp of the last valid uls feature input received in 2 us resolution
 */
u32 DAPM_GetLastUlsInputsTimestamp2us(void)
{
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
    return OBJC_GetLastUlsInputTimestamp2us();
#else
    return 0;
#endif
}

#if (F_DAS_ODOM_HS_YAW_MODEL_1 == F_DAS_ON)
/**
 * \brief receives NVM data from application layer and caches it in local static buffer.
 * \param[in] nvm_data a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] num_data_size contains the size of the allocated buffer.
 * \return \c TRUE if data is accepted and cached, \c FALSE otherwise.
 */
bool_T DAPM_SetNvmOopsData(const u8* const nvm_data, const u8 num_data_size)
{
    bool_T rslt = FALSE;

    if ((NULL != nvm_data))
    {
        if(num_data_size <= OOPS_NVM_BUFFER_SIZE)
        {
            (void) memcpy(&s_oops_nvm_data[0], nvm_data, num_data_size);
            s_oops_nvm_data_size = num_data_size;
            s_oops_nvm_data_valid = TRUE;
            rslt = TRUE;

        }
        else
        {
            XDAPM_OBJ_ERRT(FALSE, ERRT_HIGH);
        }
       
    }
    else
    {
        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
    
    }

    return rslt;
}

/**
 * \brief returns the serialized OOPS NVM data provided by OBJD/LSMS.
 * \param[out] nvm_data a pointer to a buffer to be filled with the data.
 * \param[in] num_data_size contains the size of the allocated buffer.
 * \return \c TRUE if new NVM data was retrieved successfully, \c FALSE otherwise.
 */
bool_T DAPM_GetNvmOopsData(u8* const nvm_data, const u8 num_data_size)
{
    bool_T rslt = FALSE;

    if (NULL != nvm_data)
    {
        rslt = OBJC_OpsGetNvmOdomOffsets(nvm_data, num_data_size);
    }
    else
    {
        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
    }

    return rslt;
}

#ifndef XOOPS_DBG_ENABLE
/**
 * \brief provides the cached NVM data to OBJD during initialization callback.
 * \param[out] nvm_data a pointer to a buffer to be filled with the data.
 * \param[in] num_data_size contains the size of the allocated buffer.
 * \return \c TRUE if cached NVM data is available and copied, \c FALSE otherwise.
 */
bool_T DAPM_GetNvmOopsDataInternal(u8* const nvm_data, const u8 num_data_size)
{
    bool_T rslt = FALSE;

    if(NULL != nvm_data)
    {
        if((TRUE == s_oops_nvm_data_valid) && (num_data_size >= s_oops_nvm_data_size))
        {
            (void) memcpy(nvm_data, &s_oops_nvm_data[0], s_oops_nvm_data_size);
            rslt = TRUE;
        }
        else
        {
            XDAPM_OBJ_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {

        XDAPM_OBJ_ERRT(FALSE, ERRT_ASSERT);
    }

    return rslt;
}
#endif /* XOOPS_DBG_ENABLE */
#endif /* F_DAS_ODOM_HS_YAW_MODEL_1 */

