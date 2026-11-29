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


/** \file DAPM_TYP.H
 *
 * Header file with type declarations (enum/struct/...) of the DAPM module.
 */

/* %PCMS_HEADER_SUBSTITUTION_START%
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> Source:   </td> <td> %PM%                  </td></tr>
 * <tr> <td> Revision: </td> <td> %PR%                  </td></tr>
 * <tr> <td> Status:   </td> <td> %PS%                  </td></tr>
 * <tr> <td> Author:   </td> <td> A. Kistner, CDV-E-SW-P1 </td></tr>
 * <tr> <td> Date:     </td> <td> %PRT%                 </td></tr>
 * </table>
 * %PCMS_HEADER_SUBSTITUTION_END%
 * \n
 * <table border="0" cellspacing="0" cellpadding="0">
 * <tr> <td> COMPONENT: </td> <td> DAPM                            </td></tr>
 * <tr> <td> SCOPE:     </td> <td> Public                          </td></tr>
 * <tr> <td> TARGET:    </td> <td> <Freescale/ST MPC56xx>          </td></tr>
 * </table>
 */

#ifndef I_DAPM_TYP_H
#define I_DAPM_TYP_H


#include "capp.h"
// this should be encapsulated
#include "gnss.h"
#include "gl2d_types.h"

#if (F_DAS_MAP_PLATFORM_1 == F_DAS_ON)
#  if (F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON)
#    include "objm_slm.h"
#  endif
#  include "objc.h"
#endif
#if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
#  include "mopc.h"
#  include "mopc_pok.h"
#endif

