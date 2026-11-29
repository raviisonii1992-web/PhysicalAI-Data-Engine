/******************************************************************************/
/*                                                                            */
/*   Valeo Schalter und Sensoren GmbH                                         */
/*   Smart Village Alexandria Desert Rd                                       */
/*   Cairo                                                                     */
/*                                                                            */
/*   All rights reserved. Distribution or duplication without previous        */
/*   written agreement of the owner prohibited.                               */
/*                                                                            */
/******************************************************************************/

/** \file dapm_fun_cfg.c
 * \ingroup fun
 * \brief Configuraiton for all dapm_fun subsystems.
 */

/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "dapm_fun_cfg.h"

#include "mtli.h"
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#include "hmim.h"
#endif


/********************************************DAPM********************************************/
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
#define LDPAM_VDIM_HEIGHT_ULS_FUSION 0U
#define LDPAM_VDIM_HEIGHT_CAM 1U

#define LDPAM_FILA_HEIGHT_ULS_FUSION 0U
#define LDPAM_FILA_HEIGHT_CAM 0U

#define LDPAM_MOPL_HEIGHT_ULS_FUSION 0U
#define LDPAM_MOPL_HEIGHT_CAM 1U

#define LDPAM_MEXP_HEIGHT_ULS_FUSION 0U
#define LDPAM_MEXP_HEIGHT_CAM 1U

#define LDPAM_THAS_EB_HEIGHT_ULS_FUSION 2U
#define LDPAM_THAS_EB_HEIGHT_CAM 1U

#define LDPAM_THAS_CB_HEIGHT_ULS_FUSION 1U
#define LDPAM_THAS_CB_HEIGHT_CAM 1U

#define LDPAM_GMPS_BDA_HEIGHT_ULS_FUSION 1U
#define LDPAM_GMPS_BDA_HEIGHT_CAM 1U

#define LDPAM_PFLW_BDA_HEIGHT_ULS_FUSION 1U
#define LDPAM_PFLW_BDA_HEIGHT_CAM 1U

#define LDPAM_VTRM_BDA_HEIGHT_ULS_FUSION 1U
#define LDPAM_VTRM_BDA_HEIGHT_CAM 1U

#define LDPAM_GMPS_P4UH_HEIGHT_ULS_FUSION 1U
#define LDPAM_GMPS_P4UH_HEIGHT_CAM 1U

#define LDPAM_PFLW_P4UH_HEIGHT_ULS_FUSION 0U
#define LDPAM_PFLW_P4UH_HEIGHT_CAM 1U

#define LDPAM_VTRM_P4UH_HEIGHT_ULS_FUSION 0U
#define LDPAM_VTRM_P4UH_HEIGHT_CAM 1U


/**
 * \brief Identifiers for modules using the TP4U/BDA sensor filter configuration.
 * This enum is used to select the correct height filter settings within ConvertSensorFilterCfgTp4u
 * for different modules (VTRM, PFLW, GMPS) and features (P4UH, BDA).
 */
enum LDAPM_tp4uh_bda_module_E
{
    LDAPM_MOD_VTRM_P4UH_CONFIG_FILTER = 0U,
    LDAPM_MOD_VTRM_BDA_CONFIG_FILTER,
    LDAPM_MOD_PFLW_P4UH_CONFIG_FILTER,
    LDAPM_MOD_PFLW_BDA_CONFIG_FILTER,
    LDAPM_MOD_GMPS_P4UH_CONFIG_FILTER,
    LDAPM_MOD_GMPS_BDA_CONFIG_FILTER,
    LDAPM_MOD_MEXP_UNDO_EXPLORATION_CONFIG_FILTER,
    LDAPM_MOD_WITHOUT_CONFIG_FILTER
};


