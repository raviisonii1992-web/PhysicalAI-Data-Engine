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

/** \file DAPM_FUN.H
 *
 * \brief Distibuted integration of the functional modules into DAPM.
 */

#ifndef DAPM_FUN_H_
#define DAPM_FUN_H_

#include "gl2d_types.h"

#include "dapm_cfg.h"
#include "dapm_typ.h"
#include "dapm_svc.h"   /* Service functions. */

/* TODO(AM): Temporarily needed as the datatype for sending the GIT hash info are stored in here */
#include "dapm_zpy.h"

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  include "objc.h"
#endif
#if ((F_DAS_SECTOR_1 == F_DAS_ON) || (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON))
#  include "vdic.h"
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
#  include "sect_cfg.h"
#endif

#if  (F_DAS_MAP_LINEMARKS_1 == F_DAS_ON)
#  include "objc_cam_inp.h"
#endif

#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
#  include "efex.h"
#endif

#if ((F_DAS_MAP_STA_CNN_SLOTS_1 == F_DAS_ON) || (F_DAS_MAP_SVC_BOX_3_5 == F_DAS_ON) || (F_DAS_MAP_SVC_LINES_3_5 == F_DAS_ON))
#  include "objc_cam_inp_cv3_5.h"
#endif

#if (F_DAS_MAP_NFORM_STATIC_INPUT_1 == F_DAS_ON) || (F_DAS_MAP_CV3_DYN_INPUT_1 == F_DAS_ON) || \
    (F_DAS_MAP_CV3_PSMD_INP_1 == F_DAS_ON) || (F_DAS_MAP_STA_CNN_CURBS_1 == F_DAS_ON)
#  include "objc_cam_inp_cv3.h"
#endif

#if (F_DAS_MAP_RADAR_CAN_FD_INPUT_1 == F_DAS_ON)
#  include "objc_rad.h"
#endif

#if (F_DAS_MAP_LIDAR_INPUT_FEAT_1 == F_DAS_ON)
#  include "objc_lsr.h"
#endif


#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
#  include "vtrc.h"
#endif
#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  include "dapm_fun_zpy.h"
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON)
#  if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#    include "objc_zpy.h"
#  endif
#  if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
#    include "filc_zpy.h"
#  endif
#  if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
#    include "colc_zpy.h"
#  endif
#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#    include "pflc_zpy.h"
#  endif
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#    include "mopc_zpy.h"
#  endif
#  if (F_DAS_SECTOR_1 == F_DAS_ON)
#    include "vdic_zpy.h"
#  endif
#  include "spoc.h"

#  if (F_DAS_GRID_MAP_PATH_SEARCH_1 == F_DAS_ON)
#    include "gmpm_zpy.h"
#  endif

#  if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#    include "vtrm_zpy.h"
#  endif

#  if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
#    include "vtrc_slm.h"
#  if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
#    include "objc_vslm.h"
#  endif /* (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */
#  if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#    include "vtrc_vslam_common_cv3_5.h"
#    if (F_DAS_P4U_HOME_1 == F_DAS_ON)
#      include "vtrc_vslam_p4uh_cv3_5.h"
#    endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#    if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
#      include "vtrc_vslam_bda_cv3_5.h"
#    endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#  endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */
#endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */
#  if (F_DAS_MAP_LOC_FUSION_1 == F_DAS_ON)
#    include "objm_vloc.h"
#  endif

#  if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#    include "hmic_zpy.h"
#  endif

#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
# include "vtrc.h"
#endif

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
# include "vtrc_me.h"
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#  include "mopc_pok.h"
#endif

#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) || (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON) ||\
     (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON))
#  include "odoc.h"
#endif

#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#  include "colc_ths.h"
#endif
#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
#  include "colc_exp.h"
#endif