#ifdef __cplusplus
extern "C"{
#endif

enum DAPM_nvm_set_state_E
{
    DAPM_NVM_SET_NOT_CALLED = 0,      /* initial value */
    DAPM_NVM_SET_NULLPOINTER,         /* function called with byte_array being a null-pointer */
    DAPM_NVM_SET_SERL_FAIL,           /* is_data_valid is false */
    DAPM_NVM_SET_CRC_FAIL,            /* the CRC check fails */
    DAPM_NVM_SET_INTERNAL_FAIL,       /* the subsystem set nvm function fails (if this information is available) */
    DAPM_NVM_SET_OK                   /* all went well, set nvm returned true */
};

struct DAPM_nvm_set_S
{
    enum DAPM_nvm_set_state_E nvm_set_status;
    u8 call_cnt;
};

/**
 * DAPM exported types that are used in the module providing the required
 * interfaces.
 */

/** defines all supported slot search modes */
enum DAPM_slot_search_mode_E
{
    DAPM_SSM_PI = 0,   /**< Slot search mode is in */
    DAPM_SSM_POUT,     /**< Slot search mode is out */
    DAPM_SSM_SHUTDOWN, /**< Slot search mode is selected in case vehicle is set to Shutdown */
    DAPM_SSM_NONE      /**< Slot search of any kind is disabled  */
};




enum DAPM_operation_abort_reason_E
{
    /* shared */

    /**
     * No abort.
     */
    DAPM_OAR_NONE = 0,
    /**
     * Abort triggered by application.
     */
    DAPM_OAR_EXTERNAL,
    /**
     * Odometrie error.
     */
    DAPM_OAR_ODOM_ERROR,
    /**
     * Lateral and or longitudinal control system is not active as expected.
     */
    DAPM_OAR_ASYNC_CTRL_SYSTEM,
    /*
     * Moving against the given path direction
     * */
    DAPM_OAR_MAX_WAY_AG_GEAR_DIR,
    /**
     * Distance to hint is too small.
     */
    DAPM_OAR_MAX_WAY_BEHIND_HINT,
    /**
     * Vehicle moved too far during activation of the control system.
     */
    DAPM_OAR_MOVEMENT_AT_ACTIVATION,
    /* controller aborts (VCTL) */
    /**
     * Steering torque exceeded allowed value.
     * -->corresponds to VCTC_ABORT_CRIT_TORQUE
     */
    DAPM_OAR_HIGH_TORQUE,
    /**
     * Lateral control lag is too big.
     * -->corresponds to VCTC_ABORT_CRIT_CONTROL_LAG
     */
    DAPM_OAR_LAT_CONTROL_LAG,
    /**
     * Provided waypoint path is invalid
     * -->corresponds to VCTC_ABORT_INVALID_PATH
     */
    DAPM_ABORT_INVALID_PATH,
    /**
     * Steering Lack abort from VCTL.
     * -->corresponds to VCTC_ABORT_CRIT_STEERING_LACK
     */
    DAPM_OAR_STEERING_LACK,
    /** parking (MOPL) */
    /*
     * Reverse gear was disengaged before point of no return was reached.
     * --> corresponds to MOPC_ABORT_PONR_NOT_REACHED
     */
    DAPM_OAR_PARK_PONR_NOT_REACHED,
    /**
     * Maximum number of parking steps is reached.
     * --> corresponds to MOPC_ABORT_MAX_NUM_STEPS_REACHED
     */
    DAPM_OAR_PARK_MAX_STEPS_REACHED,
    /**
     * Maximal velocity exceeded for current park maneuver.
     * --> corresponds to MOPC_ABORT_MAX_VELOCITY_REACHED
     */
    DAPM_OAR_PARK_MAX_VELOCITY,
    /**
     * Requested steer to center angle was not reached within configured time.
     * --> corresponds to MOPC_ABORT_STEER_TO_TARGET_FAILED
     */
    DAPM_OAR_PARK_STC_FAILED,
    /**
     * Abort for MOAF. Maximum angle is reached.
     * --> corresponds to MOPC_ABORT_MOAF_MAX_ANG_REACHED
     */
    DAPM_OAR_PARK_OA_MAX_ANG_REACH,
    /**
     * Abort for MOAF. Maximum S length is reached.
     * --> corresponds to MOPC_ABORT_MOAF_LONG_INIT_S_SEG
     */
    DAPM_OAR_PARK_OA_LONG_INIT_S_SEG,
    /**
     * Abort if collision switch length after planning a new path is below threshold
     * --> corresponds to MOPC_ABORT_PATH_BLOCKED
     */
    DAPM_OAR_PARK_PATH_BLOCKED,
    /**
     * Abort for park out perpendicular.
     * --> corresponds to MOPC_ABORT_OUT_PERP_LONG_INIT_S_SEG
     */
    DAPM_OAR_PARK_OE_LONG_INIT_SEG,
    /**
     * Abort for park out perpendicular. Opposite side is too close.
     * --> corresponds to MOPC_ABORT_OUT_PERP_CLOSE_OPP_SIDE
     */
    DAPM_OAR_PARK_OE_CLOSE_OPP_SIDE,
    /**
     * Abort for park out perpendicular. Target is reached.
     * --> corresponds to MOPC_ABORT_OUT_PERP_TARGET_REACHED
     */
    DAPM_OAR_PARK_OE_TARGET_REACHED,
    /**
     * Abort if no Pos-OK is found during drive to Pos-OK
     * --> corresponds to MOPC_ABORT_NO_POS_OK_FOUND
     */
    DAPM_OAR_PARK_NO_POS_OK_FOUND,

    /* exploration mode (COLA) */
    /**
     * Maximal velocity exceeded for current exploration mode maneuver.
     * --> corresponds to COLC_OAR_MAX_VELOCITY_REACHED
     */
    DAPM_OAR_EXP_MAX_VELOCITY,
    /**
     * Abort if target angle is blocked
     * --> corresponds to MOPC_ABORT_TARGET_ANG_BLOCKED
     */
    DAPM_OAR_TARGET_ANG_BLOCKED,
    /**
     * Abort for exploration mode, if the contour deviation is to high.
     * exploration mode (COLA)
     * Abort is triggered if the vehicle deviated from the recorded path.
     * --> corresponds to COLC_OAR_CONTOUR_DEVIATION
     */
    DAPM_OAR_EXP_CONTOUR_DEVIATION,
    /**
     * Abort reason for path blocked.
     */
    DAPM_OAR_PATH_BLOCKED,
    /**
     * Abort reason for steer to target failed
     */
    DAPM_OAR_STEER_TO_TARGET_FAILED,
    /**
     * Abort for Trailer assist if trailer detached.
     */
    DAPM_OAR_TANG_TRAILER_DETACHED,
    /**
     * Abort for Trailer assist if trailer hitch angle is invalid.
     */
    DAPM_OAR_TANG_INVALID_HITCH_ANG,
    /**
     * Abort for P4UH and BDA if localization to the trajectory can't be established during the
     * first MAX_DIST_WITHOUT_LOCALISATION.
     */
    DAPM_OAR_MAX_DIST_WITHOUT_LOC,
    /**
     * Abort for Trailer assist if TANC_OAR_EXCESSIVE_SPEED.
     */
    DAPM_OAR_TANG_MAX_VELOCITY,
    /**
     * Abort for P4UH that happens if trajectory being replayed is deleted during replay
     */
    DAPM_OAR_P4UH_DEL_REPLAY_TRAJ,
    /**
     * Aborts when maximum distance is reached for Advanced Exploration
     */
    DAPM_OAR_MAX_DIST_REACHED,
    /**
     * Aborts when Trailer assist is active and the trailer hitch angle does not
     * follow the target hitch angle for a long driven distance
     */
    DAPM_OAR_HITCH_ANG_DEVIATION,
    /**
     * Aborts when the system detects an attached trailer mid maneuver in case of the following:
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
    DAPM_OAR_TRAILER_ATTACHED,
    /**
     * Aborts when Trailer assist hitch angle is exceeded.
     */
    DAPM_OAR_HITCH_ANG_EXCEEDED,
    /**
     * Aborts when movement blockage is detected
     */
    DAPM_OAR_MOVEMENT_BLOCKAGE,
    /**
     * Aborts when Trailer coupler position is lost
     */
    DAPM_OAR_THI_TCP_LOST,
    /**
     * Abort for Trailer assist if THIC_OAR_SPEED_EXCEEDED.
     */
    DAPM_OAR_THI_SPEED_EXCEEDED,
    /**
     * Abort for Trailer assist if THIC_OAR_UNREACHABLE.
     */
    DAPM_OAR_THI_UNREACHABLE,
    /**
     * Abort for Trailer assist if THIC_OAR_EXTERNAL.
     */
    DAPM_OAR_THI_EXTERNAL,
    /**
     * Abort for Trailer assist if THIC_OAR_HITCHING_DIST_EXCEEDED.
     */
    DAPM_OAR_THI_HITCHING_DIST_EXCEEDED
};

/** defines a list of possible maneuver operators */
enum DAPM_active_operator_E
{
    /** 
     * defines a free drive maneuver operator 
     */
    DAPM_AO_FREEDRIVE = 0,
    /** 
     * defines a parking maneuver operator 
     */
    DAPM_AO_PARKING,
    /** 
     * defines an exploration mode maneuver operator 
     */
    DAPM_AO_EXPLORATION_MODE,
    /** 
     * defines a path follow maneuver operator 
     */
    DAPM_AO_PATH_FOLLOW,
    /** 
     * defines an ext. wheel angle maneuver operator 
     */
    DAPM_AO_EXT_WHEEL_ANGLE,
    /** 
     * defines a trailer assist maneuver operator 
     */
    DAPM_AO_TRAILER_ASSIST,
    /**
     * defines a trailer hitching maneuver operator
     */
    DAPM_AO_TRAILER_HITCHING,
    /** 
     * defines a park for you home maneuver operator 
     */
    DAPM_AO_P4UHOME,
    /** 
     * defines an undo-parking maneuver operator 
     */
    DAPM_AO_UNDO_PARKING,
    /** 
     * defines an undo-exploration maneuver operator 
     */
    DAPM_AO_UNDO_EXPLORATION,
    /** 
     * defines an external maneuver operator for TP4U
     */
    DAPM_AO_EXT
};

/** defines a list of possible active maneuvers */
enum DAPM_active_maneuver_E
{
    /** 
     * there is no active maneuver 
     */
    DAPM_AM_NONE = 0,
    /** 
     * the park in active maneuver 
     */
    DAPM_AM_PARK_IN,
    /**
     * the park out active maneuver 
     */
    DAPM_AM_PARK_OUT,
    /**
     * the undo-parking active maneuver 
     */
    DAPM_AM_UNDO_PARKING,
    /** 
     * the exploration mode active maneuver 
     */
    DAPM_AM_EXPLORATION_MODE,
    /** 
     * the path follow active maneuver 
     */
    DAPM_AM_PATH_FOLLOW,
    /** 
     * the trailer assist active maneuver 
     */
    DAPM_AM_TRAILER_ASSIST,
    /**
     * the trailer hitching active maneuver
     */
    DAPM_AM_TRAILER_HITCHING,
    /** 
     * the park for you home active maneuver 
     */
    DAPM_AM_P4UHOME,
    /**
     * the undo exploration active maneuver 
     */
    DAPM_AM_UNDO_EXPLORATION,
    /** 
     * the advanced exploration active maneuver 
     */
    DAPM_AM_ADVANCED_EXPLORATION,
    /** 
     * the external active maneuver 
     */
    DAPM_AM_EXT 
};

/**
 * defines all possible request states for the freeze park slot request as can be called by the application.
 */
enum DAPM_activation_status_E
{
    DAPM_AS_REQ_ACCEPTED_RES_UNKNOWN = 0, /**< no request issued . */
    DAPM_AS_REQ_REJECTED,           /**< activation request was rejected */
    DAPM_AS_REQ_ACCEPTED            /**< activation request was accepted --> maneuver is active now */
};


#if ((F_DAS_ODOMETRY_1 == F_DAS_ON) && (F_DAS_EXTERNAL_ODOMETRY_1 == F_DAS_ON))
/**
 * hold the odometry mode 
 */
enum DAPM_odom_mode_E
{
    /**
     * for internal odometry mode
     */
    DAPM_OM_INTERNAL=0,
    /**
     * for external odometry mode
     */
    DAPM_OM_EXTERNAL
};
#endif
#if (F_DAS_SEND_FUN_ZPY_DATA_1 == F_DAS_ON  && F_DAS_SEND_FUN_ZPY_DATA_2 == F_DAS_ON)
/*
 * Dapm zipy modes
 */
enum DAPM_zipy_mode_E
{
     DAPM_ZIPY_1_2=0,
     DAPM_ZIPY_1,
     DAPM_ZIPY_2
};
#endif

struct DAPM_lsms_out_obj_in_S
{
    enum DAPM_active_maneuver_E curr_active_maneuver;

    /* For the static map */
#if (F_DAS_MAP_STA_FUSION_1 == F_DAS_ON)
# if (F_DAS_SECTOR_1 == F_DAS_ON)
    /* Sector reset on the sides/rear */
    struct OBJC_deletion_areas_S deletion_areas;
# endif

#if (F_DAS_KOOL_1 == F_DAS_ON)
    /* For KOOL */
    struct OBJC_kol_input_S kool_slot_input;
#endif

    /* Clearing the map while driving backward and not in active maneuver */
    u16 clear_map_beyond_dist;

# if (F_DAS_MOPL_PLATFORM_1 == F_DAS_ON)
    /* Event marker for park me out */
    bool_T request_pmo_reset_event;
# endif
# if (F_DAS_MAP_STA_NFORM_1 == F_DAS_ON)
    /* The hack for NFORM to detect a not so high carton box on the ground */
    u8 non_uls_low_obj_fs_distance_cm;
# endif
#endif

#if ((F_DAS_MAP_LOC_CAMERA_1 == F_DAS_ON) || (F_DAS_MAP_LOC_CAMERA_2 == F_DAS_ON))
    /* For the SLAM map */
    struct OBJC_vloc_input_traj_S* p_vloc_traj_inp; /**< command from VTRM to DAPM_obj to interact with VLOC */
    struct OBJC_vloc_input_meas_S* p_vloc_meas_inp;
#endif

#if (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON)
    const struct OBJC_loha_input_control_S* p_loha_ctrl_inp;
#endif /* (F_DAS_MAP_LOC_HDL_1 == F_DAS_ON) */
};

/**
 * Contains the wheel pulse message counter. Required for \b F_DAS_ULS_1
 */
struct DAPM_wp_msg_count_S
{
    u8 count;
    bool_T is_valid;
};


struct DAPM_trailer_input_S
{
    /**
     * \details Perceived trailer coupler position w.r.t. ego vehicle frame.
     */
    struct GL2D_frame32_S trailer_coupler_position;
    /**
     * measured angle between trailer and car
     * Unit: 360/65536 degrees
     * Resolution: 360/65536
     * Range: [U16_MIN, U16_MAX]
     */
    u16 current_hitch_angle;   
    /**
     * commanded hitch angle to achieve via steering control
     * Unit: 360/65536 degrees
     * Resolution: 360/65536
     * Range: [U16_MIN, U16_MAX]
     */
    u16 target_hitch_angle;
    /**
     * indicate, if current hitch angle is offset compensated
     * TRUE: the angle is valid
     * FALSE: the angle is not valid
     */
    bool_T is_angle_valid;
};


struct DAPM_door_angle_S
{
    /*
    * Time stamp when door angle was received
    * Unit: microseconds
    * Resolution: 2
    * Range: [0, 4294967295]
    */
    u32 timestamp_2us;

    /*
    * Door angle
    * Unit: deg
    * Resolution: 360/65536
    * Range: [0, 360[
    */
    u16 angle_u16f;
};

struct DAPM_door_angles_input_S
{
    /*
    * Door angle of front left side door
    */
    struct DAPM_door_angle_S door_fl;
    /*
    * Door angle of rear left side door
    */
    struct DAPM_door_angle_S door_rl;
    /*
    * Door angle of front right side door
    */
    struct DAPM_door_angle_S door_fr;
    /*
    * Door angle of rear right side door
    */
    struct DAPM_door_angle_S door_rr;
};

struct DAPM_gas_pedal_input_S
{
    /**
    * Current ratio of the gas pedal
    * Unit: percent
    * Range: [0,100]
    */
    u8 current_gas_pedal_ratio_percent;

    /*
    * Current velocity of the gas pedal
    * Unit: percent/s
    * Range: [SI16_MIN, SI16_MAX]
    */
    si16 gas_pedal_vel_si16f_s;
    
    /*
    * Indicates that gas padel input is valid
    * Unit: N/A, Resolution: N/A, Range: [TRUE, FALSE]
    */
    bool_T is_valid;
};

/** defines the input data of the DAS system. */
struct DAPM_veh_input_S
{
    struct DAPM_wp_msg_count_S wp_msg_count;
    // this should be fixed
    struct GNSS_data_S gps_data; /**< current position in global positioning system coordinates , required for \b F_DAS_SUPP_GNSS_1 */

    struct DAPM_door_angles_input_S door_ang_inp; /**< door_ang_inp data , required for \b F_DAS_DDP_1 */

    struct DAPM_gas_pedal_input_S gas_pedal_inp; /**< gas pedal data , required for \b F_DAS_PEDAL_MISAPPLICATION_1 */

    u16 sgw_blendout_disable_mask;                      /**< disable mask for signalway blendout */

    /** Pitch angle of the vehicle, with accordance to ISO 8855 (negative angle == upward incline) 
    Unit: deg, Resolution: 360/65536, Range: [-180, 180[ 
    \note this value enables LSMS to consider the road inclination for visualizing BDA/P4U Home paths towards the HMI
    \note If the inclination value is not available / needed, use default value for driving without inclination: 32768 */
    si16 road_inclination_angle_si16f;

    /*
     * Enum indicating type of attached device, if any, to vehicle rear
     * bumper that is detected by CV or any other signal
     */
    enum CAPP_attached_device_E attached_device_rear;

    bool_T is_left_door_opened;                         /**< is the left side door open. */

    bool_T is_right_door_opened;                        /**< is the right side door open. */

    bool_T is_trailer_coupling_installed;               /**< is the trailer coupling installed. */

    bool_T is_trailer_attached;                         /**< is the trailer coupled. */

    bool_T is_trailer_attached_valid;                   /**< indicates if the information trailer_attached is valid */

    /*
     * Indicates a warm start in progress; required for \b F_DAS_ULSD_AK_1 or \b F_DAS_ULSD_HP_1 */
    bool_T is_warmstart;

    /*
     * Indicates if wet street is detected; required for \b F_DAS_ULFX_BSD_12CH_1 or \b F_DAS_ULFX_BSD_10CH_1
     */
    bool_T is_wet_street_detected;

    /*
     *  indicates if lateral control system is activated; required for \b F_DAS_VCTL_PLATFORM_1
     */
    bool_T is_lat_ctrl_active;

    /*
     * Indicates if longitudinal control system is activated; required for \b F_DAS_VCTL_PLATFORM_1
     */
    bool_T is_lot_ctrl_active;

    bool_T is_rear_axle_ctrl_available; /* indicates if rear axle steering is available to be activated */

    bool_T is_rear_axle_ctrl_active; /*indicates if rear axle steering is active*/

    /*
     * Indicates if a blockage is detected inside the Goal shift tolerance window
     */
    bool_T is_movement_blockage_detected;

    bool_T are_mirrors_folded;
};

#ifdef __cplusplus
}
#endif

#endif /* I_DAPM_TYP_H */


