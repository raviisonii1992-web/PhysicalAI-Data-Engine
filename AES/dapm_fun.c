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

/**
 * \file DAPM_FUN.C
 *
 * \brief is the mini-DAPM representing the map and functional block of the
 * Driving Assistance Product Master module for the DAS system.
 */


/******************************************************************************/
/*                Include common and project definition header                */
/******************************************************************************/
#include "dstdbit.h"
#include "dstdbool.h"
#include "dstdint.h"
#include "dstring.h"
#include "dassert.h"
#include "tmp_pdf.h"                             /* Project definitions       */

#ifndef I_DAPM_SDF_H
#  error dapm_sdf.h must be included in tmp_pdf.h
#endif

/******************************************************************************/
/*                      Include headers of the component                      */
/******************************************************************************/
#include "dapm_fun.h"

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
#define DAPM_LOG_CALL(fun_id) \
    do { \
        st_dapm_fun_intern_data.act_bitmask[(fun_id) / 32U] |= (1UL << ((fun_id) % 32U)); \
    } while (0)
#endif
#include "dapm_tsk.h"
#include "dapm_f_l.h"
#include "dapm_typ.h"
#include "dapm_svc.h"
#include "dapm_fun_cfg.h"

/******************************************************************************/
/*                            Include other headers                           */
/******************************************************************************/
#include "gl2d.h"
#include "mtli.h"
#include "capp.h"
#if (F_DAS_ERRT_1 == F_DAS_ON)
#  include "errt.h"
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#  include "mtlifloat.h"
#endif

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
#include "mexp.h"
#endif

#if(F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
#  include "ooca.h" /* needed to fill devids */
#endif

#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
#  include "objc_lsr.h"
#endif
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
#  include "gmpm.h"
#  include "gmpm_zpy.h"
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
#  include "tanm.h"
#  include "tanc_zpy.h"
#  include "tanc_est_nvm.h"
#endif
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
#  include "vtrm.h"
#endif
#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
#  include "vtrm_vslam_input.h"
#endif
#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
#  include "lfsm.h"
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#  include "hmim.h"
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#  include "pflm.h"
#  include "pflc_zpy.h"
#endif
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
#  include "odoc.h"
#  include "odoc_zpy.h"
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#  include "vtrm_zpy.h"
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#  include "hmic_zpy.h"
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
#  include "rutm.h"
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  include "dapm_obj.h"
#  include "objm.h"
#endif
#include "dapm_canfd.h"
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
#  include "film.h"
#endif
#  if ((F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || \
       (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)|| (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON))
#    include "colm.h"
#  endif
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
#  include "efec_zpy.h"
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1) */
#if (F_DAS_SECTOR_1 == F_DAS_ON) || (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
#  include "vdim.h"
#  endif
#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  include "spoc.h"
#  include "das_version.h"
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#    include "vtrm_zpy2.h"
#  endif
#endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#    include "mopm.h"
#  endif
/* Include all the required serialized functions headers for Nvm data */
#include "serl_das_data_ids.h"
#include "serl_dstd.h"

#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
#  include "serl_das_filc_pout_nvm.h"
#endif /* (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
#include "thic.h"
#endif /* (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
#  include "serl_das_tanc_est_nvm.h"
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */

#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
#  include "serl_das_efec_nvm.h"
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
#    include "serl_das_vtrc_bda_nvm_slam.h"
#  else
#    include "serl_das_vtrc_bda_nvm_odom.h"
#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
#  include "serl_das_vtrc_p4uh_nvm.h"
#endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
#  include "dapm_lsm_zpy.h"
#endif

#if ((F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || \
     (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
#  include "colc_brk.h"
#endif

/******************************************************************************/
/*                   Definition of local symbolic constants                   */
/******************************************************************************/
/* minimum speed above which a reprogramming of the sensors is always allowed because the system is considered
 *  to be off.*/
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
    #define MIN_SPEED_REPROG_ALLOWED_100TH_KPH 4000
#else
    #define MIN_SPEED_REPROG_ALLOWED_100TH_KPH 5500
#endif
/* minimum distance to collision above which a reprogramming of the sensors is allowed if the control system isn't
 * active.*/
#define MIN_DTC_REPROG_ALLOWED_MM 900
#define MMPS_TO_10THKPH(a) ((a*36)/1000)

#define XSTR(x) STR(x)
#define STR(x) #x

/*********************************VDIL*****************************************/
# if(F_DAS_SECTOR_1 == F_DAS_ON)
/* defines the value for a infinite radius returned by the Tube-functions */
#define DAPM_TUBE_RADIUS_INFINITE  0xFFFFFFFFUL
/* maximum possible number of sectors */
#define DAPM_MAX_SECTORS_FRONT 8
#define DAPM_MAX_SECTORS_REAR 8
#define DAPM_MAX_SECTORS_SIDE 8

/* find out the max. sector-number of the allocations and set macro (used by DAPM) */
#if (DAPM_MAX_SECTORS_FRONT >= DAPM_MAX_SECTORS_REAR) && (DAPM_MAX_SECTORS_FRONT >= DAPM_MAX_SECTORS_SIDE)
#  define DAPM_MAX_SECTORS_ALLOC DAPM_MAX_SECTORS_FRONT
#elif (DAPM_MAX_SECTORS_REAR >= DAPM_MAX_SECTORS_FRONT) && (DAPM_MAX_SECTORS_REAR >= DAPM_MAX_SECTORS_SIDE)
#  define DAPM_MAX_SECTORS_ALLOC DAPM_MAX_SECTORS_REAR
#elif (DAPM_MAX_SECTORS_SIDE >= DAPM_MAX_SECTORS_FRONT) && (DAPM_MAX_SECTORS_SIDE >= DAPM_MAX_SECTORS_REAR)
#  define DAPM_MAX_SECTORS_ALLOC DAPM_MAX_SECTORS_SIDE
#else
#  error "unhandled SECTOR-config"
#endif

#if (A_DAS_NUM_SECTORS_FRONT > DAPM_MAX_SECTORS_FRONT) || \
    (A_DAS_NUM_SECTORS_REAR > DAPM_MAX_SECTORS_REAR)   || \
    (A_DAS_NUM_SECTORS_SIDE > DAPM_MAX_SECTORS_SIDE)
#  error "configured number of sectors not supported !"
#endif
#endif /*(F_DAS_SECTOR_1 == F_DAS_ON)*/

/*Cycles needed for 2s calculation*/
#define MAX_STANDSTILL_TIME_CYCLES  (2000 / A_DAS_FUN_CYCLE_TIME_MS) 
/******************************************************************************/
/*                  Definition of local function like macros                  */
/******************************************************************************/

/******************************************************************************/
/*          Definition of local types (typedef, enum, struct, union)          */
/******************************************************************************/
/** lists the master and submodules. Such an enumeration value can be used as an index into DAPM internal
 * st_dapm_master_states array to identify errors of the DAS system e.g. within the debugger.
 */
enum fun_master_list_E
{
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) || (F_DAS_SIMPLE_PATH_SEARCH_1 == F_DAS_ON)
    DAPM_FUN_ML_GMPM,       /**< represents the grid-map based Planing Master module. */
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    DAPM_FUN_ML_FILM,       /**< represents the Feature Interpretation Layer Master module. */
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    DAPM_FUN_ML_COLM,       /**< represents the Collision Avoidance Master module. */
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    DAPM_FUN_ML_MOPM,       /**< represents the Motion Planing Master module. */
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON) || (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    DAPM_FUN_ML_VDIM,       /**< represents the Vehicle Display Layer Master module */
#endif
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    DAPM_FUN_ML_VTRM,        /**< represents the Vehicle Trajectory Manager module */
#endif
#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    DAPM_FUN_ML_LFSM,        /**< represents the LSMS Functional Safety module */
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    DAPM_FUN_ML_HMIH,        /**< represents the HMIH module */
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    DAPM_FUN_ML_TANG,        /**< represents the TANG module */
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    DAPM_FUN_ML_THIA,        /**< represents the THIA module */
#endif
    DAPM_FUN_ML_MASTER_CNT  /**< represents the number of integrated master modules */
};

/**
 * defines a collection of pointers which are pointing to all distributed subsystem output object data necessary for
 * integration into the main DAPM..
 */
struct subsystem_output_ptrs_S
{
    const struct FILC_fcr_feature_correction_S *fila_fcr_obj;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    const struct FILC_psl_parking_slots_S *fila_psl_obj;
#endif
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    const struct FILC_efx_objects_list_S* p_fila_efx_obj;
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1) */
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    const struct MOPM_output_S *p_mopl_out;
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    const struct DAPM_thi_output_obj_S *dapm_thi_obj;
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
    const struct VDIM_output_S *p_vdil_out;
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    struct HMIM_output_S * p_hmim_output;
#endif
};

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) ||  (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) || \
    (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
struct man_op_requests_S
{
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    bool_T abort_maneuver;
    bool_T initialize_operator;
#  endif
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    bool_T reset_slots;
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    bool_T init_colm;
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    bool_T init_pflm;
#  endif
};
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * defines the auto-choose information of the system.
 */
struct auto_choose_data_S
{
    struct DAPM_auto_choose_filter_S filter; /**< specifies the auto-choose filter */
    struct DAPM_auto_choose_result_S result; /**< specifies the auto-choose result */
};
#endif

/*********************************VDIL*****************************************/
# if(F_DAS_SECTOR_1 == F_DAS_ON)
struct sector_reset_mask_S
{
    u8 front_sectors; /**< the front sectors are requested to be reseted. */
    u8 rear_sectors;  /**< the rear sectors are requested to be reseted. */
    u8 right_sectors; /**< the right side sectors are requested to be reseted. */
    u8 left_sectors;  /**< the left side sectors are requested to be reseted. */
};
/**
 * defines the criteria for the sector number decision matrix.
 */
enum sector_point_criteria_E
{
    SECT_CRIT_X,    /**< criteria based on sector point x-coordinate */
    SECT_CRIT_Y,    /**< criteria based on sector point y-coordinate */
    SECT_CRIT_THETA /**< criteria based on sector point angle */
};

/**
 * defines the structure for the "number of sectors"-decision matrix. This matrix helps to generalize the detection
 * of number of sectors according to their layout configuration.
 */
struct sect_num_decision_matrix_row_S
{
    u8 idx;
    enum sector_point_criteria_E crit;
    si8 decision_value[8]; /**< the actual criteria value:  \li 2 = don't care,
                                                            \li 0 = value equals 0,
                                                            \li 1 = value greater 0,
                                                            \li -1 = value less 0
                                                            \li -2 = n/a */
};

/**
 * defines a structure to generalize the concrete external sector configuration (the external configuration has the
 * sector number within the parameter name which is not usable for a generic algorithm). This allows write a generic
 * algorithm for dynamic sector configuration.
 */
struct sect_lo_params_S
{
    u8 p0_idx;
    u8 p1_idx;
    u8 attribute_idx;
};

/**
 * defines the structure of a sector configuration instruction needed for the algorithm for dynamic sector
 * configuration.
 */
struct sector_config_elem_S
{
    /** the locations of the layout parameters for the sector to configure. */
    const struct sect_lo_params_S *config_param;
    bool_T mirror;                               /**< the instruction if the sector shall be mirrored or not. */
};

#endif/*(F_DAS_SECTOR_1 == F_DAS_ON)*/
/*********************************VDIL*****************************************/

struct man_op_data_S
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) || \
    (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) || \
    (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    struct man_op_requests_S requests;
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    enum VCTC_lot_ctrl_mode_E lot_ctrl_mode_freedrive;
#endif
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
    enum VCTC_lot_ctrl_mode_E longitudinal_ctrl_mode;
#endif
    u32 operation_state_neg;
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    u32 driven_dist_check_act;
    u16 max_dr_dist_at_act_mm;
    u16 interrupt_stopping_dist_mm;
    u8 max_way_behind_hint_dm;
    enum DAPM_operation_abort_reason_E operation_abort_reason;
    enum DAPM_active_operator_E active_operator;
    enum DAPM_active_maneuver_E active_maneuver;
    enum DAPM_active_maneuver_E active_maneuver_old;
    enum DAPM_slot_search_mode_E slot_search_mode;
    enum CAPP_park_out_mode_E parkout_mode;
    bool_T req_lat_ctrl_active;
    bool_T req_lot_ctrl_active;
    bool_T req_rear_axle_ctrl;
    bool_T is_ctrl_sys_active;
    bool_T interrupted;
    bool_T is_transition_requested;
    bool_T external_resume_req;
    bool_T enable_movement_blockage_abort;
    bool_T force_gear_change;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    bool_T extern_path_to_follow_set;
#endif
#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
    bool_T extern_slam_me_active;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    enum CAPP_maneuver_strategy_E frozen_ms;
    u8 frozen_slot_id;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    enum DAPM_slot_search_mode_E slot_search_mode_old;
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    enum FILC_psl_forced_goal_align_x_E forced_goal_alignment;  /**< forces goal alignment if maneuver is GPF */
#endif
    enum CAPP_operation_state_E operation_state;
    enum CAPP_operation_state_E operation_state_old;
#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    u8 pathId;
    u8 prev_pathId;
    enum HMIC_hmi_waypoints_mode_E prev_hmi_waypoints_mode;
    enum HMIC_hmi_waypoints_mode_E hmi_waypoints_mode;
    struct HMIC_hmi_traj_input_S trajectory_in;
#endif
#if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    bool_T enable_active_parking_hmi;
#endif
#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    bool_T allow_safety_red_exp;
#endif
#if ((F_DAS_LONGI_PROFILE_2 == F_DAS_OFF) && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_OFF) && \
     (F_DAS_PATH_FOLLOWER_1 == F_DAS_OFF) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_OFF) && \
     (F_DAS_EXPLORATION_MODE_2 == F_DAS_OFF))
    bool_T dummy;
#endif
};
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
struct angle_corr_S
{
    /** @brief Slow stadstill indication flag */
    bool_T pre_standstill;
/** @brief Steering wheel angle */
    u16 max_wheel_angle_u16f;
    /** @brief Steering wheel angle */
    u16 wheel_angle_u16f;
    /** @brief Driving direction */
    enum CAPP_dr_dir_E driving_dir;
    /** @brief correction angle */
    u16 correction_angle_u16;
    /** @brief Valid correction angle is available */
    bool_T validity;
};
#endif

# if(F_DAS_SECTOR_1 == F_DAS_ON)
struct loc_dapm_vdi_intern_data_S
{
    struct DAPM_state_data_S state_obj;
    struct VDIC_sect_reconfig_S reconfig_obj;
    u16 min_dist_spa_front; /**< Minimal distance in the front sectors, Range: [0, 65535], Resolution: 1 mm. */
    u16 min_dist_spa_rear;  /**< Minimal distance in the rear sectors, Range: [0, 65535], Resolution: 1 mm. */
    u16 min_dist_spa_left;  /**< Minimal distance on the left sectors, Range: [0, 65535], Resolution: 1 mm. */
    u16 min_dist_spa_right; /**< Minimal distance on the right sectors, Range: [0, 65535], Resolution: 1 mm. */
    u16 min_dist_bpr_front; /**< Minimal distance for the front bumper, Range: [0, 65535], Resolution: 1 mm. */
    u16 min_dist_bpr_rear;  /**< Minimal distance for the rear bumper, Range: [0, 65535], Resolution: 1 mm. */
    u8 sect_fr_re_data_mux; /**< holds multiplexor values for VDIM front / rear sector dev-id data output. */
    u8 sect_ri_le_data_mux; /**< holds multiplexor values for VDIM right / left sector dev-id data output. */
    u8 num_front_sect;      /**< holds the number of configured front sectors */
    u8 num_rear_sect;       /**< holds the number of configured rear sectors */
    u8 num_side_sect;       /**< holds the number of configured side sectors */
    struct sector_reset_mask_S reset_sect_mask;     /**< holds the requests for reseting certain sector allocations as
                                                        triggered by the application. */
    bool_T is_reset_sides_and_scan_req; /** holds the request if the side and scan state shall be reseted */
    bool_T is_vdil_reconf_requested;
    u8 is_vdil_set_reconf_successful;
};
#endif/*(F_DAS_SECTOR_1 == F_DAS_ON)*/
struct intern_fun_data_S
{
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    struct ODOC_output_S odoc_output;
#endif
    struct man_op_data_S man_op_data;

#if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    struct DAPM_veh_input_S zpy_veh_input_buffer;
#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_input_S zpy_odot_in_buffer;
#  endif
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    struct ODOC_ext_input_S zpy_odot_ext_in_buffer;
#  endif
#  if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
    struct VTRC_me_slam_input_S zpy_me_slam_input;
    struct VTRC_me_slam_output_S zpy_me_slam_output;
#  endif

#endif

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
    u16 par_slot_ang_cor_ext_odo_u16f;
    struct angle_corr_S angle_corr_instance;
#endif
    /** holds the pointers to the output data buffers of all integrated mini-DAPMs. */
    struct subsystem_output_ptrs_S obj_ptrs;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    /**
     * holds the park slot information, i.e. all slots currently detected by the system. The slots are arranged in the
     * following way:
     * \li parking slots on the right of the vehicle are arranged in the next A_DAS_NUM_SLOTS_SIDE elements,
     * \li parking slots on the left of the vehicle are arranged in the first A_DAS_NUM_SLOTS_SIDE elements,
     * \li parking slots in front of the vehicle are arranged in the next 1 element.
     *
     * The parking slots are sorted longitudal, i.e. the nearest slot in the vehicles x-direction is at the first
     * element
     * relative to the starting index of its spatial allocation position mentioned above.
     */
    struct DAPM_park_slot_info_S psi[FILC_MAX_NUM_SLOTS];
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    /** holds the output of the DAPM-fun mini DAPM for the dapm-vct mini DAPM */
    struct VCTC_lat_lot_ctrl_input_S vct_in;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    struct VTRM_output_S vtrm_output;
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
    /** holds the output of the DAPM-fun mini DAPM for the dapm-uls mini DAPM */
    struct DAPM_fun_out_uls_in_S uls_in;
#endif
    /** holds the global state information */
    struct DAPM_state_data_S state_obj;

#if (F_DAS_ERRT_1 == F_DAS_ON)
    struct DAPM_svc_errt_data_S errt_data;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    const struct CAPP_waypoint_path_sliding_window_S *ptf;
    const struct CAPP_waypoint_path_S *ptf_full;
    u16* p_last_wp_id_on_sliding_window;

    const struct CAPP_waypoint_elevation_array_sliding_window_S *p_ptf_elevation;
    const struct CAPP_waypoint_elevation_array_S *p_ptf_elevation_full;

    const struct CAPP_waypoint_level_array_sliding_window_S *p_ptf_parking_levels;
    const struct CAPP_waypoint_level_array_S *p_ptf_parking_levels_full;

    const struct CAPP_waypoint_type_array_sliding_window_S *p_wp_types;

    const struct CAPP_waypoint_state_array_sliding_window_S *p_wp_states;

    const struct CAPP_action_point_array_S *p_action_points;
    const struct CAPP_action_point_array_S *p_action_points_full;

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    struct GMPM_output_S gmpm_output;  
    struct GMPM_input_S gmpm_input;
#  endif /*(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) || (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    struct CAPP_articulated_vehicle_S articulated_veh;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    const struct TANC_general_data_S* tang_obj;
    enum CAPP_operation_state_E tang_current_operation_state;       /**< Current state of the trailer assist operator */
    enum TANC_operation_abort_reason_E tang_operation_abort_reason; /**< Abort reason of current operation. */
    struct OBJC_cam_hitchangle_S dapm_tang_cam_inputs; /** CV3_5 trailer inputs. */
    u16 target_hitch_angle_u16f;
    bool_T is_tba_straight_mode;
    bool_T enable_forward_corrective_steering;
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */


#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    struct DAPM_thi_output_obj_S dapm_thi_obj;
    struct THIC_general_data_S thim_output;
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    struct FILC_psl_park_out_nvm_data_S proposed_park_out_data;
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
    bool_T enable_corrective_steering;
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct DAPM_bda_options_S bda_options;
    u32 bda_max_odom_rec_dist_mm;
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

    /* For the evaluation of clear map beyond dist */
    u32 driven_way_mm_old;
    u16 clear_dist_mm;
    u16 vehicle_lenth_mm;
    enum CAPP_dr_dir_E warn_dir_old;

    struct DAPM_lsms_out_obj_in_S lsms_out_obj_in;

#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
    struct GNSS_position_S curr_gps_pos;
    /**
     * \brief Indiates that \curr_gps_pos field contains valid value.
     */
    bool_T curr_gps_pos_is_valid;
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    u32 max_replay_dist_without_loc_mm ;
#endif
#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    u32 expl_driven_dist_mm;
    u32 expl_driven_dist_at_act_mm;
#endif
    u16 cmd_ext_wheel_ang_u16f;
#if (F_DAS_COLL_CHECK_MOV_OBJ_1 == F_DAS_ON)
    si32 dtc_dynamic_mm;
    si16 dyn_obj_speed_x_mms;
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
    u8 enable_kool_bm;
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    enum DAPM_activation_status_E man_act_status;
#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    u32 act_bitmask[DAPM_ACT_BITMASK_WORDS];
#endif
    u8 act_status_counter;
#endif
    enum CAPP_gear_lever_position_E gear_lever_pos;
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    enum DAPM_odom_mode_E ext_or_int_odom;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    enum VTRC_p4uh_localization_mode_E p4uhome_loc_mode;
    bool_T drive_to_start;
#endif
    /** holds the reverse gear information as received by the DAS inputs. */
    bool_T is_r_gear_in;
    bool_T is_park_out_active;
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    bool_T write_proposed_park_out_data;
#endif

#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    /* The hack for NFORM to detect a not so high carton box on the ground */
    u8 non_uls_low_obj_fs_distance_cm;
#endif


#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    /** holds the number of slots found on the right side of the vehicle. */
    u8 num_psi_found_right;
    /** holds the number of slots found on the left side of the vehicle. */
    u8 num_psi_found_left;
#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    /** holds the number of slots found in front of the vehicle. */
    u8 num_psi_found_front;
    u8 num_psi_found_rear;
#  endif
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    u8 frozen_trajectory_id;
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    u8 cyc_count_vct_out_fun_in_old;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    u8 is_veh_lot_ctrl_parking;
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    u8 is_veh_lot_ctrl_expo;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    u8 is_veh_lot_ctrl_path_follow;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    u8 is_veh_lot_ctrl_p4uh;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    u8 is_veh_lot_ctrl_trailer_ass;
#endif    
#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
    bool_T enable_line_mark_slot_det;
#endif
    bool_T external_finish_req;
#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    u16 zpyc_mux;
    bool_T send_uls_replay_data;
    bool_T send_functional_data;
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    struct SPOC_metadata_S zipy2_spoc;
    u8 lsmsVersionCnt;
#endif

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    u32 fun_update_timestamp_2us;
#  if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
    u32 zpy1_runtime;
#  endif
#  if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    u32 zpy2_runtime;
#  endif
#endif

    bool_T is_trailer_attached;

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_trailer;
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_pmo;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_bda;
#endif
#if  (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_efex;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    struct DAPM_nvm_set_S nvm_set_p4uhtraj;
    struct DAPM_nvm_set_S nvm_set_p4uhstat;
    struct DAPM_nvm_set_S internal_nvm_set_p4uhtraj_buffer[A_DAS_NUM_TRAINED_TRAJ];
    u8 nvm_p4uh_traj_id;
    u8 invalid_traj_id_call_cnt;
    u8 current_traj_id_displayed;
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
#  ifdef DESTD_BMW_USS_UCAP
    bool_T enable_rear_warning;
#  endif /* DESTD_BMW_USS_UCAP */
#endif /* (F_DAS_SECTOR_1 == F_DAS_ON) */
    u8 devid_slot_idx;
    u8 dapm_fun_update_counter;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    bool_T is_fila_active;
    u8 num_sensors_rear;
    u8 num_sensors_front;
    si8 out_temp_deg; /* Retain last valid external temperature. */
    u8 last_sent_slot_idx;
#endif
#if (F_DAS_SLOT_DET_EXTERNAL_GOAL_1 == F_DAS_ON)
    struct GL2D_frame_S external_goal_pos;
    bool_T set_external_goal_pos;
    enum CAPP_slot_align_E alignment;
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)

    enum FILC_fishbone_slot_det_mode_E fishbone_slot_det_mode;
    u8 cloud_slot_counter;
    u8 cloud_slot_id;
    bool_T cloud_slot_result;

#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    const struct VTRC_path_S *p_vtrj_path;
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    enum CAPP_operation_state_E cola_current_operation_state;
    enum COLC_operation_abort_reason_E cola_operation_abort_reason;
    bool_T park_sm_standby;                     /**< holds the information if the parking statemachine is in standby*/
    const struct COLM_output_S* cola_ptr;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    enum CAPP_operation_state_E mopl_current_operation_state;
    struct auto_choose_data_S ac_data;          /**< holds the current auto-choose data containing the filter as well                                                as the auto-choose result. */
    bool_T is_adjust_enabled;       /**< indicates if adjustment phase is needed at the end of the maneuver */
    u16 target_wa_u16f;
    u8 frozen_slot_id;
#endif/*F_DAS_MOPL_PLATFORM_1*/

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    bool_T enable_vocl_clustering;
#endif

# if(F_DAS_SECTOR_1 == F_DAS_ON)
struct loc_dapm_vdi_intern_data_S vdi_intern_data;
#endif/*(F_DAS_SECTOR_1 == F_DAS_ON)*/

};

/******************************************************************************/
/*                       Definition of local variables                        */
/******************************************************************************/

static struct intern_fun_data_S st_dapm_fun_intern_data;
static u8 time_since_standstill_1 = 0;
static bool_T standstill_prev = FALSE;

/******************************************************************************/
/*                     Definition of local constant data                      */
/******************************************************************************/

/*********************************VDIL*****************************************/
# if(F_DAS_SECTOR_1 == F_DAS_ON)

/**
 * the decision matrix to find the configured number of front sectors out of the external sector layout
 * configuration.
 *
 * First the criteria to check is represented. Second an array of decision values is specified whether the criteria
 * fits or not.
 *
 * The algorithm for determining the number of sectors starts at the last column of the decision value array and
 * will check the criteria column-wise. If all criteria fits within the decision values, the algorithm will stop and
 * the number of sectors is determined by the number of columns of the decision value array substracted by the
 * current column the algorithm stopped.
 *
 * Following decision values can occur in the matrix:
 * \li 2, i.e. criteria doesn't care,
 * \li 1, i.e. criteria is greater 0,
 * \li 0, i.e. criteria is equal 0,
 * \li -1, i.e. criteria is less 0,
 * \li -2, i.e. criteria not available.
 */
static const struct sect_num_decision_matrix_row_S sect_num_decision_matrix_fr[] =
{
    {DAPM_SECT_0_P0_CFG_ID_FRONT, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P0_CFG_ID_FRONT, SECT_CRIT_Y,        {1,  1,  1,  1,  1,  1,  0, -1}},
    {DAPM_SECT_0_P0_CFG_ID_FRONT, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P1_CFG_ID_FRONT, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P1_CFG_ID_FRONT, SECT_CRIT_Y,        {1,  1,  1,  1,  1,  1,  1,  1}},
    {DAPM_SECT_0_P1_CFG_ID_FRONT, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_1_P1_CFG_ID_FRONT, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  0,  0}},
    {DAPM_SECT_1_P1_CFG_ID_FRONT, SECT_CRIT_Y,        {1,  1,  1,  1,  0, -1,  0,  0}},
    {DAPM_SECT_1_P1_CFG_ID_FRONT, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_FRONT, SECT_CRIT_X,        {2,  2,  2,  2,  0,  0,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_FRONT, SECT_CRIT_Y,        {1,  1,  0, -1,  0,  0,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_FRONT, SECT_CRIT_THETA,    {2,  2,  2,  2,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_FRONT, SECT_CRIT_X,        {2,  2,  0,  0,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_FRONT, SECT_CRIT_Y,        {0, -1,  0,  0,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_FRONT, SECT_CRIT_THETA,    {2,  2,  0,  0,  0,  0,  0,  0}}
};
/**
 * the decision matrix to find the configured number of rear sectors out of the external sector layout
 * configuration.
 * \see #sect_num_decision_matrix_fr for details.
 */
static const struct sect_num_decision_matrix_row_S sector_num_decision_matrix_rear[] =
{
    {DAPM_SECT_0_P0_CFG_ID_REAR, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P0_CFG_ID_REAR, SECT_CRIT_Y,        {1,  1,  1,  1,  1,  1,  1,  1}},
    {DAPM_SECT_0_P0_CFG_ID_REAR, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P1_CFG_ID_REAR, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_0_P1_CFG_ID_REAR, SECT_CRIT_Y,        {1,  1,  1,  1,  1,  1,  0, -1}},
    {DAPM_SECT_0_P1_CFG_ID_REAR, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  2,  2}},
    {DAPM_SECT_1_P1_CFG_ID_REAR, SECT_CRIT_X,        {2,  2,  2,  2,  2,  2,  0,  0}},
    {DAPM_SECT_1_P1_CFG_ID_REAR, SECT_CRIT_Y,        {1,  1,  1,  1,  0, -1,  0,  0}},
    {DAPM_SECT_1_P1_CFG_ID_REAR, SECT_CRIT_THETA,    {2,  2,  2,  2,  2,  2,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_REAR, SECT_CRIT_X,        {2,  2,  2,  2,  0,  0,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_REAR, SECT_CRIT_Y,        {1,  1,  0, -1,  0,  0,  0,  0}},
    {DAPM_SECT_2_P1_CFG_ID_REAR, SECT_CRIT_THETA,    {2,  2,  2,  2,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_REAR, SECT_CRIT_X,        {2,  2,  0,  0,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_REAR, SECT_CRIT_Y,        {0, -1,  0,  0,  0,  0,  0,  0}},
    {DAPM_SECT_3_P1_CFG_ID_REAR, SECT_CRIT_THETA,    {2,  2,  0,  0,  0,  0,  0,  0}}
};
/**
 * the decision matrix to find the configured number of side sectors out of the external sector layout
 * configuration.
 * \see #sect_num_decision_matrix_fr for details.
 */
static const struct sect_num_decision_matrix_row_S sector_num_decision_matrix_side[] =
{
    {DAPM_SECT_0_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 2, 2, 2, 2, 2, 0}},
    {DAPM_SECT_0_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 2, 2, 2, 2, 2, 0}},
    {DAPM_SECT_0_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 2, 2, 2, 2, 2, 0}},
    {DAPM_SECT_1_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 2, 2, 2, 2, 0, 0}},
    {DAPM_SECT_1_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 2, 2, 2, 2, 0, 0}},
    {DAPM_SECT_1_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 2, 2, 2, 2, 0, 0}},
    {DAPM_SECT_2_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 2, 2, 2, 0, 0, 0}},
    {DAPM_SECT_2_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 2, 2, 2, 0, 0, 0}},
    {DAPM_SECT_2_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 2, 2, 2, 0, 0, 0}},
    {DAPM_SECT_3_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 2, 2, 0, 0, 0, 0}},
    {DAPM_SECT_3_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 2, 2, 0, 0, 0, 0}},
    {DAPM_SECT_3_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 2, 2, 0, 0, 0, 0}},
    {DAPM_SECT_4_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 2, 0, 0, 0, 0, 0}},
    {DAPM_SECT_4_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 2, 0, 0, 0, 0, 0}},
    {DAPM_SECT_4_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 2, 0, 0, 0, 0, 0}},
    {DAPM_SECT_5_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 2, 0, 0, 0, 0, 0, 0}},
    {DAPM_SECT_5_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 2, 0, 0, 0, 0, 0, 0}},
    {DAPM_SECT_5_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 2, 0, 0, 0, 0, 0, 0}},
    {DAPM_SECT_6_P1_CFG_ID_SIDE, SECT_CRIT_X,        {2, 0, 0, 0, 0, 0, 0, 0}},
    {DAPM_SECT_6_P1_CFG_ID_SIDE, SECT_CRIT_Y,        {2, 0, 0, 0, 0, 0, 0, 0}},
    {DAPM_SECT_6_P1_CFG_ID_SIDE, SECT_CRIT_THETA,    {2, 0, 0, 0, 0, 0, 0, 0}}
};
/**
 * holds the sector layout configuration for the front sectors in a generic way.
 *
 * The initializers are constructed using a fake address which can be determined at compile time. Since all addresses
 * are of type "u8 *", a generic algorithm can be supplied to support a dynamic sector configuration out of its layout
 * configuration. This array is a helper array to be used by #st_dapm_rear_sector_config_list.
 *
 * \see #SECT_LO_PARAM_LOC_FAKE
 */
static const struct sect_lo_params_S front_sect_lo_param_locs[] =
{
    {DAPM_SECT_0_P0_CFG_ID_FRONT, DAPM_SECT_0_P1_CFG_ID_FRONT, DAPM_SECT_0_ATTR_CFG_ID_FRONT},
    {DAPM_SECT_1_P1_CFG_ID_FRONT, DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_1_ATTR_CFG_ID_FRONT},
    {DAPM_SECT_2_P1_CFG_ID_FRONT, DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_2_ATTR_CFG_ID_FRONT},
    {DAPM_SECT_3_P1_CFG_ID_FRONT, DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_3_ATTR_CFG_ID_FRONT}
};
/**
 * holds the instructions to build a dynamic sector configuration for the front sectors.
 *
 * Each row in this array represents the configuration for a certain number of sectors. The number of sectors will be
 * determined beforehand out of the external sector layout configuration according to a defined decision matrix. The
 * determined number can be used as an index into this array to get the instruction to build the sector configuration
 * for the front side.
 *
 * It uses #front_sect_lo_param_locs to specify the location of the external sector layout configuration and if the
 * current sector shall be mirrored to the other side of the vehicles x-axis.
 */
static const struct sector_config_elem_S st_dapm_front_sector_cfg_list[][5] =
{
    {{NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], FALSE},  {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], FALSE},
        {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], TRUE},
        {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], TRUE},
     {&front_sect_lo_param_locs[2], FALSE},  {NULL,FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], TRUE},
     {&front_sect_lo_param_locs[2], TRUE},   {NULL,FALSE}, {NULL,FALSE}, },
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], TRUE},
     {&front_sect_lo_param_locs[2], TRUE},   {&front_sect_lo_param_locs[3], FALSE}, {NULL,FALSE}},
    {{&front_sect_lo_param_locs[0], TRUE},   {&front_sect_lo_param_locs[1], TRUE},
     {&front_sect_lo_param_locs[2], TRUE},   {&front_sect_lo_param_locs[3], TRUE}, {NULL,FALSE}}
};
/**
 * holds the sector layout configuration for the rear sectors in a generic way.
 *
 * \see #front_sect_lo_param_locs for details.
 */
static const struct sect_lo_params_S rear_sect_lo_param_locs[] =
{
    {DAPM_SECT_0_P0_CFG_ID_REAR, DAPM_SECT_0_P1_CFG_ID_REAR, DAPM_SECT_0_ATTR_CFG_ID_REAR},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_1_P1_CFG_ID_REAR, DAPM_SECT_1_ATTR_CFG_ID_REAR},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_2_P1_CFG_ID_REAR, DAPM_SECT_2_ATTR_CFG_ID_REAR},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_3_P1_CFG_ID_REAR, DAPM_SECT_3_ATTR_CFG_ID_REAR}
};
/**
 * holds the instructions to build a dynamic sector configuration for the rear sectors.
 * \see #st_dapm_front_sector_cfg_list for details.
 */
static const struct sector_config_elem_S st_dapm_rear_sector_config_list[][5] =
{
    {{NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], FALSE},   {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], FALSE},
        {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], TRUE},
        {NULL,FALSE}, {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], TRUE},
     {&rear_sect_lo_param_locs[2], FALSE},   {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], TRUE},
     {&rear_sect_lo_param_locs[2], TRUE},    {NULL,FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], TRUE},
     {&rear_sect_lo_param_locs[2], TRUE},    {&rear_sect_lo_param_locs[3], FALSE}, {NULL,FALSE}},
    {{&rear_sect_lo_param_locs[0], TRUE},    {&rear_sect_lo_param_locs[1], TRUE},
     {&rear_sect_lo_param_locs[2], TRUE},    {&rear_sect_lo_param_locs[3], TRUE}, {NULL,FALSE}}
};
/**
 * holds the sector layout configuration for the side sectors in a generic way.
 * \see #front_sect_lo_param_locs for details.
 * \note the p1 of the last used side sector has to be changed to NULL in the configuration algorithm, therefore this
 *          array is a non-constant array to allow a change of its element at runtime.
 */
static struct sect_lo_params_S side_sect_lo_param_locs[8] =
{
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_0_P1_CFG_ID_SIDE, DAPM_SECT_0_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_1_P1_CFG_ID_SIDE, DAPM_SECT_1_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_2_P1_CFG_ID_SIDE, DAPM_SECT_2_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_3_P1_CFG_ID_SIDE, DAPM_SECT_3_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_4_P1_CFG_ID_SIDE, DAPM_SECT_4_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_5_P1_CFG_ID_SIDE, DAPM_SECT_5_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_6_P1_CFG_ID_SIDE, DAPM_SECT_6_ATTR_CFG_ID_SIDE},
    {DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_NUM_POINT_CFG_IDS, DAPM_SECT_7_ATTR_CFG_ID_SIDE}
};

/**
 * holds the instructions to build a dynamic sector configuration for the side sectors.
 *
 * \see #st_dapm_front_sector_cfg_list for details.
 */
static const struct sector_config_elem_S st_dapm_side_sector_config_list[][9] =
{
    {{NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE},
        {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {&side_sect_lo_param_locs[3], TRUE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {&side_sect_lo_param_locs[3], TRUE},
            {&side_sect_lo_param_locs[4], TRUE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {&side_sect_lo_param_locs[3], TRUE},
            {&side_sect_lo_param_locs[4], TRUE},
            {&side_sect_lo_param_locs[5], TRUE},
            {NULL,FALSE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {&side_sect_lo_param_locs[3], TRUE},
            {&side_sect_lo_param_locs[4], TRUE},
            {&side_sect_lo_param_locs[5], TRUE},
            {&side_sect_lo_param_locs[6], TRUE},
            {NULL,FALSE},
            {NULL,FALSE}},
    {{&side_sect_lo_param_locs[0], TRUE},
            {&side_sect_lo_param_locs[1], TRUE},
            {&side_sect_lo_param_locs[2], TRUE},
            {&side_sect_lo_param_locs[3], TRUE},
            {&side_sect_lo_param_locs[4], TRUE},
            {&side_sect_lo_param_locs[5], TRUE},
            {&side_sect_lo_param_locs[6], TRUE},
            {&side_sect_lo_param_locs[7], TRUE},
            {NULL,FALSE}}
};
/*********************************VDIL*****************************************/
#endif/*(F_DAS_SECTOR_1 == F_DAS_ON)*/
/******************************************************************************/
/*                     Definition of dual core shared data                      */
/******************************************************************************/
#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
volatile bool_T gmpm_dc_is_gmpm_data_ready_tsk0; 
volatile bool_T dc_stop_wait_for_task0; 
volatile bool_T gmpm_task1_in_progress;  
#endif /*(F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)*/
/******************************************************************************/
/*                      Definition of exported variables                      */
/******************************************************************************/

/******************************************************************************/
/*                    Definition of exported constant data                    */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of local function prototypes                  */
/******************************************************************************/
static bool_T UpdateDapmFunState(bool_T ext_shutdown);
static bool_T GotoShutdown(bool_T ext_shutdown, const struct DAPM_state_data_S *fun_master_states,
                           bool_T all_gss_in_standby, bool_T all_gss_in_updating);
static void UpdatePreDeps(const struct DAPM_fun_input_S *fun_input);

static u16 GetClearMapBeyondDist(const struct ODOC_output_S *odoc_output, const bool_T is_steering_active);

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
static void GetFilaInput(struct FILM_input_S* const p_film_input,
                         const struct DAPM_fun_input_S* const p_fun_input);

enum FILC_psl_search_mode_E ConvertDapmToFilaSlotSearchMode(enum DAPM_slot_search_mode_E slot_search_mode);

static bool_T InitFila(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_film_cfg_S *p_film_cfg);

static void UpdateFila(const struct DAPM_fun_input_S* const p_fun_input);
#endif
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
static u8 CloseDistCornersNum (void);
#endif
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && (F_DAS_SECTOR_1 == F_DAS_ON))
static bool_T CheckSectorDistForMexpPause(void);
#endif
#endif
# if(F_DAS_SECTOR_1 == F_DAS_ON)
static bool_T InitVdil(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_vdim_cfg_S *p_vdim_cfg,
    #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                const struct DAPM_colm_cfg_S *p_colm_cfg,
    #endif
                u16 reduce_upa_collision_area_cm);
static void GetVdilInput(struct VDIM_input_S *vdil_input, const struct DAPM_fun_input_S *fun_input);
static void UpdateVdil(const struct DAPM_fun_input_S *fun_input);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
static void ResetInternalMoplData(void);
static bool_T InitMopl(const struct DAPM_dapm_cfg_S *const p_dapm_cfg, const struct DAPM_mopm_cfg_S *const p_mopm_cfg);
static void UpdateMopl(const struct DAPM_fun_input_S *const fun_input);
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
static void GetColaInput(struct COLM_input_S *const colm_input, const struct DAPM_fun_input_S *const fun_input);
static void UpdateCola(const struct DAPM_fun_input_S *fun_input);
#endif

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
static void reverseFramesAndElevationsInPlace(struct GL2D_frame32_S* frames, struct CAPP_waypoint_elevation_S* elevations, u8 num_frames);
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
static void UpdateHmih(const struct DAPM_fun_input_S *fun_input);
#endif

#if (F_DAS_TRAILER_ASSIST_1  == F_DAS_ON)
static void UpdateOperationStateTrailerAssist(void);
static void GetTangInput(struct TANM_input_S* const p_tanm_input,
                         const struct DAPM_fun_input_S* const p_fun_input);
static void UpdateTang(const struct DAPM_fun_input_S* const p_fun_input);
#endif

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
static void UpdateOperationStateTrailerHitching(const struct DAPM_fun_input_S *fun_input);
static void UpdateThia(const struct DAPM_fun_input_S* const fun_input);
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
static enum DAPM_goal_align_E GetGoalAlignment(enum FILC_psl_goal_alignment_x_E goal_alignment_x,
                                               bool_T goal_alignment_found);
static void FillPsi(struct DAPM_park_slot_info_S *result, const struct CAPP_parking_slot_S *slot);
static void FillPsiSorted(enum CAPP_spatial_alloc_E spat,
                          struct DAPM_park_slot_info_S *results,
                          u8 *num_results);
static void UpdateParkSlotInfo(void);
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
static void ResetManeuverData(void);
static void ExecuteDefaultOperator(const struct DAPM_fun_input_S *fun_input);

static void UpdateCtrlSystemRequests(const struct DAPM_fun_input_S *fun_input);
static void CheckCommonAbort(const struct DAPM_fun_input_S *fun_input);
static void UpdateCtrlSystemActive(const struct DAPM_fun_input_S *fun_input);

#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
static void AssignAbortReasonParking(void);
static void UpdateOperationStateParking(const struct DAPM_fun_input_S *fun_input);
#  endif
#  if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
static void UpdateOperationStateCola(const struct DAPM_fun_input_S *fun_input);
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
static void UpdateOperationStatePflw(void);
#  endif
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
static void SetSensorReprogAllowed(const struct DAPM_fun_input_S *fun_input);
#endif
static void UpdatePost(const struct DAPM_fun_input_S *fun_input);

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
static enum DAPM_activation_status_E GetSlotAcceptedStatus(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
                                                           bool_T allow_drive_to_pos_ok);
static enum DAPM_activation_status_E CheckActivateParking(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
    bool_T allow_drive_to_pos_ok);
#endif

#if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
static void CopyZpyFunInput(const struct DAPM_fun_input_S *fun_input);
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
static void GenerateDapmZpyFunData(void);
static void CollectZipyData1(void);
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
static void FillZpycDapmFunData(struct ZPYC_dapm_fun_data_S* zpy_fun_data);
static void FillZpycDasVersionData(struct ZPYC_das_version_S* zpy_das_version, const char* hash_str, const char* tag_str, const char* name_str);
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
static void FillZpycManOprData(struct ZPYC_maneuver_operator_data_S* zpy_man_opr);
#  endif
#  if (F_DAS_ERRT_1 == F_DAS_ON)
static bool_T FillZpycErrtData(struct ZPYC_errt_data_S* zpy_errt);
#  endif
static void CollectZipyData2(void);
#endif
static void GenerateFunDevIds(void);
static bool_T IsDataCorrect(const u8* byte_array, const struct SERL_DAS_data_id_S serl_das_data);

static bool_T IsTrailerAttached(void);

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
static void angleCorrAtStandstill(const struct ODOC_output_S *odoc_output);
#endif

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
static void fillVtrmInputFromGmpm(struct VTRM_planned_path_S* p_vtrm_planned_path,
                                  const struct GMPM_path_output_data_S* p_gmpm_path_output);
#endif

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
static void fillGmpmInputFromVtrm(struct GMPM_target_path_data_S* p_gmpm_target_path,
                                  const struct VTRM_target_path_data_S* p_vtrm_target_path);
#endif
#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
static void UpdateOperationStateExtOperator(void);
#endif

#if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
static void DAPM_ClearDcFlags(void);
#endif
/******************************************************************************/
/*                       Definition of local functions                        */
/******************************************************************************/

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) || (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
static void DAPM_UpdateArticulatedVehicleData(const struct DAPM_fun_input_S *fun_input)
{
    struct CAPP_articulated_vehicle_S *p_art_veh = &st_dapm_fun_intern_data.articulated_veh;

    (void)memset(&p_art_veh->towing_vehicle_unit, 0, sizeof(p_art_veh->towing_vehicle_unit));

    /* Map Towing Vehicle */
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_art_veh->towing_vehicle_unit.position = fun_input->odoc_output->veh_pos_si32;
    p_art_veh->towing_vehicle_unit.speed_100th_kmh = fun_input->odoc_output->veh_speed_100thkph;
    p_art_veh->towing_vehicle_unit.wheel_angle_front_u16f = fun_input->odoc_output->front_wheel_angle_u16f;
    p_art_veh->towing_vehicle_unit.wheel_angle_rear_u16f = MTLI_ConvAngSi16ToU16(fun_input->odoc_common_input->rear_axle_angle.angle_si16f);
    p_art_veh->towing_vehicle_unit.driving_direction = fun_input->odoc_output->warn_dir;
#endif
    p_art_veh->towing_vehicle_unit.gear_lever = st_dapm_fun_intern_data.gear_lever_pos;
    p_art_veh->towing_vehicle_unit.is_rear_axle_steering_available = fun_input->veh_in->is_rear_axle_ctrl_available;


    /* Map Attachments */
    p_art_veh->attached_device_rear = fun_input->veh_in->attached_device_rear;

    /* Map CV3.5 Camera Data and validate */
    (void*)memset(&st_dapm_fun_intern_data.dapm_tang_cam_inputs, 0, sizeof(st_dapm_fun_intern_data.dapm_tang_cam_inputs));
    XDAPM_RxCv35HitchAngleInput(&st_dapm_fun_intern_data.dapm_tang_cam_inputs);
    p_art_veh->is_yaw_articulation_angle_inp_available = (bool_T)(st_dapm_fun_intern_data.dapm_tang_cam_inputs.is_inp_available);

    if ((p_art_veh->is_yaw_articulation_angle_inp_available == TRUE) && 
        (st_dapm_fun_intern_data.dapm_tang_cam_inputs.enc_crc_16b == st_dapm_fun_intern_data.dapm_tang_cam_inputs.dec_crc_16b)) 
    {       
        p_art_veh->yaw_articulation_angle_measured_u16f = st_dapm_fun_intern_data.dapm_tang_cam_inputs.payload.hitch_angle_u16f;
        p_art_veh->yaw_articulation_angle_measured_uncertainty_u16 = st_dapm_fun_intern_data.dapm_tang_cam_inputs.payload.uncertainty_u16f;
        p_art_veh->yaw_articulation_angle_measured_timestamp_us = st_dapm_fun_intern_data.dapm_tang_cam_inputs.metadata.frame_timestamp_us;
        p_art_veh->is_yaw_articulation_angle_measured_valid = TRUE;
    } 
    else 
    {
        p_art_veh->is_yaw_articulation_angle_measured_valid = FALSE;
    }
}
#endif
static bool_T IsOperationStateFinal(void){

    bool_T result = FALSE;
    if ( (CAPP_OS_STEER_TO_TARGET == st_dapm_fun_intern_data.man_op_data.operation_state) ||
            (CAPP_OS_FINISHING == st_dapm_fun_intern_data.man_op_data.operation_state) ||
                (CAPP_OS_ABORTING == st_dapm_fun_intern_data.man_op_data.operation_state) )
    {
        result = TRUE;
    }

    return result;
}

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
static void angleCorrAtStandstill(const struct ODOC_output_S *odoc_output)
{
    const u16 wheel_angle_u16f = odoc_output->front_wheel_angle_u16f;
    const enum CAPP_dr_dir_E driv_dir = odoc_output->warn_dir;
    const bool_T is_max_correction_negative = (st_dapm_fun_intern_data.par_slot_ang_cor_ext_odo_u16f>MTLI_180DEG_U16F);
    u16 correction_angle_u16f;
    struct DAPM_park_slot_info_S psi;

    if((st_dapm_fun_intern_data.angle_corr_instance.pre_standstill !=
            odoc_output->slow_standstill))
    {
        if(FALSE != odoc_output->slow_standstill)
        {
            st_dapm_fun_intern_data.angle_corr_instance.wheel_angle_u16f = wheel_angle_u16f;
            st_dapm_fun_intern_data.angle_corr_instance.driving_dir = driv_dir;
        }
        else
        {
            if (st_dapm_fun_intern_data.angle_corr_instance.driving_dir != driv_dir)
            {
                /* Here is the transition from standstill to motion and change in driving direction. */
                const u16 double_max_fwa = 2 * st_dapm_fun_intern_data.angle_corr_instance.max_wheel_angle_u16f;
                u16 max_veh_ang_correction_u16f = MTLI_GetMinDeltaAngleU16(0, st_dapm_fun_intern_data.par_slot_ang_cor_ext_odo_u16f);
                correction_angle_u16f = MTLI_GetMinDeltaAngleU16(wheel_angle_u16f, st_dapm_fun_intern_data.angle_corr_instance.wheel_angle_u16f);
                correction_angle_u16f = MTLI_MulDivSatU16(correction_angle_u16f, max_veh_ang_correction_u16f, double_max_fwa);
                DAPM_GetFrozenParkSlotInfo(&psi);
                if ((psi.allocation ==  CAPP_SPA_LEFT) !=is_max_correction_negative)
                {
                    correction_angle_u16f = MTLI_NegateAngU16(correction_angle_u16f);
                }

                st_dapm_fun_intern_data.angle_corr_instance.correction_angle_u16 +=  correction_angle_u16f;
                st_dapm_fun_intern_data.angle_corr_instance.validity = TRUE;
            }
        }
    }
    st_dapm_fun_intern_data.angle_corr_instance.pre_standstill = odoc_output->slow_standstill;
}
#endif
#  if(F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * maps the CCS sector layout configuration to the internal VDIL sector configuration.
 * \param[out] sectors_to_config an array where the VDIL sector configuration shall be placed.
 *                               The user must allocate enough space to place all sectors.
 * \param[in] layout the start address for the CCS sector layout configuration.
 * \param[in] sector_config the sector configuration for a specific number of sectors
 * \param[in] front_sensor_config the VDIL sector configuration for the front sectors.
 *                                Only needed for side sector configuration, can be NULL otherwise.
 * \param[in] rear_sensor_config the VDIL sector configuration for the rear sectors.
 *                               Only needed for side sector configuration, can be NULL otherwise.
 */
static void ConfigSectors(struct SECT_sect_cfg_S *sectors_to_config,
                          const struct DAPM_sect_layout_cfg_S *layout,
                          const struct sector_config_elem_S *sector_config,
                          const struct SECT_sect_cfg_S *front_sensor_config,
                          const struct SECT_sect_cfg_S *rear_sensor_config)
{
    u8 i;
    u8 config_idx = 0;

    for (i = 0; (sector_config[i].config_param != NULL); i++)
    {
        const struct DAPM_sect_point_S *p0_loc = (sector_config[i].config_param->p0_idx < DAPM_SECT_NUM_POINT_CFG_IDS)?
                    &(layout->sector_points[sector_config[i].config_param->p0_idx]): NULL;
        const struct DAPM_sect_point_S *p1_loc = (sector_config[i].config_param->p1_idx < DAPM_SECT_NUM_POINT_CFG_IDS)?
                    &(layout->sector_points[sector_config[i].config_param->p1_idx]): NULL;
        if ((p0_loc == NULL) && (p1_loc == NULL))
        {
            /* pointer expected to point to some valid memory */
            XDAPM_FUN_ERRT((bool_T)(rear_sensor_config != NULL), ERRT_ASSERT);
            sectors_to_config[config_idx].sector.p1_mm = rear_sensor_config[0].sector.p0_mm;
            if (i > 0)
            {
                sectors_to_config[config_idx].sector.p0_mm = sectors_to_config[i - 1].sector.p1_mm;
            }
            else
            {
                /* pointer expected to point to some valid memory */
                XDAPM_FUN_ERRT((bool_T)(front_sensor_config != NULL), ERRT_ASSERT);
                sectors_to_config[config_idx].sector.p0_mm = front_sensor_config[0].sector.p1_mm;
            }
        }
        else if ((p0_loc == NULL) && (p1_loc != NULL))
        {
            sectors_to_config[config_idx].sector.p1_mm.p.x = p1_loc->x_mm;
            sectors_to_config[config_idx].sector.p1_mm.p.y = p1_loc->y_mm;
            sectors_to_config[config_idx].sector.p1_mm.ang_u16f = p1_loc->angle_u16f;
            if ((i == 0) || (config_idx == 0))
            {
                /* pointer expected to point to some valid memory */
                XDAPM_FUN_ERRT((bool_T)(front_sensor_config != NULL), ERRT_ASSERT);
                sectors_to_config[config_idx].sector.p0_mm = front_sensor_config[0].sector.p1_mm;
            }
            else
            {
                sectors_to_config[config_idx].sector.p0_mm = sectors_to_config[config_idx - 1].sector.p1_mm;
            }
        }

        else if ((p0_loc != NULL) && (p1_loc == NULL))
        {
            if(config_idx == 0)
            {
                /* config_idx expected to be > 0 to avoid invalid array access */
                XDAPM_FUN_ERRT((bool_T)(config_idx > 0), ERRT_ASSERT);
            }
            else
            {
                sectors_to_config[config_idx].sector.p1_mm = sectors_to_config[config_idx - 1].sector.p0_mm;
                sectors_to_config[config_idx].sector.p0_mm.p.x = p0_loc->x_mm;
                sectors_to_config[config_idx].sector.p0_mm.p.y = p0_loc->y_mm;
                sectors_to_config[config_idx].sector.p0_mm.ang_u16f = p0_loc->angle_u16f;
            }
        }
        /* else statement is not reachable */
        DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
                else if ((p0_loc != NULL) && (p1_loc != NULL))
                DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
        {
            sectors_to_config[config_idx].sector.p0_mm.p.x = p0_loc->x_mm;
            sectors_to_config[config_idx].sector.p0_mm.p.y = p0_loc->y_mm;
            sectors_to_config[config_idx].sector.p0_mm.ang_u16f = p0_loc->angle_u16f;
            sectors_to_config[config_idx].sector.p1_mm.p.x = p1_loc->x_mm;
            sectors_to_config[config_idx].sector.p1_mm.p.y = p1_loc->y_mm;
            sectors_to_config[config_idx].sector.p1_mm.ang_u16f = p1_loc->angle_u16f;
        }
        else
        {
            /* not possible */
        }
        sectors_to_config[config_idx].interval_tone_border_cm =
                layout->sector_it_border_cm_cfg[sector_config[i].config_param->attribute_idx];
        sectors_to_config[config_idx].continuous_tone_border_cm =
                layout->sector_ct_border_cm_cfg[sector_config[i].config_param->attribute_idx];
        sectors_to_config[config_idx].is_sector_active =
                layout->sector_active_cfg[sector_config[i].config_param->attribute_idx];
        sectors_to_config[config_idx].sector.p0_depth_mm =
                layout->sector_p0_depth_cm_cfg[sector_config[i].config_param->attribute_idx] * 10;
        sectors_to_config[config_idx].sector.p1_depth_mm =
                layout->sector_p1_depth_cm_cfg[sector_config[i].config_param->attribute_idx] * 10;
        sectors_to_config[config_idx].sector_group_id = config_idx;
        config_idx++;
    }

    for (i = config_idx; i > 0; i--)
    {
        u8 index = i - 1;
        if (sector_config[index].mirror != FALSE)
        {
            sectors_to_config[config_idx] = sectors_to_config[index];
            /* mirror previous sector along x-axis (y=0) */
            if (sectors_to_config[index].sector.p1_depth_mm != sectors_to_config[index].sector.p0_depth_mm)
            {
                sectors_to_config[config_idx].sector.p1_depth_mm = sectors_to_config[index].sector.p0_depth_mm;
            }
            else
            {
                sectors_to_config[config_idx].sector.p1_depth_mm = U16_MAX;
            }
            sectors_to_config[config_idx].sector.p1_mm.p.x = sectors_to_config[index].sector.p0_mm.p.x;
            sectors_to_config[config_idx].sector.p1_mm.p.y = (si16) -sectors_to_config[index].sector.p0_mm.p.y;
            sectors_to_config[config_idx].sector.p1_mm.ang_u16f =
                    (u16)(65536UL - (u32)sectors_to_config[index].sector.p0_mm.ang_u16f);
            if (sectors_to_config[index].sector.p1_depth_mm != sectors_to_config[index].sector.p0_depth_mm)
            {
                sectors_to_config[config_idx].sector.p0_depth_mm = sectors_to_config[index].sector.p1_depth_mm;
            }
            sectors_to_config[config_idx].sector.p0_mm.p.x = sectors_to_config[index].sector.p1_mm.p.x;
            sectors_to_config[config_idx].sector.p0_mm.p.y = (si16) -sectors_to_config[index].sector.p1_mm.p.y;
            sectors_to_config[config_idx].sector.p0_mm.ang_u16f =
                    (u16)(65536UL - (u32)sectors_to_config[index].sector.p1_mm.ang_u16f);
            sectors_to_config[config_idx].sector_group_id = config_idx;
            config_idx++;
        }
        else
        {
            if (sectors_to_config[index].sector.p1_depth_mm == sectors_to_config[index].sector.p0_depth_mm)
            {
                sectors_to_config[index].sector.p1_depth_mm = U16_MAX;
            }
        }
    }

    config_idx = 0;
    for (i = 0; (sector_config[i].config_param != NULL); i++)
    {
        if (sectors_to_config[config_idx].sector.p1_depth_mm == sectors_to_config[config_idx].sector.p0_depth_mm)
        {
            sectors_to_config[config_idx].sector.p1_depth_mm = U16_MAX;
        }
        config_idx++;
    }
}

/**
* returns the number of sectors according to the passed decision matrix.
* \param[in] layout the start address for the CCS sector layout configuration.
* \param[in] matrix the decision matrix to be used to get the number of sectors.
* \param[in] decision_matrix_row_count the row count of the decision matrix
*
* \return the number of sectors according the the passed decision matrix.
*/
static u8 GetNumberOfSectors(const struct DAPM_sect_layout_cfg_S *layout,
                             const struct sect_num_decision_matrix_row_S *matrix,
                             u8 decision_matrix_row_count)
{
    si8 i;
    u8 ret_val = 0;
    for (i = ((sizeof(matrix[0].decision_value) / sizeof(matrix[0].decision_value[0])) - 1); i >= 0; i--)
    {
        u8 j;
        bool_T decision_values_match = TRUE;
        for (j = 0; ((j < decision_matrix_row_count) && decision_values_match); j++)
        {
            si16 actual_value = 0;
            si16 computed_decision_value = 0;
            switch (matrix[j].crit)
            {
            case SECT_CRIT_X:
                actual_value = layout->sector_points[matrix[j].idx].x_mm;
                break;
            case SECT_CRIT_Y:
                actual_value = layout->sector_points[matrix[j].idx].y_mm;
                break;
            case SECT_CRIT_THETA:
                actual_value = layout->sector_points[matrix[j].idx].angle_u16f;
                break;
            default:
                /* criteria unknown */
                XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                break;
            }
            if (actual_value != 0)
            {
                computed_decision_value = actual_value / MTLI_AbsSatSi16(actual_value);
            }
            if ((matrix[j].decision_value[i] == -2) ||
                    ((matrix[j].decision_value[i] != 2) && (computed_decision_value != matrix[j].decision_value[i])))
            {
                decision_values_match = FALSE;
            }
        }
        if (decision_values_match != FALSE)
        {
            break;
        }
    }

    if (i >= 0)
    {
        ret_val = (sizeof(matrix[0].decision_value) / sizeof(matrix[0].decision_value[0])) - i;
    }
    return ret_val;
}

/**
* copies and converts the sector layout configuration from external VDIL configuration space into the
* internal VDIL configuration space.
*
* The sector layout is configured in the following steps:
* \li first the number of sectors for each spatial allocation (front,rear, sides) is determined according to the
* number of sector decision matrix.
* \li based on this number and the sector configuration list for the particular configuration the internal VDIL
* configuration is set up.
* \param[out] p_result_config a pointer to a buffer to be filled with the parameter values for sector layout
*                              configuration.
* \param[in] p_vdim_cfg a pointer to a buffer where the external VDIM configuration is read from.
* \param[in] p_dapm_cfg a pointer to a buffer where the external DAPM configuration is read from.
*/
static bool_T InitSectLayout(struct VDIM_cfg_S *p_result_config, const struct DAPM_vdim_cfg_S *p_vdim_cfg,
                             const struct DAPM_dapm_cfg_S *p_dapm_cfg)
{
    u8 i;
    bool_T ret_val = TRUE;
    struct SECT_sect_cfg_S temp_side_cfg[A_DAS_NUM_SECTORS_SIDE * 2];
    u8 table_value_backup;

    /* -> NUM_SECTOR_CFG */
    p_result_config->sect_cfg.num_sectors.num_sectors_front =
            GetNumberOfSectors(&p_vdim_cfg->sect_layout_cfg,
                               &sect_num_decision_matrix_fr[0],
            (sizeof(sect_num_decision_matrix_fr) /
             sizeof(sect_num_decision_matrix_fr[0])));
    p_result_config->sect_cfg.num_sectors.num_sectors_rear =
            GetNumberOfSectors(&p_vdim_cfg->sect_layout_cfg,
                               &sector_num_decision_matrix_rear[0],
            (sizeof(sector_num_decision_matrix_rear) /
             sizeof(sector_num_decision_matrix_rear[0])));
    p_result_config->sect_cfg.num_sectors.num_sectors_sides =
            GetNumberOfSectors(&p_vdim_cfg->sect_layout_cfg,
                               &sector_num_decision_matrix_side[0],
            (sizeof(sector_num_decision_matrix_side) /
             sizeof(sector_num_decision_matrix_side[0])));

    if ((p_result_config->sect_cfg.num_sectors.num_sectors_front != p_dapm_cfg->num_sectors.num_sectors_front) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_front >=
             (sizeof(st_dapm_front_sector_cfg_list) / sizeof(st_dapm_front_sector_cfg_list[0]))) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_front == 0) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_rear != p_dapm_cfg->num_sectors.num_sectors_rear) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_rear >=
             (sizeof(st_dapm_rear_sector_config_list) / sizeof(st_dapm_rear_sector_config_list[0]))) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_rear == 0) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides != p_dapm_cfg->num_sectors.num_sectors_side) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides >=
             (sizeof(st_dapm_side_sector_config_list) / sizeof(st_dapm_side_sector_config_list[0]))) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides == 0) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_front > A_DAS_NUM_SECTORS_FRONT) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_rear > A_DAS_NUM_SECTORS_REAR) ||
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides > A_DAS_NUM_SECTORS_SIDE))
    {
        /* configured static number of sectors doesn't match the number of sectors as determined out of the sector
* layout configuration */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        ret_val = FALSE;
    }

    st_dapm_fun_intern_data.vdi_intern_data.num_front_sect = p_result_config->sect_cfg.num_sectors.num_sectors_front;
    st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect = p_result_config->sect_cfg.num_sectors.num_sectors_rear;
    st_dapm_fun_intern_data.vdi_intern_data.num_side_sect = p_result_config->sect_cfg.num_sectors.num_sectors_sides;

    /* -> SECTOR_CFG */

    if (p_result_config->sect_cfg.num_sectors.num_sectors_front <= A_DAS_NUM_SECTORS_FRONT)
    {
        ConfigSectors(&p_result_config->sect_cfg.sector_front_cfg[0], &p_vdim_cfg->sect_layout_cfg,
                &st_dapm_front_sector_cfg_list[p_result_config->sect_cfg.num_sectors.num_sectors_front][0],
                NULL, NULL);
    }
    else
    {
        /* invalid number of front sectors */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        ret_val = FALSE;
    }

    if (p_result_config->sect_cfg.num_sectors.num_sectors_rear <= A_DAS_NUM_SECTORS_REAR)
    {
        ConfigSectors(&p_result_config->sect_cfg.sector_rear_cfg[0], &p_vdim_cfg->sect_layout_cfg,
                &st_dapm_rear_sector_config_list[p_result_config->sect_cfg.num_sectors.num_sectors_rear][0],
                NULL, NULL);
    }
    else
    {
        /* invalid number of rear sectors */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        ret_val = FALSE;
    }

    if ((p_result_config->sect_cfg.num_sectors.num_sectors_sides <= A_DAS_NUM_SECTORS_SIDE) &&
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides > 0))
    {
        table_value_backup = side_sect_lo_param_locs[p_result_config->sect_cfg.num_sectors.num_sectors_sides - 1].p1_idx;
    }

    if ((p_result_config->sect_cfg.num_sectors.num_sectors_sides <= A_DAS_NUM_SECTORS_SIDE) &&
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides > 0))
    {
        /* the last left/right sector has no P0/P1 => set also P1 of the last side sector to NULL */
        side_sect_lo_param_locs[p_result_config->sect_cfg.num_sectors.num_sectors_sides - 1].p1_idx =
                DAPM_SECT_NUM_POINT_CFG_IDS;
        ConfigSectors(&temp_side_cfg[0], &p_vdim_cfg->sect_layout_cfg,
                &st_dapm_side_sector_config_list[p_result_config->sect_cfg.num_sectors.num_sectors_sides][0],
                &p_result_config->sect_cfg.sector_front_cfg[0],
                &p_result_config->sect_cfg.sector_rear_cfg[0]);
        for (i = p_result_config->sect_cfg.num_sectors.num_sectors_sides;
             i < (p_result_config->sect_cfg.num_sectors.num_sectors_sides * 2); i++)
        {
            si8 right_sector_idx = (si8) ((p_result_config->sect_cfg.num_sectors.num_sectors_sides  * 2) - i - 1);

            /* This will be always true as the upper condition protects num_sectors_sides*/
            DAPM_DBL_BULLSEYE_DECI_COVERAGE_CHECK
                    if ((right_sector_idx >= 0) && (right_sector_idx < A_DAS_NUM_SECTORS_SIDE))
                    DAPM_EBL_BULLSEYE_DECI_COVERAGE_CHECK
            {
                p_result_config->sect_cfg.sector_right_cfg[right_sector_idx] = temp_side_cfg[i];
                p_result_config->sect_cfg.sector_right_cfg[right_sector_idx].sector_group_id = right_sector_idx;
            }
        }

        for (i = 0; i < p_result_config->sect_cfg.num_sectors.num_sectors_sides; i++)
        {
            p_result_config->sect_cfg.sector_left_cfg[i] = temp_side_cfg[i];
        }
    }
    else
    {
        /* invalid number of side sectors */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        ret_val = FALSE;
    }
    if ((p_result_config->sect_cfg.num_sectors.num_sectors_sides <= A_DAS_NUM_SECTORS_SIDE) &&
            (p_result_config->sect_cfg.num_sectors.num_sectors_sides > 0))
    {
        side_sect_lo_param_locs[p_result_config->sect_cfg.num_sectors.num_sectors_sides - 1].p1_idx = table_value_backup;
    }
    return ret_val;
}

/**
 * copies the external VDIL interval border, continuous border configuration for front and
 * rear sectors into the internal VDIL configuration space.
 * \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
 * \param[in] spat the spatial allocation, could be rear or front.
 * \param[in] config_param_space the configuration instruction element to read the instructions from.
 * \param[in] ct specifies if the function call is for the continuous tone border.
 * \param[in] num_sects specifies the configured number of sectors per spatial allocation.
 */
static void SetSectItCtBorderSpaCfgFrRe(const struct DAPM_sect_reconfig_S *p_sect_cfg, enum VDIC_spatial_alloc_E spat,
                                        const struct sector_config_elem_S *config_param_space, bool_T ct,
                                        u8 num_sects)
{
    u8 temp_u8[DAPM_MAX_SECTORS_ALLOC];
    u8 i;
    XDAPM_FUN_ERRT(p_sect_cfg != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    (void) memset(&temp_u8[0], 0, sizeof(temp_u8));
    for (i = 0; (config_param_space[i].config_param != NULL); i++)
    {
        if (FALSE != ct)
        {
            temp_u8[i] = p_sect_cfg->sector_ct_border_cfg[config_param_space[i].config_param->attribute_idx];
        }
        else
        {
            temp_u8[i] = p_sect_cfg->sector_it_border_cfg[config_param_space[i].config_param->attribute_idx];
        }
        if (FALSE != config_param_space[i].mirror)
        {
            temp_u8[num_sects - 1 - i] = temp_u8[i];
        }
    }
    if (FALSE != ct)
    {
        if (VDIC_SPA_FRONT == spat)
        {
            (void) memcpy( &(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_front_cfg[0]), &(temp_u8[0]),
                    sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_front_cfg));
        }
        else if (VDIC_SPA_REAR == spat)
        {
            (void) memcpy( &(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_rear_cfg[0]), &(temp_u8[0]),
                    sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_rear_cfg));
        }
    }
    else
    {
        if (VDIC_SPA_FRONT == spat)
        {
            (void) memcpy( &(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_front_cfg[0]), &(temp_u8[0]),
                    sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_front_cfg));
        }
        else if (VDIC_SPA_REAR == spat)
        {
            (void) memcpy( &(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_rear_cfg[0]), &(temp_u8[0]),
                    sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_rear_cfg));
        }
    }
}

/**
* copies the external VDIL activity configuration for side sectors into the internal VDIL configuration space.
* \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
* \param[in] spat the spatial allocation, could be rear or front.
* \param[in] config_param_space the configuration instruction element to read the instructions from.
* \param[in] num_sects specifies the configured number of sectors per spatial allocation.
*/
static void SetSectActivitySpaCfg(const struct DAPM_sect_reconfig_S *p_sect_cfg, enum VDIC_spatial_alloc_E spat,
                                  const struct sector_config_elem_S *config_param_space, u8 num_sects)
{
    u8 i;
    bool_T temp_bool[DAPM_MAX_SECTORS_ALLOC];
    XDAPM_FUN_ERRT(p_sect_cfg  != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    (void)memset(&temp_bool[0], 0, sizeof(temp_bool));
    for (i = 0; (config_param_space[i].config_param != NULL); i++)
    {
        temp_bool[i] = p_sect_cfg->sector_active_cfg[config_param_space[i].config_param->attribute_idx];
        if ((VDIC_SPA_LEFT != spat) && (VDIC_SPA_RIGHT != spat) && (config_param_space[i].mirror != FALSE))
        {
            temp_bool[num_sects - 1 - i] = temp_bool[i];
        }
    }
    switch (spat)
    {
    case VDIC_SPA_FRONT:
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_front_cfg[0]), &(temp_bool[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_front_cfg));
        break;
    case VDIC_SPA_REAR:
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_rear_cfg[0]), &(temp_bool[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_rear_cfg));
        break;
    case VDIC_SPA_LEFT:
    case VDIC_SPA_RIGHT:
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_left_cfg[0]), &(temp_bool[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_left_cfg));
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_right_cfg[0]), &(temp_bool[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_active_right_cfg));
        break;
    default:
        break;
    }
}

/**
* copies the external VDIL interval border, continuous border configuration for side sectors
* into the internal VDIL configuration space.
* \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
* \param[in] config_param_space the configuration instruction element to read the instructions from.
* \param[in] ct specifies if the function call is for the continuous tone border.
*/
static void SetSectItCtBorderSpaCfgSide(const struct DAPM_sect_reconfig_S *p_sect_cfg,
                                        const struct sector_config_elem_S *config_param_space, bool_T ct)
{
    u8 temp_u8[DAPM_MAX_SECTORS_ALLOC];
    u8 i;
    XDAPM_FUN_ERRT(p_sect_cfg  != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    (void)memset(&temp_u8[0], 0, sizeof(temp_u8));
    for (i = 0; (config_param_space[i].config_param != NULL); i++)
    {
        if (ct != FALSE)
        {
            temp_u8[i] = p_sect_cfg->sector_ct_border_cfg[config_param_space[i].config_param->attribute_idx];
        }
        else
        {
            temp_u8[i] = p_sect_cfg->sector_it_border_cfg[config_param_space[i].config_param->attribute_idx];
        }
    }
    if (ct != FALSE)
    {
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_left_cfg[0]), &(temp_u8[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_left_cfg));
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_right_cfg[0]), &(temp_u8[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_ct_border_right_cfg));
    }
    else
    {
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_left_cfg[0]), &(temp_u8[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_left_cfg));
        (void) memcpy(&(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_right_cfg[0]), &(temp_u8[0]),
                sizeof(st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.sector_it_border_right_cfg));
    }
}

/**
* copies the external VDIL interval border, continuous border configuration for front and
* rear sectors into the internal VDIL configuration space.
* \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
* \param[in] p_it_ct_fr_re the internal VDIL configuration
* \param[in] spat the spatial allocation, could be rear or front.
* \param[in] config_param_space the configuration instruction element to read the instructions from.
* \param[in] ct specifies if the function call is for the continuous tone border.
* \param[in] num_sects specifies the configured number of sectors per spatial allocation.
*/
static void GetSectItCtBorderSpaCfgFrRe(const struct VDIC_sect_reconfig_S *p_sect_cfg, u16 * const p_it_ct_fr_re,
                                        enum VDIC_spatial_alloc_E spat, const struct sector_config_elem_S *config_param_space,
                                        bool_T ct, u8 num_sects)
{
    u8 i;
    XDAPM_FUN_ERRT(p_sect_cfg != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(p_it_ct_fr_re != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    for (i = 0; (config_param_space[i].config_param != NULL); i++)
    {
        if (ct != FALSE)
        {
            if(VDIC_SPA_FRONT == spat)
            {
                p_it_ct_fr_re[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_ct_border_front_cfg[i];
            }
            else if (VDIC_SPA_REAR == spat)
            {
                p_it_ct_fr_re[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_ct_border_rear_cfg[i];
            }
        }
        else
        {
            if(VDIC_SPA_FRONT == spat)
            {
                p_it_ct_fr_re[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_it_border_front_cfg[i];
            }
            else if (VDIC_SPA_REAR == spat)
            {
                p_it_ct_fr_re[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_it_border_rear_cfg[i];
            }
        }
        if (config_param_space[i].mirror != FALSE)
        {
            p_it_ct_fr_re[num_sects - 1 - i] = p_it_ct_fr_re[i];
        }
    }
}

/**
* copies the external VDIL interval border, continuous border configuration for front and
* rear sectors into the internal VDIL configuration space.
* \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
* \param[in] p_it_ct_side the internal VDIL configuration
* \param[in] config_param_space the configuration instruction element to read the instructions from.
* \param[in] ct specifies if the function call is for the continuous tone border.
* \param[in] num_sects specifies the configured number of sectors per spatial allocation.
*/
static void GetSectItCtBorderSpaCfgSide(const struct VDIC_sect_reconfig_S *p_sect_cfg, u16 * const p_it_ct_side,
                                        const struct sector_config_elem_S *config_param_space, bool_T ct)
{
    u8 i;
    u8 size_side_ct = sizeof(p_sect_cfg->sector_ct_border_left_cfg) / sizeof(p_sect_cfg->sector_ct_border_left_cfg[0]);
    u8 size_side_it = sizeof(p_sect_cfg->sector_it_border_left_cfg) / sizeof(p_sect_cfg->sector_it_border_left_cfg[0]);
    XDAPM_FUN_ERRT(p_sect_cfg != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(p_it_ct_side != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    for (i = 0; ((config_param_space[i].config_param != NULL) && (i < A_DAS_NUM_SECTORS_SIDE)); i++)
    {
        if (ct != FALSE)
        {
            if (i > size_side_ct)
            {
                p_it_ct_side[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_ct_border_left_cfg[i];
            }
            else
            {
                p_it_ct_side[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_ct_border_right_cfg[i];
            }
        }
        else
        {
            if (i > size_side_it)
            {
                p_it_ct_side[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_it_border_left_cfg[i];
            }
            else
            {
                p_it_ct_side[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_it_border_right_cfg[i];
            }
        }
    }
}

/**
* copies the external VDIL interval border, continuous border configuration for front and
* rear sectors into the internal VDIL configuration space.
* \param[in] p_sect_cfg the external VDIL configuration where to read the VDIL configuration from.
* \param[in] p_activity the internal VDIL configuration
* \param[in] spat the spatial allocation, could be rear or front.
* \param[in] config_param_space the configuration instruction element to read the instructions from.
* \param[in] ct specifies if the function call is for the continuous tone border.
* \param[in] num_sects specifies the configured number of sectors per spatial allocation.
*/
static void GetSectActivitySpaCfg(const struct VDIC_sect_reconfig_S *p_sect_cfg, bool_T * const p_activity,
                                  enum VDIC_spatial_alloc_E spat, const struct sector_config_elem_S *config_param_space,
                                  u8 num_sects)
{
    u8 i;
    u8 size_side = sizeof(p_sect_cfg->sector_active_left_cfg) / sizeof(p_sect_cfg->sector_active_left_cfg[0]);
    XDAPM_FUN_ERRT(p_sect_cfg != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(p_activity != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(config_param_space  != NULL, ERRT_ASSERT);
    for (i = 0; ((config_param_space[i].config_param != NULL) && (i < A_DAS_NUM_SECTORS_SIDE)); i++)
    {
        if (VDIC_SPA_FRONT == spat)
        {
            p_activity[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_active_front_cfg[i];
            if (config_param_space[i].mirror != FALSE)
            {
                p_activity[num_sects - 1 - i] = p_activity[i];
            }
        }
        else if (VDIC_SPA_REAR == spat)
        {
            p_activity[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_active_rear_cfg[i];
            if (config_param_space[i].mirror != FALSE)
            {
                p_activity[num_sects - 1 - i] = p_activity[i];
            }
        }
        else if ((VDIC_SPA_LEFT == spat) || (VDIC_SPA_RIGHT == spat))
        {
            if (i > size_side)
            {
                p_activity[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_active_left_cfg[i];
            }
            else
            {
                p_activity[config_param_space[i].config_param->attribute_idx] = p_sect_cfg->sector_active_right_cfg[i];
            }
        }
    }
}


/**
 * processes the VDIL output objects.
 */
static void ProcessVdilOutput(void)
{
    u16 temp_min_dist_front = U16_MAX;
    u16 temp_min_dist_rear = U16_MAX;
    u16 temp_min_dist_left = U16_MAX;
    u16 temp_min_dist_right = U16_MAX;
    u16 temp_distance;
    u8 temp_sector;

    /* determine the minimum distance of the front sectors */
    for (temp_sector = 0; temp_sector < st_dapm_fun_intern_data.vdi_intern_data.num_front_sect; temp_sector++)
    {
        temp_distance = DAPM_GetSectorDistance(DAPM_SPA_FRONT, temp_sector, DAPM_DR_MM);
        if (temp_distance < temp_min_dist_front)
        {
            temp_min_dist_front = temp_distance;
        }
    }

    /* determine the minimum distance of the rear sectors */
    for (temp_sector = 0; temp_sector < st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect; temp_sector++)
    {
        temp_distance = DAPM_GetSectorDistance(DAPM_SPA_REAR, temp_sector, DAPM_DR_MM);
        if (temp_distance < temp_min_dist_rear)
        {
            temp_min_dist_rear = temp_distance;
        }
    }

    /* determine the minimum distance of the side sectors (left and right) */
    for (temp_sector = 0; temp_sector < st_dapm_fun_intern_data.vdi_intern_data.num_side_sect; temp_sector++)
    {
        temp_distance = DAPM_GetSectorDistance(DAPM_SPA_LEFT, temp_sector, DAPM_DR_MM);
        if (temp_distance < temp_min_dist_left)
        {
            temp_min_dist_left = temp_distance;
        }
        temp_distance = DAPM_GetSectorDistance(DAPM_SPA_RIGHT, temp_sector, DAPM_DR_MM);
        if (temp_distance < temp_min_dist_right)
        {
            temp_min_dist_right = temp_distance;
        }
    }

    /* store the minimum for each side */
    st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_front = temp_min_dist_front;
    st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_rear = temp_min_dist_rear;
    st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_left = temp_min_dist_left;
    st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_right = temp_min_dist_right;

    /* determine the minimum distances for the bumbpers */
    temp_distance = DAPM_GetSectorDistance(DAPM_SPA_LEFT, 0, DAPM_DR_MM);
    if (temp_distance < temp_min_dist_front)
    {
        temp_min_dist_front = temp_distance;
    }
    temp_distance = DAPM_GetSectorDistance(DAPM_SPA_RIGHT, 0, DAPM_DR_MM);
    if (temp_distance < temp_min_dist_front)
    {
        temp_min_dist_front = temp_distance;
    }
    temp_distance = DAPM_GetSectorDistance(DAPM_SPA_LEFT, (st_dapm_fun_intern_data.vdi_intern_data.num_side_sect - 1), DAPM_DR_MM);
    if (temp_distance < temp_min_dist_rear)
    {
        temp_min_dist_rear = temp_distance;
    }
    temp_distance = DAPM_GetSectorDistance(DAPM_SPA_RIGHT, (st_dapm_fun_intern_data.vdi_intern_data.num_side_sect - 1),
                                           DAPM_DR_MM);
    if (temp_distance < temp_min_dist_rear)
    {
        temp_min_dist_rear = temp_distance;
    }

    st_dapm_fun_intern_data.vdi_intern_data.min_dist_bpr_front = temp_min_dist_front;
    st_dapm_fun_intern_data.vdi_intern_data.min_dist_bpr_rear = temp_min_dist_rear;
}

/**
 * maps a DAPM spatial allocation to a VDIL spatial allocation.
 * \param[in] alloc_dapm the dapm spatial allocation that shall be mapped.
 * \return the mapped spatial allocation for VDIL.
 *
 * \see VDIC_spatial_alloc_E
 * \see DAPM_spatial_alloc_E
 */
static enum VDIC_spatial_alloc_E ConvSpaDapm2Vdic(enum DAPM_spatial_alloc_E alloc_dapm)
{
    enum VDIC_spatial_alloc_E temp_vdic_spa;

    switch (alloc_dapm)
    {
    case DAPM_SPA_FRONT:
        temp_vdic_spa = VDIC_SPA_FRONT;
        break;
    case DAPM_SPA_REAR:
        temp_vdic_spa = VDIC_SPA_REAR;
        break;
    case DAPM_SPA_LEFT:
        temp_vdic_spa = VDIC_SPA_LEFT;
        break;
    case DAPM_SPA_RIGHT:
        temp_vdic_spa = VDIC_SPA_RIGHT;
        break;
    default:
        temp_vdic_spa = VDIC_SPA_UNKNOWN;
        break;
    }
    return temp_vdic_spa;
}

static void GetSectorDistances(enum DAPM_spatial_alloc_E allocation, u16 *sector_distances_cm)
{
    u8 sector_id;
    u8 sector_distances_idx;
    u8 num_sectors_allocation;
    u16 sector_distance_cm;
    XDAPM_FUN_ERRT(sector_distances_cm != NULL, ERRT_ASSERT);
    switch (allocation)
    {
    case DAPM_SPA_FRONT:
        sector_distances_idx = 0;
        num_sectors_allocation = st_dapm_fun_intern_data.vdi_intern_data.num_front_sect;
        break;
    case DAPM_SPA_LEFT:
        sector_distances_idx = DAPM_MAX_SECTORS_FRONT;
        num_sectors_allocation = st_dapm_fun_intern_data.vdi_intern_data.num_side_sect;
        break;
    case DAPM_SPA_RIGHT:
        sector_distances_idx = DAPM_MAX_SECTORS_FRONT + DAPM_MAX_SECTORS_SIDE;
        num_sectors_allocation = st_dapm_fun_intern_data.vdi_intern_data.num_side_sect;
        break;
    case DAPM_SPA_REAR:
        sector_distances_idx = DAPM_MAX_SECTORS_FRONT + (2 * DAPM_MAX_SECTORS_SIDE);
        num_sectors_allocation = st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect;
        break;
    default:
        sector_distances_idx = 0;
        /* avoid execution of the for-loop afterwards */
        num_sectors_allocation = 0;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }

    for (sector_id = 0; sector_id < num_sectors_allocation; sector_id++)
    {
        sector_distance_cm = DAPM_GetSectorDistance(allocation, sector_id, DAPM_DR_CM);
        if (sector_distance_cm == U16_MAX)
        {
            sector_distance_cm--;
        }

        if (sector_distances_idx < DAPM_MAX_SECTORS)
        {
            sector_distances_cm[sector_distances_idx] = sector_distance_cm;
            sector_distances_idx++;
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
    }
}

# endif //(F_DAS_SECTOR_1 == F_DAS_ON)
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
/**
 * fills and updates VTRM path input with GMPM path output.
 *
 * \param[out] p_vtrm_planned_path pointer to VTRM path input \ref VTRM_planned_path_S.
 * \param[in] p_gmpm_path_output pointer to GMPM path output \ref GMPM_path_output_data_S.
 *
 */
static void fillVtrmInputFromGmpm(struct VTRM_planned_path_S* p_vtrm_planned_path,
                                  const struct GMPM_path_output_data_S* p_gmpm_path_output)
{
    p_vtrm_planned_path->length_found_path_mm = p_gmpm_path_output->remaining_path_length_mm;
    p_vtrm_planned_path->is_avoidance = p_gmpm_path_output->is_avoidance;
    p_vtrm_planned_path->avd_merge_wp_on_planned_path = p_gmpm_path_output->avoidance_merge_wp_id_output;
    p_vtrm_planned_path->avd_merge_wp_on_vtrm_out_path = p_gmpm_path_output->avoidance_merge_wp_id_input;
    p_vtrm_planned_path->last_wp_id_on_sliding_window = p_gmpm_path_output->last_wp_id_on_sliding_window;
    p_vtrm_planned_path->p_planned_path = &(p_gmpm_path_output->path);
    p_vtrm_planned_path->p_planned_path_wp_states = &(p_gmpm_path_output->wp_states);
    p_vtrm_planned_path->p_planned_path_actions = &(p_gmpm_path_output->action_points);
    p_vtrm_planned_path->p_planned_path_elevation = &(p_gmpm_path_output->elevations);
    p_vtrm_planned_path->p_planned_parking_level = &(p_gmpm_path_output->parking_levels);
    p_vtrm_planned_path->p_planned_path_wp_types = &(p_gmpm_path_output->wp_types);
    p_vtrm_planned_path->path_state = p_gmpm_path_output->path_state;
}
#endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
/**
 * fills and updates GMPM path input with VTRM path output.
 *
 * \param[out] p_gmpm_target_path pointer to GMPM path input \ref GMPM_target_path_data_S.
 * \param[in] p_vtrm_target_path pointer to VTRM path output \ref VTRM_target_path_data_S.
 *
 */
static void fillGmpmInputFromVtrm(struct GMPM_target_path_data_S* p_gmpm_target_path,
                                  const struct VTRM_target_path_data_S* p_vtrm_target_path)
{
    p_gmpm_target_path->p_path = p_vtrm_target_path->p_way_points;
    p_gmpm_target_path->p_path_elevations = p_vtrm_target_path->p_elevations;
    p_gmpm_target_path->p_parking_levels = p_vtrm_target_path->p_parking_levels;
    p_gmpm_target_path->p_wp_states = p_vtrm_target_path->p_wp_states;
    p_gmpm_target_path->p_wp_types = p_vtrm_target_path->p_wp_types;
    p_gmpm_target_path->p_action_points = p_vtrm_target_path->p_action_points;
    p_gmpm_target_path->path_planning_mode = p_vtrm_target_path->path_planning_mode;
    p_gmpm_target_path->p_accessibility = p_vtrm_target_path->p_wp_access;
    /* Cast to u8.  It is assumed that idx_closest_wp_from_last_kfm already
     * refers to a valid index within the sliding window path and is therefore
     * within the range of a u8. */
    p_gmpm_target_path->close_wp_idx_p4uh = (u8) p_vtrm_target_path->idx_closest_wp_from_last_kfm;
    p_gmpm_target_path->avoid_collision_on_target_path = p_vtrm_target_path->avoid_collision_on_target_path;
    p_gmpm_target_path->plan_driving_offer = p_vtrm_target_path->plan_driving_offer;
    p_gmpm_target_path->last_wp_id_on_sliding_window = p_vtrm_target_path->last_wp_id_on_sliding_window;
}   
#endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

/**
 * initializes and updates DAPM. In updating the following actions are executed:
 * \li retrieving the DAS-inputs,
 * \li updating the timer,
 * \li executing the parking state-machine and
 * \li executing the SUPP state-machine.
 *
 * \param[in] goto_shutdown specifies if the mini-DAPM is requested to shut-down from the above integration layer.
 *
 * \return \li \c TRUE if system shall shutdown, \li \c FALSE otherwise.
 * \requirements
 * \req{SwDD_DAPM, 377}
 * \req{SwDD_DAPM, 378}
 * \verification
 * \vsoft
 */
static bool_T UpdateDapmFunState(bool_T ext_shutdown)
{
    u8 temp_idx;
    bool_T all_gss_in_updating = TRUE;
    bool_T all_gss_in_standby = TRUE;
    struct DAPM_state_data_S fun_master_states[DAPM_FUN_ML_MASTER_CNT];
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    struct DAPM_state_data_S vtrm_state_obj;
#endif
#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    struct DAPM_state_data_S lfsm_state_obj;
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    struct DAPM_state_data_S hmih_state_obj;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    struct DAPM_state_data_S tang_state_obj;
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    struct DAPM_state_data_S thia_state_obj;
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    struct DAPM_state_data_S filc_state_obj;
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    struct DAPM_state_data_S colm_state_obj;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct DAPM_state_data_S mopm_state_obj;
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    struct DAPM_state_data_S vdim_state_obj;
#endif

    (void) memset(fun_master_states, 0, sizeof(fun_master_states));

    if (ext_shutdown == FALSE)
    {
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
        struct DAPM_state_data_S gmpm_state_obj;
        (void) memset(&gmpm_state_obj, 0, sizeof(gmpm_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        gmpm_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&gmpm_state_obj, GMPM_GetState(), GMPM_GetError(), FALSE);
        fun_master_states[DAPM_FUN_ML_GMPM] = gmpm_state_obj;
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
        struct DAPM_state_data_S thim_state_obj;
        (void) memset(&thim_state_obj, 0, sizeof(thim_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        thim_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&thim_state_obj, THIM_GetState(), THIM_GetError(), FALSE);
        fun_master_states[DAPM_FUN_ML_THIA] = thim_state_obj;
#endif
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    (void) memset(&vtrm_state_obj, 0, sizeof(vtrm_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    vtrm_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&vtrm_state_obj, VTRM_GetState(), VTRM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_VTRM] = vtrm_state_obj;
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    (void) memset(&tang_state_obj, 0, sizeof(tang_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    tang_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&tang_state_obj, TANM_GetState(), TANM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_TANG] = tang_state_obj;
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    (void)memset(&filc_state_obj, 0, sizeof(filc_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    filc_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&filc_state_obj, FILM_GetState(), FILM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_FILM] = filc_state_obj;
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    (void)memset(&colm_state_obj, 0, sizeof(colm_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    colm_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&colm_state_obj, COLM_GetState(), COLM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_COLM] = colm_state_obj;
#endif

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    (void) memset(&thia_state_obj, 0, sizeof(thia_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    thia_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&thia_state_obj, THIM_GetState(), THIM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_THIA] = thia_state_obj;
#endif

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    lfsm_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&lfsm_state_obj, LFSM_GetState(), LFSM_GetError(), LFSM_IsSafetyFaultDetected());
    fun_master_states[DAPM_FUN_ML_LFSM] = lfsm_state_obj;
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    (void) memset(&hmih_state_obj, 0, sizeof(hmih_state_obj));

    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    hmih_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&hmih_state_obj, HMIM_GetState(), HMIM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_HMIH] = hmih_state_obj;
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    (void) memset(&mopm_state_obj, 0, sizeof(mopm_state_obj));

    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    mopm_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&mopm_state_obj, MOPM_GetState(), MOPM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_MOPM] = mopm_state_obj;
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    (void) memset(&vdim_state_obj, 0, sizeof(vdim_state_obj));

    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    vdim_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&vdim_state_obj, VDIM_GetState(), VDIM_GetError(), FALSE);
    fun_master_states[DAPM_FUN_ML_VDIM] = vdim_state_obj;
#endif
    }
    else
    {
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_GMPM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_GMPM].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_VTRM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_VTRM].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_LFSM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_LFSM].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_HMIH].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_HMIH].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_TANG].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_TANG].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_THIA].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_THIA].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_FILM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_FILM].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_COLM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_COLM].error_code = CAPP_ERR_NONE;
        #endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_MOPM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_MOPM].error_code = CAPP_ERR_NONE;
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
        fun_master_states[DAPM_FUN_ML_VDIM].state = DAPM_STATE_OFF;
        fun_master_states[DAPM_FUN_ML_VDIM].error_code = CAPP_ERR_NONE;
#endif
    }
    for (temp_idx = 0; temp_idx < DAPM_FUN_ML_MASTER_CNT; temp_idx++)
    {
        if (fun_master_states[temp_idx].state != DAPM_STATE_UPDATING)
        {
            all_gss_in_updating = FALSE;
            break;
        }
    }

    /* skip odot since odot is always updating */
    for (temp_idx = 1; temp_idx < DAPM_FUN_ML_MASTER_CNT; temp_idx++)
    {
        if (fun_master_states[temp_idx].state != DAPM_STATE_STANDBY)
        {
            all_gss_in_standby = FALSE;
            break;
        }
    }

    return GotoShutdown(ext_shutdown, fun_master_states, all_gss_in_standby, all_gss_in_updating);
}

static bool_T GotoShutdown(bool_T ext_shutdown, const struct DAPM_state_data_S *fun_master_states,
                           bool_T all_gss_in_standby, bool_T all_gss_in_updating)
{
    u8 temp_idx;
    bool_T shutdown = TRUE;

    if (all_gss_in_updating != FALSE)
    {
        st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_UPDATING;
        shutdown = FALSE;
    }
    else if (all_gss_in_standby != FALSE)
    {
        st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_STANDBY;
        shutdown = FALSE;
    }
    else
    {
        if (ext_shutdown != FALSE)
        {
            for (temp_idx = 0; temp_idx < DAPM_FUN_ML_MASTER_CNT; temp_idx++)
            {
                if (fun_master_states[temp_idx].state != DAPM_STATE_OFF)
                {
                    shutdown = FALSE;
                    break;
                }
            }
            if (shutdown != FALSE)
            {
                st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_OFF;
                st_dapm_fun_intern_data.state_obj.error_code = CAPP_ERR_NONE;
            }
        }
        else
        {
            shutdown = FALSE;
            for (temp_idx = 0; temp_idx < DAPM_FUN_ML_MASTER_CNT; temp_idx++)
            {
                if ((fun_master_states[temp_idx].error_code != CAPP_ERR_NONE) ||
                    (fun_master_states[temp_idx].state == DAPM_STATE_ERROR))
                {
                    st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_ERROR;
                    st_dapm_fun_intern_data.state_obj.error_code = fun_master_states[temp_idx].error_code;
                    break;
                }
            }
        }
    }

    return shutdown;
}

static void UpdatePreDeps(const struct DAPM_fun_input_S *fun_input)
{
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_dapm_fun_intern_data.gear_lever_pos = fun_input->odoc_common_input->gear_lever_pos;
#endif

    st_dapm_fun_intern_data.is_r_gear_in = DAPM_SvcIsReverseGearIn(st_dapm_fun_intern_data.gear_lever_pos);
#if ((F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON))
    if (st_dapm_fun_intern_data.man_op_data.slot_search_mode_old != st_dapm_fun_intern_data.man_op_data.slot_search_mode)
    {
        (void) memset(&st_dapm_fun_intern_data.psi[0], 0, sizeof(st_dapm_fun_intern_data.psi));
    }
#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))

    if(st_dapm_fun_intern_data.man_op_data.frozen_ms == CAPP_MS_PAB)
    {
        angleCorrAtStandstill(fun_input->odoc_output);
    }
#endif
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
        case DAPM_AO_PARKING:
        case DAPM_AO_UNDO_PARKING:
#    if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_parking;
#    endif
            break;
        case DAPM_AO_PATH_FOLLOW:
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_path_follow;
#    endif
            break;
        case DAPM_AO_EXPLORATION_MODE:
        case DAPM_AO_UNDO_EXPLORATION:
#    if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_expo;
#    endif
            break;
        case DAPM_AO_P4UHOME:
#    if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_p4uh;
#    endif
            break;
        case DAPM_AO_TRAILER_ASSIST:
#    if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_trailer_ass;
#    endif
            break;
        case DAPM_AO_EXT:
#    if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode = VCTC_LOT_CM_FULL_AUTOMATIC;
#    endif
            break;
        case DAPM_AO_TRAILER_HITCHING:
#    if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
        //! Retain same longitudinal control mode as trailer assist for trailer hitching
        //! as longitudinal control is done by the end-user
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)st_dapm_fun_intern_data.is_veh_lot_ctrl_trailer_ass;
#    endif
        break;
        default:
            st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode
                    = (enum VCTC_lot_ctrl_mode_E)(VCTC_LOT_CM_NONE);
            break;
#  endif
    }
#endif
}

#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
# if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * checks if there is a side door/sliding door open and if this is the case
 * the following actions are triggered (for both sides):
 *   \li OBJD sets elements at the side to DELETION (get the deletion areas from VDIM)
 *   \li DAPM resets the scan states of the side sectors
 *   \li DAPM resets the side sectors
 *
 * checks if there is a trailer attached and if this is the case
 * the following actions are triggered:
 *   \li OBJD sets elements at the side and at the rear to DELETION (get the deletion areas from VDIM)
 *   \li DAPM resets the scan states of the side sectors
 *   \li DAPM resets the side and the rear sectors
 *
 * \param[in] objd_input a pointer to a buffer containing the mini DAPMs input data.
 * \param[in] objd_update_data a pointer to a buffer containing the OBJD dependencies.
 * \param[out] objd_ctrl_data a pointer to the OBJD data needed to be filled to apply the request.
 * \requirements
 * \req{SwDD_DAPM, 448}
 * \req{SwDD_DAPM, 449}
 * \req{SwDD_DAPM, 450}
 * \verification
 * \vsoft
 */
static void CheckAndResetSidesAndRear(
    struct OBJC_deletion_areas_S* const deletion_areas,
    const struct DAPM_fun_input_S *fun_input)
{
    struct GL2D_point_S temp_points[VDIC_NUM_DEL_AREA_POLYGON];

    bool_T temp_is_trailer_attached = FALSE;
    bool_T request_clear_left_side = FALSE;
    bool_T request_clear_right_side = FALSE;
    bool_T request_clear_rear = FALSE;

    if (fun_input->veh_in->is_trailer_coupling_installed != FALSE)
    {
        if (FALSE != fun_input->veh_in->is_trailer_attached_valid)
        {
            temp_is_trailer_attached = fun_input->veh_in->is_trailer_attached;
        }
    }


#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    if (fun_input->veh_in->is_left_door_opened != FALSE)
    {
        request_clear_left_side = TRUE;

    }
    if (fun_input->veh_in->is_right_door_opened != FALSE)
    {
        request_clear_right_side = TRUE;

    }
#    ifdef DESTD_BMW_USS_UCAP
    if(st_dapm_fun_intern_data.enable_rear_warning != FALSE)
    {
        request_clear_rear = FALSE;
        request_clear_left_side = FALSE;
        request_clear_right_side = FALSE;
    }
    else
    {
        request_clear_rear = TRUE;
        request_clear_left_side = TRUE;
        request_clear_right_side = TRUE;
    }
#    else
    if (temp_is_trailer_attached != FALSE)
    {
        request_clear_rear = TRUE;
        request_clear_left_side = TRUE;
        request_clear_right_side = TRUE;
    }
#    endif /* DESTD_BMW_USS_UCAP */
#  endif

    deletion_areas->num_quadrangles = 0;

    /* do actions only if a door is open or a trailer is attached */
    if (request_clear_right_side != FALSE)
    {
        /* OBJD sets elements at the side and rear to DELETION (get the deletion areas from VDIL) */
        if (VDIC_SctGetDelAreaPolygon(&temp_points[0], st_dapm_fun_intern_data.obj_ptrs.p_vdil_out->p_del_poly_out, VDIC_SPA_RIGHT) !=
            FALSE)
        {
            /* fill quadrangle for OBJM */
            if(deletion_areas->num_quadrangles < OBJC_MAX_NUM_DEL_AREAS)
            {
                struct GL2D_quadrangle_S *const quadrangle = &deletion_areas->quadrangles[deletion_areas->num_quadrangles];
                quadrangle->points[0] = temp_points[0];
                quadrangle->points[1] = temp_points[1];
                quadrangle->points[2] = temp_points[2];
                quadrangle->points[3] = temp_points[3];
                deletion_areas->num_quadrangles++;
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            }
        }
    }
    if (request_clear_left_side != FALSE)
    {
        if (VDIC_SctGetDelAreaPolygon(&temp_points[0], st_dapm_fun_intern_data.obj_ptrs.p_vdil_out->p_del_poly_out, VDIC_SPA_LEFT) !=
            FALSE)
        {
            /* fill quadrangle for OBJM */
            if(deletion_areas->num_quadrangles < OBJC_MAX_NUM_DEL_AREAS)
            {
                struct GL2D_quadrangle_S *const quadrangle = &deletion_areas->quadrangles[deletion_areas->num_quadrangles];
                quadrangle->points[0] = temp_points[0];
                quadrangle->points[1] = temp_points[1];
                quadrangle->points[2] = temp_points[2];
                quadrangle->points[3] = temp_points[3];
                deletion_areas->num_quadrangles++;
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            }
        }
    }
    if (request_clear_rear != FALSE)
    {
        if (VDIC_SctGetDelAreaPolygon(&temp_points[0], st_dapm_fun_intern_data.obj_ptrs.p_vdil_out->p_del_poly_out, VDIC_SPA_REAR) !=
            FALSE)
        {
            /* fill quadrangle for OBJM */
            if(deletion_areas->num_quadrangles < OBJC_MAX_NUM_DEL_AREAS)
            {
                struct GL2D_quadrangle_S *const quadrangle = &deletion_areas->quadrangles[deletion_areas->num_quadrangles];
                quadrangle->points[0] = temp_points[0];
                quadrangle->points[1] = temp_points[1];
                quadrangle->points[2] = temp_points[2];
                quadrangle->points[3] = temp_points[3];
                deletion_areas->num_quadrangles++;
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            }
        }
    }
}
# endif
#endif

/**
 * Delete all map features that are farther than obj_clear_dist_mm from the front of the car.
 * (That is, all objects beyond a line parallel to the vehicle's y-axis at a distance of
 * vehicle wheel base + front axle to front + obj_clear_dist from the origin).
 *
 * \param[in] objd_input a pointer to a buffer containing the mini DAPMs input data.
 * \return TRUE if request is valid to be excuted, otherwise return FALSE
 * \requirements
 * \req{SwDD_DAPM, 445}
 * \req{SwDD_DAPM, 446}
 * \verification
 * \vsoft
 */
static u16 GetClearMapBeyondDist(const struct ODOC_output_S *odoc_output, const bool_T is_steering_active)
{
    u16 temp_driven_way = 0;
    u16 temp_min_driven_way = 0;
    bool_T request_to_clear = FALSE;
    u16 clear_map_beyond_dist;

    /* check for active maneuver */
    if (is_steering_active == FALSE)
    {
        /* if car is starting to drive backwards, save position */
        if ((odoc_output->warn_dir == CAPP_DD_BACKWARD) &&
            (st_dapm_fun_intern_data.warn_dir_old != CAPP_DD_BACKWARD))
        {
            /* save car position */
            st_dapm_fun_intern_data.driven_way_mm_old = odoc_output->veh_pos_si32.s_mm;

        }
        /* if driving direction is changed to forward */
        else if ((odoc_output->warn_dir == CAPP_DD_FORWARD) &&
                  (st_dapm_fun_intern_data.driven_way_mm_old != U32_MAX))
        {
            /* calculate the driven way since the reverse gear was activated */
            temp_driven_way = (u16)(odoc_output->veh_pos_si32.s_mm - st_dapm_fun_intern_data.driven_way_mm_old);
            temp_min_driven_way = st_dapm_fun_intern_data.clear_dist_mm + st_dapm_fun_intern_data.vehicle_lenth_mm;

            /* compare the driven way against the min-driven-way */
            if (temp_driven_way > temp_min_driven_way)
            {
                request_to_clear = TRUE;
            }
            /* reset the driven old way, becasue now the driving direction is forward and should not
               counted anymore */
            st_dapm_fun_intern_data.driven_way_mm_old = U32_MAX;
        }
        else
        {
            /* do nothing */
        }
    }
    else
    {
        st_dapm_fun_intern_data.driven_way_mm_old = U32_MAX;
    }
    /* save old driving direction to compare next cycle */
    st_dapm_fun_intern_data.warn_dir_old = odoc_output->warn_dir;

    if (request_to_clear == TRUE)
    {
        clear_map_beyond_dist = st_dapm_fun_intern_data.clear_dist_mm;
    }
    else
    {
        clear_map_beyond_dist = 0;
    }

    return clear_map_beyond_dist;
}

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * function which converts DAPM_slot_search_mode_E to FILC_psl_search_mode_E.
 * \param[in] pass DAPM_slot_search_mode_E type slot search mode.
 * \return    convert and return FILC_psl_search_mode_E slot serach mode.
 */
enum FILC_psl_search_mode_E ConvertDapmToFilaSlotSearchMode(enum DAPM_slot_search_mode_E slot_search_mode)
{
    enum FILC_psl_search_mode_E loc_fila_search_mode;
    switch(slot_search_mode)
    {
    case DAPM_SSM_PI:
         loc_fila_search_mode = FILC_SM_IN;
         break;
    case DAPM_SSM_POUT:
         loc_fila_search_mode = FILC_SM_OUT;
         break;
    case DAPM_SSM_SHUTDOWN:
         loc_fila_search_mode = FILC_SM_SHUTDOWN;
         break;
    default:
         loc_fila_search_mode = FILC_SM_NONE;
         break;
    }
    return loc_fila_search_mode;
}



#  if defined(DESTD_RENAULT) || defined(XDAPM_DBG_ENABLE)
/**
 * Set Frozen slot_id & manuever_strategy for fila, This Interface should be used after using #DAPM_GetParkSlotInfo
 * to select the proper existing slot_id, it is needed to call #DAPM_UnFreezeSlot after finishing the maneuver.
* \param[in] slot_id the id of the slot to park-in to.
 * \param[in] strategy specifies the maneuver strategy.
 * Return TRUE if slot id exists in buffer otherwise returns FALSE
 */
bool_T DAPM_FreezeSlotByID(u8 slot_id, enum CAPP_maneuver_strategy_E strategy)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_FreezeSlotByID);
#endif
    struct CAPP_parking_slot_S slot_loc;
    bool_T ret_val = FALSE;

    if((slot_id != CAPP_NO_SLOT_ID) && (strategy != CAPP_MS_UNKNOWN))
    {
        if(FILC_PslGetSlotById(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
                    slot_id, &slot_loc) != FALSE)
        {
            st_dapm_fun_intern_data.man_op_data.frozen_slot_id = slot_id;
            st_dapm_fun_intern_data.man_op_data.frozen_ms = strategy;
            ret_val = TRUE;
        }
    }
    return ret_val;
}

/**
 * Un-freeze slot, set frozen_slot_id by CAPP_NO_SLOT_ID, frozen_ms by CAPP_MS_UNKNOWN, needed to be called
 * after finishing the maneuver
 */
void DAPM_UnFreezeSlot(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_UnFreezeSlot);
#endif
    st_dapm_fun_intern_data.man_op_data.frozen_slot_id = CAPP_NO_SLOT_ID;
    st_dapm_fun_intern_data.man_op_data.frozen_ms = CAPP_MS_UNKNOWN;
}
#  endif /* defined(DESTD_RENAULT) || defined(XDAPM_DBG_ENABLE) */

/**
 * fills up the input data for the dapm_fil mini DAPM.
 * \param[out] dapm_fila_input pointer to the dapm_fil input buffer where all the input data shall be placed to.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void GetFilaInput(struct FILM_input_S* const p_film_input,
                         const struct DAPM_fun_input_S* const p_fun_input)
{
    (void)memset(p_film_input, 0, sizeof(*p_film_input));
    p_film_input->is_veh_standstill = p_fun_input->odoc_output->fast_standstill;
    p_film_input->search_mode = FILC_SM_IN;
    p_film_input->frozen_slot_id = CAPP_NO_SLOT_ID;
    p_film_input->frozen_ms = CAPP_MS_UNKNOWN;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_film_input->vehicle_pos = p_fun_input->odoc_output->veh_pos_si32;
    p_film_input->driving_direction = p_fun_input->odoc_output->warn_dir;
    p_film_input->vehicle_speed_10thkmh = (p_fun_input->odoc_output->veh_speed_100thkph / 10);
    /* use the same timestamp-input as for ODOM (timestamp of the wheel-ticks) instead */
    /* of the last odometry (position) timestamp */
    p_film_input->timestamp_512us = (p_fun_input->odoc_output->veh_pos_si32.timestamp_2us >> 8);
    p_film_input->is_odometrie_valid = p_fun_input->odoc_output->is_reliable;

    if (TRUE == p_fun_input->odoc_common_input->air_temperature.valid)
    {
        st_dapm_fun_intern_data.out_temp_deg = p_fun_input->odoc_common_input->air_temperature.outside_temperature_deg_cels;
    }
#  endif

    p_film_input->temperature_deg = st_dapm_fun_intern_data.out_temp_deg;

    p_film_input->is_trailer_hitch_reeled_out = p_fun_input->veh_in->is_trailer_coupling_installed;
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if( (st_dapm_fun_intern_data.man_op_data.parkout_mode == CAPP_MM_PO_COLLISION_FREE)
        || (st_dapm_fun_intern_data.man_op_data.parkout_mode == CAPP_MM_PO_ANGLE_DEFAULT)
        || (st_dapm_fun_intern_data.man_op_data.parkout_mode == CAPP_MM_PO_ANGLE_ANGLE_SET)
        || (st_dapm_fun_intern_data.man_op_data.parkout_mode == CAPP_MM_PO_POSITION_DEFAULT)
        || (st_dapm_fun_intern_data.man_op_data.parkout_mode == CAPP_MM_PO_POSITION_ANGLE_SET))
    {
        p_film_input->park_out_mode = st_dapm_fun_intern_data.man_op_data.parkout_mode;

    }
    else
    {
        p_film_input->park_out_mode = CAPP_MM_PO_COLLISION_FREE;
    }


#endif

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
    case DAPM_AO_PARKING:
    case DAPM_AO_FREEDRIVE:
    case DAPM_AO_P4UHOME:
    case DAPM_AO_EXPLORATION_MODE:
    case DAPM_AO_PATH_FOLLOW:
    case DAPM_AO_UNDO_EXPLORATION:
    case DAPM_AO_TRAILER_ASSIST:
    case DAPM_AO_TRAILER_HITCHING:
    case DAPM_AO_EXT:
        p_film_input->frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
        p_film_input->frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
        p_film_input->search_mode = ConvertDapmToFilaSlotSearchMode(st_dapm_fun_intern_data.man_op_data.slot_search_mode);
        break;
    case DAPM_AO_UNDO_PARKING:
        p_film_input->frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
        p_film_input->frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;

        /* the search mode is not changed when switching from park in/out to undo only the maneuver strategy changes */
        if ((p_film_input->frozen_ms == CAPP_MS_OAF)
            || (p_film_input->frozen_ms == CAPP_MS_OEF)
            || (p_film_input->frozen_ms == CAPP_MS_OEB))
        {
            p_film_input->search_mode = FILC_SM_IN;
        }
        else
        {
            p_film_input->search_mode = FILC_SM_OUT;
        }
        break;
    default:
        /* park-mode not handled */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }
#  else
    p_film_input->search_mode = FILC_SM_IN;
    p_film_input->frozen_slot_id = CAPP_NO_SLOT_ID;
    p_film_input->frozen_ms = CAPP_MS_UNKNOWN;
#  endif

p_film_input->del_all_slots_request = st_dapm_fun_intern_data.man_op_data.requests.reset_slots;
st_dapm_fun_intern_data.man_op_data.requests.reset_slots = FALSE;


#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
#  if(F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    p_film_input->p_vtrc_obj = VTRM_GetPathPtr(VTRM_PATH_ODOM);
#  else
    p_film_input->p_vtrc_obj = NULL;
#  endif
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    p_film_input->forced_goal_alignment = st_dapm_fun_intern_data.man_op_data.forced_goal_alignment;
#endif

#if (F_DAS_SLOT_DET_EXTERNAL_GOAL_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.set_external_goal_pos != FALSE)
    {
        FILM_SetExtGoalSlot(&st_dapm_fun_intern_data.external_goal_pos,
                            &p_fun_input->odoc_output->veh_pos_si32,
                            st_dapm_fun_intern_data.alignment);
        st_dapm_fun_intern_data.set_external_goal_pos = FALSE;
    }
#endif

    p_film_input->fishbone_slot_det_mode = st_dapm_fun_intern_data.fishbone_slot_det_mode;

#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
    p_film_input->enable_line_mark_slot_det = st_dapm_fun_intern_data.enable_line_mark_slot_det;
#endif

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
    if(TRUE == st_dapm_fun_intern_data.angle_corr_instance.validity)
    {
        p_film_input->angular_correction_u16f = st_dapm_fun_intern_data.angle_corr_instance.correction_angle_u16;
    }
    else
    {
        p_film_input->angular_correction_u16f = 0;
    }
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON && F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    struct FILC_efx_search_area_S pflw_search_area;
    PFLC_GetCurbSearchArea(&pflw_search_area);

#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON ) && (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON))
    struct MEXP_efx_search_area_S mexp_search_area;
    (void)memset(&mexp_search_area, 0, sizeof(mexp_search_area));
    MEXP_GetCurbSearchArea(&mexp_search_area);
#  endif /* F_DAS_EXPLORATION_MODE_2 == F_DAS_ON */
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    p_film_input->efex_search_areas_list = (struct FILC_efx_search_areas_list_S) {
        .search_areas = {
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
            COLM_GetOutputPtr()->p_asc_data->efex_search_area,
#else
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U },
#endif
#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
            *VDIM_CurbSearchAreaInfoPtr(),
#else
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U },
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            pflw_search_area,
#else
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U },
#endif
#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON))
            { .shape = mexp_search_area.shape, .ooi_bitmask = mexp_search_area.ooi_bitmask},
#else
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U },
#endif
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U },
            { .shape = GL2D_QUADRANGLE_ZERO, .ooi_bitmask = 0U }        
        }
    };
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1) */

#if (F_DAS_DESTD_BMW_SP25 == F_DAS_ON)
    p_film_input->is_active_external_maneuver = st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_EXT;
#endif
}
#endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
static void UpdatePflw(const struct DAPM_fun_input_S* const p_fun_input)
{
    struct PFLM_input_S pflw_input = {0};
    struct PFLM_ptf_data_S path_to_follow_data = {0};
    struct VCTC_lot_ctrl_data_S* p_lot_ctrl_data;
    struct VCTC_lat_ctrl_data_S * p_lat_ctrl_data;
    /* Maneuver operator is expected, as well as odometry. */
#  if ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) \
    && ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)))
    enum VCTC_lot_ctrl_mode_E longitudinal_ctrl_mode;
#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
    longitudinal_ctrl_mode = st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode;
#  else
    longitudinal_ctrl_mode = VCTC_LOT_CM_NONE;
#  endif

    const enum DAPM_active_operator_E active_operator = st_dapm_fun_intern_data.man_op_data.active_operator;

    if ((active_operator == DAPM_AO_PATH_FOLLOW) ||
        (active_operator == DAPM_AO_P4UHOME) ||
        (active_operator == DAPM_AO_UNDO_EXPLORATION))
    {
        if (st_dapm_fun_intern_data.man_op_data.requests.initialize_operator == TRUE)
        {
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);

            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = FALSE;
        }

        const enum VTRC_bda_version_E bda_version = st_dapm_fun_intern_data.bda_options.version;
        enum PFLM_active_maneuver_mode_E active_maneuver_mode;

        if (active_operator == DAPM_AO_PATH_FOLLOW)
        {
            if (VTRM_BDA_VERSION_1 == bda_version)
            {
                active_maneuver_mode = PFLM_AM_BDA1;
            }
            else if (VTRM_BDA_VERSION_2 == bda_version)
            {
                active_maneuver_mode = PFLM_AM_BDA2;
            }
            else
            {
                /* COVERAGE */
                /*<< BDA version is an enum cannot be out ouf enum values >>*/
                active_maneuver_mode = PFLM_AM_NONE;
                XCOLM_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else if (active_operator == DAPM_AO_P4UHOME)
        {
            active_maneuver_mode = PFLM_AM_P4UH;
        }
        else if (active_operator == DAPM_AO_UNDO_EXPLORATION)
        {
            active_maneuver_mode = PFLM_AM_UNDOEXPL;
        }
        else
        {
            /* Unexpected, as all expective active operators shall have been handled above. */
            active_maneuver_mode = PFLM_AM_NONE;
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }

        pflw_input.veh_pos = p_fun_input->odoc_output->veh_pos_si32;
        pflw_input.road_inclination_angle_si16f = p_fun_input->veh_in->road_inclination_angle_si16f;
        pflw_input.p_ths_obj = st_dapm_fun_intern_data.cola_ptr->p_thas_data;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        pflw_input.p_fila_psl_obj = st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj;
#endif
        pflw_input.p_slot_around_end_pos = st_dapm_fun_intern_data.vtrm_output.p_slot_around_end_pos;
        pflw_input.front_wheel_angle_u16f = p_fun_input->odoc_output->front_wheel_angle_u16f;
        pflw_input.rear_wheel_angle_u16f = MTLI_ConvAngSi16ToU16(p_fun_input->odoc_common_input->rear_axle_angle.angle_si16f);
        pflw_input.veh_speed_100thkmh = p_fun_input->odoc_output->veh_speed_100thkph;
        pflw_input.interrupt_stopping_distance_mm = st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm;
        pflw_input.steer_to_target_state = p_fun_input->vct_in->stt_reached;
        pflw_input.active_maneuver_mode = active_maneuver_mode;
        pflw_input.required_lot_ctrl_mode = longitudinal_ctrl_mode;
        pflw_input.is_reverse_gear = DAPM_SvcIsReverseGearIn(st_dapm_fun_intern_data.gear_lever_pos);
        pflw_input.external_abort = (bool_T)(st_dapm_fun_intern_data.man_op_data.operation_abort_reason != DAPM_OAR_NONE);
        pflw_input.ctrl_system_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
        pflw_input.enable = TRUE;
        pflw_input.external_finish_req = st_dapm_fun_intern_data.external_finish_req;
        pflw_input.is_rear_axle_steering_available = p_fun_input->veh_in->is_rear_axle_ctrl_available;
        pflw_input.is_trailer_hitch_installed = p_fun_input->veh_in->is_trailer_coupling_installed;
        pflw_input.is_interrupted = st_dapm_fun_intern_data.man_op_data.interrupted;
        pflw_input.is_transition_requested = st_dapm_fun_intern_data.man_op_data.is_transition_requested;
        pflw_input.is_mirrors_folded = p_fun_input->veh_in->are_mirrors_folded;
        pflw_input.external_resume_req = st_dapm_fun_intern_data.man_op_data.external_resume_req;

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON && F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
        struct FILC_efx_search_area_S pflw_search_area;
        PFLC_GetCurbSearchArea(&pflw_search_area);

#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */


#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
        pflw_input.p_fila_efx_obj = st_dapm_fun_intern_data.obj_ptrs.p_fila_efx_obj;
#endif

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
        pflw_input.p_hmi_traj_output = &st_dapm_fun_intern_data.man_op_data.trajectory_in;
        pflw_input.hmi_mode = st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode;
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1  == F_DAS_ON) */

        /* A map reset leads to a re-initialization. */
        if (TRUE == st_dapm_fun_intern_data.man_op_data.requests.init_pflm)
        {
            PFLM_Init();
            st_dapm_fun_intern_data.man_op_data.requests.init_pflm = FALSE;
        }

        const struct CAPP_tight_areas_array_S* p_tight_areas = NULL;
        si16 distance_to_next_tight_area = SI16_MAX;

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
        p_tight_areas = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.next_tight_areas;
        distance_to_next_tight_area = st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.distance_to_next_tight_area;
#  endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */


        path_to_follow_data.p_path = st_dapm_fun_intern_data.ptf;
        path_to_follow_data.p_path_full = st_dapm_fun_intern_data.ptf_full;

        path_to_follow_data.last_wp_id_on_sliding_window = (NULL != st_dapm_fun_intern_data.p_last_wp_id_on_sliding_window) ? *st_dapm_fun_intern_data.p_last_wp_id_on_sliding_window : U16_MAX;
        path_to_follow_data.p_path_elevations = st_dapm_fun_intern_data.p_ptf_elevation;
        path_to_follow_data.p_path_elevations_full = st_dapm_fun_intern_data.p_ptf_elevation_full;
        path_to_follow_data.p_parking_levels = st_dapm_fun_intern_data.p_ptf_parking_levels;
        path_to_follow_data.p_parking_levels_full = st_dapm_fun_intern_data.p_ptf_parking_levels_full;
        path_to_follow_data.p_wp_states = st_dapm_fun_intern_data.p_wp_states;
        path_to_follow_data.p_wp_types = st_dapm_fun_intern_data.p_wp_types;
        path_to_follow_data.p_action_points = st_dapm_fun_intern_data.p_action_points;
        path_to_follow_data.p_action_points_full = st_dapm_fun_intern_data.p_action_points_full;
        path_to_follow_data.p_tight_areas = p_tight_areas;
        path_to_follow_data.distance_to_next_tight_area = distance_to_next_tight_area;

        p_lat_ctrl_data = &st_dapm_fun_intern_data.vct_in.lat_ctrl_data;
        p_lot_ctrl_data = &st_dapm_fun_intern_data.vct_in.lot_ctrl_data;
    }
    else
    {
#ifdef XPFLW_DBG_ENABLE
        /* Some inputs needs to be filled for PFLW when running in dev mode with external path */
        pflw_input.veh_pos = p_fun_input->odoc_output->veh_pos_si32;
        pflw_input.road_inclination_angle_si16f = p_fun_input->veh_in->road_inclination_angle_si16f;
        pflw_input.front_wheel_angle_u16f = p_fun_input->odoc_output->front_wheel_angle_u16f;
        pflw_input.rear_wheel_angle_u16f = MTLI_ConvAngSi16ToU16(p_fun_input->odoc_common_input->rear_axle_angle.angle_si16f);
        pflw_input.veh_speed_100thkmh = p_fun_input->odoc_output->veh_speed_100thkph;
#endif
        pflw_input.enable = FALSE;
        p_lat_ctrl_data = NULL;
        p_lot_ctrl_data = NULL;
    }

#    if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_PFLM_RUNTIME);
#    endif
        PFLM_Update(&pflw_input, &path_to_follow_data, p_lat_ctrl_data, p_lot_ctrl_data);
#    if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_PFLM_RUNTIME);
#    endif

#  endif /* ((F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    && ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))) */
}
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
static void GetTangInput(struct TANM_input_S* const p_tanm_input,
                         const struct DAPM_fun_input_S* const p_fun_input)
{
    (void)memset(p_tanm_input, 0, sizeof(*p_tanm_input));
    p_tanm_input->p_articulated_veh = &st_dapm_fun_intern_data.articulated_veh;

    bool_T is_external_abort = FALSE;
    if (DAPM_AO_TRAILER_ASSIST == st_dapm_fun_intern_data.man_op_data.active_operator)
    {
        if (DAPM_OAR_NONE != st_dapm_fun_intern_data.man_op_data.operation_abort_reason)
        {
            is_external_abort = TRUE;
        }
        else
        {
            is_external_abort = FALSE;
        }
    }
    else
    {
        is_external_abort = FALSE;
    }
    p_tanm_input->external_abort = is_external_abort;

    /* ODOM provider */
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_tanm_input->suspend_est_trailer_wheelbase = p_fun_input->odoc_output->is_reliable == FALSE;
#  endif /* ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)) */

    /* DAPM provider */
    p_tanm_input->is_control_sys_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
    p_tanm_input->external_finish_req = st_dapm_fun_intern_data.external_finish_req;

#  if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    p_tanm_input->dist_to_collision_mm = COLC_EbmGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);
#  else
    p_tanm_input->dist_to_collision_mm = SI16_MAX;
#  endif /* (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) */
#  if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    p_tanm_input->dist_to_stop_mm  = COLC_CbrGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_cbr_data);
#  else
    p_tanm_input->dist_to_stop_mm  = SI16_MAX;
#  endif /* (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON) */

/* Trailer inputs*/
    p_tanm_input->target_hitch_angle_u16f = st_dapm_fun_intern_data.target_hitch_angle_u16f;
    p_tanm_input->is_tba_straight_mode_active = st_dapm_fun_intern_data.is_tba_straight_mode;
    p_tanm_input->is_veh_standstill = st_dapm_fun_intern_data.odoc_output.fast_standstill;
    p_tanm_input->enable_forward_corrective_steering = st_dapm_fun_intern_data.enable_forward_corrective_steering;
}

static void UpdateTang(const struct DAPM_fun_input_S* const p_fun_input)
{
    struct TANM_input_S tanm_input;
    GetTangInput(&tanm_input, p_fun_input);

    struct VCTC_lat_ctrl_data_S* p_lat_ctrl_data = NULL;
    struct VCTC_lot_ctrl_data_S* p_lot_ctrl_data = NULL;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_TRAILER_ASSIST)
    {
        if (st_dapm_fun_intern_data.man_op_data.requests.initialize_operator != FALSE)
        {
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = FALSE;
        }
        p_lat_ctrl_data = &st_dapm_fun_intern_data.vct_in.lat_ctrl_data;
        p_lot_ctrl_data = &st_dapm_fun_intern_data.vct_in.lot_ctrl_data;
    }
    else
#  endif /* (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) */
    {
        p_lat_ctrl_data = NULL;
        p_lot_ctrl_data = NULL;
    }

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_TANM_RUNTIME);
#  endif
    TANM_Update(&tanm_input, p_lat_ctrl_data, p_lot_ctrl_data);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_TANM_RUNTIME);
#  endif

    st_dapm_fun_intern_data.tang_current_operation_state = TANM_GetOperationStatus();
    st_dapm_fun_intern_data.tang_operation_abort_reason = TANM_GetAbortReason();
}

/**
 * updates the state of the current active maneuver operation.
 * \requirements
 * \req{SwDD_DAPM, 415}
 * \req{SwDD_DAPM, 416}
 * \req{SwDD_DAPM, 417}
 * \req{SwDD_DAPM, 418}
 * \req{SwDD_DAPM, 419}
 * \req{SwDD_DAPM, 420}
 * \verification
 * \vsoft
 */
static void UpdateOperationStateTrailerAssist(void)
{
    if((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_TRAILER_ASSIST) &&
            (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION))
    {
        if ((st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ABORTING)
                && (st_dapm_fun_intern_data.tang_current_operation_state != CAPP_OS_ABORTING))
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
        switch(st_dapm_fun_intern_data.tang_current_operation_state)
        {
        /* Can TANC be in state no trailer and active operator == AO_TRAILER_ASSIST? */
        case CAPP_OS_WAIT_ACTIVATION:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_WAIT_ACTIVATION;
            break;
        case CAPP_OS_ACTIVE:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_ACTIVE;
            break;
        case CAPP_OS_ABORTING:

            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_ABORTING;
            if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE)
            {
                switch ( st_dapm_fun_intern_data.tang_operation_abort_reason)
                {
                case TANC_OAR_TRAILER_DETACHED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TANG_TRAILER_DETACHED;
                    break;
                case TANC_OAR_INVALID_HITCH_ANG:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TANG_INVALID_HITCH_ANG;
                    break;
                case TANC_OAR_EXCESSIVE_SPEED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TANG_MAX_VELOCITY;
                    break;
                case TANC_OAR_HITCH_ANG_DEVIATION:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_HITCH_ANG_DEVIATION;
                    break;
                case TANC_OAR_HITCH_ANG_EXCEEDED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_HITCH_ANG_EXCEEDED ;
                    break;
                case TANC_OAR_INVALID_LEARN_STATE:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TANG_INVALID_HITCH_ANG;
                    break;
                default:
                    /* Exploration mode operator shall signal external abort */
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                    break;
                }
            }
            break;
        case CAPP_OS_FINISHING:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_FINISHING;
            break;
//        case CAPP_OS_INTERRUPTED:
//            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_INTERRUPTED;
//            break;
        case CAPP_OS_FREE_DRIVE:
        default:
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            break;
        }
    }
}
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
/**
 * updates the THIA subsystem.
 * \param[in] DAPM_fun_input_S a pointer to a buffer containing the mini DAPMs input data.
 */
void UpdateThia(const struct DAPM_fun_input_S* const fun_input)
{
    struct THIM_input_S thim_input;
    struct THIC_general_data_S* p_thim_output;
    struct VCTC_lat_ctrl_data_S* p_lat_ctrl_data;
    struct VCTC_lot_ctrl_data_S* p_lot_ctrl_data;

    p_thim_output = DAPM_GetTrailerHitchingDataPtr();
    /*Initialize thim_input structure to zeros*/
    (void) memset(&thim_input, 0, sizeof(thim_input));

    /*Assign THIM common inputs*/
    thim_input.p_articulated_veh = &st_dapm_fun_intern_data.articulated_veh;

    // TODO: Update this section for braking on collision detection
#if  (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    thim_input.dist_to_collision_mm = COLC_EbmGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);
#  else
    thim_input.dist_to_collision_mm = SI16_MAX;
#  endif
#if  (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    thim_input.dist_to_stop_mm  = COLC_CbrGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_cbr_data);
#  else
    thim_input.dist_to_stop_mm  = SI16_MAX;
#  endif
    thim_input.is_veh_standstill = fun_input->odoc_output->slow_standstill;

    thim_input.is_ctrl_sys_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
    thim_input.external_finish_req = st_dapm_fun_intern_data.external_finish_req;
#   if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_TRAILER_HITCHING)
    {
        if (st_dapm_fun_intern_data.man_op_data.requests.initialize_operator != FALSE)
        {
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = FALSE;
        }
        p_lat_ctrl_data = &st_dapm_fun_intern_data.vct_in.lat_ctrl_data;
        p_lot_ctrl_data = &st_dapm_fun_intern_data.vct_in.lot_ctrl_data;
    }
    else
#   endif
    {
        p_lat_ctrl_data = NULL;
        p_lot_ctrl_data = NULL;
    }

    THIM_Update(&thim_input,
                p_thim_output,
                p_lat_ctrl_data,
                p_lot_ctrl_data);
}

/**
 * updates the state of the current active maneuver operation.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void UpdateOperationStateTrailerHitching(const struct DAPM_fun_input_S *fun_input)
{
    if((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_TRAILER_HITCHING) &&
            (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION))
    {
        if ((st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ABORTING)
                && (st_dapm_fun_intern_data.dapm_thi_obj.current_operation_state != CAPP_OS_ABORTING))
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
        switch(st_dapm_fun_intern_data.dapm_thi_obj.current_operation_state)
        {
        case CAPP_OS_WAIT_ACTIVATION:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_WAIT_ACTIVATION;
            break;
        case CAPP_OS_ACTIVE:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_ACTIVE;
            break;
        case CAPP_OS_ABORTING:

            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_ABORTING;
            if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE)
            {
                switch (st_dapm_fun_intern_data.dapm_thi_obj.operation_abort_reason)
                {
                case THIC_OAR_EXTERNAL:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXTERNAL;
                    break;
                case THIC_OAR_TCP_LOST:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_THI_TCP_LOST;
                    break;
                case THIC_OAR_SPEED_EXCEEDED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_THI_SPEED_EXCEEDED;
                    break;
                case THIC_OAR_UNREACHABLE:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_THI_UNREACHABLE;
                    break;
                case THIC_OAR_HITCHING_DIST_EXCEEDED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_THI_HITCHING_DIST_EXCEEDED;
                    break;
                default:
                    /* Exploration mode operator shall signal external abort */
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                    break;
                }
            }
            break;
        case CAPP_OS_FINISHING:
            st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_FINISHING;
            break;
        case CAPP_OS_FREE_DRIVE:
        default:
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            break;
        }

    }
}

#endif /* F_DAS_TRAILER_HITCHING_1 == F_DAS_ON */
/**
 * initializes the VDIL-subsystem and all of its submodules out of the external VDIL-configuration space.
 * \param[in] p_dapm_cfg a pointer to the buffer where the DAPM configuration parameters are read from.
 * \param[in] p_vdim_cfg a pointer to the buffer where the VDIM configuration parameters are read from.
 * \param[in] reduce_upa_collision_area_cm specifies the UPA collision reduction area in units of cm as derived by the
 *              MOPL subsystem configuration.
 */
# if(F_DAS_SECTOR_1 == F_DAS_ON)
static bool_T InitVdil(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_vdim_cfg_S *p_vdim_cfg,
    #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                const struct DAPM_colm_cfg_S *p_colm_cfg,
    #endif
                u16 reduce_upa_collision_area_cm)
{           
        struct VDIM_cfg_S vdil_subsystem_cfg;
        struct CAPP_vehicle_geometry_S temp_vehicle_cfg;
    bool_T ret_val;
        /* fill VDIM Config: */
        VDIM_GetCfg(&vdil_subsystem_cfg);

        ret_val = InitSectLayout(&vdil_subsystem_cfg, p_vdim_cfg, p_dapm_cfg);

        if (ret_val != FALSE)
        {
            DAPM_CfgGetVdilCfg(p_vdim_cfg, p_dapm_cfg, &vdil_subsystem_cfg
            #if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                                                ,p_colm_cfg
            #endif
                );
            vdil_subsystem_cfg.sect_cfg.acoust_cfg.ct_reduction_cm = reduce_upa_collision_area_cm; // to be cleaned up by sending it from vcon

            // TODO: tcdw hysteresis configuration needs to be added (hard coded) --> needs to be updated from config. later
            #if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
            vdil_subsystem_cfg.tcdw_cfg.hyst_tc_obj_entry_ms = HYST_TC_OBJ_ENTRY_DEFAULT_MS;
            vdil_subsystem_cfg.tcdw_cfg.hyst_tc_obj_exit_ms = HYST_TC_OBJ_EXIT_DEFAULT_MS;
            #endif
            VDIM_SetCfg(&vdil_subsystem_cfg);

            /* Vehicle configuration */
            DAPM_SvcFillVehicleGeometry(&temp_vehicle_cfg, p_dapm_cfg);

            VDIM_SetVehicleCfg(&temp_vehicle_cfg);

            /* Call init after SetModuleParameters and SetVehicleCfg */
            VDIM_Init();
        if (ret_val != FALSE)
            {
                ret_val = (bool_T)(VDIM_GetState() == CAPP_STATE_STANDBY);
            }
        }

        return ret_val;
}

u8 DAPM_GetVdiReconfSuccessful(void)
{
    return st_dapm_fun_intern_data.vdi_intern_data.is_vdil_set_reconf_successful;
}

#endif /* F_DAS_SECTOR_1 == F_DAS_ON */

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * fills up the input data for the dapm_mop mini DAPM.
 * \param[out] dapm_mop_input pointer to the dapm_mop input buffer where all the input data shall be placed to.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void GetMoplInput(struct MOPM_input_S *const p_mopm_input,const struct DAPM_fun_input_S *fun_input)
{

    if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
            (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING))
    {
        if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason != DAPM_OAR_NONE)
        {
            p_mopm_input->is_external_abort = TRUE;
        }
        else
        {
            p_mopm_input->is_external_abort = FALSE;
        }
    }
    else
    {
        p_mopm_input->is_external_abort = FALSE;
    }
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    p_mopm_input->frozen_maneuver = st_dapm_fun_intern_data.man_op_data.frozen_ms;
    p_mopm_input->frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
#endif/*F_DAS_SLOT_MANAGER_2*/

    p_mopm_input->park_out_mode = st_dapm_fun_intern_data.man_op_data.parkout_mode;
    p_mopm_input->is_interrupted = st_dapm_fun_intern_data.man_op_data.interrupted;
    p_mopm_input->interrupt_stopping_dist_mm = st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm;
    p_mopm_input->steer_to_target_state = fun_input->vct_in->stt_reached;

    if (MOPC_IsVehicleSafetyReduced(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data) == TRUE)
    {
        p_mopm_input->is_scene_safety_change_allowed = TRUE;
    }
    else
    {
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
        if (VDIC_SctIsCtReductionAllowed(st_dapm_fun_intern_data.obj_ptrs.p_vdil_out->p_indication_out) == FALSE)
        {
            p_mopm_input->is_scene_safety_change_allowed = FALSE;
        }
        else
#  endif
        {
            p_mopm_input->is_scene_safety_change_allowed = TRUE;
        }
    }
    p_mopm_input->is_ctrl_system_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;

#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    p_mopm_input->veh_pos = fun_input->odoc_output->veh_pos_si32;
    p_mopm_input->veh_speed_100thkmh = fun_input->odoc_output->veh_speed_100thkph;
    p_mopm_input->veh_wheel_ang_u16f = fun_input->odoc_output->front_wheel_angle_u16f;
    p_mopm_input->is_veh_standstill =  fun_input->odoc_output->fast_standstill;
    p_mopm_input->abs_veh_vel_100th_kph = fun_input->odoc_output->veh_speed_100thkph;
#  endif

#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
    p_mopm_input->lot_ctrl_mode = st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode;
#  else
    p_mopm_input->lot_ctrl_mode = VCTC_LOT_CM_NONE;
#  endif
    p_mopm_input->gear_lever = st_dapm_fun_intern_data.gear_lever_pos;
    p_mopm_input->external_finish_req = st_dapm_fun_intern_data.external_finish_req;


    p_mopm_input->are_mirrors_folded = fun_input->veh_in->are_mirrors_folded;

    p_mopm_input->auto_choose_side = st_dapm_fun_intern_data.ac_data.filter.side;
    p_mopm_input->auto_choose_maneuver = st_dapm_fun_intern_data.ac_data.filter.auto_choose_maneuver;
    p_mopm_input->steer_to_target_state =   fun_input->vct_in->stt_reached;
    p_mopm_input->cmd_transmission_dir = fun_input->vct_in->cmd_transmission_dir;

    p_mopm_input->interrupt_stopping_dist_mm = st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm;
    p_mopm_input->is_trailer_hitch_mounted = fun_input->veh_in->is_trailer_coupling_installed;
    p_mopm_input->park_out_mode = (enum CAPP_park_out_mode_E)st_dapm_fun_intern_data.man_op_data.parkout_mode;
    p_mopm_input->is_movement_blockage_detected = fun_input->veh_in->is_movement_blockage_detected;
    p_mopm_input->is_rear_axle_ctrl_available = fun_input->veh_in->is_rear_axle_ctrl_available;

#if (F_DAS_WAYPOINTS_VISUALIZER_1  == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    if ((DAPM_AO_PARKING == st_dapm_fun_intern_data.man_op_data.active_operator) ||
        (DAPM_AO_EXPLORATION_MODE == st_dapm_fun_intern_data.man_op_data.active_operator)||
        (DAPM_AO_UNDO_PARKING == st_dapm_fun_intern_data.man_op_data.active_operator) ||
        (DAPM_AO_UNDO_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_operator))
    {
        p_mopm_input->p_hmi_traj_output = &st_dapm_fun_intern_data.man_op_data.trajectory_in;
    }
    else
    {
        p_mopm_input->p_hmi_traj_output = NULL;
    }
    p_mopm_input->hmi_mode = st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode;
#endif
    p_mopm_input->is_adjust_requested = st_dapm_fun_intern_data.is_adjust_enabled;
    p_mopm_input->target_wa_u16f = st_dapm_fun_intern_data.target_wa_u16f;
    p_mopm_input->force_gear_change = st_dapm_fun_intern_data.man_op_data.force_gear_change;
    p_mopm_input->is_external_maneuver = (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_EXT)||(st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_PATH_FOLLOW);


}


/**
 * resets the internal data of the mini DAPM and the data of the integrated subsystem.
 * Name change from ResetInternalData to ResetInternalMoplData for more clarity
 */
static void ResetInternalMoplData(void)
{
    MOPM_Reset();
    st_dapm_fun_intern_data.ac_data.result.slot_id = CAPP_NO_SLOT_ID;
    st_dapm_fun_intern_data.ac_data.result.pos_ok_info.pos_ok_typ = MOPC_NO_POS_OK;
    st_dapm_fun_intern_data.ac_data.result.pos_ok_info.no_pos_ok_reason = MOPC_NPOR_UNKNOWN;
    st_dapm_fun_intern_data.ac_data.result.distance_to_posok = SI16_MIN;
}

/**
 * initializes the MOPL-subsystem and all of its submodules out of the external MOPL-configuration space.
 * \param[in] p_dapm_cfg a pointer to the buffer where the external DAPM configuration parameters are read from.
 * \param[in] p_mopm_cfg a pointer to the buffer where the external MOPL configuration parameters are read from.
 */
static bool_T InitMopl(const struct DAPM_dapm_cfg_S *const p_dapm_cfg, const struct DAPM_mopm_cfg_S *const p_mopm_cfg)
{
    struct MOPL_cfg_S mopl_subsystem_cfg;
    struct CAPP_vehicle_geometry_S temp_vehicle_cfg;
    bool_T ret_val = TRUE;

    MOPM_GetCfg(&mopl_subsystem_cfg);

    /* Vehicle configuration */
    DAPM_SvcFillVehicleGeometry(&temp_vehicle_cfg, p_dapm_cfg);
    MOPM_SetVehicleCfg(&temp_vehicle_cfg);

    DAPM_CfgGetMoplCfg(p_mopm_cfg, p_dapm_cfg, &mopl_subsystem_cfg);


    MOPM_SetCfg(&mopl_subsystem_cfg);

    MOPM_Init();
    ret_val = (bool_T)(MOPM_GetState() == CAPP_STATE_STANDBY);

    return ret_val;
    /* << InitMopm(): To divide this Update-function is not useful. >> */
}


/**
 * updates the VDIL subsystem according to the passed mini DAPM input data along with MOPL dependency data.
 * \param[in] dapm_mop_input a pointer to a buffer containing the mini DAPMs input data.
 * \param[in] dapm_mop_update_data a pointer to a buffer containing the MOPL dependencies.
 * \requirements
 * \req{SwDD_DAPM, 478}
 * \verification
 * \vsoft
 */
static void UpdateMopl(const struct DAPM_fun_input_S *const fun_input)
{
    struct VCTC_lat_ctrl_data_S *p_lat_ctrl_data;   /**< lateral control operator data to be filled */
    struct VCTC_lot_ctrl_data_S *p_lot_ctrl_data;   /**< longitudinal control operator data to be filled */
    struct DAPM_park_slot_info_S temp_psi;
    const struct MOPC_ms_search_data_S *p_mopm_search_data;
    struct MOPM_input_S mopm_inp;

    memset(&temp_psi, 0, sizeof(temp_psi));
    memset(&mopm_inp, 0, sizeof(mopm_inp));
    /* MOPL Update */
    GetMoplInput(&mopm_inp, fun_input);
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
         (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING))
    {
        if (st_dapm_fun_intern_data.man_op_data.requests.initialize_operator != FALSE)
        {
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = FALSE;
        }
        p_lat_ctrl_data = &st_dapm_fun_intern_data.vct_in.lat_ctrl_data;
        p_lot_ctrl_data = &st_dapm_fun_intern_data.vct_in.lot_ctrl_data;


        if (((st_dapm_fun_intern_data.man_op_data.frozen_ms) >= CAPP_MS_MAX) ||
            (DAPM_GetFrozenParkSlotInfo(&temp_psi) == FALSE))
        {
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
#  endif
    {
        p_lat_ctrl_data = NULL;
        p_lot_ctrl_data = NULL;
    }

    if (st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_POUT)
    {
        mopm_inp.park_mode = MOPC_PS_PARK_OUT;
    }
    else
    {
        /* park in is used for exploration mode in undo as default as it is not needed in these modes by MOPL */
        mopm_inp.park_mode = MOPC_PS_PARK_IN;
    }

    /* set here for undo and default */
    mopm_inp.frozen_slot_id = CAPP_NO_SLOT_ID;

    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
        case DAPM_AO_FREEDRIVE:
        case DAPM_AO_P4UHOME:
        case DAPM_AO_PARKING:
        case DAPM_AO_EXPLORATION_MODE:
        case DAPM_AO_PATH_FOLLOW:
        case DAPM_AO_UNDO_EXPLORATION:
        case DAPM_AO_TRAILER_ASSIST:
        case DAPM_AO_TRAILER_HITCHING:
        case DAPM_AO_EXT:
            mopm_inp.frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
            mopm_inp.frozen_maneuver = st_dapm_fun_intern_data.man_op_data.frozen_ms;
        break;
        case DAPM_AO_UNDO_PARKING:
            mopm_inp.frozen_maneuver = CAPP_MS_UNKNOWN;
            mopm_inp.is_undo_maneuver = TRUE;
        break;
        default:
            /* park-mode not handled */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }


    /* execute module actions according to engaged state */
    switch (st_dapm_fun_intern_data.state_obj.state)
    {
        case DAPM_STATE_OFF:
        case DAPM_STATE_STANDBY:
        case DAPM_STATE_ERROR:
        break;
        case DAPM_STATE_UPDATING:
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_MOPM_RUNTIME);
#endif
            MOPM_Update(st_dapm_fun_intern_data.obj_ptrs.fila_fcr_obj,
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
            st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
#else
            NULL,
#endif
            &mopm_inp,
            p_lat_ctrl_data, p_lot_ctrl_data);

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_MOPM_RUNTIME);
#endif
            p_mopm_search_data = MOPM_GetOutputPtr()->p_posok_data;

            MOPC_GetAutochosenData(p_mopm_search_data,
                    &st_dapm_fun_intern_data.ac_data.result.pos_ok_info.no_pos_ok_reason,
                    &st_dapm_fun_intern_data.ac_data.result.pos_ok_info.pos_ok_typ,
                    &st_dapm_fun_intern_data.ac_data.result.ms,
                    &st_dapm_fun_intern_data.ac_data.result.alloc,
                    &st_dapm_fun_intern_data.ac_data.result.distance_to_posok,
                    &st_dapm_fun_intern_data.ac_data.result.slot_id);
            st_dapm_fun_intern_data.mopl_current_operation_state = MOPM_GetOperatorState();
            st_dapm_fun_intern_data.obj_ptrs.p_mopl_out = MOPM_GetOutputPtr();
        break;
        case DAPM_STATE_SHUTDOWN:
            ResetInternalMoplData();
        break;
        default:
            /* transmitted state not implemented */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }
    st_dapm_fun_intern_data.frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
}

/**
 * instructs the system to enable the adjustment phase at the end of an active parking maneuver. The adjustment
 * phase is used that if the vehicle after reaching the goal position needs to be adjusted via an external
 * device like a smartphone, the parking maneuver can be kept active as long as long as the DAS input signal
 * DAPM_veh_input_S::DAPM_vehicle_S::is_veh_move_allowed_in_adjust stays \li \c TRUE.
 * \param[in] is_adjust_enabled specifies that adjusment shall be active during all the following activated
 * parking maneuvers.
 */
void DAPM_SetAdjustEnable(bool_T is_adjust_enabled)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetAdjustEnable);
#endif
    st_dapm_fun_intern_data.is_adjust_enabled = is_adjust_enabled;
}
/**
 * instructs the system to request a gear change and move a step in opposite direction
 * \param[in] force_gear_change specifies that gear change shall happen and car move 1 meter in opp direction
 * parking maneuvers.
 */
void DAPM_ForceManGearChange(bool_T force_gear_change)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ForceManGearChange);
#endif
    st_dapm_fun_intern_data.man_op_data.force_gear_change = force_gear_change;
}

/**
 * Input Interface for target wheel angle for steer to Center Phase
 *
 * \param[in] target_wa_u16f  external target angle
 */
void DAPM_SetTargetWaU16f(u16 target_wa_u16f)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetTargetWaU16f);
#endif
    st_dapm_fun_intern_data.target_wa_u16f = target_wa_u16f;
}

/**
 * provides the path calculated for the active park maneuver. If a park maneuver is active (frozen slot in FILA), the
 * path for the active park maneuver is provided in the output parameter. The return value signals if the
 * returned path is valid (\c TRUE) or not (\c FALSE).
 *
 * \param[out] p_path pointer to a buffer to be filled with the path data.
 * \return \li \c TRUE if valid data is provided (a parking slot must be frozen in FILA), \li \c FALSE otherwise.
 */
bool_T DAPM_GetPath(struct CAPP_path_S *p_path)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPath);
#endif
    bool_T ret_val=FALSE;
    if (NULL != p_path)
    {
        if (st_dapm_fun_intern_data.frozen_slot_id != CAPP_NO_SLOT_ID)
        {
            MOPC_GetPath(MOPM_GetOutputPtr()->p_traj_data, p_path);
            ret_val = TRUE;
        }
    }
    else {
        ret_val = FALSE;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
    return ret_val;
}

/**
 * returns the new_path flag. The flag is only valid after the DAS cycle and before the next DAS cycle is executed. The
 * execution of the next DAS cycle will reset the flag if it was set before and there is no new path calculated.
 * \return \li \c TRUE if a new path by the MOPL subsystem was calculated, \li \c FALSE otherwise.
 */
bool_T DAPM_IsPathNew(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsPathNew);
#endif

    bool_T ret_val=FALSE;

    if (MOPC_IsPathNewToggle(MOPM_GetOutputPtr()->p_traj_data) == TRUE)
    {
        ret_val = TRUE;
    }
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    else if (PFLM_IsNewOutputPath() == TRUE)
    {
        ret_val = TRUE;
    }
#endif
    else
    {
        /* do nothing */
    }
    return ret_val;
}

/**
 * informs the application if the point of no return (PONR) in an active parking maneuver is reached.
 * If the reverse gear is deactivated before reaching the PONR, the parking maneuver will abort with the respective
 * abort reason. After the PONR the 2nd move (forward) is executed.
 * \return \li \c TRUE if the point of no return is reached, \li \c FALSE otherwise.
 */
bool_T DAPM_IsPonrReached(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsPonrReached);
#endif
    return MOPC_IsPonrReached(MOPM_GetOutputPtr()->p_traj_data);
}

/**
 * provides the goal position for the active park maneuver. If a park maneuver is active (frozen slot in FILA), the
 * goal position for the active park maneuver is provided in the output parameter. The return value signals if the
 * returned goal position is valid (\c TRUE) or not (\c FALSE).
 *
 * \param[out] p_goal_position pointer to a buffer to be filled with the goal position data.
 * \return \li \c TRUE if valid data is provided (a parking slot must be frozen in FILA), \li \c FALSE otherwise.
 */

bool_T DAPM_GetActiveGoalPosition(struct GL2D_frame_S *p_goal_position)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetActiveGoalPosition);
#endif
    struct GL2D_frame_ex_S ex_goal_position;
    bool_T ret_val = FALSE;

    if (NULL != p_goal_position)
    {
        MOPC_GetUpdatedGoalPos(MOPM_GetOutputPtr()->p_traj_data, &ex_goal_position);
        *p_goal_position = ex_goal_position.frame;
        ret_val = TRUE;
    }
    else {
        ret_val = FALSE;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
    return ret_val;
}

/**
 * provides the step number of the active park maneuver, i.e. the number of moves based on the gear / hint changes
 * within the current active parking maneuver.
 *
 * \return the current step number.
 */
u8 DAPM_GetStepNumber(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetStepNumber);
#endif
    return MOPC_GetStepNumber(MOPM_GetOutputPtr()->p_traj_data);
}

/**
 * Return value indicates if current path is expected to reach the goal position.
 *
 * \return current path probably leads to goal position.
 */
bool_T DAPM_IsPathToGoalExpected(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsPathToGoalExpected);
#endif
    return MOPC_IsPathToGoal(MOPM_GetOutputPtr()->p_traj_data);
}

/**
 * sets the auto-choose filter. Auto-choose means that the system proposes a default slot along with its
 * default maneuver strategy and allocation to park in. It is determined by the slots geometry.
 *
 * The filter determines what kind of slots shall be consider during its default assignment, i.e. the
 * maneuver strategy and the side. E.g. Setting the side filter to CAPP_SIDE_RIGHT means that only
 * slots on the right side are considered, or if  alignment is set CAPP_SA_PARALLEL only parallel slots
 * shall be considered.
 * \param[in] ac_filter the filter to set.
 */
void DAPM_SetAutoChooseFilter(const struct DAPM_auto_choose_filter_S *ac_filter)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetAutoChooseFilter);
#endif

    if (NULL != ac_filter)
    {
        st_dapm_fun_intern_data.ac_data.filter = *ac_filter;
    }
    else {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
}

/**
 * returns the auto-choose result, i.e. the slot proposed by the system as a default
 * slot to park in along with its most probable maneuver strategy and allocation.
 * \param[out] result a buffer allocated by the application where the auto-choose result can be stored to.
 */
void DAPM_GetAutoChooseResult(struct DAPM_auto_choose_result_S *result)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetAutoChooseResult);
#endif

    if (NULL != result)
    {
        *result = st_dapm_fun_intern_data.ac_data.result;
    }
    else {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
}

/**
 * indicates if the reduction of the continuous tone borders is active. Use this interface to check if the reduction
 * of the continuous tone borders is active. If a parking maneuver is active and the parking slot is short the MOPL
 * system reduces the safety distances and the continuous tone borders will be reduced by VDIL (if configured).
 *
 * \return \li \c TRUE if reduction of the continuous tone borders is active, \li \c FALSE otherwise.
 */
bool_T DAPM_IsCtBorderReductionActive(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsCtBorderReductionActive);
#endif
    return MOPC_IsVehicleSafetyReduced(MOPM_GetOutputPtr()->p_traj_data);
}

/**
 * instructs the system to shift the goal area.
 */
bool_T DAPM_InGoalShiftArea(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_InGoalShiftArea);
#endif
    return MOPC_IsVehicleInGoalShiftArea(MOPM_GetOutputPtr()->p_traj_data);
}
#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)

void DAPM_MopFillContourZipyData(struct MOPC_zpy_contour_S *p_temp_contour)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_MopFillContourZipyData);
#endif
    MOPM_FillContourZipyData(p_temp_contour);
}

#endif /* (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON) */


#endif /* F_DAS_MOPL_PLATFORM_1 == F_DAS_ON */


#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
/**
 * fills up the input data for the dapm_col mini DAPM.
 * \param[out] dapm_col_input pointer to the dapm_col input buffer where all the input data shall be placed to.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void GetColaInput(struct COLM_input_S *const colm_input, const struct DAPM_fun_input_S *const fun_input)
{
    (void)memset(colm_input, 0, sizeof(*colm_input));

#if (F_DAS_WAYPOINTS_VISUALIZER_1  == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    colm_input->p_hmi_traj_output = &st_dapm_fun_intern_data.man_op_data.trajectory_in;
    colm_input->hmi_mode = st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode;
#endif

#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    colm_input->veh_driving_dir = fun_input->odoc_output->warn_dir;
    colm_input->veh_speed_100thkmh = fun_input->odoc_output->veh_speed_100thkph;
    colm_input->veh_standstill = fun_input->odoc_output->fast_standstill;
    colm_input->veh_wheel_ang_u16f = fun_input->odoc_output->front_wheel_angle_u16f;
    colm_input->veh_pos = fun_input->odoc_output->veh_pos_si32;
    colm_input->is_odometry_reliable = fun_input->odoc_output->is_reliable;

#if(F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) && (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    colm_input->driven_distance_mm = fun_input->odoc_output->dr_dist_since_dr_dir_change;
#endif
#  endif

    colm_input->is_trailer_hitch_installed = fun_input->veh_in->is_trailer_coupling_installed;
    colm_input->is_mirrors_folded = fun_input->veh_in->are_mirrors_folded;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)

    if (st_dapm_fun_intern_data.man_op_data.active_operator== DAPM_AO_EXPLORATION_MODE)
    {
        colm_input->ctrl_system_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;

#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
#    if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
        colm_input->required_ctrl_mode = st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode;
#    else
        colm_input->required_ctrl_mode = VCTC_LOT_CM_NONE;
#    endif
#  endif
    }
    else
    {
        colm_input->ctrl_system_active = FALSE;
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
        colm_input->required_ctrl_mode = VCTC_LOT_CM_NONE;
#endif
    }

    colm_input->active_maneuver_mode = COLC_AM_NONE;

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_EXPLORATION_MODE)
    {
        colm_input->active_maneuver_mode = COLC_AM_EXPLORATION;
    }
    else if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_ADVANCED_EXPLORATION)
    {
        colm_input->active_maneuver_mode = COLC_AM_ADV_EXPLORATION;
    }

    if((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE) ||
            (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE))
    {
        colm_input->enable_mexp_pos_ok = TRUE;
    }
    else
    {
        colm_input->enable_mexp_pos_ok = FALSE;
    }
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
    u8 close_dist_corners_num;
    close_dist_corners_num = CloseDistCornersNum();
    if (close_dist_corners_num >= 3)
    {
        colm_input->park_out_standstill_set = TRUE;
    }
    else
    {
        colm_input->park_out_standstill_set = FALSE;
    }
    close_dist_corners_num = CloseDistCornersNum();
    if (close_dist_corners_num == 0)
    {
        colm_input->park_out_standstill_reset = TRUE;
    }
    else
    {
        colm_input->park_out_standstill_reset = FALSE;
    }
#endif
#endif

    if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_UNDO_EXPLORATION)
    {
        colm_input->is_undo_exploration = TRUE;
    }
    else
    {
        colm_input->is_undo_exploration = FALSE;
    }

    if (st_dapm_fun_intern_data.man_op_data.active_operator  == DAPM_AO_FREEDRIVE)
    {
#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
        if (TRUE == st_dapm_fun_intern_data.enable_corrective_steering)
        {
            colm_input->active_maneuver_mode = COLC_AM_CORRECTIVE_STEERING_FREEDRIVE;
        }
        else
#endif /* (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)*/
        {
            colm_input->active_maneuver_mode = COLC_AM_FREEDRIVE;
        }
    }


#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) && ((F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON))
    if ((st_dapm_fun_intern_data.man_op_data.active_operator  == DAPM_AO_PATH_FOLLOW) &&
            (st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode != VCTC_LOT_CM_FULL_AUTOMATIC))
    {
        colm_input->active_maneuver_mode = COLC_AM_BDA_FREEDRIVE;
    }
#endif /* (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) && (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)*/

    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE)
    {
        if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason != DAPM_OAR_NONE)
        {
            colm_input->external_abort = TRUE;
        }
        else
        {
            colm_input->external_abort = FALSE;
        }
    }
    else
#  endif /*(F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)*/
    {
        colm_input->external_abort = FALSE;
    }

    st_dapm_fun_intern_data.man_op_data.requests.init_colm = FALSE;
    colm_input->reverse_gear = DAPM_SvcIsReverseGearIn(st_dapm_fun_intern_data.gear_lever_pos);
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    colm_input->veh_wheel_ang_rear_u16f = fun_input->odoc_common_input->rear_axle_angle.angle_si16f;
    colm_input->steering_moment_10th_nm = fun_input->odoc_common_input->steering_moment.steering_moment_10th_nm;
#  endif
    colm_input->external_finish_req = st_dapm_fun_intern_data.external_finish_req;
    colm_input->is_rear_axle_steering_available = fun_input->veh_in->is_rear_axle_ctrl_available;
#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    colm_input->is_ebm_braking_requested = fun_input->vct_in->is_emergency_brake_requested;
#else
    colm_input->is_ebm_braking_requested = false;
#endif
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    colm_input->external_resume_req = st_dapm_fun_intern_data.man_op_data.external_resume_req;
    colm_input->is_operation_state_interrupted = st_dapm_fun_intern_data.man_op_data.interrupted;
    colm_input->interrupt_stopping_distance_mm = st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm;
#  else
    colm_input->external_resume_req = FALSE;
    colm_input->is_operation_state_interrupted = FALSE;
    colm_input->interrupt_stopping_distance_mm = 0;
#  endif

    colm_input->p_fila_fcr_obj = st_dapm_fun_intern_data.obj_ptrs.fila_fcr_obj;
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    colm_input->p_fila_psl_obj = st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj;
#endif
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1  == F_DAS_ON)
    colm_input->p_fila_efx_obj = st_dapm_fun_intern_data.obj_ptrs.p_fila_efx_obj;
#endif
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    colm_input->steer_to_target_state = fun_input->vct_in->stt_reached;
#endif
    colm_input->is_trailer_attached = IsTrailerAttached();

}

static void UpdateCola(const struct DAPM_fun_input_S *fun_input)
{
    struct COLM_input_S colm_input;
    (void) memset(&colm_input, 0, sizeof(colm_input));
    struct VCTC_lat_ctrl_data_S* p_lat_ctrl_data = NULL;
    struct VCTC_lot_ctrl_data_S* p_lot_ctrl_data = NULL;
    /* COLA Update */
    GetColaInput(&colm_input, fun_input);

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
     if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE) ||
             (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_EXPLORATION))
    {
        if (st_dapm_fun_intern_data.man_op_data.requests.initialize_operator  != FALSE)
        {
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);

            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = FALSE;
        }
        p_lat_ctrl_data = &st_dapm_fun_intern_data.vct_in.lat_ctrl_data;
        p_lot_ctrl_data = &st_dapm_fun_intern_data.vct_in.lot_ctrl_data;

    }
    else
#  endif
    {
        p_lat_ctrl_data = NULL;
        p_lot_ctrl_data = NULL;
    }

    if (st_dapm_fun_intern_data.man_op_data.requests.init_colm != FALSE)
    {
        COLM_Init();
    }
#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && (F_DAS_SECTOR_1 == F_DAS_ON))
    MEXP_SetReduceCyclesBeforePause(CheckSectorDistForMexpPause());
#endif
#endif
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_COLM_RUNTIME);
#endif

    COLM_Update(&colm_input
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                ,p_lat_ctrl_data, p_lot_ctrl_data
#endif
               );

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_COLM_RUNTIME);
#endif
    st_dapm_fun_intern_data.cola_current_operation_state = COLM_GetOperationStatus();
    st_dapm_fun_intern_data.cola_operation_abort_reason = COLM_GetAbortReason();
}
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * snapshots the input data necessary to run a VDIL update.
 * \param[out] pointer to a buffer to be filled with the input data necessary for a VDIL update.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void GetVdilInput(struct VDIM_input_S *vdil_input, const struct DAPM_fun_input_S *fun_input)
{
    (void) memset(vdil_input, 0, sizeof(*vdil_input));


    vdil_input->front_sector_reset_req_mask = st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.front_sectors;
    vdil_input->rear_sector_reset_req_mask = st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.rear_sectors;
    vdil_input->left_sector_reset_req_mask = st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.left_sectors;
    vdil_input->right_sector_reset_req_mask = st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.right_sectors;
    vdil_input->is_reset_sides_and_scan_req = st_dapm_fun_intern_data.vdi_intern_data.is_reset_sides_and_scan_req;
    /* reset sector reset mask */
    (void)memset(&st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask, 0, sizeof(st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask));
    st_dapm_fun_intern_data.vdi_intern_data.is_reset_sides_and_scan_req = FALSE;

#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    if (((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
            (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING)) &&
        (st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active != FALSE))
    {
        vdil_input->is_ct_reduction_req =
                (MOPC_IsVehicleSafetyReduced(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data));
    }
    else
#  endif
    {
        vdil_input->is_ct_reduction_req = FALSE;
    }

    vdil_input->is_standstill_reset_req = OBJC_HasStandstillResetOccurred();
    vdil_input->p_fcr_obj = st_dapm_fun_intern_data.obj_ptrs.fila_fcr_obj;
    vdil_input->is_enabled = TRUE;
    vdil_input->is_enabled_sect = TRUE;
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    vdil_input->warning_dir = fun_input->odoc_output->warn_dir;
    vdil_input->veh_speed_100thkph = fun_input->odoc_output->veh_speed_100thkph;
    vdil_input->is_standstill = fun_input->odoc_output->fast_standstill;
    vdil_input->wheel_angle.wheel_angle_u16f = fun_input->odoc_output->front_wheel_angle_u16f;
    vdil_input->wheel_angle_rear_u16f = fun_input->odoc_common_input->rear_axle_angle.angle_si16f;
    vdil_input->wheel_angle.timestamp_512us = fun_input->odoc_output->veh_pos_si32.timestamp_2us >> 8;
    vdil_input->is_odometry_reliable = fun_input->odoc_output->is_reliable;
    vdil_input->p_global_pos = &fun_input->odoc_output->veh_pos_si32;
    vdil_input->wheel_angle_velocity = fun_input->odoc_output->fwa_vel_si16f_per_sec;
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    vdil_input->active_man = st_dapm_fun_intern_data.man_op_data.active_maneuver;
#endif
#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    vdil_input->g_use_steerable_rear_axle = fun_input->veh_in->is_rear_axle_ctrl_available;
    vdil_input->driven_distance_mm = fun_input->odoc_output->dr_dist_since_dr_dir_change;
    vdil_input->p_fila_efx_obj = st_dapm_fun_intern_data.obj_ptrs.p_fila_efx_obj;
#endif
#ifdef DESTD_BMW_USS_UCAP
    vdil_input->enable_rear_warning = st_dapm_fun_intern_data.enable_rear_warning;
#endif /* DESTD_BMW_USS_UCAP */
#ifdef DESTD_BMW_USS_UCAP
    if (st_dapm_fun_intern_data.enable_rear_warning != FALSE)
    {
        vdil_input->is_trailer_coupled = FALSE;
    }
    else
    {
        vdil_input->is_trailer_coupled = TRUE;
    }
#else
    if(FALSE != fun_input->veh_in->is_trailer_attached_valid)
    {
        vdil_input->is_trailer_coupled = fun_input->veh_in->is_trailer_attached;
    }
    else
    {
        vdil_input->is_trailer_coupled = FALSE;
    }
#endif /* DESTD_BMW_USS_UCAP */

    # if (F_DAS_SECT_USE_BRAKE_DATA_1 == F_DAS_ON)
    vdil_input->is_ebm_braking_requested = fun_input->vct_in->is_emergency_brake_requested;
    vdil_input->p_ebm_brake_data =st_dapm_fun_intern_data.cola_ptr->p_ebm_data ;
    #endif

    vdil_input->is_trailer_hitch_installed = fun_input->veh_in->is_trailer_coupling_installed;
    vdil_input->is_left_door_opened = fun_input->veh_in->is_left_door_opened;
    vdil_input->is_right_door_opened =fun_input->veh_in->is_right_door_opened;
}

static void UpdateVdil(const struct DAPM_fun_input_S *fun_input)
{
    struct VDIM_input_S vdil_input;

    GetVdilInput(&vdil_input, fun_input);

    if (TRUE ==  st_dapm_fun_intern_data.vdi_intern_data.is_vdil_reconf_requested)
    {
         struct VDIC_sect_reconfig_S old_reconf_cfg;
         st_dapm_fun_intern_data.vdi_intern_data.is_vdil_set_reconf_successful = VDIC_RECONF_DEFAULT;

         /* Get current reconfiguration values first to save in backup */
         VDIM_GetSectReconfCfg(&old_reconf_cfg);

         /* Set reconfiguration values */
         bool_T is_success = VDIM_SetSectReconfCfg(&( st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj));

         if ((is_success == FALSE) ||
             (VDIM_GetError() != CAPP_ERR_NONE))
         {
             /* Revert to old configuration if any error occurs */
             (void)VDIM_SetSectReconfCfg(&old_reconf_cfg);
             st_dapm_fun_intern_data.vdi_intern_data.is_vdil_set_reconf_successful = VDIC_RECONF_FAILED;
         }
         else
         {
             st_dapm_fun_intern_data.vdi_intern_data.is_vdil_set_reconf_successful = VDIC_RECONF_SUCCESS; 
         }

         st_dapm_fun_intern_data.vdi_intern_data.is_vdil_reconf_requested = FALSE;
    }

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_VDIM_RUNTIME);
#endif
        VDIM_Update(&vdil_input);
        ProcessVdilOutput();
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StopMeasurement(XRUTM_VDIM_RUNTIME);
#endif
}
#endif


#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
static void reverseFramesAndElevationsInPlace(struct GL2D_frame32_S* frames,
                                              struct CAPP_waypoint_elevation_S* elevations,
                                              u8 num_frames)
{
    if(num_frames > 0)
    {
        u16 left = 0;
        u16 right = num_frames - 1;

        while(left < right)
        {
            if (NULL != frames)
            {
                struct GL2D_frame32_S tmp_frame;

                tmp_frame = frames[left];
                frames[left] = frames[right];
                frames[right] = tmp_frame;
            }

            if (NULL != elevations)
            {
                struct CAPP_waypoint_elevation_S tmp_elevation;

                tmp_elevation = elevations[left];
                elevations[left] = elevations[right];
                elevations[right] = tmp_elevation;
            }

            ++left;
            --right;
        }
    }
}
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
static void UpdateHmih(const struct DAPM_fun_input_S *fun_input)
{
    struct HMIM_input_S hmim_input;

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct VTRC_rec_bda_path_data_S bda_traj_data;
#      if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    struct VTRC_rec_p4uh_path_data_S p4uh_traj_data;
#      endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#    endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) */

    (void)memset(&hmim_input, 0, sizeof(hmim_input));

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    (void)memset(&bda_traj_data, 0, sizeof(bda_traj_data));
#      if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    (void)memset(&p4uh_traj_data, 0, sizeof(p4uh_traj_data));
#      endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#    endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) */

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
#    if (F_DAS_P4U_HOME_1 == F_DAS_ON)
        if((st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_P4UH_PATH_BY_ID) ||
           (st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_P4UH_REC_PATH_BY_ID))
        {
            hmim_input.req_p4uh_path_id = st_dapm_fun_intern_data.man_op_data.pathId;
        }
        /* If the HMI mode was just changed and the active maneuver is path-follower, 
           the HMI should continue displaying the previously requested path. 
           This is because the path-follower module update is executed after the visualization update, 
           ensuring the visualization remains consistent during the maneuver and prevents flickering */
        else if (((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW) ||
                  (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME) ||
                  (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_EXPLORATION)) &&
                  ((st_dapm_fun_intern_data.man_op_data.prev_hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_P4UH_PATH_BY_ID) ||
                   (st_dapm_fun_intern_data.man_op_data.prev_hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_P4UH_REC_PATH_BY_ID)))
        {
            hmim_input.req_p4uh_path_id = st_dapm_fun_intern_data.man_op_data.prev_pathId;
        }            
#    endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) */

#  if ((F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) || (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON))
    hmim_input.park_slots_obj = st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj;
#  endif /*(F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) || (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON)*/

#  if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
#    if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    DAPM_GetActiveGoalPosition(&hmim_input.mopl_goal);
#    endif
    /* Set Parking Active State on change, when parking active flag was not set previously, and the active operator is set to Parking,
     * and waiting until Parking is active */
#    if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if(st_dapm_fun_intern_data.man_op_data.enable_active_parking_hmi == FALSE &&
            st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING &&
            st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ACTIVE)
    {
        st_dapm_fun_intern_data.man_op_data.enable_active_parking_hmi = TRUE;

    }
    /* Set parking active to false, when it was previously active and the active maneuver leaves the Parking operator */
    else if(st_dapm_fun_intern_data.man_op_data.enable_active_parking_hmi == TRUE &&
            st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PARKING)
    {
        st_dapm_fun_intern_data.man_op_data.enable_active_parking_hmi = FALSE;
    }
#    endif
    hmim_input.is_parking_active = st_dapm_fun_intern_data.man_op_data.enable_active_parking_hmi;
#  endif /* (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) */

#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
    hmim_input.p_traj_input = &st_dapm_fun_intern_data.man_op_data.trajectory_in;
#    if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    hmim_input.driven_distance_mm = fun_input->odoc_output->dr_dist_since_dr_dir_change;
#    endif
#    if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    hmim_input.p_ext_veh_pos = &(fun_input->odot_ext_in->ext_position);
#    endif
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) */

#  if ((F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) || (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON))
#    if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        hmim_input.p_veh_pos = &fun_input->odoc_output->veh_pos_si32;
#    endif
#  endif /* (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) || (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON) */

#  if ((F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON))
    /* parameters used by both, wpvh and psvh */
    hmim_input.frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
    hmim_input.frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
    hmim_input.is_standstill = fun_input->odoc_output->fast_standstill;
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON) */

#  if ((F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) || (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON))
    hmim_input.p_mopc_posok_obj = st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data;
    hmim_input.enable_clustering = st_dapm_fun_intern_data.enable_vocl_clustering;
#  endif
#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON) && (F_DAS_AVP_AVPM == F_DAS_ON)
    hmim_input.p_loc_pos = NULL;
#endif

    HMIM_Update(&hmim_input);
}
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * returns the goal alignment based on a given parking slot and maneuver strategy.
 * \param[in] the type of the goal alignment
 * \param[in] whether correct goal alignment was found
 */
static enum DAPM_goal_align_E GetGoalAlignment(enum FILC_psl_goal_alignment_x_E goal_alignment_x,
                                               bool_T goal_alignment_found)
{
    enum DAPM_goal_align_E ret_val = DAPM_GA_UNKNOWN;

    if (goal_alignment_found != FALSE)
    {
        switch (goal_alignment_x)
        {
        case FILC_GOAL_ALIGN_X_SUPPRESS:
            ret_val = DAPM_GA_SUPPRESS;
            break;
        case FILC_GOAL_ALIGN_X_OBJ_CENTER:
            ret_val = DAPM_GA_OBJ_CENTER;
            break;
        case FILC_GOAL_ALIGN_X_OBJ_START:
            ret_val = DAPM_GA_OBJ_START;
            break;
        case FILC_GOAL_ALIGN_X_OBJ_END:
            ret_val = DAPM_GA_OBJ_END;
            break;
        case FILC_GOAL_ALIGN_X_LINE_CENTER:
            ret_val = DAPM_GA_LINE_CENTER;
            break;
        case FILC_GOAL_ALIGN_X_LINE_START:
            ret_val = DAPM_GA_LINE_START;
            break;
        case FILC_GOAL_ALIGN_X_LINE_END:
            ret_val = DAPM_GA_LINE_END;
            break;
        case FILC_GOAL_ALIGN_X_VEHICLE_AXIS:
            ret_val = DAPM_GA_VEHICLE_AXIS;
            break;
        default:
            ret_val = DAPM_GA_UNKNOWN;
            /* unhandled goal alignment */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            break;
        }
    }


    return ret_val;
}

/**
 * fills a DAPM slot info element based on a given parking slot.
 * \param[in] slot the parking slot where the information shall be extracted from.
 * \param[out] result the extracted DAPM slot info element
 */
static void FillPsi(struct DAPM_park_slot_info_S *result, const struct CAPP_parking_slot_S *slot)
{
#if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    bool_T ret = FALSE;
    bool_T p_is_slot_garage_slot = FALSE;
    bool_T p_is_slot_dive_in_slot = FALSE;
#endif
    bool_T outpark = FALSE;
    bool_T goal_alignment_found = FALSE;
    struct FILC_psl_goal_output_S goal_output;
#if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    struct GL2D_frame_S hmi_goal_frame;
#endif
    result->start_obj_type = slot->obj_start.basic_object.type;
    result->end_obj_type = slot->obj_end.basic_object.type;
    if ((slot->ground_line_valid[0]==TRUE) || (slot->ground_line_valid[2]==TRUE))
    {
        result->is_ground_line_detected = TRUE;
    }
    else
    {
        result->is_ground_line_detected = FALSE;
    }

    result->allocation = slot->allocation;
    result->slot_align = slot->alignment;
    result->slot_type = slot->type;
    result->is_fishbone = slot->is_fishbone;
    if (FILC_PslCalcSlotDepth(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, slot->id,
                              &(result->depth_start_mm), &(result->depth_end_mm)) == FALSE)
    {
        result->depth_end_mm = 0;
    }
    if ((slot->obj_side_prim.type == CAPP_OT_LOW) || (slot->obj_side_sec.type == CAPP_OT_LOW))
    {
        result->is_curb_detected = TRUE;
    }
    else
    {
        result->is_curb_detected = FALSE;
    }
    if ((slot->obj_side_prim.type == CAPP_OT_HIGH) || (slot->obj_side_sec.type == CAPP_OT_HIGH))
    {
        result->is_wall_detected = TRUE;
    }
    else
    {
        result->is_wall_detected = FALSE;
    }

    if (FILC_PslCalcSlotLength(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, slot->id, &(result->length_mm)) == FALSE)
    {
        result->length_mm = 0;
    }

#if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    ret = FILC_PslGetFrontSlotType(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, slot->id, &p_is_slot_garage_slot, &p_is_slot_dive_in_slot);
    if ((ret != FALSE) && (p_is_slot_garage_slot != FALSE))
    {
        result->is_garage = TRUE;
    }
    else
    {
        result->is_garage = FALSE;
    }
#endif
    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING)
    {
        switch (st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_undo_data->maneuver)
        {
        case CAPP_MS_OEB:
        case CAPP_MS_OEF:
        case CAPP_MS_OAF:
            outpark = TRUE;
            break;
        default:
            outpark = FALSE;
            break;
        }
    }
    else if (st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_POUT)
    {
          outpark = TRUE;
    }
    else
    {
          outpark = FALSE;
    }





    if (outpark == FALSE)
    {
#  if (F_DAS_PARK_PARA_BW_2 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_PAB,
                           &(result->pos_ok_info[DAPM_MS_PAB_OAF].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PAB_OAF].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PAB_OAF] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_PAB, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_PAB);
        result->goal_alignment[DAPM_MS_PAB_OAF] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PAB_OAF] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PAB_OAF] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_PAB, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PAB_OAF] = hmi_goal_frame;
            }
#       endif
#  endif
#  if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON))
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_PEB,
                           &(result->pos_ok_info[DAPM_MS_PEB_OEB].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PEB_OEB].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PEB_OEB] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_PEB, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_PEB);
        result->goal_alignment[DAPM_MS_PEB_OEB] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PEB_OEB] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PEB_OEB] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_PEB, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PEB_OEB] = hmi_goal_frame;
            }
#       endif
        result->mpeb_num_of_steps =
                MOPC_GetExpectedNumSteps(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_PEB);
#  endif
#  if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_PEF,
                           &(result->pos_ok_info[DAPM_MS_PEF_OEF].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PEF_OEF].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PEF_OEF] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_PEF, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_PEF);
        result->goal_alignment[DAPM_MS_PEF_OEF] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PEF_OEF] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PEF_OEF] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_PEF, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PEF_OEF] = hmi_goal_frame;
            }
#       endif
        result->mpef_num_of_steps =
                MOPC_GetExpectedNumSteps(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_PEF);
#  endif
#  if (F_DAS_LONG_RANGE_SLOT_DET_2 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_GPF,
                           &(result->pos_ok_info[DAPM_MS_GPF].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_GPF].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_GPF] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_GPF, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_GPF);
        result->goal_alignment[DAPM_MS_GPF] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_GPF] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_GPF] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_GPF, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_GPF] = hmi_goal_frame;
            }
#       endif
#  endif
#  if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
            result->dist_to_confirm_pos_cm = FILC_PslGetDistToConfirmedPos(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,slot->id);
#endif/*(F_DAS_SLOT_DETECTION_3 == F_DAS_ON)*/
    }
    else
    {
        if((   ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE) && (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_NONE))
                || (st_dapm_fun_intern_data.man_op_data.frozen_slot_id == slot->id) ))
        {
#  if (F_DAS_PARK_OUT_PARA_1 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_OAF ,
                           &(result->pos_ok_info[DAPM_MS_PAB_OAF].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PAB_OAF].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PAB_OAF] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_OAF, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_OAF);
        result->goal_alignment[DAPM_MS_PAB_OAF] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PAB_OAF] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PAB_OAF] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_OAF, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PAB_OAF] = hmi_goal_frame;
            }
#       endif
#  endif
#  if (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_OEB,
                           &(result->pos_ok_info[DAPM_MS_PEB_OEB].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PEB_OEB].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PEB_OEB] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_OEB, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_OEB);
        result->goal_alignment[DAPM_MS_PEB_OEB] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PEB_OEB] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PEB_OEB] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_OEB, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PEB_OEB] = hmi_goal_frame;
            }
#       endif
#  endif
#  if (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON)
        (void)MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot->id, CAPP_MS_OEF,
                           &(result->pos_ok_info[DAPM_MS_PEF_OEF].no_pos_ok_reason),
                           &(result->pos_ok_info[DAPM_MS_PEF_OEF].pos_ok_typ));
        result->distance_to_posok[DAPM_MS_PEF_OEF] =
                        MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, CAPP_MS_OEF, slot->id);

        goal_alignment_found = FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output, slot->id, CAPP_MS_OEF);
        result->goal_alignment[DAPM_MS_PEF_OEF] = GetGoalAlignment(goal_output.goal_alignment_x, goal_alignment_found);
        if (goal_alignment_found != FALSE)
        {
            result->goal_frame_to_slot[DAPM_MS_PEF_OEF] = goal_output.goal_frame.frame;
            result->curb_alignment[DAPM_MS_PEF_OEF] = goal_output.goal_over_side_obj;
        }
#       if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
            if(HMIC_GetSlotGoalFrame(slot->id, CAPP_MS_OEF, &hmi_goal_frame) != FALSE)
            {
                result->hmi_goal_frame_to_veh[DAPM_MS_PEF_OEF] = hmi_goal_frame;
            }
#       endif
#  endif
        }
    }
    st_dapm_fun_intern_data.is_park_out_active = outpark;
    result->slot_id = slot->id;
    result->veh_theta_u16f = slot->car_to_slot_mm.theta_u16f;
    result->veh_x_mm = slot->car_to_slot_mm.coord_mm.x;
    result->veh_y_mm = slot->car_to_slot_mm.coord_mm.y;
}


/**
 * fills the internal DAPM slot information array for a given spatial allocation sorted in longitudal direction, i.e.
 * the first element in the result represents the last slot detected behind the vehicle, the second element represents
 * the after next slot in behind the vehicle.
 * \param[in] spat the spatial allocation for which the array shall be filled.
 * \param[out] results the DAPM slot info array filled with parking slots longitudal sorted.
 * \param[inout] num_results specifies the maximum number of results allowed by the user, and stores the number of
 *                           parking slots found by the system for the given spatial allocation.
 */
static void FillPsiSorted(enum CAPP_spatial_alloc_E spat,
                          struct DAPM_park_slot_info_S *results,
                          u8 *num_results)
{
    u8 i;
    u8 max_num_results;

    max_num_results = *num_results;
    *num_results = 0;

    for (i = 0; i < max_num_results; i++)
    {
        struct CAPP_parking_slot_S slot_loc;

        if (FILC_PslGetSlotSorted(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &slot_loc, i,
                                  spat, CAPP_SA_UNKNOWN) != FALSE)
        {
            results[i].slot_id = CAPP_NO_SLOT_ID;
            FillPsi(&results[i], &slot_loc);
            (*num_results)++;
        }
        else
        {
            break;
        }
    }
}
#endif
#endif/*F_DAS_SLOT_MANAGER_2*/

#if (F_DAS_MOPL_PLATFORM_1  == F_DAS_ON)
/**
 * process the output objects of the MOPL and FILA subsystem as provided by the particular mini DAPM.
 * The function fills the static DAPM slot information buffer.
 */
static void UpdateParkSlotInfo(void)
{
    u8 i;
    (void) memset(&st_dapm_fun_intern_data.psi[0], 0, sizeof(st_dapm_fun_intern_data.psi));
    for (i = 0; i < (sizeof(st_dapm_fun_intern_data.psi) / sizeof(st_dapm_fun_intern_data.psi[0])); i++)
    {
        st_dapm_fun_intern_data.psi[i].slot_id = CAPP_NO_SLOT_ID;
    }
    st_dapm_fun_intern_data.num_psi_found_left = A_DAS_NUM_SLOTS_SIDE;
    FillPsiSorted(CAPP_SPA_LEFT,
            &st_dapm_fun_intern_data.psi[0],
            &st_dapm_fun_intern_data.num_psi_found_left);
    st_dapm_fun_intern_data.num_psi_found_right = A_DAS_NUM_SLOTS_SIDE;
    FillPsiSorted(CAPP_SPA_RIGHT,
            &st_dapm_fun_intern_data.psi[A_DAS_NUM_SLOTS_SIDE],
            &st_dapm_fun_intern_data.num_psi_found_right);
#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
    st_dapm_fun_intern_data.num_psi_found_front = 1;
    FillPsiSorted(CAPP_SPA_FRONT,
            &st_dapm_fun_intern_data.psi[FILC_MAX_NUM_SLOTS - 1],
            &st_dapm_fun_intern_data.num_psi_found_front);
    st_dapm_fun_intern_data.num_psi_found_rear = 1;
    FillPsiSorted(CAPP_SPA_REAR,
            &st_dapm_fun_intern_data.psi[FILC_MAX_NUM_SLOTS - 1],
            &st_dapm_fun_intern_data.num_psi_found_rear);
#  endif
}
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * resets all data modified by the parking maneuver operation.
 */
static void ResetManeuverData(void)
{
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.frozen_ms = CAPP_MS_UNKNOWN;
    st_dapm_fun_intern_data.man_op_data.frozen_slot_id = CAPP_NO_SLOT_ID;
    st_dapm_fun_intern_data.man_op_data.forced_goal_alignment = FILC_FORCE_GOAL_ALIGN_X_NONE;
    st_dapm_fun_intern_data.is_adjust_enabled = FALSE;
#  endif
#  if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.allow_safety_red_exp = FALSE;
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set = FALSE;
#  endif
#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.extern_slam_me_active = FALSE;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    st_dapm_fun_intern_data.frozen_trajectory_id = A_DAS_NUM_TRAINED_TRAJ;
#  endif
    st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED_RES_UNKNOWN;
#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    GMPM_Init();
#  endif
    st_dapm_fun_intern_data.external_finish_req = FALSE;
#if (F_DAS_COLL_CHECK_MOV_OBJ_1 == F_DAS_ON)
    st_dapm_fun_intern_data.dtc_dynamic_mm = SI32_MAX;
    st_dapm_fun_intern_data.dyn_obj_speed_x_mms = 0;
#endif
#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
    st_dapm_fun_intern_data.angle_corr_instance.driving_dir = CAPP_DD_UNKNOWN;
    st_dapm_fun_intern_data.angle_corr_instance.wheel_angle_u16f = 0;
    st_dapm_fun_intern_data.angle_corr_instance.correction_angle_u16 = 0;
    st_dapm_fun_intern_data.angle_corr_instance.validity = FALSE;
#endif
    st_dapm_fun_intern_data.man_op_data.external_resume_req = FALSE;

    st_dapm_fun_intern_data.man_op_data.interrupted = FALSE;
    st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm = 0;
    st_dapm_fun_intern_data.man_op_data.is_transition_requested = FALSE;

#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 0;
#endif
}

/**
 * executes the default maneuver operator.
 * \param[in] fun_input the input to the map/func block.
 */
static void ExecuteDefaultOperator(const struct DAPM_fun_input_S *fun_input)
{
    bool_T standstill_flag;
    bool_T is_veh_lot_ctrl=FALSE;
#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
    u8 time_since_standstill_2 = 0;
    bool_T timeout_flag = FALSE;
#endif
/*
#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)    
    OverwriteOperationStateExtManeuver();   
#endif
*/

#   if ((F_DAS_EXT_MANEUVER_1== F_DAS_ON) \
         && (F_DPL_DAS_FUN == F_DAS_ON) \
         && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON))
    if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_EXT)
    {
        XDAPM_GetExtManCtrlData(&st_dapm_fun_intern_data.vct_in);
    }
#   endif /*(F_DAS_EXT_MANEUVER_1== F_DAS_ON)
             && (F_DPL_DAS_FUN == F_DAS_ON)
             && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)*/

    switch (st_dapm_fun_intern_data.man_op_data.operation_state)
    {
    case CAPP_OS_FINISHING: /* fall through */
    case CAPP_OS_ABORTING:
#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON) || (F_DAS_WAYPOINT_PROFILER_1 == F_DAS_ON)
        if (st_dapm_fun_intern_data.man_op_data.longitudinal_ctrl_mode == VCTC_LOT_CM_FULL_AUTOMATIC)
        {
            is_veh_lot_ctrl = TRUE;
        }
#endif
        standstill_flag = (bool_T)((is_veh_lot_ctrl == FALSE) ||
                                   (fun_input->veh_in->is_lot_ctrl_active == FALSE));
        if (standstill_flag == FALSE)
        {
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            if (fun_input->odoc_output->fast_standstill != FALSE)
            {
                standstill_flag = TRUE;
            }
#endif
        }
#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
        if ( standstill_flag == TRUE)
        {
            if (standstill_prev == FALSE)
            {
                /* Timestamp for first standstill flag*/
                time_since_standstill_1 = st_dapm_fun_intern_data.dapm_fun_update_counter;
            }
            
            time_since_standstill_2 = st_dapm_fun_intern_data.dapm_fun_update_counter;

            if ((time_since_standstill_1 != 0) && (time_since_standstill_2 != 0))
            {
                /* Check if time since standstill is more than 2 seconds */
                if ((u8)(time_since_standstill_2 - time_since_standstill_1) > (MAX_STANDSTILL_TIME_CYCLES))
                {
                    timeout_flag = TRUE;
                }
                else
                {
                    timeout_flag = FALSE;
                }
            }
        }
        /*Keep value of standstill state to determine first time flag raised*/
        standstill_prev = standstill_flag;
#endif
        /* - The condition (0 < st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm) is put to skip checking the
         *    standstill flag in case the configuration is_pmo_finish_at_standstill is set to FALSE.
         * - The condition isn't encapsulated to allow any operator to finish without standstill by setting DTS to a value > 0
         *    in case they want to finish without standstill checking. */
        if ((FALSE != standstill_flag)
#if (F_DAS_TORQUE_CONTROLLER_2 == F_DAS_ON)
             && ((fun_input->vct_in->is_torque_request_idl == TRUE) || (timeout_flag == TRUE))
#endif
            || (0 < st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm))
        {
            /* leaving state finishing/aborting */
            if ((st_dapm_fun_intern_data.man_op_data.operation_state_old == CAPP_OS_ABORTING) ||
                (st_dapm_fun_intern_data.man_op_data.operation_state_old == CAPP_OS_FINISHING))
            {
                st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_WAIT_DEACTIVATION;
            }
        }
        break;
    case CAPP_OS_WAIT_DEACTIVATION:
        if ((fun_input->veh_in->is_lat_ctrl_active == FALSE) &&
            (fun_input->veh_in->is_lot_ctrl_active == FALSE))
        {
            /* reset slots when finishing */
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
            if ((st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE) &&
                ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING)
                 || (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXT)))
            {
                /* only in case of normal finish, don't delete slots on external aborts */
                st_dapm_fun_intern_data.man_op_data.requests.reset_slots = TRUE;
            }
#  endif
            st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_FREEDRIVE;
            
#if(F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON || F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
            if(st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_ACTIVE_MANEUVER)
            {
                st_dapm_fun_intern_data.man_op_data.prev_pathId = 0U;
                st_dapm_fun_intern_data.man_op_data.prev_hmi_waypoints_mode = HMIC_HMI_WAYPOINTS_NONE;
                st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode = HMIC_HMI_WAYPOINTS_NONE;
                st_dapm_fun_intern_data.man_op_data.pathId = 0U;
                (void)memset(&(st_dapm_fun_intern_data.man_op_data.trajectory_in), 0, sizeof(st_dapm_fun_intern_data.man_op_data.trajectory_in));
            }
#  endif

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
#  endif
            ResetManeuverData();
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
            /* target wheel angle needs to be set to 0 */
            DAPM_SetTargetWaU16f(0);
#  endif

            if(TRUE
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
               && (CAPP_OS_FREE_DRIVE == st_dapm_fun_intern_data.mopl_current_operation_state)
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
               && (CAPP_OS_FREE_DRIVE == st_dapm_fun_intern_data.cola_current_operation_state)
#  endif
#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
               && (CAPP_OS_FREE_DRIVE == st_dapm_fun_intern_data.tang_current_operation_state)
#  endif
#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
               && (CAPP_OS_FREE_DRIVE == st_dapm_fun_intern_data.dapm_thi_obj.current_operation_state)
#  endif
            )
            {
                st_dapm_fun_intern_data.man_op_data.operation_state = CAPP_OS_FREE_DRIVE;
                st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_NONE;
                st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_NONE;
            }
        }
        break;
    case CAPP_OS_FREE_DRIVE:
    
        XDAPM_FUN_ERRT(st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_NONE, ERRT_HIGH);
        XDAPM_FUN_ERRT(st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE, ERRT_HIGH);

        if (st_dapm_fun_intern_data.man_op_data.active_maneuver != DAPM_AM_NONE && 
        st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE)
        {
            #  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
            VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
            #  endif
        }

        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_FREEDRIVE;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_NONE;

#  if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.ctrl_mode =
                st_dapm_fun_intern_data.man_op_data.lot_ctrl_mode_freedrive;
#  else
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.ctrl_mode = VCTC_LOT_CM_NONE;
#  endif
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.used_direction_for_calculation =
                        fun_input->odoc_output->warn_dir;
        st_dapm_fun_intern_data.vct_in.lat_ctrl_data.vehicle_position.timestamp_2us =
                        fun_input->odoc_output->veh_pos_si32.timestamp_2us;
#  endif

#  if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm =
                COLC_EbmGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.relative_speed_eb_mm_s =
                COLC_EbmGetRelSpeedMms(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.is_dtc_flank_collision =
                COLC_EbmGetIsFlankCollsion(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.is_dtc_vru_collision =
                COLC_EbmGetIsVruCollision(st_dapm_fun_intern_data.cola_ptr->p_ebm_data);

#  else
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm = SI16_MAX;
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.is_dtc_flank_collision = TRUE;
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.is_dtc_vru_collision = FALSE;

#  endif
#  if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm =
            COLC_CbrGetDistToCollisionMm(st_dapm_fun_intern_data.cola_ptr->p_cbr_data);


#  else
        st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm = SI16_MAX;
#  endif
#  if (F_DAS_COLL_CHECK_MOV_OBJ_1 == F_DAS_ON)
        if(st_dapm_fun_intern_data.dtc_dynamic_mm < (si32)st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm)
        {
            st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm =
                    (si16)st_dapm_fun_intern_data.dtc_dynamic_mm;
            st_dapm_fun_intern_data.vct_in.lot_ctrl_data.relative_speed_eb_mm_s =
                    st_dapm_fun_intern_data.dyn_obj_speed_x_mms;
        }
#  endif

        break;

    default:
        /* nothing */
        break;
    }
    st_dapm_fun_intern_data.man_op_data.operation_state_old = st_dapm_fun_intern_data.man_op_data.operation_state;
    st_dapm_fun_intern_data.man_op_data.operation_state_neg = ~((u32)st_dapm_fun_intern_data.man_op_data.operation_state);
}

/**
 * determines the DAS activation request wish.
 */
static void UpdateCtrlSystemRequests(const struct DAPM_fun_input_S *fun_input)
{
    enum VCTC_lot_ctrl_mode_E lot_ctrl_mode;
    enum VCTC_lat_ctrl_mode_E lat_ctrl_mode;

#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXT)
    {
        struct VCTC_lat_lot_ctrl_input_S tmp_vct_in;
        XDAPM_GetExtManCtrlData(&tmp_vct_in);

        lot_ctrl_mode = tmp_vct_in.lot_ctrl_data.ctrl_mode;
        lat_ctrl_mode = tmp_vct_in.lat_ctrl_data.ctrl_mode;
    }
    else
#endif
    {
        lot_ctrl_mode = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.ctrl_mode;
        lat_ctrl_mode = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.ctrl_mode;
    }

    if (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_WAIT_ACTIVATION)
    {
        if (lat_ctrl_mode != VCTC_LAT_CM_NONE)
        {
            st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active = TRUE;
            st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl = fun_input->veh_in->is_rear_axle_ctrl_available;
        }
        else
        {
            st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active = FALSE;
            st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl = FALSE;
        }

        if (lot_ctrl_mode != VCTC_LOT_CM_NONE)
        {
            st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active = TRUE;
        }
        else
        {
            st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active = FALSE;
        }

    }
    else if (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_WAIT_DEACTIVATION)
    {
        st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active = FALSE;
        st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active = FALSE;
        st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl = FALSE;
    }
    else if(st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_INTERRUPTED)
    {
        if (lat_ctrl_mode == VCTC_LAT_CM_NONE)
        {
            st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active = FALSE;
            st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl = FALSE;
        }
    }
    else
    {
        /* do nothing */
    }
}
/**
 * determines the common operator aborts and sets the operation abort reason accordingly.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 */
static void CheckCommonAbort(const struct DAPM_fun_input_S *fun_input)
{
    enum VCTC_abort_criterion_E vctl_abort = fun_input->vct_in->abort_criterion;
    u32 driven_dist_during_activation = 0;

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_ACTIVATION)
    {
        /* store currently driven distance */
        st_dapm_fun_intern_data.man_op_data.driven_dist_check_act =
                fun_input->odoc_output->veh_pos_si32.s_mm;
    }
    else
    {
        if (st_dapm_fun_intern_data.man_op_data.driven_dist_check_act <=
                fun_input->odoc_output->veh_pos_si32.s_mm)
        {
            driven_dist_during_activation = fun_input->odoc_output->veh_pos_si32.s_mm -
                    st_dapm_fun_intern_data.man_op_data.driven_dist_check_act;
        }
        else
        {
            /* wrap around of s_mm in vehicle pos */
            driven_dist_during_activation = (U16_MAX - st_dapm_fun_intern_data.man_op_data.driven_dist_check_act)
                + fun_input->odoc_output->veh_pos_si32.s_mm;
            XDAPM_FUN_ERRT(FALSE, ERRT_INFO);
        }
    }
#endif
#if (F_DAS_MAP_STA_ENABLE_CLUSTERS_1 == F_DAS_ON)
    if(OBJC_HasMapBeenCleared() != FALSE)
    {
        /* in case of PCLU error due to corrupted linked list, abort any active maneuver */
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_ABORT_INVALID_PATH;
    }
#endif
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON )
    if ( DAPM_STATE_ERROR == DAPM_ObjGetStateData()->state_obj.state)
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_ABORT_INVALID_PATH;
    }
#endif /*F_DAS_MAP_PLATFORM_1*/
    if (st_dapm_fun_intern_data.man_op_data.requests.abort_maneuver != FALSE)
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXTERNAL;
        st_dapm_fun_intern_data.man_op_data.requests.abort_maneuver = FALSE;
    }
#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    else if (fun_input->odoc_output->is_reliable == FALSE)
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_ODOM_ERROR;
    }
#endif
    else if ((st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active == FALSE)
        && (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_FREE_DRIVE)
        && (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_ACTIVATION)
        && (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION)
        && (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_INTERRUPTED))
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_ASYNC_CTRL_SYSTEM;
    }
    else if ((MTLI_AbsSatSi16(st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm) >
              (st_dapm_fun_intern_data.man_op_data.max_way_behind_hint_dm * 100)) &&
             (st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm <= 0))
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MAX_WAY_BEHIND_HINT;
    }
    else if ((driven_dist_during_activation > st_dapm_fun_intern_data.man_op_data.max_dr_dist_at_act_mm) 
    && (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_P4UHOME)
    && ( st_dapm_fun_intern_data.man_op_data.active_maneuver != DAPM_AM_EXT)
    && ( st_dapm_fun_intern_data.man_op_data.active_maneuver != DAPM_AM_PARK_IN))
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MOVEMENT_AT_ACTIVATION;
    }
    /* check VCTL aborts */
    else if ((vctl_abort != VCTC_ABORT_CRIT_NONE) && (FALSE == st_dapm_fun_intern_data.man_op_data.interrupted))
    {
        switch(vctl_abort)
        {
        case VCTC_ABORT_CRIT_TORQUE:
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_HIGH_TORQUE;
            break;
        case VCTC_ABORT_CRIT_CONTROL_LAG:
#if ((F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
            if((st_dapm_fun_intern_data.man_op_data.frozen_ms != CAPP_MS_PAB) || (DAPM_GetStepNumber()>2U))
#endif /* ((F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)) */
            {
                st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_LAT_CONTROL_LAG;
            }
            break;
        case VCTC_ABORT_INVALID_PATH:
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_ABORT_INVALID_PATH;
            break;
        case VCTC_ABORT_CRIT_STEERING_LACK:
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_STEERING_LACK;
            break;
        case VCTC_ABORT_CRIT_DIR_AGAINST_PATH:
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MAX_WAY_AG_GEAR_DIR;
            break;
        default:
            /* VCTL abort not handled; to be added */
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
            break;
        }
    }
#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    else if (((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW) ||
              (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME)) &&
              (st_dapm_fun_intern_data.vtrm_output.replay_abort_req != VTRC_RAR_NONE) &&
              (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE))
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MAX_DIST_WITHOUT_LOC;
    }
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME) &&
             (FALSE == VTRM_IsTrajectoryOccupied(st_dapm_fun_intern_data.frozen_trajectory_id)))
    {
        /* Abort ongoing P4UH replay if trajectory was deleted */
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_P4UH_DEL_REPLAY_TRAJ;
    }
#endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

    /* For Parking: Whenever the vehicle is outside of the goal shift area
     * AND a blockage / hight torque = true at the external interface
     * Or For other Maneuvers: Whenever blockage / hight torque = true at the external interface
     * Then maneuver shall be aborted
     * */
    else if(((st_dapm_fun_intern_data.man_op_data.enable_movement_blockage_abort != FALSE) &&
             (fun_input->veh_in->is_movement_blockage_detected != FALSE))
            && (
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
                ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) &&
                 (DAPM_InGoalShiftArea() == FALSE))  ||
#endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */
             ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE) &&
                 (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PARKING))))
    {
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MOVEMENT_BLOCKAGE;
    }
    else if (
            (DAPM_AM_PARK_IN == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_PARK_OUT == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_UNDO_PARKING == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_EXPLORATION_MODE == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_PATH_FOLLOW == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_P4UHOME == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_UNDO_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
            (DAPM_AM_ADVANCED_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_maneuver)||
            (DAPM_AM_TRAILER_HITCHING == st_dapm_fun_intern_data.man_op_data.active_maneuver)
    )
    {
        if (FALSE != IsTrailerAttached())
        {
            /**
             * Aborts ongoing maneuvers when the system detects an attached trailer mid maneuver
             * in case of the following maneuvers:
             * ParkIn
             * ParkOut
             * UndoParking
             * Exploration Mode
             * Undo Exploration Mode
             * Path Follow on external Path
             * Backdrive Assist
             * Advanced Exploration
             * Park4UHome
             */
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TRAILER_ATTACHED;
        }
    }

    else
    {
        if (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_FREE_DRIVE)
        {
            st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_NONE;
        }
    }
}

/**
 * combines the internal activation wish request by DAS and the activation states of the
 * external control systems (brake and steering) to a control active flag.
 *
 * \param[in] fun_input the input to the map/func block.
 */
static void UpdateCtrlSystemActive(const struct DAPM_fun_input_S *fun_input)
{
    u8 req_bit_mask = 0;
    u8 is_active_bit_mask = 0;
    st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active = FALSE;

    if(st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active != FALSE)
    {
        req_bit_mask |= 1<<0;
    }
    if(st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active != FALSE)
    {
        req_bit_mask |= 1<<1;
    }
    if(st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl != FALSE)
    {
        req_bit_mask |= 1<<2;
    }

    if(fun_input->veh_in->is_lat_ctrl_active != FALSE)
    {
        is_active_bit_mask |= 1<<0;
    }
    if(fun_input->veh_in->is_lot_ctrl_active != FALSE)
    {
        is_active_bit_mask |= 1<<1;
    }
    if(fun_input->veh_in->is_rear_axle_ctrl_active != FALSE)
    {
        is_active_bit_mask |= 1<<2;
    }

    if((req_bit_mask == is_active_bit_mask) && (req_bit_mask != 0))
    {
        st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active = TRUE;
    }
}
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * determines the maneuver operation state for parking operator.
 *
 * \param[in] fun_input the input to the map/func block.
 */
static void AssignAbortReasonParking(void)
{
    switch(MOPC_GetAbortReason(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data))
    {
    case MOPC_ABORT_PONR_NOT_REACHED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_PONR_NOT_REACHED;
        break;
    case MOPC_ABORT_MAX_NUM_STEPS_REACHED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_MAX_STEPS_REACHED;
        break;
    case MOPC_ABORT_MOAF_MAX_ANG_REACHED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_OA_MAX_ANG_REACH;
        break;
    case MOPC_ABORT_NO_POS_OK_FOUND:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_NO_POS_OK_FOUND;
        break;
    case MOPC_ABORT_PATH_BLOCKED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_PATH_BLOCKED;
        break;
    case MOPC_ABORT_OUT_PERP_LONG_INIT_S_SEG:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_OE_LONG_INIT_SEG;
        break;
    case MOPC_ABORT_OUT_PERP_CLOSE_OPP_SIDE:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_OE_CLOSE_OPP_SIDE;
        break;
    case MOPC_ABORT_OUT_PERP_TARGET_REACHED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_OE_TARGET_REACHED;
        break;
    case MOPC_ABORT_MAX_VELOCITY_REACHED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_MAX_VELOCITY;
        break;
    case MOPC_ABORT_STEER_TO_TARGET_FAILED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_STC_FAILED;
        break;
    case MOPC_ABORT_TARGET_ANG_BLOCKED:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_TARGET_ANG_BLOCKED;
        break;
    case MOPC_ABORT_MOAF_LONG_INIT_S_SEG:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PARK_OA_LONG_INIT_S_SEG;
        break;
    case MOPC_ABORT_MOVEMENT_BLOCKAGE:
        st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MOVEMENT_BLOCKAGE;
        break;
    case MOPC_ABORT_NONE:
    case MOPC_ABORT_EXTERNAL:
    default:
        /* shall not happen! if abort is requested MOPC_ABORT_NONE is not allowed; if an external abort is
         * triggered st_dapm_operation_abort_reason shall already be set */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }
}

/**
 * updates the state of the current active maneuver operation.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 * \requirements
 * \req{SwDD_DAPM, 495}
 * \req{SwDD_DAPM, 480}
 * \req{SwDD_DAPM, 396}
 * \req{SwDD_DAPM, 397}
 * \req{SwDD_DAPM, 398}
 * \req{SwDD_DAPM, 399}
 * \req{SwDD_DAPM, 400}
 * \req{SwDD_DAPM, 401}
 * \req{SwDD_DAPM, 402}
 * \req{SwDD_DAPM, 403}
 * \verification
 * \vsoft
 */
static void UpdateOperationStateParking(const struct DAPM_fun_input_S *fun_input)
{

    if ( ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
            (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING)) &&
        (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION))
    {
        if (((st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_FINISHING) ||
             (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ABORTING)) &&
            ((st_dapm_fun_intern_data.mopl_current_operation_state != CAPP_OS_FINISHING) &&
             (st_dapm_fun_intern_data.mopl_current_operation_state != CAPP_OS_ABORTING)))
        {
            /* there shall be no transition from abort/finish request to normal operation while operator has the
             * scope */
            /* Raise safety flag */
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }

        if (st_dapm_fun_intern_data.mopl_current_operation_state == CAPP_OS_WAIT_ACTIVATION)
        {
#  if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
            st_dapm_fun_intern_data.write_proposed_park_out_data = FALSE;
#  endif
        }
        else if (st_dapm_fun_intern_data.mopl_current_operation_state == CAPP_OS_FINISHING)
        {
#  if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
            if (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_FINISHING)
            {
                st_dapm_fun_intern_data.write_proposed_park_out_data = TRUE;
            }
#  endif
        }
        else if (st_dapm_fun_intern_data.mopl_current_operation_state == CAPP_OS_ABORTING)
        {
            if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE)
            {
                AssignAbortReasonParking();
            }
        }
        else
        {
            /*do nothing*/
        }

        if ((st_dapm_fun_intern_data.mopl_current_operation_state != CAPP_OS_FREE_DRIVE) &&
            (st_dapm_fun_intern_data.mopl_current_operation_state < CAPP_OS_MAX))
        {
            st_dapm_fun_intern_data.man_op_data.operation_state = st_dapm_fun_intern_data.mopl_current_operation_state;
        }
        else
        {
            /* state not allowed if MOPL is the active operator */
            /* raise safety flags */
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
    }
}
#endif

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
/**
 * determines the maneuver operation state for exploration operator.
 *
 * \param[in] fun_input the input to the map/func block.
 */
static void UpdateOperationStateCola(const struct DAPM_fun_input_S *fun_input)
{
    if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE) &&
        (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION))
    {
#   if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
#     if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
        if(st_dapm_fun_intern_data.cola_current_operation_state == CAPP_OS_WAIT_ACTIVATION)
        {
            st_dapm_fun_intern_data.expl_driven_dist_at_act_mm = fun_input->odoc_output->veh_pos_si32.s_mm;
        }
        else if((st_dapm_fun_intern_data.cola_current_operation_state == CAPP_OS_FINISHING) ||
                (st_dapm_fun_intern_data.cola_current_operation_state == CAPP_OS_ABORTING)  ||
                (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE)) 
        {
            st_dapm_fun_intern_data.expl_driven_dist_mm =
                    fun_input->odoc_output->veh_pos_si32.s_mm -
                    st_dapm_fun_intern_data.expl_driven_dist_at_act_mm;
        }
        else
        {
            /*do nothing*/
        }
#    endif
#  endif

        st_dapm_fun_intern_data.man_op_data.external_resume_req = FALSE;

        if(st_dapm_fun_intern_data.cola_current_operation_state == CAPP_OS_ABORTING)
        {
            if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE)
            {
                switch (st_dapm_fun_intern_data.cola_operation_abort_reason)
                {
                case COLC_OAR_CONTOUR_DEVIATION:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXP_CONTOUR_DEVIATION;
                    break;
                case COLC_OAR_PATH_BLOCKED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PATH_BLOCKED;
                    break;
                case COLC_OAR_STEER_TO_TARGET_FAILED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_STEER_TO_TARGET_FAILED;
                    break;
                case COLC_OAR_MAX_VELOCITY_REACHED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXP_MAX_VELOCITY;
                    break;
                case COLC_OAR_EXTERNAL:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXTERNAL;
                    break;
                case COLC_OAR_MAX_DIST_REACHED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MAX_DIST_REACHED;
                    break;
                default:
                    /* Exploration mode operator shall signal external abort */
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                    break;
                }
            }
        }

        if((st_dapm_fun_intern_data.cola_current_operation_state != CAPP_OS_FREE_DRIVE) &&
           (st_dapm_fun_intern_data.cola_current_operation_state < CAPP_OS_MAX))
        {
            st_dapm_fun_intern_data.man_op_data.operation_state = st_dapm_fun_intern_data.cola_current_operation_state;
        }
        else
        {
            /* state not allowed if COLA is the active operator */
            /* raise safety flags */
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
    }
}
#endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * determines the maneuver operation state for path follower.
 *
 * \param[in] fun_input the input to the map/func block.
 */
static void UpdateOperationStatePflw(void)
{
    if (((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW)||
         (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME) ||
         (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_EXPLORATION)) &&
        (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION))
    {
        const enum CAPP_operation_state_E pflw_operation_state = PFLM_GetOperationStatus();

        st_dapm_fun_intern_data.man_op_data.external_resume_req = FALSE;

        if(CAPP_OS_ABORTING == pflw_operation_state)
        {
            if (st_dapm_fun_intern_data.man_op_data.operation_abort_reason == DAPM_OAR_NONE)
            {
                switch (PFLM_GetAbortReason())
                {
                case PFLC_OAR_CONTOUR_DEVIATION:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXP_CONTOUR_DEVIATION;
                    break;
                case PFLC_OAR_PATH_BLOCKED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_PATH_BLOCKED;
                    break;
                case PFLC_OAR_STEER_TO_TARGET_FAILED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_STEER_TO_TARGET_FAILED;
                    break;
                case PFLC_OAR_MAX_VELOCITY_REACHED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXP_MAX_VELOCITY;
                    break;
                case PFLC_OAR_EXTERNAL:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_EXTERNAL;
                    break;
                case PFLC_OAR_MAX_DIST_REACHED:
                    st_dapm_fun_intern_data.man_op_data.operation_abort_reason = DAPM_OAR_MAX_DIST_REACHED;
                    break;
                default:
                    /* Exploration mode operator shall signal external abort */
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                    break;
                }
            }
        }

        if((pflw_operation_state != CAPP_OS_FREE_DRIVE) &&
           (pflw_operation_state < CAPP_OS_MAX))
        {
            st_dapm_fun_intern_data.man_op_data.operation_state = pflw_operation_state;
        }
        else
        {
            /* state not allowed if PFLW is the active operator */
            /* raise safety flags */
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        }
    }
}
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_ULS_1 == F_DAS_ON)
/**
 * sets the sensor reprogramming allowance. The allowance depends on
 * \li the DTC in driving and if configured opposite driving direction,
 * \li the distances within all configured sectors and
 * \li the parking control activation state.
 * \param[in] fun_input the input to the map/func block.
 * \requirements
 * \req{SwDD_DAPM, 436}
 * \verification
 * \vsoft
 */
static void SetSensorReprogAllowed(const struct DAPM_fun_input_S *fun_input)
{
#  if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    si16 dtc_drv_dir;
#  endif
    u16 cur_speed;
    bool_T temp_is_standstill;

    st_dapm_fun_intern_data.uls_in.is_sensor_reprog_allowd = FALSE;
#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    cur_speed = fun_input->odoc_output->veh_speed_100thkph;
    temp_is_standstill = fun_input->odoc_output->fast_standstill;
#  endif
#  if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    dtc_drv_dir = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm;
#  endif
if ((
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
        (st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active == FALSE)
#    if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
            && ((OBJC_GetUlsGetSensorGen()==ULFC_SENSOR_GEN_USV) ||
        (dtc_drv_dir > MIN_DTC_REPROG_ALLOWED_MM))
#    endif
            &&
#  endif
            ((temp_is_standstill != FALSE) ||
        (cur_speed > (MIN_SPEED_REPROG_ALLOWED_100TH_KPH)))
    ))
    {
        st_dapm_fun_intern_data.uls_in.is_sensor_reprog_allowd = TRUE;
    }
}
#endif
#if (F_DAS_KOOL_1 == F_DAS_ON)
static void FillKoolInput(struct OBJC_kol_input_S* objc_kool_input)
{
    bool_T can_kool_be_activated;

    st_dapm_fun_intern_data.uls_in.active_side = CAPP_SIDE_UNKNOWN;

    objc_kool_input->enable_kool_bm = st_dapm_fun_intern_data.enable_kool_bm;
    can_kool_be_activated = (MOPC_IsKoolCalculationRequired(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data) && (st_dapm_fun_intern_data.enable_kool_bm != 0));
    if (FALSE != can_kool_be_activated)
    {
        const u8 frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
        struct FILC_psl_goal_output_S frozen_goal;
        can_kool_be_activated = FILC_PslGetSlotById(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, frozen_slot_id,
                                                    &objc_kool_input->active_park_slot);

        can_kool_be_activated = can_kool_be_activated && FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
                                                                              &frozen_goal, frozen_slot_id, CAPP_MS_PAB);

        objc_kool_input->goal_pos = frozen_goal.goal_frame.frame;
    }

    if (FALSE != can_kool_be_activated)
    {
        objc_kool_input->run_kool_merge = TRUE;

        /* Check if KOOL based on ULS is enabled and if yes, notify ULS to reduce sensor thresholds */
        if(0U != ((objc_kool_input->enable_kool_bm & (OBJC_KOL_BM_REAL_CURBS | OBJC_KOL_BM_VIRTUAL_CURBS))))
        {
            uint_fast8_t ind;
            for (ind = 0; ind < FILC_MAX_NUM_SLOTS; ind++)
            {
                if (st_dapm_fun_intern_data.psi[ind].slot_id == st_dapm_fun_intern_data.man_op_data.frozen_slot_id)
                {
                    switch (st_dapm_fun_intern_data.psi[ind].allocation)
                    {
                    case CAPP_SPA_RIGHT:
                        st_dapm_fun_intern_data.uls_in.active_side = CAPP_SIDE_RIGHT;
                        break;
                    case CAPP_SPA_LEFT:
                        st_dapm_fun_intern_data.uls_in.active_side = CAPP_SIDE_LEFT;
                        break;
                    default:
                        st_dapm_fun_intern_data.uls_in.active_side = CAPP_SIDE_UNKNOWN;
                        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                        break;
                    }

                    break;
                }
            }
        }
    }
}
#endif

static void UpdateLsmsOutObjIn(const struct DAPM_fun_input_S* fun_input)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    st_dapm_fun_intern_data.lsms_out_obj_in.curr_active_maneuver = st_dapm_fun_intern_data.man_op_data.active_maneuver;
#endif

    /* For the static map */
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    /* Sector reset on the sides/rear */
    CheckAndResetSidesAndRear(&st_dapm_fun_intern_data.lsms_out_obj_in.deletion_areas, fun_input);
#  endif

#if (F_DAS_KOOL_1 == F_DAS_ON)
    /* For KOOL */
    FillKoolInput(&st_dapm_fun_intern_data.lsms_out_obj_in.kool_slot_input);
#endif

    /* Clearing the map while driving backward and not in active maneuver */
    st_dapm_fun_intern_data.lsms_out_obj_in.clear_map_beyond_dist =
                        GetClearMapBeyondDist(fun_input->odoc_output,
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
                                              fun_input->veh_in->is_lat_ctrl_active);
#  else
                                              FALSE);
#  endif

#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    /* Event marker for park me out */
    if((st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_POUT)
              && (st_dapm_fun_intern_data.man_op_data.slot_search_mode_old != DAPM_SSM_POUT))
    {
        st_dapm_fun_intern_data.lsms_out_obj_in.request_pmo_reset_event = TRUE;
    }
    else
    {
        st_dapm_fun_intern_data.lsms_out_obj_in.request_pmo_reset_event = FALSE;
    }
    st_dapm_fun_intern_data.man_op_data.slot_search_mode_old = st_dapm_fun_intern_data.man_op_data.slot_search_mode;
#  endif
# if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    /* The hack for NFORM to detect a not so high carton box on the ground */
    st_dapm_fun_intern_data.lsms_out_obj_in.non_uls_low_obj_fs_distance_cm = st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm;
# endif
#endif

#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    /* output from VTRM to dapm_obj */
    st_dapm_fun_intern_data.lsms_out_obj_in.p_vloc_traj_inp = &st_dapm_fun_intern_data.vtrm_output.vloc_traj_inp;
    st_dapm_fun_intern_data.lsms_out_obj_in.p_vloc_meas_inp = &st_dapm_fun_intern_data.vtrm_output.vloc_meas_inp;
#  endif

#  if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
    st_dapm_fun_intern_data.lsms_out_obj_in.p_loha_ctrl_inp = NULL;
#  endif /* (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON) */

}

static void UpdatePost(const struct DAPM_fun_input_S *fun_input)
{
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    UpdateOperationStateCola(fun_input);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    UpdateOperationStatePflw();
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    UpdateOperationStateParking(fun_input);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    UpdateOperationStateTrailerAssist();
#endif
#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
    UpdateOperationStateExtOperator();
#endif
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    UpdateOperationStateTrailerHitching(fun_input);
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    ExecuteDefaultOperator(fun_input);
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
    SetSensorReprogAllowed(fun_input);
#endif
#if (F_DAS_MOPL_PLATFORM_1  == F_DAS_ON)
    UpdateParkSlotInfo();
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    UpdateCtrlSystemRequests(fun_input);
    st_dapm_fun_intern_data.man_op_data.active_maneuver_old = st_dapm_fun_intern_data.man_op_data.active_maneuver;
//#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
//#  endif
#endif

}

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * returns the information if a given slot id, a given maneuver strategy along with a
 */
static enum DAPM_activation_status_E GetSlotAcceptedStatus(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
                                                            bool_T allow_drive_to_pos_ok)
{
    enum MOPC_no_posok_reason_E npr;
    enum DAPM_activation_status_E ret_val;
    enum MOPC_pos_ok_E temp_pos_ok_typ;
    si16 dist_to_pok = 0;

    ret_val = DAPM_AS_REQ_REJECTED;

    dist_to_pok = MOPC_GetDistanceToPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, strategy, slot_id);
    if ((MOPC_IsPosOk(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_posok_data, slot_id, strategy, &npr,
            &temp_pos_ok_typ) != FALSE) || (allow_drive_to_pos_ok && (dist_to_pok != SI16_MIN)))
    {
        ret_val = DAPM_AS_REQ_ACCEPTED;
    }
    else
    {
        /* freeze is not accepted; ret_val already set */
        /* ret_val = DAPM_AS_ACTIVATION_NOT_ACCEPTED; */
    }


    return ret_val;
}

static enum DAPM_activation_status_E CheckActivateParking(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
                                                            bool_T allow_drive_to_pos_ok)
{
    enum DAPM_activation_status_E ret_val;

    ret_val = GetSlotAcceptedStatus(slot_id, strategy, allow_drive_to_pos_ok);

    if (ret_val == DAPM_AS_REQ_ACCEPTED)
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_PARKING;
        if((st_dapm_fun_intern_data.man_op_data.frozen_slot_id != slot_id) ||
            (st_dapm_fun_intern_data.man_op_data.frozen_ms != strategy))
        {
            st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        }
        st_dapm_fun_intern_data.man_op_data.frozen_slot_id = slot_id;
        st_dapm_fun_intern_data.man_op_data.frozen_ms = strategy;
    }

    return ret_val;
}
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
static void GenerateDapmZpyFunData(void)
{
    struct DAPM_zpy_maneuver_data_S dapm_zpyManData;
    struct DAPM_health_status_S dapm_zpyHealthStatus;
    struct DAPM_veh_input_S dapm_zpyVehInput;

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    struct RUTM_result_S temp_runtime;
    struct RUTM_result_S temp_calltime;
#  endif

#  if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
       (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
       (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    struct COLC_ths_warn_element_S crit_point;
#  endif

    (void) memset(&dapm_zpyManData, 0, sizeof(dapm_zpyManData));
    (void) memset(&dapm_zpyHealthStatus, 0, sizeof(dapm_zpyHealthStatus));
    (void) memset(&dapm_zpyVehInput, 0, sizeof(dapm_zpyVehInput));

    dapm_zpyHealthStatus.max_num_states = DAPM_ZPY_MAX_NUM_subsystems;
    dapm_zpyHealthStatus.num_states = DAPM_ZPY_MAX_NUM_subsystems;

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_OBJM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_OBJD].runtime = temp_runtime.current;
    RUTM_GetRuntime(&temp_runtime, XRUTM_FILM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_FILA].runtime = temp_runtime.current;
    RUTM_GetRuntime(&temp_runtime, XRUTM_COLM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_COLA].runtime = temp_runtime.current;
    RUTM_GetRuntime(&temp_runtime, XRUTM_MOPM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_MOPL].runtime = temp_runtime.current;
    RUTM_GetRuntime(&temp_runtime, XRUTM_VDIM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_VDIL].runtime = temp_runtime.current;
#   if (F_DAS_SECTOR_1 == F_DAS_ON)
     /** runtime of SECT */
     RUTM_GetRuntime(&temp_runtime, XRUTM_SECT_RUNTIME);
     dapm_zpyHealthStatus.states[DAPM_ZPY_SS_SECT].runtime = temp_runtime.current;
     /** runtime of static map in SECT */
     RUTM_GetRuntime(&temp_runtime, XRUTM_SECT_STATICMAP_RUNTIME);
     dapm_zpyHealthStatus.states[DAPM_ZPY_SS_SECT_STATIC].runtime = temp_runtime.current;
#   endif
    /** runtime of TCDW */
#   if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
     RUTM_GetRuntime(&temp_runtime, XRUTM_TCDW_RUNTIME);
     dapm_zpyHealthStatus.states[DAPM_ZPY_SS_TCDW].runtime = temp_runtime.current;
#   endif
    RUTM_GetRuntime(&temp_runtime, XRUTM_ODOM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_ODOM].runtime = temp_runtime.current;
    RUTM_GetRuntime(&temp_runtime, XRUTM_DAPM_FUN_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_FUN].runtime = temp_runtime.current;
    RUTM_GetCalltime(&temp_calltime, XRUTM_DAPM_FUN_RUNTIME);
    dapm_zpyHealthStatus.fun_calltime = temp_calltime.current;

    dapm_zpyHealthStatus.fun_odom_timestamp_2us = st_dapm_fun_intern_data.odoc_output.veh_pos_si32.timestamp_2us;
    dapm_zpyHealthStatus.fun_exec_start_timestamp_2us = st_dapm_fun_intern_data.fun_update_timestamp_2us;

#    if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
      dapm_zpyHealthStatus.vct_out_fun_in_data_counter = st_dapm_fun_intern_data.cyc_count_vct_out_fun_in_old + 1;
      dapm_zpyHealthStatus.fun_out_vct_in_data_counter = st_dapm_fun_intern_data.vct_in.cycle_counter;
      dapm_zpyHealthStatus.uls_meas_timestamp_2us = st_dapm_fun_intern_data.vct_in.uls_meas_timestamp_2us;
#    endif
#   if (F_DAS_ULS_1 == F_DAS_ON)
      dapm_zpyHealthStatus.fun_out_uls_in_data_counter = st_dapm_fun_intern_data.uls_in.cycle_counter;
#   endif
#    if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_GMPM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_GMPS].runtime = temp_runtime.current;
#    endif
#    if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_VTRM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_VTRM].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_HMIH_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_HMIH].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_PFLM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_PFLW].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_LFSH_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_LFSH].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_TANM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_TANG].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_THIM_RUNTIME);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_THIA].runtime = temp_runtime.current;
#    endif

#    if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_ZPY1].runtime = st_dapm_fun_intern_data.zpy1_runtime;
#    endif
#    if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_ZPY2].runtime = st_dapm_fun_intern_data.zpy2_runtime;
#    endif
#  endif

#  if  (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_OBJD].subsysteme_state = (*DAPM_ObjGetStateData()).state_obj;
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    struct DAPM_state_data_S cola_state_obj;
    (void) memset(&cola_state_obj, 0, sizeof(cola_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    cola_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&cola_state_obj, COLM_GetState(), COLM_GetError(), FALSE);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_COLA].subsysteme_state = cola_state_obj;
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct DAPM_state_data_S mopm_state_obj;
    (void) memset(&mopm_state_obj, 0, sizeof(mopm_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    mopm_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&mopm_state_obj, MOPM_GetState(), MOPM_GetError(), FALSE);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_MOPL].subsysteme_state = mopm_state_obj;
#  endif

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S pflw_state_obj;
        (void) memset(&pflw_state_obj, 0, sizeof(pflw_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        pflw_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&pflw_state_obj, PFLM_GetState(), PFLM_GetError(), FALSE);
        dapm_zpyHealthStatus.states[DAPM_ZPY_SS_PFLW].subsysteme_state = pflw_state_obj;
    }
#  endif

#  if (F_DAS_ASYNCHRON_ULS_FUN_1 == F_DAS_ON)
    dapm_zpyHealthStatus.lsms_deployment |= 1<<1;
#  endif


#  if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S hmim_state_obj;
        (void) memset(&hmim_state_obj, 0, sizeof(hmim_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        hmim_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&hmim_state_obj, HMIM_GetState(), HMIM_GetError(), FALSE);
        dapm_zpyHealthStatus.states[DAPM_ZPY_SS_HMIH].subsysteme_state = hmim_state_obj;
    }
#  endif

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S gmpm_state_obj;
        (void) memset(&gmpm_state_obj, 0, sizeof(gmpm_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        gmpm_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&gmpm_state_obj, GMPM_GetState(), GMPM_GetError(), FALSE);
        dapm_zpyHealthStatus.states[DAPM_ZPY_SS_GMPS].subsysteme_state = gmpm_state_obj;
    }
#  endif
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S vtrm_state_obj;
        (void) memset(&vtrm_state_obj, 0, sizeof(vtrm_state_obj));

        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        vtrm_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&vtrm_state_obj, VTRM_GetState(), VTRM_GetError(), FALSE);
        dapm_zpyHealthStatus.states[DAPM_ZPY_SS_VTRM].subsysteme_state = vtrm_state_obj;
    }
#  endif
#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S thia_state_obj;
        (void) memset(&thia_state_obj, 0, sizeof(thia_state_obj));
        /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
        thia_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&thia_state_obj, THIM_GetState(), THIM_GetError(), FALSE);
        dapm_zpyHealthStatus.states[DAPM_ZPY_SS_THIA].subsysteme_state =  thia_state_obj;
    }
#  endif
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    {
        struct DAPM_state_data_S vdim_state_obj;
        (void) memset(&vdim_state_obj, 0, sizeof(vdim_state_obj));
        vdim_state_obj.state = DAPM_STATE_UPDATING;
        DAPM_SvcSwitchStatePost(&vdim_state_obj, VDIM_GetState(), VDIM_GetError(), FALSE);              
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_VDIL].subsysteme_state = vdim_state_obj;
    }
#  endif
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_FUN].subsysteme_state = st_dapm_fun_intern_data.state_obj;
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    dapm_zpyManData.slot_search_mode = st_dapm_fun_intern_data.man_op_data.slot_search_mode;
    dapm_zpyManData.operation_state = st_dapm_fun_intern_data.man_op_data.operation_state;
    dapm_zpyManData.active_operator = st_dapm_fun_intern_data.man_op_data.active_operator;
    dapm_zpyManData.pause_reason = DAPM_GetPauseReason();
    dapm_zpyManData.active_maneuver = st_dapm_fun_intern_data.man_op_data.active_maneuver;
    dapm_zpyManData.operation_abort_reason = st_dapm_fun_intern_data.man_op_data.operation_abort_reason;
    (void)memcpy(dapm_zpyManData.activation_bitmask, st_dapm_fun_intern_data.act_bitmask, sizeof(dapm_zpyManData.activation_bitmask));
    dapm_zpyManData.activation_status = st_dapm_fun_intern_data.man_act_status;
#    if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    dapm_zpyManData.frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
    dapm_zpyManData.frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
#    endif
    dapm_zpyManData.req_lat_ctrl_active = st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active;
    dapm_zpyManData.req_lot_ctrl_active = st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active;
    dapm_zpyManData.is_ctrl_sys_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
    dapm_zpyManData.req_rear_axle_ctrl = st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl;
    dapm_zpyVehInput.is_rear_axle_ctrl_active = st_dapm_fun_intern_data.zpy_veh_input_buffer.is_rear_axle_ctrl_active;
    dapm_zpyVehInput.is_rear_axle_ctrl_available = st_dapm_fun_intern_data.zpy_veh_input_buffer.is_rear_axle_ctrl_available;
    dapm_zpyVehInput.is_trailer_coupling_installed = st_dapm_fun_intern_data.zpy_veh_input_buffer.is_trailer_coupling_installed;
    dapm_zpyVehInput.is_movement_blockage_detected = st_dapm_fun_intern_data.zpy_veh_input_buffer.is_movement_blockage_detected;
    dapm_zpyVehInput.are_mirrors_folded = st_dapm_fun_intern_data.zpy_veh_input_buffer.are_mirrors_folded;
    dapm_zpyVehInput.gas_pedal_inp= st_dapm_fun_intern_data.zpy_veh_input_buffer.gas_pedal_inp;
    dapm_zpyVehInput.is_lat_ctrl_active= st_dapm_fun_intern_data.zpy_veh_input_buffer.is_lat_ctrl_active;
    dapm_zpyVehInput.is_lot_ctrl_active= st_dapm_fun_intern_data.zpy_veh_input_buffer.is_lot_ctrl_active;
    dapm_zpyVehInput.is_left_door_opened= st_dapm_fun_intern_data.zpy_veh_input_buffer.is_left_door_opened;
    dapm_zpyVehInput.is_right_door_opened= st_dapm_fun_intern_data.zpy_veh_input_buffer.is_right_door_opened;

#  if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
   (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
   (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    DAPM_GetCriticalPointDistToColl(&crit_point);
    dapm_zpyManData.critical_point_dtc.x = MTLI_LimSi16(crit_point.pos_mm.x/10,-1000,1000);
    dapm_zpyManData.critical_point_dtc.y = MTLI_LimSi16(crit_point.pos_mm.y/10,-1000,1000);
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    dapm_zpyManData.cloud_slot_counter = st_dapm_fun_intern_data.cloud_slot_counter;
    dapm_zpyManData.cloud_slot_id = st_dapm_fun_intern_data.cloud_slot_id;
    dapm_zpyManData.cloud_slot_result = st_dapm_fun_intern_data.cloud_slot_result;
#endif
    if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
        (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING))
    {
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
        DAPM_MopFillContourZipyData((struct MOPC_zpy_contour_S *)&dapm_zpyManData.contour_data);
#  endif
    }
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator== DAPM_AO_PATH_FOLLOW) ||
             (st_dapm_fun_intern_data.man_op_data.active_operator== DAPM_AO_P4UHOME) ||
             (st_dapm_fun_intern_data.man_op_data.active_operator== DAPM_AO_UNDO_EXPLORATION))
    {
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            struct PFLC_zpy_contour_S temp_contour;
            (void)PFLM_GetZpyContour(&temp_contour);
            for (u8 ind = 0; ind < 10; ind++)
            {
                dapm_zpyManData.contour_data.real_contour_zpy[ind] = temp_contour.real_contour[ind];
                dapm_zpyManData.contour_data.safe_contour_zpy[ind] = temp_contour.safe_contour[ind];
            }
#  endif
    }
    else
    {
#  if  (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
        struct COLC_zpy_contour_S temp_contour;
        DAPM_ColFillContourZipyData(&temp_contour);
        for (u8 ind = 0; ind < 10; ind++)
        {
            dapm_zpyManData.contour_data.real_contour_zpy[ind] = temp_contour.real_contour[ind];
            dapm_zpyManData.contour_data.safe_contour_zpy[ind] = temp_contour.safe_contour[ind];
        }
#  endif

    }

#  endif

#  if (F_DAS_ERRT_1 == F_DAS_ON)
    DAPM_SvcFillZpyErrtData(&dapm_zpyHealthStatus.errt_data, &st_dapm_fun_intern_data.errt_data.errt_instance_zpy);
#  endif
#  if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
    dapm_zpyVehInput.gps_data = st_dapm_fun_intern_data.zpy_veh_input_buffer.gps_data;
#  endif

#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    /* Filling in NVM SET Status */
    dapm_zpyManData.nvm_set_trailer = st_dapm_fun_intern_data.nvm_set_trailer;

    /* Filling in TANG state and error code in DAPM zippy data*/
    struct DAPM_state_data_S tang_state_obj;
    (void) memset(&tang_state_obj, 0, sizeof(tang_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    tang_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&tang_state_obj, TANM_GetState(), TANM_GetError(), FALSE);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_TANG].subsysteme_state = tang_state_obj;
#  endif /* if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)*/

#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    /* Filling in THIA state and error code in DAPM zippy data*/
    struct DAPM_state_data_S thia_state_obj;
    (void) memset(&thia_state_obj, 0, sizeof(thia_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    thia_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&thia_state_obj, THIM_GetState(), THIM_GetError(), FALSE);
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_THIA].subsysteme_state = thia_state_obj;
#  endif /* if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)*/

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    struct DAPM_state_data_S film_state_obj;
    (void)memset(&film_state_obj, 0, sizeof(film_state_obj));
    /* pretend we are in updating for SwitchStatePost to get the state-object properly filled */
    film_state_obj.state = DAPM_STATE_UPDATING;
    DAPM_SvcSwitchStatePost(&film_state_obj, FILM_GetState(), FILM_GetError(), FILM_IsSafetyFaultDetected());
    dapm_zpyHealthStatus.states[DAPM_ZPY_SS_FILA].subsysteme_state = film_state_obj;
#endif /* if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)*/

#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    dapm_zpyManData.nvm_set_pmo = st_dapm_fun_intern_data.nvm_set_pmo;
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    dapm_zpyManData.nvm_set_bda = st_dapm_fun_intern_data.nvm_set_bda;
#  endif
#if  (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    dapm_zpyManData.nvm_set_efex = st_dapm_fun_intern_data.nvm_set_efex;
#endif
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_p4uhtraj =
                st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[st_dapm_fun_intern_data.current_traj_id_displayed];
    st_dapm_fun_intern_data.nvm_p4uh_traj_id =
                st_dapm_fun_intern_data.current_traj_id_displayed;
    st_dapm_fun_intern_data.current_traj_id_displayed =
                (st_dapm_fun_intern_data.current_traj_id_displayed + 1) % A_DAS_NUM_TRAINED_TRAJ;

    dapm_zpyManData.nvm_set_p4uhtraj = st_dapm_fun_intern_data.nvm_set_p4uhtraj;
    dapm_zpyManData.nvm_set_p4uhstat = st_dapm_fun_intern_data.nvm_set_p4uhstat;
    dapm_zpyManData.nvm_p4uh_traj_id = st_dapm_fun_intern_data.nvm_p4uh_traj_id;
    dapm_zpyManData.invalid_traj_id_call_cnt = st_dapm_fun_intern_data.invalid_traj_id_call_cnt;

#endif
    dapm_zpyHealthStatus.dapm_fun_update_counter = st_dapm_fun_intern_data.dapm_fun_update_counter;

#   if (F_DAS_ULS_1 == F_DAS_ON)
    dapm_zpyManData.is_sensor_reprog_allowd = st_dapm_fun_intern_data.uls_in.is_sensor_reprog_allowd;
#   endif
    dapm_zpyHealthStatus.dapm_fun_update_counter=    st_dapm_fun_intern_data.dapm_fun_update_counter;

    DAPM_ZpySendHealthStatus(&dapm_zpyHealthStatus);
    DAPM_ZpySendManData(&dapm_zpyManData);
    DAPM_ZpySendVehInput(&dapm_zpyVehInput);
}

static void CollectZipyData1(void)
{
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    u16 p_outside_properties_map[OBJC_MAX_NUM_STA_POINTS];
#  endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct VTRM_zpy_data_S vtrm_zpy_data;
#  endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    struct HMIC_zpy_data_S hmim_zpy_data;
#  if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    struct HMIC_zpy_mpvh_data_S hmic_mpvh_zpy_data;
    struct HMIC_hmi_map_data_S hmic_map_data;
#  endif /* (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) */
#endif /*(F_DAS_HMIH_PLATFORM_1 == F_DAS_ON) */

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    struct GMPM_zpy_data_S gmpm_zpy_data;
    struct GMPM_zpy_input_data_S gmpm_zpy_input_data;
    GMPM_FillZipyData(&gmpm_zpy_data);
    GMPM_FillZipyInputData(&gmpm_zpy_input_data);
    DAPM_ZpySendGmpmZpyData(&gmpm_zpy_data);
    DAPM_ZpySendGmpmZpyInputData(&gmpm_zpy_input_data);
#  endif
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    VTRM_FillZpyData(&vtrm_zpy_data);
    DAPM_SendVtrmZpyData(&vtrm_zpy_data);
#  endif

#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
    /* VSLAM input and output messages */
    {
        struct OBJC_slm_vslam_input_S zpy_vslam_input;
        VTRM_Vslam1FillZpyInputData(&zpy_vslam_input);
        DAPM_ZpySendObjcZpyVslamInputData(&zpy_vslam_input);
    }
    {
        struct OBJC_slm_vslam_output_S zpy_vslam_output;
        VTRM_Vslam1FillZpyOutputData(&zpy_vslam_output);
        DAPM_ZpySendObjcZpyVslamOutputData(&zpy_vslam_output);
    }
#endif /*(F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */

#if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    {
        struct VTRC_vslam_p4uh_localizations_S vslam_zpy_p4uh_localizations;
        struct VTRC_vslam_p4uh_recording_S vslam_zpy_p4uh_recording;
        struct VTRC_vslam_p4uh_status_S vslam_zpy_p4uh_status;
        VTRM_Vslam2FillZpyP4uhInputData(&vslam_zpy_p4uh_localizations,
                                        &vslam_zpy_p4uh_recording.record_data,
                                        &vslam_zpy_p4uh_status);
        DAPM_ZpySendVtrcZpyVslamP4uhInputData(&vslam_zpy_p4uh_localizations,
                                              &vslam_zpy_p4uh_recording,
                                              &vslam_zpy_p4uh_status);
    }
    {
        struct VTRC_vslam_p4uh_command_S vslam_zpy_p4uh_cmd;
        VTRM_Vslam2FillZpyP4uhOutputData(&vslam_zpy_p4uh_cmd);
        DAPM_ZpySendVtrcZpyVslamP4uhOutputData(&vslam_zpy_p4uh_cmd);
    }
#  endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    {
        struct VTRC_vslam_bda_localization_S vslam_zpy_bda_localization;
        struct VTRC_vslam_recording_S vslam_zpy_bda_recording;
        struct VTRC_vslam_bda_status_S vslam_zpy_bda_status;
        VTRM_Vslam2FillZpyBdaInputData(&vslam_zpy_bda_localization,
                                       &vslam_zpy_bda_recording,
                                       &vslam_zpy_bda_status);
        DAPM_ZpySendVtrcZpyVslamBdaInputData(&vslam_zpy_bda_localization,
                                             &vslam_zpy_bda_recording,
                                             &vslam_zpy_bda_status);
    }
    {
        struct VTRC_vslam_bda_command_S vslam_zpy_bda_cmd;
        VTRM_Vslam2FillZpyBdaOutputData(&vslam_zpy_bda_cmd);
        DAPM_ZpySendVtrcZpyVslamBdaOutputData(&vslam_zpy_bda_cmd);
    }
#  endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

#  if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)

    HMIM_FillZipyData(&hmim_zpy_data
#    if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
                      , &hmic_mpvh_zpy_data, &hmic_map_data
#    endif /* (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) */
                      );

    DAPM_SendHmimZpyData(&hmim_zpy_data);

#    if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    DAPM_SendMpvhZpyData(&hmic_mpvh_zpy_data);
    DAPM_SendMapViewData(&hmic_map_data);
#    endif /* (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON) */

#  endif /* (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON) */

#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    (void) memset(&p_outside_properties_map[0], 0, sizeof(p_outside_properties_map));
#   endif

#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    struct FILC_zpy_data_S filc_zpy_data;
    struct FILC_zpy_map_filter_S filc_zpy_map_filter_data;
    memset(&filc_zpy_data, 0, sizeof(filc_zpy_data));
    memset(&filc_zpy_map_filter_data, 0, sizeof(filc_zpy_map_filter_data));
    FILM_FillZpyData(&filc_zpy_data, &st_dapm_fun_intern_data.last_sent_slot_idx);
    DAPM_ZpySendFilcData(&filc_zpy_data);
    FILM_FillFltZpyData(&filc_zpy_map_filter_data);
    DAPM_ZpySendFilcMapFilterData(&filc_zpy_map_filter_data);

#    if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    FILM_FillFeatureZpyData(&p_outside_properties_map[0], OBJC_MAX_NUM_STA_POINTS);
#    endif
#  endif
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    struct EFEC_zpy_data_S efec_zpy_data;
    (void)memset(&efec_zpy_data, 0, sizeof(efec_zpy_data));
    EFEX_FillZipData(&efec_zpy_data);
    DAPM_ZpySendEfecData(&efec_zpy_data);
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1) */
#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    /*TANM general zpy data*/
    struct TANC_zpy_data_S tanc_zpy_data;
    (void)memset(&tanc_zpy_data, 0, sizeof(tanc_zpy_data));
    TANM_FillZpyData(&tanc_zpy_data);
    DAPM_ZpySendTancData(&tanc_zpy_data);

    DAPM_ZpySendObjcZpyHitchAngData(&st_dapm_fun_intern_data.dapm_tang_cam_inputs);
#  endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */


#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    struct THIC_zpy_data_S thic_zpy_data;
    (void)memset(&thic_zpy_data, 0, sizeof(thic_zpy_data));
    THIM_FillZpyData(&thic_zpy_data);
    DAPM_ZpySendThicData(&thic_zpy_data);
#  endif

#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    #  if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
        struct COLC_zpy_brk_data_S colc_zpy_brk_data;
        (void)memset(&colc_zpy_brk_data, 0, sizeof(colc_zpy_brk_data));
        COLM_FillBrkZipyData(&colc_zpy_brk_data);
        DAPM_ZpySendColcBrkData(&colc_zpy_brk_data);
    #  endif
    #  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
        struct COLC_zpy_exp_data_S colc_zpy_exp_data;
        (void)memset(&colc_zpy_exp_data, 0, sizeof(colc_zpy_exp_data));
        COLM_FillExpZipyData(&colc_zpy_exp_data);
        DAPM_ZpySendColcExpData(&colc_zpy_exp_data);
    #  endif
    #  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
        struct COLC_zpy_adv_exp_data_S colc_zpy_adv_exp_data;
        (void)memset(&colc_zpy_adv_exp_data, 0, sizeof(colc_zpy_adv_exp_data));
        MEXP_FillAdvExpZipyData(&colc_zpy_adv_exp_data);
        DAPM_ZpySendColcAdvExpData(&colc_zpy_adv_exp_data);
    #  endif
    #  if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
        struct COLC_zpy_asc_data_S  colc_zpy_asc_data;
        (void)memset(&colc_zpy_asc_data, 0, sizeof(colc_zpy_asc_data));
        COLM_FillAscZipyData(&colc_zpy_asc_data);
        DAPM_ZpySendColcAscData(&colc_zpy_asc_data);
    #  endif
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct PFLC_zpy_data_S pflc_zpy_data;
    PFLM_FillZipyData(&pflc_zpy_data);
    DAPM_ZpySendPflcData(&pflc_zpy_data);
#  endif/*F_DAS_PATH_FOLLOWER_1*/
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct MOPC_zpy_data_S mopc_zpy_data;
#  if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
    struct MOPC_zpy_bezier_data_S mopc_zpy_bezier_data;
#  endif/*((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
#if((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
    struct MOPC_zpy_rl_data_S p_rl_data;
#endif/*((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
    MOPM_FillZipyData(&mopc_zpy_data
#  if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) ||  (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
                      ,&mopc_zpy_bezier_data
#  endif/*((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) ||  (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
#if((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
                ,&p_rl_data
# endif/*((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
                      );

    DAPM_ZpySendMopcData(&mopc_zpy_data);

#  if ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) ||  (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
    DAPM_SendMopcZpyBezierData(&mopc_zpy_bezier_data);
#  endif/*((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) ||  (F_DAS_PARK_PERP_FW_2 == F_DAS_ON)|| (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
#if ((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))
   DAPM_ZpySendMopAiData(&p_rl_data);
#endif/*((F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON))*/
#   endif/*(F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)*/

#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    struct VDIC_vdm_sct_input_zpy_data_S zipy_vdim_data;
    struct VDIC_sct_zpy_data_S zipy_sect_data;
    (void)memset(&zipy_vdim_data, 0, sizeof(zipy_vdim_data));
    (void)memset(&zipy_sect_data, 0, sizeof(zipy_sect_data));
#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    struct VDIC_tcdw_zipy_data_S zipy_tcdw_data;
    (void)memset(&zipy_tcdw_data, 0, sizeof(zipy_tcdw_data));
#endif
    VDIM_FillVdimSctInputZipyData(&zipy_vdim_data);
    DAPM_SendVdimSctInputZipyData(&zipy_vdim_data);
    VDIM_FillSectZipyData(&zipy_sect_data);
    zipy_sect_data.reconfig_status = st_dapm_fun_intern_data.vdi_intern_data.is_vdil_set_reconf_successful;
    DAPM_SendSectZipyData(&zipy_sect_data);
#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
    VDIM_FillTcdwZipyData(&zipy_tcdw_data);
    DAPM_SendTcdwZipyData(&zipy_tcdw_data);
#endif
#  endif
    GenerateDapmZpyFunData();

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    DAPM_ZpySendOperatorData(&st_dapm_fun_intern_data.vct_in);
#  endif

#  if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
    DAPM_SendVtrcZpyMeVslamInputData(&st_dapm_fun_intern_data.zpy_me_slam_input);
    DAPM_SendVtrcZpyMeVslamOutputData(&st_dapm_fun_intern_data.zpy_me_slam_output);
#  endif

}
# endif /*F_DAS_SEND_FUN_ZPY_DATA_1*/

#if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
static void CopyZpyFunInput(const struct DAPM_fun_input_S *fun_input)
{
    st_dapm_fun_intern_data.zpy_veh_input_buffer = *fun_input->veh_in;
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    st_dapm_fun_intern_data.zpy_odot_ext_in_buffer = *fun_input->odot_ext_in;
#endif
#if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    st_dapm_fun_intern_data.zpy_odot_in_buffer = *fun_input->odot_in;
#endif
}
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
static void FillZpycDapmFunData(struct ZPYC_dapm_fun_data_S* zpy_fun_data)
{
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    struct RUTM_result_S temp_runtime;
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    struct COLC_zpy_contour_S cola_contour;
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct MOPC_zpy_contour_S mopl_contour;
#  endif
#  if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
       (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
       (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON) || (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    struct COLC_ths_warn_element_S crit_feature;
#  endif

    struct GL2D_point_S* p_real_cnt = NULL;
    struct GL2D_point_S* p_safe_cnt = NULL;
    u8 ind;

    (void) memset(zpy_fun_data, 0, sizeof(*zpy_fun_data));

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_GetRuntime(&temp_runtime, XRUTM_DAPM_FUN_RUNTIME);
    zpy_fun_data->dapm_runtime_10thms = temp_runtime.current/100;
#  endif
    zpy_fun_data->subsystem_safety_flag = FALSE;

    switch (st_dapm_fun_intern_data.zpyc_mux % (u8)ZPYC_SS_CNT)
    {
#if(F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    case (u8)ZPYC_SS_ODOM:
        {
            enum CAPP_state_E odom_instance_state;
            enum CAPP_error_code_E odom_instance_err_code;
            DAPM_ObjGetOdomState(&odom_instance_state, &odom_instance_err_code);
            zpy_fun_data->subsystem_state = odom_instance_state;
            zpy_fun_data->subsystem_error_code = odom_instance_err_code;
        }
        break;
#endif
#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    case (u8)ZPYC_SS_GMPM:
        zpy_fun_data->subsystem_state = GMPM_GetState();
        zpy_fun_data->subsystem_error_code = GMPM_GetError();
        break;
#  endif
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    case (u8)ZPYC_SS_OBJM:
        zpy_fun_data->subsystem_state = OBJM_GetState();
        zpy_fun_data->subsystem_error_code = OBJM_GetError();
        break;
#  endif
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    case (u8)ZPYC_SS_FILM:
        zpy_fun_data->subsystem_state = FILM_GetState();
        zpy_fun_data->subsystem_error_code = FILM_GetError();
        zpy_fun_data->subsystem_safety_flag = FILM_IsSafetyFaultDetected();
        break;
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    case (u8)ZPYC_SS_COLM:
        zpy_fun_data->subsystem_state = COLM_GetState();
        zpy_fun_data->subsystem_error_code = COLM_GetError();
        zpy_fun_data->subsystem_safety_flag = COLM_IsSafetyFaultDetected();
        break;
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    case (u8)ZPYC_SS_MOPM:
        zpy_fun_data->subsystem_state = MOPM_GetState();
        zpy_fun_data->subsystem_error_code = MOPM_GetError();
        zpy_fun_data->subsystem_safety_flag = MOPM_IsSafetyFaultDetected();
        break;
#  endif
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    case (u8)ZPYC_SS_VDIM:
        zpy_fun_data->subsystem_state = VDIM_GetState();
        zpy_fun_data->subsystem_error_code = VDIM_GetError();
        break;
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    case (u8)ZPYC_SS_VTRM:
        zpy_fun_data->subsystem_state = VTRM_GetState();
        zpy_fun_data->subsystem_error_code = VTRM_GetError();
        break;
    case (u8)ZPYC_SS_PFLM:
        zpy_fun_data->subsystem_state = PFLM_GetState();
        zpy_fun_data->subsystem_error_code = PFLM_GetError();
        break;
#  endif
#  if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    case (u8)ZPYC_SS_LFSM:
        zpy_fun_data->subsystem_state = LFSM_GetState();
        zpy_fun_data->subsystem_error_code = LFSM_GetError();
        break;
#  endif
#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    case (u8)ZPYC_SS_TANM:
        zpy_fun_data->subsystem_state = TANM_GetState();
        zpy_fun_data->subsystem_error_code = TANM_GetError();
        break;
#  endif
#  if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    /*
     * \todo re-enable when SUPP synchronized.
     * case ZPYC_SS_THIM:
     *   zpy_fun_data->subsystem_state = THIM_GetState();
     *   zpy_fun_data->subsystem_error_code = THIM_GetError();
     *   break;
    */
#  endif
    default:
        zpy_fun_data->subsystem_state = CAPP_STATE_STANDBY;
        zpy_fun_data->subsystem_error_code = CAPP_ERR_NONE;
        break;
    }
    zpy_fun_data->subsystem_index = st_dapm_fun_intern_data.zpyc_mux%ZPYC_SS_CNT;

#  if  (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PARKING) &&
        (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_UNDO_PARKING))
    {
#    if(F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
        DAPM_ColFillContourZipyData(&cola_contour);
        p_safe_cnt = &cola_contour.safe_contour[0];
        p_real_cnt = &cola_contour.real_contour[0];
#    endif
    }
#    if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    else
    {
        DAPM_MopFillContourZipyData(&mopl_contour);
        p_safe_cnt = &mopl_contour.safe_contour_zpy[0];
        p_real_cnt = &mopl_contour.real_contour_zpy[0];
    }
#    endif
    if ((p_safe_cnt != NULL) && (p_real_cnt != NULL))
    {
        ind = st_dapm_fun_intern_data.zpyc_mux%(2*DAPM_ZPY_MAX_NUM_CONTOUR_PTS);
        if (ind < DAPM_ZPY_MAX_NUM_CONTOUR_PTS)
        {
            zpy_fun_data->veh_contour_corner_x_cm = p_real_cnt[ind].x/10;
            zpy_fun_data->veh_contour_corner_y_cm = p_real_cnt[ind].y/10;
            zpy_fun_data->is_safe_contour = 0;
        }
        else
        {
            ind -= DAPM_ZPY_MAX_NUM_CONTOUR_PTS;
            zpy_fun_data->veh_contour_corner_x_cm = p_safe_cnt[ind].x/10;
            zpy_fun_data->veh_contour_corner_y_cm = p_safe_cnt[ind].y/10;
            zpy_fun_data->is_safe_contour = 1;
        }
        zpy_fun_data->vehicle_corner_index = ind;
    }
#  endif
#  if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
       (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
       (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
    DAPM_GetCriticalPointDistToColl(&crit_feature);
    zpy_fun_data->most_critical_pt_dtc_pos_x_cm = MTLI_LimSi16(crit_feature.pos_mm.x/10,-1000,1000);
    zpy_fun_data->most_critical_pt_dtc_pos_y_cm = MTLI_LimSi16(crit_feature.pos_mm.y/10,-1000,1000);
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    DAPM_GetCriticalPointDistToStop(&crit_feature);
    zpy_fun_data->most_critical_pt_dts_pos_x_cm = MTLI_LimSi16(crit_feature.pos_mm.x/10,-1000,1000);
    zpy_fun_data->most_critical_pt_dts_pos_y_cm = MTLI_LimSi16(crit_feature.pos_mm.y/10,-1000,1000);
#  endif

#  if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
    switch (st_dapm_fun_intern_data.zpyc_mux%2)
    {
    case 0:
        zpy_fun_data->gnss_pos_u16f = (u16)(st_dapm_fun_intern_data.curr_gps_pos.longitude*182);
        zpy_fun_data->is_gnss_pos_long_valid = TRUE;
        break;
    case 1:
        zpy_fun_data->gnss_pos_u16f = (u16)(st_dapm_fun_intern_data.curr_gps_pos.latitude*182);
        zpy_fun_data->is_gnss_pos_long_valid = FALSE;
        break;
    default:
        break;
    }
#  endif

    zpy_fun_data->trailer_hitch_mounted =
            st_dapm_fun_intern_data.zpy_veh_input_buffer.is_trailer_coupling_installed;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    zpy_fun_data->slot_search_mode = st_dapm_fun_intern_data.man_op_data.slot_search_mode;
    zpy_fun_data->active_operator = st_dapm_fun_intern_data.man_op_data.active_operator;
#  endif
    st_dapm_fun_intern_data.zpyc_mux++;
}

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
/**
 * Populates a ZPYC_das_version_S structure with the commit hash, tag, and subsystem name for CAN-FD.
 *
 * @param[out] zpy_das_version: Pointer to destination structure
 * @param[in]  hash_str:        Commit hash string (or NULL)
 * @param[in]  tag_str:         Commit tag string (or NULL)
 * @param[in]  name_str:        Subsystem identifier string (e.g. "LSMS", "OBJD", "AVP", "AVPW")
 */
static void FillZpycDasVersionData(struct ZPYC_das_version_S* zpy_das_version, const char* hash_str, const char* tag_str, const char* name_str)
{
    (void)memset(zpy_das_version, 0, sizeof(*zpy_das_version));

    if (hash_str != NULL)
    {
        for (u8 i = 0; ((i < 8U) && (hash_str[i] != '\0')); i++)
        {
            zpy_das_version->hash[i] = (u8)hash_str[i];
        }
    }

    if (tag_str != NULL)
    {
        for (u8 i = 0; ((i < 20U) && (tag_str[i] != '\0')); i++)
        {
            zpy_das_version->tag[i] = (u8)tag_str[i];
        }
    }

    if (name_str != NULL)
    {
        for (u8 i = 0; ((i < 8U) && (name_str[i] != '\0')); i++)
        {
            zpy_das_version->name[i] = (u8)name_str[i];
        }
    }
}

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
static void FillZpycManOprData(struct ZPYC_maneuver_operator_data_S* zpy_man_opr)
{
    u8 ind;

    (void) memset(zpy_man_opr, 0, sizeof(*zpy_man_opr));

    zpy_man_opr->operation_state = st_dapm_fun_intern_data.man_op_data.operation_state;
    zpy_man_opr->operation_abort_reason = st_dapm_fun_intern_data.man_op_data.operation_abort_reason;
    zpy_man_opr->req_lat_ctrl_active = st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active;
    zpy_man_opr->req_lot_ctrl_active = st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active;
    zpy_man_opr->is_ctrl_sys_active = st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
    zpy_man_opr->path_id = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.id;
    zpy_man_opr->dist_to_virt_axis_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.dist_to_virt_axle/10;

    if (st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.num_seg > 0)
    {
        ind = st_dapm_fun_intern_data.zpyc_mux%
                st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.num_seg;
    }
    else
    {
        ind = 0xFF;
    }

    if (ind < 8)
    {
        zpy_man_opr->path_seg_start_frame_x_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.seg_array[ind].frame_ex1_mm.frame.p.x/10;
        zpy_man_opr->path_seg_start_frame_y_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.seg_array[ind].frame_ex1_mm.frame.p.y/10;
        zpy_man_opr->path_seg_start_frame_angle_u8f = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.seg_array[ind].frame_ex1_mm.frame.ang_u16f >> 8;
        zpy_man_opr->path_seg_radius_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.seg_array[ind].circle_mm.radius/10;
        zpy_man_opr->path_seg_length_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.path.seg_array[ind].length_mm/10;
        zpy_man_opr->path_seg_mux_id = ind;
    }
    zpy_man_opr->max_allowed_init_steering_u8f = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.max_allowed_initial_steering >> 8;
    zpy_man_opr->lat_ctrl_mode = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.ctrl_mode;
    zpy_man_opr->required_hitch_angle_u8f = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.trailer_input.required_hitch_angle_u16f >> 8;
    zpy_man_opr->trailer_wheel_base_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.trailer_input.trailer_wheelbase_mm/10;
    zpy_man_opr->bumper_to_hitch_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.trailer_input.bumper_hitch_distance_mm/10;

    if (st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm < 5110)
    {
        /* DTS value is set as 1cm in case 0mm < res < 10mm to evade confusion while debugging. */
        if((0 < st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm) && (10 > st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm))
        {
            zpy_man_opr->dist_to_stop_cm = 1;
        }
        else
        {
            zpy_man_opr->dist_to_stop_cm = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm/10;
        }
    }
    else
    {
        zpy_man_opr->dist_to_stop_cm = 511;
    }

    if (st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm < 5110)
    {
        /* DTC value is set as 1cm in case 0mm < res < 10mm to evade confusion while debugging. */
        if((0 < st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm) && (10 > st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm))
        {
            zpy_man_opr->dist_to_collision_cm = 1;
        }
        else
        {
            zpy_man_opr->dist_to_collision_cm = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm/10;
        }
    }
    else
    {
        zpy_man_opr->dist_to_collision_cm = 511;
    }

    if (st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm < 5110)
    {
        /* DTH value is set as 1cm in case 0mm < res < 10mm to evade confusion while debugging. */
        if((0 < st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm) && (10 > st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm))
        {
            zpy_man_opr->dist_to_hint_cm = 1;
        }
        else
        {
            zpy_man_opr->dist_to_hint_cm = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_hint_mm/10;
        }
    }
    else
    {
        zpy_man_opr->dist_to_hint_cm = 511;
    }

    zpy_man_opr->relative_speed_eb_10thkph = MMPS_TO_10THKPH(st_dapm_fun_intern_data.vct_in.lot_ctrl_data.relative_speed_eb_mm_s);
    zpy_man_opr->lot_ctrl_mode = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.ctrl_mode;
    zpy_man_opr->gear_change_request_allowed = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.gear_change_request_allowed;
    zpy_man_opr->current_hitch_angle_u8f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.trailer_input.current_hitch_angle_u16f >> 8;
    zpy_man_opr->req_front_wheel_angle_u8f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.req_wheel_angle_u16f >> 8;
    zpy_man_opr->req_rear_wheel_angle_u8f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.req_rear_wheel_angle_u16f >> 8;
    zpy_man_opr->min_angle_u8f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.wheel_angle_limit_right_si16f >> 8;
    zpy_man_opr->max_angle_u8f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.wheel_angle_limit_left_si16f >> 8;

    zpy_man_opr->veh_pos_x_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.vehicle_position.frame.p.x/10;
    zpy_man_opr->veh_pos_y_cm = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.vehicle_position.frame.p.y/10;
    zpy_man_opr->veh_pos_angle_u11f =
            st_dapm_fun_intern_data.vct_in.lat_ctrl_data.vehicle_position.frame.ang_u16f >> 5;

#    if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    zpy_man_opr->frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
    zpy_man_opr->frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
#    endif
}
#  endif

#  if (F_DAS_ERRT_1 == F_DAS_ON)
static bool_T FillZpycErrtData(struct ZPYC_errt_data_S* zpy_errt)
{
    struct ERRT_zipy_data_S dapm_errt;
    u8 i, max;
    bool_T ret_val = FALSE;

    (void) memset(zpy_errt, 0, sizeof(*zpy_errt));

    DAPM_SvcFillZpyErrtData(&dapm_errt, &st_dapm_fun_intern_data.errt_data.errt_instance);

    max = (dapm_errt.num_zipy_errts > 3) ? 3 : dapm_errt.num_zipy_errts;
    for (i = 0 ; i < max ; i++)
    {
        dapm_errt.zipy_errts[i].line = zpy_errt->errors[i].line_number;
        (void) memcpy(dapm_errt.zipy_errts[i].filename, zpy_errt->errors[i].file_name, 9);
    }

    if (max == 0)
    {
        ret_val = FALSE;
    }
    else
    {
        ret_val = TRUE;
    }

    return ret_val;
}
#  endif
#endif
/**
 * ZPY interface that fills FUN zipy data and calls callbacks to Output zipy streams.
 */
static void CollectZipyData2(void)
{
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    struct ZPYC_map_dbg_data_S zpyc_map;
#   if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
        struct ZPYC_dynamic_map_feature_S zpyc_dyn_feat;
#   endif
#  endif

#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    struct ZPYC_odot_input_S zpyc_odot_input;
#  endif

#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    struct ZPYC_odot_ext_input_S zpyc_odot_ext_input;
#endif

#  if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON))
    struct ZPYC_odot_output_S zpyc_odot_output;
#  endif

#  if (F_DAS_SEND_ULS_ZPY_DATA_2 == F_DAS_ON)
    u8* tmp_uls;
    u16 size_uls = 0;
#  endif

#  if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
    u8* tmp_vct;
    u16 size_vct = 0;
#  endif

#  if (F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON)
    u8* tmp_bsd;
    u16 size_bsd = 0;
#  endif

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct ZPYC_vtrm_data_S zpyc_vtrm;
    struct ZPYC_bda2_p4uh_data_S zpyc_bda2_p4uh_vtrm;
#  endif

#  if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
    struct ZPYC_slot_data_S slot_data;
    struct ZPYC_safe_slot_data_S safe_slot_data;
    struct ZPYC_park_out_nvm_data_S park_out_nvm_data;
#  if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON) )
    struct ZPYC_line_parking_data_S line_parking_data;
#   endif /* ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON) ) */
#  endif /* ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)) */

#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct ZPYC_parkin_pok_data_S pok_in;
    struct ZPYC_parkout_pok_data_S pok_out;
    struct ZPYC_active_parking_data_S active_parking;
#  endif

#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    struct ZPYC_exploration_data_S expo_data;
#  endif

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    struct ZPYC_path_follow_data_S path_follow_data;
#  endif

#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    struct ZPYC_tang_data_S tang_data;
#  endif

#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    struct ZPYC_sect_data_S sect_data;
#  endif

#  if (F_DAS_ERRT_1 == F_DAS_ON)
    struct ZPYC_errt_data_S errt_data;
#  endif

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    struct ZPYC_maneuver_operator_data_S man_opr_data;
#  endif

#  if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    struct ZPYC_das_version_S das_version_data;
#  endif
    struct ZPYC_dapm_fun_data_S dapm_fun_data;

    struct SPOC_data_S spoc_data;

    const struct DAPM_config_S* ptr_das_cfg;
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    const struct DADI_full_cfg_S* ptr_adsp_cfg;
#endif
    bool_T is_config_valid = XDAPM_GetPtrToDapmCfg(&ptr_das_cfg);

#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
    is_config_valid = is_config_valid && XDAPM_GetPtrToAdspCfg(&ptr_adsp_cfg);
#endif

    DAPM_CanfdReset();

    if(st_dapm_fun_intern_data.send_uls_replay_data != FALSE)
    {
        /* In Case we're sending ULS data and not sending FUN data in the same cycle
         * We will append Spoc data into the buffer.
         */
        if (st_dapm_fun_intern_data.send_functional_data == FALSE)
        {
            /* Send SPOC config data */
            if (is_config_valid)
            {
                SPOC_GetNextData(&st_dapm_fun_intern_data.zipy2_spoc, &spoc_data, ptr_das_cfg
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                             , ptr_adsp_cfg
#endif
                             );
                DAPM_CanfdAppendBuffer(&(spoc_data.data[0]), st_dapm_fun_intern_data.zipy2_spoc.chunk_size);
            }
        }

        /* Collect internal/external Odometry input data based on the defined FIs and configured odometry
         * then append it to fun zpy buffer
         */
#  if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_ODOMETRY_1 == F_DAS_ON))
        if (st_dapm_fun_intern_data.ext_or_int_odom == DAPM_OM_EXTERNAL)
        {
            ODOC_ZpyConvOdotExtInput(
                                &st_dapm_fun_intern_data.zpy_odot_ext_in_buffer,
                                &zpyc_odot_ext_input);
            DAPM_CanfdAddExtOdotInput(&zpyc_odot_ext_input);
        }
        else
        {
            ODOC_ZpyConvOdotInput(
                        &st_dapm_fun_intern_data.zpy_odot_in_buffer,
                        &zpyc_odot_input);
            DAPM_CanfdAddOdotInput(&zpyc_odot_input);
        }
#  elif (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
        ODOC_ZpyConvOdotExtInput(
                               &st_dapm_fun_intern_data.zpy_odot_ext_in_buffer,
                               &zpyc_odot_ext_input);
        DAPM_CanfdAddExtOdotInput(&zpyc_odot_ext_input);
#  elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
        ODOC_ZpyConvOdotInput(
                       &st_dapm_fun_intern_data.zpy_odot_in_buffer,
                       &zpyc_odot_input);
        DAPM_CanfdAddOdotInput(&zpyc_odot_input);
#  endif

        /* Collect sensor data whether it's for USV or HPFL based on the defined FIs
         * and append it to the fun zpy buffer
         */
#  if (F_DAS_SEND_ULS_ZPY_DATA_2 == F_DAS_ON)
        XDAPM_GetUlsZpyData(&tmp_uls,&size_uls);
        DAPM_CanfdAppendBuffer(tmp_uls,size_uls);
#  endif

        /* Collect BSD Block data and append it to fun zpy buffer
         */
#  if (F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON)
        XDAPM_GetBsdZpyData(&tmp_bsd,&size_bsd);
        DAPM_CanfdAppendBuffer(tmp_bsd,size_bsd);
#  endif
    }

    if (st_dapm_fun_intern_data.send_functional_data != FALSE)
    {
        /* Multiplex sending SPOC data and FILA data to fit to FUN stream size
         * If FILA FI isn't set to ON SPOC data will be sent cyclic.
         */
#  if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
        switch (st_dapm_fun_intern_data.zpyc_mux%2)
        {
        case 0:
            {
                const bool_T encode_safe_slot_data =
                        ((DAPM_AM_PARK_IN == st_dapm_fun_intern_data.man_op_data.active_maneuver) ||
                         (DAPM_AM_ADVANCED_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_maneuver));

                struct ZPYC_safe_slot_data_S* p_safe_slot_data;
                struct ZPYC_park_out_nvm_data_S* p_park_out_nvm_data;

                (void) memset(&slot_data, 0, sizeof(slot_data));
#    if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
                (void) memset(&line_parking_data, 0, sizeof(line_parking_data));
#    endif /* ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON)) */

                if (TRUE == encode_safe_slot_data)
                {
                    (void) memset(&safe_slot_data, 0, sizeof(safe_slot_data));
                    p_safe_slot_data = &safe_slot_data;
                    p_park_out_nvm_data = NULL;
                }
                else
                {
                    (void) memset(&park_out_nvm_data, 0, sizeof(park_out_nvm_data));
                    p_safe_slot_data = NULL;
                    p_park_out_nvm_data = &park_out_nvm_data;
                }

                FILM_FillZpyData2(&slot_data, p_safe_slot_data, p_park_out_nvm_data
#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON) )
                                  , &line_parking_data
#    endif /* ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON) ) */
                                  );

                /* Canfd*** function calls */
                DAPM_CanfdAddSlotData(&slot_data);
                if (TRUE == encode_safe_slot_data)
                {
                    DAPM_CanfdAddSafeSlotData(&safe_slot_data);
                }
                else
                {
                    DAPM_CanfdAddParkOutNvmData(&park_out_nvm_data);
                }
#    if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
                DAPM_CanfdAddLineParkingData(&line_parking_data);
#    endif /* ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON)) */
            }
            break;
        case 1:
            /* Send SPOC data & Subsystem Version Fingerprints (LSMS, OBJD, AVP, AVPW) */
            if((st_dapm_fun_intern_data.lsmsVersionCnt % 100U) == 0)
            {
#ifdef DAS_LSMS_TAG
#define LOCAL_LSMS_TAG XSTR(DAS_LSMS_TAG)
#else
#define LOCAL_LSMS_TAG NULL
#endif
#ifdef DAS_LSMS_HASH
                FillZpycDasVersionData(&das_version_data, XSTR(DAS_LSMS_HASH), LOCAL_LSMS_TAG, "LSMS");        
                DAPM_CanfdAddLsmsVersionData(&das_version_data);
#endif

#ifdef DAS_OBJD_TAG
#define LOCAL_OBJD_TAG XSTR(DAS_OBJD_TAG)
#else
#define LOCAL_OBJD_TAG NULL
#endif
#ifdef DAS_OBJD_HASH
                FillZpycDasVersionData(&das_version_data, XSTR(DAS_OBJD_HASH), LOCAL_OBJD_TAG, "OBJD");        
                DAPM_CanfdAddLsmsVersionData(&das_version_data);
#endif

#if (F_DAS_AVP_PLATFORM_1 == F_DAS_ON)
#ifdef DAS_AVP_TAG
#define LOCAL_AVP_TAG XSTR(DAS_AVP_TAG)
#else
#define LOCAL_AVP_TAG NULL
#endif
#ifdef DAS_AVP_HASH
                FillZpycDasVersionData(&das_version_data, XSTR(DAS_AVP_HASH), LOCAL_AVP_TAG, "AVP");
                DAPM_CanfdAddLsmsVersionData(&das_version_data);
#endif

#ifdef DAS_AVPW_TAG
#define LOCAL_AVPW_TAG XSTR(DAS_AVPW_TAG)
#else
#define LOCAL_AVPW_TAG NULL
#endif
#ifdef DAS_AVPW_HASH
                FillZpycDasVersionData(&das_version_data, XSTR(DAS_AVPW_HASH), LOCAL_AVPW_TAG, "AVPW");        
                DAPM_CanfdAddLsmsVersionData(&das_version_data);
#endif
#endif
                st_dapm_fun_intern_data.lsmsVersionCnt = 1;
            }
            else
            {
                st_dapm_fun_intern_data.lsmsVersionCnt++;
                if (is_config_valid)
                {
                    SPOC_GetNextData(&st_dapm_fun_intern_data.zipy2_spoc, &spoc_data, ptr_das_cfg
    #if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                                 , ptr_adsp_cfg
    #endif
                                 );

                    DAPM_CanfdAppendBuffer(&(spoc_data.data[0]), st_dapm_fun_intern_data.zipy2_spoc.chunk_size);
                }
            }

            break;
        default:
            break;
        }
#  else
        /* Send SPOC data */
        if (is_config_valid)
        {
            SPOC_GetNextData(&st_dapm_fun_intern_data.zipy2_spoc, &spoc_data, ptr_das_cfg
#if (F_DAS_ADSP_PLATFORM_1 == F_DAS_ON)
                         , ptr_adsp_cfg
#endif
                         );

            DAPM_CanfdAppendBuffer(&(spoc_data.data[0]), st_dapm_fun_intern_data.zipy2_spoc.chunk_size);
        }
#  endif

        /* Collect DAPM FUN global structure data and append it to fun zpy buffer
         */
        FillZpycDapmFunData(&dapm_fun_data);
        DAPM_CanfdAddDapmFunData(&dapm_fun_data);

        /* Collect DAPM FUN maneuver operator structure data and append it to fun zpy buffer
         */
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
        FillZpycManOprData(&man_opr_data);
        DAPM_CanfdAddOprManData(&man_opr_data);
#  endif

        /* In case we have error traces we collect them and append them into fun zpy buffer
         */
#  if (F_DAS_ERRT_1 == F_DAS_ON)
        if (FillZpycErrtData(&errt_data) != FALSE)
        {
            DAPM_CanfdAddErrtData(&errt_data);
        }
#  endif

        /* Collect Odometry Output data and append it to fun zpy buffer
         */
#  if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON))
        ODOC_ZpyConvOdotOutput(
                       &st_dapm_fun_intern_data.odoc_output,
                       &zpyc_odot_output);
        DAPM_CanfdAddOdotOutput(&zpyc_odot_output);
#  endif

        /* Collect VCT Block data (VCTL & IEBM) and append it to fun zpy buffer
         */
#  if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
        XDAPM_GetVctZpyData(&tmp_vct,&size_vct);
        DAPM_CanfdAppendBuffer(tmp_vct,size_vct);
#  endif

        /* Collect Sector data and append it to fun zpy buffer
         */
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
        VDIM_FillZipyData2(&sect_data);
        DAPM_CanfdAddSectData(&sect_data);
#  endif

        /* Collect Map data and append it to fun zpy buffer
         */
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
        OBJM_FillZpycData(&zpyc_map
#   if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
        , &zpyc_dyn_feat
#   endif
        );
        DAPM_CanfdAddMapDbgData(&zpyc_map);
#   if (F_DAS_MAP_PD_TRACKER_1 == F_DAS_ON)
        DAPM_CanfdAddDynMapDbgData(&zpyc_dyn_feat);
#   endif
#  endif

        /* In case the active operator is FreeDrive, Collect the PosOK data ONLY based on the slot search mode (IN/OUT)
         * and append it to dapm fun zpy buffer.
         * In case of Parking OR UNDO Parking, Collect the parking info ONLY without the PosOK data and append
         * it to the dapm fun zpy buffer.
         */
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
        if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE)
        {
            if (st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_PI)
            {
                (void) memset(&pok_in, 0, sizeof(pok_in));
                MOPM_FillParkinPokZpyData2(&pok_in);
                DAPM_CanfdAddParkInPok(&pok_in);
            }
            else if (st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_POUT)
            {
                (void) memset(&pok_out, 0, sizeof(pok_out));
                MOPM_FillParkoutPokZpyData2(&pok_out);
                DAPM_CanfdAddParkOutPok(&pok_out);
            }
            else
            {
                /* No data will be sent as PosOk info will be needed for ParkIN/Out maneuvers before activation*/
            }
        }
        else if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PARKING) ||
                 (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_PARKING))
        {
            (void) memset(&active_parking, 0, sizeof(active_parking));
            MOPM_FillActiveParkZpyData2(&active_parking);
            DAPM_CanfdAddActiveParkingData(&active_parking);
        }
        else
        {
            /* do nothing */
        }
#  endif

        /* ZPYC_ebm_data_S and ZPYC_cbr_data_S are not needed anymore for the moment */


        /* In case the active operator is exploration mode, collect exploration data
         * and append it to fun zpy data buffer
         */
#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
        if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE)
        {
            COLM_FillExpZipyData2(&expo_data);
            DAPM_CanfdAddExpoData(&expo_data);
        }
#  endif

        /* In case the active operator is path follower or P4UH, collect VTRM data & PFLW data
         * and append them into fun zpy data buffer
         */
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
        VTRM_FillZpyData2(&zpyc_vtrm
#    if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
                , &zpyc_bda2_p4uh_vtrm
#    endif
                );
#    if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
        VTRM_VslamFillSlamZpy2Data(&zpyc_bda2_p4uh_vtrm.vslam_data);
        DAPM_CanfdAddBdav2P4uhData(&zpyc_bda2_p4uh_vtrm);
#    endif
        DAPM_CanfdAddVtrmData(&zpyc_vtrm);

        PFLM_FillZipyData2(&path_follow_data);
        DAPM_CanfdAddPathFollowData(&path_follow_data);
#  endif

        /* In case the active operator is trailer, collect trailler data and append it to fun zpy data buffer
         */
#  if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
        TANM_FillZipyData2(&tang_data);
        DAPM_CanfdAddTangData(&tang_data);
#  endif
    }
    DAPM_CanfdFinalizeBuffer();

}
#endif /*(F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)*/

static void GenerateFunDevIds(void)
{
    struct ZPYC_fun_devids_S fun_devids;
    struct GL2D_frame_S* p_goal;
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    struct DAPM_park_slot_info_S *psi;
    struct DAPM_park_slot_info_S frozen_psi;
#endif
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    struct VDIC_acoustical_result_S temp_acoustical_result;
#endif
#if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    struct ODOC_vehicle_config_S ooca_veh_cfg;
    struct ODOC_vehicle_ext_config_S ooca_veh_ext_cfg;
#endif

    (void *) memset(&fun_devids,0,sizeof(fun_devids));

    fun_devids.dapm_state                =  st_dapm_fun_intern_data.state_obj.state;
    fun_devids.dapm_error_code           =  st_dapm_fun_intern_data.state_obj.error_code;
    fun_devids.safety_flag               =  st_dapm_fun_intern_data.state_obj.safety_flag;
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    fun_devids.active_maneuver           =  st_dapm_fun_intern_data.man_op_data.active_maneuver;
    fun_devids.operation_state           =  st_dapm_fun_intern_data.man_op_data.operation_state;
    fun_devids.abort_reason              =  st_dapm_fun_intern_data.man_op_data.operation_abort_reason;
    fun_devids.slot_search_mode          =  st_dapm_fun_intern_data.man_op_data.slot_search_mode;
    fun_devids.lot_ctrl_req              =  st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active;
    fun_devids.lat_ctrl_req              =  st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active;
#  endif
#  if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON))
    fun_devids.veh_pos_x_cm              = st_dapm_fun_intern_data.odoc_output.veh_pos_si32.frame.p.x/10;
    fun_devids.veh_pos_y_cm              = st_dapm_fun_intern_data.odoc_output.veh_pos_si32.frame.p.y/10;
    fun_devids.veh_pos_angle_10thdeg     =
            (si32)(MTLI_ConvAngU16ToSi16Inl(st_dapm_fun_intern_data.odoc_output.veh_pos_si32.frame.ang_u16f)*10)/182;

    fun_devids.veh_pos_timestamp_2us     = st_dapm_fun_intern_data.odoc_output.veh_pos_si32.timestamp_2us;
    fun_devids.veh_speed_10thkph         = st_dapm_fun_intern_data.odoc_output.veh_speed_100thkph/10U;
    fun_devids.front_wheel_angle_10thdeg=
            (si32)(MTLI_ConvAngU16ToSi16Inl(st_dapm_fun_intern_data.odoc_output.front_wheel_angle_u16f)*10)/182;
    fun_devids.fast_standstill           = st_dapm_fun_intern_data.odoc_output.fast_standstill;
    fun_devids.slow_standstill           = st_dapm_fun_intern_data.odoc_output.slow_standstill;
    fun_devids.driving_dir               = st_dapm_fun_intern_data.odoc_output.driving_dir==CAPP_DD_FORWARD;
    fun_devids.is_odom_correct           = st_dapm_fun_intern_data.odoc_output.is_reliable;
    fun_devids.gear_lever_pos            = st_dapm_fun_intern_data.gear_lever_pos;
#  endif /* ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) || (F_DAS_ODOMETRY_1 == F_DAS_ON)) */
#  if (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON)
    OOCA_GetCurrentOdomCfg(&ooca_veh_cfg);
    fun_devids.used_wheel_circ_avg_cm      = (u16) (ooca_veh_cfg.wheel_circum_mm/10);
    fun_devids.estimated_wheel_circ_avg_cm = (u16) (ooca_veh_cfg.wheel_circum_mm/10);/* todo do we need to fill estimated value */
#  if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    OOCA_GetCurrentExtOdomCfg(&ooca_veh_ext_cfg);
    fun_devids.wheel_ang_offset_10thdeg  =
            (si32)(ooca_veh_ext_cfg.veh_common_cfg.steer_fwa_conv.swof_si16f*10)/182;
#  endif /* (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) */

#  if (F_DAS_ODOMETRY_1 == F_DAS_ON)
    fun_devids.wheel_ang_offset_10thdeg  =
            (si32)(ooca_veh_cfg.veh_common_cfg.steer_fwa_conv.swof_si16f*10)/182;

#  endif/* (F_DAS_ODOMETRY_1 == F_DAS_ON) */
    /* TODO: get the missing data from dapm_obj */
    fun_devids.WCCA_x2_conditions          = 0;
    fun_devids.WCCA_x1_conditions          = 0;
#  endif /* (F_DAS_ODOM_CALIBRATION_MNG_1 == F_DAS_ON) */
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
    DAPM_GetSectorAcousticalResult(DAPM_SPA_FRONT, &temp_acoustical_result);
    fun_devids.shortest_distance_front_cm = temp_acoustical_result.acoustical_distance_mm/10U;
    fun_devids.acoustic_is_critical_front = temp_acoustical_result.is_critical;
    fun_devids.acoustic_region_front      = temp_acoustical_result.acoustical_region;
    fun_devids.shortest_distance_front_cm = DAPM_GetMinDistSpatialAlloc(CAPP_SPA_FRONT)/10U;

    DAPM_GetSectorAcousticalResult(DAPM_SPA_REAR, &temp_acoustical_result);
    fun_devids.shortest_distance_rear_cm  = temp_acoustical_result.acoustical_distance_mm/10U;
    fun_devids.acoustic_is_critical_rear  = temp_acoustical_result.is_critical;
    fun_devids.acoustic_region_rear       = temp_acoustical_result.acoustical_region;
    fun_devids.shortest_distance_rear_cm  = DAPM_GetMinDistSpatialAlloc(CAPP_SPA_REAR)/10U;
#  endif /*(F_DAS_SECTOR_1 == F_DAS_ON) */

#if(F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    if(st_dapm_fun_intern_data.man_op_data.frozen_slot_id != CAPP_NO_SLOT_ID)
    {
        struct FILC_psl_goal_output_S goal_output;
        (void *) memset(&goal_output,0,sizeof(goal_output));
        (void) DAPM_GetFrozenParkSlotInfo(&frozen_psi);
        psi = &frozen_psi;
        (void) FILC_PslGetFrozenGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &goal_output);
        p_goal = &goal_output.goal_frame.frame;
        fun_devids.goal_frame_x_cm            = p_goal->p.x;
        fun_devids.goal_frame_y_cm            = p_goal->p.y;
        fun_devids.goal_frame_angle_10thdeg   = (si32)(MTLI_ConvAngU16ToSi16Inl(p_goal->ang_u16f)*10)/182;
    }
    else
    {
        u8 j=st_dapm_fun_intern_data.devid_slot_idx;
        for(u8 i=1;i<FILC_MAX_NUM_SLOTS;i++)
        {
            st_dapm_fun_intern_data.devid_slot_idx = j+i;
            if(st_dapm_fun_intern_data.devid_slot_idx>=FILC_MAX_NUM_SLOTS)
            {
                st_dapm_fun_intern_data.devid_slot_idx = 0;
            }
            if(st_dapm_fun_intern_data.psi[j].slot_id != CAPP_NO_SLOT_ID)
            {
                break;
            }
        }
        psi = &st_dapm_fun_intern_data.psi[st_dapm_fun_intern_data.devid_slot_idx];
        if( ((enum CAPP_slot_align_E) fun_devids.slot_alignment) == CAPP_SA_PARALLEL)
        {
            p_goal = &psi->goal_frame_to_slot[DAPM_MS_PAB_OAF];
        }
        else
        {
            p_goal = &psi->goal_frame_to_slot[DAPM_MS_PEB_OEB];
        }
        fun_devids.goal_frame_x_cm            = p_goal->p.x;
        fun_devids.goal_frame_y_cm            = p_goal->p.y;
        fun_devids.goal_frame_angle_10thdeg   = (si32)(MTLI_ConvAngU16ToSi16Inl(p_goal->ang_u16f)*10)/182;
    }

    fun_devids.slot_id                    = psi->slot_id;
    fun_devids.car_to_slot_x_cm           = psi->veh_x_mm/10;
    fun_devids.car_to_slot_y_cm           = psi->veh_y_mm/10;
    fun_devids.car_to_slot_angle_10thdeg  = (si32)(MTLI_ConvAngU16ToSi16Inl(psi->veh_theta_u16f)*10)/182;
    fun_devids.slot_length_cm             = psi->length_mm/10U;
    fun_devids.slot_end_depth_cm          = psi->depth_end_mm/10U;
    fun_devids.is_curb_detected           = psi->is_curb_detected;
    fun_devids.slot_allocation            = psi->allocation;
    fun_devids.slot_type                  = psi->slot_type;
    fun_devids.slot_alignment             = psi->slot_align;
    fun_devids.is_low2high_active         = FILM_IsLowToHighActive();


    fun_devids.posok_peb             = psi->pos_ok_info[DAPM_MS_PEB_OEB].pos_ok_typ!=MOPC_NO_POS_OK;
    fun_devids.posok_pef             = psi->pos_ok_info[DAPM_MS_PEF_OEF].pos_ok_typ!=MOPC_NO_POS_OK;
    fun_devids.posok_pab             = psi->pos_ok_info[DAPM_MS_PAB_OAF].pos_ok_typ!=MOPC_NO_POS_OK;
    fun_devids.peb_no_posok_reason   = psi->pos_ok_info[DAPM_MS_PEB_OEB].no_pos_ok_reason;
    fun_devids.pef_no_posok_reason   = psi->pos_ok_info[DAPM_MS_PEF_OEF].no_pos_ok_reason;
    fun_devids.pab_no_posok_reason   = psi->pos_ok_info[DAPM_MS_PAB_OAF].no_pos_ok_reason;
    fun_devids.step_number               = MOPC_GetStepNumber(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data);
    fun_devids.is_safety_reduced         = MOPC_IsVehicleSafetyReduced(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data);
#  endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    fun_devids.dts_2cm                   = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm/20;
    fun_devids.dtc_2cm                   = st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm/20;
    fun_devids.lat_ctrl_mode             = st_dapm_fun_intern_data.vct_in.lat_ctrl_data.ctrl_mode;
#  endif /* (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) */


    DAPM_CanfdSendFunDevIds(&fun_devids);
}
static bool_T IsDataCorrect(const u8* byte_array, const struct SERL_DAS_data_id_S serl_das_data)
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

static bool_T IsTrailerAttached(void)
{
    return st_dapm_fun_intern_data.is_trailer_attached;
}

#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
static void UpdateOperationStateExtOperator(void)
{
    
    if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_EXT)
    {   
        st_dapm_fun_intern_data.man_op_data.operation_state = XDAPM_GetExtManOperationState();
    }
}
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * initializes the FILA-subsystem and all of its submodules out of the external FILA-configuration space.
 * \param[in] p_dapm_cfg a pointer to the buffer where the external DAPM configuration parameters are read from.
 * \param[in] p_film_cfg a pointer to the buffer where the external FILA configuration parameters are read from.
 */
static bool_T InitFila(const struct DAPM_dapm_cfg_S *p_dapm_cfg, const struct DAPM_film_cfg_S *p_film_cfg)
{
    struct FILM_cfg_S fila_subsystem_cfg;
    struct CAPP_vehicle_geometry_S tmp_vehicle_geometry;
    struct DAPM_svc_us_sensor_S temp_sensor_cfg_rear[DAPM_MAX_SUPP_SENSORS_PER_SIDE];
    struct DAPM_svc_us_sensor_S temp_sensor_cfg_front[DAPM_MAX_SUPP_SENSORS_PER_SIDE];
    bool_T ret_val = TRUE;
    si16 temp_si16;
    u8 temp_idx_sens_rsr = 0;
    u8 temp_idx_sens_fsl = 0;

    if (p_dapm_cfg->us_num_sensors.num_sensors_rear > 6)
    {
        temp_idx_sens_rsr = 1;
    }

    if (p_dapm_cfg->us_num_sensors.num_sensors_front > 6)
    {
        temp_idx_sens_fsl = 1;
    }

    st_dapm_fun_intern_data.num_sensors_front = DAPM_SvcGetSensorCfg(&temp_sensor_cfg_front[0], p_dapm_cfg,
                                                                DAPM_SENSOR_GROUP_CFG_FRONT_ID);
    st_dapm_fun_intern_data.num_sensors_rear  = DAPM_SvcGetSensorCfg(&temp_sensor_cfg_rear[0], p_dapm_cfg,
                                                                DAPM_SENSOR_GROUP_CFG_REAR_ID);
    ret_val = DAPM_SvcIsNumSensorsAccepted(st_dapm_fun_intern_data.num_sensors_rear,
                                           st_dapm_fun_intern_data.num_sensors_front, p_dapm_cfg);


    DAPM_SvcFillVehicleGeometry(&tmp_vehicle_geometry, p_dapm_cfg);

    FILM_GetCfg(&fila_subsystem_cfg);


    if (ret_val != FALSE)
    {
        DAPM_CfgGetFilaCfg(p_film_cfg, p_dapm_cfg, &fila_subsystem_cfg);

        if ((p_dapm_cfg->us_num_sensors.num_sensors_front != 0) && (p_dapm_cfg->us_num_sensors.num_sensors_rear != 0))
        {
            st_dapm_fun_intern_data.is_fila_active = TRUE;
        }
        else
        {
            st_dapm_fun_intern_data.is_fila_active = FALSE;
        }

#   if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
        fila_subsystem_cfg.srem_cfg.front_sens_clear_dist_mm =
            temp_sensor_cfg_front[temp_idx_sens_fsl].pose.p.x + (p_film_cfg->srem_cfg.front_sens_clear_dist_cm * (si16)10);
        temp_si16 = (si16)-((si16)p_film_cfg->srem_cfg.back_sens_clear_dist_cm * 10);
        temp_si16 += temp_sensor_cfg_rear[temp_idx_sens_rsr].pose.p.x;
        fila_subsystem_cfg.srem_cfg.back_sens_clear_dist_mm = temp_si16;
#   endif
        FILM_SetCfg(&fila_subsystem_cfg, &tmp_vehicle_geometry);

        FILM_Init();
        ret_val = (bool_T)(FILM_GetState() == CAPP_STATE_STANDBY);
    }

    return ret_val;
}

/**
 * updates the VDIL subsystem according to the passed mini DAPM input data.
 * \param[in] DAPM_fun_input_S a pointer to a buffer containing the mini DAPMs input data.
 */
static void UpdateFila(const struct DAPM_fun_input_S* const p_fun_input)
{
    struct FILM_input_S film_input;
    GetFilaInput(&film_input, p_fun_input);

#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_FILM_RUNTIME);
#endif
    if (TRUE == st_dapm_fun_intern_data.is_fila_active)
    {
        FILM_Update(&film_input);
    }
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_FILM_RUNTIME);
#endif
}
#endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

#if ((defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))  && (F_DAS_SECTOR_1 == F_DAS_ON))
static u8 CloseDistCornersNum(void){
    u16 temp_distance;
    u8 close_dist_corners_num = 0;
    u8 max_index_side_sect = st_dapm_fun_intern_data.vdi_intern_data.num_side_sect - 1;
    u8 max_index_front_sect = st_dapm_fun_intern_data.vdi_intern_data.num_front_sect - 1;
    u8 max_index_rear_sect = st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect - 1;
    bool_T check_other_sector;
  
    /* first corner*/
    check_other_sector = FALSE;
    if(DAPM_GetSectorDistanceType(1, 0) != DAPM_SDT_UNKNOWN)
    {
        temp_distance = DAPM_GetSectorDistance(1, 0, 0);

        if (temp_distance <= 700)
        {
            close_dist_corners_num ++;
        }
        else
        {
            check_other_sector = TRUE;
        }
    }
    else
    {
        check_other_sector = TRUE;
    }

    if (check_other_sector == TRUE)
    {
        if((DAPM_GetSectorDistanceType(4, max_index_side_sect) != DAPM_SDT_UNKNOWN))
        {
            temp_distance = DAPM_GetSectorDistance(4, max_index_side_sect, 0);

            if (temp_distance <= 700)
            {
                close_dist_corners_num ++;
            }
        }
    }


    /* second corner*/
    check_other_sector = FALSE;

    if(DAPM_GetSectorDistanceType(1, max_index_front_sect) != DAPM_SDT_UNKNOWN)
    {
        temp_distance = DAPM_GetSectorDistance(1, max_index_front_sect, 0);

        if (temp_distance <= 700)
        {
            close_dist_corners_num ++;
        }
        else
        {
            check_other_sector = TRUE;
        }
    }
    else
    {
        check_other_sector = TRUE;
    }
    if (check_other_sector == TRUE)
    {
        if((DAPM_GetSectorDistanceType(3, 0) != DAPM_SDT_UNKNOWN))
        {
            temp_distance = DAPM_GetSectorDistance(3, 0, 0);

            if (temp_distance <= 700)
            {
                close_dist_corners_num ++;
            }
        }
    }

    /* third corner*/
    check_other_sector = FALSE;

    if(DAPM_GetSectorDistanceType(2, max_index_rear_sect) != DAPM_SDT_UNKNOWN)
    {
        temp_distance = DAPM_GetSectorDistance(2, max_index_rear_sect, 0);

        if (temp_distance <= 700)
        {
            close_dist_corners_num ++;
        }
        else
        {
            check_other_sector = TRUE;
        }
    }
    else
    {
        check_other_sector = TRUE;
    }
    if (check_other_sector == TRUE)
    {
        if((DAPM_GetSectorDistanceType(4, 0) != DAPM_SDT_UNKNOWN))
        {
            temp_distance = DAPM_GetSectorDistance(4, 0, 0);

            if (temp_distance <= 700)
            {
                close_dist_corners_num ++;
            }
        }
    }


    /* fourth corner*/
    check_other_sector = FALSE;

    if(DAPM_GetSectorDistanceType(2, 0) != DAPM_SDT_UNKNOWN)
    {
        temp_distance = DAPM_GetSectorDistance(2, 0, 0);

        if (temp_distance <= 700)
        {
            close_dist_corners_num ++;
        }
        else
        {
            check_other_sector = TRUE;

        }
    }
    else
    {
        check_other_sector = TRUE;
    }
    if (check_other_sector == TRUE)
    {
        if((DAPM_GetSectorDistanceType(3, max_index_side_sect) != DAPM_SDT_UNKNOWN))
        {
            temp_distance = DAPM_GetSectorDistance(3, max_index_side_sect, 0);

            if (temp_distance <= 700)
            {
                close_dist_corners_num ++;
            }
        }
    }

    return close_dist_corners_num;
}
#endif

#if (defined(F_DAS_DESTD_BMW_SP25) && (F_DAS_DESTD_BMW_SP25==F_DAS_ON))
#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && (F_DAS_SECTOR_1 == F_DAS_ON))
static bool_T CheckSectorDistForMexpPause(void)
{
    static bool_T reduce_cycles_before_pause = FALSE;

    if (st_dapm_fun_intern_data.is_r_gear_in == FALSE)
    {
        /* Forward direction: check both Front Left and Front Right sector distances < 25cm */
        if (st_dapm_fun_intern_data.vdi_intern_data.num_front_sect > 0U)
        {
            const u8 max_idx_front = (u8)(st_dapm_fun_intern_data.vdi_intern_data.num_front_sect - 1U);
            const u16 dist_front_left_cm  = DAPM_GetSectorDistance(DAPM_SPA_FRONT, 0U, DAPM_DR_CM);
            const u16 dist_front_right_cm = DAPM_GetSectorDistance(DAPM_SPA_FRONT, max_idx_front, DAPM_DR_CM);

            if ((dist_front_left_cm <= 25U) && (dist_front_right_cm <= 25U))
            {
                reduce_cycles_before_pause = TRUE;
            }
            else if ((reduce_cycles_before_pause == TRUE) && (dist_front_left_cm > 30U) && (dist_front_right_cm > 30U))
            {
                reduce_cycles_before_pause = FALSE;
            }
            else
            {
                /* Do nothing */
            }
        }
    }
    else
    {
        /* Backward direction: check both Rear Left and Rear Right sector distances < 25cm */
        if (st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect > 0U)
        {
            const u8 max_idx_rear = (u8)(st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect - 1U);
            const u16 dist_rear_left_cm  = DAPM_GetSectorDistance(DAPM_SPA_REAR, 0U, DAPM_DR_CM);
            const u16 dist_rear_right_cm = DAPM_GetSectorDistance(DAPM_SPA_REAR, max_idx_rear, DAPM_DR_CM);

            if ((dist_rear_left_cm <= 30U) && (dist_rear_right_cm <= 30U))
            {
                reduce_cycles_before_pause = TRUE;
            }
            else if ((reduce_cycles_before_pause == TRUE) && (dist_rear_left_cm > 35U) && (dist_rear_right_cm > 35U))
            {
                reduce_cycles_before_pause = FALSE;
            }
            else
            {
                /* Do nothing */
            }
        }
    }

    return reduce_cycles_before_pause;
}
#endif
#endif

/******************************************************************************/
/*                      Definition of exported functions                      */
/******************************************************************************/
/**
 * initializes all static variables of the DAPM func/map block and all of its integrated subsystems and their
 * sub-modules. This function shall be executed once at system startup.
 * The function will bring DAPM_fun into state #DAPM_STATE_OFF. Afterwards the dapm_fun can be configured using
 * the function #DAPM_FunSetCfg.
 */
void DAPM_FunInit(void)
{
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    u8 temp_slot_info_idx;
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    u8 temp_p4uh_traj_id_idx;
#endif

#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
    DAPM_ClearDcFlags();
#  endif

    (void) memset(&st_dapm_fun_intern_data, 0, sizeof(st_dapm_fun_intern_data));
    st_dapm_fun_intern_data.state_obj.error_code = CAPP_ERR_NONE;
    // Reset the zpy counter
    st_dapm_fun_intern_data.dapm_fun_update_counter = 0U;
    st_dapm_fun_intern_data.driven_way_mm_old = U32_MAX;

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.enable_vocl_clustering = TRUE;
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.cyc_count_vct_out_fun_in_old = U8_MAX;
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.frozen_slot_id = CAPP_NO_SLOT_ID;

    /* special handling of slot_idx */
    for (temp_slot_info_idx = 0; temp_slot_info_idx < FILC_MAX_NUM_SLOTS; temp_slot_info_idx++)
    {
        st_dapm_fun_intern_data.psi[temp_slot_info_idx].slot_id = CAPP_NO_SLOT_ID;
    }
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    st_dapm_fun_intern_data.frozen_trajectory_id = (u8)A_DAS_NUM_TRAINED_TRAJ;
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    VCTC_GetDefaultLatCtrlData(&st_dapm_fun_intern_data.vct_in.lat_ctrl_data);
    VCTC_GetDefaultLotCtrlData(&st_dapm_fun_intern_data.vct_in.lot_ctrl_data);
    st_dapm_fun_intern_data.man_op_data.interrupted = FALSE;
    st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm = 0;
    st_dapm_fun_intern_data.man_op_data.is_transition_requested = FALSE;
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
  st_dapm_fun_intern_data.enable_corrective_steering = TRUE;
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
    VTRM_Reset();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_VTRM_RUNTIME);
#  endif
#endif

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    LFSM_Reset();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_LFSH_RUNTIME);
#  endif
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
    HMIM_Reset();
    st_dapm_fun_intern_data.obj_ptrs.p_hmim_output = HMIM_GetOutputPtr();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_HMIH_RUNTIME);
#  if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_MPVH_RUNTIME);
    RUTM_InitSingle(XRUTM_MPVH_SLOTS_RUNTIME);
    RUTM_InitSingle(XRUTM_MPVH_OBJECTS_RUNTIME);
    RUTM_InitSingle(XRUTM_MPVH_LINES_RUNTIME);
#endif
#if (F_DAS_VISU_OBJECT_CLUSTER == F_DAS_ON)
    RUTM_InitSingle(XRUTM_VOCL_RUNTIME);
    RUTM_InitSingle(XRUTM_VOCL_CURBS_RUNTIME);
    RUTM_InitSingle(XRUTM_VOCL_UNDEF_RUNTIME);
    RUTM_InitSingle(XRUTM_VOCL_WS_RUNTIME);
#endif
#  if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_PSVH_RUNTIME);
#endif
#  if (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_WPVH_RUNTIME);
#endif
#endif/* (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON) */
#endif /* (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON) */

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    GMPM_Reset();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_GMPM_RUNTIME);
    RUTM_InitSingle(XRUTM_RUNTIME_GMPM_UPDATE);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_RES);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_CONV);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_CONV_DRV_TUBE);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_CONV_ACCESS);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_CREATE_MAP);
    RUTM_InitSingle(XRUTM_RUNTIME_GMMF_FEATURE_FILTER);
    RUTM_InitSingle(XRUTM_RUNTIME_P2P);
    RUTM_InitSingle(XRUTM_RUNTIME_AVOID);
    RUTM_InitSingle(XRUTM_RUNTIME_SPLICE);
    RUTM_InitSingle(XRUTM_RUNTIME_OPTIMIZE);
    RUTM_InitSingle(XRUTM_RUNTIME_CAPO);
    RUTM_InitSingle(XRUTM_RUNTIME_ASTAR_SEARCH);
    RUTM_InitSingle(XRUTM_RUNTIME_RS_SEARCH);
    RUTM_InitSingle(XRUTM_RUNTIME_SEC_PLANNING);
    RUTM_InitSingle(XRUTM_RUNTIME_OUTPUT_DETERMINATION);
#  endif
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    COLM_Reset();
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_COLM_RUNTIME);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    st_dapm_fun_intern_data.cola_ptr = COLM_GetOutputPtr();
#endif

#endif /* (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    PFLM_Reset();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_PFLM_RUNTIME);
#  endif
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    TANM_Reset();
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_TANM_RUNTIME);
#endif
    st_dapm_fun_intern_data.tang_obj = TANM_GetGeneralDataPtr();
#endif

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
    THIM_Reset();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_THIM_RUNTIME);
#  endif
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    FILM_Reset();
    st_dapm_fun_intern_data.out_temp_deg = A_DAS_INIT_TEMPERATURE_DEG;
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_FILM_RUNTIME);
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    st_dapm_fun_intern_data.obj_ptrs.fila_fcr_obj = FILM_GetOutputPtr()->p_feature_correction;
    st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj = FILM_GetOutputPtr()->p_parking_slots;
#endif
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    st_dapm_fun_intern_data.obj_ptrs.p_fila_efx_obj = FILM_GetOutputPtr()->p_efex_objects;
#endif

#endif

#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
       st_dapm_fun_intern_data.enable_line_mark_slot_det = TRUE;
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    ResetInternalMoplData();
#if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_MOPM_RUNTIME);
#endif /*F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON*/
    st_dapm_fun_intern_data.obj_ptrs.p_mopl_out = MOPM_GetOutputPtr();
#endif /*F_DAS_MOPL_PLATFORM_1 == F_DAS_ON*/

# if(F_DAS_SECTOR_1 == F_DAS_ON)
    VDIM_Reset();
#   if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_VDIM_RUNTIME);
#   endif
    st_dapm_fun_intern_data.obj_ptrs.p_vdil_out = VDIM_GetOutputPtr();
#endif

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_DAPM_FUN_CORE2_START_WAIT);
#  endif
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    SPOC_Init(&st_dapm_fun_intern_data.zipy2_spoc, A_DAS_ZIPY2_SPOC_SIZE);
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_ZPY1_RUNTIME);
#  endif
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
    st_dapm_fun_intern_data.send_uls_replay_data = TRUE;
    st_dapm_fun_intern_data.send_functional_data = TRUE;
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_InitSingle(XRUTM_ZPY2_RUNTIME);
#  endif
#endif

    /* Init NVM SET Status */
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_trailer.call_cnt = 0;
#endif
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_pmo.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_pmo.call_cnt = 0;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_bda.call_cnt = 0;
#endif
#if  (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_efex.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_efex.call_cnt = 0;
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
    st_dapm_fun_intern_data.nvm_set_p4uhtraj.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_p4uhtraj.call_cnt = 0;

    st_dapm_fun_intern_data.nvm_set_p4uhstat.nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
    st_dapm_fun_intern_data.nvm_set_p4uhstat.call_cnt = 0;

    for(temp_p4uh_traj_id_idx = 0 ; temp_p4uh_traj_id_idx < (u8)A_DAS_NUM_TRAINED_TRAJ ; temp_p4uh_traj_id_idx++)
    {
        st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[temp_p4uh_traj_id_idx].nvm_set_status = DAPM_NVM_SET_NOT_CALLED;
        st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[temp_p4uh_traj_id_idx].call_cnt = 0;
    }

    st_dapm_fun_intern_data.nvm_p4uh_traj_id = 0;
    st_dapm_fun_intern_data.invalid_traj_id_call_cnt = 0;
    st_dapm_fun_intern_data.current_traj_id_displayed = 0;
#endif

#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 0;
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
#  ifdef DESTD_BMW_USS_UCAP
    st_dapm_fun_intern_data.enable_rear_warning = TRUE;
#  endif /* DESTD_BMW_USS_UCAP */
#endif /* (F_DAS_SECTOR_1 == F_DAS_ON) */
}


/**
 * executes all cyclic subsystem update tasks of the map/func block.
 * \param[in] fun_input a pointer to a buffer holding the input data for this mini-DAPM.
 * \requirements
 * \req{SwDD_DAPM, 462}
 * \req{SwDD_DAPM, 464}
 * \req{SwDD_DAPM, 466}
 * \req{SwDD_DAPM, 473}
 * \req{SwDD_DAPM, 474}
 * \req{SwDD_DAPM, 475}
 * \req{SwDD_DAPM, 477}
 * \req{SwDD_DAPM, 485}
 * \req{SwDD_DAPM, 486}
 * \req{SwDD_DAPM, 494}
 * \req{SwDD_DAPM, 493}
 * \req{SwDD_DAPM, 492}
 * \req{SwDD_DAPM, 491}
 * \req{SwDD_DAPM, 490}
 * \verification
 * \vsoft
 */
void DAPM_FunUpdate(const struct DAPM_fun_input_S *fun_input)
{
    bool_T shutdown;
    u8 temp_idx;

    struct DAPM_state_data_S fun_submodule_states[DAPM_FUN_ML_MASTER_CNT];

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    struct LFSM_input_S lfsm_input;
    (void) memset(&lfsm_input, 0, sizeof(lfsm_input));
#endif

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    st_dapm_fun_intern_data.fun_update_timestamp_2us = XDAPM_GetSystemTime2Us();
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    st_dapm_fun_intern_data.odoc_output = *fun_input->odoc_output;
#endif

    (void) memset(fun_submodule_states, 0, sizeof(fun_submodule_states));
    XDAPM_FUN_ERRT(fun_input != NULL, ERRT_ASSERT);

    for (temp_idx = 0; temp_idx < DAPM_FUN_ML_MASTER_CNT; temp_idx++)
    {
        fun_submodule_states[temp_idx].error_code = CAPP_ERR_NONE;
    }
    /* Reset all data that goes from lsms to objd */
    (void) memset(&st_dapm_fun_intern_data.lsms_out_obj_in, 0, sizeof(st_dapm_fun_intern_data.lsms_out_obj_in));

#  if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) && (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON))
    /* reset uls timestamp measurement in case of no ff reception */
    st_dapm_fun_intern_data.vct_in.uls_meas_timestamp_2us = OBJC_GetLastUlsInputTimestamp2us();
#  endif

    /* reset safety flags */
    st_dapm_fun_intern_data.state_obj.safety_flag = FALSE;

    /* SM_DAPM_Block_Communication_Delay (SM_64) */
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.cyc_count_vct_out_fun_in_old == fun_input->vct_in->cycle_counter)
    {
        st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
    st_dapm_fun_intern_data.cyc_count_vct_out_fun_in_old = fun_input->vct_in->cycle_counter;
#endif

    /* safety check for inputs  */
#if (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON)
    if (FALSE == DAPM_SvcVehInSafetyCheck(fun_input->veh_in, &(fun_input->odot_ext_in->common_input)))
#elif (F_DAS_ODOMETRY_1 == F_DAS_ON)
    if (FALSE == DAPM_SvcVehInSafetyCheck(fun_input->veh_in, &(fun_input->odot_in->common_input)))
#else
    /* no check */
#endif
    {
        st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
    if (OBJC_HasMapBeenCleared() != FALSE)
    {
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.requests.reset_slots = TRUE;
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.requests.init_colm = TRUE;
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.requests.init_pflm = TRUE;
#  endif

#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON )
        MEXP_Init(); 
#  endif
    }
#endif
    /* Update internal trailer attached info */
    if ((FALSE != fun_input->veh_in->is_trailer_attached) &&
            (FALSE != fun_input->veh_in->is_trailer_attached_valid))
    {
        st_dapm_fun_intern_data.is_trailer_attached = TRUE;
    }
    else
    {
        st_dapm_fun_intern_data.is_trailer_attached = FALSE;
    }
        shutdown = UpdateDapmFunState(fun_input->update_info.goto_shutdown);
    if ( !((shutdown == TRUE) || (fun_input->update_info.goto_shutdown == TRUE)) )
    {
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
            struct VTRM_input_S vtrm_input;
#  if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
            struct VTRC_me_slam_input_S me_slam_input;
            struct VTRC_me_slam_output_S me_slam_output;
#  endif
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
            (void) memset(&vtrm_input, 0, sizeof(vtrm_input));
#endif
            UpdatePreDeps(fun_input);
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) || (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
            DAPM_UpdateArticulatedVehicleData(fun_input);
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            UpdateCtrlSystemActive(fun_input);
#endif

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
            XDAPM_RxMeSlamInput(&me_slam_input);

#  if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
            st_dapm_fun_intern_data.zpy_me_slam_input = me_slam_input;
#  endif
#endif

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
            vtrm_input.p_me_slam_input = NULL;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            vtrm_input.max_dist_bda_v1_mm = st_dapm_fun_intern_data.bda_max_odom_rec_dist_mm;
            vtrm_input.bda_rec_direction = st_dapm_fun_intern_data.bda_options.bda_rec_direction;
            vtrm_input.enable_stroke_optimization = st_dapm_fun_intern_data.bda_options.enable_stroke_optimization;

#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
            vtrm_input.max_dist_bda_v2_mm = st_dapm_fun_intern_data.bda_options.max_path_length_mm;
            vtrm_input.bda_version = st_dapm_fun_intern_data.bda_options.version;
            vtrm_input.bda_avoidance_enabled = st_dapm_fun_intern_data.bda_options.avoidance_enabled;
#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
            vtrm_input.road_inclination_angle_si16f = fun_input->veh_in->road_inclination_angle_si16f;
            vtrm_input.are_mirrors_folded = fun_input->veh_in->are_mirrors_folded;
            vtrm_input.frozen_traj_id = VTRC_NO_TRAJ_ID;
            vtrm_input.drv_direct = fun_input->odoc_output->driving_dir;

#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            vtrm_input.p4uh_loc_mode = st_dapm_fun_intern_data.p4uhome_loc_mode;

            if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME)
            {
                PFLC_GetRemainPathLength(&vtrm_input.p4uh_replay_remaining_dist_mm);

                /* always provide the basic P4UH replay data */
                vtrm_input.frozen_traj_id = st_dapm_fun_intern_data.frozen_trajectory_id;
                vtrm_input.drive_to_start = st_dapm_fun_intern_data.drive_to_start;

                /* Handle path blockage abort logic */
                struct GL2D_point_S dts_colliding_point;
                vtrm_input.is_path_blocked_by_stat_point = PFLC_GetCollidingPointDTS(&dts_colliding_point);
                vtrm_input.dts_colliding_point = dts_colliding_point;
                vtrm_input.is_blockage_abort_p4uh = (DAPM_OAR_PATH_BLOCKED == DAPM_GetOperationAbortReason());

                vtrm_input.is_deviation_abort_p4uh =
                        ((DAPM_OAR_LAT_CONTROL_LAG == DAPM_GetOperationAbortReason()) ||
                         (DAPM_OAR_EXP_CONTOUR_DEVIATION == DAPM_GetOperationAbortReason()));

                if (st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_way_points->path_id != 255U)
                {
#    if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
                    if (st_dapm_fun_intern_data.vtrm_output.primary_path_data.path_planning_mode != CAPP_PLAN_MODE_NONE)
                    {
                        /* GMPS is in use -> take from GMPS */
                        vtrm_input.wp_id_on_target_path =
                                st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.wp_id_closest_to_vehicle;
                    }
                    else
#    endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */
                    {
                        /* GMPS is not in use -> take from PFLW */
                        vtrm_input.wp_id_on_target_path = PFLC_GetClosestWpId();
                    }
                }
            }
#  endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW)
            {
#    if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
                if (st_dapm_fun_intern_data.man_op_data.extern_slam_me_active)
                {
                    vtrm_input.frozen_traj_id = VTRC_EXT_SLAM_ID;
                    vtrm_input.wp_id_on_target_path = PFLC_GetClosestWpId();
                    vtrm_input.p_me_slam_input = &me_slam_input;
                }
                else
#    endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
                if (st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set)
                {
                    vtrm_input.frozen_traj_id = VTRC_EXT_TRAJ_ID;
                    vtrm_input.wp_id_on_target_path = PFLC_GetClosestWpId();
                }
                else
                {
                    vtrm_input.frozen_traj_id = VTRC_BDA_TRJ_ID;
                    vtrm_input.is_deviation_abort_bda =
                            ((DAPM_OAR_LAT_CONTROL_LAG == DAPM_GetOperationAbortReason()) ||
                             (DAPM_OAR_EXP_CONTOUR_DEVIATION == DAPM_GetOperationAbortReason()));

                    if (st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_way_points->path_id != 255U)
                    {
#    if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
                        if (st_dapm_fun_intern_data.vtrm_output.primary_path_data.path_planning_mode != CAPP_PLAN_MODE_NONE)
                        {
                            /* GMPS is in use -> take from GMPS */
                            vtrm_input.wp_id_on_target_path =
                                    st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.wp_id_closest_to_vehicle;
                        }
                        else
#    endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1  == F_DAS_ON) */
                        {
                            /* GMPS is not in use -> take from PFLW */
                            vtrm_input.wp_id_on_target_path = PFLC_GetClosestWpId();
                        }
                    }
                }
            }
#  endif
#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
            if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_UNDO_EXPLORATION)
            {
                vtrm_input.frozen_traj_id = VTRC_UNDO_EXPL_TRJ_ID;
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
                vtrm_input.wp_id_on_target_path = PFLC_GetClosestWpId();
#  endif
            }
#  endif

#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))

            struct VTRC_slam_input_S slam_input;

#    if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
            {

                /* retrieve output data from vslam */
                XDAPM_RxVslamInput(&slam_input.vslam_input);

                VTRM_Vslam1HandleRxMsg(&slam_input,
                                       &fun_input->odoc_output->veh_pos_si32);
            }
#    endif /* (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */

#    if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#      if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            {
                /* retrieve output data from vslam */
                XDAPM_RxVslamP4uhInput(&slam_input.vslam_p4uh_localizations,
                                       &slam_input.vslam_p4uh_recording,
                                       &slam_input.vslam_p4uh_status);

                VTRM_Vslam2HandleP4uhRxMsg(&slam_input,
                                           &fun_input->odoc_output->veh_pos_si32);
            }
#      endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#      if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            {

                /* retrieve output data from vslam */
                XDAPM_RxVslamBdaInput(&slam_input.vslam_bda_localization,
                                      &slam_input.vslam_bda_recording,
                                      &slam_input.vslam_bda_status);

                VTRM_Vslam2HandleBdaRxMsg(&slam_input,
                                          &fun_input->odoc_output->veh_pos_si32);
            }
#      endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#    endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

            vtrm_input.p_slam_input = &slam_input;

#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */

#  if (F_DAS_WAYPOINTS_VISUALIZER_1  == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
            vtrm_input.p_hmi_traj_output = &st_dapm_fun_intern_data.man_op_data.trajectory_in;
            vtrm_input.hmi_mode = st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode;
            vtrm_input.req_p4uh_path_id = st_dapm_fun_intern_data.man_op_data.pathId;
#  endif /* (F_DAS_WAYPOINTS_VISUALIZER_1  == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)*/

#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
            vtrm_input.p_park_slots_obj = st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj;
#  endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
            fillVtrmInputFromGmpm(&vtrm_input.primary_path,
                                  &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data);
            fillVtrmInputFromGmpm(&vtrm_input.secondary_path,
                                  &st_dapm_fun_intern_data.gmpm_output.secondary_path_output_data);
            vtrm_input.is_current_segment_optimized = GMPM_IsMovingOnOptimizationSegment();
#  endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

            vtrm_input.odom_reliable = fun_input->odoc_output->is_reliable;
            vtrm_input.p_veh_pos_si32 = &fun_input->odoc_output->veh_pos_si32;
            vtrm_input.veh_velocity_100thkmh = fun_input->odoc_output->veh_speed_100thkph;
            vtrm_input.veh_wheel_ang_front_u16f = fun_input->odoc_output->front_wheel_angle_u16f;
            vtrm_input.is_standstill = fun_input->odoc_output->fast_standstill;
            
            vtrm_input.vehicle_height_mm = fun_input->odoc_output->extended_pos.z_mm;

#  if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
            vtrm_input.veh_wheel_ang_rear_u16f = fun_input->odoc_common_input->rear_axle_angle.angle_si16f;
#  else
            vtrm_input.veh_wheel_ang_rear_u16f = 0;
#  endif

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
#    if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && \
        ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || \
        (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)))
            if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_ADVANCED_EXPLORATION)
            {
                vtrm_input.is_exploration_active = TRUE;
            }
            else
#    endif
            if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_EXPLORATION_MODE)
            {
                vtrm_input.is_exploration_active = TRUE;
            }
            else
            {
                vtrm_input.is_exploration_active = FALSE;
            }
#  endif

#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
            if(st_dapm_fun_intern_data.obj_ptrs.p_hmim_output->p_map_slots != NULL)
            {
                vtrm_input.p_mapview_slots = st_dapm_fun_intern_data.obj_ptrs.p_hmim_output->p_map_slots;
            }
#endif

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_VTRM_RUNTIME);
#  endif
            VTRM_Update(&vtrm_input, &st_dapm_fun_intern_data.vtrm_output);

#  if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
            {
                VTRM_Vslam1HandleTxMsg(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_cmd);

                XDAPM_TxVslamOutput(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_cmd);
            }
#  endif /*(F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */
#  if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#    if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            {
                VTRM_Vslam2HandleP4uhTxMsg(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_p4uh_cmd,
                                           &fun_input->odoc_output->veh_pos_si32);

                XDAPM_TxVslamP4uhOutput(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_p4uh_cmd);
            }
#    endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            {
                VTRM_Vslam2HandleBdaTxMsg(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_bda_cmd,
                                          &fun_input->odoc_output->veh_pos_si32);

                XDAPM_TxVslamBdaOutput(&st_dapm_fun_intern_data.vtrm_output.slam_output.vslam_bda_cmd);
            }
#    endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_VTRM_RUNTIME);
#  endif

#  if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
            (void)memset(&me_slam_output, 0, sizeof(me_slam_output));
            XDAPM_TxMeSlamOutput(&me_slam_output);

#    if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
            st_dapm_fun_intern_data.zpy_me_slam_output = me_slam_output;
#    endif
#  endif
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
            /*
             * GMPM primary path inputs
             */
            fillGmpmInputFromVtrm(&st_dapm_fun_intern_data.gmpm_input.primary_path_data,
                                  &st_dapm_fun_intern_data.vtrm_output.primary_path_data);
            /*
             * GMPM secondary path inputs
             */
            fillGmpmInputFromVtrm(&st_dapm_fun_intern_data.gmpm_input.secondary_path_data,
                                  &st_dapm_fun_intern_data.vtrm_output.secondary_path_data);
            /*
             * GMPS path independent inputs
             */
            st_dapm_fun_intern_data.gmpm_input.road_inclination_angle_si16f = fun_input->veh_in->road_inclination_angle_si16f;
            st_dapm_fun_intern_data.gmpm_input.odom_data = fun_input->odoc_output;
            st_dapm_fun_intern_data.gmpm_input.is_rear_axle_steering_available = fun_input->veh_in->is_rear_axle_ctrl_available;
            st_dapm_fun_intern_data.gmpm_input.next_stroke_requested = PFLC_IsReadyForStrokeChange();
            st_dapm_fun_intern_data.gmpm_input.p_virtual_obstacles = st_dapm_fun_intern_data.vtrm_output.p_p4uh_virt_obst;
            st_dapm_fun_intern_data.gmpm_input.are_mirrors_folded = fun_input->veh_in->are_mirrors_folded;


            /*
             * GMPS outputs, will be getted from GMPM_Update
             */
            st_dapm_fun_intern_data.ptf = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.path;
            st_dapm_fun_intern_data.p_ptf_elevation = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.elevations;
            st_dapm_fun_intern_data.p_ptf_parking_levels = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.parking_levels;
            st_dapm_fun_intern_data.p_wp_types = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.wp_types;
            st_dapm_fun_intern_data.p_wp_states = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.wp_states;
            st_dapm_fun_intern_data.p_action_points = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.action_points;

    #  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_GMPM_RUNTIME);
    #  endif
            GMPM_UpdateFilteredStaticMapPoints(&st_dapm_fun_intern_data.gmpm_input);

#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)

    #  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_GMPM_RUNTIME);
    #  endif

            gmpm_dc_is_gmpm_data_ready_tsk0 = TRUE;
#  else
            GMPM_Update(&st_dapm_fun_intern_data.gmpm_input, &st_dapm_fun_intern_data.gmpm_output);
    #  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_GMPM_RUNTIME);
    #  endif
#  endif /*(F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)*/

            if (st_dapm_fun_intern_data.gmpm_input.primary_path_data.p_path->path_frame_array.max_num_way_points == 0)
            {
                st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.path.path_frame_array.num_way_points = 0;
            }

            st_dapm_fun_intern_data.p_last_wp_id_on_sliding_window = &st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.last_wp_id_on_sliding_window;
            
#  else /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */
            st_dapm_fun_intern_data.ptf = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_way_points;
            st_dapm_fun_intern_data.p_ptf_elevation = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_elevations;
            st_dapm_fun_intern_data.p_wp_states = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_wp_states;
            st_dapm_fun_intern_data.p_action_points = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_action_points;
            st_dapm_fun_intern_data.p_wp_types = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_wp_types;
            st_dapm_fun_intern_data.p_last_wp_id_on_sliding_window = &st_dapm_fun_intern_data.vtrm_output.primary_path_data.last_wp_id_on_sliding_window;
#  endif /* (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON) */

            st_dapm_fun_intern_data.ptf_full = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_way_points_full;
            st_dapm_fun_intern_data.p_ptf_elevation_full = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_elevations_full;
            st_dapm_fun_intern_data.p_ptf_parking_levels_full = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_parking_levels_full;
            st_dapm_fun_intern_data.p_action_points_full = st_dapm_fun_intern_data.vtrm_output.primary_path_data.p_action_points_full;

#endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        UpdateFila(fun_input);
        if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
        {
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
        }
        shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            if ((st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
                && (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE))
            {
                CheckCommonAbort(fun_input);
            }
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
            UpdateMopl(fun_input);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
            UpdateCola(fun_input);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
            UpdateTang(fun_input);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
            UpdateThia(fun_input);
            DAPM_ThaGetOperationState(&st_dapm_fun_intern_data.dapm_thi_obj);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
            UpdateVdil(fun_input);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)

            lfsm_input.park_ctrl_data.frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
            lfsm_input.park_ctrl_data.frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
            lfsm_input.park_slots_obj = st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj;

            if((st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ACTIVE) ||
               (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_PARKING_ADJUST) ||
               (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_STEER_TO_TARGET) ||
               (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_FINISHING) ||
               (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_ABORTING)
              )
            {
                lfsm_input.maneuver_info.operation_state = LFSM_OS_MANEUVER_ACTIVE;
            }
            else if (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_WAIT_ACTIVATION)
            {
                lfsm_input.maneuver_info.operation_state = LFSM_OS_WAIT_ACTIVATION;
            }
            else if (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_WAIT_DEACTIVATION)
            {
                lfsm_input.maneuver_info.operation_state = LFSM_OS_DEACTIVATION;
            }
            else
            {
                lfsm_input.maneuver_info.operation_state = LFSM_OS_NO_MANEUVER_ACTIVE;
            }
# if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            if (st_dapm_fun_intern_data.man_op_data.active_maneuver == DAPM_AM_PARK_IN)
            {
                lfsm_input.maneuver_info.active_maneuver = LFSM_AM_PARK_IN;
            }
            else
            {
                lfsm_input.maneuver_info.active_maneuver = LFSM_AM_NO_PARK_IN;
            }
# endif
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_LFSH_RUNTIME);
#  endif
            LFSM_Update(&lfsm_input);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_LFSH_RUNTIME);
#  endif
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StartMeasurement(XRUTM_HMIH_RUNTIME);
#  endif
            UpdateHmih(fun_input);
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_HMIH_RUNTIME);
#  endif
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif

#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
    if (st_dapm_fun_intern_data.state_obj.state != DAPM_STATE_UPDATING)
    {
        DAPM_StopWait();
    }
    else
    {
# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_DAPM_FUN_CORE1_END_WAIT);
# endif

        DAPM_FunFinishTask1AndReturn();

# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
        RUTM_StartMeasurement(XRUTM_DAPM_FUN_CORE1_END_WAIT);
# endif
    }
#  endif

#if ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) && (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)

    if (st_dapm_fun_intern_data.gmpm_input.primary_path_data.p_path->path_frame_array.max_num_way_points == 0)
    {
        st_dapm_fun_intern_data.gmpm_output.primary_path_output_data.path.path_frame_array.num_way_points = 0;
    }
#  endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            UpdatePflw(fun_input);
            if (~(st_dapm_fun_intern_data.man_op_data.operation_state_neg) != (u32)st_dapm_fun_intern_data.man_op_data.operation_state)
            {
                st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            }
            shutdown |= UpdateDapmFunState(fun_input->update_info.goto_shutdown);
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

            if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
            {
                UpdatePost(fun_input);
            }

            if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
            {
                UpdateLsmsOutObjIn(fun_input);
            }

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            st_dapm_fun_intern_data.vct_in.is_data_valid =
                (bool_T)(st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING);
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
            st_dapm_fun_intern_data.uls_in.is_data_valid =
                (bool_T)(st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING);
#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
        if ((st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_collision_mm == SI16_MIN) ||
            (st_dapm_fun_intern_data.vct_in.lot_ctrl_data.dist_to_stop_mm == SI16_MIN))
        {
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
#endif
    }
    GenerateFunDevIds();
#if ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    CopyZpyFunInput(fun_input);
#endif

    
    if (shutdown != FALSE)
    {
        DAPM_FunInit();
    }
#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
    st_dapm_fun_intern_data.curr_gps_pos = fun_input->veh_in->gps_data.pos;
    st_dapm_fun_intern_data.curr_gps_pos_is_valid = fun_input->veh_in->gps_data.valid;
#endif
    /* SM_DAPM_Block_Communication_Delay (SM_64) */
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    st_dapm_fun_intern_data.vct_in.cycle_counter++;
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
    st_dapm_fun_intern_data.uls_in.cycle_counter++;
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
    if (fun_input->odoc_output->sw_fault_detected != FALSE)
    {
        st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
    }
#endif

    if (DAPM_SvcUpdateSafetyFlag(&(st_dapm_fun_intern_data.state_obj),
                                fun_submodule_states, DAPM_FUN_ML_MASTER_CNT) != FALSE)
    {
        st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
    if(LFSM_IsSafetyFaultDetected() == TRUE)
    {
        st_dapm_fun_intern_data.state_obj.error_code_fusa = LFSM_GetErrorFuSa();
    }
    else
    {
        st_dapm_fun_intern_data.state_obj.error_code_fusa = CAPP_FSERR_NONE;
    }
#endif
    st_dapm_fun_intern_data.dapm_fun_update_counter += 1U;
}

/**
 * configures the dapm_fun map/func block. If configuration was accepted DAPM_fun will be in state
 * #DAPM_STATE_STANDBY afterwards, otherwise it will go into #DAPM_STATE_ERROR.
 * \param[in] dapm_cfg a pointer to a buffer containing the common DAPM configuration.
 * \param[in] odom_cfg a pointer to a buffer containing the ODOT configuration.
 * \param[in] objm_cfg a pointer to a buffer containing the OBJD configuration.
 * \param[in] film_cfg a pointer to a buffer containing the FILA configuration.
 * \param[in] mopm_cfg a pointer to a buffer containing the MOPL configuration.
 * \param[in] colm_cfg a pointer to a buffer containing the COLA configuration.
 * \param[in] vdim_cfg a pointer to a buffer containing the VDIL configuration.
 * \return \li \c TRUE if the passed configuration was accepted, \li \c FALSE otherwise.
 */
bool_T DAPM_FunSetCfg(
    const struct DAPM_dapm_cfg_S *dapm_cfg,
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    const struct DAPM_film_cfg_S *film_cfg,
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    const struct DAPM_mopm_cfg_S *mopm_cfg,
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    const struct DAPM_colm_cfg_S *colm_cfg,
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    const struct DAPM_vdim_cfg_S *vdim_cfg,
#endif
    const struct DAPM_odom_cfg_S *odom_cfg
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    ,const struct DAPM_gmpm_cfg_S *gmpm_cfg
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    ,const struct DAPM_TANM_cfg_S *tanm_cfg
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    ,const struct DAPM_pflw_cfg_S *const p_pflw_cfg
#endif
    )
{
    bool_T ret_val = TRUE;

    XDAPM_FUN_ERRT(dapm_cfg != NULL, ERRT_ASSERT);
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
    XDAPM_FUN_ERRT(film_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    XDAPM_FUN_ERRT(mopm_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
    XDAPM_FUN_ERRT(colm_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_SECTOR_1 == F_DAS_ON)
    XDAPM_FUN_ERRT(vdim_cfg != NULL, ERRT_ASSERT);
#endif
    XDAPM_FUN_ERRT(odom_cfg != NULL, ERRT_ASSERT);
#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    XDAPM_FUN_ERRT(gmpm_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
    XDAPM_FUN_ERRT(tanm_cfg != NULL, ERRT_ASSERT);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    XDAPM_FUN_ERRT(p_pflw_cfg != NULL, ERRT_ASSERT);
#endif

    st_dapm_fun_intern_data.clear_dist_mm    = dapm_cfg->clear_dist_mm;
    st_dapm_fun_intern_data.vehicle_lenth_mm = dapm_cfg->vehicle_cfg.length_mm;

#if ((F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) && (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON))
    st_dapm_fun_intern_data.angle_corr_instance.max_wheel_angle_u16f = dapm_cfg->vehicle_cfg.max_wheel_angle_front_u16f;
#endif

#if (F_DAS_LONGI_PROFILE_2 == F_DAS_ON)
    /*special handling for lot_ctrl_mode_freedrive and longitudinal_ctrl_mode, the value is contained
     * as configuration in dapm but it is passed to the submodule mopm and cola as input at each update*/
    st_dapm_fun_intern_data.man_op_data.lot_ctrl_mode_freedrive =
            (enum VCTC_lot_ctrl_mode_E) dapm_cfg->lot_ctrl_mode_freedrive;
#endif
    if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_OFF)
    {
#if (F_DAS_ERRT_1 == F_DAS_ON)
        if (DAPM_SvcInitializeErrt(&st_dapm_fun_intern_data.errt_data,
            (enum ERRT_error_handle_level_E)dapm_cfg->errt_error_level_thresh) == FALSE)
        {
            ret_val = FALSE;
        }
#endif

#if (F_DAS_KOOL_1 == F_DAS_ON)
        st_dapm_fun_intern_data.enable_kool_bm = dapm_cfg->enable_kool;
#endif

#if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct GMPM_cfg_S gmps_subsystem_cfg;
            struct CAPP_vehicle_geometry_S veh_geo_for_gmpm;

            GMPM_GetCfg(&gmps_subsystem_cfg);

            DAPM_CfgGetGmpsCfg(gmpm_cfg, dapm_cfg, &gmps_subsystem_cfg);

            GMPM_SetCfg(&gmps_subsystem_cfg);

            DAPM_SvcFillVehicleGeometry(&veh_geo_for_gmpm, dapm_cfg);
            GMPM_SetVehicleConfig(&veh_geo_for_gmpm);

            GMPM_Init();
            ret_val = (GMPM_GetState() == CAPP_STATE_STANDBY);
        }
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            ret_val = InitFila(dapm_cfg, film_cfg);
        }
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
        if (ret_val != FALSE)
        {

            struct CAPP_vehicle_geometry_S veh_geo_for_colm;
            DAPM_SvcFillVehicleGeometry(&veh_geo_for_colm, dapm_cfg);
            COLM_SetVehicleCfg(&veh_geo_for_colm);

            struct COLM_cfg_S cola_subsystem_cfg;
            COLM_GetCfg(&cola_subsystem_cfg);
            DAPM_CfgGetColaCfg(colm_cfg, dapm_cfg, &cola_subsystem_cfg);
            COLM_SetCfg(&cola_subsystem_cfg);
            COLM_Init();

            ret_val = (bool_T) (COLM_GetState() == CAPP_STATE_STANDBY);
        }
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct PFLM_config_S pflw_subsystem_cfg;
            struct CAPP_vehicle_geometry_S veh_geo;

            PFLM_GetModuleParameters(&pflw_subsystem_cfg);

            DAPM_CfgGetPflwCfg(p_pflw_cfg,
                               dapm_cfg,
#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
                               colm_cfg,
#  endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */
                               &pflw_subsystem_cfg);

            PFLM_SetModuleParameters(&pflw_subsystem_cfg);

            DAPM_SvcFillVehicleGeometry(&veh_geo, dapm_cfg);
            PFLM_SetVehicleGeo(&veh_geo);

            PFLM_Init();
            ret_val = (PFLM_GetState() == CAPP_STATE_STANDBY);
        }
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            ret_val = InitMopl(dapm_cfg,mopm_cfg);
        }
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct CAPP_vehicle_geometry_S temp_vehicle_cfg;
            DAPM_SvcFillVehicleGeometry(&temp_vehicle_cfg, dapm_cfg);
            TANM_SetVehGeometry(&temp_vehicle_cfg);

            struct TANM_cfg_S tang_subsystem_cfg;
            TANM_GetCfg(&tang_subsystem_cfg);
            DAPM_CfgGetTangCfg(tanm_cfg, dapm_cfg, &tang_subsystem_cfg);
            TANM_SetCfg(&tang_subsystem_cfg);

            TANM_Init();

            st_dapm_fun_intern_data.target_hitch_angle_u16f = 0U;
            st_dapm_fun_intern_data.is_tba_straight_mode = FALSE;
            st_dapm_fun_intern_data.enable_forward_corrective_steering = FALSE;

            ret_val = (bool_T)(CAPP_STATE_STANDBY == TANM_GetState());
        }
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */
#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct THIM_cfg_S tmp_cfg;
            struct CAPP_vehicle_geometry_S temp_vehicle_cfg;
            bool_T ret_val = TRUE;

            DAPM_SvcFillVehicleGeometry(&temp_vehicle_cfg, dapm_cfg);
            THIM_SetVehGeometry(&temp_vehicle_cfg);

            THIM_GetCfg(&tmp_cfg);
            tmp_cfg.vehicle_towball_pos.x = -(temp_vehicle_cfg.rear_axle_to_rear_mm + temp_vehicle_cfg.trailer_hitch_length_mm);
            THIM_SetCfg(&tmp_cfg);

            THIM_Init();
            ret_val = (bool_T)(THIM_GetState() == CAPP_STATE_STANDBY);
        }
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            ret_val = InitVdil(dapm_cfg,vdim_cfg,
#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
            colm_cfg,
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
            mopm_cfg->safety_dist_cfg.reduce_upa_collision_area_cm);
#  else
            0);
#  endif
        }
#endif


#if (F_DAS_FUSA_SG2_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct LFSM_cfg_S temp_config_lfsm;
            struct CAPP_vehicle_geometry_S veh_geo_for_lfsm;

            LFSM_GetCfg(&temp_config_lfsm);
            /* TODO Add LFSH Configuration Parameters mapping when they're requested.
             * Right now, Module will depend on its own default values.
             */
            LFSM_SetCfg(&temp_config_lfsm);

            DAPM_SvcFillVehicleGeometry(&veh_geo_for_lfsm, dapm_cfg);
            LFSM_SetVehicleCfg(&veh_geo_for_lfsm);

            LFSM_Init();

            ret_val = (LFSM_GetState() == CAPP_STATE_STANDBY);
        }
#endif

#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
        if (ret_val != FALSE)
        {
            struct HMIM_cfg_S hmih_subsystem_cfg;
#   if ((F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON) || (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON))
            DAPM_CfgGetHmihCfg(film_cfg, dapm_cfg, &hmih_subsystem_cfg);
#   endif
            HMIM_SetCfg(&hmih_subsystem_cfg);
            HMIM_Init();

            ret_val = (HMIM_GetState() == CAPP_STATE_STANDBY);
        }
#endif

        if (ret_val != FALSE)
        {
#if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
            struct VTRM_cfg_S vtrm_subsystem_cfg;

            /* get config structure filled with default values */
            VTRM_GetConfig(&vtrm_subsystem_cfg);

            DAPM_CfgGetVtrmCfg(
# if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
                gmpm_cfg,
# endif /*(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/
                dapm_cfg, &vtrm_subsystem_cfg);


            VTRM_SetConfig(&vtrm_subsystem_cfg);
            VTRM_Init();

#  if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)))
            st_dapm_fun_intern_data.bda_options.version = VTRM_BDA_VERSION_2;
            st_dapm_fun_intern_data.bda_options.bda_rec_direction = dapm_cfg->path_follow_cfg.bda_rec_direction;
            st_dapm_fun_intern_data.bda_options.enable_stroke_optimization = TRUE;
#  endif /* ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))) */

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) 
            st_dapm_fun_intern_data.bda_options.bda_rec_direction = dapm_cfg->path_follow_cfg.bda_rec_direction;
            st_dapm_fun_intern_data.bda_options.enable_stroke_optimization = TRUE;
#  endif /* ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#endif /* (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON) */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
            st_dapm_fun_intern_data.man_op_data.max_way_behind_hint_dm = dapm_cfg->max_way_behind_hint_dm;
            st_dapm_fun_intern_data.man_op_data.max_dr_dist_at_act_mm = (u16) dapm_cfg->max_dr_dist_at_act_cm * 10;
            st_dapm_fun_intern_data.man_op_data.enable_movement_blockage_abort = (bool_T) dapm_cfg->enable_movement_blockage_abort;
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            st_dapm_fun_intern_data.max_replay_dist_without_loc_mm = (u32) dapm_cfg->replay_dist_without_loc_m * 1000;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
            st_dapm_fun_intern_data.is_veh_lot_ctrl_parking = dapm_cfg->lot_ctrl_mode_parking;
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
            st_dapm_fun_intern_data.is_veh_lot_ctrl_expo = dapm_cfg->lot_ctrl_mode_exploration;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
            st_dapm_fun_intern_data.is_veh_lot_ctrl_path_follow = dapm_cfg->lot_ctrl_mode_path_follow;

            st_dapm_fun_intern_data.bda_max_odom_rec_dist_mm = (u32) dapm_cfg->max_dist_bda_odom_m * 1000;
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
            st_dapm_fun_intern_data.bda_options.max_path_length_mm = (u32) dapm_cfg->max_dist_bda_slam_m * 1000U;
#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
            st_dapm_fun_intern_data.is_veh_lot_ctrl_p4uh = dapm_cfg->lot_ctrl_mode_p4uh;
#endif
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
            st_dapm_fun_intern_data.is_veh_lot_ctrl_trailer_ass = dapm_cfg->lot_ctrl_mode_trailer_assist;
#endif

            st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_STANDBY;
            st_dapm_fun_intern_data.state_obj.error_code = CAPP_ERR_NONE;
            st_dapm_fun_intern_data.state_obj.safety_flag = FALSE;
            XDAPM_FUN_ERRT(FALSE, ERRT_INFO);
        }
        else
        {
            st_dapm_fun_intern_data.state_obj.state = DAPM_STATE_ERROR;
            st_dapm_fun_intern_data.state_obj.error_code = CAPP_ERR_CFG_FAILED;
            st_dapm_fun_intern_data.state_obj.safety_flag = TRUE;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        ret_val = FALSE;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    /*Init the intern or external odometry output, can be done only during or after DAPM_FunSetCfg*/

    return ret_val;
}

/**
 * returns all output objects of the dapm_fun block for the integration layer.
 *
 * \param[out] vct_out specifies the address to a pointer to be filled with the pointer to the
 *                      dapm_fun_out_vct_in output object.
 * \param[out] uls_output specifies the address to a pointer to be filled with the pointer to the
 *                      dapm_fun_out_uls_in output object.
 */
void DAPM_FunGetOutputObjPtrs(
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
        const struct VCTC_lat_lot_ctrl_input_S **vct_out
#endif
#if ((F_DAS_VCTL_PLATFORM_1 == F_DAS_ON) && (F_DAS_ULS_1 == F_DAS_ON))
        ,
#endif
#if   (F_DAS_ULS_1 == F_DAS_ON)
        const struct DAPM_fun_out_uls_in_S **uls_output
#endif
        )
{
#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
    *vct_out = &st_dapm_fun_intern_data.vct_in;
#endif
#if (F_DAS_ULS_1 == F_DAS_ON)
    *uls_output = &st_dapm_fun_intern_data.uls_in;
#endif
}

/**
 * returns the address to the state object for the integration layer.
 * \return a pointer to the state object.
 */
const struct DAPM_state_data_S *DAPM_FunGetStateData(void)
{
    return &st_dapm_fun_intern_data.state_obj;
}



#if (F_DAS_ERRT_1 == F_DAS_ON)
/**
 * is called by the subsystems integrated by the map functional block to insert an error trace log entry into
 * ERRTs error trace buffer.
 * \param[in] expr specifies the expected condition when fulfilled (== \c TRUE) to not insert an error.
 * \param[in] level the criticality of the error occured.
 * \param[in] p_filename the file location where the presence of this error is checked
 * \param[in] line the line of code location within the file where the presence of this error is checked
 */
void DAPM_FunErrtTrigger(bool_T expr, enum ERRT_error_type_E level, const u8 *p_filename, const u16 line)
{
    ERRT_Trigger(&st_dapm_fun_intern_data.errt_data.errt_instance, expr, level, p_filename, line);
#  if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
    ERRT_Trigger(&st_dapm_fun_intern_data.errt_data.errt_instance_zpy, expr, level, p_filename, line);
#  endif
}
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * sets the actual active Slot search mode. See #DAPM_slot_search_mode_E for a description of possible slot searching modes.
 * In case the system rejected the maneuver mode an error trace log is thrown.
 *
 * \param[in] slot_search_mode the desired search mode.
 *
 */
void DAPM_SetSlotSearchMode(enum DAPM_slot_search_mode_E slot_search_mode)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetSlotSearchMode);
#endif
    /* park mode shall only changed if operation state is freedrive */
    if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PARKING)
            && (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_UNDO_PARKING))
    {
        st_dapm_fun_intern_data.man_op_data.slot_search_mode = slot_search_mode;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * returns the current active slot search mode.
 * \return the current active slot search mode.
 */
enum DAPM_slot_search_mode_E DAPM_GetSlotSearchMode(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSlotSearchMode);
#endif
    return st_dapm_fun_intern_data.man_op_data.slot_search_mode;
}

/**
 * returns the status result of the last attempt to activate a maneuver using one of the interfaces
 * like #DAPM_ActivateParkIn etc.
 *
 * \return the result of the last activation attempt
 */
enum DAPM_activation_status_E DAPM_GetActivateManeuverStatus(u8* p_activation_status_counter)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetActivateManeuverStatus);
#endif
    XDAPM_FUN_ERRT(p_activation_status_counter != NULL, ERRT_ASSERT);
    st_dapm_fun_intern_data.act_status_counter++;
    *p_activation_status_counter = st_dapm_fun_intern_data.act_status_counter;

    return st_dapm_fun_intern_data.man_act_status;
}
/**
 * requests an abort of an active park maneuver.
 * \requirements
 * \req{SwDD_DAPM, 423}
 * \req{SwDD_DAPM, 425}
 * \verification
 * \vsoft
 */

void DAPM_AbortManeuver(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_AbortManeuver);
#endif
    XDAPM_FUN_ERRT(st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE, ERRT_HIGH);

    if (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE)
    {
        if (st_dapm_fun_intern_data.man_op_data.operation_state != CAPP_OS_WAIT_DEACTIVATION)
        {
            st_dapm_fun_intern_data.man_op_data.requests.abort_maneuver = TRUE;
        }
    }
}
/**
 * requests to finish for any active maneuver.
 */
void DAPM_FinishManeuver(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_FinishManeuver);
#endif
    if (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_FREEDRIVE)
    {
        st_dapm_fun_intern_data.external_finish_req = TRUE;
    }
}
/**
 * returns the current active maneuver.
 * \return the current active maneuver.
 */
enum DAPM_active_maneuver_E DAPM_GetActiveManeuver(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetActiveManeuver);
#endif
    return st_dapm_fun_intern_data.man_op_data.active_maneuver;
}
/**
 * requests to interrupt any active maneuver after detecting the driver's hands on the steering wheel only if not in DAPM_AO_FREEDRIVE.
 */
void DAPM_InterruptManeuver(u16 stopping_distance_mm, bool_T is_transition)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_InterruptManeuver);
#endif
    if(DAPM_AO_FREEDRIVE != st_dapm_fun_intern_data.man_op_data.active_operator)
    {
        st_dapm_fun_intern_data.man_op_data.interrupted = TRUE;
        st_dapm_fun_intern_data.man_op_data.interrupt_stopping_dist_mm = stopping_distance_mm;
        st_dapm_fun_intern_data.man_op_data.is_transition_requested = is_transition;
    }
}
/**
 * requests to resume the previously active maneuver that was interrupted after detecting the driver's hands on the steering wheel only if not in DAPM_AO_FREEDRIVE.
 */
void DAPM_ResumeManeuver(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResumeManeuver);
#endif
    if((DAPM_AO_FREEDRIVE != st_dapm_fun_intern_data.man_op_data.active_operator) &&
       (CAPP_OS_INTERRUPTED == st_dapm_fun_intern_data.man_op_data.operation_state))
    {
        st_dapm_fun_intern_data.man_op_data.interrupted = FALSE;
    }

    if((DAPM_AO_FREEDRIVE != st_dapm_fun_intern_data.man_op_data.active_operator) &&
       (CAPP_OS_PAUSE == st_dapm_fun_intern_data.man_op_data.operation_state))
    {
        st_dapm_fun_intern_data.man_op_data.external_resume_req = TRUE;
    }
}
#endif
#if (F_DAS_P4U_HOME_1 == F_DAS_ON) && (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * activates home zone trajectory path following. Before this interface can activate the home zone trajectory
 * path following, the following conditions must be fulfilled:
 * \li a trajectory must be recorded using the interface #DAPM_StartPark4UHomeRecord if the trajectory recording
 * shall start and #DAPM_StopPark4UHomeRecord if the recording shall end.
 * \li the trajectory data needs to be retrieved from the DAS system by using the interface
 * #DAPM_GetNvmWritePark4UHomeData and needs to be re-supplied by using the interface #DAPM_SetNvmReadP4uHomeData
 * \li re-localization must be executed once. To trigger the execution of the relocalization the application has
 * to call #DAPM_SetManeuverMode(DAPM_MM_P4U_HOME).
 * \li an optional path to the target trajectory is planned by the system if the car is positioned off the path.
 * This is done internally and the completion of this process can be checked by using the interface
 * #DAPM_GetPark4UHomePreProcStatus.
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 * \param[in] longitudinal_ctrl_mode the longitudinal control mode which shall be active during active maneuver.
 * \requirements
 * \req{SwDD_DAPM, 409}
 * \req{SwDD_DAPM, 414}
 * \req{SwDD_DAPM, 407}
 * \verification
 * \vsoft
 */
void DAPM_ActivatePark4UHome(u8 trajectory_id, bool_T drive_to_start)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivatePark4UHome);
#endif
    struct VTRC_p4uh_traj_status_S ts;
    ts = DAPM_GetPark4UHomeTrajStatus(trajectory_id);

    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_P4UHOME) &&
            ((!drive_to_start && (ts.status_drive_to_traj_end == VTRC_LOC_STATUS_PATH_FOUND)) ||
                    (drive_to_start && (ts.status_drive_to_traj_start == VTRC_LOC_STATUS_PATH_FOUND))) &&
                    (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_P4UHOME;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_P4UHOME;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.frozen_trajectory_id = trajectory_id;
        st_dapm_fun_intern_data.drive_to_start = drive_to_start;
#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
        /* ULS freespace will not be applied on points closer than the specified distance */
        st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 80;
#endif
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if ((F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && ((F_DAS_PARK_PARA_BW_2 == F_DAS_ON) ||\
(F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) ||\
(F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)))
/**
 * activates parking in.
 *
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 * \param[in] slot_id the id of the slot to park-in to.
 * \param[in] strategy specifies the maneuver strategy how to park-in.
 * \param[in] forced_goal_alignment specifies if the goal alignment shall be forced or not.
 * \param[in] allow_drive_to_pos_ok specifies if the maneuver first shall drive to posok before the
 * actual parking maneuver will be executed.
 */
void DAPM_ActivateParkIn(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
        enum FILC_psl_forced_goal_align_x_E forced_goal_alignment, bool_T allow_drive_to_pos_ok)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateParkIn);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_PI) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_act_status =
                CheckActivateParking(slot_id, strategy, allow_drive_to_pos_ok);
        if (st_dapm_fun_intern_data.man_act_status == DAPM_AS_REQ_ACCEPTED)
        {
            st_dapm_fun_intern_data.man_op_data.forced_goal_alignment = forced_goal_alignment;
            st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_PARK_IN;
        }
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if  (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && ((F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) || (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) ||\
     (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON))
/**
 * activates parking out. The determining of parking out slots usually takes a little time, thus this interface sets
 * the maneuver activation status result to  #DAPM_AS_REQ_REJECTED if the slot scanning has not finished yet.
 *
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 * \param[in] slot_id the id of the slot to park out to.
 * \param[in] strategy specifies the maneuver strategy how to parkout.
 * undo maneuver.
 */
void DAPM_ActivateParkOut(u8 slot_id, enum CAPP_maneuver_strategy_E strategy, enum CAPP_park_out_mode_E park_out_mode)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateParkOut);
#endif
    bool_T tmp_parkout_slots_scanned = FALSE;

    tmp_parkout_slots_scanned = DAPM_AreParkOutSlotsScanned();

    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if (FALSE != IsTrailerAttached())
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }

    else if (tmp_parkout_slots_scanned == FALSE)
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    else if (((park_out_mode == CAPP_MM_PO_POSITION_ANGLE_SET) || (park_out_mode == CAPP_MM_PO_ANGLE_ANGLE_SET)) &&
         (((slot_id != st_dapm_fun_intern_data.proposed_park_out_data.out_slot_id) &&
           (slot_id != st_dapm_fun_intern_data.proposed_park_out_data.side_inverted_out_slot_id))
          || (strategy != st_dapm_fun_intern_data.proposed_park_out_data.out_maneuver)))
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
#endif

    else if (st_dapm_fun_intern_data.man_op_data.slot_search_mode == DAPM_SSM_POUT)
    {
        st_dapm_fun_intern_data.man_act_status = CheckActivateParking(slot_id, strategy, FALSE);
        if(st_dapm_fun_intern_data.man_act_status ==  DAPM_AS_REQ_ACCEPTED)
        {
           st_dapm_fun_intern_data.man_op_data.parkout_mode = park_out_mode;
           st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_PARK_OUT;
        }
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * reports the application if an undo-slot and and undo maneuver strategy is determined by the DAS system.
 *
 * \return \li \c TRUE if an undo-slot and undo-maneuver strategy is determined by the system, \li \c FALSE otherwise.
 */
bool_T DAPM_IsUndoPossible(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsUndoPossible);
#endif
    return st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_undo_data->is_undo_available;
}

/**
 * activates undo parking. Undo parking is possible if an undo slot and an undo maneuver strategy
 * could be determined by the system, otherwise the request is rejected. The application can use  #DAPM_IsUndoPossible
 * to determine this availability.
 *
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 */
void DAPM_ActivateUndoParking(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateUndoParking);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_undo_data->is_undo_available != FALSE) &&
            (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_UNDO_PARKING) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_UNDO_PARKING;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_UNDO_PARKING;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_op_data.frozen_slot_id =
                st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_undo_data->slot_id;
        st_dapm_fun_intern_data.man_op_data.frozen_ms = st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_undo_data->maneuver;

        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void DAPM_ActivateExploration(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateExploration);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_EXPLORATION_MODE) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_EXPLORATION_MODE;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_EXPLORATION_MODE;

        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
        /* ULS freespace will not be applied on points closer than the specified distance */
        st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 80;
#endif
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && (F_DAS_EXPLORATION_MODE_2==F_DAS_ON))
void DAPM_ActivateUndoExploration(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateUndoExploration);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_UNDO_EXPLORATION) &&
            (DAPM_IsUndoExplorationPossible() == TRUE) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_UNDO_EXPLORATION;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_UNDO_EXPLORATION;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set = FALSE;
#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.extern_slam_me_active = FALSE;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
        /* ULS freespace will not be applied on points closer than the specified distance */
        st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 80;
#endif

    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }

}

bool_T DAPM_IsUndoExplorationPossible(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsUndoExplorationPossible);
#endif
    u32 undo_dist = 0;
    bool_T ret_val = FALSE;

    undo_dist = VTRM_CalculateDistanceFromStartPosition();
    
    if(undo_dist > 500)
    {
        ret_val = TRUE;
    }
    else
    {
        ret_val = FALSE;
    }

    return ret_val;
}
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * activates the path following maneuver based on an external path which needs to be provided by the application
 * before-hand using the interface #DAPM_SetExternPathForPathFollow. The maneuver will drive this provided
 * path.
 *
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 * \param[in] is_vehicle_on_path specifies if the vehicle is currently located on the path.
 */
void DAPM_ActivatePathFollowOnExtPath(bool_T is_vehicle_on_path)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivatePathFollowOnExtPath);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set != FALSE) &&
            (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PATH_FOLLOW) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }

}

#  if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
/**
 * activates the path following maneuver. The path is internally recorded in background all the time.
 * The maneuver will re-drive this recorded path in reverse order.
 *
 * The application shall use #DAPM_GetActivateManeuverStatus to check for the activation status.
 */
void DAPM_ActivateBackDriveAssist(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateBackDriveAssist);
#endif  
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PATH_FOLLOW) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set = FALSE;
#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.extern_slam_me_active = FALSE;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#  endif
#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && \
     ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || \
     (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)))
/**
 * The function is called to activate advanced exploration mode which by default activates the exploration mode
 * at the beginning until we have a 1 step PosOk for Front/Rear slots then we switch the operator from exploration mode
 * to parking mode.
 * After that if the (DTH is less than 50cm) OR
 * (DTC is less than 40cm and most critical feature not equal to COLC_VIRTUAL_OBSTACLE)
 * we switch back again to exploration mode to avoid multiple planning steps.
 */
void DAPM_ActivateAdvancedExploration(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateAdvancedExploration);
#endif  
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if ((st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_EXPLORATION_MODE) &&
            (FALSE == IsTrailerAttached()))
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_EXPLORATION_MODE;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_ADVANCED_EXPLORATION;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.frozen_ms = CAPP_MS_EXP;
#if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
        /* ULS freespace will not be applied on points closer than the specified distance */
        st_dapm_fun_intern_data.non_uls_low_obj_fs_distance_cm = 80;
#endif
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
/**
 * \brief Enabler for Active Steering Collision Prevention EUF.
 *
 * \param[in] enable Flag to enable or disable the EUF.
 * \return Returns command acknowledgment validity.
 */
bool_T DAPM_EnableCorrectiveSteering(bool_T enable)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnableCorrectiveSteering);
#endif
    bool_T ret_val = FALSE;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if(st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE)
    {
       st_dapm_fun_intern_data.enable_corrective_steering = enable;
       ret_val = TRUE;
    }
    else
    {
        ret_val = FALSE;
    }
#  endif /* (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) */

    return ret_val;
}
#endif /* (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * returns the DAS systems activation request wish to external steering system.
 * \return \li \c TRUE if DAS wants to activate the external steering system, \li \c FALSE otherwise.
 */
bool_T DAPM_IsLatCtrlRequired(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsLatCtrlRequired);
#endif
    return st_dapm_fun_intern_data.man_op_data.req_lat_ctrl_active;
}

/**
 * returns the DAS systems activation request wish to external brake system.
 * \return \li \c TRUE if DAS wants to activate the external brake system, \li \c FALSE otherwise.
 */
bool_T DAPM_IsLotCtrlRequired(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsLotCtrlRequired);
#endif
    return st_dapm_fun_intern_data.man_op_data.req_lot_ctrl_active;
}

/**
 * returns the control system active flag for the whole system including involved external brake
 * and steering control units.
 * \return \li \c TRUE if the control system is active, \li \c FALSE otherwise.
 * \requirements
 * \req{SwDD_DAPM, 438}
 * \req{SwDD_DAPM, 439}
 * \req{SwDD_DAPM, 440}
 * \verification
 * \vsoft
 */
bool_T DAPM_IsCtrlSystemActiveAsReq(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsCtrlSystemActiveAsReq);
#endif
    return st_dapm_fun_intern_data.man_op_data.is_ctrl_sys_active;
}

/**
 * returns current engaged longitudinal control mode.
 * \return the current engaged longitudinal control mode
 */
enum VCTC_lot_ctrl_mode_E DAPM_GetLotCtrlMode(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetLotCtrlMode);
#endif
    return st_dapm_fun_intern_data.vct_in.lot_ctrl_data.ctrl_mode;
}

/**
 * returns the current maneuver operation state.
 * \return the current maneuver operation state.
 * \requirements
 * \req{SwDD_DAPM, 389}
 * \req{SwDD_DAPM, 390}
 * \req{SwDD_DAPM, 392}
 * \req{SwDD_DAPM, 393}
 * \req{SwDD_DAPM, 394}
 * \req{SwDD_DAPM, 395}
 * \verification
 * \vsoft
 */
enum CAPP_operation_state_E DAPM_GetOperationState(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetOperationState);
#endif
    return st_dapm_fun_intern_data.man_op_data.operation_state;
}

/**
 * returns the current active operator.
 * \return the current active operator.
 */
enum DAPM_active_operator_E DAPM_GetActiveOperator(void)
{
    return st_dapm_fun_intern_data.man_op_data.active_operator;
}

/**
 * returns the abort reason for an aborted driving maneuver.
 * \return the abort reason for the aborted maneuver.
 */
enum DAPM_operation_abort_reason_E DAPM_GetOperationAbortReason(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetOperationAbortReason);
#endif
    return st_dapm_fun_intern_data.man_op_data.operation_abort_reason;
}

/**
 * \return \li \c TRUE if Rear AXLE control is required, \li \c FALSE otherwise.
 */
bool_T DAPM_IsRearAxleCtrlRequired(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsRearAxleCtrlRequired);
#endif
    return st_dapm_fun_intern_data.man_op_data.req_rear_axle_ctrl;
}
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * requests a reset of all parking slots and the slot detection. If parking is active the request
 * will be ignored and an error trace log entry is thrown.
 * Sets the flags to request a reset of slots and a reset of the slot detection. The reset itself
 * is done in the FILA update cycle.
 *
 * \return \li \c TRUE if reset request of slots was accepted, \li \c FALSE otherwise.
 */
void DAPM_ResetSlotsAndMeasurement(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetSlotsAndMeasurement);
#endif
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE)
    {
        /* flags are read and cleared in FILA cyclic function and in FILM_Init */
        st_dapm_fun_intern_data.man_op_data.requests.reset_slots = TRUE;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
#  else
    /* flags are read and cleared in FILA cyclic function and in FILM_Init */
    st_dapm_fun_intern_data.man_op_data.requests.reset_slots = TRUE;
#  endif
}
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * returns the park slot information for all slots found by the system for a given spatial allocation.
 *
 * The information is returned by a constant pointer to an internal DAPM array. The slot information within this array
 * is sorted in longitudal direction, i.e. the nearest (or youngest) slot will always be found at index 0. There will
 * be up to num_results entries in the array.
 *
 * \param[in] spat the spatial allocation for which the slots shall be returned.
 * \param[out] num_results the number of slots found at the given spatial allocation.
 *
 * \return a pointer to the DAPM park slot information array containing up to num_results valid entries.
 */
const struct DAPM_park_slot_info_S *DAPM_GetParkSlotInfo(enum CAPP_spatial_alloc_E spat, u8 *num_results)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetParkSlotInfo);
#endif
    const struct DAPM_park_slot_info_S *ret_val = NULL;
    XDAPM_FUN_ERRT(num_results != NULL, ERRT_ASSERT);
    *num_results = 0;
    if (spat == CAPP_SPA_LEFT)
    {
        ret_val = &st_dapm_fun_intern_data.psi[0];
        *num_results = st_dapm_fun_intern_data.num_psi_found_left;
    }
    else if (spat == CAPP_SPA_RIGHT)
    {
        ret_val = &st_dapm_fun_intern_data.psi[A_DAS_NUM_SLOTS_SIDE];
        *num_results = st_dapm_fun_intern_data.num_psi_found_right;
    }
    else if (spat == CAPP_SPA_FRONT)
    {
#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
        ret_val = &st_dapm_fun_intern_data.psi[FILC_MAX_NUM_SLOTS - 1];
        *num_results = st_dapm_fun_intern_data.num_psi_found_front;
#  endif
    }
    else if (spat == CAPP_SPA_REAR)
    {
#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
        ret_val = &st_dapm_fun_intern_data.psi[FILC_MAX_NUM_SLOTS - 1];
        *num_results = st_dapm_fun_intern_data.num_psi_found_rear;
#  endif
    }
    else
    {
        *num_results = 0;
        /* unsupported spatial allocation */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return ret_val;
}

/**
 * retrieves the park slot information for the currently frozen slot.
 * \param[out] psi the buffer, allocated by the application where the park slot information shall be stored to.
 * \return \li \c TRUE if the returned information is valid, \li \c FALSE otherwise.
 */
bool_T DAPM_GetFrozenParkSlotInfo(struct DAPM_park_slot_info_S *psi)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetFrozenParkSlotInfo);
#endif
    u8 i;
    bool_T ret_val = FALSE;
    XDAPM_FUN_ERRT(psi != NULL, ERRT_ASSERT);
    (void) memset(psi, 0, sizeof(*psi));
    psi->slot_id = CAPP_NO_SLOT_ID;
    struct CAPP_parking_slot_S slot_loc;

    if (FALSE != FILC_PslGetFrozenSlot(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj, &slot_loc))
    {
        for ( i = 0; i < FILC_MAX_NUM_SLOTS; i++ )
        {
            if( st_dapm_fun_intern_data.psi[i].slot_id == slot_loc.id )
            {
                *psi = st_dapm_fun_intern_data.psi[i];
                ret_val = TRUE;
                break;
            }
        }
        XDAPM_FUN_ERRT(psi->slot_id != CAPP_NO_SLOT_ID, ERRT_HIGH);
    }
    return ret_val;
}

/**
 * returns the slot id and maneuver strategy for the slot that is currently frozen, as set
 * by the application.
 * \param[out] frozen_slot_id the slot id of the currently frozen slot.
 * \param[out] frozen_ms the maneuver strategy of the currently frozen slot.
 */
void DAPM_GetFreezeInfo(u8 *frozen_slot_id, enum CAPP_maneuver_strategy_E *frozen_ms)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetFreezeInfo);
#endif
    XDAPM_FUN_ERRT(frozen_slot_id != NULL, ERRT_ASSERT);
    *frozen_slot_id = st_dapm_fun_intern_data.man_op_data.frozen_slot_id;
    *frozen_ms = st_dapm_fun_intern_data.man_op_data.frozen_ms;
}

/**
 * returns the vehicle position and goal position in slot coordinates.
 * \param[out] p_pt_veh a pointer to a buffer to be filled with the vehicle position data.
 * \param[out] p_pt_goal a pointer to a buffer to be filled with the goal position data.
 *
 * \return \li \c TRUE if a slot has been frozen and the returned positions are valid, \li \c FALSE otherwise.
 */
bool_T DAPM_GetVehicleAndGoalPosition(struct GL2D_frame_S *p_pt_veh, struct GL2D_frame_S *p_pt_goal)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetVehicleAndGoalPosition);
#endif
    bool_T func_ret_val = FALSE;
    struct FILC_psl_goal_output_S p_goal_output;
    struct CAPP_parking_slot_S slot_loc;

    XDAPM_FUN_ERRT(p_pt_veh != NULL, ERRT_ASSERT);
    XDAPM_FUN_ERRT(p_pt_goal != NULL, ERRT_ASSERT);

    if ((st_dapm_fun_intern_data.man_op_data.frozen_slot_id != CAPP_NO_SLOT_ID) &&
        (st_dapm_fun_intern_data.man_op_data.frozen_ms != CAPP_MS_UNKNOWN))
    {
        if (FILC_PslGetSlotById(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
            st_dapm_fun_intern_data.man_op_data.frozen_slot_id, &slot_loc) != FALSE)
        {
            p_pt_veh->p = slot_loc.car_to_slot_mm.coord_mm;
            p_pt_veh->ang_u16f = slot_loc.car_to_slot_mm.theta_u16f;

            if (FILC_PslGetGoalFrame(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
                                     &p_goal_output,
                                     slot_loc.id,
                                     st_dapm_fun_intern_data.man_op_data.frozen_ms) != FALSE)
            {
                *p_pt_goal = p_goal_output.goal_frame.frame;
                func_ret_val = TRUE;
            }
        }
    }

    return func_ret_val;
}
#endif

#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
/**
 * returns the current active manuever pause reason.
 *
 * \return the current active manuever pause reason \ref CAPP_pause_reason_E.
 */
enum CAPP_pause_reason_E DAPM_GetPauseReason(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPauseReason);
#endif
    enum CAPP_pause_reason_E ret_pause_reason = CAPP_PR_NONE;

    if ((st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_PAUSE) ||
            (st_dapm_fun_intern_data.man_op_data.operation_state == CAPP_OS_INTERRUPTED))
    {
        switch (st_dapm_fun_intern_data.man_op_data.active_operator)
        {
#  if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
        case DAPM_AO_EXPLORATION_MODE:
        {
            ret_pause_reason = COLC_ExpGetPauseReason(st_dapm_fun_intern_data.cola_ptr->p_exp_data);
        }
        break;
#  endif /* (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) */
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
        case DAPM_AO_PATH_FOLLOW:
        case DAPM_AO_P4UHOME:
        case DAPM_AO_UNDO_EXPLORATION:
        {
            ret_pause_reason = PFLC_GetPauseReason();
        }
        break;
#  endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
        case DAPM_AO_PARKING:
        {
            ret_pause_reason = MOPC_GetPauseReason(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data);
        }
        break;
#  endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */
        default:
            ret_pause_reason = CAPP_PR_STA_OBSTACLE_BLOCKING;
            break;
        }
    }

    return ret_pause_reason;
}
#endif /* (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * @brief Retrieves action points for the path to follow.
 *
 * @param[out] p_action_points Array to store the retrieved action points.
 * @param[out] p_num_points Pointer to store the number of valid action points retrieved.
 * @param[in] num_max_points Maximum number of action points that can be stored in the output array.
 * @pre `p_action_points` and `p_num_points` must be valid non-null pointers.
 * @post `*p_num_points` will contain the number of valid action points written to `p_action_points`.
 */
void DAPM_GetActionPoints(struct CAPP_action_point_output_S p_action_points[],
                          u8* p_num_points,
                          const u8 num_max_points)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetActionPoints);
#endif
    if ((p_action_points != NULL) && (p_num_points != NULL))
    {
        if ((DAPM_AO_P4UHOME == st_dapm_fun_intern_data.man_op_data.active_operator) ||
            (DAPM_AO_PATH_FOLLOW == st_dapm_fun_intern_data.man_op_data.active_operator) ||
            (DAPM_AO_UNDO_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_operator))
        {
            PFLC_GetActionPoints(p_action_points, p_num_points, num_max_points);
        }
        else
        {
            *p_num_points = 0U;
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
}
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
u16 DAPM_GetActiveManeuverTrajectory(struct GL2D_frame32_S* a_frames)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetActiveManeuverTrajectory);
#endif
    u16 num_wps = 0U;

    if (a_frames != NULL)
    {
        if ((DAPM_AO_P4UHOME == st_dapm_fun_intern_data.man_op_data.active_operator) ||
            (DAPM_AO_PATH_FOLLOW == st_dapm_fun_intern_data.man_op_data.active_operator) ||
            (DAPM_AO_UNDO_EXPLORATION == st_dapm_fun_intern_data.man_op_data.active_operator))
        {
            PFLC_GetRemainPathToFollowData(&(a_frames[0]),
                                           NULL,
                                           NULL,
                                           &num_wps,
                                           NULL,
                                           NULL,
                                           NULL,
                                           NULL);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return num_wps;
}
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
/**
 * returns the driven distance during last exploration mode maneuver.
 * \return the driven distance in mm.
 */
u32 DAPM_GetExplorationDrivenDistMm(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetExplorationDrivenDistMm);
#endif
    return st_dapm_fun_intern_data.expl_driven_dist_mm;
}
/**
 * returns the straight distance for forward and backward direction
 * @param[out] dist_fwd pointer to the straight distance in forward direction
 * @param[out] dist_bwd pointer to the straight distance in backward direction
 */
void DAPM_GetExpStraightDistances(si16* dist_fwd, si16* dist_bwd)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetExpStraightDistances);
#endif
    COLC_ExpGetStraightDistances(st_dapm_fun_intern_data.cola_ptr->p_exp_data, dist_fwd, dist_bwd);
}
#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
/**
 * \brief Gets mirror folding request to know if mirrors need to be folded/unfolded or no action is needed.
 * \return mirror folding request \ref CAPP_mirror_folding_request_E
 *
 */
enum CAPP_mirror_folding_request_E DAPM_GetMirrorFoldingRequest(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetMirrorFoldingRequest);
#endif
    enum CAPP_mirror_folding_request_E mirror_folding_request;

    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    case DAPM_AO_EXPLORATION_MODE:
        mirror_folding_request = COLC_ExpGetMirrorFoldingRequest(st_dapm_fun_intern_data.cola_ptr->p_exp_data);
        break;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    case DAPM_AO_PATH_FOLLOW:
    case DAPM_AO_P4UHOME:
    case DAPM_AO_UNDO_EXPLORATION:
        mirror_folding_request = PFLC_GetMirrorFoldingRequest();
        break;
#endif
    default:
        mirror_folding_request = CAPP_MFR_NO_ACTION;
        break;
    }

    return mirror_folding_request;
}
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * sets a path to follow for the maneuver which can be activated using the interface #DAPM_ActivatePathFollowOnExtPath.
 *
 * \param[in] p_path_to_follow an external path to follow during active external path follow maneuver.
 */
void DAPM_SetExternPathForPathFollow(const struct CAPP_waypoint_path_S *p_path_to_follow)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetExternPathForPathFollow);
#endif
    XDAPM_FUN_ERRT(p_path_to_follow != NULL, ERRT_ASSERT);
    st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set = TRUE;

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
    st_dapm_fun_intern_data.man_op_data.extern_slam_me_active = FALSE;
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */

    VTRM_SetExternalPath(p_path_to_follow);
}
#endif

/**
 * returns the reverse gear information as received by the DAS input signals.
 * \return \li \c TRUE if the reverse gear is engaged, \li \c FALSE otherwise.
 */
bool_T DAPM_IsReverseGearIn(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsReverseGearIn);
#endif
    return st_dapm_fun_intern_data.is_r_gear_in;
}


#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
/**
 * Set the nvm data for PMO and stores these data into the psl_obj
 *
 * This function is only to be called at startup once the data is read from NVM (not to be called during active parking)
 * This function is only to be called when FILA state is STANDBY or UPDATING
 *
 * Attention: This is an asynchronous service function and not thread save
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmPropParkOutData(const u8* byte_array, const u32 byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmPropParkOutData);
#endif
    bool_T is_data_valid = FALSE;
    bool_T result = FALSE;
    struct FILC_psl_pout_nvm_data_S pout_nvm_data;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_FILC_PSL_POUT_NVM_DATA_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&pout_nvm_data, 0, sizeof(pout_nvm_data));
            (void) SERL_DAS_DecodeStruct_FILC_psl_pout_nvm_data_S(byte_array,
                    byte_array_length,
                    &pout_nvm_data);

            if (pout_nvm_data.enc_crc_16b == pout_nvm_data.dec_crc_16b)
            {
                st_dapm_fun_intern_data.proposed_park_out_data = pout_nvm_data.park_out_nvm_data;
                FILM_SetNvmReadParkOutData(&pout_nvm_data.park_out_nvm_data);
                result = TRUE;
                st_dapm_fun_intern_data.nvm_set_pmo.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_pmo.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_pmo.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_fun_intern_data.nvm_set_pmo.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_fun_intern_data.nvm_set_pmo.call_cnt++;

    return result;
}

/**
 * provides the proposed park-out data to be stored in NVM.
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_FILC_PSL_POUT_NVM_DATA_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving
 *
 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *                Whether FILA has returned TRUE during shutdown or
 *                with flag write_proposed_park_out_data after successful manevuer.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                neither FILA nor flag #write_proposed_park_out_data returned TRUE.
 *         \li \c FALSE if the state of the main DAPM module is not in updating state
 */
bool_T DAPM_GetNvmPropParkOutData(u8* byte_array, u32* byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmPropParkOutData);
#endif
    bool_T result = FALSE;
    struct FILC_psl_pout_nvm_data_S pout_nvm_data;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
            if(*byte_array_length >= SERL_DAS_FILC_PSL_POUT_NVM_DATA_S_SIZE)
            {
                (void) memset(&pout_nvm_data, 0, sizeof(pout_nvm_data));
                result = FILC_PslGetNvmWriteParkOutData(st_dapm_fun_intern_data.obj_ptrs.fila_psl_obj,
                                                         &(pout_nvm_data.park_out_nvm_data));

                if((TRUE == result) &&
                        ((TRUE == st_dapm_fun_intern_data.write_proposed_park_out_data)
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
                                ||
                                (DAPM_SSM_SHUTDOWN == st_dapm_fun_intern_data.man_op_data.slot_search_mode)
#endif
                                ))
                {
                    *byte_array_length = SERL_DAS_EncodeStruct_FILC_psl_pout_nvm_data_S(byte_array,
                            *byte_array_length,
                            &pout_nvm_data);
                    result = TRUE;
                }
                else
                {
                    result = FALSE;
                }

                st_dapm_fun_intern_data.write_proposed_park_out_data = FALSE;
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}
#endif /* (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */




/** Start section trailer assist interfaces */

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)

/**
 *  \brief DAPM_SetTrailerCouplerPosition sets the trailer coupler position
 */
void DAPM_SetTrailerCouplerPosition(const struct OBJC_cam_hitchcoupler_pos_S *p_tcp_pos)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetTrailerCouplerPosition);
#endif
    XDAPM_FUN_ERRT(p_tcp_pos != NULL, ERRT_ASSERT);
    if (p_tcp_pos != NULL) {
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.docking_point.x = 
        p_tcp_pos->payload.position_2d.x_mm;
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.docking_point.y = 
        p_tcp_pos->payload.position_2d.y_mm;
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.is_docking_point_measured_valid = TRUE;
    }
}

void DAPM_SetTrailerOrientation(u16 trailer_orientation)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetTrailerOrientation);
#endif
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.orientation_u16f = trailer_orientation;
}
void DAPM_SetCVHitchUnderCoupler(bool_T cv_hitch_under_coupler)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetCVHitchUnderCoupler);
#endif
    st_dapm_fun_intern_data.articulated_veh.is_hitch_under_coupler = cv_hitch_under_coupler;

}
/**
 *  \brief DAPM_ResetTrailerCouplerPosition resets the trailer coupler position to default values
 */
void DAPM_ResetTrailerCouplerPosition(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetTrailerCouplerPosition);
#endif
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.docking_point.x = 0;
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.docking_point.y = 0;
    st_dapm_fun_intern_data.articulated_veh.trailer_vehicle_unit.orientation_u16f = 0;
    st_dapm_fun_intern_data.articulated_veh.is_hitch_under_coupler = FALSE;

}

/**
 *  \brief DAPM_ActivateTrailerHitching ractivates THIA on user request
 */
void DAPM_ActivateTrailerHitching(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateTrailerHitching);
#endif
    bool_T result = FALSE;

    result = DAPM_IsTrailerHitchingActivatable();

    if(result && (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_TRAILER_HITCHING))
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_TRAILER_HITCHING;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_TRAILER_HITCHING;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}

/**
 *  \brief DAPM_ThaGetOperationState extacts thia module operation state and operation abort reason
 */
void DAPM_ThaGetOperationState(struct DAPM_thi_output_obj_S* p_dapm_thi_obj)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ThaGetOperationState);
#endif
    p_dapm_thi_obj->current_operation_state = THIM_GetOperationState();
    p_dapm_thi_obj->operation_abort_reason = THIM_GetAbortReason();
}

/**
 * \brief DAPM_GetTrailerHitchingDataPtr
 * \return
 */
struct THIC_general_data_S* DAPM_GetTrailerHitchingDataPtr(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTrailerHitchingDataPtr);
#endif
    return &st_dapm_fun_intern_data.thim_output;
}

/**
 * \brief DAPM_IsTrailerHitchingActivatable Returns if trailer hitching is activatable or not
 *
 * \return bool
 */
bool_T DAPM_IsTrailerHitchingActivatable(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsTrailerHitchingActivatable);
#endif
    bool_T ret_val = FALSE;

    ret_val = THIC_IsManeuverActivatable(&st_dapm_fun_intern_data.thim_output);

    return ret_val;
}
#endif /* (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
void DAPM_ActivateTrailerBacking(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateTrailerBacking);
#endif
    u8 activation_rejection_bitmask = (u8)TANC_ARF_NONE;
    const bool_T is_activatable = DAPM_IsTrailerBackingActivatable(&activation_rejection_bitmask);

    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    /* we allow activation independent of the learning state (direct activation) */
    else if ((is_activatable == TRUE) &&
        (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_TRAILER_ASSIST))
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_TRAILER_ASSIST;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_TRAILER_ASSIST;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}


/**
 * \brief Consolidated trailer assist state and metrics retrieval.
 */
void DAPM_GetTrailerData(struct TANC_general_data_S* const p_trailer_data)
{
    TANC_GetTrailerData(st_dapm_fun_intern_data.tang_obj, p_trailer_data);
}
/**
  * Returns bool indicating whether the feature is activable
  * or not. If not, indicates the reason why the feature is not activatable.
  * That is, not whether TANM_Update shall be called, but rather
  * whether the active operator shall be changed, and whether the
  * lateral and longitudinal pointers from TANM shall be utilized
  *
  * Implements sys_362
  * \out activation rejection bitmask
  * \return bool
  * Return value interpretation fully described in tanc.h (return of
  * func: TANC_IsTrailerBackingActivatable)
  */

bool_T DAPM_IsTrailerBackingActivatable(u8* const p_rejection_bitmask)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsTrailerBackingActivatable);
#endif
    return TANC_IsTrailerBackingActivatable(st_dapm_fun_intern_data.tang_obj, p_rejection_bitmask);
}

/** Set target angle for trailer assist
 *
 * The trailer hitch angle is set
 *
 * \in targert hitch angle [u16]
 *
 */
void DAPM_SetTrailerTargetHitchAngleU16(u16 target_hitch_angle)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetTrailerTargetHitchAngleU16);
#endif
    st_dapm_fun_intern_data.target_hitch_angle_u16f = target_hitch_angle;
}

/**
 * \brief Sets the trailer backing mode.
 *
 * This function allows P1 to select between "straight reverse" or "curved reverse".
 * \param[in] is_straight_mode TRUE for "straight reverse", FALSE for "curved reverse".
 * 
 * SyERS_13818
 * SyERS_13820
 * 
 */
void DAPM_SetTrailerBackingStraightMode(const bool_T is_straight_mode)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetTrailerBackingStraightMode);
#endif
    st_dapm_fun_intern_data.is_tba_straight_mode = is_straight_mode;
}

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
/**
 * \brief Enabler/Disabler for automatic forward corrective steering maneuver.
 *
 * \param[in] enable TRUE to enable, FALSE to disable the maneuver.
 */
void DAPM_EnableTrailerForwardCorrectiveSteering(bool_T enable)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnableTrailerForwardCorrectiveSteering);
#endif
    st_dapm_fun_intern_data.enable_forward_corrective_steering = enable;
}
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */


/**
 * \brief Sets the values and covariance related to the trailer wheelbase and
 *        hitch angle offset.
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmTrailerWbData(const u8* byte_array, const u32 byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmTrailerWbData);
#endif
    bool_T result = FALSE;
    bool_T is_data_valid = FALSE;
    struct TANC_tang_est_nvm_data_crc_S trailer_est_nvm_data_crc;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_TANC_TANG_EST_NVM_DATA_CRC_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&trailer_est_nvm_data_crc, 0, sizeof(trailer_est_nvm_data_crc));
            (void) SERL_DAS_DecodeStruct_TANC_tang_est_nvm_data_crc_S(byte_array,
                    byte_array_length,
                    &trailer_est_nvm_data_crc);

            if(trailer_est_nvm_data_crc.enc_crc_16b == trailer_est_nvm_data_crc.dec_crc_16b)
            {
                result = TANM_SetNvmData(&trailer_est_nvm_data_crc.trailer_data_nvm);
                if(FALSE != result)
                {
                    st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_OK;
                }
                else
                {
                    st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_INTERNAL_FAIL;
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                }
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_fun_intern_data.nvm_set_trailer.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_fun_intern_data.nvm_set_trailer.call_cnt++;

    return result;
}

/**
 * \brief Retrieves from TANG the values (and where HEST is a part of the software)
 * the covariances of the estimates related to trailer wheelbase and
 * offset. A typical use case is to give this data to NVM for storage
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_TANC_TANG_EST_NVM_DATA_CRC_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving

 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                Submodule TANG couldn't prepare the data.
 *         \li \c FALSE if the state of the main DAPM module is not in updating state

 */
bool_T DAPM_GetNvmTrailerWbData(u8* byte_array, u32* byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmTrailerWbData);
#endif
    bool_T result = FALSE;
    struct TANC_tang_est_nvm_data_crc_S trailer_est_nvm_data_crc;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
            if(*byte_array_length >= SERL_DAS_TANC_TANG_EST_NVM_DATA_CRC_S_SIZE)
            {
                (void) memset(&trailer_est_nvm_data_crc, 0, sizeof(trailer_est_nvm_data_crc));
                result = TANM_GetNvmData(&trailer_est_nvm_data_crc.trailer_data_nvm);
                if(result != FALSE)
                {
                    *byte_array_length = SERL_DAS_EncodeStruct_TANC_tang_est_nvm_data_crc_S(byte_array,
                            *byte_array_length,
                            &trailer_est_nvm_data_crc);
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
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}
#endif /* #if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */

/** End section for trailer assist interfaces */


#if (F_DAS_SUPP_GNSS_1 == F_DAS_ON)
const struct GNSS_position_S *DAPM_FunGetCurrGpsPosition(void)
{
    return &st_dapm_fun_intern_data.curr_gps_pos;
}
bool_T DAPM_FunGetCurrGpsPositionValid(void)
{
    return st_dapm_fun_intern_data.curr_gps_pos_is_valid;
}
#endif

/**
 * Return the FUSA status of dapm fun block.
 *
 * \return \li \c TRUE if Safety fault is detected / Safety is compromised,
 * \li \c FALSE No safety fault / Safety is ok.
 * \requirements
 * \req{SwDD_DAPM, 381}
 * \req{SwDD_DAPM, 382}
 * \req{SwDD_DAPM, 383}
 * \verification
 * \vsoft
 */
bool_T DAPM_FunIsSafetyFaultDetected(void)
{
    return st_dapm_fun_intern_data.state_obj.safety_flag;
}

bool_T DAPM_FunBsdNotImplemented(void)
{
    /* withou static ULS bsd functionality is not available! */
    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    return FALSE;
}
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
bool_T DAPM_GetNvmEfexData(u8* byte_array, u32* byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmEfexData);
#endif
    bool_T result = FALSE;
    struct EFEC_nvm_data_S efec_nvm_data;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
            if(*byte_array_length >= SERL_DAS_EFEC_NVM_DATA_S_SIZE)
            {
                (void) memset(&efec_nvm_data, 0, sizeof(efec_nvm_data));

                result = EFEX_GetNvmData(&efec_nvm_data);
                if (result != FALSE)
                {
                    *byte_array_length = SERL_DAS_EncodeStruct_EFEC_nvm_data_S(byte_array,
                            *byte_array_length,
                            &efec_nvm_data);
                }
                else
                {
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                }
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

bool_T DAPM_SetNvmEfexData(const u8* byte_array, const u32 byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmEfexData);
#endif
    bool_T is_data_valid = FALSE;
    bool_T result = FALSE;
    struct EFEC_nvm_data_S efec_nvm_data;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_EFEC_NVM_DATA_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&efec_nvm_data, 0, sizeof(efec_nvm_data));
            (void) SERL_DAS_DecodeStruct_EFEC_nvm_data_S(byte_array,
                    byte_array_length,
                    &efec_nvm_data);

            if(efec_nvm_data.enc_crc_16b == efec_nvm_data.dec_crc_16b)
            {

                EFEX_SetNvmData(&efec_nvm_data);
                result = TRUE;
                st_dapm_fun_intern_data.nvm_set_efex.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_efex.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_efex.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_fun_intern_data.nvm_set_efex.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_fun_intern_data.nvm_set_efex.call_cnt++;

    return result;
}
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * \brief Triggers Save of the BDA NVM data
 *
 * The function signals VTRM to trigger SLAM to save the BDA trajectory recording so that it can be provided to NVM
 */
void DAPM_PrepareBdaNvmData(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_PrepareBdaNvmData);
#endif
    VTRM_PrepareBdaNvmData();
}

/**
 * \brief Returns the back-drive assist data which shall be stored persistently into non-volatile memory.
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_VTRC_BDA_NVM_SLAM_DATA_S_SIZE in case of ( F_DAS_MAP_LOC_CAMERA_1 || F_DAS_MAP_LOC_CAMERA_2 ) is defined OR
 *                    bigger than of equal SERL_DAS_VTRC_BDA_NVM_ODOM_DATA_S_SIZE in case of ( F_DAS_MAP_LOC_CAMERA_1 || F_DAS_MAP_LOC_CAMERA_2 )
 *                    is OFF
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving
 *
 * \note Note that for SLAM-based BDA (BDA v2), DAPM_PrepareBdaNvmData shall be called several cycles (~500ms)
 * before this function in order to allow LSMS&VSLAM to finish the BDA recording and provide the data.
 * \todo To be improved by providing feedback on if / once the data is available.
 *
 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                Submodules (VTRM, OBJD) couldn't prepare the data.
 *         \li \c FALSE if the state of the main DAPM module is not in updating state
 */
bool_T DAPM_GetNvmBdaData(u8* byte_array, u32* byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmBdaData);
#endif
    bool_T result = FALSE;
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    struct VTRC_bda_nvm_slam_data_S bda_nvm_slam_data;
#  else
    struct VTRC_bda_nvm_odom_data_S bda_nvm_odom_data;
#  endif

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
            if(*byte_array_length >= SERL_DAS_VTRC_BDA_NVM_SLAM_DATA_S_SIZE)
            {
                (void) memset(&bda_nvm_slam_data, 0, sizeof(bda_nvm_slam_data));

                result = VTRM_GetNvmBdaData(&bda_nvm_slam_data.common_data,
                                            &bda_nvm_slam_data.vtrc_data_bda_v1,
                                            &bda_nvm_slam_data.vtrc_data_bda_v2,
                                            &bda_nvm_slam_data.slm_data,
                                            &bda_nvm_slam_data.vtrc_bda_height_data_v2,
                                            &bda_nvm_slam_data.vtrc_bda_park_level_v2);
                if (result != FALSE)
                {
                    *byte_array_length = SERL_DAS_EncodeStruct_VTRC_bda_nvm_slam_data_S(byte_array,
                            *byte_array_length,
                            &bda_nvm_slam_data);
                }
                else
                {
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                }
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
#  else
            if(*byte_array_length >= SERL_DAS_VTRC_BDA_NVM_ODOM_DATA_S_SIZE)
            {
                (void) memset(&bda_nvm_odom_data, 0, sizeof(bda_nvm_odom_data));

                result = VTRM_GetNvmBdaData(&bda_nvm_odom_data.common_data,
                                            &bda_nvm_odom_data.vtrc_data_bda_v1);
                if (result != FALSE)
                {
                    *byte_array_length = SERL_DAS_EncodeStruct_VTRC_bda_nvm_odom_data_S(byte_array,
                            *byte_array_length,
                            &bda_nvm_odom_data);
                }
                else
                {
                    XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
                }
            }
            else
            {
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
#  endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * \brief Sets the back-drive assist data as read from non-volatile memory by the application.
 *
 * The function needs to be called after startup and after the configuration parameters are set once.
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmBdaData(const u8* byte_array, const u32 byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmBdaData);
#endif
    bool_T is_data_valid = FALSE;
    bool_T result = FALSE;
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    struct VTRC_bda_nvm_slam_data_S bda_nvm_slam_data;
#  else
    struct VTRC_bda_nvm_odom_data_S bda_nvm_odom_data;
#  endif

    if (NULL != byte_array)
    {
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_VTRC_BDA_NVM_SLAM_DATA_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&bda_nvm_slam_data, 0, sizeof(bda_nvm_slam_data));
            (void) SERL_DAS_DecodeStruct_VTRC_bda_nvm_slam_data_S(byte_array,
                    byte_array_length,
                    &bda_nvm_slam_data);

            if(bda_nvm_slam_data.enc_crc_16b == bda_nvm_slam_data.dec_crc_16b)
            {

                VTRM_SetNvmBdaData(&bda_nvm_slam_data.common_data,
                                   &bda_nvm_slam_data.vtrc_data_bda_v1,
                                   &bda_nvm_slam_data.vtrc_data_bda_v2,
                                   &bda_nvm_slam_data.slm_data,
                                   &bda_nvm_slam_data.vtrc_bda_height_data_v2,
                                   &bda_nvm_slam_data.vtrc_bda_park_level_v2);
                result = TRUE;
                st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
#  else
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_VTRC_BDA_NVM_ODOM_DATA_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&bda_nvm_odom_data, 0, sizeof(bda_nvm_odom_data));
            (void) SERL_DAS_DecodeStruct_VTRC_bda_nvm_odom_data_S(byte_array,
                    byte_array_length,
                    &bda_nvm_odom_data);

            if(bda_nvm_odom_data.enc_crc_16b == bda_nvm_odom_data.dec_crc_16b)
            {
                VTRM_SetNvmBdaData(&bda_nvm_odom_data.common_data,
                                   &bda_nvm_odom_data.vtrc_data_bda_v1);
                result = TRUE;
                st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
#  endif
    }
    else
    {
        st_dapm_fun_intern_data.nvm_set_bda.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_fun_intern_data.nvm_set_bda.call_cnt++;

    return result;
}
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
/**
 * \brief Returns the park4u-home recordings that should be stored persistently into non-volatile memory.
 *
 * The function returns the currently available NVM recordings for P4UH.
 * LSMS/VTRM expects that this function is called
 * - after *_DeletePark4UHomePath [can be right after the function call]
 * - after saving the P4U Home recording. Note that the
 *   NVM data is not instantly available after calling VTRM_StopPark4UHomeRecord.
 *   Please check VTRM_GetPark4UHomeRecordStatus --> VTRC_traj_rec_state_E for the recording state and the
 *   effects to availability of a recording in the NVM data.
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_VTRC_P4UHOME_NVM_TRAJECTORY_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving
 * \param[in] traj_id define the trajectory number which needs to be fetched. Must be less than A_DAS_NUM_TRAINED_TRAJ
 *
 * \return \li \c TRUE if data shall be stored to non-volatile memory in a byte array shape.
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size OR
 *                trajectory id is bigger than A_DAS_NUM_TRAINED_TRAJ.
 *         \li \c FALSE if the state of the main DAPM module is not in updating state
 */
bool_T DAPM_GetNvmPark4UHomeTrajectory(u8* byte_array, u32* byte_array_length, const u8 traj_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmPark4UHomeTrajectory);
#endif
    bool_T result = FALSE;
    struct VTRC_p4uhome_nvm_trajectory_S p4uh_nvm_traj;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
            if((*byte_array_length >= SERL_DAS_VTRC_P4UHOME_NVM_TRAJECTORY_S_SIZE) &&
               (traj_id < (u8)A_DAS_NUM_TRAINED_TRAJ))
            {
                result = TRUE;
                (void) memset(&p4uh_nvm_traj, 0, sizeof(p4uh_nvm_traj));
                p4uh_nvm_traj.traj_id = traj_id;
                VTRM_GetNvmPark4UHomeTrajectory(&p4uh_nvm_traj, traj_id);
                *byte_array_length = SERL_DAS_EncodeStruct_VTRC_p4uhome_nvm_trajectory_S(byte_array,
                        *byte_array_length,
                        &p4uh_nvm_traj);
            }
            else
            {
                XDAPM_FUN_ERRT(result != FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * \brief Sets the park4u-home recordings as read from non-volatile memory by the application.
 *
 * The function needs to be called after startup and after the configuration parameters are set once.
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 * \param[in] traj_id define the trajectory number which needs to be fetched. Must be less than A_DAS_NUM_TRAINED_TRAJ
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      traj_id is bigger than A_DAS_NUM_TRAINED_TRAJ OR a mismatch in the trajectory id OR
 *                      a mismatch is found in CRC calculations.
 *
 * \note This function should always be called before DAPM/VTRM_SetNvmReadPark4UHomeStatus because
 * it initializes the is_occupied[] array that is used in latter function.
 */
bool_T DAPM_SetNvmPark4UHomeTrajectory(const u8* byte_array, const u32 byte_array_length, const u8 traj_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmPark4UHomeTrajectory);
#endif
    bool_T is_data_valid = FALSE;
    bool_T result = FALSE;
    struct VTRC_p4uhome_nvm_trajectory_S p4uh_nvm_traj;

    if ((NULL != byte_array) && ((u8)A_DAS_NUM_TRAINED_TRAJ > traj_id))
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_VTRC_P4UHOME_NVM_TRAJECTORY_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&p4uh_nvm_traj, 0, sizeof(p4uh_nvm_traj));
            (void) SERL_DAS_DecodeStruct_VTRC_p4uhome_nvm_trajectory_S(byte_array,
                                byte_array_length,
                                &p4uh_nvm_traj);

            if((p4uh_nvm_traj.enc_crc_16b == p4uh_nvm_traj.dec_crc_16b) &&
               (p4uh_nvm_traj.traj_id == traj_id))
            {
                VTRM_SetNvmPark4UHomeTrajectory(&p4uh_nvm_traj, traj_id);
                result = TRUE;
                st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
        st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].call_cnt++;
    }
    else if((u8)A_DAS_NUM_TRAINED_TRAJ <= traj_id)
    {
        /* invalid trajectory ID. */
        st_dapm_fun_intern_data.invalid_traj_id_call_cnt++;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
    else
    {
        st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        st_dapm_fun_intern_data.internal_nvm_set_p4uhtraj_buffer[traj_id].call_cnt++;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * \brief Returns the park4u-home status that should be stored persistently into non-volatile memory.
 *
 * The function returns the currently available NVM status for P4UH.
 * LSMS/VTRM expect this function to be called on before shutdown (engine cycle)
 *
 * \param[out] byte_array a pointer to an allocated buffer which is filled with the data which shall be stored into Nvm.
 * \param[in,out] byte_array_length a pointer to the size of the allocated buffer.
 *        \li \c [in] The received size of byte_array_length should be bigger than or equal
 *                    SERL_DAS_VTRC_P4UHOME_NVM_STATUS_CRC_S_SIZE
 *        \li \c [out] byte_array_length is modified again with the exact data length in case needed for dynamic Nvm Saving
 *
 * \return \li \c TRUE if data was successfully written to the output struct,
 *         \li \c FALSE if NULL pointer received OR The received array length is less than the required size.
 *         \li \c FALSE if the state of the main DAPM module is not in updating state
 */
bool_T DAPM_GetNvmPark4UHomeStatus(u8* byte_array, u32* byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetNvmPark4UHomeStatus);
#endif
    bool_T result = FALSE;
    struct VTRC_p4uhome_nvm_status_crc_S p4uhome_nvm_status;

    if (NULL != byte_array && NULL != byte_array_length)
    {
        if (st_dapm_fun_intern_data.state_obj.state == DAPM_STATE_UPDATING)
        {
            if(*byte_array_length >= SERL_DAS_VTRC_P4UHOME_NVM_STATUS_CRC_S_SIZE)
            {
                (void) memset(&p4uhome_nvm_status, 0, sizeof(p4uhome_nvm_status));
                VTRM_GetNvmPark4UHomeStatus(&p4uhome_nvm_status.vtrc_status);
                *byte_array_length = SERL_DAS_EncodeStruct_VTRC_p4uhome_nvm_status_crc_S(byte_array,
                        *byte_array_length,
                        &p4uhome_nvm_status);

                result = TRUE;
            }
            else
            {
                XDAPM_FUN_ERRT(result != FALSE, ERRT_HIGH);
            }
        }
        else
        {
            XDAPM_FUN_ERRT(FALSE, ERRT_LOW);
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return result;
}

/**
 * \brief Sets the park4u-home status as read from non-volatile memory by the application.
 *
 * The function needs to be called after startup and after the configuration parameters are set once.
 * LSMS/VTRM expects that this function is only called if the provided data reflects the latest status
 * (i.e., it shall _NOT_ be called if due to an ECU reset, the Status was not retrieved via
 * VTRM_GetNvmWritePark4UHomeStatus at the end of the previous engine cycle)
 *
 * \param[in] byte_array a pointer to a buffer holding the data as read out from non-volatile memory.
 * \param[in] byte_array_length contains the size of the allocated buffer.
 *
 * \return \li \c TRUE if data is accepted and will be restored from Nvm
 *         \li \c FALSE if NULL pointer received OR the received data is not valid (Version, Stream ID) OR
 *                      a mismatch is found in CRC calculations.
 */
bool_T DAPM_SetNvmPark4UHomeStatus(const u8* byte_array, const u32 byte_array_length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetNvmPark4UHomeStatus);
#endif
    bool_T is_data_valid = FALSE;
    bool_T result = FALSE;
    struct VTRC_p4uhome_nvm_status_crc_S p4uhome_nvm_status;

    if (NULL != byte_array)
    {
        is_data_valid = IsDataCorrect(byte_array, SERL_DAS_ID_VTRC_P4UHOME_NVM_STATUS_CRC_S);
        if(is_data_valid != FALSE)
        {
            (void) memset(&p4uhome_nvm_status, 0, sizeof(p4uhome_nvm_status));
            (void) SERL_DAS_DecodeStruct_VTRC_p4uhome_nvm_status_crc_S(byte_array,
                                byte_array_length,
                                &p4uhome_nvm_status);

            if(p4uhome_nvm_status.enc_crc_16b == p4uhome_nvm_status.dec_crc_16b)
            {
                VTRM_SetNvmPark4UHomeStatus(&p4uhome_nvm_status.vtrc_status);
                result = TRUE;
                st_dapm_fun_intern_data.nvm_set_p4uhstat.nvm_set_status = DAPM_NVM_SET_OK;
            }
            else
            {
                st_dapm_fun_intern_data.nvm_set_p4uhstat.nvm_set_status = DAPM_NVM_SET_CRC_FAIL;
                XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
            }
        }
        else
        {
            st_dapm_fun_intern_data.nvm_set_p4uhstat.nvm_set_status = DAPM_NVM_SET_SERL_FAIL;
            XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
        }
    }
    else
    {
        st_dapm_fun_intern_data.nvm_set_p4uhstat.nvm_set_status = DAPM_NVM_SET_NULLPOINTER;
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    st_dapm_fun_intern_data.nvm_set_p4uhstat.call_cnt++;

    return result;
}
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
void DAPM_SetPark4UHomeLocMode(enum VTRC_p4uh_localization_mode_E p4uh_localization_mode)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetPark4UHomeLocMode);
#endif
    st_dapm_fun_intern_data.p4uhome_loc_mode = p4uh_localization_mode;
}

u32 DAPM_GetP4UHPathLengthById(const u8 traj_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetP4UHPathLengthById);
#endif
    return VTRM_GetP4UHPathLengthById(traj_id);
}
#endif

#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
void DAPM_Park4UHomeDemoModeSetRelocFail(u8 traj_id, bool_T val)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_Park4UHomeDemoModeSetRelocFail);
#endif
    VTRM_VslamPark4UHomeDemoModeSetRelocFail(traj_id, val);
}
#endif
#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
void DAPM_DisablePark4UHDemoMode(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_DisablePark4UHDemoMode);
#endif
    VTRM_VslamDisablePark4UHDemoMode();
}

void DAPM_EnablePark4UHomeDemoMode(const struct GL2D_frame32_S *p_initial_localization)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnablePark4UHomeDemoMode);
#endif
    VTRM_VslamEnablePark4UHomeDemoMode(p_initial_localization);
}

#endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
/**
 * \brief Returns the length of the park4u-home trajectory for the trajectory slot with given ID.
 *
 * Returns the length of the park4u-home trajectory for the trajectory slot with given ID.
 *
 * \param[in] traj_id specified the ID for the trajectory slot for which the length shall be returned.
 *
 * \return Lenght of the trajectory slot with given ID in mm.
 */
enum VTRC_p4uh_localization_mode_E DAPM_GetPark4UHomeLocMode(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPark4UHomeLocMode);
#endif
    return st_dapm_fun_intern_data.p4uhome_loc_mode;
}

/* \brief Retrieves the start and end frames for a given Park4U Home trajectory ID.
 *
 * \param[in] traj_id the trajectory ID
 * \param[out] p_start_frame pointer to the buffer to be filled with the start frame
 * \param[out] p_end_frame pointer to the buffer to be filled with the end frame
 * \return TRUE if data successfully retrieved, FALSE otherwise.
 */
bool_T DAPM_GetP4UHStartEndFrames(const u8 traj_id, struct GL2D_frame32_S* p_start_frame, struct GL2D_frame32_S* p_end_frame)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetP4UHStartEndFrames);
#endif
    bool_T ret_val = FALSE;
    
    if ((p_start_frame != NULL) && (p_end_frame != NULL))
    {
        ret_val = VTRM_GetP4UHStartEndFrames(traj_id, p_start_frame, p_end_frame);
    }
    else
    {
        /* COVERAGE */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }
    
    return ret_val;
}

/**
/**
 * \brief Calculates the shortest distance from a vehicle position to a P4UH (Park 4U Home) trajectory.
 *
 * This function determines the shortest distance between a given vehicle position and a specified
 * Park 4U Home trajectory. It also provides the closest waypoint on the trajectory to the vehicle
 * position and the path length along the trajectory up to that closest waypoint.
 *
 * \param[in] traj_id The ID of the P4UH trajectory.
 * \param[in] p_veh_pos Pointer to the vehicle's current position.
 * \param[out] p_closest_waypoint Pointer to a GL2D_frame32_S structure to store the frame of the closest waypoint.
 * \param[out] p_path_length_to_closest_wp Pointer to a variable to store the path length (in millimeters) along the trajectory
 * \                                 up to the closest point on the trajectory to the vehicle position.
 * \param[out] p_shortest_dist Pointer to a variable to store the shortest distance (in millimeters) between the vehicle position and
 * \                      the trajectory.
 * \return True if the shortest distance was successfully calculated, false otherwise (e.g., if the trajectory is invalid or empty).
 * \pre `p_veh_pos`, `p_closest_waypoint`, `p_path_length_to_closest_wp`, and `p_shortest_dist` must be valid non-null pointers.
 */
bool_T DAPM_GetShortesDistToP4UHTraj(const u8 traj_id,
                                     const struct CAPP_position32_S* p_veh_pos,
                                     u16 angle_tolerance_u16f,
                                     struct GL2D_frame32_S* p_closest_waypoint,
                                     u32* p_path_length_to_closest_wp,
                                     u16* p_shortest_dist)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetShortesDistToP4UHTraj);
#endif
      return VTRM_GetShortesDistToP4UHTraj(traj_id, p_veh_pos, angle_tolerance_u16f, p_closest_waypoint, p_path_length_to_closest_wp, p_shortest_dist);
}

/**
 * tells the application if a park4u-home trajectory memory location as specified by the given ID,
 * is already occupied by a recorded trajectory or not.
 *
 * \return \li \c TRUE if the slot is occupied,
 *          \li \c FALSE otherwise.
 */
bool_T DAPM_IsTrajectoryIdOccupied(u8 traj_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsTrajectoryIdOccupied);
#endif
    return VTRM_IsTrajectoryOccupied(traj_id);
}

/**
 * starts the recording of a park4u-home trajectory into the memory slot as specified by the given ID.
 *
 * \see #A_DAS_NUM_TRAINED_TRAJ
 */
void DAPM_StartPark4UHomeRecord(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_StartPark4UHomeRecord);
#endif
    VTRM_StartPark4UHomeRecord();
}

/**
 * stops the recording of a park4u-home trajectory.
 */
void DAPM_StopPark4UHomeRecord(const bool_T save_path)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_StopPark4UHomeRecord);
#endif
    VTRM_StopPark4UHomeRecord(save_path);
}


/**
 * \brief Preselecting the only trajectories on which area and SLAM localization shall be performed,
 * the area and SLAM localization shall be skipped  for all other trajectories.
 *
 * \param[in] p_trajectory_ids pointer to the array of trajectory IDs
 * \param[in] num_traj_ids number of trajectory IDs in the array
 */
void DAPM_PreSelectP4UHomeTraj(const u8* const p_trajectory_ids, const u8 num_traj_ids)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_PreSelectP4UHomeTraj);
#endif
    if ((p_trajectory_ids != NULL) && (num_traj_ids > 0U))
    {
        VTRM_PreSelectP4UHomeTraj(p_trajectory_ids, num_traj_ids);
    }
}

/**
 * \brief Reset preselection of the trajectories on which localization shall be performed.
 */
void DAPM_ResetP4UHomeTrajPreSelect(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetP4UHomeTrajPreSelect);
#endif
    VTRM_ResetP4UHomeTrajPreSelect();
}

bool_T DAPM_SetP4UHomeActionPoint(const struct VTRC_action_S * const p_action)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetP4UHomeActionPoint);
#endif
    return VTRM_SetP4UHomeActionPoint(p_action);
}

void DAPM_SetP4UHomeVehicleStates(const u8 vehicle_states_bm)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetP4UHomeVehicleStates);
#endif
    VTRM_SetP4UHomeVehicleStates(vehicle_states_bm);
}

/**
 * reports the recording info of park4u-home trajectory recording and path itself.
 * \param[out] bda_traj_data a pointer to an allocated buffer which is filled with the recording info for
 *                          back-drive assist trajectory.
 */
void DAPM_GetPark4UHomeRecordStatus(struct VTRC_rec_p4uh_path_data_S* p_traj_info)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPark4UHomeRecordStatus);
#endif
    XDAPM_FUN_ERRT(p_traj_info != NULL, ERRT_ASSERT);
    VTRM_GetPark4UHomeRecordStatus(p_traj_info);
}

void DAPM_SetPathConnectId(u8 link_traj_id)
{
    VTRM_SetPathConnectId(link_traj_id);
}

bool_T DAPM_GetPark4UHomeSlots(struct VTRC_slot_array_S* const p_slots,
                               u16* const p_target_slot_id,
                               const u8 traj_id,
                               const bool_T transform_to_vehicle_coord)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPark4UHomeSlots);
#endif
    XDAPM_FUN_ERRT(p_slots != NULL, ERRT_ASSERT);

    return VTRM_GetPark4UHomeSlots(p_slots, p_target_slot_id, traj_id, transform_to_vehicle_coord);
}

/**
 * reports the re-localization status of a park4u-home trajectory for a given ID.
 *
 * \param[in] traj_id specified the ID for the trajectory slot for which the pos-ok information shall be returned.
 */
struct VTRC_p4uh_traj_status_S DAPM_GetPark4UHomeTrajStatus(u8 trajectory_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetPark4UHomeTrajStatus);
#endif
    struct VTRC_p4uh_traj_status_S traj_status;
    struct VTRC_p4uh_traj_status_S *p_temp_ts = VTRM_GetPark4UHomeTrajStatus(trajectory_id);

    memset(&traj_status, 0, sizeof(traj_status));
    if(p_temp_ts != NULL)
    {
        traj_status  = *p_temp_ts;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
    }

    return traj_status;
}

/**
 * \brief Deletes the Park4U Home trajectory with given ID.
 *
 * \param[in] p_path_ids array of length A_DAS_NUM_TRAINED_TRAJ specifying the IDs for the path ids for deletion.
 * \param[in] num_path_ids number of values to be considered in p_path_ids (range 0 to A_DAS_NUM_TRAINED_TRAJ)
 */
void DAPM_DeletePark4UHomePaths(const u8 * const p_path_ids, const u8 num_path_ids)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_DeletePark4UHomePaths);
#endif
    VTRM_DeletePark4UHomePaths(p_path_ids, num_path_ids);
}
#endif

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)

void DAPM_ActivatePark4UHomeExtSlamMe(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivatePark4UHomeExtSlamMe);
#endif
    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else if (st_dapm_fun_intern_data.man_op_data.active_operator != DAPM_AO_PATH_FOLLOW)
    {
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_PATH_FOLLOW;
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.extern_slam_me_active = TRUE;
        st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set = FALSE;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
}

#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 *provides the trajectory data of back drive assist
 * \param[out] pointer to return Recording Information of BDA Maneuver.
 */
void DAPM_GetBdaRecordStatus(struct VTRC_rec_bda_path_data_S *bda_traj_data)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetBdaRecordStatus);
#endif
    XDAPM_FUN_ERRT(bda_traj_data != NULL, ERRT_ASSERT);
    VTRM_GetBdaRecordStatus(bda_traj_data);
}

void DAPM_ResetBdaTrajData(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetBdaTrajData);
#endif
    VTRM_ResetBdaTrajData();
}


/**
 * provides the replay data of back drive assist or p4uh maneuvers
 *
 * \param[out] p_replay_status - replay status
 */
bool_T DAPM_GetReplayStatus(struct DAPM_replay_status_S* p_replay_status)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetReplayStatus);
#endif
    bool_T ret_val = FALSE;
    enum PFLC_slot_state_E out_target_slot_state;
    XDAPM_FUN_ERRT(p_replay_status != NULL, ERRT_ASSERT);
    if (p_replay_status != NULL)
    {
        p_replay_status->current_avoidance_dist_mm = 0;
        p_replay_status->obstacle_blocking_path = FALSE;
        p_replay_status->replay_dist_since_last_loc_mm = 0;
        p_replay_status->current_contour_devation_dist_mm = 0;
        p_replay_status->current_stroke_id = 1U;
        p_replay_status->vehicle_states_bm = 0U;
        p_replay_status->waypoint_type = CAPP_UNKNOWN_POINT;
        p_replay_status->target_slot_state = DAPM_SS_UNKOWN;
        p_replay_status->target_slot_id = U8_MAX;
        p_replay_status->is_path_ending_inside_slot = FALSE;
        (void) memset(&p_replay_status->target_slot, 0, sizeof(p_replay_status->target_slot));

        if ((st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW) ||
            (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME))
        {
            if (st_dapm_fun_intern_data.man_op_data.extern_path_to_follow_set == FALSE)
            {
#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
                p_replay_status->current_avoidance_dist_mm = GMPM_GetCurrentAvoidanceDistanceMm();
                p_replay_status->obstacle_blocking_path = GMPM_IsObstacleBlockingPath();
#  endif
                p_replay_status->waypoint_type = PFLC_GetWayPointType();
                p_replay_status->vehicle_states_bm = PFLC_GetVehStatesBm();

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
                if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_P4UHOME)
                {
                    p_replay_status->is_path_ending_inside_slot = VTRC_NO_SLOT_ID != VTRM_GetP4UHPathTargetSlotId(st_dapm_fun_intern_data.frozen_trajectory_id, st_dapm_fun_intern_data.drive_to_start);
                    p_replay_status->current_contour_devation_dist_mm = VTRM_GetP4UHCurrentContourDevMm();
                }
#endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

                if (NULL != st_dapm_fun_intern_data.vtrm_output.p_slot_around_end_pos)
                {
                    const u8 man_size = (u8) VTRC_MS_NUM;

                    for (u8 i = 0; i < man_size; i++)
                    {
                        p_replay_status->target_slot.goal_frame[i] =
                                st_dapm_fun_intern_data.vtrm_output.p_slot_around_end_pos->goal_frame[i];
                        p_replay_status->target_slot.man_act_status[i] =
                                st_dapm_fun_intern_data.vtrm_output.p_slot_around_end_pos->man_act_status[i];
                    }
                }

                out_target_slot_state = PFLC_GetTargetSlotState(&p_replay_status->target_slot_id);

                switch(out_target_slot_state)
                {
                    case PFLC_SS_UNKNOWN:
                        p_replay_status->target_slot_state = DAPM_SS_UNKOWN;
                        break;
                    case PFLC_SS_FREE:
                        p_replay_status->target_slot_state = DAPM_SS_FREE;
                        break;
                    case PFLC_SS_OCCUPIED:
                        p_replay_status->target_slot_state = DAPM_SS_OCCUPIED;
                        break;
                    default:
                        p_replay_status->target_slot_state = DAPM_SS_UNKOWN;
                        break;
                }

                if (st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_PATH_FOLLOW)
                {
#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
                 p_replay_status->replay_dist_since_last_loc_mm =
                    VTRM_GetBdaReplayDistanceSinceLastLoc(st_dapm_fun_intern_data.odoc_output.veh_pos_si32.s_mm);
#  endif
                    p_replay_status->current_stroke_id =  VTRM_GetBdaCurrentStrokeId();
                }
            }
        }

        ret_val = TRUE;
    }
    return  ret_val;
}

void DAPM_SetBdaOptions(const struct DAPM_bda_options_S * p_options)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetBdaOptions);
#endif
    st_dapm_fun_intern_data.bda_options = *p_options;
}

void DAPM_GetBdaOptions(struct DAPM_bda_options_S * p_options)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetBdaOptions);
#endif
    if (NULL != p_options)
    {
        *p_options = st_dapm_fun_intern_data.bda_options;
    }
}

bool_T DAPM_SetBdaActionPoint(const struct VTRC_action_S * const p_action)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetBdaActionPoint);
#endif
    return VTRM_SetBdaActionPoint(p_action);
}

#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
bool_T DAPM_EnableLineMarkSlotDet(bool_T enable)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnableLineMarkSlotDet);
#endif
    bool_T ret_val = FALSE;

#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    if(st_dapm_fun_intern_data.man_op_data.active_operator == DAPM_AO_FREEDRIVE)
    {
       st_dapm_fun_intern_data.enable_line_mark_slot_det = enable;
       ret_val = TRUE;
    }
    else
    {
        ret_val = FALSE;
    }
#  endif

    return ret_val;
}
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
si32 DAPM_GetCorrectiveSteeringRecommendedTurningRadius(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCorrectiveSteeringRecommendedTurningRadius);
#endif
  return COLC_AscGetCorrectiveSteeringRecommendedTurningRadius(st_dapm_fun_intern_data.cola_ptr->p_asc_data);
}

enum CAPP_intervention_level_steering_E DAPM_GetCorrectiveSteeringInterventionLevel(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCorrectiveSteeringInterventionLevel);
#endif
    return COLC_AscGetCorrectiveSteeringInterventionLevel(st_dapm_fun_intern_data.cola_ptr->p_asc_data);
}

#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
     (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
     (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
/**
 * returns the most critical warn element causing DTC.
 * \param[out] p_warn_elem pointer to a buffer to be filled with the data for the most critical warn-element.
 *
 */
void DAPM_GetCriticalPointDistToColl(struct COLC_ths_warn_element_S *p_warn_elem)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCriticalPointDistToColl);
#endif
    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
    case DAPM_AO_FREEDRIVE:
    case DAPM_AO_TRAILER_ASSIST:
    case DAPM_AO_TRAILER_HITCHING:
        COLC_EbmGetCriticalFeature(st_dapm_fun_intern_data.cola_ptr->p_ebm_data, p_warn_elem);
        break;
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    case DAPM_AO_PARKING:
    case DAPM_AO_UNDO_PARKING:
        MOPC_GetMostCriticalFeature(st_dapm_fun_intern_data.obj_ptrs.p_mopl_out->p_traj_data, p_warn_elem);
        break;
#endif
#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
    case DAPM_AO_EXPLORATION_MODE:
        COLC_ExpGetMostCriticalFeature(st_dapm_fun_intern_data.cola_ptr->p_exp_data, p_warn_elem);
        break;
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    case DAPM_AO_PATH_FOLLOW:
    case DAPM_AO_P4UHOME:
    case DAPM_AO_UNDO_EXPLORATION:
        PFLC_GetMostCriticalFeature(p_warn_elem);
        break;
#endif
    default:
        break;
    }
}
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
/**
 * returns the most critical warn element causing DTS during free drive.
 * \param[out] p_warn_elem pointer to a buffer to be filled with the data for the most critical warn-element.
 *
 */
void DAPM_GetCriticalPointDistToStop(struct COLC_ths_warn_element_S *p_warn_elem)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCriticalPointDistToStop);
#endif
    COLC_CbrGetCriticalFeature(st_dapm_fun_intern_data.cola_ptr->p_cbr_data, p_warn_elem);
}
/**
 * returns the collision point relative to DTS during freedrive.
 * \param[out] collision_point pointer to a buffer to be filled with the collision point on vehicle contour.
 *
 */
void DAPM_GetCollPointDistToStop(struct GL2D_point_S *collision_point)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCollPointDistToStop);
#endif
    COLC_CbrGetCollisionPoint(st_dapm_fun_intern_data.cola_ptr->p_cbr_data, collision_point);
}
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_ConfigureZipy2Streams(const struct DAPM_zipy2_cfg_S* zpy2_cfg)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ConfigureZipy2Streams);
#endif
    st_dapm_fun_intern_data.send_uls_replay_data = zpy2_cfg->send_uls_replay_data;
    st_dapm_fun_intern_data.send_functional_data = zpy2_cfg->send_functional_data;
}
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
void DAPM_FunCollectZipy1Data(void)
{
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_ZPY1_RUNTIME);
#  endif
    CollectZipyData1();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_ZPY1_RUNTIME);
    {
        struct RUTM_result_S temp_zpy_runtime;
        RUTM_GetRuntime(&temp_zpy_runtime, XRUTM_ZPY1_RUNTIME);
        st_dapm_fun_intern_data.zpy1_runtime = temp_zpy_runtime.current;
    }
#  endif
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
    (void)memset(st_dapm_fun_intern_data.act_bitmask, 0, sizeof(st_dapm_fun_intern_data.act_bitmask));
#  endif
}
#endif
#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_FunCollectZipy2Data(void)
{
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_ZPY2_RUNTIME);
#  endif
    CollectZipyData2();
#  if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_ZPY2_RUNTIME);
    {
        struct RUTM_result_S temp_zpy_runtime;
        RUTM_GetRuntime(&temp_zpy_runtime, XRUTM_ZPY2_RUNTIME);
        st_dapm_fun_intern_data.zpy2_runtime = temp_zpy_runtime.current;
    }
#  endif
}
#endif
const struct DAPM_lsms_out_obj_in_S *DAPM_FunGetLsmsOutObjIn(void)
{
    return &st_dapm_fun_intern_data.lsms_out_obj_in;
}

/**
 * Stores the requested HMI waypoint mode and pathId
 */
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
/**
 * Selects which waypoints mode to be visualized.
 *
 * The output path is retreived by the DAPM_GetHmiWaypointsPath() interface.
 * It takes one cycle to process the request DAPM_SetHmiWaypointsMode()
 * until it gets output throught the DAPM_GetHmiWaypointsPath() interface.
 *
 * \param[in] mode_enum: The requested waypoints mode
 * \param[in] path_id: The requested path ID.
 *  Only valid for mode_enum = HMIC_HMI_WAYPOINTS_P4UH_PATH_BY_ID
 */
void DAPM_SetHmiWaypointsMode(enum HMIC_hmi_waypoints_mode_E mode_enum, u8 path_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetHmiWaypointsMode);
#endif
    st_dapm_fun_intern_data.man_op_data.prev_pathId = st_dapm_fun_intern_data.man_op_data.pathId;
    st_dapm_fun_intern_data.man_op_data.prev_hmi_waypoints_mode = st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode;
    st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode = mode_enum;
    st_dapm_fun_intern_data.man_op_data.pathId = path_id;
    /*input is Re-initialize when prev waypoint mode not equal waypoints mode and waypoints mode is Toggled to none */
    if((st_dapm_fun_intern_data.man_op_data.prev_hmi_waypoints_mode != st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode) && 
       (st_dapm_fun_intern_data.man_op_data.hmi_waypoints_mode == HMIC_HMI_WAYPOINTS_NONE))
    {
        (void)memset(&(st_dapm_fun_intern_data.man_op_data.trajectory_in), 0, sizeof(st_dapm_fun_intern_data.man_op_data.trajectory_in));
    }
}

/**
 * Get Output Waypoints Path to be visualized.
 * The order of the waypoints in the arrays is:
 * index [0] -> Closer to Vehicle (newest waypoint).
 * index [num_way_points - 1] -> The tail of the path (oldest waypoint).
 *
 * To select a specific waypoints mode, the interface DAPM_SetHmiWaypointsMode()
 * shall be first. It takes one cycle to process the request DAPM_SetHmiWaypointsMode()
 * until it gets output throught the DAPM_GetHmiWaypointsPath() interface.
 *
 * \param[out] p_hmi_path_out: Pointer to the output waypoints path to be visualized.
 */
void DAPM_GetHmiWaypointsPath(struct HMIC_hmi_path_data_S* p_hmi_path_out)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetHmiWaypointsPath);
#endif
    HMIC_GetHmiWaypointsPath(p_hmi_path_out);
}

#  if(F_DAS_P4U_HOME_1 == F_DAS_ON)
/**
 * Reports the path of a Park4U Home recording with given id relative to the vehicle coordinates.
 * If not possible to provide the path, as the vehicle is not localized for that recording, this is indicated
 * via the return value FALSE.
 * The out-parameters of the function are only to be considered valid if the return value is not FALSE
 *
 * The output waypoints are sampled for HMI usage.
 *
 * \param[in] path_id specifies the ID for the trajectory slot for which the waypoint frames shall be returned.
 * \param[in] transform_path_to_vehicle_coord flag to specify if the path should be returned in vehicle or global coordinates
 * \param[out] p_hmi_path_out The sampled waypoints for HMI, driving direction for each point,
 * and path lengh in mm.
 *
 * \return \li \c TRUE if providing the frames in vehicle coordinates was successful, \li \c FALSE otherwise.
 */
void DAPM_GetHmiPark4UHomePathById(struct HMIC_hmi_path_data_S* p_hmi_path_out, u8 path_id, bool_T transform_path_to_vehicle_coord)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetHmiPark4UHomePathById);
#endif
    struct CAPP_waypoint_path_S path;
    struct CAPP_waypoint_path_elevation_S path_elev;
    struct CAPP_waypoint_level_array_S path_level;
    struct GL2D_frame32_S frames[XCAPP_MAX_NUM_WAYPOINTS];

    u16 num_frames = 0;
    bool_T path_found = FALSE;

    XDAPM_FUN_ERRT(p_hmi_path_out != NULL, ERRT_ASSERT);

    memset(&path, 0, sizeof(path));

    path.path_frame_array.max_num_way_points = XCAPP_MAX_NUM_WAYPOINTS;

    path_found = VTRM_GetPark4UHomePath(path_id,
                                        &st_dapm_fun_intern_data.odoc_output.veh_pos_si32,
                                        &path,
                                        &path_elev,
                                        &path_level,
                                        transform_path_to_vehicle_coord,
                                        FALSE);

    num_frames = MTLI_MinU16Inl(path.path_frame_array.num_way_points, XCAPP_MAX_NUM_WAYPOINTS);

    if ((TRUE == path_found) && (0U != num_frames))
    {
        for (u16 i = 0; i < num_frames; i++)
        {
            frames[i] = path.path_frame_array.way_points[i].frame;
        }

        HMIC_ProcessWaypointsForHMI(frames,
                                    &path_elev.elev_array.elevation[0],
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
                                    &path_level.level[0],
#endif
                                    &frames[num_frames-1],
                                    &path_elev.elev_array.elevation[num_frames-1],
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON)
                                    &path_level.level[num_frames-1],
#endif
                                    num_frames,
                                    path_id,
                                    st_dapm_fun_intern_data.odoc_output.dr_dist_since_dr_dir_change,
                                    TRUE,
                                    HMIC_HMI_WAYPOINTS_P4UH_REC_PATH_BY_ID,
                                    p_hmi_path_out);
    }
}
#  endif
#endif

#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
void DAPM_GetHmiScene(struct HMIC_hmi_map_data_S* p_hmi_map_out)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetHmiScene);
#endif
    HMIC_GetMapViewScene(p_hmi_map_out);
}
#endif // (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)

#if(F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
void DAPM_EnableMapViewClusters(bool_T enable)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnableMapViewClusters);
#endif
    st_dapm_fun_intern_data.enable_vocl_clustering = enable;
}
#endif


#if (F_DAS_SECTOR_1 == F_DAS_ON)
#  ifdef DESTD_BMW_USS_UCAP
/**
 * \brief An Interface to enable the rear and side sectors warning even if a trailer is attached
 *
 * \param[in] enable_warning When set to TRUE it enables the warning in the rear and side sectors
 */
void DAPM_EnableRearSideWarningTrailer(bool_T enable_warning)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_EnableRearSideWarningTrailer);
#endif
    st_dapm_fun_intern_data.enable_rear_warning = enable_warning;
}
#  endif /* DESTD_BMW_USS_UCAP */
#endif /* (F_DAS_SECTOR_1 == F_DAS_ON) */

#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
void DAPM_ActivateExtManeuver(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateExtManeuver);
#endif

    if ( TRUE == IsOperationStateFinal() )
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_REJECTED;
    }
    else
    {
        st_dapm_fun_intern_data.man_act_status = DAPM_AS_REQ_ACCEPTED;
        st_dapm_fun_intern_data.man_op_data.active_maneuver = DAPM_AM_EXT;
        st_dapm_fun_intern_data.man_op_data.active_operator = DAPM_AO_EXT;
#  if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.requests.initialize_operator = TRUE;
#endif
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
        st_dapm_fun_intern_data.man_op_data.frozen_slot_id = CAPP_NO_SLOT_ID;
        st_dapm_fun_intern_data.man_op_data.frozen_ms = CAPP_MS_UNKNOWN;
#endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */
    }
}
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
bool_T DAPM_GetSlotById(struct CAPP_parking_slot_S *p_slot, u8 id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSlotById);
#endif
    return FILC_PslGetSlotById(FILM_GetOutputPtr()->p_parking_slots, id, p_slot);
}

bool_T DAPM_GetCloudParkSlot(struct CAPP_parking_slot_S *p_slot,
                             u16 *p_length_mm,
                             u16 *p_depth_start_mm,
                             u16 *p_depth_end_mm,
                             u32 *p_first_detect_timestamp_2us,
                             bool_T *p_has_wheel_stopper)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCloudParkSlot);
#endif
    bool_T result = FILC_SetConsumeCloudParkSlot(p_slot,
                                                 p_first_detect_timestamp_2us,
                                                 p_length_mm,
                                                 p_depth_start_mm,
                                                 p_depth_end_mm,
                                                 p_has_wheel_stopper);

    if (result == TRUE)
    {
        if (st_dapm_fun_intern_data.cloud_slot_counter < 255)
            st_dapm_fun_intern_data.cloud_slot_counter++;
        else
            st_dapm_fun_intern_data.cloud_slot_counter = 0;
    }
    st_dapm_fun_intern_data.cloud_slot_id = p_slot->id;
    st_dapm_fun_intern_data.cloud_slot_result = result;

    return result;
}
bool_T DAPM_ActivateDemoSlotMode(const struct GL2D_frame_S *car_to_slot,
                                 u16 length, u16 depth,
                                 enum CAPP_obj_type_E type_side_obj,
                                 enum CAPP_spatial_alloc_E slot_allocation)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ActivateDemoSlotMode);
#endif
    return FILM_ActivateDemoSlotMode(*car_to_slot, length, depth, type_side_obj, slot_allocation);
}

bool_T DAPM_IsDemoSlotModeActive(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsDemoSlotModeActive);
#endif
    return FILM_GetOutputPtr()->is_demo_slot_mode_active;
}

#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
enum FILC_psl_forced_goal_align_x_E DAPM_TransSideToAlignFrontSl(enum CAPP_side_E side,
                                                                 enum CAPP_spatial_alloc_E alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_TransSideToAlignFrontSl);
#endif
    return FILC_PslTransSideToAlignFrontSl(side, alloc);
}
#  endif

#  if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
bool_T DAPM_AreParkOutSlotsScanned(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_AreParkOutSlotsScanned);
#endif
    return FILC_PslIsParkoutProcessedOnce(FILM_GetOutputPtr()->p_parking_slots);
}
#  endif

void DAPM_GetParkOutBasedOnParkIn(u8 *p_slot_id,
                                  u8 *p_inverted_slot_id,
                                  enum CAPP_maneuver_strategy_E *p_maneuver)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetParkOutBasedOnParkIn);
#endif
    FILC_PslGetParkOutBasedOnParkIn(FILM_GetOutputPtr()->p_parking_slots, p_slot_id, p_inverted_slot_id, p_maneuver);
}

#  if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void DAPM_SetFishboneSlotDetMode(enum FILC_fishbone_slot_det_mode_E mode)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetFishboneSlotDetMode);
#endif
    st_dapm_fun_intern_data.fishbone_slot_det_mode = mode;
}
#  endif

#  if (F_DAS_SLOT_DET_EXTERNAL_GOAL_1 == F_DAS_ON)
void DAPM_SetExtGoal(const struct GL2D_frame_S* const p_goal_pos,
                     const enum CAPP_slot_align_E selected_alignment)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetExtGoal);
#endif
    XDAPM_FUN_ERRT(p_goal_pos != NULL, ERRT_ASSERT);
    st_dapm_fun_intern_data.external_goal_pos = *p_goal_pos;
    st_dapm_fun_intern_data.set_external_goal_pos = TRUE;
    st_dapm_fun_intern_data.alignment = selected_alignment;
}

void DAPM_DeleteExternalGoal(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_DeleteExternalGoal);
#endif
    FILC_PslDeleteExternalGoal();
}

u8 DAPM_GetSlotIdOfExtGoal(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSlotIdOfExtGoal);
#endif
    return FILC_PslGetSlotIdOfExtGoal(FILM_GetOutputPtr()->p_parking_slots);
}
#  endif

u8 DAPM_GetCarInsideSlotId(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetCarInsideSlotId);
#endif
    return FILC_PslGetCarInsideSlotId(FILM_GetOutputPtr()->p_parking_slots);
}

#  if (F_DAS_OBJECT_CLOUD_BROADCAST_1 == F_DAS_ON)
void DAPM_GetObjCloudBroadcast(struct FILC_high_clu_lines_S *p_high_clu_lines)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetObjCloudBroadcast);
#endif
    XDAPM_FUN_ERRT(p_high_clu_lines != NULL, ERRT_ASSERT);
    FILC_GetHighLines(p_high_clu_lines);
}
#  endif

#endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
/**
 * \brief Set virtual points to stub OBJD inputs in EFEX.
 * \param[in] p_virt_points Pointer to virtual points structure.
 */
void DAPM_SetVirtualPoints(const struct EFEX_virtual_point_S* const p_virt_points)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetVirtualPoints);
#endif
    EFEX_SetVirtualPoints(p_virt_points);
}
#endif


#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * Adding virtual point in VDIL
 * \param[in] p_virt_point_pos coordinates of the virtual point
 * when both coorindates(x,y) of p_virt_point_pos are equal to zero then a virtual point is added to simulate the warning behavior
 * and disregarding any existent point.
 * when both coordinates(x, y) of p_virt_point_pos are set to zero that means that a virtual point is removed and the warning
 * will be applied based on the existent points
 */
void DAPM_SetVirtualWarnTarget(const struct GL2D_point_S* p_virt_point_pos)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetVirtualWarnTarget);
#endif
    VDIM_SetVirtualWarnTarget(p_virt_point_pos);
}

/**
 * changes parts of the vdim configuration during runtime without performing a re-initialization of the VDIM(SECT)
 * module.
 *
 * Before calling this function the current setting should be read using #DAPM_GetSectReconfCfg().
 * Afterwards the desired parameter could be changed.
 * Parameters which can be changed are:
 *  \li sector-active flags,
 *  \li sector-borders (continuous / interval tone borders),
 *  \li trend configuration,
 *  \li acoustical configuration (without weak_ct_speaker_ctrl_value) or
 *  \li graphical configuration
 *
 * \param[in] p_sect_cfg pointer where the VDIL configuration-parameters shall be read from.
 *
 * \return \li \c TRUE if the changing of the parameters was successful, \li \c FALSE otherwise.
 */
bool_T DAPM_SetSectReconfCfg(const struct DAPM_sect_reconfig_S* p_sect_cfg)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetSectReconfCfg);
#endif
    bool_T ret_val = FALSE;
    if (NULL == p_sect_cfg)
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
    else
    {
        const struct sector_config_elem_S *front_sector_config_list = st_dapm_front_sector_cfg_list[st_dapm_fun_intern_data.vdi_intern_data.num_front_sect];
        const struct sector_config_elem_S *rear_sector_config_list = st_dapm_rear_sector_config_list[st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect];
        const struct sector_config_elem_S *side_sector_config_list = st_dapm_side_sector_config_list[st_dapm_fun_intern_data.vdi_intern_data.num_side_sect];
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.warn_strat_cfg.ws_acoust = p_sect_cfg->warn_strat_cfg.ws_acoust;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.warn_strat_cfg.ws_graph = p_sect_cfg->warn_strat_cfg.ws_graph;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.acoust_cfg.acoustical_border = p_sect_cfg->acoust_cfg.acoustical_border;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.acoust_cfg.acoustical_mapping = p_sect_cfg->acoust_cfg.acoustical_mapping;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.acoust_cfg.force_continuous_tone = p_sect_cfg->acoust_cfg.force_continuous_tone;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.acoust_cfg.is_dt_sync_req = p_sect_cfg->acoust_cfg.is_dt_sync_req;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.acoust_cfg.suppress_tone_vs_wd_in_ss = p_sect_cfg->acoust_cfg.suppress_tone_vs_wd_in_ss;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.ct_trend_strategy_front = p_sect_cfg->trend_cfg.ct_trend_strategy_front;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.ct_trend_strategy_left = p_sect_cfg->trend_cfg.ct_trend_strategy_left;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.ct_trend_strategy_rear = p_sect_cfg->trend_cfg.ct_trend_strategy_rear;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.ct_trend_strategy_right = p_sect_cfg->trend_cfg.ct_trend_strategy_right;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.ct_trend_strategy_vs_wd = p_sect_cfg->trend_cfg.ct_trend_strategy_vs_wd;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.it_trend_strategy_front = p_sect_cfg->trend_cfg.it_trend_strategy_front;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.it_trend_strategy_left = p_sect_cfg->trend_cfg.it_trend_strategy_left;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.it_trend_strategy_rear = p_sect_cfg->trend_cfg.it_trend_strategy_rear;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.it_trend_strategy_right = p_sect_cfg->trend_cfg.it_trend_strategy_right;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.trend_cfg.it_trend_strategy_vs_wd = p_sect_cfg->trend_cfg.it_trend_strategy_vs_wd;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.is_curb_suppression_active_front_rear = p_sect_cfg->is_curb_suppr_active_front_rear;
#if (F_DAS_DESTD_WARN_RECONF_HEIGHT == F_DAS_ON)
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.we_rel_cfg_front_rear.height_cam = p_sect_cfg->min_rel_height_fr_re_camera;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.we_rel_cfg_front_rear.height_uls_fusion = p_sect_cfg->min_rel_height_fr_re_uls_fusion;
#endif
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.is_curb_suppression_active_sides = p_sect_cfg->is_curb_suppr_active_side;
#if (F_DAS_DESTD_WARN_RECONF_HEIGHT == F_DAS_ON)
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.we_rel_cfg_sides.height_cam = p_sect_cfg->min_rel_height_side_camera;
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.we_rel_cfg_sides.height_uls_fusion = p_sect_cfg->min_rel_height_side_uls_fusion;
#endif
        st_dapm_fun_intern_data.vdi_intern_data.reconfig_obj.tube_safety_dist_cm = p_sect_cfg->tube_safety_dist_cm;
        SetSectItCtBorderSpaCfgFrRe(p_sect_cfg, VDIC_SPA_FRONT, front_sector_config_list, TRUE, st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        SetSectItCtBorderSpaCfgFrRe(p_sect_cfg, VDIC_SPA_REAR, rear_sector_config_list, TRUE, st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        SetSectItCtBorderSpaCfgFrRe(p_sect_cfg, VDIC_SPA_FRONT, front_sector_config_list, FALSE, st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        SetSectItCtBorderSpaCfgFrRe(p_sect_cfg, VDIC_SPA_REAR, rear_sector_config_list, FALSE, st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        SetSectItCtBorderSpaCfgSide(p_sect_cfg, side_sector_config_list, TRUE);
        SetSectItCtBorderSpaCfgSide(p_sect_cfg, side_sector_config_list, FALSE);
        SetSectActivitySpaCfg(p_sect_cfg, VDIC_SPA_FRONT, front_sector_config_list, st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        SetSectActivitySpaCfg(p_sect_cfg, VDIC_SPA_REAR, rear_sector_config_list, st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        SetSectActivitySpaCfg(p_sect_cfg, VDIC_SPA_LEFT, side_sector_config_list, st_dapm_fun_intern_data.vdi_intern_data.num_side_sect);
        st_dapm_fun_intern_data.vdi_intern_data.is_vdil_reconf_requested = TRUE;
        ret_val = TRUE;
    }
    return ret_val;
}

/**
 * Get sector configuration according to attached trailer hitch.
 * \param[in] spa Specifies the spatial allocation.
 * \param[in,out] p_sect_cfg Pointer to array of sector configuration.
 */
void DAPM_GetSectorSpaCfg(enum VDIC_spatial_alloc_E spa, struct SECT_sect_cfg_S* p_sect_cfg)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectorSpaCfg);
#endif
    VDIM_GetSectorSpaCfg(spa, p_sect_cfg);
}

/**
 * reads the current configuration parameters of VDIM which could be changed during runtime without performing a
 * re-initialization of the VDIM(SECT) module. All parameters which can not be changed will be filled with 0s.
 * Parameters which can be changed are:
 *  \li sector-active flags,
 *  \li sector-borders (continuous / interval tone borders),
 *  \li trend configuration,
 *  \li acoustical configuration (without weak_ct_speaker_ctrl_value) or,
 *  \li graphical configuration.
 *
 * \param[out] p_sect_cfg pointer to a buffer to be filled with the configuration-parameters from the sub-system.
 */
void DAPM_GetSectReconfCfg(struct DAPM_sect_reconfig_S* p_sect_cfg)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectReconfCfg);
#endif
    struct VDIC_sect_reconfig_S tmp_sect_cfg;
    (void)memset(&tmp_sect_cfg, 0, sizeof(tmp_sect_cfg));

    VDIM_GetSectReconfCfg(&tmp_sect_cfg);
    if (NULL != p_sect_cfg)
    {
        const struct sector_config_elem_S *front_sector_config_list = st_dapm_front_sector_cfg_list[st_dapm_fun_intern_data.vdi_intern_data.num_front_sect];
        const struct sector_config_elem_S *rear_sector_config_list = st_dapm_rear_sector_config_list[st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect];
        const struct sector_config_elem_S *side_sector_config_list = st_dapm_side_sector_config_list[st_dapm_fun_intern_data.vdi_intern_data.num_side_sect];
        /* Clear output struct */
        (void)memset(p_sect_cfg, 0, sizeof(struct DAPM_sect_reconfig_S));
        /* Fill directly-mapped elements */
        p_sect_cfg->warn_strat_cfg.ws_acoust                = tmp_sect_cfg.warn_strat_cfg.ws_acoust;
        p_sect_cfg->warn_strat_cfg.ws_graph                 = tmp_sect_cfg.warn_strat_cfg.ws_graph;
        p_sect_cfg->acoust_cfg.acoustical_border            = tmp_sect_cfg.acoust_cfg.acoustical_border;
        p_sect_cfg->acoust_cfg.acoustical_mapping           = tmp_sect_cfg.acoust_cfg.acoustical_mapping;
        p_sect_cfg->acoust_cfg.force_continuous_tone        = tmp_sect_cfg.acoust_cfg.force_continuous_tone;
        p_sect_cfg->acoust_cfg.is_dt_sync_req               = tmp_sect_cfg.acoust_cfg.is_dt_sync_req;
        p_sect_cfg->acoust_cfg.suppress_tone_vs_wd_in_ss    = tmp_sect_cfg.acoust_cfg.suppress_tone_vs_wd_in_ss;
        p_sect_cfg->trend_cfg.ct_trend_strategy_front       = tmp_sect_cfg.trend_cfg.ct_trend_strategy_front;
        p_sect_cfg->trend_cfg.ct_trend_strategy_left        = tmp_sect_cfg.trend_cfg.ct_trend_strategy_left;
        p_sect_cfg->trend_cfg.ct_trend_strategy_rear        = tmp_sect_cfg.trend_cfg.ct_trend_strategy_rear;
        p_sect_cfg->trend_cfg.ct_trend_strategy_right       = tmp_sect_cfg.trend_cfg.ct_trend_strategy_right;
        p_sect_cfg->trend_cfg.ct_trend_strategy_vs_wd       = tmp_sect_cfg.trend_cfg.ct_trend_strategy_vs_wd;
        p_sect_cfg->trend_cfg.it_trend_strategy_front       = tmp_sect_cfg.trend_cfg.it_trend_strategy_front;
        p_sect_cfg->trend_cfg.it_trend_strategy_left        = tmp_sect_cfg.trend_cfg.it_trend_strategy_left;
        p_sect_cfg->trend_cfg.it_trend_strategy_rear        = tmp_sect_cfg.trend_cfg.it_trend_strategy_rear;
        p_sect_cfg->trend_cfg.it_trend_strategy_right       = tmp_sect_cfg.trend_cfg.it_trend_strategy_right;
        p_sect_cfg->trend_cfg.it_trend_strategy_vs_wd       = tmp_sect_cfg.trend_cfg.it_trend_strategy_vs_wd;
        p_sect_cfg->is_curb_suppr_active_front_rear         = tmp_sect_cfg.is_curb_suppression_active_front_rear;
        p_sect_cfg->is_curb_suppr_active_side               = tmp_sect_cfg.is_curb_suppression_active_sides;
        p_sect_cfg->min_rel_height_fr_re_uls_fusion         = tmp_sect_cfg.we_rel_cfg_front_rear.height_uls_fusion;
        p_sect_cfg->min_rel_height_fr_re_camera             = tmp_sect_cfg.we_rel_cfg_front_rear.height_cam;
        p_sect_cfg->min_rel_height_side_uls_fusion          = tmp_sect_cfg.we_rel_cfg_sides.height_uls_fusion;
        p_sect_cfg->min_rel_height_side_camera              = tmp_sect_cfg.we_rel_cfg_sides.height_cam;
        p_sect_cfg->tube_safety_dist_cm                     = tmp_sect_cfg.tube_safety_dist_cm;
        /* Use inderct mapping of active, ct and it _borders*/
        GetSectItCtBorderSpaCfgFrRe(&tmp_sect_cfg, p_sect_cfg->sector_ct_border_cfg, VDIC_SPA_FRONT,
                                    front_sector_config_list, TRUE, st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        GetSectItCtBorderSpaCfgFrRe(&tmp_sect_cfg, p_sect_cfg->sector_ct_border_cfg, VDIC_SPA_REAR,
                                    rear_sector_config_list, TRUE, st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        GetSectItCtBorderSpaCfgFrRe(&tmp_sect_cfg, p_sect_cfg->sector_it_border_cfg, VDIC_SPA_FRONT,
                                    front_sector_config_list, FALSE, st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        GetSectItCtBorderSpaCfgFrRe(&tmp_sect_cfg, p_sect_cfg->sector_it_border_cfg, VDIC_SPA_REAR,
                                    rear_sector_config_list, FALSE, st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        GetSectItCtBorderSpaCfgSide(&tmp_sect_cfg, p_sect_cfg->sector_ct_border_cfg, side_sector_config_list, TRUE);
        GetSectItCtBorderSpaCfgSide(&tmp_sect_cfg, p_sect_cfg->sector_it_border_cfg, side_sector_config_list, FALSE);
        GetSectActivitySpaCfg(&tmp_sect_cfg, p_sect_cfg->sector_active_cfg, VDIC_SPA_FRONT, front_sector_config_list,
                            st_dapm_fun_intern_data.vdi_intern_data.num_front_sect);
        GetSectActivitySpaCfg(&tmp_sect_cfg, p_sect_cfg->sector_active_cfg, VDIC_SPA_REAR, rear_sector_config_list,
                            st_dapm_fun_intern_data.vdi_intern_data.num_rear_sect);
        GetSectActivitySpaCfg(&tmp_sect_cfg, p_sect_cfg->sector_active_cfg, VDIC_SPA_LEFT, side_sector_config_list,
                            st_dapm_fun_intern_data.vdi_intern_data.num_side_sect);
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}


#if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
/**
 * returns the calculated radius of the front wheel(s) (the outer radius for a track display -> driving tube).
 * \param[out] p_radius_mm Pointer to a buffer to be filled with the calculated radius (1bit=1mm).
 * \param[out] p_alloc Pointer to a buffer to be filled with the allocation (left/right) of the radius.
 */
void DAPM_GetTubeRadiusOuter(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeRadiusOuter);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if ((p_alloc != NULL) && (p_radius_mm != NULL))
    {
        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        if (driving_tube_rslt.outer_radius == U32_MAX)
        {
            *p_radius_mm = (u32) DAPM_TUBE_RADIUS_INFINITE;
        }
        else
        {
            *p_radius_mm = driving_tube_rslt.outer_radius;
            if (driving_tube_rslt.tube_turn_direction == VDIC_TD_RIGHT)
            {
                *p_alloc = DAPM_SPA_RIGHT;
            }
            else
            {
                *p_alloc = DAPM_SPA_LEFT;
            }
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

/**
 * returns the calculated radius of the rear wheel(s) (the inner radius for a track display -> driving tube).
 * \param[out] p_radius_mm Pointer to a buffer to be filled with the calculated radius (1bit=1mm).
 * \param[out] p_alloc Pointer to a buffer to be filled with the allocation (left/right) of the radius.
 */
void DAPM_GetTubeRadiusInner(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeRadiusInner);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if ((p_alloc != NULL) && (p_radius_mm != NULL))
    {
        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        if (driving_tube_rslt.inner_radius == U32_MAX)
        {
            *p_radius_mm = (u32) DAPM_TUBE_RADIUS_INFINITE;
        }
        else
        {
            *p_radius_mm = driving_tube_rslt.inner_radius;
            if (driving_tube_rslt.tube_turn_direction == VDIC_TD_RIGHT)
            {
                *p_alloc = DAPM_SPA_RIGHT;
            }
            else
            {
                *p_alloc = DAPM_SPA_LEFT;
            }
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

void DAPM_GetTubeRadiusCenter(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeRadiusCenter);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if ((p_alloc != NULL) && (p_radius_mm != NULL))
    {
        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        if (driving_tube_rslt.center_radius == U32_MAX)
        {
            *p_radius_mm = (u32) DAPM_TUBE_RADIUS_INFINITE;
        }
        else
        {
            *p_radius_mm = driving_tube_rslt.center_radius;
            if (driving_tube_rslt.tube_turn_direction == VDIC_TD_RIGHT)
            {
                *p_alloc = DAPM_SPA_RIGHT;
            }
            else
            {
                *p_alloc = DAPM_SPA_LEFT;
            }
        }
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

void DAPM_GetTubeInnerTurnPt(struct GL2D_point_S *inner_turn_pt)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeInnerTurnPt);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if (inner_turn_pt != NULL)
    {
        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        *inner_turn_pt = driving_tube_rslt.inner_turn_pt;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

void DAPM_GetTubeOuterTurnPt(struct GL2D_point_S *outer_turn_pt)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeOuterTurnPt);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if (outer_turn_pt != NULL)
    {
        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        *outer_turn_pt = driving_tube_rslt.outer_turn_pt;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}
#endif /* #if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON) */

/**
 * returns the acoustical-result of the VDIM module of the selected allocation.
 * \param[in] alloc spatial allocation (left/right/front/rear) of the acoustical result.
 * \param[out] p_acoustical_result a pointer to a buffer to be filled with the acoustical result data.
 */
void DAPM_GetSectorAcousticalResult(enum DAPM_spatial_alloc_E alloc,
                                    struct VDIC_acoustical_result_S *p_acoustical_result)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectorAcousticalResult);
#endif

    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);
    VDIC_SctGetAcousticalRslt(p_acoustical_result, VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc);
}

/**
 * returns the active acoustical region if a obstacle is within the specified spatial allocation.
 * \param[in] spatial_alloc specifies the spatial allocation for which to return the spatial allocation
 * \param[in] sector_group_idx specifies the sector group index for which to return the actoustical region.
 * \return the requested acoustical region.
 */
enum VDIC_acoustical_region_E DAPM_GetInfoSectAcoustRslt(enum VDIC_spatial_alloc_E spatial_alloc,
    u8 sector_group_idx)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetInfoSectAcoustRslt);
#endif

    return VDIC_SctGetInfoSectAcoustRslt(VDIM_GetOutputPtr()->p_indication_out, spatial_alloc, sector_group_idx);
}

/**
 * returns the interval control value for the speaker for acoustic output of the sector distances.
 *
 * Following ranges are implemented:
 * \li result = 255, i.e. no tone shall be played,
 * \li continuous tone border < result <= 254, i.e. an interval tone shall be played,
 * \li result = 0, i.e. an continuous tone shall be played.
 *
 * \note The return value also dependents on the current configured acoustical warning strategy of VDIL.
 *
 * \param[in] alloc spatial allocation (front/rear) of the returned speaker control value.
 *
 * \return the interval control value (calculated for a speaker).
 */
u8 DAPM_GetSpeakerCtrlValue(enum DAPM_spatial_alloc_E alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSpeakerCtrlValue);
#endif
    u8 ret_value;

    switch(alloc)
    {
    case DAPM_SPA_FRONT:
        ret_value = VDIC_SctGetSpeakerCtrlValue(VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_FRONT);
        break;
    case DAPM_SPA_REAR:
        ret_value = VDIC_SctGetSpeakerCtrlValue(VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_REAR);
        break;
    case DAPM_SPA_LEFT:
        ret_value = VDIC_SctGetSpeakerCtrlValue(VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_LEFT);
        break;
    case DAPM_SPA_RIGHT:
        ret_value = VDIC_SctGetSpeakerCtrlValue(VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_RIGHT);
        break;
    default:
        ret_value = 0xFF;
        /* not available in VDIM ! */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }

    return ret_value;
}

/**
 * returns the distance intended to be put out over the speaker before normalization to the measurement area.
 * This is intended for extra filtering e.g. to detect if an obstacle approaches within the continuous tone area.
 *
 * \note The return value also dependents on the current configured acoustical warning strategy of VDIL.
 *
 * \param[in] alloc spatial allocation (front/rear) of the returned distance.
 *
 * \return non-normalized distance for the UPA speaker in cm.
 */
u16 DAPM_GetSpeakerDistanceCm(enum DAPM_spatial_alloc_E alloc)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSpeakerDistanceCm);
#endif
    u16 temp_distance_mm;
    u16 ret_value;
    struct VDIC_acoustical_result_S ac_result;

    switch(alloc)
    {
    case DAPM_SPA_FRONT:
        VDIC_SctGetAcousticalRslt(&ac_result, VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_FRONT);
        temp_distance_mm = ac_result.acoustical_distance_mm;
        break;
    case DAPM_SPA_REAR:
        VDIC_SctGetAcousticalRslt(&ac_result, VDIM_GetOutputPtr()->p_indication_out, VDIC_SPA_REAR);
        temp_distance_mm = ac_result.acoustical_distance_mm;
        break;
    case DAPM_SPA_LEFT:
    case DAPM_SPA_RIGHT:
    default:
        temp_distance_mm = DAPM_DISTANCE_MAX;
        /* not available in VDIM ! */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        break;
    }

    /* special rounding of the mm value and convert to cm */
    ret_value = VDIC_SctConvertSectorDistToCm(temp_distance_mm);

    return ret_value;
}

/**
 * returns the warn-element of the selected sector (via spatial allocation and sector id).
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the warn-element data should be returned.
 * \param[out] p_warn_elem pointer to a buffer to be filled with the warn-element data of the specified sector.
 *
 * \return \li \c TRUE if the warn-element could be read, \li \c FALSE otherwise.
 */
bool_T DAPM_GetSectorWarnElem(enum DAPM_spatial_alloc_E alloc,
                              u8 sector_id,
                              struct CAPP_warn_element_S *p_warn_elem)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectorWarnElem);
#endif
    bool_T ret = FALSE;
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);

    VDIC_SctGetWarnElementSector(p_warn_elem, VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc, sector_id);
    if (p_warn_elem->type == CAPP_ET_OBSTACLE)
    {
        ret = TRUE;
    }
    return ret;
}

/******************************************************************************/
/**
 * Checks if the warn element reported by the sector is high and long
 *
 * \param[in]      alloc relevant spatial allocation, Range: [VDIC_SPA_FRONT .. VDIC_SPA_RIGHT], Resolution: N/A
 * \param[in]      sector_id sector index, Range: [0.. 255], Resolution: N/A
 * \return         TRUE if the warn element of the sector is high and long
 */
bool_T DAPM_IsLongHighObjInSector(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsLongHighObjInSector);
#endif
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);


    return VDIC_SctIsLongHighObjInSector(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc, sector_id);
}

/**
 * converts a sector-distance from mm to cm. Sector-distances in mm could be received by #DAPM_GetSectorDistance() or
 * #DAPM_GetSectorAcousticalResult().
 * \param[in] distance_mm distance in mm, Range: [0.. 65535].
 * \return \li \c distance in cm or \li MAX_U16 in case of no distance.
 */
u16 DAPM_ConvertSectorDistanceToCm(u16 distance_mm)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ConvertSectorDistanceToCm);
#endif
    return VDIC_SctConvertSectorDistToCm(distance_mm);
}

/**
 * returns the distance of the selected sector (via spatial allocation and sector id).
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the distance should be returned.
 * \param[in] dist_res resolution of the returned distance (mm or cm).
 *
 * \return the shortest distance of the selected sector (resolution depends on dist_res).
 */
u16 DAPM_GetSectorDistance(enum DAPM_spatial_alloc_E alloc,
                           u8 sector_id,
                           enum DAPM_dist_res_E dist_res)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectorDistance);
#endif
    u16 ret_value;
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);


    ret_value = VDIC_SctGetDistanceSectorMm(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc, sector_id);

    if (dist_res == DAPM_DR_CM)
    {
        ret_value = VDIC_SctConvertSectorDistToCm(ret_value);
    }

    return ret_value;
}

/**
 * returns the distance type of the selected sector (via spatial allocation and sector id).
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the distance type should be returned.
 *
 * \return the distance type of the selected sector.
 */
enum DAPM_sector_dist_type_E DAPM_GetSectorDistanceType(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSectorDistanceType);
#endif
    struct CAPP_warn_element_S   temp_warn_element;
    enum DAPM_sector_dist_type_E ret_value;

    if (DAPM_GetSectorWarnElem(alloc, sector_id,&temp_warn_element) != FALSE)
    {
        ret_value = DAPM_SDT_OBSTACLE;
    }
    else
    {
        ret_value = DAPM_SDT_UNKNOWN;
    }

    return ret_value;
}

#if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
/**
 * returns if the selected sector (selected via spatial allocation and sector id) is critical. Critical means
 * that an obstacle is inside the vehicle track.
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the critical-info should be returned.
 *
 * \return \li \c TRUE if the selected sector is critical, \li \c FALSE otherwise.
 */
bool_T DAPM_IsSectorCritical(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsSectorCritical);
#endif
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);


    return VDIC_SctIsSectorCriticalSector(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc,sector_id);
}
#if (A_DAS_ENABLE_CRIT_FLG_OPP_DIR == F_DAS_ON)
/**
 * returns if the selected sector (selected via spatial allocation and sector id) is critical in the opposite warning direction. Critical means
 * that an obstacle is inside the vehicle track.
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the critical-info should be returned.
 *
 * \return \li \c TRUE if the selected sector is critical in the opposite warning direction, \li \c FALSE otherwise.
 */
bool_T DAPM_IsSectorCriticalOppDir(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsSectorCriticalOppDir);
#endif
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);

    return VDIC_SctIsSectCritSectOppDir(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc, sector_id);
}
#endif
#endif /* #  if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON) */

#if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
/**
 * returns if the selected sector (selected via spatial allocation and sector id) is scanned. This is only
 * supported for the side sectors (spatial allocations left and right).
 * \param[in] alloc specifies the spatial allocation (left/right) of the sector.
 * \param[in] sector_id  identifier of the sector for which the scanned-info should be returned.
 *
 * \return \li \c TRUE if the selected sector is scanned, \li \c FALSE otherwise.
 */
bool_T DAPM_IsSectorScanned(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsSectorScanned);
#endif
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);

    return VDIC_SctIsSectorScanned(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc,sector_id);
}

/**
 * provides center of rotation of driving tube
 * \param[out] icor_pt  center of rotation point
 */

void DAPM_GetTubeCenterRotationPt(struct GL2D_point32_S *icor_pt)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTubeCenterRotationPt);
#endif
    struct VDIC_driving_tube_result_S driving_tube_rslt;

    if (icor_pt != NULL)
    {

        VDIC_SctGetDtResult(&driving_tube_rslt, VDIM_GetOutputPtr()->p_indication_out);
        *icor_pt = driving_tube_rslt.icor_pt;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
}

#endif

/**
 * returns if the selected sector (via spatial allocation and sector id) is active. Active means that the sector is
 * configured to process and is able to output data.
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector for which the active-info should be returned.
 *
 * \return \li \c TRUE if the selected sector is active, \li \c FALSE otherwise.
 */
bool_T DAPM_IsSectorActive(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsSectorActive);
#endif
    enum VDIC_spatial_alloc_E temp_vdic_alloc = ConvSpaDapm2Vdic(alloc);

    return VDIC_SctGetSectCurrActiveState(VDIM_GetOutputPtr()->p_indication_out, temp_vdic_alloc, sector_id);
}

/**
 * resets the selected sector (selected via spatial allocation and sector id).
 * \param[in] alloc specifies the spatial allocation (left/right/front/rear) of the sector.
 * \param[in] sector_id identifier of the sector to be reseted.
 *
 * \return \li \c TRUE if the sector could be reseted, \li \c FALSE otherwise.
 */
bool_T DAPM_ResetSector(enum DAPM_spatial_alloc_E alloc, u8 sector_id)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetSector);
#endif
    u8 temp_mask;
    bool_T return_value = FALSE;

    if (sector_id < 8)
    {
        temp_mask = (u8)(1 << sector_id);

        switch(alloc)
        {
        case DAPM_SPA_FRONT:
            if (sector_id < A_DAS_NUM_SECTORS_FRONT)
            {
                st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.front_sectors|= temp_mask;
                return_value = TRUE;
            }
            break;
        case DAPM_SPA_REAR:
            if (sector_id < A_DAS_NUM_SECTORS_REAR)
            {
                st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.rear_sectors |= temp_mask;
                return_value = TRUE;
            }
            break;
        case DAPM_SPA_RIGHT:
            if (sector_id < A_DAS_NUM_SECTORS_SIDE)
            {
                st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.right_sectors |= temp_mask;
                return_value = TRUE;
            }
            break;
        case DAPM_SPA_LEFT:
            if (sector_id < A_DAS_NUM_SECTORS_SIDE)
            {
                st_dapm_fun_intern_data.vdi_intern_data.reset_sect_mask.left_sectors |= temp_mask;
                return_value = TRUE;
            }
            break;
        default:
            break;
        }
    }
    return return_value;
}

/**
 * resets sides and scan state
 *
 * \return \li \c nothing
 */
void DAPM_ResetSideAndScanState(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ResetSideAndScanState);
#endif
    st_dapm_fun_intern_data.vdi_intern_data.is_reset_sides_and_scan_req = TRUE;
}


/**
 * informs the application if the acoustical warning strategy is driving tube dependent or not.
 *
 * \return \li \c TRUE if the warn_strategy is of type "driving tube dependent", \li \c FALSE otherwise.
 */
bool_T DAPM_IsSectorAcoustWarnStratDt(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsSectorAcoustWarnStratDt);
#endif
    struct VDIC_warn_strat_acoust_graph_S temp_warn_strat;
    bool_T ret_value;

    /* to be implemented as VDIC interface */
    VDIM_GetWarnStrategy(&temp_warn_strat);

    switch(temp_warn_strat.ws_acoust)
    {
    case VDIC_WS_DIRECT:
        ret_value = FALSE;
        break;
    case VDIC_WS_DIRECT_TUBE:
    case VDIC_WS_DIRECT_EXT_TUBE:
        ret_value = TRUE;
        break;
    default:
        /* not supported */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        ret_value = FALSE;
        break;
    }

    return ret_value;
}

/**
 * provides the corresponding spatial allocation and sector index of the given point.
 *
 * \param[in] p_inp_pt a pointer to a buffer where provided point data to calculate the spatial allocation and sector
 *                              index can be read from.
 * \param[out] p_rslt_1 a pointer to a buffer to be filled with the first result.
 * \param[out] p_rslt_2 a pointer to a buffer to be filled with the second result.
 * \return number of provided results (0..2).
 */

u8 DAPM_GetSpatialAllocAndSectIdx(const struct GL2D_point_S *p_inp_pt, struct VDIC_spa_idx_rslt_S *p_rslt_1,
                                  struct VDIC_spa_idx_rslt_S *p_rslt_2)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetSpatialAllocAndSectIdx);
#endif

    return VDIC_SctGetSpaAllocAndSectIdx(p_rslt_1, p_rslt_2, p_inp_pt, VDIM_GetOutputPtr()->p_spa_idx_out);
}

/**
 * returns the minimal distance in mm of the sectors in the requested spatial allocation. Determines the minimal
 * distance according to the requested spatial allocation. The interface supports the spatial allocations
 * #CAPP_SPA_FRONT, #CAPP_SPA_REAR, #CAPP_SPA_LEFT and #CAPP_SPA_RIGHT. If another spatial allocation is requested
 * an assert is triggered.
 *
 * \param[in] spatial_allocation requested spatial allocation, Range: [#CAPP_SPA_FRONT, #CAPP_SPA_REAR,
 *                 #CAPP_SPA_LEFT, #CAPP_SPA_RIGHT]
 * \return the minimal distance of the requested spatial allocation, Range: [0, 65535], Resolution: 1mm
 */

u16 DAPM_GetMinDistSpatialAlloc(enum CAPP_spatial_alloc_E spatial_allocation)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetMinDistSpatialAlloc);
#endif
    u16 temp_min_dist_spatial_alloc;

    switch(spatial_allocation)
    {
    case CAPP_SPA_FRONT:
        temp_min_dist_spatial_alloc = st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_front;
        break;
    case CAPP_SPA_REAR:
        temp_min_dist_spatial_alloc = st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_rear;
        break;
    case CAPP_SPA_LEFT:
        temp_min_dist_spatial_alloc = st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_left;
        break;
    case CAPP_SPA_RIGHT:
        temp_min_dist_spatial_alloc = st_dapm_fun_intern_data.vdi_intern_data.min_dist_spa_right;
        break;
    default:
        /* the supported spatial allocations are front, rear, left and right */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        temp_min_dist_spatial_alloc = U16_MAX;
        break;
    }

    return temp_min_dist_spatial_alloc;
}

/**
 * returns the minimal distance in mm of the sectors on the requested bumper. Determines the minimal distance according
 * to the requested bumper. The interface supports the spatial allocations #CAPP_SPA_FRONT and #CAPP_SPA_REAR. If
 * another spatial allocation is requested an assert is triggered.
 *
 * \param[in] bumper Requested bumper, Range: [#CAPP_SPA_FRONT, #CAPP_SPA_REAR]
 *
 * \return the minimal distance of the requested bumper, Range: [0, 65535], Resolution: 1mm
 */

u16 DAPM_GetMinDistBumper(enum CAPP_spatial_alloc_E bumper)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetMinDistBumper);
#endif
    u16 temp_min_dist_bumper;

    switch(bumper)
    {
    case CAPP_SPA_FRONT:
        temp_min_dist_bumper = st_dapm_fun_intern_data.vdi_intern_data.min_dist_bpr_front;
        break;
    case CAPP_SPA_REAR:
        temp_min_dist_bumper = st_dapm_fun_intern_data.vdi_intern_data.min_dist_bpr_rear;
        break;
    default:
        /* the supported bumper are front and rear */
        XDAPM_FUN_ERRT(FALSE, ERRT_ASSERT);
        temp_min_dist_bumper = U16_MAX;
        break;
    }

    return temp_min_dist_bumper;
}

/**
 * Returns all sector distances (maximum configuration --> DAPM_MAX_SECTORS) in the provided array sector_distances_cm
 * for diagnosis output in VDT. If a sector does not exist the distance is set to U16_MAX. The regular distances are
 * limited to U16_MAX - 1.
 * \param[out] sector_distances_cm a pointer to the array to store the sector distances. Must contain DAPM_MAX_SECTORS
 *             elements
 * \param[in] length specifies the size of the array sector_distances_cm. Must be DAPM_MAX_SECTORS.
 */
void DAPM_GetAllSectorDistances(u16 *sector_distances_cm, u8 length)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetAllSectorDistances);
#endif
    if ((sector_distances_cm == NULL) || (length != DAPM_MAX_SECTORS))
    {
        XDAPM_FUN_ERRT(FALSE, ERRT_HIGH);
    }
    else
    {
        /* initialize all distances to U16_MAX --> sector not available */
        (void)memset(&sector_distances_cm[0], U16_MAX, DAPM_MAX_SECTORS * sizeof(sector_distances_cm[0]));

        GetSectorDistances(DAPM_SPA_FRONT, sector_distances_cm);
        GetSectorDistances(DAPM_SPA_LEFT, sector_distances_cm);
        GetSectorDistances(DAPM_SPA_RIGHT, sector_distances_cm);
        GetSectorDistances(DAPM_SPA_REAR, sector_distances_cm);
    }
}

#ifdef DESTD_RENAULT
/**
 * informs the application if the GSR Area is occupied or not.
 *
 * \return \li \c TRUE informs the application if the GSR Area is occupied.", \li \c FALSE otherwise.
 */
bool_T DAPM_IsGsrAreaOccupied(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_IsGsrAreaOccupied);
#endif
    return VDIM_IsGsrAreaOccupied();
}
#endif

#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)

void DAPM_GetTireCurbDistanceInfo(struct VDIC_tire_curb_distance_info_S* p_tire_curb_collision_info)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetTireCurbDistanceInfo);
#endif
    if(p_tire_curb_collision_info!=NULL)
    {
        const struct VDIC_tire_curb_distance_info_S *p_tire_curb_output;
        p_tire_curb_output = VDIM_GetOutputPtr()->p_tcdw_out;
        p_tire_curb_collision_info->fl_data.dist_mm = p_tire_curb_output->fl_data.dist_mm;
        p_tire_curb_collision_info->fl_data.opp_dist_mm = p_tire_curb_output->fl_data.opp_dist_mm;
        p_tire_curb_collision_info->fl_data.crit = p_tire_curb_output->fl_data.crit;
        p_tire_curb_collision_info->fl_data.opp_crit = p_tire_curb_output->fl_data.opp_crit;
        p_tire_curb_collision_info->fr_data.dist_mm = p_tire_curb_output->fr_data.dist_mm;
        p_tire_curb_collision_info->fr_data.opp_dist_mm = p_tire_curb_output->fr_data.opp_dist_mm;
        p_tire_curb_collision_info->fr_data.crit = p_tire_curb_output->fr_data.crit;
        p_tire_curb_collision_info->fr_data.opp_crit = p_tire_curb_output->fr_data.opp_crit;
        p_tire_curb_collision_info->rl_data.dist_mm = p_tire_curb_output->rl_data.dist_mm;
        p_tire_curb_collision_info->rl_data.opp_dist_mm = p_tire_curb_output->rl_data.opp_dist_mm;
        p_tire_curb_collision_info->rl_data.crit = p_tire_curb_output->rl_data.crit;
        p_tire_curb_collision_info->rl_data.opp_crit = p_tire_curb_output->rl_data.opp_crit;        
        p_tire_curb_collision_info->rr_data.dist_mm = p_tire_curb_output->rr_data.dist_mm;
        p_tire_curb_collision_info->rr_data.opp_dist_mm = p_tire_curb_output->rr_data.opp_dist_mm;
        p_tire_curb_collision_info->rr_data.crit = p_tire_curb_output->rr_data.crit;
        p_tire_curb_collision_info->rr_data.opp_crit = p_tire_curb_output->rr_data.opp_crit;
    }
    else
    {
        XDAPM_FUN_ERRT(FALSE,ERRT_HIGH);
    }
}
#endif

#endif

static void DAPM_ClearDcFlags(void)
{
#if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)
    /* Init dual core flags */
    gmpm_dc_is_gmpm_data_ready_tsk0 = FALSE;
    dc_stop_wait_for_task0 = FALSE;
    gmpm_task1_in_progress = FALSE;
#endif /* (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON) */
}

#  if (F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)

void DAPM_StopWait(void)
{
    dc_stop_wait_for_task0 = TRUE;
}

void DAPM_FunFinishTask1AndReturn(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_FunFinishTask1AndReturn);
#endif
    /* Wait for task1 to finish */
    while (gmpm_task1_in_progress == TRUE)
    {
        
    }
}

void DAPM_FunUpdateTask1(void)
{
    gmpm_task1_in_progress = TRUE;

# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StartMeasurement(XRUTM_DAPM_FUN_CORE2_START_WAIT);
# endif

#if ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) &&(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    while (FALSE == gmpm_dc_is_gmpm_data_ready_tsk0)
    {
        if (TRUE == dc_stop_wait_for_task0)
        {

            DAPM_ClearDcFlags();

# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
            RUTM_StopMeasurement(XRUTM_DAPM_FUN_CORE2_START_WAIT);
# endif /*(F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)*/

            return;
        }
    }
# endif/*((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) &&(F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/

# if (F_DAS_RUNTIME_MEASUREMENT_1 == F_DAS_ON)
    RUTM_StopMeasurement(XRUTM_DAPM_FUN_CORE2_START_WAIT);
# endif

#if ((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) && (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
    if (NULL != &st_dapm_fun_intern_data.gmpm_input) 
    {
        GMPM_Update(&st_dapm_fun_intern_data.gmpm_input, &st_dapm_fun_intern_data.gmpm_output);
    }
    else 
    {
        XDAPM_FUN_ERRT(&st_dapm_fun_intern_data.gmpm_input != NULL, ERRT_ASSERT);
    }
# endif/*((F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) && (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)*/
   
    /* Clear dual-core processing flags */
    DAPM_ClearDcFlags();
}
# endif/*(F_DAS_MAP_2ND_CORE_1  == F_DAS_ON)*/
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
void DAPM_ColFillContourZipyData(struct COLC_zpy_contour_S *p_temp_contour)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_ColFillContourZipyData);
#endif
    COLM_FillContourZipyData(p_temp_contour);
}
#  endif
#endif

#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
void DAPM_SetFlankBraking(bool_T activate_flank)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetFlankBraking);
#endif
    COLM_SetFlankBraking(activate_flank);
}

/**
 * @brief specify a virtual obstacle for aPDC in a particular position of the vehicle on the object map
 * @param virt_point_pos : virtual point position
 * @requirements
 * @reqnd
 * @verification
 * @vrevw
 */
void DAPM_SetVirtualBrakeTarget(struct GL2D_point_S* virt_point_pos)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetVirtualBrakeTarget);
#endif
    COLM_SetVirtualBrakeTarget(virt_point_pos);
}


void DAPM_SetDTCSafetyOffsetPedestriansFreedrive(const u8 size_cm)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_SetDTCSafetyOffsetPedestriansFreedrive);
#endif
    COLM_SetDTCSafetyOffsetPedestriansFreedrive(size_cm);
}

#endif

#endif /*(F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)*/

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * \brief Gets the tire curb distances.
 *
 * \details This function gets the tire curb distances.
 *
 * \return The tire curb distances.
 *
 * \requirements
 * \req{SwDD_DAPM, 427}
 * \req{SwDD_DAPM, 428}
 * \req{SwDD_DAPM, 429}
 * \req{SwDD_DAPM, 430}
 * \req{SwDD_DAPM, 431}
 * \req{SwDD_DAPM, 432}
 * \req{SwDD_DAPM, 433}
 * \req{SwDD_DAPM, 434}
 * \verification
 * \vsoft
 */
struct CAPP_TireCurbDistances_S DAPM_GetManeuverTireCurbDist(void)
{
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) && ((F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON))
    DAPM_LOG_CALL(DAPM_FID_DAPM_GetManeuverTireCurbDist);
#endif

    struct CAPP_TireCurbDistances_S curb_dist;

    (void)memset(&(curb_dist), 0, sizeof(curb_dist));
    curb_dist.front_right.dist_mm = SI16_MAX;
    curb_dist.front_left.dist_mm = SI16_MAX;
    curb_dist.rear_right.dist_mm = SI16_MAX;
    curb_dist.rear_left.dist_mm = SI16_MAX;

    switch (st_dapm_fun_intern_data.man_op_data.active_operator)
    {
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
    case DAPM_AO_PATH_FOLLOW:
    case DAPM_AO_P4UHOME:
    case DAPM_AO_UNDO_EXPLORATION:
    {
        PFLC_GetDTCurbOutput(&curb_dist);
    }
    break;
#  endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    case DAPM_AO_PARKING:
    {
        MOPM_GetMCLFOutput(&curb_dist);
    }
    break;
#  endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */
#  if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON))
    case DAPM_AO_EXPLORATION_MODE:
    {
        MEXP_GetDistanceToCurb(&curb_dist);
    }
#  endif /* F_DAS_EXPLORATION_MODE_2 == F_DAS_ON */
    default:
        break;
    }

    return curb_dist;
}
#endif/* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)*/