#if ((F_DAS_PARK_PARA_BW_2 == F_DAS_ON) || \
     (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || \
     (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || \
     (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON) || \
     (F_DAS_OBJECT_CLOUD_BROADCAST_1 == F_DAS_ON))
#  include "filc_psl.h"
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
#  include "filc_psl.h"
# include "film.h"
#endif

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
#  include "thim.h"
#endif

#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) || (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
#  include "objc_cam_inp_trailer_cv3_5.h"
#endif
#if (F_DAS_HMIH_PLATFORM_1 == F_DAS_ON)
#  include "hmic.h"
#endif

#if (F_DAS_VCTL_PLATFORM_1 == F_DAS_ON)
#  include "dapm_f_v.h"
#endif

#ifdef __cplusplus
extern "C"
{
#endif

/******************************************************************************/
/*                 Definition of exported symbolic constants                  */
/******************************************************************************/
/* defines the value for the maximum distance (no distance available) */
#define DAPM_DISTANCE_MAX 65535

#define DAPM_MAX_SECTORS 28

#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
#define HYST_TC_OBJ_ENTRY_DEFAULT_MS    80
#define HYST_TC_OBJ_EXIT_DEFAULT_MS    240
#endif


/******************************************************************************/
/*                Definition of exported function like macros                 */
/******************************************************************************/
/******************************************************************************/
/*         Definition of exported types (typedef, enum, struct, union)        */
/******************************************************************************/
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * defines all possible goal alignments of the goal position of an active parking maneuver.
 */
enum DAPM_goal_align_E
{
    DAPM_GA_UNKNOWN = 0, /**< unknown goal alignment */
    DAPM_GA_SUPPRESS,    /**< slot was suppressed */
    DAPM_GA_OBJ_CENTER,  /**< align to end object of the slot */
    DAPM_GA_OBJ_END,     /**< align to end object of the slot */
    DAPM_GA_OBJ_START,   /**< align to start object of the slot */
    DAPM_GA_LINE_CENTER, /**< align to end line of the slot */
    DAPM_GA_LINE_END,    /**< align to end line of the slot */
    DAPM_GA_LINE_START,   /**< align to start line of the slot */
    DAPM_GA_VEHICLE_AXIS /**< align to POI of the car */
};

/**
 * defines all possible maneuver strategies to be used as an index into goal_alignment and pos_ok_info parameter
 * of struct DAPM_park_slot_info_S.
 * \see DAPM_park_slot_info_S
 */
enum DAPM_possible_ms_list_E
{
    DAPM_MS_PAB_OAF = 0, /**< parallel backward in or parallel forward out */
    DAPM_MS_PEB_OEB,     /**< perpendicular backward in or perpendicular backward out */
    DAPM_MS_PEF_OEF,     /**< perpendicular forward in or perpendicular forward out */
    DAPM_MS_GPF,         /**< garage parking forward */
    DAPM_MS_NUM          /**< number of possible outparking maneuvers */
};

#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * defines the different sector distance units.
 */
enum DAPM_dist_res_E
{
    DAPM_DR_MM = 0, /**< mm resolution */
    DAPM_DR_CM      /**< cm resolution */
};

/**
 * defines the different sector distance types.
 */
enum DAPM_sector_dist_type_E
{
    DAPM_SDT_UNKNOWN = 0, /**< unknown distance e.g. after initialization or sensor failure */
    DAPM_SDT_FREESPACE,   /**< detected nothing up to that distance (verified free distance) */
    DAPM_SDT_OBSTACLE     /**< distance to object */
};

/**
 * defines DAPM specific spatial allocations used by different interfaces as parameter or return type.
 */
enum DAPM_spatial_alloc_E
{
    DAPM_SPA_UNKNOWN = 0, /**< unknown spatial allocation */
    DAPM_SPA_FRONT,       /**< front spatial allocation */
    DAPM_SPA_REAR,        /**< rear spatial allocation */
    DAPM_SPA_LEFT,        /**< left spatial allocation */
    DAPM_SPA_RIGHT        /**< right spatial allocation */
};
#endif

enum DAPM_slot_state_E
{
    DAPM_SS_UNKOWN = 0,
    DAPM_SS_FREE,
    DAPM_SS_OCCUPIED
};

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * defines the pos-ok information structure. A slot has pos ok if the MOPL subsystem has found a path to park into
 * this parking slot.
 */
struct DAPM_pos_ok_info_S
{
    enum MOPC_no_posok_reason_E no_pos_ok_reason; /**< if there is no pos-ok of a slot this parameter contains the
                                                       reason. */

    enum MOPC_pos_ok_E pos_ok_typ;                /**< pos_ok type */
};
#  endif

/**
 * defines the data for a parking slot information element.
 * \see DAPM_GetParkSlotInfo
 */
struct DAPM_park_slot_info_S
{
    /** 
     * car pos (x) relative to slot X-coordinate
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 veh_x_mm;
    /** 
     * car pos (x) relative to slot X-coordinate
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 veh_y_mm;
    /** 
     * car pos (theta-angle) relative to slot
     * Unit: deg
     * Resolution: 360 / 2^16
     */
    u16 veh_theta_u16f;
    /** 
     * length of the parking slot 
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
    */
    u16 length_mm;
    /** 
     * start depth of the parking slot
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
     */
    u16 depth_start_mm;
    /** 
     * end depth of the parking slot 
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
     */
    u16 depth_end_mm;
#  if (F_DAS_SLOT_DETECTION_3 == F_DAS_ON)
    /** 
     * distance to the confirmed position in CM
     * Unit: N/A
     * Resolution: 1
     * Range: [0, U16_MAX]
     */
    u16 dist_to_confirm_pos_cm;
#endif
    /** 
     * info if a curb is detected 
     * Unit : millimeter
     * Resolution: 1 millimeter
     * Range: [SI16_MIN, SI16_MAX]
     */
    bool_T is_curb_detected;
    /** 
     * info if a wall is detected 
     * TRUE: there is wall detected
     * FALSE: no wall detected
     */
    bool_T is_wall_detected;
    /** 
     * info if the requested slot is a garage slot or not. 
     * TRUE: the req. slot is a gerage 
     * FALSE: the req. slot not a garage 
     */
    bool_T is_garage;
    /** 
     * allocation of the slot 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_spatial_alloc_E allocation;
    /** 
     * possible goal alignments 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum DAPM_goal_align_E goal_alignment[DAPM_MS_NUM];
    /** 
     * parking slot id for freeze 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    u8 slot_id;
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    /** 
     * possible pos ok information
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A 
     */
    struct DAPM_pos_ok_info_S pos_ok_info[DAPM_MS_NUM];
#  endif
    /** 
     * the alignment of the slot 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_slot_align_E slot_align;
    /** 
     * type of the slot: real or virtual 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_slot_type_E slot_type;
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    /** 
     * distance to reach PosOk 
     * Unit: N/A
     * Resolution: 1
     * Range: [SI16_MIN, SI16_MAX]
     */
    si16 distance_to_posok[DAPM_MS_NUM];
#    if (F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_BW_3 == F_DAS_ON)
    /** 
     * Variable to save the number of steps of perpendicular backward maneuver 
     * Unit: N/A
     * Resolution: 1
     * Range: [U8_MIN, U8_MAX]
     */
    u8 mpeb_num_of_steps;
#    endif
#    if (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)
    /** 
     * Variable to save the number of steps of perpendicular forward maneuver 
     * Unit: N/A
     * Resolution: 1
     * Range: [U8_MIN, U8_MAX]
     */
    u8 mpef_num_of_steps;
#    endif
#  endif
    /** 
     * goal frame to slot 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_frame_S goal_frame_to_slot[DAPM_MS_NUM];
#  if (F_DAS_PARK_TARGET_POS_VISU_1 == F_DAS_ON)
    /** 
     * Smoothed goal frame to vehicle for HMI 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct GL2D_frame_S hmi_goal_frame_to_veh[DAPM_MS_NUM];
#  endif
    /** 
     * curb alignment 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum FILC_psl_goal_over_side_obj_E curb_alignment[DAPM_MS_NUM];
    /**
     * Defines start obj. types of objects, which may confine a parking slot.
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_obj_type_E start_obj_type;
    /**
     * Defines end obj. types of objects, which may confine a parking slot.
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_obj_type_E end_obj_type;
    /**
     * abort if ground line detected or not
     * TRUE: there is ground line detected
     * FALSE: there is no ground line detected
     */
    bool_T is_ground_line_detected;
    /**
     * A flag that indicates whether the slot is a fishbone or not
     * Unit: bool
     * Resolution: -
     * Range: [TRUE, FALSE]
     */
    bool_T is_fishbone;
};
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
/**
 * defines the data of the auto-choose filter. The auto-choose filter can be used to set a certain alignment and side
 * to detect default parking slots and maneuvers. After the auto-choose calculation the results are represented by
 * #DAPM_auto_choose_result_S.
 * \see DAPM_auto_choose_result_S
 */
struct DAPM_auto_choose_filter_S
{
    enum CAPP_side_E side;              /**< the side allocation for the auto-choose filter. */
    enum CAPP_maneuver_strategy_E auto_choose_maneuver; /**<  the maneuver needed for auto choose */

};

/**
 * defines the auto-choose result, i.e. the system proposal of the default maneuver strategy, default slot id and
 * default spatial allocation of the slot to park to.
 */
struct DAPM_auto_choose_result_S
{
    /** 
     * pos ok information 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
#  if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    struct DAPM_pos_ok_info_S pos_ok_info;
#endif
    /** 
     * distance to reach PosOk
     * Unit: N/A
     * Resolution: 1
     * Range: [SI16_MIN, SI16_MAX] 
     */
    si16 distance_to_posok;
    /** 
     * the chosen default maneuver strategy for the chosen slot 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_maneuver_strategy_E ms; 
    /**
     * the chosen default spatial allocation for the chosen slot
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum CAPP_spatial_alloc_E alloc;  
    /** 
     * the chosen slot ID 
     * Unit: N/A
     * Resolution: 1
     * Range: [U8_MIN, U8_MAX]
     */
    u8 slot_id;                       
};
#endif

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
struct DAPM_zipy2_cfg_S
{
    bool_T send_uls_replay_data;
    bool_T send_functional_data;
};
#endif

#if (F_DAS_SECTOR_1 == F_DAS_ON)
/**
 * configuration structure to configure dedicated SECT 
 * parameters during runtime  without having a reset 
 * of the SECT results
 */
struct DAPM_sect_reconfig_S
{
    /**
     * Configuration structure of warn strategy for acoustical and graphical.
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct VDIC_warn_strat_acoust_graph_S warn_strat_cfg;
    
    /**
     * Configuration structure of acoustical configuration without warn strategy.
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct VDIC_acoust_cfg_no_warn_strat_S acoust_cfg;
    
    /**
     * Configuration structure for ct and it trend strategies for different allocations
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct VDIC_trend_cfg_S trend_cfg;
    
    /**
    * array to configure continous tone borders.
    * the continous tone border configuration is just 
    * provided for the left side of the vehicle, the 
    * right side is mirrored accordingly.
    * index 0 to 3 => front sectors, from left to right
    * index 4 to 7 => rear sectors, from left to right
    * index 8 to 15  => side sectors, from front to rear
    * Unit: mm
    * Resolution: 1
    * Range: [0, 65535]
    */  
    u16 sector_ct_border_cfg[16];
    
    /**
    * array to configure interval tone borders.
    * the interval tone border configuration is just 
    * provided for the left side of the vehicle, the 
    * right side is mirrored accordingly.
    * index 0 to 3 => front sectors, from left to right
    * index 4 to 7 => rear sectors, from left to right
    * index 8 to 15 => side sectors, from front to rear
    * Unit: mm
    * Resolution: 1
    * Range: [0, 65535]
    */
    u16 sector_it_border_cfg[16];

    /**
    * configuration of minimal relevant height for uls 
    * only or fused obstacles in front and rear.
    */
    enum FILC_height_filter_E min_rel_height_fr_re_uls_fusion;
    
    /**
     * configuration of minimal relevant height for uls 
     * only or fused obstacles on the sides.
     */
    enum FILC_height_filter_E min_rel_height_side_uls_fusion;

    /**
    * configuration of minimal relevant height for camera 
    * only obstacles in front and rear.
    */
    enum FILC_height_filter_E min_rel_height_fr_re_camera;

    /**
     * configuration of minimal relevant height for camera
     *  only obstacles on the sides.
     */
    enum FILC_height_filter_E min_rel_height_side_camera;

    /**
     * array to configure sector active flags.
     * the sector active configuration is just 
     *provided for the left side of the vehicle, 
     * the right side is mirrored accordingly.
     * index 0 to 3 => front sectors, from left to right
     * index 4 to 7 => rear sectors, from left to right
     * index 8 to 15 => side sectors, from front to rear
     * Unit: -
     * Resolution: 1
     * Range: [FALSE, TRUE]
    **/
    bool_T sector_active_cfg[16];

    /**
    * configuration to enable curb suppression in 
    * front and rear.
    * Unit: -
    * Resolution: -
    * Range: [FALSE, TRUE]
    */
    bool_T is_curb_suppr_active_front_rear;

    /**
    * configuration to enable curb suppression 
    * on the sides
    * Unit: -
    * Resolution: -
    * Range: [FALSE, TRUE]
    */
    bool_T is_curb_suppr_active_side;

    /**
    * configuration to set the safety distance of 
    * the driving tube.
    * Unit: cm
    * Resolution: 1
    * Range: [0, 255]
    */
    u8 tube_safety_dist_cm;
};
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
struct DAPM_replay_status_S
{
    /**
     * The target Slot data.
     * Only updated when replaying a TP4U trajectory.
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
    struct VTRC_target_slot_S target_slot;
    /**
     * The current deviation from the original path.
     * Only updated when replaying a TP4U/BDAv2 trajectory.
     * Unit: millimeter
     * Resolution: 1 millimeter
     * Range: [U32_MIN, U32_MAX]
     */
   u32 current_avoidance_dist_mm;

   /**
     * The replay distance since the last localization for the BDA path.
     * Only updated when replaying a TP4U trajectory.
     * Unit: millimeter
     * Resolution: 1 millimeter
     * Range: [U32_MIN, U32_MAX]
     */
   u32 replay_dist_since_last_loc_mm;

   /**
     * The contour deviation distance with respect to the recording path.
     * Only updated when replaying a TP4U trajectory.
     * Unit: millimeter
     * Resolution: 1 millimeter
     * Range: [U16_MIN, U16_MAX]
     */
   u16 current_contour_devation_dist_mm;

   /**
    * Type of the waypoint.
    * Only updated when replaying a TP4U/BDA trajectory.
    */
   enum CAPP_waypoint_type_E waypoint_type;

   /**
    * Enum to determine if the target slot is free or occupied during the replay.
    * Useful when the replay ends inside a slot.
    * Only updated when replaying a TP4U trajectory.
    */
   enum DAPM_slot_state_E target_slot_state;

   /**
    * The ID of the target slot if it exists, if not it will be U8_MAX.
    * Only updated when replaying a TP4U trajectory.
    */
   u8 target_slot_id;

    /**
     * Id of the current stroke
     *
     * Has a similar meaning as the number of strokes except removed strokes at the path tail do not
     * decrease id count. So, ID = total number of recorded strokes since the path reset
     *
     * Id decreases if the latest stroke gets fully optimized
     * 
     * Unit : N/A
     * Resolution: N/A
     * Range: N/A
     */
   u8 current_stroke_id;

    /* Bitmask representing various vehicle states:
     *   Bit 0: Left turn signal
     *   Bit 1: Right turn signal
     *   ...
     *
     * Only updated when replaying a TP4U trajectory.
     */
    u8 vehicle_states_bm;

   /**
    * holding whether or not there is an obstacle blocking the path with no avoidance possible
    * Only updated when replaying a TP4U/BDAv2 trajectory.
    *
    * TRUE: there is obstacle blocking my path
    * FALSE: there is no obstacle blocking my path
    */
   bool_T obstacle_blocking_path;

   /**
    * Flag ti indicate if the end position of the path is inside a slot or not.
    * Only updated when replaying a TP4U trajectory.
    */
   bool_T is_path_ending_inside_slot;
};

struct DAPM_bda_options_S
{
    /**
     * BDA version to use for path replay / output info
     * Unit: N/A
     * Resolution: N/A
     * Range: N/A
     */
    enum VTRC_bda_version_E version;
    /**
     * Maximum allowed length of the BDA path recording
     * 
     * Unit: millimeter
     * Resolution: 1 millimeter
     * Range: [U32_MIN, U32_MAX]
     *
     * \note This field is only relevant if version == VTRM_BDA_VERSION_2
     */
    u32 max_path_length_mm;
    /**
     * Enable or disable the use of obstacle avoidance during BDA replay
     * TRUE: Enable the use of obstacle avoidance during BDA replay
     * FALSE: disable the use of obstacle avoidance during BDA replay
     * \note This field is only relevant if version == VTRM_BDA_VERSION_2
     */
    bool_T avoidance_enabled;

    /**
     * BDA record direction
     * -1: Backward direction
     * 0: Unknown direction
     * 1: Forward direction
     */
    enum CAPP_dr_dir_E bda_rec_direction;

    /**
     * Enable or disable the use of stroke optimization
     * TRUE: Enable the stroke optimization
     * FALSE: disable the stroke optimization
     */
    bool_T enable_stroke_optimization;
};
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

#if (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
struct DAPM_thi_output_obj_S
{
    enum CAPP_operation_state_E current_operation_state; /**< current state of the trailer hitching operator */
    enum THIC_operation_abort_reason_E operation_abort_reason;   /**< Abort reason of current operation */
};
#endif

/******************************************************************************/
/*                    Declaration of exported variables                       */
/******************************************************************************/

/******************************************************************************/
/*                  Declaration of exported constant data                     */
/******************************************************************************/

/******************************************************************************/
/*               Declaration of exported function prototypes                  */
/******************************************************************************/

/**
 * \anchor DapmFunTrailerAssist
 * \name Trailer Assist
 * @{
 */
/* TANG Get functions */
#if (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON)
struct TANC_general_data_S;
void DAPM_GetTrailerData(struct TANC_general_data_S* const p_trailer_data);
void DAPM_ActivateTrailerBacking(void);
bool_T DAPM_SetNvmTrailerWbData(const u8* byte_array, const u32 byte_array_length);
bool_T DAPM_GetNvmTrailerWbData(u8* byte_array, u32* byte_array_length);
bool_T DAPM_IsTrailerBackingActivatable(u8* const p_rejection_bitmask);
void DAPM_SetTrailerTargetHitchAngleU16(u16 target_hitch_angle);
void DAPM_SetTrailerBackingStraightMode(const bool_T is_straight_mode);
void DAPM_EnableTrailerForwardCorrectiveSteering(bool_T enable);
#endif /* (F_DAS_TRAILER_ASSIST_1 == F_DAS_ON) */

/* THIA Get functions */
#if(F_DAS_TRAILER_HITCHING_1 == F_DAS_ON)
void DAPM_ActivateTrailerHitching(void);
void DAPM_SetTrailerCouplerPosition(const struct OBJC_cam_hitchcoupler_pos_S *p_tcp_pos);
void DAPM_SetTrailerOrientation(u16 trailer_orientation);
void DAPM_SetCVHitchUnderCoupler(bool_T cv_hitch_under_coupler);
void DAPM_ResetTrailerCouplerPosition(void);
void DAPM_ThaGetOperationState(struct DAPM_thi_output_obj_S *p_dapm_thi_obj);
struct THIC_general_data_S* DAPM_GetTrailerHitchingDataPtr(void);
bool_T DAPM_IsTrailerHitchingActivatable(void);
#endif/* (F_DAS_TRAILER_HITCHING_1 == F_DAS_ON) */

/**
 * \anchor DapmFunManeuverActivation
 * \name Maneuver Activation
 * @{
 */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
enum CAPP_pause_reason_E DAPM_GetPauseReason(void);
void DAPM_SetSlotSearchMode(enum DAPM_slot_search_mode_E slot_search_mode);
enum DAPM_slot_search_mode_E DAPM_GetSlotSearchMode(void);
enum DAPM_activation_status_E DAPM_GetActivateManeuverStatus(u8* p_activation_status_counter);
void DAPM_AbortManeuver(void);
void DAPM_FinishManeuver(void);
enum DAPM_active_maneuver_E DAPM_GetActiveManeuver(void);
void DAPM_InterruptManeuver(u16 stopping_distance_mm, bool_T is_transition);
void DAPM_ResumeManeuver(void);
#endif /* (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON) */


#if ((F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && ((F_DAS_PARK_PARA_BW_2 == F_DAS_ON) ||\
(F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) ||\
 (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)))