/*************************************COLA*************************************/
/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if  (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/*! \brief convert DAPM sensor source filter to FILC sensor source filter */
static void ConvertSensorFilterCfgTp4u(struct FILC_map_pt_filter_S* p_filc_sensor_cfg_out,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in,
                                       const enum LDAPM_tp4uh_bda_module_E is_p4uh_module);
#endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
/*! \brief convert DAPM sensor source filter to CAPP sensor source filter */
static void ConvertSensorFilterCfgMexp(struct CAPP_map_pt_filter_S* p_mexp_sensor_cfg_out,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in);
#endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

static bool_T IsMaxRearWheelAngleZero(const struct DAPM_dapm_cfg_S *p_dapm_cfg);

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
static bool_T IsMaxRearWheelAngleZero(const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    bool_T result = FALSE;
    if (p_dapm_cfg != NULL)
    {
        if (p_dapm_cfg->vehicle_cfg.max_wheel_angle_rear_u16f == 0)
        {
            result = TRUE;
        }
        else
        {
            result = FALSE;
        }
    }
    return result;
}

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/*!
 * \details convert is relevant flags to bitmask and copy min_sources, height and confidence configs
 * \param[out] p_filc_sensor_cfg_out - filc sensor filter config
 * \param[in] p_dapm_sensor_cfg_in - dapm sensor filter config
 */
static void ConvertSensorFilterCfgTp4u(struct FILC_map_pt_filter_S* p_filc_sensor_cfg_out,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in,
                                       const enum LDAPM_tp4uh_bda_module_E is_p4uh_module)
{
    p_filc_sensor_cfg_out->min_num_sources = p_dapm_sensor_cfg_in->min_sources;
    p_filc_sensor_cfg_out->sens_src_bm = DAPM_SvcConvertSensorSrcFilter(*p_dapm_sensor_cfg_in);

    if(is_p4uh_module == LDAPM_MOD_GMPS_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_GMPS_P4UH_HEIGHT_ULS_FUSION;
    }
    else if (is_p4uh_module == LDAPM_MOD_GMPS_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_GMPS_BDA_HEIGHT_ULS_FUSION;
    }
    else if(is_p4uh_module == LDAPM_MOD_VTRM_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_VTRM_P4UH_HEIGHT_ULS_FUSION;
    }
    else if(is_p4uh_module == LDAPM_MOD_VTRM_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_VTRM_BDA_HEIGHT_ULS_FUSION;
    }
    else if(is_p4uh_module == LDAPM_MOD_PFLW_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_PFLW_P4UH_HEIGHT_ULS_FUSION;
    }
    else if(is_p4uh_module == LDAPM_MOD_PFLW_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_PFLW_BDA_HEIGHT_ULS_FUSION;
    }
    else if(is_p4uh_module == LDAPM_MOD_MEXP_UNDO_EXPLORATION_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_uls_fusion = LDPAM_MEXP_HEIGHT_ULS_FUSION;
    }
    else
    {
        p_filc_sensor_cfg_out->height_uls_fusion = CAPP_HF_ALL_HEIGHTS;
    }

    p_filc_sensor_cfg_out->min_conf_uls_fusion = p_dapm_sensor_cfg_in->min_conf_uls_fusion;

#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))

    if(is_p4uh_module == LDAPM_MOD_GMPS_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_GMPS_P4UH_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_GMPS_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_GMPS_BDA_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_VTRM_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_VTRM_P4UH_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_VTRM_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_VTRM_BDA_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_PFLW_P4UH_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_PFLW_P4UH_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_PFLW_BDA_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_PFLW_BDA_HEIGHT_CAM;
    }
    else if(is_p4uh_module == LDAPM_MOD_MEXP_UNDO_EXPLORATION_CONFIG_FILTER)
    {
        p_filc_sensor_cfg_out->height_cam = LDPAM_MEXP_HEIGHT_CAM;
    }
    else
    {
        p_filc_sensor_cfg_out->height_cam = CAPP_HF_ALL_HEIGHTS;
    }
    
    p_filc_sensor_cfg_out->min_conf_cam_static = p_dapm_sensor_cfg_in->min_conf_cam_static;
#  else
    p_filc_sensor_cfg_out->height_cam = FILC_HF_ALL_HEIGHTS;
    p_filc_sensor_cfg_out->min_conf_cam_static = 0;
#  endif

#  if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_filc_sensor_cfg_out->min_conf_cam_pd = p_dapm_sensor_cfg_in->min_conf_cam_pd;
    p_filc_sensor_cfg_out->min_conf_cam_dynamic = p_dapm_sensor_cfg_in->min_conf_cam_dyn;
#  else
    p_filc_sensor_cfg_out->min_conf_cam_pd = 0;
    p_filc_sensor_cfg_out->min_conf_cam_dynamic = 0;
#  endif

#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
    p_filc_sensor_cfg_out->min_conf_cam_cnn_curbs = p_dapm_sensor_cfg_in->min_confidence_cam_cnn_curbs;
#  else
    p_filc_sensor_cfg_out->min_conf_cam_cnn_curbs = 0;
#  endif
}
#endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
/*!
 * \details convert is relevant flags to bitmask and copy min_sources, height and confidence configs
 * \param[out] p_mexp_sensor_cfg_out - mexp sensor filter config
 * \param[in] p_dapm_sensor_cfg_in - dapm sensor filter config
 */
static void ConvertSensorFilterCfgMexp(struct CAPP_map_pt_filter_S* p_mexp_sensor_cfg_out,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in)
{
    p_mexp_sensor_cfg_out->min_num_sources = p_dapm_sensor_cfg_in->min_sources;
    p_mexp_sensor_cfg_out->sens_src_bm = DAPM_SvcConvertSensorSrcFilter(*p_dapm_sensor_cfg_in);
    p_mexp_sensor_cfg_out->height_uls_fusion = LDPAM_MEXP_HEIGHT_ULS_FUSION;
    p_mexp_sensor_cfg_out->min_conf_uls_fusion = p_dapm_sensor_cfg_in->min_conf_uls_fusion;
#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)) 
    p_mexp_sensor_cfg_out->height_cam = LDPAM_MEXP_HEIGHT_CAM;
#  else
    p_mexp_sensor_cfg_out->height_cam = CAPP_HF_ALL_HEIGHTS;
#  endif
#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_mexp_sensor_cfg_out->min_conf_cam_static = p_dapm_sensor_cfg_in->min_conf_cam_static;
#  else
    p_mexp_sensor_cfg_out->min_conf_cam_static = 0;
#  endif
#  if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_mexp_sensor_cfg_out->min_conf_cam_pd = p_dapm_sensor_cfg_in->min_conf_cam_pd;
#  else
    p_mexp_sensor_cfg_out->min_conf_cam_pd = 0;
#  endif
}
#endif

/********************************************FILA********************************************/
/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
static void InitSdet(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                    const struct DAPM_film_cfg_S *p_film_cfg);
static void InitSrem(struct FILM_cfg_S *p_config_result,
                    const struct DAPM_film_cfg_S *p_film_cfg,
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg);
static void InitSime(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_film_cfg_S *p_film_cfg,
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg);
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
static void InitSout(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_film_cfg_S *p_film_cfg);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
static void InitPast(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                    const struct DAPM_film_cfg_S *p_film_cfg);
#endif
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
/**
 * fills the configuration structure of SDET. Copies the values from the provided external SDET configuration to the
 * internal SDET configuration space.
 * \param[out] p_config_result a pointer to the buffer to be filled with the internal SDET configuration.
 * \param[in] p_film_cfg a pointer to the buffer to read the external FILA configuration from.
 * \param[in] p_dapm_cfg a pointer to the buffer to read the external DAPM configuration from.
 */
static void InitSdet(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                    const struct DAPM_film_cfg_S *p_film_cfg)
{
#  if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    p_config_result->sdet_cfg.side_search_front_extension_mm = p_film_cfg->sdet_cfg.side_search_front_extension_mm;
    p_config_result->sdet_cfg.front_search_front_extension_mm = p_film_cfg->sdet_cfg.front_search_front_extension_mm;
    p_config_result->sdet_cfg.front_search_side_extension_mm = p_film_cfg->sdet_cfg.front_search_side_extension_mm;
    p_config_result->sdet_cfg.side_passing_distance_max_mm = p_film_cfg->sdet_cfg.side_passing_distance_max_mm;
    p_config_result->sdet_cfg.side_allowed_slot_len_max_mm = p_film_cfg->sdet_cfg.side_allowed_slot_len_max_mm;
    p_config_result->sdet_cfg.para_max_line_mark_length_mm = p_dapm_cfg->para_max_line_mark_length_mm;
    /*p_config_result->sdet_cfg.rear_axle_rear_sensor_dist_mm = p_film_cfg->sdet_cfg.rear_axle_rear_sensor_dist_mm;*/
    if (p_dapm_cfg->sensor_group_cfg[1].sensor_cfg[1].pose_p_x_mm < 0)
    {
        p_config_result->sdet_cfg.rear_axle_rear_sensor_dist_mm = (p_dapm_cfg->sensor_group_cfg[1].sensor_cfg[1].pose_p_x_mm) * (-1);
    }
    else
    {
        p_config_result->sdet_cfg.rear_axle_rear_sensor_dist_mm = p_dapm_cfg->sensor_group_cfg[1].sensor_cfg[1].pose_p_x_mm;
    }
    p_config_result->sdet_cfg.virtual_slot_len_offset_par_mm = (p_film_cfg->sdet_cfg.virtual_slot_len_offset_par_cm) * 10;
    p_config_result->sdet_cfg.virtual_slot_len_offset_perp_mm = (p_film_cfg->sdet_cfg.virtual_slot_len_offset_perp_cm) * 10;
    p_config_result->sdet_cfg.low_to_high_perp_pass_min_mm = p_film_cfg->sdet_cfg.low_to_high_perp_pass_min_mm;
    p_config_result->sdet_cfg.side_velocity_slot_det_par_max = p_film_cfg->sdet_cfg.side_velocity_slot_det_par_max;
    p_config_result->sdet_cfg.side_velocity_slot_det_per_max = p_film_cfg->sdet_cfg.side_velocity_slot_det_per_max;
    p_config_result->sdet_cfg.garage_allowed_slot_len_max_mm  = p_film_cfg->sdet_cfg.garage_allowed_slot_len_max_mm;
    p_config_result->sdet_cfg.side_search_x_ext_par_holslot_mm  = p_film_cfg->sdet_cfg.side_search_x_ext_par_holslot_mm;
    p_config_result->sdet_cfg.side_search_x_ext_per_holslot_mm  = p_film_cfg->sdet_cfg.side_search_x_ext_per_holslot_mm;
#  endif

    p_config_result->sdet_cfg.curve_detection_delta_ang_u16f = p_film_cfg->sdet_cfg.curve_detection_delta_ang_u16f;
    p_config_result->sdet_cfg.virt_curve_radius_min_par_mm = p_film_cfg->sdet_cfg.min_pass_radius_virt_slot_mm;
    p_config_result->sdet_cfg.curve_detection_distance_mm =
        (u16)p_film_cfg->sdet_cfg.curve_detection_distance_dm * 100;
}
#endif

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
/**
 * fills the configuration structure of SREM. Copies the values from the provided external SREM configuration to the
 * internal SREM configuration space.
 * \param[out] p_config_result a pointer to the buffer to be filled with the internal SREM configuration.
 * \param[in] p_film_cfg a pointer to the buffer to read the external SREM configuration from.
 * \param[in] sensor_cfg_rear a pointer to the buffer to read the DAPM rear sensor configuration from.
 * \param[in] sensor_cfg_front a pointer to the buffer to read the DAPM front sensor configuration from.
 */
static void InitSrem(struct FILM_cfg_S *p_config_result,
    const struct DAPM_film_cfg_S *p_film_cfg,
    const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    /* Will be removed, so use default values: */
    /* temp_rem_cfg.min_y_opp_obj_mm           */
    /* temp_rem_cfg.seg_len_face_mm            */

    /* use same as SDET_DET: */
    p_config_result->srem_cfg.offset_slot_start_uls_mm = (si16)p_film_cfg->srem_cfg.offset_slot_start_uls_cm * 10;
    p_config_result->srem_cfg.offset_slot_end_uls_mm = (si16)p_film_cfg->srem_cfg.offset_slot_end_uls_cm * 10;

    p_config_result->srem_cfg.offset_slot_pillar_uls_mm = p_dapm_cfg->offset_slot_pillar_uls_mm;
    p_config_result->srem_cfg.is_offset_slot_pillar_active = (bool_T)p_dapm_cfg->is_offset_slot_pillar_active;
    p_config_result->srem_cfg.offset_front_rear_slot_mm = p_dapm_cfg->offset_front_rear_slot_mm;

    p_config_result->srem_cfg.par_os_to_delay_report_slot_mm = p_film_cfg->srem_cfg.par_os_to_delay_report_slot_mm;
    p_config_result->srem_cfg.perp_os_to_delay_report_slot_mm = p_film_cfg->srem_cfg.perp_os_to_delay_report_slot_mm;

    /* use params from config-struct: */
    p_config_result->srem_cfg.rem_dist_horizontal_mm = (si16)p_film_cfg->srem_cfg.rem_dist_horizontal_dm * 100;
    p_config_result->srem_cfg.end_offset_tiltout_end_mm = (si16)p_film_cfg->srem_cfg.end_offset_tiltout_end_dm * 100;
    p_config_result->srem_cfg.start_offset_tiltout_end_mm =
        (si16)p_film_cfg->srem_cfg.start_offset_tiltout_end_dm * 100;
    p_config_result->srem_cfg.end_offset_tiltout_start_mm =
        (si16)p_film_cfg->srem_cfg.end_offset_tiltout_start_dm * 100;
    p_config_result->srem_cfg.start_offset_tiltout_start_mm =
        (si16)p_film_cfg->srem_cfg.start_offset_tiltout_start_dm * 100;
    p_config_result->srem_cfg.seg_len_face_mm = p_film_cfg->srem_cfg.seg_len_face_mm;
    p_config_result->srem_cfg.max_y_dist_rem_mm = (si16)p_film_cfg->srem_cfg.max_y_dist_rem_dm * 100;
    p_config_result->srem_cfg.min_dist_to_contour_mm = p_film_cfg->srem_cfg.min_dist_to_contour_cm * 10;
    p_config_result->srem_cfg.min_len_of_slot_obj_mm = p_film_cfg->srem_cfg.min_len_of_slot_obj_mm;
    p_config_result->srem_cfg.cons_curb_as_opp_side = (bool_T)p_film_cfg->srem_cfg.cons_curb_as_opp_side ;

    p_config_result->srem_cfg.quality_depth_line_mm = (u16)p_film_cfg->srem_cfg.quality_depth_line_mm;
    p_config_result->srem_cfg.num_pts_lin_depth = p_film_cfg->srem_cfg.num_pts_lin_depth;
    p_config_result->srem_cfg.length_to_reduce_quality_mm =
        (u16)p_film_cfg->srem_cfg.length_to_reduce_quality_dm * 100;
    p_config_result->srem_cfg.reduced_quality_depth_line_mm = (u16)p_film_cfg->srem_cfg.reduced_quality_depth_line_mm;
    p_config_result->srem_cfg.max_ang_opp_start_u16f = p_film_cfg->srem_cfg.max_ang_opp_start_u16f;
    p_config_result->srem_cfg.max_dx_vseg_mm = (si16)p_film_cfg->srem_cfg.max_dx_vseg_dm * 100;
    p_config_result->srem_cfg.exclude_thresh_corner_mm = (si16)p_film_cfg->srem_cfg.exclude_thresh_corner_dm * 100;
    p_config_result->srem_cfg.orient_uncertainty_u16f = p_film_cfg->srem_cfg.orient_uncertainty_u16f;
    p_config_result->srem_cfg.classify_obj_small_max_len_mm = p_film_cfg->srem_cfg.classify_obj_small_max_len_mm;
    p_config_result->srem_cfg.edge_uncertainty_mm = (si16)p_film_cfg->srem_cfg.edge_uncertainty_cm * 10;
    
    p_config_result->srem_cfg.min_depth_search_area_mm = (u16)p_film_cfg->srem_cfg.min_depth_search_area_mm;
    p_config_result->srem_cfg.scar_par_fil_start_end_off_mm = (u16)p_film_cfg->srem_cfg.scar_par_fil_start_end_off_mm;
    p_config_result->srem_cfg.scar_per_fil_start_end_off_mm = (u16)p_film_cfg->srem_cfg.scar_per_fil_start_end_off_mm;
    p_config_result->srem_cfg.per_filter_deep_inside_slot_mm = (u16)p_film_cfg->srem_cfg.per_filter_deep_inside_slot_mm;
    p_config_result->srem_cfg.detect_inside_HS_first_detect_mm = (u16)p_film_cfg->srem_cfg.detect_inside_HS_first_detect_mm;
    
    p_config_result->srem_cfg.min_obj_conf_big_rem = p_film_cfg->srem_cfg.min_obj_conf_big_rem;
    p_config_result->srem_cfg.boundary_par_max_dist_obj_mm = p_film_cfg->srem_cfg.boundary_par_max_dist_obj_mm;
    p_config_result->srem_cfg.is_slot_suppressed_on_low_obj = (bool_T)p_film_cfg->srem_cfg.is_slot_suppressed_on_low_obj;
    p_config_result->srem_cfg.classify_max_small_len_side_mm = p_film_cfg->srem_cfg.classify_max_small_len_side_mm;
    p_config_result->srem_cfg.max_opp_start_y_dist_mm = p_dapm_cfg->mpef_max_dist_to_opp_side_mm;
    p_config_result->srem_cfg.max_opp_end_y_dist_mm = p_dapm_cfg->mpeb_max_dist_to_opp_side_mm;
    if ((p_dapm_cfg->us_num_sensors.num_sensors_front > 2) && (p_dapm_cfg->us_num_sensors.num_sensors_rear > 2))
    {
        /* average of front inner and outer sensor */
        p_config_result->srem_cfg.front_sensor_mount_height_cm =
            (u8)(((u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_FRONT_ID].sensor_cfg[DAPM_SENSOR_CFG_OR]
                .height_cm
                + (u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_FRONT_ID].sensor_cfg[DAPM_SENSOR_CFG_IR]
                    .height_cm) / 2);

        /* average of rear inner and outer sensor */
        p_config_result->srem_cfg.rear_sensor_mount_height_cm =
            (u8)(((u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_REAR_ID].sensor_cfg[DAPM_SENSOR_CFG_OR]
                .height_cm
                + (u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_REAR_ID].sensor_cfg[DAPM_SENSOR_CFG_IR]
                    .height_cm) / 2);
    }
    else
    {
        /* for P4U front and rear shall have at least 4 sensors */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

}
#endif

#if  (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
/**
 * fills the configuration structure of SREM. Copies the values from the provided external SREM configuration to the
 * internal SREM configuration space.
 * \param[out] p_config_result a pointer to the buffer to be filled with the internal SREM configuration.
 * \param[in] p_film_cfg a pointer to the buffer to read the external SREM configuration from.
 */
static void InitSout(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_film_cfg_S *p_film_cfg)
{
    p_config_result->sout_cfg.pa_min_length_offset_offer_mm = p_film_cfg->sout_cfg.pa_min_length_offset_offer_mm;

    p_config_result->sout_cfg.pe_width_offset_mm = (si16)p_film_cfg->sout_cfg.pe_width_offset_cm * 10;
    p_config_result->sout_cfg.pe_min_dist_no_unscanned_mm =
        (si16)p_film_cfg->sout_cfg.pe_min_dist_no_unscanned_dm * 100;
    p_config_result->sout_cfg.min_dist_opp_mm = (si16)p_film_cfg->sout_cfg.min_dist_opp_dm * 100;
    p_config_result->sout_cfg.pa_offset_slot_extend_mm = (si16)p_film_cfg->sout_cfg.pa_offset_slot_extend_cm * 10;
    p_config_result->sout_cfg.pa_max_detect_dist_f_mm = (si16)p_film_cfg->sout_cfg.pa_max_detect_dist_f_dm * 100;
    p_config_result->sout_cfg.pa_max_detect_dist_r_mm = (si16)p_film_cfg->sout_cfg.pa_max_detect_dist_r_dm * 100;
    p_config_result->sout_cfg.pa_max_stable_detect_dist_mm =
        (si16)p_film_cfg->sout_cfg.pa_max_stable_detect_dist_dm * 100;
    p_config_result->sout_cfg.pe_sa_y_offset_tobj_mm = p_film_cfg->sout_cfg.pe_sa_y_offset_tobj_mm;
    p_config_result->sout_cfg.pe_veh_cont_filter_seg_dist_mm = p_film_cfg->sout_cfg.pe_veh_cont_filter_seg_dist_cm * 10;
    p_config_result->sout_cfg.chk_low_height_opp_side = (bool_T)p_film_cfg->sout_cfg.chk_low_height_opp_side;
    p_config_result->sout_cfg.is_slot_suppress_oppo_side = (bool_T)p_film_cfg->sout_cfg.is_slot_suppress_oppo_side;
    p_config_result->sout_cfg.pe_sa_width_mm = p_film_cfg->sout_cfg.pe_sa_width_mm;
    p_config_result->sout_cfg.is_par_slot_oppo_side_unsharp =
        (bool_T)p_film_cfg->sout_cfg.is_par_slot_oppo_side_unsharp;
    p_config_result->sout_cfg.parkout_fishbone_restrict_side =
        (bool_T)p_film_cfg->sout_cfg.parkout_fishbone_restrict_side;
}
#endif

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
/**
 * fills the configuration structure of SIME. Copies the values from the provided external SIME configuration to the
 * internal SIME configuration space.
 * \param[out] p_config_result a pointer to the buffer to be filled with the internal SIME configuration.
 * \param[in] p_film_cfg a pointer to the buffer to read the external SIME configuration from.
 * \param[in] dapm_cfg a pointer to the buffer to read the external DAPM configuration from.
 */
static void InitSime(struct FILM_cfg_S *p_config_result,
                    const struct DAPM_film_cfg_S *p_film_cfg,
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{

    p_config_result->sime_cfg.par_min_length_cumulated_cm = p_film_cfg->sime_cfg.par_min_length_cumulated_cm;
    p_config_result->sime_cfg.perp_min_length_cumulated_cm = p_film_cfg->sime_cfg.perp_min_length_cumulated_cm;
    p_config_result->sime_cfg.height_cl_dist_x_offset_hd_cm = p_film_cfg->sime_cfg.height_cl_dist_x_offset_hd_cm;
    p_config_result->sime_cfg.ang_to_detect_perp_parking = p_film_cfg->sime_cfg.ang_to_detect_perp_parking;
    p_config_result->sime_cfg.ang_max_orient_passing_u16f = p_film_cfg->sime_cfg.ang_max_orient_passing_u16f;
    p_config_result->sime_cfg.height_cl_dist_x_offset_cm = p_film_cfg->sime_cfg.height_cl_dist_x_offset_cm;
    p_config_result->sime_cfg.max_sigma_mm = p_film_cfg->sime_cfg.max_sigma_mm;
    p_config_result->sime_cfg.is_beside_low_all_feat_curb = p_film_cfg->sime_cfg.is_beside_low_all_feat_curb;
    p_config_result->sime_cfg.par_curb_perc_high_points = p_film_cfg->sime_cfg.par_curb_perc_high_points;

    p_config_result->sime_cfg.scar_par_filter_depth_offset_mm = p_film_cfg->sime_cfg.scar_par_filter_depth_offset_mm;
    p_config_result->sime_cfg.scar_per_filter_depth_offset_mm = p_film_cfg->sime_cfg.scar_per_filter_depth_offset_mm;

    if ((p_dapm_cfg->us_num_sensors.num_sensors_front > 4) && (p_dapm_cfg->us_num_sensors.num_sensors_rear > 4))
    {
        /* front and rear side sensor --> use average value */
        p_config_result->sime_cfg.sensor_mount_height_cm =
            (u8)(((u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_FRONT_ID].sensor_cfg[DAPM_SENSOR_CFG_SR]
                .height_cm
                + (u16)p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_REAR_ID].sensor_cfg[DAPM_SENSOR_CFG_SR]
                    .height_cm) / 2);
    }
    else if (p_dapm_cfg->us_num_sensors.num_sensors_front > 4)
    {
        /* only front sensor */
        p_config_result->sime_cfg.sensor_mount_height_cm =
            p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_FRONT_ID].sensor_cfg[DAPM_SENSOR_CFG_SR].height_cm;
    }
    else
    {
        /* no side sensors is not allowed when using P4U */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
}
#endif


#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * fills the configuration structure of PAST. Copies the values from the provided external PAST configuration to the
 * internal PASTconfiguration space.
 * \param[out] p_config_result a pointer to the buffer to be filled with the internal PAST configuration.
 * \param[in] p_film_cfg a pointer to the buffer to read the external PAST configuration from.
 * \param[in] p_dapm_cfg a pointer to the buffer to read the external DAPM configuration from.
 */
static void InitPast(struct FILM_cfg_S *p_config_result, 
                    const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                    const struct DAPM_film_cfg_S *p_film_cfg)
{
    p_config_result->past_cfg.parallel.min_slot_length_offset_obj_mm =
        p_film_cfg->past_cfg.parallel.min_slot_length_offset_obj_mm;
    p_config_result->past_cfg.parallel.min_slot_length_mark_mm = p_film_cfg->past_cfg.parallel.min_slot_length_mark_mm;
    p_config_result->past_cfg.parallel.max_slot_length_mark_mm = p_film_cfg->past_cfg.parallel.max_slot_length_mark_mm;
    p_config_result->past_cfg.parallel.max_offset_sef_obj_mm = p_film_cfg->past_cfg.parallel.max_offset_sef_obj_mm;
    p_config_result->past_cfg.parallel.max_offset_sef_mark_mm = p_film_cfg->past_cfg.parallel.max_offset_sef_mark_mm;
    p_config_result->past_cfg.parallel.min_offset_entr_mm = p_film_cfg->past_cfg.parallel.min_offset_entr_mm;
    p_config_result->past_cfg.parallel.min_offset_entr_mark_mm = p_film_cfg->past_cfg.parallel.min_offset_entr_mark_mm;
    p_config_result->past_cfg.parallel.max_offset_entr_obj_mm = p_film_cfg->past_cfg.parallel.max_offset_entr_obj_mm;
    p_config_result->past_cfg.parallel.max_offset_entr_mark_mm = p_film_cfg->past_cfg.parallel.max_offset_entr_mark_mm;
    p_config_result->past_cfg.front_max_allowed_slot_len_mm = p_film_cfg->past_cfg.front_max_allowed_slot_len_mm;
    p_config_result->past_cfg.parallel.target_offset_entr_obj_mm =
        p_film_cfg->past_cfg.parallel.target_offset_entr_obj_mm;
    p_config_result->past_cfg.parallel.dist_pref_object_big_slot_mm =
        p_film_cfg->past_cfg.parallel.dist_pref_object_big_slot_mm;
    p_config_result->past_cfg.parallel.min_dist_wheel_curb_mm = p_film_cfg->past_cfg.parallel.min_dist_wheel_curb_mm;
    p_config_result->past_cfg.parallel.min_dist_wall_driver_side_mm =
        p_film_cfg->past_cfg.parallel.min_dist_wall_driver_side_mm;
    p_config_result->past_cfg.parallel.min_dist_wall_passenger_side_mm =
        p_film_cfg->past_cfg.parallel.min_dist_wall_passenger_side_mm;
    p_config_result->past_cfg.para_min_dist_wall_front_rear_mm =
        p_film_cfg->past_cfg.parallel.min_dist_wall_front_rear_mm;
    p_config_result->past_cfg.parallel.min_dist_objects_with_marks_mm =
        p_film_cfg->past_cfg.parallel.min_dist_objects_with_marks_mm;
    p_config_result->past_cfg.parallel.target_offset_entr_mark_mm =
        p_film_cfg->past_cfg.parallel.target_offset_entr_mark_mm;
    p_config_result->past_cfg.parallel.dist_goal_over_roadmark_mm =
        p_dapm_cfg->dist_goal_over_roadmark_mm;
    p_config_result->past_cfg.para_prefer_align_end = (bool_T)p_film_cfg->past_cfg.parallel.prefer_align_end;
    p_config_result->past_cfg.parallel.allow_slot_without_start =
            (bool_T)p_film_cfg->past_cfg.parallel.allow_slot_without_start;
    p_config_result->past_cfg.parallel.allow_slot_without_end =
            (bool_T)p_film_cfg->past_cfg.parallel.allow_slot_without_end;
    p_config_result->past_cfg.parallel.min_pref_dist_curb_mm = 
            p_film_cfg->past_cfg.parallel.min_pref_dist_curb_mm;

    p_config_result->past_cfg.perpendicular.min_slot_length_offset_obj_mm =
        p_film_cfg->past_cfg.perpendicular.min_slot_length_offset_obj_mm;
    p_config_result->past_cfg.perpendicular.min_slot_length_mark_mm =
        p_film_cfg->past_cfg.perpendicular.min_slot_length_mark_mm;
    p_config_result->past_cfg.perpendicular.max_slot_length_mark_mm =
        p_film_cfg->past_cfg.perpendicular.max_slot_length_mark_mm;
    p_config_result->past_cfg.perpendicular.max_offset_sef_obj_mm =
        p_film_cfg->past_cfg.perpendicular.max_offset_sef_obj_mm;
    p_config_result->past_cfg.perpendicular.max_offset_sef_mark_mm =
        p_film_cfg->past_cfg.perpendicular.max_offset_sef_mark_mm;
    p_config_result->past_cfg.perpendicular.min_offset_entr_mm =
        p_film_cfg->past_cfg.perpendicular.min_offset_entr_mm;
    p_config_result->past_cfg.perpendicular.min_offset_entr_mark_mm = 
    p_film_cfg->past_cfg.perpendicular.min_offset_entr_mark_mm;   
    p_config_result->past_cfg.perpendicular.max_offset_entr_obj_mm =
        p_film_cfg->past_cfg.perpendicular.max_offset_entr_obj_mm;
    p_config_result->past_cfg.perpendicular.max_offset_entr_mark_mm =
        p_film_cfg->past_cfg.perpendicular.max_offset_entr_mark_mm;
    p_config_result->past_cfg.perpendicular.target_offset_entr_obj_mm =
        p_film_cfg->past_cfg.perpendicular.target_offset_entr_obj_mm;
    p_config_result->past_cfg.perpendicular.dist_pref_object_big_slot_mm =
        p_film_cfg->past_cfg.perpendicular.dist_pref_object_big_slot_mm;
    p_config_result->past_cfg.perpendicular.min_dist_wheel_curb_mm =
        p_film_cfg->past_cfg.perpendicular.min_dist_wheel_curb_mm;
    p_config_result->past_cfg.perpendicular.min_dist_wall_driver_side_mm =
        p_film_cfg->past_cfg.perpendicular.min_dist_wall_driver_side_mm;
    p_config_result->past_cfg.perpendicular.min_dist_wall_passenger_side_mm =
        p_film_cfg->past_cfg.perpendicular.min_dist_wall_passenger_side_mm;
    p_config_result->past_cfg.perpendicular.min_dist_objects_with_marks_mm =
        p_film_cfg->past_cfg.perpendicular.min_dist_objects_with_marks_mm;
    p_config_result->past_cfg.perpendicular.target_offset_entr_mark_mm =
        p_film_cfg->past_cfg.perpendicular.target_offset_entr_mark_mm;
    p_config_result->past_cfg.perpendicular.dist_goal_over_roadmark_mm =
        p_dapm_cfg->dist_goal_over_roadmark_mm;
    p_config_result->past_cfg.perp_prefer_align_large_slot =
        p_dapm_cfg->perp_prefer_align_large_slot;
    p_config_result->past_cfg.perpendicular.allow_slot_without_start =
        (bool_T)p_film_cfg->past_cfg.perpendicular.allow_slot_without_start;
    p_config_result->past_cfg.perpendicular.allow_slot_without_end =
        (bool_T)p_film_cfg->past_cfg.perpendicular.allow_slot_without_end;
    p_config_result->past_cfg.perpendicular.min_pref_dist_curb_mm =
               p_film_cfg->past_cfg.perpendicular.min_pref_dist_curb_mm;

    p_config_result->past_cfg.min_dist_flank_park_out_mm = p_film_cfg->past_cfg.min_dist_flank_park_out_mm;
    p_config_result->past_cfg.min_dist_long_park_out_mm = p_film_cfg->past_cfg.min_dist_long_park_out_mm;
    p_config_result->past_cfg.perp_min_dist_curb_frnt_rear_mm = p_dapm_cfg->perp_min_dist_curb_frnt_rear_mm;
    p_config_result->past_cfg.perp_max_offset_entr_update_mm = p_film_cfg->past_cfg.perp_max_offset_entr_update_mm;
    p_config_result->past_cfg.perp_min_length_big_slot_mm = p_dapm_cfg->perp_min_slot_length_big_slot_mm;
    p_config_result->past_cfg.perp_min_dist_wall_front_mm = (si16)p_film_cfg->past_cfg.perpendicular.min_dist_wall_front_mm;
    p_config_result->past_cfg.perp_min_dist_wall_rear_mm = (si16)p_film_cfg->past_cfg.perpendicular.min_dist_wall_rear_mm;
    p_config_result->past_cfg.perp_max_slotlen_align_start_mm = (si16)p_dapm_cfg->perp_max_slotlen_align_start_mm;
    p_config_result->past_cfg.perp_max_slot_length_obj_mm = p_film_cfg->past_cfg.perp_max_slot_length_obj_mm;
    p_config_result->past_cfg.pab_min_dist_axle_stopper_mm = p_film_cfg->past_cfg.pab_min_dist_axle_stopper_mm;
    p_config_result->past_cfg.perp_align_depth = (bool_T) p_film_cfg->past_cfg.perp_align_depth;
    p_config_result->past_cfg.gar_max_slot_depth_mm = p_film_cfg->past_cfg.gar_max_slot_depth_mm;
    p_config_result->past_cfg.gar_min_length_center_align_mm = p_film_cfg->past_cfg.gar_min_length_center_align_mm;
    p_config_result->past_cfg.gar_min_length_auto_align_mm = p_film_cfg->past_cfg.gar_min_length_auto_align_mm;
    p_config_result->past_cfg.gar_dist_driver_side_mm = p_film_cfg->past_cfg.gar_dist_driver_side_mm;
    p_config_result->past_cfg.gar_dist_passenger_side_mm = p_film_cfg->past_cfg.gar_dist_passenger_side_mm;
    p_config_result->past_cfg.gar_max_offset_entr_mm = p_film_cfg->past_cfg.gar_max_offset_entr_mm;
    p_config_result->past_cfg.gar_min_dist_driver_side_mm = p_film_cfg->past_cfg.gar_min_dist_driver_side_mm;
    p_config_result->past_cfg.gar_min_dist_passenger_side_mm = p_film_cfg->past_cfg.gar_min_dist_passenger_side_mm;
    p_config_result->past_cfg.gar_min_dist_front_rear_mm = p_film_cfg->past_cfg.gar_min_dist_front_rear_mm;
    p_config_result->past_cfg.para_max_depth_end_mm = p_film_cfg->past_cfg.para_max_depth_end_mm;
    p_config_result->past_cfg.allow_slot_both_mark_and_obj = (bool_T)p_film_cfg->past_cfg.allow_slot_both_mark_and_obj;
    p_config_result->past_cfg.allow_front_over_curb = (bool_T)p_dapm_cfg->allow_front_over_curb;
    p_config_result->past_cfg.allow_rear_over_curb = (bool_T)p_dapm_cfg->allow_rear_over_curb;
    p_config_result->past_cfg.allow_wheel_on_curb = (bool_T)p_dapm_cfg->allow_wheel_on_curb;
    p_config_result->past_cfg.para_prefer_park_off_curb = (bool_T)p_dapm_cfg->parallel_prefer_park_off_curb;
    p_config_result->past_cfg.allow_slot_obj_short_sml_depth = (bool_T)p_dapm_cfg->allow_slot_obj_short_sml_depth;
    p_config_result->past_cfg.perp_min_dist_wheel_wheelstopper_mm = p_dapm_cfg->min_dist_wheel_wheelstopper_mm;

    p_config_result->past_cfg.para_allow_slot_only_small_obj =
        (bool_T)p_film_cfg->past_cfg.para_allow_slot_only_small_obj;
    p_config_result->past_cfg.para_allow_slot_without_big_end =
        (bool_T)p_film_cfg->past_cfg.para_allow_slot_without_big_end;
    p_config_result->past_cfg.para_allow_without_side_obj = (bool_T)p_film_cfg->past_cfg.para_allow_without_side_obj;
    p_config_result->past_cfg.gar_allow_center_pos_auto_align =
        (bool_T)p_film_cfg->past_cfg.gar_allow_center_pos_auto_align;
    p_config_result->past_cfg.para_align_percent = p_film_cfg->past_cfg.parallel.para_align_percent;
    p_config_result->past_cfg.min_length_big_dive_in_slot_mm = p_film_cfg->past_cfg.min_length_big_dive_in_slot_mm;
    p_config_result->past_cfg.peb_min_dist_pillar_mm = p_film_cfg->past_cfg.peb_min_dist_pillar_mm;
    p_config_result->past_cfg.perp_mark_fishbone_relaxed_cond = p_film_cfg->past_cfg.perp_mark_fishbone_relaxed_cond;
}
#endif  /* ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))*/




/********************************************FILA********************************************/
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/* defines the hysteresis of the wheel angle to deactivate the edge coverage; set to 0.5 deg */
#define DEACT_EDG_COV_HYST_WHEEL_ANGLE 91


/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
#if (F_DAS_SECTOR_1 == F_DAS_ON)
# if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
static void ConvertSensorFilterCfgExp(struct SECT_cfg_S* sect_exp_cfg,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in);
# endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

static void InitSectTrendAccousAndGraphical(struct VDIM_cfg_S *p_result_config,
                                            const struct DAPM_vdim_cfg_S *p_vdim_cfg);


# if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
static void ConvertSensorFilterCfgP4uh(struct SECT_cfg_S* sect_p4uh_cfg,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in);
# endif // (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/
# if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
static void ConvertSensorFilterCfgExp(struct SECT_cfg_S* sect_exp_cfg,
                               const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in)
{
    sect_exp_cfg->map_pt_filter_cfg_exp.sens_src_bm = DAPM_SvcConvertSensorSrcFilter(*p_dapm_sensor_cfg_in);
    sect_exp_cfg->map_pt_filter_cfg_exp.min_num_sources = p_dapm_sensor_cfg_in->min_sources;

    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_uls_fusion = p_dapm_sensor_cfg_in->min_conf_uls_fusion;
#  if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_pd = p_dapm_sensor_cfg_in->min_conf_cam_pd;
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_dynamic = p_dapm_sensor_cfg_in->min_conf_cam_dyn;
#  else
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_pd= 0;
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_dynamic = 0;
#  endif // ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    sect_exp_cfg->map_pt_filter_cfg_exp.height_uls_fusion = LDPAM_MEXP_HEIGHT_ULS_FUSION;
#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_static = p_dapm_sensor_cfg_in->min_conf_cam_static;
    sect_exp_cfg->map_pt_filter_cfg_exp.height_cam = LDPAM_MEXP_HEIGHT_CAM;
#  else
    sect_exp_cfg->map_pt_filter_cfg_exp.min_conf_cam_static = 0;
    sect_exp_cfg->map_pt_filter_cfg_exp.height_cam  = CAPP_HF_ALL_HEIGHTS;
#  endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
}
# endif // (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

/**
 * copies and converts the acoustical, graphical and trend parameters from external VDIL configuration space into the
 * internal VDIL configuration space.
 * \param[out] p_result_config a pointer to a buffer to be filled with the parameter values for acoustical,
 *                              graphical and trend configuration.
 * \param[in] p_vdim_cfg a pointer to a buffer where the external DAPM configuration is read from.
 */
static void InitSectTrendAccousAndGraphical(struct VDIM_cfg_S *p_result_config,
                                            const struct DAPM_vdim_cfg_S *p_vdim_cfg)
{

    /* -> ACOUSTICAL_CFG */
    p_result_config->sect_cfg.acoust_cfg.acoustical_border.pos_x_mm      =
        p_vdim_cfg->sect_cfg.sect_acoustical_cfg.acoustical_border_pos_x_mm;
    p_result_config->sect_cfg.acoust_cfg.acoustical_border.dist_front_mm =
        p_vdim_cfg->sect_cfg.sect_acoustical_cfg.acoustical_border_dist_front_mm;
    p_result_config->sect_cfg.acoust_cfg.acoustical_border.dist_rear_mm  =
        p_vdim_cfg->sect_cfg.sect_acoustical_cfg.acoustical_border_dist_rear_mm;
    p_result_config->sect_cfg.acoust_cfg.suppress_tone_vs_wd_in_ss       =
        (bool_T)p_vdim_cfg->sect_cfg.sect_acoustical_cfg.suppress_tone_vs_wd_in_ss;
    p_result_config->sect_cfg.acoust_cfg.is_dt_sync_req       =
        (bool_T)p_vdim_cfg->sect_cfg.sect_acoustical_cfg.is_dt_sync_req    ;
    /* VDIC_AM_DEP_ON_BORDER_LINE = 0 / VDIC_AM_DEP_ON_WARN_DIR / VDIC_AM_DEP_SPATIAL_ALLOC */
    p_result_config->sect_cfg.acoust_cfg.acoustical_mapping              =
        (enum VDIC_acoustical_mapping_E)p_vdim_cfg->sect_cfg.sect_acoustical_cfg.acoustical_mapping;
    /* VDIC_WS_DIRECT = 0 / VDIC_WS_DIRECT_TUBE / VDIC_WS_DIRECT_EXT_TUBE / VDIC_WS_DTC_TUBE / VDIC_WS_DTC_EXT_TUBE */
    p_result_config->sect_cfg.acoust_cfg.acoustical_warn_strategy        =
        (enum VDIC_warn_strategy_E)p_vdim_cfg->sect_cfg.sect_acoustical_cfg.acoustical_warn_strategy;
    /* VDIC_CT_OFF = 0 / VDIC_CT_CONTINUOUS / VDIC_CT_WEAK_CONTINUOUS */
    p_result_config->sect_cfg.acoust_cfg.force_continuous_tone           =
        (enum VDIC_continuous_tone_E)p_vdim_cfg->sect_cfg.sect_acoustical_cfg.force_continuous_tone;

    /* -> GRAPHICAL_CFG */
    p_result_config->sect_cfg.graph_cfg.min_length_long_high_obj_cm =
        p_vdim_cfg->sect_cfg.sect_graphical_cfg.min_length_long_high_obj_cm;
    /* VDIC_WS_DIRECT = 0 / VDIC_WS_DIRECT_TUBE / VDIC_WS_DIRECT_EXT_TUBE / VDIC_WS_DTC_TUBE / VDIC_WS_DTC_EXT_TUBE */
    p_result_config->sect_cfg.graph_cfg.graphical_warn_strategy =
        (enum VDIC_warn_strategy_E)p_vdim_cfg->sect_cfg.sect_graphical_cfg.graphical_warn_strategy;

    p_result_config->sect_cfg.deact_speed_hyst_100thkph = p_vdim_cfg->sect_cfg.deact_speed_hyst_100thkph;

    /* -> WARN_ELEM_RELEVANCE_CFG */
    p_result_config->sect_cfg.map_pt_filter_cfg.height_uls_fusion = LDPAM_VDIM_HEIGHT_ULS_FUSION;


    /* enable / disable curb-suppression */
    p_result_config->sect_cfg.is_curb_suppression_active_front_rear =
        (bool_T)p_vdim_cfg->sect_cfg.is_curb_suppr_front_rear_active;
    p_result_config->sect_cfg.is_curb_suppression_active_sides =
        (bool_T)p_vdim_cfg->sect_cfg.is_curb_suppr_side_active;


    /* -> WARN_ELEM_CONFIDENCE_CFG */
#if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_pd =
            p_vdim_cfg->sect_cfg.sensor_src_filter.min_conf_cam_pd;
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_dynamic =
            p_vdim_cfg->sect_cfg.sensor_src_filter.min_conf_cam_dyn;
#else
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_pd = 0;
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_dynamic = 0;
#endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
#if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_result_config->sect_cfg.map_pt_filter_cfg.height_cam = LDPAM_VDIM_HEIGHT_CAM;
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_static =
            p_vdim_cfg->sect_cfg.sensor_src_filter.min_conf_cam_static;
#else
    p_result_config->sect_cfg.map_pt_filter_cfg.height_cam = 0;
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_cam_static = 0;
#endif // ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_result_config->sect_cfg.map_pt_filter_cfg.min_conf_uls_fusion =
            p_vdim_cfg->sect_cfg.sensor_src_filter.min_conf_uls_fusion;

    /* -> TREND_CFG */
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_front_it_cfg =
       (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.it_trend_strategy_front;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_front_ct_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.ct_trend_strategy_front;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_rear_it_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.it_trend_strategy_rear;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_rear_ct_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.ct_trend_strategy_rear;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_left_it_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.it_trend_strategy_left;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_left_ct_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.ct_trend_strategy_left;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_right_it_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.it_trend_strategy_right;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_right_ct_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.ct_trend_strategy_right;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_vs_wd_it_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.it_trend_strategy_vs_wd;
    /* SECT_TWS_UNKNOWN = -1 / SECT_TWS_ALL / SECT_TWS_NOT_REMOVING / SECT_TWS_APPROACHING */
    p_result_config->sect_cfg.trend_vs_wd_ct_cfg =
        (enum VDIC_trend_strategy_E)p_vdim_cfg->sect_cfg.sect_trend_cfg.ct_trend_strategy_vs_wd;
}


# if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
static void ConvertSensorFilterCfgP4uh(struct SECT_cfg_S* sect_p4uh_cfg,
                                       const struct DAPM_sensor_src_filter_S* const p_dapm_sensor_cfg_in)
{
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.sens_src_bm = DAPM_SvcConvertSensorSrcFilter(*p_dapm_sensor_cfg_in);
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_num_sources = p_dapm_sensor_cfg_in->min_sources;
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_uls_fusion = p_dapm_sensor_cfg_in->min_conf_uls_fusion;

#  if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_pd = p_dapm_sensor_cfg_in->min_conf_cam_pd;
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_dynamic = p_dapm_sensor_cfg_in->min_conf_cam_dyn;
#  else
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_pd = 0;
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_dynamic = 0;
#  endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))

    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.height_uls_fusion = LDPAM_PFLW_P4UH_HEIGHT_ULS_FUSION;

#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_static = p_dapm_sensor_cfg_in->min_conf_cam_static;
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.height_cam = LDPAM_PFLW_P4UH_HEIGHT_CAM;
#  else
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.min_conf_cam_static = 0;
    sect_p4uh_cfg->map_pt_filter_cfg_p4uh.height_cam  = 0;
#  endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
}
# endif //(F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

#endif // (F_DAS_SECTOR_1 == F_DAS_ON)


/********************************************GMPS********************************************/
/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/


/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/



/***********************************************************************************************************************************/

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * \param[in] p_film_cfg, p_dapm_cfg inputs 
 * \param[out] p_fila_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetFilaCfg
 * get fila Paramters 
 */
void DAPM_CfgGetFilaCfg(const struct DAPM_film_cfg_S *p_film_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct FILM_cfg_S *p_fila_subsystem_cfg)
{
        /* SDET_DET */

    if ((p_dapm_cfg->us_num_sensors.num_sensors_front != 0) && (p_dapm_cfg->us_num_sensors.num_sensors_rear != 0))
    {

        p_fila_subsystem_cfg->film_global_cfg.charging_pad_pos_x_mm = p_film_cfg->charging_pad_pos_x_mm;
        p_fila_subsystem_cfg->film_global_cfg.charging_pad_pos_y_mm = p_film_cfg->charging_pad_pos_y_mm;

        p_fila_subsystem_cfg->film_global_cfg.temp_threshold_low2high = p_film_cfg->temp_threshold_low2high;
        p_fila_subsystem_cfg->film_global_cfg.enable_front_slot_on_laser = p_film_cfg->enable_front_slot_on_laser;
        p_fila_subsystem_cfg->film_global_cfg.garage_velocity_slot_det_max = p_film_cfg->garage_velocity_slot_det_max;
        p_fila_subsystem_cfg->film_global_cfg.treat_unknown_as_low = (bool_T)p_film_cfg->treat_unknown_as_low;
        p_fila_subsystem_cfg->film_global_cfg.obj_in_slot_restricted_HS_offer = (bool_T)p_film_cfg->obj_in_slot_restricted_HS_offer;

#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
        InitSdet(p_fila_subsystem_cfg, p_dapm_cfg, p_film_cfg);

        InitSrem(p_fila_subsystem_cfg, p_film_cfg, p_dapm_cfg);
#endif

# if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
        InitSout(p_fila_subsystem_cfg, p_film_cfg);
# endif //(F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)

# if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
        InitSime(p_fila_subsystem_cfg, p_film_cfg, p_dapm_cfg);
# endif // ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    }
    else
    {
        // do no thing 
    }

#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    /* FILC config */
    p_fila_subsystem_cfg->film_global_cfg.flt_cfg.safety_dist_hanging_threshold_mm = p_dapm_cfg->safety_dist_hanging_threshold_mm;
# else
    p_fila_subsystem_cfg->film_global_cfg.flt_cfg.safety_dist_hanging_threshold_mm = 150U;
# endif //(F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)

    /* PAST config */
    InitPast(p_fila_subsystem_cfg, p_dapm_cfg, p_film_cfg);

    /* PSMA Config */
    p_fila_subsystem_cfg->psma_cfg.del_area_para_x_max_mm = p_film_cfg->psma_cfg.max_dist_para_af_sl_end_cm * (u16)10;
    p_fila_subsystem_cfg->psma_cfg.del_area_perp_veh_ang_max_u16f = p_film_cfg->psma_cfg.max_delta_veh_angle_perp_u16f;
    p_fila_subsystem_cfg->psma_cfg.max_v_front_slot_valid_10thkmh = p_dapm_cfg->max_v_front_slot_valid_10thkmh;
    p_fila_subsystem_cfg->psma_cfg.allow_slots_at_standstill = p_film_cfg->psma_cfg.allow_slots_at_standstill;
    p_fila_subsystem_cfg->psma_cfg.allow_slot_objstart_short = (bool_T)p_film_cfg->psma_cfg.allow_slot_objstart_short;
    p_fila_subsystem_cfg->psma_cfg.allow_slot_objend_short = (bool_T)p_film_cfg->psma_cfg.allow_slot_objend_short;
    p_fila_subsystem_cfg->psma_cfg.del_area_perp_x_max_mm = p_film_cfg->psma_cfg.max_dist_perp_af_sl_end_cm * (u16)10;
    p_fila_subsystem_cfg->psma_cfg.garage_report_range_max_mm = p_film_cfg->psma_cfg.garage_report_range_max_mm;
    p_fila_subsystem_cfg->psma_cfg.garage_report_width_max_mm = p_film_cfg->psma_cfg.garage_report_width_max_mm;

    p_fila_subsystem_cfg->psma_cfg.max_num_slots_side = (A_DAS_NUM_SLOTS_SIDE);
# if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    p_fila_subsystem_cfg->psma_cfg.max_num_slots_front = 1;
    p_fila_subsystem_cfg->psma_cfg.max_num_slots_rear = 1;
# else
    p_fila_subsystem_cfg->psma_cfg.max_num_slots_front = 0;
    p_fila_subsystem_cfg->psma_cfg.max_num_slots_rear = 0;
# endif //(F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    p_fila_subsystem_cfg->film_global_cfg.min_num_src = p_film_cfg->sensor_src_filter.min_sources;
    p_fila_subsystem_cfg->film_global_cfg.source_of_info_mask =
        DAPM_SvcConvertSensorSrcFilter(p_film_cfg->sensor_src_filter);

    p_fila_subsystem_cfg->film_global_cfg.min_confidence_uls_fusion =
            p_film_cfg->sensor_src_filter.min_conf_uls_fusion;
    p_fila_subsystem_cfg->film_global_cfg.height_uls_fusion = LDPAM_FILA_HEIGHT_ULS_FUSION;

# if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_fila_subsystem_cfg->film_global_cfg.min_confidence_camera_static =
            p_film_cfg->sensor_src_filter.min_conf_cam_static;
    p_fila_subsystem_cfg->film_global_cfg.height_camera = LDPAM_FILA_HEIGHT_CAM;
# else
    p_fila_subsystem_cfg->film_global_cfg.min_confidence_camera_static = 0U;
    p_fila_subsystem_cfg->film_global_cfg.height_camera = 0U;
# endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))

#if ((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))
    p_fila_subsystem_cfg->film_global_cfg.min_confidence_cam_cnn_curbs =
            p_film_cfg->sensor_src_filter.min_confidence_cam_cnn_curbs;
# else
    p_fila_subsystem_cfg->film_global_cfg.min_confidence_cam_cnn_curbs = 0U;
# endif //((F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_GND_FEATURES_3_5 == F_DAS_ON))

#if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)

    p_fila_subsystem_cfg->coni_cfg.bbox_slot_type_classification = p_film_cfg->coni_cfg.bbox_slot_type_classification;
    p_fila_subsystem_cfg->coni_cfg.allow_slots_2_non_veh_obj_per = p_film_cfg->coni_cfg.allow_slots_2_non_veh_obj_per;
    p_fila_subsystem_cfg->coni_cfg.allow_slots_2_non_veh_obj_par = p_film_cfg->coni_cfg.allow_slots_2_non_veh_obj_par;

# endif/*(F_DAS_SLOT_DETECTION_3 == F_DAS_ON)*/
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    p_fila_subsystem_cfg->efex_cfg.curb_memory_offset_mm = p_dapm_cfg->curb_memory_offset * 10U;
    p_fila_subsystem_cfg->efex_cfg.alg_cfg.is_cam_cnn_curb_relevant = 
        (p_fila_subsystem_cfg->film_global_cfg.source_of_info_mask & (u8)OBJC_SRC_BM_CAM_CNN_CURBS) != 0U;
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1) */
}
#endif //(F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * \param[in] p_film_cfg, p_dapm_cfg inputs 
 * \param[out] p_mopl_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetMoplCfg
 * get mopl Paramters 
 */
void DAPM_CfgGetMoplCfg(const struct DAPM_mopm_cfg_S *p_mopm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct MOPL_cfg_S * p_mopl_subsystem_cfg)
{
    u8 i;
        /* common */
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.vehicle_safety_side_mm =
        (u16)p_mopm_cfg->safety_dist_cfg.vehicle_safety_side_cm * 10;
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.vehicle_safety_rear_front_mm =
        (u16)p_mopm_cfg->safety_dist_cfg.vehicle_safety_rear_front_cm * 10;
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.min_vehicle_safety_mm =
        (u16)p_mopm_cfg->safety_dist_cfg.min_vehicle_safety_cm * 10;
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.add_length_short_slot_par_mm =
        p_mopm_cfg->safety_dist_cfg.add_length_short_slot_mm;
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.add_width_short_slot_perp_mm =
        p_mopm_cfg->safety_dist_cfg.add_width_short_slot_mm;
    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.reduce_upa_collision_area_mm =
        (u16)p_mopm_cfg->safety_dist_cfg.reduce_upa_collision_area_cm * 10;

    p_mopl_subsystem_cfg->mopm_cfg.safety_dist_cfg.perp_min_dist_curb_frnt_rear_mm =
             (u16)p_dapm_cfg->perp_min_dist_curb_frnt_rear_mm;
    p_mopl_subsystem_cfg->mopm_cfg.min_dist_wheel_wheelstopper_mm = p_dapm_cfg->min_dist_wheel_wheelstopper_mm;
    p_mopl_subsystem_cfg->mopm_cfg.early_gear_change_tol_mm = p_dapm_cfg->early_gear_change_tol_mm;

# if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.moaf_max_num_steps = p_mopm_cfg->mopm_intern_cfg.moaf_max_num_steps;
# endif //(F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
# if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.moeb_max_num_steps = p_mopm_cfg->mopm_intern_cfg.moeb_max_num_steps;
# endif //(F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
# if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.moef_max_num_steps = p_mopm_cfg->mopm_intern_cfg.moef_max_num_steps;
# endif //(F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
# if ((F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.mpef_max_num_steps = p_mopm_cfg->mopm_intern_cfg.mpef_max_num_steps;
# endif //((F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
# if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.mpab_max_num_steps = p_mopm_cfg->mopm_intern_cfg.mpab_max_num_steps;
# endif //(F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
# if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_BW_3 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.mpeb_max_num_steps = p_mopm_cfg->mopm_intern_cfg.mpeb_max_num_steps;
# endif //((F_DAS_PARK_PERP_BW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_BW_3 == F_DAS_ON))

    p_mopl_subsystem_cfg->mopm_cfg.safety_contour_rear_mm = p_mopm_cfg->safety_dist_cfg.safety_contour_rear_mm;
    p_mopl_subsystem_cfg->mopm_cfg.safety_contour_front_mm = p_mopm_cfg->safety_dist_cfg.safety_contour_front_mm;
    p_mopl_subsystem_cfg->mopm_cfg.min_dist_to_hint_mm = p_mopm_cfg->mopm_intern_cfg.min_dist_to_hint_mm;
    p_mopl_subsystem_cfg->mopm_cfg.optimal_dist_to_hint_mm = p_mopm_cfg->mopm_intern_cfg.optimal_dist_to_hint_mm;

# if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.max_vehicle_orientation_u16f = p_mopm_cfg->moaf_cfg.max_vehicle_orientation_u16f;
# endif //(F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.per_max_delta_goal_veh_u16f =
        p_mopm_cfg->mopm_intern_cfg.per_max_delta_goal_veh_u16f;
    p_mopl_subsystem_cfg->mopm_cfg.min_dist_opp_object_mm = p_mopm_cfg->mopm_intern_cfg.min_dist_opp_object_mm;
    p_mopl_subsystem_cfg->mopm_cfg.ponr_perp_x_offset_mm = p_mopm_cfg->mopm_intern_cfg.ponr_perp_x_offset_cm * 10;
    p_mopl_subsystem_cfg->mopm_cfg.max_vel_parking_10th_kph  = p_mopm_cfg->mopm_intern_cfg.max_vel_parking_10th_kph;
    p_mopl_subsystem_cfg->mopm_cfg.max_steering_at_standstill = p_mopm_cfg->mopm_intern_cfg.max_steering_at_standstill;

    p_mopl_subsystem_cfg->mopm_cfg.max_dth_park_out_mm = p_mopm_cfg->mopm_intern_cfg.max_dth_park_out_mm;
    p_mopl_subsystem_cfg->mopm_cfg.offset_coll_hysteresis_mm = p_mopm_cfg->mopm_intern_cfg.offset_coll_hysteresis_mm;

    p_mopl_subsystem_cfg->mopm_cfg.pin_ponr_path_blckd_timeout_s = p_dapm_cfg->pin_ponr_path_blckd_timeout_s;
    p_mopl_subsystem_cfg->mopm_cfg.pin_path_blckd_timeout_s = p_dapm_cfg->pin_path_blckd_timeout_s;
    p_mopl_subsystem_cfg->mopm_cfg.pout_path_blckd_timeout_s = p_dapm_cfg->pout_path_blckd_timeout_s;

    p_mopl_subsystem_cfg->mopm_cfg.is_pmo_finish_at_standstill = p_mopm_cfg->mopm_intern_cfg.is_pmo_finish_at_standstill;
    p_mopl_subsystem_cfg->mopm_cfg.delta_target_longi_mm = p_mopm_cfg->mopm_intern_cfg.delta_target_longi_mm;
    p_mopl_subsystem_cfg->mopm_cfg.target_dist_offset_longi_mm = p_mopm_cfg->mopm_intern_cfg.target_dist_offset_longi_mm;
    p_mopl_subsystem_cfg->mopm_cfg.max_driving_offer_speed_10thkph = p_mopm_cfg->mopm_intern_cfg.max_driving_offer_speed_10thkph;

    p_mopl_subsystem_cfg->mopm_cfg.delta_target_lat_mm = p_mopm_cfg->mopm_intern_cfg.delta_target_lat_mm;

    p_mopl_subsystem_cfg->mopm_cfg.enable_path_blocked_abort_pmi =
        (bool_T)(p_mopm_cfg->mopm_intern_cfg.enable_path_blocked_abort_pmi);
    p_mopl_subsystem_cfg->mopm_cfg.enable_path_blocked_abort_pmo =
        (bool_T)(p_mopm_cfg->mopm_intern_cfg.enable_path_blocked_abort_pmo);

    p_mopl_subsystem_cfg->mopm_cfg.auto_gear_change_bef_PONR_abort =
        (bool_T)(p_dapm_cfg->auto_gear_change_bef_PONR_abort);
    p_mopl_subsystem_cfg->mopm_cfg.cut_hmi_path_at_coll = p_dapm_cfg->cut_hmi_path_at_coll;

    if(IsMaxRearWheelAngleZero(p_dapm_cfg) == TRUE)
    {
        p_mopl_subsystem_cfg->mopm_cfg.enable_steerable_rear_axis = 0;
    }
    else 
    {
        p_mopl_subsystem_cfg->mopm_cfg.enable_steerable_rear_axis = (bool_T)p_dapm_cfg->enable_rear_axis_steering_park;
    }
    p_mopl_subsystem_cfg->mopm_cfg.min_unsharp_feats_conf = p_mopm_cfg->mopm_intern_cfg.min_unsharp_feats_conf;
    p_mopl_subsystem_cfg->mopm_cfg.dist_to_contour_near_cm = p_mopm_cfg->mopm_intern_cfg.dist_to_contour_near_cm;
    p_mopl_subsystem_cfg->mopm_cfg.perp_reduced_target_vel_10th_kph  = p_dapm_cfg->perp_reduced_target_vel_10th_kph ;
    p_mopl_subsystem_cfg->mopm_cfg.perp_reduced_target_vel_dist_mm  = p_dapm_cfg->perp_reduced_target_vel_dist_mm;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.height_uls_fusion = LDPAM_MOPL_HEIGHT_ULS_FUSION;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_sources = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range.min_sources;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.source_of_info_mask = 
        DAPM_SvcConvertSensorSrcFilter(p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range);
# if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_pd = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range.min_conf_cam_pd;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_dyn = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range.min_conf_cam_dyn;
# else
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_pd = 0;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_dyn = 0;
# endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
   
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_uls_fusion = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range.min_conf_uls_fusion;
    p_mopl_subsystem_cfg->mopm_cfg.delta_target_ang_u16 = p_mopm_cfg->mopm_intern_cfg.delta_target_ang_u16;
    p_mopl_subsystem_cfg->mopm_cfg.stop_dist_unknown_object_mm = p_mopm_cfg->mopm_intern_cfg.stop_dist_unknown_object_mm;
# if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.min_side_safety_dist_to_ped_mm = (u16)p_dapm_cfg->min_side_safety_dist_to_ped_cm *10U;
    p_mopl_subsystem_cfg->mopm_cfg.min_long_safety_dist_to_ped_mm = (u16)p_dapm_cfg->min_long_safety_dist_to_ped_cm *10U;
# endif //((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON))

# if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.lot_tol_to_stop_mm = p_dapm_cfg->lot_tol_to_stop_mm;
# endif //(F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)

# if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_mopl_subsystem_cfg->mopm_cfg.allow_front_over_curb = (bool_T)p_dapm_cfg->allow_front_over_curb;
    p_mopl_subsystem_cfg->mopm_cfg.allow_rear_over_curb = (bool_T)p_dapm_cfg->allow_rear_over_curb;
    p_mopl_subsystem_cfg->mopm_cfg.allow_wheel_on_curb = (bool_T)p_dapm_cfg->allow_wheel_on_curb;
# endif //(F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    p_mopl_subsystem_cfg->mopm_cfg.source_of_info_mask = DAPM_SvcConvertSensorSrcFilter(p_mopm_cfg->mopm_intern_cfg.sensor_src_filter);
    p_mopl_subsystem_cfg->mopm_cfg.min_num_sources = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter.min_sources;
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_uls_fusion = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter.min_conf_uls_fusion;

# if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_dyn = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter.min_conf_cam_dyn;
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_pd = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter.min_conf_cam_pd;
# else
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_dyn = 0;
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_pd = 0;
# endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.height_uls_fusion = LDPAM_MOPL_HEIGHT_ULS_FUSION;
# if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.height_cam = LDPAM_MOPL_HEIGHT_CAM;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_static = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter_near_range.min_conf_cam_static;
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_static = p_mopm_cfg->mopm_intern_cfg.sensor_src_filter.min_conf_cam_static;
    p_mopl_subsystem_cfg->mopm_cfg.height_cam = LDPAM_MOPL_HEIGHT_CAM;
# else
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.min_conf_cam_static = 0;
    p_mopl_subsystem_cfg->mopm_cfg.sensor_src_filter_near_range.height_cam = 0;
    p_mopl_subsystem_cfg->mopm_cfg.min_conf_cam_static = 0;
    p_mopl_subsystem_cfg->mopm_cfg.height_cam = 0;
# endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))


    /* MPAB Config */
# if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
    p_mopl_subsystem_cfg->mpab_cfg.theta_pos_ok_min_u16f = p_mopm_cfg->mpab_cfg.theta_pos_ok_min_u16f;
    p_mopl_subsystem_cfg->mpab_cfg.theta_pos_ok_max_u16f = p_mopm_cfg->mpab_cfg.theta_pos_ok_max_u16f;

    p_mopl_subsystem_cfg->mpab_cfg.max_step_length_align_mm =
        (u16)p_mopm_cfg->mpab_cfg.par_max_step_length_align_cm * 10;
    p_mopl_subsystem_cfg->mpab_cfg.offset_goal_to_virt_curb_mm = p_mopm_cfg->mpab_cfg.offset_goal_to_virt_curb_cm * 10;
    p_mopl_subsystem_cfg->mpab_cfg.percent_rad_1_step = p_mopm_cfg->mpab_cfg.percent_rad_1_step;
    p_mopl_subsystem_cfg->mpab_cfg.percent_rad_mm_steps = p_mopm_cfg->mpab_cfg.percent_rad_mm_steps;
    p_mopl_subsystem_cfg->mpab_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->mpab_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->mpab_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->mpab_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->mpab_cfg.tolerance_angle_u16f = p_mopm_cfg->mpab_cfg.tolerance_angle_u16f;
    p_mopl_subsystem_cfg->mpab_cfg.corner_pt_offset_min_x = (u16)p_mopm_cfg->mpab_cfg.corner_pt_offset_min_x;
    p_mopl_subsystem_cfg->mpab_cfg.corner_pt_offset_max_x = (u16)p_mopm_cfg->mpab_cfg.corner_pt_offset_max_x;
    p_mopl_subsystem_cfg->mpab_cfg.slot_length_offset_min = (u16)p_mopm_cfg->mpab_cfg.slot_length_offset_min;
    p_mopl_subsystem_cfg->mpab_cfg.slot_length_offset_max = (u16)p_mopm_cfg->mpab_cfg.slot_length_offset_max;
    p_mopl_subsystem_cfg->mpab_cfg.tolerance_y_extended_mm = p_mopm_cfg->mpab_cfg.tolerance_y_extended_mm;
    p_mopl_subsystem_cfg->mpab_cfg.enable_early_pos_ok_strategy = (bool_T)p_mopm_cfg->mpab_cfg.enable_early_pos_ok_strategy;
    p_mopl_subsystem_cfg->mpab_cfg.enable_4_short_moves_curb_corr = (bool_T) p_mopm_cfg->mpab_cfg.enable_4_short_moves_curb_corr;
    p_mopl_subsystem_cfg->mpab_cfg.offset_object_start_mm = p_mopm_cfg->mpab_cfg.offset_object_start_mm;
    p_mopl_subsystem_cfg->mpab_cfg.offset_object_end_mm = p_mopm_cfg->mpab_cfg.offset_object_end_mm;
# endif //(F_DAS_PARK_PARA_BW_2 == F_DAS_ON)

# if ((F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
    /* MPEF config */
    p_mopl_subsystem_cfg->mpef_cfg.mpli_param.gate_ang_for_min_radius_u16f =
        p_mopm_cfg->mpef_cfg.gate_ang_for_min_radius_u16f;
    p_mopl_subsystem_cfg->mpef_cfg.mpli_param.gate_dist_for_min_radius_mm =
        p_mopm_cfg->mpef_cfg.gate_dist_for_min_radius_cm * 10;
    p_mopl_subsystem_cfg->mpef_cfg.mpli_param.max_dist_scs_mm = p_mopm_cfg->mpef_cfg.max_dist_scs_cm * (si16)10;
    p_mopl_subsystem_cfg->mpef_cfg.min_dist_cc_mm = p_mopm_cfg->mpef_cfg.min_dist_cc_cm * (si16)10;
    p_mopl_subsystem_cfg->mpef_cfg.offset_goal_mm = p_mopm_cfg->mpef_cfg.offset_goal_cm * (si16)10;
    p_mopl_subsystem_cfg->mpef_cfg.max_dist_to_opp_side_mm = p_dapm_cfg->mpef_max_dist_to_opp_side_mm;
    p_mopl_subsystem_cfg->mpef_cfg.dist_slot_start_to_path_end_mm = p_mopm_cfg->mpef_cfg.dist_slot_start_to_path_end_mm;
    p_mopl_subsystem_cfg->mpef_cfg.min_delta_angle_dirigent = p_mopm_cfg->mpef_cfg.min_delta_angle_dirigent_u16f;
    p_mopl_subsystem_cfg->mpef_cfg.min_delta_angle_for_c_end = p_mopm_cfg->mpef_cfg.min_delta_angle_for_c_end_u16f;
    p_mopl_subsystem_cfg->mpef_cfg.min_delta_angle_last_arc = p_mopm_cfg->mpef_cfg.min_delta_angle_last_arc_u16f;
    p_mopl_subsystem_cfg->mpef_cfg.min_dist_to_constraint_mm = p_mopm_cfg->mpef_cfg.min_dist_to_constraint_mm;
    p_mopl_subsystem_cfg->mpef_cfg.safety_slot_end_big_mm = (u16)(p_mopm_cfg->mpef_cfg.safety_slot_end_big_cm * 10U);
    p_mopl_subsystem_cfg->mpef_cfg.safety_slot_end_small_mm = (u16)(p_mopm_cfg->mpef_cfg.safety_slot_end_small_cm * 10U);
    p_mopl_subsystem_cfg->mpef_cfg.min_out_dist_to_street = p_mopm_cfg->mpef_cfg.min_out_dist_to_street_mm;
    p_mopl_subsystem_cfg->mpef_cfg.max_out_dist_to_street = p_mopm_cfg->mpef_cfg.max_out_dist_to_street_mm;
    p_mopl_subsystem_cfg->mpef_cfg.safety_dist_lane_end_mm = (u16)(p_mopm_cfg->mpef_cfg.safety_dist_lane_end_cm * 10U);
    p_mopl_subsystem_cfg->mpef_cfg.small_steering_reserve_percent = p_mopm_cfg->mpef_cfg.small_steering_reserve_percent;
    p_mopl_subsystem_cfg->mpef_cfg.max_dive_in_dist_fw_mm = p_mopm_cfg->mpef_cfg.max_dive_in_dist_fw_mm;
    p_mopl_subsystem_cfg->mpef_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->mpef_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->mpef_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->mpef_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->mpef_cfg.tolerance_angle_u16f = p_mopm_cfg->mpef_cfg.tolerance_angle_u16f;
    p_mopl_subsystem_cfg->mpef_cfg.max_step_number_for_posok = p_mopm_cfg->mpef_cfg.max_step_number_for_posok;
    p_mopl_subsystem_cfg->mpef_cfg.max_dist_obj_goal_reached_mm =
        (u16)p_mopm_cfg->mpef_cfg.max_dist_obj_goal_reached_cm * 10;
    p_mopl_subsystem_cfg->mpef_cfg.tol_dist_obj_goal_reached_mm =
        (u16)p_mopm_cfg->mpef_cfg.tol_dist_obj_goal_reached_cm * 10;
    p_mopl_subsystem_cfg->mpef_cfg.percent_min_radius = p_mopm_cfg->mpef_cfg.percent_min_radius;
    p_mopl_subsystem_cfg->mopm_cfg.dist_hold_posok_goal_line_dm = (u8)(p_mopm_cfg->mpef_cfg.dist_hold_posok_goal_line_mm / 100U);
# endif //((F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)||(F_DAS_PARK_PERP_BW_3 == F_DAS_ON))

# if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON))
    /* MPEB config */
    p_mopl_subsystem_cfg->mpeb_cfg.mpli_param.gate_ang_for_min_radius_u16f =
        p_mopm_cfg->mpeb_cfg.gate_ang_for_min_radius_u16f;
    p_mopl_subsystem_cfg->mpeb_cfg.mpli_param.gate_dist_for_min_radius_mm =
        p_mopm_cfg->mpeb_cfg.gate_dist_for_min_radius_cm * 10;
    p_mopl_subsystem_cfg->mpeb_cfg.mpli_param.max_dist_scs_mm = p_mopm_cfg->mpeb_cfg.max_dist_scs_cm * 10;
    p_mopl_subsystem_cfg->mpeb_cfg.min_dist_cc_mm = p_mopm_cfg->mpeb_cfg.min_dist_cc_cm * 10;
    p_mopl_subsystem_cfg->mpeb_cfg.offset_goal_mm = p_mopm_cfg->mpeb_cfg.offset_goal_cm * 10;

    p_mopl_subsystem_cfg->mpeb_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->mpeb_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->mpeb_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->mpeb_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->mpeb_cfg.tolerance_angle_u16f = p_mopm_cfg->mpeb_cfg.tolerance_angle_u16f;

    p_mopl_subsystem_cfg->mpeb_cfg.mpli_param.slot_end_corner_safety_x_mm =
        (u16)(p_mopm_cfg->mpeb_cfg.slot_end_corner_safety_x_cm * 10U);
    p_mopl_subsystem_cfg->mpeb_cfg.mpli_param.slot_end_corner_safety_y_mm =
        (u16)(p_mopm_cfg->mpeb_cfg.slot_end_corner_safety_y_cm * 10U);
    p_mopl_subsystem_cfg->mpeb_cfg.max_dist_out_of_slot_mm = p_dapm_cfg->mpeb_max_dist_to_opp_side_mm;
    p_mopl_subsystem_cfg->mpeb_cfg.shift_dist_mm = p_mopm_cfg->mpeb_cfg.shift_dist_mm;


    p_mopl_subsystem_cfg->mpeb_cfg.max_dist_obj_goal_reached_mm =
        (u16)p_mopm_cfg->mpeb_cfg.max_dist_obj_goal_reached_cm * 10;
    p_mopl_subsystem_cfg->mpeb_cfg.tol_dist_obj_goal_reached_mm =
        (u16)p_mopm_cfg->mpeb_cfg.tol_dist_obj_goal_reached_cm * 10;
    p_mopl_subsystem_cfg->mpeb_cfg.min_dist_opp_side_mm = p_mopm_cfg->mpeb_cfg.min_dist_opp_side_mm;
    p_mopl_subsystem_cfg->mpeb_cfg.max_dive_in_dist_mm = (u16)(p_mopm_cfg->mpeb_cfg.max_dive_in_dist_dm * 100U);

    p_mopl_subsystem_cfg->mpeb_cfg.ext_dist_fwd_step_mm = p_mopm_cfg->mpeb_cfg.ext_dist_fwd_step_mm;
    p_mopl_subsystem_cfg->mpeb_cfg.goal_shift_while_planning_mm = p_mopm_cfg->mpeb_cfg.goal_shift_while_planning_mm;

    p_mopl_subsystem_cfg->mpeb_cfg.enable_early_pos_ok = (bool_T)p_mopm_cfg->mpeb_cfg.enable_early_pos_ok;
    p_mopl_subsystem_cfg->mpeb_cfg.max_num_steps_std_pos_ok = p_mopm_cfg->mpeb_cfg.max_num_steps_std_pos_ok;
    p_mopl_subsystem_cfg->mpeb_cfg.percent_min_radius = p_mopm_cfg->mpeb_cfg.percent_min_radius;
#  if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON)
    p_mopl_subsystem_cfg->mpeb_cfg.peb_max_dist_init_step_fwd_mm = p_mopm_cfg->mpeb_cfg.peb_max_dist_init_step_fwd_mm;
#  endif //(F_DAS_PARK_PERP_BW_2 == F_DAS_ON)

# endif //(F_DAS_PARK_PERP_BW_2 == F_DAS_ON)

# if (F_DAS_PARK_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)
    p_mopl_subsystem_cfg->mpdc_cfg.max_speed_mmps = p_mopm_cfg->mopm_intern_cfg.max_vel_parking_10th_kph * (u8) (1000/36);
    p_mopl_subsystem_cfg->mpdc_cfg.min_dist_mm = (u16)(p_dapm_cfg->obj_vel_constr_dist_cm * 10U);
    p_mopl_subsystem_cfg->mpdc_cfg.min_speed_mmps = p_dapm_cfg->obj_vel_constr_speed_10thkph * (u8) (1000/36);
    p_mopl_subsystem_cfg->mopm_cfg.obj_vel_constr_radius_mm  = p_dapm_cfg->obj_vel_constr_radius_mm;

# endif //(F_DAS_PARK_V_CONSTR_OBJ_DIST_1 == F_DAS_ON)

# if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
    /* MOAF config */
    for (i = 0; i < MOAF_THETA_AF_PARK_TABLE_SIZE; i++)
    {
        p_mopl_subsystem_cfg->moaf_cfg.fwd_move_delta_theta_tbl_u16f[i] =
            p_mopm_cfg->moaf_cfg.fwd_move_delta_theta_tbl_u16f[i];
        p_mopl_subsystem_cfg->moaf_cfg.fwd_move_radius_tbl_pct[i] = p_mopm_cfg->moaf_cfg.fwd_move_radius_tbl_pct[i];
    }

    p_mopl_subsystem_cfg->moaf_cfg.min_dist_scene_mm = (u16)(p_mopm_cfg->moaf_cfg.min_dist_scene_cm * 10U);
    p_mopl_subsystem_cfg->moaf_cfg.tgt_wa_to_deactivate_u16f = p_mopm_cfg->moaf_cfg.tgt_wa_to_deactivate_u16f;
    p_mopl_subsystem_cfg->moaf_cfg.off_cp_bwd_mv_fwd_hint_mm = p_mopm_cfg->moaf_cfg.off_cp_bwd_mv_fwd_hint_mm;
    p_mopl_subsystem_cfg->moaf_cfg.safety_dist_to_finish_mm = p_mopm_cfg->moaf_cfg.safety_dist_to_finish_mm;
    p_mopl_subsystem_cfg->moaf_cfg.assumed_dist_to_curb_cm = p_mopm_cfg->moaf_cfg.assumed_dist_to_curb_cm;
    p_mopl_subsystem_cfg->moaf_cfg.enable_steer_1st_step_back = (bool_T)p_mopm_cfg->moaf_cfg.enable_steer_1st_step_back;
    p_mopl_subsystem_cfg->moaf_cfg.min_move_radius_pct = p_mopm_cfg->moaf_cfg.min_move_radius_pct;
    p_mopl_subsystem_cfg->moaf_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->moaf_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->moaf_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->moaf_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->moaf_cfg.tolerance_angle_u16f = p_mopm_cfg->moaf_cfg.tolerance_angle_u16f;
    p_mopl_subsystem_cfg->moaf_cfg.min_dist_deac_unpark_par = (u16)(p_mopm_cfg->moaf_cfg.min_dist_deac_unpark_par * 100U);
# endif //(F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)

# if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
    /* MOEB config */
    p_mopl_subsystem_cfg->moeb_cfg.percent_min_radius = p_mopm_cfg->moeb_cfg.percent_min_radius;
    p_mopl_subsystem_cfg->moeb_cfg.tolerance_angle_u16f = p_mopm_cfg->moeb_cfg.tolerance_angle_u16f;
    p_mopl_subsystem_cfg->moeb_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->moeb_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->moeb_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->moeb_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->moeb_cfg.limit_distance_x_mm = p_mopm_cfg->moeb_cfg.limit_distance_x_mm;
    p_mopl_subsystem_cfg->moeb_cfg.limit_distance_y_mm = p_mopm_cfg->moeb_cfg.limit_distance_y_mm;
    p_mopl_subsystem_cfg->moeb_cfg.street_line_coll_safety_mm = (u16)(p_mopm_cfg->moeb_cfg.street_line_coll_safety_cm * 10U);
    p_mopl_subsystem_cfg->moeb_cfg.pct_min_radius_final = p_mopm_cfg->moeb_cfg.pct_min_radius_final;
# endif //(F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
# if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
    /* MOEF config */
    p_mopl_subsystem_cfg->moef_cfg.percent_min_radius = p_mopm_cfg->moef_cfg.percent_min_radius;
    p_mopl_subsystem_cfg->moef_cfg.tolerance_angle_u16f = p_mopm_cfg->moef_cfg.tolerance_angle_u16f;
    p_mopl_subsystem_cfg->moef_cfg.tolerance_x_mm = (u16)(p_mopm_cfg->moef_cfg.tolerance_x_cm * 10U);
    p_mopl_subsystem_cfg->moef_cfg.tolerance_y_mm = (u16)(p_mopm_cfg->moef_cfg.tolerance_y_cm * 10U);
    p_mopl_subsystem_cfg->moef_cfg.limit_distance_x_mm = p_mopm_cfg->moef_cfg.limit_distance_x_mm;
    p_mopl_subsystem_cfg->moef_cfg.limit_distance_y_mm = p_mopm_cfg->moef_cfg.limit_distance_y_mm;
    p_mopl_subsystem_cfg->moef_cfg.min_ang_deactivation = p_mopm_cfg->moef_cfg.min_ang_deactivation;
# endif //(F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
}
#endif //(F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
/**
 * \param[in] p_cola_cfg, p_dapm_cfg inputs 
 * \param[out] p_cola_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetColaCfg
 * get cola Paramters 
 */
void DAPM_CfgGetColaCfg(const struct DAPM_colm_cfg_S *p_colm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct COLM_cfg_S *p_cola_subsystem_cfg)
{
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    p_cola_subsystem_cfg->thas_cfg.braking.bumper_area_center_mm = p_colm_cfg->thas_cfg.bumper_area_center_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.bumper_area_intermediary_mm = p_colm_cfg->thas_cfg.bumper_area_intermediary_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.max_min_det_dist_bw_mm = p_colm_cfg->thas_cfg.max_min_det_dist_bw_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.max_min_det_dist_fw_mm = p_colm_cfg->thas_cfg.max_min_det_dist_fw_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.min_diff_det_dist_mm = p_colm_cfg->thas_cfg.min_diff_det_dist_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.min_max_det_dist_center_mm = p_colm_cfg->thas_cfg.min_max_det_dist_center_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.min_max_det_dist_intermediary_mm = p_colm_cfg->thas_cfg.min_max_det_dist_intermediary_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.min_max_det_dist_outer_mm = p_colm_cfg->thas_cfg.min_max_det_dist_outer_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.offset_min_det_dist_mm = p_colm_cfg->thas_cfg.offset_min_det_dist_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.safety_dist_front_rear_mm = p_colm_cfg->colm_intern_cfg.safety_dist_front_rear_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.safety_dist_side_mm = p_colm_cfg->colm_intern_cfg.safety_dist_side_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.safety_dist_mirrors_mm = p_colm_cfg->colm_intern_cfg.safety_distance_mirrors_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.use_mirrors = p_colm_cfg->colm_intern_cfg.use_mirrors;
    p_cola_subsystem_cfg->thas_cfg.braking.safety_dist_side_addition_mm = p_colm_cfg->thas_cfg.safety_dist_side_addition_mm;
    p_cola_subsystem_cfg->thas_cfg.braking.tracking_status = (enum THAS_tracking_status_E) p_colm_cfg->thas_cfg.tracking_status;
    p_cola_subsystem_cfg->thas_cfg.braking.max_tracked_velocity_100thkph = p_colm_cfg->thas_cfg.max_tracked_velocity_10thkph*10U;
    p_cola_subsystem_cfg->thas_cfg.braking.pd_size_for_prediction_mm = p_colm_cfg->thas_cfg.pd_size_for_prediction_cm*10U;
    p_cola_subsystem_cfg->thas_cfg.braking.accept_cam_only_points = (bool_T) p_colm_cfg->thas_cfg.accept_cam_only_points;
    p_cola_subsystem_cfg->thas_cfg.braking.is_dtc_maintained_after_standstill = (bool_T) p_colm_cfg->thas_cfg.is_dtc_maintained_after_standstill;
    p_cola_subsystem_cfg->thas_cfg.braking.obst_types_to_be_considered =
            (enum THAS_obstacle_types_filter_E) p_colm_cfg->thas_cfg.obst_types_to_be_considered;
    p_cola_subsystem_cfg->thas_cfg.braking.dyn_obst_types_for_prediction =
            (enum THAS_feat_motion_pred_type_E) p_colm_cfg->thas_cfg.dyn_obst_types_for_prediction;
    p_cola_subsystem_cfg->thas_cfg.braking.braking_driving_direction = (enum THAS_cfg_active_dir) p_dapm_cfg->braking_driving_direction;

    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_num_sources = 
			p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_fwd.min_sources;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.source_of_info_mask =
            DAPM_SvcConvertSensorSrcFilter(p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_fwd);
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.height_uls_fusion = LDPAM_THAS_EB_HEIGHT_ULS_FUSION;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_conf_uls_fusion = 
			p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_fwd.min_conf_uls_fusion;
# if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_conf_cam_static =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_fwd.min_conf_cam_static;
# else
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_conf_cam_static = 0;
# endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
# if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_conf_cam_pd =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_fwd.min_conf_cam_pd;
# else
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.min_conf_cam_pd = 0;
# endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))

    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_num_sources =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_bwd.min_sources;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.source_of_info_mask =
            DAPM_SvcConvertSensorSrcFilter(p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_bwd);
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.height_uls_fusion = LDPAM_THAS_EB_HEIGHT_ULS_FUSION;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_conf_uls_fusion =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_bwd.min_conf_uls_fusion;
# if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_conf_cam_static =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_bwd.min_conf_cam_static;
# else
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_conf_cam_static = 0;
# endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
# if ((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))
p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_conf_cam_pd =
            p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_brk_bwd.min_conf_cam_pd;
# else
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.min_conf_cam_pd = 0;
# endif //((F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON))

# if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_num_sources = p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_dts.min_sources;
    p_cola_subsystem_cfg->thas_cfg.dts_calc.source_of_info_mask =
            DAPM_SvcConvertSensorSrcFilter(p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_dts);
    p_cola_subsystem_cfg->thas_cfg.dts_calc.height_uls_fusion = LDPAM_THAS_CB_HEIGHT_ULS_FUSION;
#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON)) 
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.height_cam = LDPAM_THAS_EB_HEIGHT_CAM;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.height_cam = LDPAM_THAS_EB_HEIGHT_CAM;
    p_cola_subsystem_cfg->thas_cfg.dts_calc.height_cam = LDPAM_THAS_CB_HEIGHT_CAM;
#  else
    p_cola_subsystem_cfg->thas_cfg.braking.sources_fwd.height_cam = (enum THAS_obstacle_heights_filter_E) 0;
    p_cola_subsystem_cfg->thas_cfg.braking.sources_bwd.height_cam = (enum THAS_obstacle_heights_filter_E) 0;
    p_cola_subsystem_cfg->thas_cfg.dts_calc.height_cam = (enum THAS_obstacle_heights_filter_E) 0;
#  endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_conf_uls_fusion = p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_dts.min_conf_uls_fusion;
#  if ((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_conf_cam_static = p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_dts.min_conf_cam_static;
#  else
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_conf_cam_static = 0;
#  endif //((F_DAS_MAP_STA_NFORM_1 == F_DAS_ON) || (F_DAS_MAP_STA_NFORM_2  == F_DAS_ON))
#  if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_conf_cam_pd = p_colm_cfg->thas_cfg.sensor_src_filter_free_drv_dts.min_conf_cam_pd;
#  else
    p_cola_subsystem_cfg->thas_cfg.dts_calc.min_conf_cam_pd = 0;
#  endif //(F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)

#endif //(F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)

#endif //(F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)


#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_dist_to_wall_fwd_mm = p_colm_cfg->mexp_cfg.min_dist_to_wall_fwd_mm;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_dist_to_wall_bwd_mm = p_colm_cfg->mexp_cfg.min_dist_to_wall_bwd_mm;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_wall_length_mm = p_colm_cfg->mexp_cfg.min_wall_length_mm;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.wall_delta_angle_neg_u16f = p_colm_cfg->mexp_cfg.wall_delta_angle_neg_u16f;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.wall_delta_angle_pos_u16f = p_colm_cfg->mexp_cfg.wall_delta_angle_pos_u16f;    
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_dist_curb_align_fwd_mm = p_colm_cfg->mexp_cfg.min_dist_curb_align_fwd_mm;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_dist_curb_align_bwd_mm = p_colm_cfg->mexp_cfg.min_dist_curb_align_bwd_mm;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.curb_delta_angle_pos_u16f = p_colm_cfg->mexp_cfg.curb_delta_angle_pos_u16f;
    p_cola_subsystem_cfg->mexp_cfg.wall_params.curb_delta_angle_neg_u16f = p_colm_cfg->mexp_cfg.curb_delta_angle_neg_u16f;
    p_cola_subsystem_cfg->mexp_cfg.max_dist_to_obj_to_steer_mm = p_colm_cfg->mexp_cfg.earliest_dist_obj_to_steer_mm;
    p_cola_subsystem_cfg->mexp_cfg.driving_tube_lat_offset_mm = p_colm_cfg->mexp_cfg.driving_tube_lat_offset_mm;
    p_cola_subsystem_cfg->mexp_cfg.dist_lat_to_object_mm = p_colm_cfg->mexp_cfg.vehicle_safety_side_mm;
    p_cola_subsystem_cfg->mexp_cfg.min_dist_lat_to_object_mm = p_colm_cfg->mexp_cfg.vehicle_reduced_safety_side_mm;
    p_cola_subsystem_cfg->mexp_cfg.dist_longi_to_object_mm = p_colm_cfg->mexp_cfg.dist_longi_to_object_mm;
    p_cola_subsystem_cfg->mexp_cfg.incr_drv_dist_to_steer_mm = p_colm_cfg->mexp_cfg.incr_drv_dist_to_steer_mm;
    p_cola_subsystem_cfg->mexp_cfg.max_wheel_angle_fwd_u16f = p_colm_cfg->mexp_cfg.max_wheel_angle_fwd_u16f;
    p_cola_subsystem_cfg->mexp_cfg.max_wheel_angle_bwd_u16f = p_colm_cfg->mexp_cfg.max_wheel_angle_bwd_u16f;
    p_cola_subsystem_cfg->mexp_cfg.min_straight_dist_opposite_mm = p_colm_cfg->mexp_cfg.min_straight_dist_opposite_mm;
    if (p_dapm_cfg->vehicle_cfg.driver_side == CAPP_SIDE_RIGHT)
    {
        p_cola_subsystem_cfg->mexp_cfg.is_driver_on_right = TRUE;
    }
    else
    {
        p_cola_subsystem_cfg->mexp_cfg.is_driver_on_right = FALSE;
    }
    p_cola_subsystem_cfg->mexp_cfg.wall_params.min_dist_to_wall_on_driver_sid =
            p_colm_cfg->mexp_cfg.min_dist_to_wall_on_driver_sid;
    p_cola_subsystem_cfg->mexp_cfg.drv_dist_to_activate_exp_mm =
            p_colm_cfg->mexp_cfg.drv_dist_to_activate_exp_mm;
    p_cola_subsystem_cfg->mexp_cfg.max_driven_dist_for_exp_mm =
            p_colm_cfg->mexp_cfg.max_driven_dist_for_exp_mm;
    p_cola_subsystem_cfg->mexp_cfg.max_speed_for_exp_10thkph =
            p_colm_cfg->mexp_cfg.max_speed_for_exp_10thkph;
    p_cola_subsystem_cfg->mexp_cfg.mirror_folding_dependency =
            (bool_T)p_colm_cfg->mexp_cfg.mirror_folding_dependency;
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
    p_cola_subsystem_cfg->mexp_cfg.dyn_obstacle_hysteresis_mm =
            p_colm_cfg->mexp_cfg.dyn_obstacle_hysteresis_mm;
#endif
    p_cola_subsystem_cfg->mexp_cfg.obj_vel_constr_dist_mm = p_dapm_cfg->obj_vel_constr_dist_cm * 10U;
    p_cola_subsystem_cfg->mexp_cfg.obj_vel_constr_speed_100thkph = p_dapm_cfg->obj_vel_constr_speed_10thkph * 10U;

#  if (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON)
    p_cola_subsystem_cfg->mexp_cfg.min_long_safety_dist_to_ped_mm = (u16)(p_dapm_cfg->min_long_safety_dist_to_ped_cm * 10U);
    p_cola_subsystem_cfg->mexp_cfg.min_side_safety_dist_to_ped_mm = (u16)(p_dapm_cfg->min_side_safety_dist_to_ped_cm * 10U);
#  else
    p_cola_subsystem_cfg->mexp_cfg.min_long_safety_dist_to_ped_mm = 0;
    p_cola_subsystem_cfg->mexp_cfg.min_side_safety_dist_to_ped_mm = 0;
#  endif //(F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON)
    /* Source filter configuration for the exploration mode function planning part */
    ConvertSensorFilterCfgMexp(&p_cola_subsystem_cfg->mexp_cfg.plan_src_filter,
            &p_colm_cfg->mexp_cfg.sensor_src_filter);

    /* Source filter configuration for the exploration mode function collision part */
    ConvertSensorFilterCfgMexp(&p_cola_subsystem_cfg->mexp_cfg.coll_src_filter,
            &p_colm_cfg->mexp_cfg.collision_check_sensor_src_filter);
#endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

    p_cola_subsystem_cfg->colm_internal_cfg.veh_contour.safety_dist_front_rear_mm =
        p_colm_cfg->colm_intern_cfg.safety_dist_front_rear_mm;
    p_cola_subsystem_cfg->colm_internal_cfg.veh_contour.safety_dist_side_mm =
        p_colm_cfg->colm_intern_cfg.safety_dist_side_mm;
    p_cola_subsystem_cfg->colm_internal_cfg.veh_contour.safety_dist_mirrors_mm =
        p_colm_cfg->colm_intern_cfg.safety_distance_mirrors_mm;
    p_cola_subsystem_cfg->colm_internal_cfg.veh_contour.use_mirrors = (bool_T) p_colm_cfg->colm_intern_cfg.use_mirrors;

#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_cola_subsystem_cfg->colm_internal_cfg.is_side_braking_enabled = (bool_T) p_colm_cfg->colm_intern_cfg.is_side_braking_enabled;
#endif //(F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

#if (F_DAS_CORRECTIVE_STEERING_1== F_DAS_ON)
    p_cola_subsystem_cfg->ascp_cfg.speed_limit_100thkmh = p_colm_cfg->ascp_cfg.max_speed_kmh * 100;
    p_cola_subsystem_cfg->ascp_cfg.recommendation_orth_distance_mm = p_colm_cfg->ascp_cfg.dist_lat_to_object_steer_recommendation_cm *10;
    p_cola_subsystem_cfg->ascp_cfg.resistance_orth_distance_mm = p_colm_cfg->ascp_cfg.dist_lat_to_object_steer_resistance_cm  * 10 ;
    p_cola_subsystem_cfg->ascp_cfg.search_area_longitudinal_dist_max_mm = p_colm_cfg->ascp_cfg.search_area_longitudinal_dist_max_dm * 100;
    p_cola_subsystem_cfg->ascp_cfg.turning_radius_min_mm = p_colm_cfg->ascp_cfg.vehicle_turning_radius_min_dm *100;
    p_cola_subsystem_cfg->ascp_cfg.is_default_config = FALSE;
#endif /*(F_DAS_CORRECTIVE_STEERING_1== F_DAS_ON)*/

}
#endif //(F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void DAPM_CfgGetPflwCfg(const struct DAPM_pflw_cfg_S *const p_pflw_cfg_in,
                        const struct DAPM_dapm_cfg_S *const p_dapm_cfg,
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                        const struct DAPM_colm_cfg_S *p_cola_cfg,
#endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */
                        struct PFLM_config_S *const p_pflm_cfg_out)
{
    memset(p_pflm_cfg_out, 0, sizeof(*p_pflm_cfg_out));

    p_pflm_cfg_out->max_contour_deviation_mm = p_pflw_cfg_in->max_contour_deviation_mm;
    p_pflm_cfg_out->safety_distance_p4uh_mm = p_dapm_cfg->safety_distance_p4uh_mm;
    p_pflm_cfg_out->safety_distance_bda_mm = p_dapm_cfg->safety_distance_bda_mm;
    p_pflm_cfg_out->reduced_safety_mirror_folding_mm = p_dapm_cfg->reduced_safety_mirror_folding_mm;
    p_pflm_cfg_out->trigger_finish_tol_dist_bda_mm = p_dapm_cfg->path_follow_cfg.bda_dist_to_target_Trigger_regular_finish_cm * 10U;
    p_pflm_cfg_out->trigger_finish_tol_ang_bda_u16f = (u16)(p_dapm_cfg->path_follow_cfg.bda_angle_to_target_Trigger_regular_finish * 182U);
    p_pflm_cfg_out->max_replay_speed_bda_kph = p_dapm_cfg->max_replay_speed_kph_BDA;

    p_pflm_cfg_out->early_gear_change_tol_mm = p_dapm_cfg->early_gear_change_tol_mm;
    p_pflm_cfg_out->lot_tol_to_stop_mm = p_dapm_cfg->lot_tol_to_stop_mm;

#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_pflm_cfg_out->max_replay_speed_p4uh_kph = p_dapm_cfg->max_replay_speed_kph_PFLW;
    p_pflm_cfg_out->trigger_finish_tol_dist_p4uh_mm =  p_dapm_cfg->path_follow_cfg.p4uh_dist_to_target_Trigger_regular_finish_cm * 10U;
    p_pflm_cfg_out->trigger_finish_tol_ang_p4uh_u16f = (u16)(p_dapm_cfg->path_follow_cfg.p4uh_angle_to_target_Trigger_regular_finish * 182U);

    p_pflm_cfg_out->rear_axle_steering_coded_tp4u = (bool_T) p_dapm_cfg->rear_axle_steering_coded_tp4u;
#  endif //(F_DAS_P4U_HOME_1 == F_DAS_ON)

#  if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    p_pflm_cfg_out->safety_dist_hanging_threshold_mm = p_dapm_cfg->safety_dist_hanging_threshold_mm;
#  endif //(F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)

#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    p_pflm_cfg_out->safety_distance_undoexpl_mm = p_cola_cfg->mexp_cfg.vehicle_safety_side_mm;
    p_pflm_cfg_out->max_replay_speed_undoexpl_kph = p_cola_cfg->mexp_cfg.max_speed_for_exp_10thkph / 10;
#  else
    p_pflm_cfg_out->safety_distance_undoexpl_mm = 0;
#  endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    p_pflm_cfg_out->stopping_dist_to_object_mm = p_pflw_cfg_in->stopping_dist_to_object_mm;

#  if (F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON)
    p_pflm_cfg_out->min_long_safety_dist_to_ped_mm = p_dapm_cfg->min_long_safety_dist_to_ped_cm * 10;
    p_pflm_cfg_out->min_side_safety_dist_to_ped_mm = p_dapm_cfg->min_side_safety_dist_to_ped_cm * 10;
#  else
    p_pflm_cfg_out->min_long_safety_dist_to_ped_mm = 0;
    p_pflm_cfg_out->min_side_safety_dist_to_ped_mm = 0;
#  endif //(F_DAS_MAP_DYN_CAM_PD_1 == F_DAS_ON)

    p_pflm_cfg_out->path_blocked_time_out_ms = p_pflw_cfg_in->path_blocked_time_out_ms;
    p_pflm_cfg_out->obj_vel_constr_dist_mm = p_dapm_cfg->obj_vel_constr_dist_cm * 10;
    p_pflm_cfg_out->obj_vel_constr_speed_100thkph = p_dapm_cfg->obj_vel_constr_speed_10thkph * 10;
    p_pflm_cfg_out->max_curve_replay_speed_10th_kph = p_dapm_cfg->max_curve_replay_speed_10th_kph;
    
    if(IsMaxRearWheelAngleZero(p_dapm_cfg) == TRUE)
    {
        p_pflm_cfg_out->rear_axle_steering_coded_bda = 0;
    }
    else
    {
        p_pflm_cfg_out->rear_axle_steering_coded_bda = (bool_T) p_dapm_cfg->rear_axle_steering_coded_bda;
    }
    p_pflm_cfg_out->cut_hmi_path_at_coll = (bool_T) p_dapm_cfg->cut_hmi_path_at_coll;

    /* Backdrive assist version 1 sensor filter config */
    ConvertSensorFilterCfgTp4u(&p_pflm_cfg_out->sensor_filter_bda1, &p_dapm_cfg->path_follow_cfg.sensor_src_filter_bda_v1,LDAPM_MOD_PFLW_BDA_CONFIG_FILTER);
    /* Backdrive assist version 2 sensor filter config */
    ConvertSensorFilterCfgTp4u(&p_pflm_cfg_out->sensor_filter_bda2, &p_dapm_cfg->path_follow_cfg.sensor_src_filter_bda_v2,LDAPM_MOD_PFLW_BDA_CONFIG_FILTER);
    /* P4U Home sensor filter config */
    ConvertSensorFilterCfgTp4u(&p_pflm_cfg_out->sensor_filter_p4uh, &p_dapm_cfg->path_follow_cfg.sensor_src_filter_p4uh,LDAPM_MOD_PFLW_P4UH_CONFIG_FILTER);
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    /* UNDO Exploration sensor filter config*/
    ConvertSensorFilterCfgTp4u(&p_pflm_cfg_out->sensor_filter_undo_exp, &p_cola_cfg->mexp_cfg.collision_check_sensor_src_filter, LDAPM_MOD_MEXP_UNDO_EXPLORATION_CONFIG_FILTER);
#endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
}
#endif //(F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * \param[in] p_vdim_cfg, p_dapm_cfg, p_colm_cfg inputs 
 * \param[out] p_vdil_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetVdilCfg
 * get vdil Paramters 
 */
void DAPM_CfgGetVdilCfg(const struct DAPM_vdim_cfg_S *p_vdim_cfg,
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct VDIM_cfg_S *p_vdil_subsystem_cfg
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                       ,const struct DAPM_colm_cfg_S *p_colm_cfg
#endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                        )
{
#if (F_DAS_ULS_1 == F_DAS_ON)
    struct DAPM_svc_us_sensor_S temp_sensor_cfg_front[DAPM_MAX_SUPP_SENSORS_PER_SIDE];
    u8 temp_conf_sensors_front;
#endif //(F_DAS_ULS_1 == F_DAS_ON)
    u8 num_rear_sector;
    /* -> TUBE_CFG */
    p_vdil_subsystem_cfg->sect_cfg.tube_cfg.tube_safety_dist_cm =
            p_vdim_cfg->sect_cfg.sect_tube_cfg.tube_safety_dist_cm;
    p_vdil_subsystem_cfg->sect_cfg.tube_cfg.tube_type = (enum SECT_tube_type_E)
                p_vdim_cfg->sect_cfg.sect_tube_cfg.tube_type;

    /* fill p4uh parameters with the sensor source filter of P4UHome braking */
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    ConvertSensorFilterCfgP4uh(&p_vdil_subsystem_cfg->sect_cfg, &p_dapm_cfg->path_follow_cfg.sensor_src_filter_p4uh);
#endif //(F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    ConvertSensorFilterCfgExp(&p_vdil_subsystem_cfg->sect_cfg,&p_colm_cfg->mexp_cfg.collision_check_sensor_src_filter);
#endif //(F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)

    InitSectTrendAccousAndGraphical(p_vdil_subsystem_cfg, p_vdim_cfg);

#if (F_DAS_ULS_1 == F_DAS_ON)
    /* configuration of side sensor to determine scan state */
    if ((p_dapm_cfg->us_num_sensors.num_sensors_front > 4) && (p_dapm_cfg->us_num_sensors.num_sensors_rear > 4))
    {
        p_vdil_subsystem_cfg->sect_cfg.side_sensor_cfg.num_side_sensors = 2;
    }
    else if (p_dapm_cfg->us_num_sensors.num_sensors_front > 4)
    {
        p_vdil_subsystem_cfg->sect_cfg.side_sensor_cfg.num_side_sensors = 1;
    }
    else
    {
        p_vdil_subsystem_cfg->sect_cfg.side_sensor_cfg.num_side_sensors = 0;
    }
    /* configuration of side sensor to determine scan state */
    p_vdil_subsystem_cfg->sect_cfg.side_sensor_cfg.x_val_side_sensor_front_mm =
        p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_FRONT_ID].sensor_cfg[DAPM_SENSOR_CFG_SR].pose_p_x_mm;
    p_vdil_subsystem_cfg->sect_cfg.side_sensor_cfg.x_val_side_sensor_rear_mm =
        p_dapm_cfg->sensor_group_cfg[DAPM_SENSOR_GROUP_CFG_REAR_ID].sensor_cfg[DAPM_SENSOR_CFG_SR].pose_p_x_mm;
#endif //(F_DAS_ULS_1 == F_DAS_ON)
    p_vdil_subsystem_cfg->sect_cfg.dist_to_warn_in_contour_cm = p_vdim_cfg->sect_cfg.dist_to_warn_in_contour_cm;
    /* weak continuous tone speaker control value configuration */
    p_vdil_subsystem_cfg->sect_cfg.weak_ct_speaker_ctrl_value =
            p_vdim_cfg->sect_cfg.sect_acoustical_cfg.weak_ct_speaker_ctrl_value;
    p_vdil_subsystem_cfg->sect_cfg.map_pt_filter_cfg.sens_src_bm =
            DAPM_SvcConvertSensorSrcFilter(p_vdim_cfg->sect_cfg.sensor_src_filter);
    p_vdil_subsystem_cfg->sect_cfg.map_pt_filter_cfg.min_num_sources =
            p_vdim_cfg->sect_cfg.sensor_src_filter.min_sources;

    /* option to activate front sectors only with an active point with age 0 */
    p_vdil_subsystem_cfg->sect_cfg.activate_front_on_active_only =
        (bool_T)p_vdim_cfg->sect_cfg.activate_front_on_active_only;

    /* trailer hitch length configuration */
    p_vdil_subsystem_cfg->sect_cfg.trailer_hitch_cfg.trailer_hitch_length_cm = p_dapm_cfg->bumper_hitch_distance_cm;
    p_vdil_subsystem_cfg->sect_cfg.trailer_hitch_cfg.num_sect_trailer_hitch_span =
        p_vdim_cfg->sect_cfg.num_sect_trailer_hitch_span;
    /* hystersis parameters */
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_dist_time_a_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_dist_time_a_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_dist_time_d_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_dist_time_d_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.adj_sect_hyst_ac_cm =
            p_vdim_cfg->sect_hysteresis_cfg.adj_sect_hyst_ac_cm;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.adj_sect_hyst_inac_cm =
            p_vdim_cfg->sect_hysteresis_cfg.adj_sect_hyst_inac_cm;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_dist_ss_time_a_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_dist_ss_time_a_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_dist_ss_time_d_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_dist_ss_time_d_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_obj_ss_time_entry_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_obj_ss_time_entry_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_obj_ss_time_exit_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_obj_ss_time_exit_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_ushrp_obj_ss_time_entry_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_ushrp_obj_ss_time_entry_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_ushrp_obj_ss_time_exit_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_ushrp_obj_ss_time_exit_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_obj_time_entry_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_obj_time_entry_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_obj_time_exit_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_obj_time_exit_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_ushrp_obj_time_entry_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_ushrp_obj_time_entry_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_ushrp_obj_time_exit_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_ushrp_obj_time_exit_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.hyst_obj_time_fast_steer_ms =
            p_vdim_cfg->sect_hysteresis_cfg.hyst_obj_time_fast_steer_ms;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.min_v_wa_fast_hyst_u16fs =
            p_vdim_cfg->sect_hysteresis_cfg.min_v_wa_fast_hyst_u16fs;
    p_vdil_subsystem_cfg->sect_cfg.hystersis_cfg.sect_hyst_dist_cm =
            p_vdim_cfg->sect_hysteresis_cfg.sect_hyst_dist_cm;
    /* set SECT_shift_cfg_S on DAPM-level.*/
    for(num_rear_sector=0;num_rear_sector<A_DAS_NUM_SECTORS_REAR;num_rear_sector++)
    {
        p_vdil_subsystem_cfg->sect_cfg.rear_sector_shift[num_rear_sector].p0_shift_cm = p_vdim_cfg->sect_cfg.sect_rear_sector_shift[num_rear_sector].p1_shift_cm;
        p_vdil_subsystem_cfg->sect_cfg.rear_sector_shift[num_rear_sector].p0_shift_cm = p_vdim_cfg->sect_cfg.sect_rear_sector_shift[num_rear_sector].p1_shift_cm;
    }
    /* edge coverage configuration used in vdim */
    p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.min_active_wa_u16f = p_vdim_cfg->edgcov_min_wa_u16;
    p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.deact_hyst_wa_u16f = DEACT_EDG_COV_HYST_WHEEL_ANGLE;
    p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.max_active_dist_mm = p_vdim_cfg->edgcov_max_warning_dist_cm * 10;

#if (F_DAS_ULS_1 == F_DAS_ON)
    temp_conf_sensors_front = DAPM_SvcGetSensorCfg(&temp_sensor_cfg_front[0], p_dapm_cfg,
                                                    DAPM_SENSOR_GROUP_CFG_FRONT_ID);

    /* edge coverage mode configuration */
    if (p_vdim_cfg->edgcov_enable == FALSE)
    {
        p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.ext_acoust_mode= SECT_EAM_OFF;
    }
    else if (temp_conf_sensors_front == 0xFF)
    {
        /* sensor number not initialized (should not be reached) */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.ext_acoust_mode = SECT_EAM_OFF;
    }
    else if (temp_conf_sensors_front > 4)
    {
        p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.ext_acoust_mode = SECT_EAM_SIDE_FRONT;
    }
    else if (temp_conf_sensors_front > 2)
    {
        p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.ext_acoust_mode = SECT_EAM_FRONT_OUTER;
    }
    else
    {
        /* for edge coverage front sensors are needed */
        p_vdil_subsystem_cfg->sect_cfg.ext_acoust_cfg.ext_acoust_mode = SECT_EAM_OFF;
    }
#endif //(F_DAS_ULS_1 == F_DAS_ON)
    p_vdil_subsystem_cfg->sect_cfg.high_velo_cfg.min_high_velo_kph = p_vdim_cfg->sect_cfg.min_high_velo_ops_kmh;
    p_vdil_subsystem_cfg->sect_cfg.high_velo_cfg.high_velo_mode =
            (enum SECT_high_velo_mode_E) p_vdim_cfg->sect_cfg.high_velo_ops_mode;

    p_vdil_subsystem_cfg->sect_cfg.sync_scan_to_warn = (bool_T)p_vdim_cfg->sect_cfg.sync_scan_to_warn;
    p_vdil_subsystem_cfg->sect_cfg.use_spatial_alloc_on_start = (bool_T)p_vdim_cfg->sect_cfg.use_spatial_alloc_on_start;
    p_vdil_subsystem_cfg->sect_cfg.use_max_ct_for_min_lsp = (bool_T)p_vdim_cfg->sect_cfg.use_max_ct_for_min_lsp;
    p_vdil_subsystem_cfg->sect_cfg.use_sync_to_scan_in_ss_only = (bool_T)p_vdim_cfg->sect_cfg.use_sync_to_scan_in_ss_only;
    p_vdil_subsystem_cfg->sect_cfg.use_steerable_rear_axle = (bool_T)p_vdim_cfg->sect_cfg.use_steerable_rear_axle;
    p_vdil_subsystem_cfg->sect_cfg.enable_wall_detection = (bool_T)p_vdim_cfg->sect_cfg.enable_wall_detection;
#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    p_vdil_subsystem_cfg->tcdw_cfg.wheel_arc_max_warning_distance_mm = p_dapm_cfg->wheel_arc_max_warning_distance * 10U;
    p_vdil_subsystem_cfg->tcdw_cfg.wheel_parallel_max_warning_distance_mm = p_dapm_cfg->wheel_parallel_max_warning_distance * 10U;
    p_vdil_subsystem_cfg->tcdw_cfg.wheel_critical_distance_mm = p_dapm_cfg->wheel_critical_distance * 10U;
    p_vdil_subsystem_cfg->tcdw_cfg.wheel_max_warning_angle_u16f = MTLI_ConvRadToU16(MTLI_ConvDegToRad(p_dapm_cfg->wheel_max_warning_angle));
    p_vdil_subsystem_cfg->tcdw_cfg.wheel_tube_safety_mm = p_dapm_cfg->wheel_tube_safety * 10U;
    p_vdil_subsystem_cfg->tcdw_cfg.max_y_underbody_suppress_dist_mm = p_dapm_cfg->max_y_underbody_suppress_dist_mm;
#endif
}
#endif //(F_DAS_SECTOR_1 == F_DAS_ON)


#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
/**
 * \param[in] p_tanm_cfg, p_dapm_cfg inputs 
 * \param[out] p_tang_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetTangCfg
 * get Tang Paramters 
 */
void DAPM_CfgGetTangCfg(const struct DAPM_TANM_cfg_S *p_tanm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct TANM_cfg_S *p_tang_subsystem_cfg)
{
    p_tang_subsystem_cfg->tanm_master_cfg.hitch_angle_hmi_lim_factor = p_tanm_cfg->tanm_master_cfg.hitch_angle_safety_factor;
    p_tang_subsystem_cfg->tanm_master_cfg.v_lim_trailer_assist_10th_kph = p_tanm_cfg->tanm_master_cfg.v_lim_trailer_assist_10th_kph;
    p_tang_subsystem_cfg->tanm_master_cfg.v_max_trailer_cal_10th_kph = p_tanm_cfg->tanm_master_cfg.v_max_trailer_cal_10th_kph;
    p_tang_subsystem_cfg->tanm_master_cfg.suspend_est_abs_fwa_rate_degrees_s = (u16)p_tanm_cfg->tanm_master_cfg.suspend_est_abs_fwa_rate_degrees_s;
    if(IsMaxRearWheelAngleZero(p_dapm_cfg) == TRUE)
    {
        p_tang_subsystem_cfg->tanm_master_cfg.enable_rear_axis_steering_tang = 0;
    }
    else
    {
        p_tang_subsystem_cfg->tanm_master_cfg.enable_rear_axis_steering_tang = p_dapm_cfg->enable_rear_axis_steering_tang;
    }
    p_tang_subsystem_cfg->tanm_master_cfg.hitch_ang_dev_abort_dist_mm = p_dapm_cfg->reachable_hitch_angle_abort_distance_mm;
    p_tang_subsystem_cfg->tanm_master_cfg.hitch_ang_dev_abort_thr_u16f = p_dapm_cfg->reachable_hitch_angle_abort_threshold_u16f;
    p_tang_subsystem_cfg->tanm_master_cfg.cfg_max_available_hitch_angle_u16f = (u16)((p_tanm_cfg->tanm_master_cfg.hitch_angle_max_hmi)*182) ;
    p_tang_subsystem_cfg->tanm_master_cfg.hitch_angle_abort_factor = p_tanm_cfg->tanm_master_cfg.hitch_angle_abort_factor;
    p_tang_subsystem_cfg->tanm_master_cfg.trsd_recognition_level = p_dapm_cfg->trailer_recognition_mode;
    p_tang_subsystem_cfg->tanm_master_cfg.target_ang_margin_to_rev_ang_u16f = p_tanm_cfg->tanm_master_cfg.target_ang_margin_to_rev_ang_u16f;
    p_tang_subsystem_cfg->tanm_master_cfg.default_max_avail_ang_u16f = MTLI_ConvRadToU16Inl(MTLI_ConvDegToRadInl((f32)p_tanm_cfg->tanm_master_cfg.hitch_angle_direct_act_max_deg));
    p_tang_subsystem_cfg->hest_cfg.init_trailer_eff_wheelbase_mm = p_tanm_cfg->hest_cfg.init_trailer_eff_wheelbase_mm;
    p_tang_subsystem_cfg->hest_cfg.init_cov_hitch_angle = p_dapm_cfg->init_cov_hitch_angle;
    p_tang_subsystem_cfg->hest_cfg.init_cov_offset = p_dapm_cfg->init_cov_offset;
    p_tang_subsystem_cfg->hest_cfg.init_cov_effwb = p_dapm_cfg->init_cov_effwb;
    p_tang_subsystem_cfg->hest_cfg.process_cov_hitch_angle = p_dapm_cfg->process_cov_hitch_angle;
    p_tang_subsystem_cfg->hest_cfg.process_cov_offset = p_dapm_cfg->process_cov_offset;
    p_tang_subsystem_cfg->hest_cfg.process_cov_effwb = p_dapm_cfg->process_cov_effwb;
    p_tang_subsystem_cfg->hest_cfg.cov_threshold_offset = p_dapm_cfg->cov_threshold_offset;
    p_tang_subsystem_cfg->hest_cfg.cov_threshold_effwb = p_dapm_cfg->cov_threshold_effwb;
}
#endif //(F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
/**
 * \param[in] p_gmpm_cfg, p_dapm_cfg inputs 
 * \param[out] p_gmps_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetGmpsCfg
 * get gmps Paramters 
 */
void DAPM_CfgGetGmpsCfg(const struct DAPM_gmpm_cfg_S *p_gmpm_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct GMPM_cfg_S *p_gmps_subsystem_cfg)
{
    p_gmps_subsystem_cfg->max_ang_dev_before_replan = p_gmpm_cfg->max_ang_dev_before_replan;
    p_gmps_subsystem_cfg->max_dist_to_path_before_replan_mm = p_gmpm_cfg->max_dist_to_path_before_replan;
    p_gmps_subsystem_cfg->max_dist_plan_to_path_mm = p_gmpm_cfg->max_dist_plan_to_path_mm;
    p_gmps_subsystem_cfg->max_avoid_length_mm = p_gmpm_cfg->max_avoid_length_mm;
    p_gmps_subsystem_cfg->max_obst_avoid_cont_dev_p4uh_cm = p_gmpm_cfg->max_obst_avoid_cont_dev_p4uh_cm;
    p_gmps_subsystem_cfg->max_obst_avoid_cont_dev_bda_cm = p_gmpm_cfg->max_obst_avoid_cont_dev_bda_cm;
    p_gmps_subsystem_cfg->dist_to_strokes_end_obst_avoid = p_gmpm_cfg->dist_to_strokes_end_obst_avoid;
    p_gmps_subsystem_cfg->dist_to_obj_close_avoid_cm = p_gmpm_cfg->dist_to_obj_close_avoid_cm;
    p_gmps_subsystem_cfg->traj_max_lat_opt_curve_mm = p_gmpm_cfg->traj_max_lat_opt_curve_mm;
    p_gmps_subsystem_cfg->max_rear_wheel_ang_vel_u16f_s = p_dapm_cfg->vehicle_cfg.bw_ang_velocity;
    p_gmps_subsystem_cfg->max_proportional_front_angle_u16f = p_gmpm_cfg->max_proportional_front_angle_u16f;
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_gmps_subsystem_cfg->safety_distance_p4uh_mm = p_dapm_cfg->safety_distance_p4uh_mm;
    p_gmps_subsystem_cfg->safety_distance_bda_mm  = p_dapm_cfg->safety_distance_bda_mm;
    p_gmps_subsystem_cfg->reduced_safety_mirror_folding_mm  = p_dapm_cfg->reduced_safety_mirror_folding_mm;
    p_gmps_subsystem_cfg->max_driving_offer_speed_tp4u_100thkph = p_dapm_cfg->path_follow_cfg.max_driving_offer_speed_tp4u_10thkph * 10U;

    /* set collision avoidance safety for gmps.*/
    for(u8 num_safety = 0U; num_safety < 3U; num_safety++)
     {
        p_gmps_subsystem_cfg->side_safety_offset_p4uh_cm[num_safety] = p_gmpm_cfg->side_safety_offset_p4uh_cm[num_safety];
        p_gmps_subsystem_cfg->side_safety_offset_bda_cm[num_safety]  = p_gmpm_cfg->side_safety_offset_bda_cm[num_safety];
    }


    p_gmps_subsystem_cfg->rear_axle_steering_coded_bda = (bool_T) p_dapm_cfg->rear_axle_steering_coded_bda;
#endif //(F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    if(IsMaxRearWheelAngleZero(p_dapm_cfg) == TRUE)
    {
        p_gmps_subsystem_cfg->rear_axle_steering_coded_tp4u = 0;
    }
    else
    {
        p_gmps_subsystem_cfg->rear_axle_steering_coded_tp4u = (bool_T) p_dapm_cfg->rear_axle_steering_coded_tp4u;
    }
#endif //(F_DAS_P4U_HOME_1 == F_DAS_ON)
#if (F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    p_gmps_subsystem_cfg->safety_dist_hanging_threshold_mm = p_dapm_cfg->safety_dist_hanging_threshold_mm;
#endif //(F_DAS_MAP_STA_NFORM_2 == F_DAS_ON)
    p_gmps_subsystem_cfg->max_p2p_cont_dev_p4uh_mm =  p_gmpm_cfg->max_cont_dev_p2p_mm ;
    p_gmps_subsystem_cfg->prohibit_opp_plan_to_path = (bool_T) p_dapm_cfg->prohibit_opp_plan_to_path;
    p_gmps_subsystem_cfg->max_dir_change_ext_dist_mm = p_gmpm_cfg->max_dir_change_ext_dist_mm;

    ConvertSensorFilterCfgTp4u(&p_gmps_subsystem_cfg->sensor_filter_cfg_BDA.sensor_filter, &p_gmpm_cfg->sensor_src_filter_bda_v2,LDAPM_MOD_GMPS_BDA_CONFIG_FILTER);
    p_gmps_subsystem_cfg->sensor_filter_cfg_BDA.addCamOutOfDrivingTube = TRUE;
    ConvertSensorFilterCfgTp4u(&p_gmps_subsystem_cfg->sensor_filter_cfg_P4UH.sensor_filter, &p_gmpm_cfg->sensor_src_filter_p4uh,LDAPM_MOD_GMPS_P4UH_CONFIG_FILTER);
    p_gmps_subsystem_cfg->sensor_filter_cfg_P4UH.addCamOutOfDrivingTube = FALSE;
    p_gmps_subsystem_cfg->max_dist_to_stroke_mm = p_dapm_cfg->max_dist_to_stroke_mm;
    p_gmps_subsystem_cfg->enable_optimization_on_target_path = (bool_T) p_gmpm_cfg->enable_optimization_on_target_path;

}
#endif

#if ((F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON))
/**
 * \param[in] p_gmpm_cfg, p_dapm_cfg inputs 
 * \param[out] p_vtrm_subsystem_cfg output for fila paramter
 * @brief DAPM_CfgGetVtrmCfg
 * get vtrm Paramters 
 */
void DAPM_CfgGetVtrmCfg(
# if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    const struct DAPM_gmpm_cfg_S *p_gmpm_cfg, 
# endif /*(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg, 
                        struct VTRM_cfg_S *p_vtrm_subsystem_cfg)
{
    p_vtrm_subsystem_cfg->bda_del_max_ang_deviation_u16f = 0;
    p_vtrm_subsystem_cfg->bda_del_max_lat_deviation_mm = 0;
    p_vtrm_subsystem_cfg->tp4u_obstacle_avoidance_coded = p_dapm_cfg->tp4u_obstacle_avoidance_coded;
    p_vtrm_subsystem_cfg->suppress_offer_goal_dist_mm = p_dapm_cfg->suppress_offer_goal_dist_mm;

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    p_vtrm_subsystem_cfg->bda_max_rec_speed_100thkph = p_dapm_cfg->path_follow_cfg.bda_max_rec_speed_kph * 100;
    p_vtrm_subsystem_cfg->bda_del_max_ang_deviation_u16f = p_dapm_cfg->path_follow_cfg.bda_deletion_max_ang_dev_u16f;
    p_vtrm_subsystem_cfg->bda_del_max_lat_deviation_mm = p_dapm_cfg->path_follow_cfg.bda_deletion_max_lat_dev_mm;
    p_vtrm_subsystem_cfg->bda_del_extd_max_ang_deviation_u16f = p_dapm_cfg->path_follow_cfg.bda_deletion_extd_max_ang_dev_u16f;
    p_vtrm_subsystem_cfg->bda_del_extd_max_lat_deviation_mm = p_dapm_cfg->path_follow_cfg.bda_deletion_extd_max_lat_dev_mm;
    /* In VCON the param value is 60, but in ticket artf973698 BMW wants it 50, to confirm which parameter should be delivered */

    /* vehicle geometry */
    DAPM_SvcFillVehicleGeometry(&p_vtrm_subsystem_cfg->veh_geo, p_dapm_cfg);

# if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    p_vtrm_subsystem_cfg->p4u_home_max_rec_speed_100thkph = (u16) p_dapm_cfg->path_follow_cfg.max_rec_speed_p4uhome_kph * 100;
    p_vtrm_subsystem_cfg->p4u_home_max_rec_direction = (enum CAPP_dr_dir_E) p_dapm_cfg->path_follow_cfg.p4u_home_rec_direction;
    p_vtrm_subsystem_cfg->p4u_home_rec_max_dist_no_loc_mm = p_dapm_cfg->max_dist_no_loc_p4uh_rec_mm;
    p_vtrm_subsystem_cfg->p4u_home_replay_max_dist_no_loc_mm = (u32) p_dapm_cfg->replay_dist_without_loc_m * 1000;
    p_vtrm_subsystem_cfg->max_dist_p4uh_mm = (u32) p_dapm_cfg->max_dist_p4uh_rec_m * 1000;
    p_vtrm_subsystem_cfg->max_dist_all_tp4u_rec_mm = (u32) p_dapm_cfg->max_dist_all_tp4u_rec_m * 1000;
    p_vtrm_subsystem_cfg->p4uh_driv_dist_max_steer_mm = (u32) (p_dapm_cfg->p4uh_driv_dist_max_steer_m * 1000);
    p_vtrm_subsystem_cfg->p4uh_safety_distance_mm = p_dapm_cfg->safety_distance_p4uh_mm;
    p_vtrm_subsystem_cfg->p4uh_tight_area_lat_tol_mm = (u16) (p_dapm_cfg->p4uh_tight_area_lat_tol_cm * 10U);
    p_vtrm_subsystem_cfg->max_driving_offer_speed_tp4u_100thkph = p_dapm_cfg->path_follow_cfg.max_driving_offer_speed_tp4u_10thkph * 10U;
    p_vtrm_subsystem_cfg->enable_path_offer_mode_tp4u = (enum VTRC_p4uh_supported_offer_types_E) p_dapm_cfg->path_follow_cfg.enable_path_offer_mode_tp4u;
    p_vtrm_subsystem_cfg->enable_path_connection_tp4u = (bool_T)p_dapm_cfg->enable_path_connection_tp4u;
    p_vtrm_subsystem_cfg->tol_dist_path_connect_tp4u_mm = p_dapm_cfg->tol_dist_path_connect_tp4u_mm;
    p_vtrm_subsystem_cfg->tol_angle_path_connect_tp4u_u16f = p_dapm_cfg->tol_angle_path_connect_tp4u_u16f;

    /* use the GMPM P4UH config to determine accessibility */
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    ConvertSensorFilterCfgTp4u(&p_vtrm_subsystem_cfg->sensor_filter_accessibility_p4uh, &p_gmpm_cfg->sensor_src_filter_p4uh,LDAPM_MOD_VTRM_P4UH_CONFIG_FILTER);
    ConvertSensorFilterCfgTp4u(&p_vtrm_subsystem_cfg->sensor_filter_accessibility_bda_v2, &p_gmpm_cfg->sensor_src_filter_bda_v2,LDAPM_MOD_VTRM_BDA_CONFIG_FILTER);
#endif /*(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/

# endif /*(F_DAS_P4U_HOME_1 == F_DAS_ON)*/

#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
}
#endif

#if ((F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON))
/**
 * \param[in] p_film_cfg, p_dapm_cfg inputs 
 * \param[out] p_hmih_subsystem_cfg output for fila paramter and enable flags for different map view objects
 * @brief DAPM_CfgGetHmihCfg
 * get hmih Paramters 
 */
void DAPM_CfgGetHmihCfg(const struct DAPM_film_cfg_S *p_film_cfg, 
                        const struct DAPM_dapm_cfg_S *p_dapm_cfg,
                        struct HMIM_cfg_S *p_hmih_subsystem_cfg)
{
    
    struct CAPP_vehicle_geometry_S veh_geo_for_hmim;
    DAPM_SvcFillVehicleGeometry(&veh_geo_for_hmim, p_dapm_cfg);
    HMIM_SetVehicleCfg(&veh_geo_for_hmim);

#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    // wpvh config
    p_hmih_subsystem_cfg->wpvh_cfg.max_dist_after_slot_end_mm = p_film_cfg->psma_cfg.max_dist_para_af_sl_end_cm*10U;
    p_hmih_subsystem_cfg->wpvh_cfg.max_slot_length_side_mm = (u16)p_film_cfg->sdet_cfg.side_allowed_slot_len_max_mm;

#endif

#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
    p_hmih_subsystem_cfg->wpvh_cfg.enable_wp_visu_rear_axle_ref = p_dapm_cfg->enable_wp_visu_rear_axle_ref;
#endif

#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    // mpvh config
    p_hmih_subsystem_cfg->mpvh_cfg.mpob_cfg.deb_dyn_obj_disappear_ms =  p_dapm_cfg->deb_dyn_obj_disappear_ms;
    p_hmih_subsystem_cfg->mpvh_cfg.mpob_cfg.deb_sta_obj_disappear_ms =  p_dapm_cfg->deb_sta_obj_disappear_ms;
    p_hmih_subsystem_cfg->mpvh_cfg.mpob_cfg.max_deb_sta_obj_occluded_ms = p_dapm_cfg->max_deb_sta_obj_occluded_ms;
    p_hmih_subsystem_cfg->mpvh_cfg.mpob_cfg.sensor_source_filter =  (enum MPOB_source_filter_E)p_dapm_cfg->sensor_source_filter;
    
    // vocl config
    p_hmih_subsystem_cfg->vocl_cfg.enable_curb_visu =  p_dapm_cfg->enable_curb_visu;
    p_hmih_subsystem_cfg->vocl_cfg.enable_undef_obj_visu = p_dapm_cfg->enable_undef_obj_visu;
    p_hmih_subsystem_cfg->vocl_cfg.enable_wheel_stopper_visu = p_dapm_cfg->enable_wheel_stopper_visu;
#endif
}
#endif