void DAPM_ActivateParkIn(u8 slot_id, enum CAPP_maneuver_strategy_E strategy,
                         enum FILC_psl_forced_goal_align_x_E forced_goal_alignment,
                         bool_T allow_drive_to_pos_ok);
#if defined(DESTD_RENAULT) || defined(XDAPM_DBG_ENABLE)
bool_T DAPM_FreezeSlotByID(u8 slot_id, enum CAPP_maneuver_strategy_E strategy);
void DAPM_UnFreezeSlot(void);
#endif                         
#endif
#if   (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) && ((F_DAS_PARK_OUT_PARA_1 == F_DAS_ON) || (F_DAS_PARK_OUT_PERP_BW_1 == F_DAS_ON) ||\
       (F_DAS_PARK_OUT_PERP_FW_1 == F_DAS_ON))
void DAPM_ActivateParkOut(u8 slot_id, enum CAPP_maneuver_strategy_E strategy, enum CAPP_park_out_mode_E park_out_mode);
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
bool_T DAPM_IsUndoPossible(void);
void DAPM_ActivateUndoParking(void);
#endif

#if (F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
void DAPM_ActivateExploration(void);
#endif

#if ((F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) && (F_DAS_EXPLORATION_MODE_2==F_DAS_ON))
void DAPM_ActivateUndoExploration(void);
bool_T DAPM_IsUndoExplorationPossible(void);
#endif
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void DAPM_ActivatePathFollowOnExtPath(bool_T is_vehicle_on_path);
#  if (F_DAS_ODOM_PATH_RECORDER_1 == F_DAS_ON)
void DAPM_ActivateBackDriveAssist(void);
#  endif
#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) && \
    ((F_DAS_PARK_PERP_BW_2 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_2 == F_DAS_ON) || \
     (F_DAS_PARK_PERP_BW_3 == F_DAS_ON) || (F_DAS_PARK_PERP_FW_3 == F_DAS_ON)))
void DAPM_ActivateAdvancedExploration(void);
#endif

#if ((F_DAS_LINE_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_LINE_SLOT_DETECTION_3 == F_DAS_ON))
bool_T DAPM_EnableLineMarkSlotDet(bool_T enable);
#endif

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
bool_T DAPM_GetShortesDistToP4UHTraj(const u8 traj_id,
                                     const struct CAPP_position32_S* p_veh_pos,
                                     const u16 angle_tolerance_u16f,
                                     struct GL2D_frame32_S* p_closest_waypoint,
                                     u32* p_path_length_to_closest_wp,
                                     u16* p_shortest_dist);


/**
 * \brief Retrieves the start and end frames for a given Park4U Home trajectory ID.
 * \param[in] traj_id the trajectory ID
 * \param[out] p_start_frame pointer to the buffer to be filled with the start frame
 * \param[out] p_end_frame pointer to the buffer to be filled with the end frame
 * \return TRUE if data successfully retrieved, FALSE otherwise.
 */
bool_T DAPM_GetP4UHStartEndFrames(const u8 traj_id, struct GL2D_frame32_S* p_start_frame, struct GL2D_frame32_S* p_end_frame);

bool_T DAPM_IsTrajectoryIdOccupied(u8 traj_id);
void DAPM_StartPark4UHomeRecord(void);
void DAPM_StopPark4UHomeRecord(const bool_T save_path);
/**
 * \brief Pre-selects multiple Park4U Home trajectories.
 * \param[in] p_trajectory_ids Pointer to the array of trajectory IDs to pre-select.
 * \param[in] num_traj_ids Number of trajectory IDs in the array.
 */
void DAPM_PreSelectP4UHomeTraj(const u8* const p_trajectory_ids, const u8 num_traj_ids);
void DAPM_ResetP4UHomeTrajPreSelect(void);
bool_T DAPM_SetP4UHomeActionPoint(const struct VTRC_action_S * const p_action);
void DAPM_SetP4UHomeVehicleStates(const u8 vehicle_states_bm);
void DAPM_GetPark4UHomeRecordStatus(struct VTRC_rec_p4uh_path_data_S *p_traj_info);
void DAPM_SetPathConnectId(u8 link_traj_id);
void DAPM_ActivatePark4UHome(u8 trajectory_id, bool_T drive_to_start);
struct VTRC_p4uh_traj_status_S DAPM_GetPark4UHomeTrajStatus(u8 trajectory_id);
void DAPM_DeletePark4UHomePaths(const u8 * const p_path_ids, const u8 num_path_ids);
enum VTRC_p4uh_localization_mode_E DAPM_GetPark4UHomeLocMode(void);
#endif
#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)
void DAPM_ActivatePark4UHomeExtSlamMe(void);
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */
#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
void DAPM_SetPark4UHomeLocMode(enum VTRC_p4uh_localization_mode_E p4uh_localization_mode);
u32 DAPM_GetP4UHPathLengthById(const u8 traj_id);
bool_T DAPM_GetPark4UHomeSlots(struct VTRC_slot_array_S* const p_slots,
                               u16* const p_target_slot_id,
                               const u8 traj_id,
                               const bool_T transform_to_vehicle_coord);
#endif

#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
void DAPM_Park4UHomeDemoModeSetRelocFail(u8 traj_id, bool_T val);
#endif
#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
void DAPM_DisablePark4UHDemoMode(void);
void DAPM_EnablePark4UHomeDemoMode(const struct GL2D_frame32_S *p_initial_localization);
# endif /* ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)) */

/**
 * \anchor DapmFunManeuverControl
 * \name Maneuver Control
 * @{
 */
#if (F_DAS_MANEUVER_OPERATOR_1 == F_DAS_ON)
bool_T DAPM_IsLatCtrlRequired(void);
bool_T DAPM_IsLotCtrlRequired(void);
bool_T DAPM_IsCtrlSystemActiveAsReq(void);
bool_T DAPM_IsRearAxleCtrlRequired(void);
enum VCTC_lot_ctrl_mode_E DAPM_GetLotCtrlMode(void);
enum CAPP_operation_state_E DAPM_GetOperationState(void);
enum DAPM_operation_abort_reason_E DAPM_GetOperationAbortReason(void);
#endif
/** @} */

/**
 * \anchor DapmFunActiveParkingManeuver
 * \name Active Parking Maneuver
 * @{
 */
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
void DAPM_SetAdjustEnable(bool_T is_adjust_enabled);
void DAPM_ForceManGearChange(bool_T force_gear_change);
void DAPM_SetTargetWaU16f(u16 target_wa_u16f);
bool_T DAPM_GetPath(struct CAPP_path_S *p_path);

bool_T DAPM_IsPathNew(void);
bool_T DAPM_IsPonrReached(void);
bool_T DAPM_GetActiveGoalPosition(struct GL2D_frame_S *p_goal_position);
u8 DAPM_GetStepNumber(void);
bool_T DAPM_IsPathToGoalExpected(void);


bool_T DAPM_InGoalShiftArea(void);

#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_MopFillContourZipyData(struct MOPC_zpy_contour_S *p_temp_contour);
#endif
/** @} */
#endif /* (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) */


/** @} */

/**
 * \anchor DapmFunParkSlotSelection
 * \name Park Slot Selection
 * @{
 */
#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void DAPM_ResetSlotsAndMeasurement(void);
/**
 * \brief Retrieves the park slot information for the given id.
 * \param[out] p_slot the buffer, allocated by the application where the park slot information shall be stored to.
 * \param[in] id id of the slot to get.
 * \return \li \c TRUE if the returned information is valid, \li \c FALSE otherwise.
 */
bool_T DAPM_GetSlotById(struct CAPP_parking_slot_S *p_slot, u8 id);
bool_T DAPM_GetCloudParkSlot(struct CAPP_parking_slot_S *p_slot,  u16 *p_length_mm,u16 *p_depth_start_mm,
                             u16 *p_depth_end_mm, u32 *p_first_detect_timestamp_2us, bool_T *p_has_wheel_stopper);
bool_T DAPM_ActivateDemoSlotMode(const struct GL2D_frame_S *car_to_slot, u16 length, u16 depth,
                                 enum CAPP_obj_type_E type_side_obj, enum CAPP_spatial_alloc_E slot_allocation);
bool_T DAPM_IsDemoSlotModeActive(void);
#endif
#if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
enum FILC_psl_forced_goal_align_x_E DAPM_TransSideToAlignFrontSl (enum CAPP_side_E side,
                                                                     enum CAPP_spatial_alloc_E alloc);
#endif

#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
bool_T DAPM_AreParkOutSlotsScanned(void);
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
void DAPM_GetParkOutBasedOnParkIn(u8 *p_slot_id,
                                     u8 *p_inverted_slot_id, enum CAPP_maneuver_strategy_E *p_maneuver);
#endif
#if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void DAPM_SetFishboneSlotDetMode(enum FILC_fishbone_slot_det_mode_E mode);
#endif

u8 DAPM_GetCarInsideSlotId(void);

#if (F_DAS_OBJECT_CLOUD_BROADCAST_1 == F_DAS_ON)
void DAPM_GetObjCloudBroadcast(struct FILC_high_clu_lines_S* p_high_clu_lines);
#endif
#if (F_DAS_SLOT_MANAGER_2  == F_DAS_ON)
const struct DAPM_park_slot_info_S *DAPM_GetParkSlotInfo(enum CAPP_spatial_alloc_E spat, u8 *num_results);
#endif

#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
bool_T DAPM_GetFrozenParkSlotInfo(struct DAPM_park_slot_info_S *psi);
void DAPM_GetFreezeInfo(u8 *frozen_slot_id, enum CAPP_maneuver_strategy_E *frozen_ms);
bool_T DAPM_GetVehicleAndGoalPosition(struct GL2D_frame_S *p_pt_veh, struct GL2D_frame_S *p_pt_goal);

void DAPM_SetAutoChooseFilter(const struct DAPM_auto_choose_filter_S *ac_filter);
void DAPM_GetAutoChooseResult(struct DAPM_auto_choose_result_S *result);
#endif

#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
void DAPM_SetVirtualPoints(const struct EFEX_virtual_point_S* const p_virt_points);
#endif

#if (F_DAS_SLOT_DET_EXTERNAL_GOAL_1 == F_DAS_ON)
void DAPM_SetExtGoal(const struct GL2D_frame_S *p_goal_pos, const enum CAPP_slot_align_E selected_alignment);
u8 DAPM_GetSlotIdOfExtGoal(void);
#endif
/** @} */

/**
 * \anchor DapmFunRuntimeConfiguration
 * \name Runtime Configuration
 * @{
 */
#if (F_DAS_SECTOR_1 == F_DAS_ON)
bool_T DAPM_SetSectReconfCfg(const struct DAPM_sect_reconfig_S *p_sect_cfg);
void DAPM_GetSectorSpaCfg(enum VDIC_spatial_alloc_E spa, struct SECT_sect_cfg_S *p_sect_cfg);
void DAPM_GetSectReconfCfg(struct DAPM_sect_reconfig_S *p_sect_cfg);
void DAPM_SetVirtualWarnTarget(const struct GL2D_point_S* p_virt_point_pos);
#endif
/** @} */

/**
 * \anchor DapmFunCollisionAvoidance
 * \name Collision avoidance
 * @{
 */
#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) ||\
     (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) || (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) ||\
     (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON))
void DAPM_GetCriticalPointDistToColl(struct COLC_ths_warn_element_S *p_warn_elem);
#endif
#if (F_DAS_COMF_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
void DAPM_GetCriticalPointDistToStop(struct COLC_ths_warn_element_S *p_warn_elem);
void DAPM_GetCollPointDistToStop(struct GL2D_point_S *collision_point);
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
si32 DAPM_GetCorrectiveSteeringRecommendedTurningRadius(void);
enum CAPP_intervention_level_steering_E DAPM_GetCorrectiveSteeringInterventionLevel(void);
#endif

#if ( F_DAS_EXPLORATION_MODE_2 == F_DAS_ON)
u32 DAPM_GetExplorationDrivenDistMm(void);
void DAPM_GetExpStraightDistances(si16* dist_fwd, si16* dist_bwd);
#endif

#if ((F_DAS_EXPLORATION_MODE_2 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
enum CAPP_mirror_folding_request_E DAPM_GetMirrorFoldingRequest(void);
#endif

#if (F_DAS_EMGY_BRAKE_FREE_DRIVE_1 == F_DAS_ON)
void DAPM_SetFlankBraking(bool_T activate_flank);
void DAPM_SetVirtualBrakeTarget(struct GL2D_point_S* virt_point_pos);   
void DAPM_SetDTCSafetyOffsetPedestriansFreedrive(const u8 size_cm);
#endif
#if (F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)
#  if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON) || (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_ColFillContourZipyData(struct COLC_zpy_contour_S *p_temp_contour);
#  endif
#endif/*(F_DAS_THREAT_ASSESSMENT_2 == F_DAS_ON)*/

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void DAPM_GetActionPoints(struct CAPP_action_point_output_S p_action_points[],
                          u8* p_num_points,
                          const u8 num_max_points);
#endif

#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void DAPM_SetExternPathForPathFollow(const struct CAPP_waypoint_path_S *p_path_to_follow);
#endif

#if (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON)
bool_T DAPM_EnableCorrectiveSteering(bool_T enable);
#endif /* (F_DAS_CORRECTIVE_STEERING_1 == F_DAS_ON) */

/** @} */

/**
 * \anchor DapmFunOdometry
 * \name Odometry Output
 * @{
 */
bool_T DAPM_IsReverseGearIn(void);

/** @} */

/**
 * \anchor DapmFunNvmData
 * \name NVM data
 */
#if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
bool_T DAPM_SetNvmPropParkOutData(const u8* byte_array, const u32 byte_array_length);
bool_T DAPM_GetNvmPropParkOutData(u8* byte_array, u32* byte_array_length);
#endif /* (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON) */

#if (F_DAS_P4U_HOME_1 == F_DAS_ON)
bool_T DAPM_GetNvmPark4UHomeTrajectory(u8* byte_array, u32* byte_array_length, const u8 traj_id);
bool_T DAPM_SetNvmPark4UHomeTrajectory(const u8* byte_array, const u32 byte_array_length, const u8 traj_id);
bool_T DAPM_GetNvmPark4UHomeStatus(u8* byte_array, u32* byte_array_length);
bool_T DAPM_SetNvmPark4UHomeStatus(const u8* byte_array, const u32 byte_array_length);
#endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */
#if (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON)
bool_T DAPM_SetNvmEfexData(const u8* byte_array, const u32 byte_array_length);
bool_T DAPM_GetNvmEfexData(u8* byte_array, u32* byte_array_length);
#endif /* (F_DAS_DET_CLUSTERED_ENV_OBJ_1 == F_DAS_ON) */
#if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
void DAPM_PrepareBdaNvmData(void);
bool_T DAPM_GetNvmBdaData(u8* byte_array, u32* byte_array_length);
bool_T DAPM_SetNvmBdaData(const u8* byte_array, const u32 byte_array_length);
void DAPM_GetBdaRecordStatus(struct VTRC_rec_bda_path_data_S *bda_traj_data);
void DAPM_ResetBdaTrajData(void);
bool_T DAPM_GetReplayStatus(struct DAPM_replay_status_S* p_replay_status);
void DAPM_SetBdaOptions(const struct DAPM_bda_options_S * p_options);
void DAPM_GetBdaOptions(struct DAPM_bda_options_S * p_options);
/**
 * \brief Returns the waypoints path for the active maneuver, whether it is P4UH or BDA.
 *
 * This function is intended for AVP (Automated Valet Parking) usage and therefore does not
 * require a DASW interface. It retrieves the trajectory frames for the currently active maneuver.
 *
 * \param[out] a_frames A pointer to a buffer to be filled with the waypoint frames of the active trajectory.
 *                      The caller must ensure this buffer can hold at least XCAPP_MAX_NUM_WAYPOINTS elements.
 * \return The number of valid waypoints written to the a_frames array.
 */
u16 DAPM_GetActiveManeuverTrajectory(struct GL2D_frame32_S* a_frames);

bool_T DAPM_SetBdaActionPoint(const struct VTRC_action_S * const p_action);
#endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */

/** @} */

/**
 * \anchor DapmFunVehicleDisplay
 * \name Vehicle Display
 * @{
 */
#if (F_DAS_SECTOR_1 == F_DAS_ON)
#  if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
void DAPM_GetTubeRadiusOuter(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc);
void DAPM_GetTubeRadiusInner(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc);
void DAPM_GetTubeRadiusCenter(u32 *p_radius_mm, enum DAPM_spatial_alloc_E *p_alloc);
void DAPM_GetTubeInnerTurnPt(struct GL2D_point_S *inner_turn_pt);
void DAPM_GetTubeOuterTurnPt(struct GL2D_point_S *outer_turn_pt);
#  endif

u8 DAPM_GetVdiReconfSuccessful(void);
void DAPM_GetSectorAcousticalResult(enum DAPM_spatial_alloc_E alloc,
                                    struct VDIC_acoustical_result_S *p_acoustical_result);
enum VDIC_acoustical_region_E DAPM_GetInfoSectAcoustRslt(enum VDIC_spatial_alloc_E spatial_alloc, u8 sector_group_idx);
u8 DAPM_GetSpeakerCtrlValue(enum DAPM_spatial_alloc_E alloc);
u16 DAPM_GetSpeakerDistanceCm(enum DAPM_spatial_alloc_E alloc);
bool_T DAPM_GetSectorWarnElem(enum DAPM_spatial_alloc_E alloc, u8 sector_id,
                                     struct CAPP_warn_element_S *p_warn_elem);
bool_T DAPM_IsLongHighObjInSector(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
u16 DAPM_ConvertSectorDistanceToCm(u16 distance_mm);
u16 DAPM_GetSectorDistance(enum DAPM_spatial_alloc_E alloc, u8 sector_id, enum DAPM_dist_res_E dist_res);
enum DAPM_sector_dist_type_E DAPM_GetSectorDistanceType(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
#  if (F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
bool_T DAPM_IsSectorCritical(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
#if (A_DAS_ENABLE_CRIT_FLG_OPP_DIR == F_DAS_ON)
bool_T DAPM_IsSectorCriticalOppDir(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
#endif
#  endif
#  if(F_DAS_SECTOR_ADVANCED_1 == F_DAS_ON)
bool_T DAPM_IsSectorScanned(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
void DAPM_GetTubeCenterRotationPt(struct GL2D_point32_S *icor_pt);
#  endif
bool_T DAPM_IsSectorActive(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
bool_T DAPM_ResetSector(enum DAPM_spatial_alloc_E alloc, u8 sector_id);
void DAPM_ResetSideAndScanState(void);
bool_T DAPM_IsSectorAcoustWarnStratDt(void);
u8 DAPM_GetSpatialAllocAndSectIdx(const struct GL2D_point_S *p_inp_pt,
                                         struct VDIC_spa_idx_rslt_S *p_rslt_1, struct VDIC_spa_idx_rslt_S *p_rslt_2);
u16 DAPM_GetMinDistSpatialAlloc(enum CAPP_spatial_alloc_E spatial_allocation);
u16 DAPM_GetMinDistBumper(enum CAPP_spatial_alloc_E bumper);
void DAPM_GetAllSectorDistances(u16 *sector_distances_cm, u8 length);

#ifdef DESTD_RENAULT
bool_T DAPM_IsGsrAreaOccupied(void);
#endif

#  ifdef DESTD_BMW_USS_UCAP
void DAPM_EnableRearSideWarningTrailer(bool_T enable_warning);
#  endif
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
bool_T DAPM_IsCtBorderReductionActive(void);
#endif
#if (F_DAS_WAYPOINTS_VISUALIZER_1 == F_DAS_ON) || (F_DAS_WAYPOINTS_VISUALIZER_2 == F_DAS_ON)
void DAPM_SetHmiWaypointsMode(enum HMIC_hmi_waypoints_mode_E mode_enum, u8 path_id);
void DAPM_GetHmiWaypointsPath(struct HMIC_hmi_path_data_S* p_hmi_path_out);
#  if(F_DAS_P4U_HOME_1 == F_DAS_ON)
void DAPM_GetHmiPark4UHomePathById(struct HMIC_hmi_path_data_S* p_hmi_path_out, u8 path_id, bool_T transform_path_to_vehicle_coord);
#  endif
#endif

#if (F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
void DAPM_GetHmiScene(struct HMIC_hmi_map_data_S* p_hmi_map_out);
#endif

#if(F_DAS_MAP_VIEW_VISU_2 == F_DAS_ON)
void DAPM_EnableMapViewClusters(bool_T enable);
#endif

#if (F_DAS_TIRE_TO_CURB_INDICATOR_1 == F_DAS_ON)
void DAPM_GetTireCurbDistanceInfo(struct VDIC_tire_curb_distance_info_S* p_tire_curb_collision_info);
#endif

/** @} */

/** @} */

/**
 * \anchor DapmFunRequiredZpyData
 * \name Required Interfaces to send ZPY data
 * @{
 */

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
#  if (F_DAS_SEND_ULS_ZPY_DATA_2 == F_DAS_ON)
extern void XDAPM_GetUlsZpyData(u8** uls_buffer, u16* uls_size);
#  endif
#  if (F_DAS_SEND_VCT_ZPY_DATA_2 == F_DAS_ON)
extern void XDAPM_GetVctZpyData(u8** vct_buffer, u16* vct_size);
#  endif
#  if (F_DAS_SEND_BSD_ZPY_DATA_2 == F_DAS_ON)
extern void XDAPM_GetBsdZpyData(u8** bsd_buffer, u16* bsd_size);
#  endif
#endif

#if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
/**
 * callback to receive the slam input data from the camera for VSLAM (part of home trajectory following functionality).
 * \param [out] p_vmac_vslam_inp a pointer to be filled with the input data for the VSLAM algorithm.
 */
extern void XDAPM_RxVslamInput(struct OBJC_slm_vslam_input_S *p_vmac_vslam_inp);
extern void XDAPM_TxVslamOutput(const struct OBJC_slm_vslam_output_S *vslam_out);
#endif /* (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) */
#if (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON)
#  if (F_DAS_P4U_HOME_1 == F_DAS_ON)
/**
 * callback to receive the P4UH output data from the vslam (part of home trajectory following functionality).
 * \param [out] p_vslam_p4uh_localizations a pointer to be filled with p4uh localizations data output from the VSLAM algorithm.
 * \param [out] p_vslam_p4uh_recording a pointer to be filled with p4uh recording data output from the VSLAM algorithm.
 * \param [out] p_vslam_p4uh_status a pointer to be filled with p4uh status data output from the VSLAM algorithm.
 */
extern void XDAPM_RxVslamP4uhInput(struct VTRC_vslam_p4uh_localizations_S* p_vslam_p4uh_localizations,
                            struct VTRC_vslam_recording_S* p_vslam_p4uh_recording,
                            struct VTRC_vslam_p4uh_status_S* p_vslam_p4uh_status);
/**
 * callback to transmit the vslam input P4UH data from LSMS.
 * \param [in] p_vslam_out a pointer to the P4UH command data to be sent to the VSLAM algorithm.
 */
extern void XDAPM_TxVslamP4uhOutput(const struct VTRC_vslam_p4uh_command_S *p_vslam_p4uh_cmd);
#  endif /* (F_DAS_P4U_HOME_1 == F_DAS_ON) */

#  if (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)
/**
 * callback to receive the BDA output data from the vslam (part of home trajectory following functionality).
 * \param [out] p_vslam_bda_localization a pointer to be filled with bda localizations data output from the VSLAM algorithm.
 * \param [out] p_vslam_bda_recording a pointer to be filled with bda recording data output from the VSLAM algorithm.
 * \param [out] p_vslam_bda_status a pointer to be filled with bda status data output from the VSLAM algorithm.
 */
extern void XDAPM_RxVslamBdaInput(struct VTRC_vslam_bda_localization_S* p_vslam_bda_localization,
                                  struct VTRC_vslam_recording_S* p_vslam_bda_recording,
                                  struct VTRC_vslam_bda_status_S* p_vslam_bda_status);
/**
 * callback to transmit the vslam input BDA data from LSMS.
 * \param [in] p_vslam_out a pointer to the BDA command data to be sent to the VSLAM algorithm.
 */
extern void XDAPM_TxVslamBdaOutput(const struct VTRC_vslam_bda_command_S *p_vslam_bda_cmd);
#  endif /* (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON) */
#endif /* (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON) */

#if (F_DAS_P4U_HOME_ME_1  == F_DAS_ON)

/**
 * callback to receive the slam input data from the MobilEye camera for VSLAM (part of home trajectory following
 * functionality).
 * \param [out] p_me_vslam_inp a pointer to be filled with the input data for the VSLAM algorithm.
 */
extern void XDAPM_RxMeSlamInput(struct VTRC_me_slam_input_S *p_me_vslam_inp);

/**
 * callback to send the slam output data to the MobilEye camera for VSLAM (part of home trajectory following
 * functionality).
 * \param [in] p_me_vslam_out a pointer filled with the output data of the VSLAM algorithm.
 */
extern void XDAPM_TxMeSlamOutput(const struct VTRC_me_slam_output_S *p_me_vslam_out);
#endif /* (F_DAS_P4U_HOME_ME_1  == F_DAS_ON) */


/** @} */

#if (F_DAS_EXT_MANEUVER_1 == F_DAS_ON)
/**
 * \anchor DapmFunRequiredExternalManeuver
 * \name Required interfaces to handle extenal maneuver mode
 * @{
 */

/** \brief Activate a maneuver with externally provided Operator */
void DAPM_ActivateExtManeuver(void);

/**
 * external maneuver operation state provided by AVP app outside LSMS.
 * \return  returns the operation state for the current EUF executed in AVP app outside LSMS
 */
extern enum CAPP_operation_state_E XDAPM_GetExtManOperationState(void);

/** @} */
#endif //(F_DAS_EXT_MANEUVER_1 == F_DAS_ON)

#if (F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
void DAPM_ConfigureZipy2Streams(const struct DAPM_zipy2_cfg_S* zpy2_cfg);
#endif

#if (F_DAS_SLOT_MANAGER_2 == F_DAS_ON)
/**
 * \brief Gets the cloud park slot, which will be the last suppressed or last deleted slot
 * Only refers to LEFT and RIGHT slots
 * Each slot is provided once. Therefore function shall be called only if the application can actually process the
 * provided slot.
 *
 * \param[out] p_slot Pointer to receive the parking slot.
 * \param[out] p_length_mm Pointer to length of the  parking slot.
 * \param[out] p_depth_start_mm Pointer to depth start of the parking slot.
 * \param[out] p_depth_end_mm Pointer to depth end of the parking slot.
 * \param[out] p_first_detect_timestamp_2us Pointer to receive the time the slot has been detected first.
 * \return TRUE if a slot exists.
 */
bool_T DAPM_GetCloudParkSlot(struct CAPP_parking_slot_S*p_slot,
                             u16 *p_length_mm, u16 *p_depth_start_mm,
                             u16 *p_depth_end_mm,
                             u32 *p_first_detect_timestamp_2us,
                             bool_T *p_has_wheel_stopper);

/**
 * \brief Activates the Demo Slot Mode in FILA - only Park-in
 * generate a slot with set length and depth, in the distance car_to_slot to the in relation to the car
 * inside FILA SDET and SREM will not be active (safe slot is on slot), only PSMA and PAST are active
 * Mode is be terminated by del_all_slots_request = 1 or FILM_init()
 * Function can not be called to generate multiple slots
 * !!! This function must not to be used in normal operation !!!
 *
 * \return TRUE if demo slot could be successfully generated and mode activated
 * \param[in] car_to_slot Position if the car relative to the slot
 * \param[in] length Length of the generated slot
 * \param[in] depth Depth of the generated slot successful
 * \param[in] type_side_obj Type of the side object - only NONE, LOW, HIGH are valid
 * \param[in] slot_allocation Allocation of the parking slot - only LEFT and RIGHT are valid
 */
bool_T DAPM_ActivateDemoSlotMode(const struct GL2D_frame_S *car_to_slot,
                                 u16 length,
                                 u16 depth,
                                 enum CAPP_obj_type_E type_side_obj, enum CAPP_spatial_alloc_E slot_allocation);

/**
 * \brief Indicates whether the demo slot mode is active or not
 *
 *  \return TRUE if demo slot mode is active
 */
bool_T DAPM_IsDemoSlotModeActive(void);

#  if (F_DAS_DIVE_IN_SLOT_DETECTION_2 == F_DAS_ON)
/**
 * \brief Translate a vehicle relative side alignment to FILC alignment for front slots.
 * \param[in] side Alignment side relative to vehicle.
 * \param[in] alloc Slot allocation to be used. Only front allocations are allowed.
 * \return Alignment side translated to FILC alignment.
 */
enum FILC_psl_forced_goal_align_x_E DAPM_TransSideToAlignFrontSl(enum CAPP_side_E side,
                                                                 enum CAPP_spatial_alloc_E alloc);
#  endif

#  if (F_DAS_SLOT_DET_OUTPARKING_2 == F_DAS_ON)
/**
 * \brief Indicates if all parkout slots were scanned since parkout mode became active
 *
 * \return TRUE if FILM is in parkout mode and SOUT was called at least once for all possible slots
 * \param[in] p_psl_obj Pointer to park slot data
 */
bool_T DAPM_AreParkOutSlotsScanned(void);
#  endif

/**
 * \brief This interface provides the proposed park-out slot id and the slot id of parking out in the opposite direction
 * and also the proposed maneuver based on the data stored in the NVM.
 * the IDs shall be CAPP_NO_SLOT_ID if the data in the NVM is invalid
 *
 * \param[OUT] slot_id Slot id of the out-parking slot to active,
 *  parking out in the same direction the driver parked in
 * \param[OUT] inverted_slot_id Slot id of the out-parking slot to active,
 *  parking out in the opposite direction the driver parked in
 * \param[OUT] maneuver Proposed park out maneuver
 */
void DAPM_GetParkOutBasedOnParkIn(u8 *p_slot_id,
                                  u8 *p_inverted_slot_id,
                                  enum CAPP_maneuver_strategy_E *p_maneuver);

#  if ((F_DAS_SLOT_DETECTION_2 == F_DAS_ON) || (F_DAS_SLOT_DETECTION_3 == F_DAS_ON))
void DAPM_SetFishboneSlotDetMode(enum FILC_fishbone_slot_det_mode_E mode);
#  endif

#  if (F_DAS_SLOT_DET_EXTERNAL_GOAL_1 == F_DAS_ON)
/**
 * \brief Set external goal position.
 * \param[in] p_goal_pos            External goal position.
 * \param[in] selected_alignment    Slot alignment.
 */
void DAPM_SetExtGoal(const struct GL2D_frame_S* const p_goal_pos,
                     const enum CAPP_slot_align_E selected_alignment);

/**
 * \brief Get the slot ID of the slot related to the external goal.
 * \return id of the slot; CAPP_NO_SLOT_ID in case no slot present
 */
u8 DAPM_GetSlotIdOfExtGoal(void);
/**
 * \brief Delete external goal.
 */
void DAPM_DeleteExternalGoal(void);
#  endif

/**
 * \brief Returns the slot id which the vehicle has entered
 * \return The id of the slot the car is inside. Value is CAPP_NO_SLOT_ID if there is no slot.
 */
u8 DAPM_GetCarInsideSlotId(void);

#  if (F_DAS_OBJECT_CLOUD_BROADCAST_1 == F_DAS_ON)
/**
 * \brief Get objects to be send to cloud
 * \param[OUT] p_high_clu_lines pointer to structure to hold return data
 */
void DAPM_GetObjCloudBroadcast(struct FILC_high_clu_lines_S *p_high_clu_lines);
#  endif

#endif /* (F_DAS_SLOT_MANAGER_2 == F_DAS_ON) */

#if (F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)
void DAPM_FunFinishTask1AndReturn(void);
#endif /*(F_DAS_MAP_2ND_CORE_1 == F_DAS_ON)*/

#if ((F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON))
/**
 * \brief Gets the tire curb distances.
 *
 * \details This function gets the tire curb distances.
 *
 * \return The tire curb distances.
 *
 * \req{SyERS_13294}
 */
struct CAPP_TireCurbDistances_S DAPM_GetManeuverTireCurbDist(void);
#endif/* ((F_DAS_MOPL_PLATFORM_1 == F_DAS_ON) || (F_DAS_PATH_FOLLOWER_1 == F_DAS_ON)) */

#ifdef __cplusplus
}
#endif
#endif /* DAPM_FUN_H_ */
